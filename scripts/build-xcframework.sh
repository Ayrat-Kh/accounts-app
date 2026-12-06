#!/usr/bin/env bash
# Builds ReceiptsCore.xcframework (macOS arm64) for a SwiftUI app: the core
# library and every static dependency merged into one archive, plus the
# public headers in include/receipts and a module map, so Swift can
# `import ReceiptsCore` and call the view models through C++ interop.
#
#   scripts/build-xcframework.sh        -> macos/ReceiptsCore.xcframework
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="$ROOT/core/build/release"
# Inside the Swift package: SwiftPM only takes binary targets from there.
OUT="$ROOT/macos/ReceiptsCore.xcframework"

[[ "$(uname)" == Darwin ]] || { echo "xcframeworks are built on macOS" >&2; exit 1; }
"$ROOT/scripts/bootstrap-vcpkg.sh" >/dev/null
cmake -S "$ROOT/core" --preset release -DRECEIPTS_BUILD_TESTS=OFF -DRECEIPTS_BUILD_CLI=OFF >/dev/null
cmake --build "$BUILD" --target receipts_core

# One self-contained archive: our code plus Tesseract, Leptonica, llama.cpp,
# ggml, curl, OpenSSL, SQLite and their image codecs.
libraries=("$BUILD/libreceipts_core.a")
while IFS= read -r library; do libraries+=("$library"); done \
  < <(find "$BUILD/vcpkg_installed/arm64-osx/lib" -maxdepth 1 -name '*.a' | sort)
libtool -static -o "$BUILD/libReceiptsCore.a" "${libraries[@]}" 2>/dev/null

# Swift sees the presentation layer only: AppViewModel includes every
# screen's view model and the types they use.
HEADERS="$BUILD/xcframework-headers"
rm -rf "$HEADERS"
mkdir -p "$HEADERS"
cp -R "$ROOT/core/include/receipts" "$HEADERS/"
cat > "$HEADERS/module.modulemap" <<'MODULEMAP'
module ReceiptsCore {
    header "receipts/ui/AppViewModel.hpp"
    requires cplusplus
    export *
}
MODULEMAP

rm -rf "$OUT"
xcodebuild -create-xcframework -library "$BUILD/libReceiptsCore.a" -headers "$HEADERS" -output "$OUT" >/dev/null
echo "built $OUT"
