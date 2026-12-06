import ReceiptsCore
import SwiftUI

/// The home screen: every receipt on this Mac, grouped by month.
struct ReceiptListView: View {
    let onScan: (URL) -> Void
    let onOpen: (_ localId: String) -> Void
    @State private var model: ReceiptListModel
    @State private var choosingPhoto = false
    @State private var importError: String?

    init(app: ReceiptsApp, onScan: @escaping (URL) -> Void, onOpen: @escaping (String) -> Void) {
        self.onScan = onScan
        self.onOpen = onOpen
        _model = State(initialValue: app.receiptList())
    }

    var body: some View {
        let state = model.state
        List {
            ErrorText(error: state.error)
            ForEach(state.months, id: \.month) { month in
                Section {
                    ForEach(month.receipts, id: \.localId) { receipt in
                        Button {
                            onOpen(String(receipt.localId))
                        } label: {
                            ReceiptRowView(receipt: receipt)
                        }
                        .buttonStyle(.plain)
                    }
                } header: {
                    HStack {
                        Text(String(month.month))
                        Spacer()
                        Text(String(month.total))
                    }
                }
            }
        }
        .overlay {
            if state.months.isEmpty, !state.loading, state.error.value == nil {
                ContentUnavailableView(
                    "No receipts yet",
                    systemImage: "doc.text.viewfinder",
                    description: Text("Click Scan and choose a photo of a receipt.")
                )
            }
        }
        .navigationTitle("Receipts")
        .toolbar {
            Button("Scan", systemImage: "doc.viewfinder") { choosingPhoto = true }
            SettingsLink { Label("Settings", systemImage: "gear") }
        }
        .fileImporter(isPresented: $choosingPhoto, allowedContentTypes: [.image], onCompletion: importPhoto)
        .alert("Could not open the photo", isPresented: showingImportError) {
            Button("OK") {}
        } message: {
            Text(importError ?? "")
        }
        // Runs again whenever the list comes back, e.g. after saving a receipt.
        .onAppear { model.load() }
    }

    private var showingImportError: Binding<Bool> {
        Binding(get: { importError != nil }, set: { if !$0 { importError = nil } })
    }

    private func importPhoto(_ result: Result<URL, Error>) {
        do {
            onScan(try PhotoImport.uprightJpeg(from: result.get()))
        } catch {
            importError = error.localizedDescription
        }
    }
}

private struct ReceiptRowView: View {
    let receipt: receipts.ui.ReceiptRow

    var body: some View {
        HStack {
            VStack(alignment: .leading) {
                Text(String(receipt.title))
                Text(String(receipt.date)).foregroundStyle(.secondary)
            }
            Spacer()
            Text(String(receipt.amount))
        }
        .contentShape(Rectangle())  // the whole row is clickable, not only its text
    }
}
