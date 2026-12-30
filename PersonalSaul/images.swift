import Foundation
import CoreGraphics
import ImageIO
import UniformTypeIdentifiers

let args = CommandLine.arguments
guard args.count == 3 else { fatalError("Expected photo and app paths") }
let sourceURL = URL(fileURLWithPath: args[1])
let app = URL(fileURLWithPath: args[2], isDirectory: true)
guard let source = CGImageSourceCreateWithURL(sourceURL as CFURL, nil),
      let image = CGImageSourceCreateImageAtIndex(source, 0, nil) else { fatalError("Cannot decode supplied photo") }

// Only fit the supplied image into fixed-size iOS resources. No artwork is redrawn.
func fitted(_ filename: String, width: Int, height: Int, top: Double? = nil) throws {
    guard let space = CGColorSpace(name: CGColorSpace.sRGB),
          let context = CGContext(data: nil, width: width, height: height, bitsPerComponent: 8,
                                  bytesPerRow: width * 4, space: space,
                                  bitmapInfo: CGImageAlphaInfo.noneSkipLast.rawValue) else { fatalError("Cannot create resource") }
    context.setFillColor(CGColor(red: 0, green: 0, blue: 0, alpha: 1))
    context.fill(CGRect(x: 0, y: 0, width: CGFloat(width), height: CGFloat(height)))
    let margin = top ?? 0
    let scale = min(Double(width) / Double(image.width), (Double(height) - margin) / Double(image.height))
    let w = Double(image.width) * scale, h = Double(image.height) * scale
    let y = top == nil ? (Double(height) - h) / 2 : Double(height) - margin - h
    context.interpolationQuality = .high
    context.draw(image, in: CGRect(x: (Double(width) - w) / 2, y: y, width: w, height: h))
    guard let output = context.makeImage() else { fatalError("Cannot render resource") }
    let destinationURL = app.appendingPathComponent(filename)
    let type = filename.hasSuffix(".png") ? UTType.png.identifier : UTType.jpeg.identifier
    guard let destination = CGImageDestinationCreateWithURL(destinationURL as CFURL, type as CFString, 1, nil) else { fatalError("Cannot write resource") }
    CGImageDestinationAddImage(destination, output, [kCGImageDestinationLossyCompressionQuality as String: 0.96] as CFDictionary)
    guard CGImageDestinationFinalize(destination) else { fatalError("Resource write failed") }
}

try fitted("SaulIcon1024.png", width: 1024, height: 1024)
try fitted("RSRoyalIconSource.jpg", width: 1024, height: 1024)
try fitted("RSImperialWallpaper.jpg", width: 851, height: 1849, top: 250)
try fitted("RSRoyalWallpaper.jpg", width: 900, height: 1748)
try fitted("RSRoyalSubBG.jpg", width: 900, height: 1067)
try FileManager.default.removeItem(at: app.appendingPathComponent("RSRoyalHero.jpg"))
try FileManager.default.copyItem(at: sourceURL, to: app.appendingPathComponent("RSRoyalHero.jpg"))
print("Prepared Saul icon, full supplied hero, default avatar and fitted branding backgrounds")
