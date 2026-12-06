# macOS app

The app is SwiftUI over the C++ core ([`../core`](../core)). Every screen's state and logic lives in the core's view
models (`core/include/receipts/ui`), shared with the Android app. Swift only draws that state, forwards clicks and
typing, and does what needs macOS: picking a photo, windows and navigation.

For now the app works offline only: no sign-in and no sync.

## Layout

| Folder | What it is |
|---|---|
| `Sources/Receipts/Core` | The bridge to the core, called directly through Swift's C++ interop. `ReceiptsApp` opens the core and creates each screen's model. `ScreenModel` wraps one core view model as an `@Observable` and decides which thread calls it. `ScreenActions.swift` lists each screen's actions. |
| `Sources/Receipts/Screens` | Screens only. `RootView.swift` is the map of all screens; each `*View` draws its model's state. `PhotoImport` turns a picked photo (HEIC, rotated) into the upright JPEG the core reads. |

How a scan flows through the app:

```
Scan ──(photo picked, made upright)──► ReviewViewModel (C++) scans it ──► form pre-filled
   user checks / corrects ──► save: stored on this Mac ──► back to the list
```

## Build

You need Xcode 16 or newer. The core is linked as `ReceiptsCore.xcframework`, which this script builds into this
folder (the first run also compiles the core's dependencies with vcpkg, which takes a while once):

```bash
scripts/build-xcframework.sh
```

Then, from `macos/`:

```bash
swift run
```

Data, including the scanner models downloaded on first launch (about 350 MB, from their publishers, no account
needed), lives in `~/Library/Application Support/Receipts`.
