import Foundation
import Observation
import ReceiptsCore

/// What every core view model offers (see receipts/ui/AppViewModel.hpp):
/// a state snapshot and a listener that announces a new one.
protocol CoreViewModel {
    associatedtype State
    func state() -> State
    mutating func setListener(_ context: UnsafeMutableRawPointer!, _ callback: receipts.ui.ChangeCallback!)
}

extension receipts.ui.ReceiptListViewModel: CoreViewModel {}
extension receipts.ui.ReviewViewModel: CoreViewModel {}
extension receipts.ui.ReceiptDetailViewModel: CoreViewModel {}
extension receipts.ui.ModelsViewModel: CoreViewModel {}
extension receipts.ui.SettingsViewModel: CoreViewModel {}

/// One screen's core view model, observable by SwiftUI.
///
/// The core owns the state and the logic; this class only mirrors the
/// latest snapshot in `state` and decides which thread calls the core.
/// Each screen's actions are in ScreenActions.swift.
@Observable
final class ScreenModel<ViewModel: CoreViewModel> {
    private(set) var state: ViewModel.State

    @ObservationIgnored private var viewModel: ViewModel
    @ObservationIgnored private let refresher = Refresher()

    init(_ viewModel: ViewModel) {
        self.viewModel = viewModel
        state = viewModel.state()
        refresher.refresh = { [weak self] in self?.reload() }
        self.viewModel.setListener(Unmanaged.passUnretained(refresher).toOpaque(), notifyRefresher)
    }

    deinit {
        viewModel.setListener(nil, nil)
    }

    /// For instant actions, such as typing: runs on the main thread. Reloads
    /// at once rather than waiting for the listener, so a text field never
    /// shows a stale value between two keystrokes.
    func perform(_ action: (inout ViewModel) -> Void) {
        action(&viewModel)
        reload()
    }

    /// For slow actions (scan, save, download), which block until done.
    /// The copy shares the core's state; holding the refresher keeps the
    /// listener's context alive even if the screen closes meanwhile.
    func performInBackground(_ action: @escaping (inout ViewModel) -> Void) {
        var viewModel = viewModel
        let refresher = refresher
        DispatchQueue.global(qos: .userInitiated).async {
            withExtendedLifetime(refresher) { action(&viewModel) }
        }
    }

    private func reload() {
        state = viewModel.state()
    }
}

/// The listener's context. It is not generic because the C callback below
/// cannot know the model's type; it only knows how to schedule a refresh.
private final class Refresher {
    var refresh: () -> Void = {}

    /// The core calls the listener on whichever thread changed the state.
    func scheduleRefresh() {
        DispatchQueue.main.async { self.refresh() }
    }
}

private let notifyRefresher: receipts.ui.ChangeCallback = { context in
    guard let context else { return }
    Unmanaged<Refresher>.fromOpaque(context).takeUnretainedValue().scheduleRefresh()
}
