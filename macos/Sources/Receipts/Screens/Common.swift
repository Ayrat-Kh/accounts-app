import AppKit
import ReceiptsCore
import SwiftUI

extension ScreenModel {
    /// A text field's binding: shows a field of the core's state and sends
    /// each edit to the core, which keeps the text exactly as typed.
    func text(_ field: KeyPath<ViewModel.State, std.string>, onEdit: @escaping (String) -> Void) -> Binding<String> {
        Binding(get: { String(self.state[keyPath: field]) }, set: onEdit)
    }
}

/// A message the core wrote for the user, if there is one.
struct ErrorText: View {
    private let message: String?

    init<Error: CxxOptional>(error: Error) where Error.Wrapped == std.string {
        message = error.value.map(String.init)
    }

    var body: some View {
        if let message {
            Text(message).foregroundStyle(.red)
        }
    }
}

/// The photo of a receipt, scaled to fit.
struct ReceiptPhoto: View {
    let path: String

    var body: some View {
        if let image = NSImage(contentsOfFile: path) {
            Image(nsImage: image)
                .resizable()
                .scaledToFit()
                .frame(maxHeight: 360)
        }
    }
}
