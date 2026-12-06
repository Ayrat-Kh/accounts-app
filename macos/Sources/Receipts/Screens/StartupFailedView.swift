import SwiftUI

/// Shown when the core could not open its data; there is nothing else to do.
struct StartupFailedView: View {
    let error: String?

    var body: some View {
        ContentUnavailableView {
            Label("Receipts could not start", systemImage: "exclamationmark.triangle")
        } description: {
            if let error { Text(error) }
        }
        .frame(minWidth: 480, minHeight: 320)
    }
}
