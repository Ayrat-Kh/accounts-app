import SwiftUI

/// The app's Settings window (⌘,).
struct SettingsView: View {
    @State private var model: SettingsModel

    init(app: ReceiptsApp) {
        _model = State(initialValue: app.settings())
    }

    var body: some View {
        Form {
            TextField("Default currency", text: model.text(\.defaultCurrency, onEdit: model.setDefaultCurrency))
            Text("For receipts that don't print one, e.g. EUR.")
                .font(.caption)
                .foregroundStyle(.secondary)
        }
        .padding(20)
        .frame(width: 360)
    }
}
