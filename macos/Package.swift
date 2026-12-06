// swift-tools-version: 6.0
import PackageDescription

let package = Package(
    name: "Receipts",
    // The deployment target of the core and its dependencies
    // (core/vcpkg-triplets/arm64-osx.cmake).
    platforms: [.macOS(.v15)],
    targets: [
        // The C++ core with its view models; scripts/build-xcframework.sh builds it.
        .binaryTarget(name: "ReceiptsCore", path: "ReceiptsCore.xcframework"),
        .executableTarget(
            name: "Receipts",
            dependencies: ["ReceiptsCore"],
            swiftSettings: [
                .interoperabilityMode(.Cxx),
                // C++ types are not Sendable. ScreenModel decides by hand which
                // thread calls the core, so Swift 6's checks would only get in the way.
                .swiftLanguageMode(.v5),
            ],
            linkerSettings: [
                .linkedLibrary("c++"),
                .linkedFramework("Accelerate"),  // llama.cpp's CPU math
                .linkedFramework("Metal"),  // llama.cpp's GPU backend
                .linkedFramework("MetalKit"),
                .linkedFramework("Security"),  // curl
                .linkedFramework("SystemConfiguration"),  // curl
            ]
        ),
    ],
    cxxLanguageStandard: .cxx20
)
