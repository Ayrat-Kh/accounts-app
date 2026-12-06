import SwiftUI

/// One-time setup: downloads the scanner's models.
struct ModelsView: View {
    let onReady: () -> Void
    @State private var model: ModelsModel

    init(app: ReceiptsApp, onReady: @escaping () -> Void) {
        self.onReady = onReady
        _model = State(initialValue: app.models())
    }

    var body: some View {
        let state = model.state
        VStack(spacing: 16) {
            Text("One-time setup").font(.title)
            Text(
                """
                Receipts are read on your Mac, so the text recognition and the language model \
                (about 350 MB) are downloaded once.
                """
            )
            .multilineTextAlignment(.center)
            if state.downloading {
                ProgressView(value: state.progress)
                Text(String(state.progressText)).foregroundStyle(.secondary)
            } else {
                Button(state.error.value == nil ? "Download" : "Try again", action: model.download)
                    .keyboardShortcut(.defaultAction)
            }
            ErrorText(error: state.error)
        }
        .padding(32)
        .frame(width: 480)
        .onChange(of: state.ready) { _, ready in
            if ready { onReady() }
        }
    }
}
