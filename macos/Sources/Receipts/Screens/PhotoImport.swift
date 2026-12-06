import Foundation
import ImageIO
import UniformTypeIdentifiers

/// Turns a photo the user picked into an upright JPEG the core can read.
///
/// Leptonica reads neither HEIC (the iPhone's format) nor EXIF rotation, so
/// both are applied here, as the Android app rotates its camera photos.
enum PhotoImport {
    struct UnreadablePhoto: LocalizedError {
        var errorDescription: String? { "This file is not a photo the app can read." }
    }

    static func uprightJpeg(from picked: URL) throws -> URL {
        let accessing = picked.startAccessingSecurityScopedResource()
        defer { if accessing { picked.stopAccessingSecurityScopedResource() } }

        let upright: [CFString: Any] = [
            kCGImageSourceCreateThumbnailFromImageAlways: true,
            kCGImageSourceCreateThumbnailWithTransform: true,  // applies the EXIF orientation
            kCGImageSourceThumbnailMaxPixelSize: 4096,  // a receipt photo needs no more to be read
        ]
        guard let source = CGImageSourceCreateWithURL(picked as CFURL, nil),
            let image = CGImageSourceCreateThumbnailAtIndex(source, 0, upright as CFDictionary)
        else { throw UnreadablePhoto() }

        let jpeg = FileManager.default.temporaryDirectory.appending(path: "\(UUID().uuidString).jpg")
        guard
            let destination = CGImageDestinationCreateWithURL(jpeg as CFURL, UTType.jpeg.identifier as CFString, 1, nil)
        else { throw UnreadablePhoto() }
        CGImageDestinationAddImage(
            destination, image, [kCGImageDestinationLossyCompressionQuality: 0.9] as CFDictionary)
        guard CGImageDestinationFinalize(destination) else { throw UnreadablePhoto() }
        return jpeg
    }
}
