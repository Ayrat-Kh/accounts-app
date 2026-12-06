import AppKit
import SwiftUI

@main
struct ReceiptsMacApp: App {
    @NSApplicationDelegateAdaptor private var appDelegate: AppDelegate
    private let app = ReceiptsApp(dataDirectory: .applicationSupportDirectory.appending(path: "Receipts"))

    var body: some Scene {
        WindowGroup("Receipts") {
            RootView(app: app)
        }
        Settings {
            SettingsView(app: app)
        }
    }
}

/// `swift run` starts a bare executable rather than an app bundle; without
/// this it gets no Dock icon, no menu bar and no keyboard focus.
final class AppDelegate: NSObject, NSApplicationDelegate {
    func applicationDidFinishLaunching(_ notification: Notification) {
        NSApp.setActivationPolicy(.regular)
        NSApp.activate()
    }
}
