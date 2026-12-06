# Android app

The app is Jetpack Compose UI over the C++ core ([`../core`](../core)). Every screen's state and logic lives in the
core's view models (`core/include/receipts/ui`), shared with the macOS app. Kotlin only draws that state, forwards
taps and typing, and does what needs Android: the camera, photo files and navigation.

For now the app works offline only: no sign-in and no sync.

## Modules

| Module | What it is |
|---|---|
| `:core-jni` | Builds `../core` with the NDK, plus the bindings. `src/main/cpp` is a thin JNI layer: each view model sits behind a handle, and its state crosses as JSON (`StateJson.hpp` ↔ `UiState.kt`). `ReceiptsApp` opens the core and creates each screen's view model; `NativeViewModel` turns one into an androidx `ViewModel` with a `StateFlow`. |
| `:app` | Screens only. `ui/AppNavigation.kt` is the map of all screens; each `feature/*Screen` draws its view model's state. |

How a scan flows through the app:

```
ScanScreen ──(photo, rotated upright)──► ReviewViewModel (C++) scans it ──► form pre-filled
   user checks / corrects ──► save: stored on the device ──► back to the list
```

## Build

You need JDK 21, the Android SDK with platform 36, NDK `28.2.13676358` and CMake `3.31.6`. The first build also
compiles the core's dependencies (Tesseract, llama.cpp, curl, OpenSSL and more) for both ABIs with vcpkg, which
takes a while once and is cached afterwards.

The vcpkg Android triplets need the NDK path exported:

```bash
export ANDROID_NDK_HOME=$HOME/Library/Android/sdk/ndk/28.2.13676358
```

Bootstrap vcpkg (repository root), then build from `android/`:

```bash
scripts/bootstrap-vcpkg.sh
```

```bash
./gradlew ktlintCheck detekt testDebugUnitTest :app:assembleDebug
```

On first launch the app downloads the scanner models (about 350 MB) from their publishers (GitHub, Hugging Face); no
account is needed.

`gradle.properties` also holds the OAuth client ID and server URL (`accounts.googleServerClientId`,
`accounts.apiBaseUrl`). Nothing reads them until sign-in and sync come back.
