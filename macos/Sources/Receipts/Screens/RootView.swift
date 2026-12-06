import ReceiptsCore
import SwiftUI

/// Every screen of the app, and how they connect.
struct RootView: View {
    let app: ReceiptsApp
    @State private var screen: receipts.ui.Screen

    init(app: ReceiptsApp) {
        self.app = app
        _screen = State(initialValue: app.startScreen)
    }

    var body: some View {
        switch screen {
        case .Setup:
            ModelsView(app: app) { screen = .Receipts }
        case .Receipts:
            ReceiptsBrowser(app: app)
        default:  // .Failed; Swift treats a C++ enum as open, so this also covers values it doesn't know
            StartupFailedView(error: app.startupError)
        }
    }
}

/// Where a receipt opens from the list.
private enum Route: Hashable {
    case review(photoPath: String)
    case detail(localId: String)
}

/// The list of receipts, and the screens it opens.
private struct ReceiptsBrowser: View {
    let app: ReceiptsApp
    @State private var path: [Route] = []

    var body: some View {
        NavigationStack(path: $path) {
            ReceiptListView(
                app: app,
                onScan: { photo in path = [.review(photoPath: photo.path)] },
                onOpen: { localId in path.append(.detail(localId: localId)) }
            )
            .navigationDestination(for: Route.self) { route in
                switch route {
                case .review(let photoPath):
                    ReviewView(app: app, photoPath: photoPath) { path.removeAll() }
                case .detail(let localId):
                    ReceiptDetailView(app: app, localId: localId) { path.removeAll() }
                }
            }
        }
        .frame(minWidth: 480, minHeight: 520)
    }
}
