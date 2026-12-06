import SwiftUI

/// One saved receipt, which the user can delete.
struct ReceiptDetailView: View {
    let onDeleted: () -> Void
    @State private var model: ReceiptDetailModel
    @State private var confirmingDelete = false

    init(app: ReceiptsApp, localId: String, onDeleted: @escaping () -> Void) {
        self.onDeleted = onDeleted
        _model = State(initialValue: app.receiptDetail(localId: localId))
    }

    var body: some View {
        let state = model.state
        Form {
            if let receipt = state.receipt.value {
                Text(String(receipt.amount)).font(.largeTitle)
                Text(String(receipt.merchant)).font(.title3)
                Text(String(receipt.date))
                if let imagePath = receipt.imagePath.value {
                    ReceiptPhoto(path: String(imagePath))
                }
            } else if state.loading {
                ProgressView()
            }
            ErrorText(error: state.error)
        }
        .formStyle(.grouped)
        .navigationTitle("Receipt")
        .toolbar {
            Button("Delete", systemImage: "trash", role: .destructive) { confirmingDelete = true }
                .disabled(state.receipt.value == nil)
        }
        .confirmationDialog("Delete this receipt?", isPresented: $confirmingDelete) {
            Button("Delete", role: .destructive, action: model.remove)
        } message: {
            Text("This cannot be undone.")
        }
        .task { model.load() }
        .onChange(of: state.deleted) { _, deleted in
            if deleted { onDeleted() }
        }
    }
}
