import SwiftUI

/// Shows what the core read from the photo; the user checks it and saves.
struct ReviewView: View {
    let photoPath: String
    let onSaved: () -> Void
    @State private var model: ReviewModel

    init(app: ReceiptsApp, photoPath: String, onSaved: @escaping () -> Void) {
        self.photoPath = photoPath
        self.onSaved = onSaved
        _model = State(initialValue: app.review(photoPath: photoPath))
    }

    var body: some View {
        let state = model.state
        Form {
            ReceiptPhoto(path: photoPath)
            if state.scanning {
                HStack {
                    ProgressView().controlSize(.small)
                    Text("Reading the receipt…")
                }
            } else {
                fields
                ErrorText(error: state.error)
                Button(state.saving ? "Saving…" : "Save", action: model.save)
                    .disabled(state.saving)
                    .keyboardShortcut(.defaultAction)
            }
        }
        .formStyle(.grouped)
        .navigationTitle("Check the receipt")
        .task { model.scan() }
        .onChange(of: state.saved) { _, saved in
            if saved { onSaved() }
        }
    }

    @ViewBuilder private var fields: some View {
        let state = model.state
        Section {
            if state.unsure {
                Label("Not sure about the total, please check it.", systemImage: "exclamationmark.triangle")
                    .foregroundStyle(.orange)
            }
            TextField("Total", text: model.text(\.amount, onEdit: model.setAmount))
            TextField("Currency", text: model.text(\.currency, onEdit: model.setCurrency))
            if !state.alternatives.isEmpty {
                LabeledContent("Other amounts on the receipt") {
                    HStack {
                        ForEach(Array(state.alternatives.enumerated()), id: \.offset) { index, amount in
                            Button(String(amount)) { model.chooseAlternative(index) }
                        }
                    }
                }
            }
            TextField("Date (YYYY-MM-DD)", text: model.text(\.date, onEdit: model.setDate))
            TextField("Shop", text: model.text(\.merchant, onEdit: model.setMerchant))
        }
    }
}
