//
//  CPImageOverlay.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <UIKit/UIKit.h>
#import <CarPlay/CPTemplate.h>

NS_ASSUME_NONNULL_BEGIN

/**
 Constants that specify the placement of overlay images in a thumbnail.

 CarPlay displays overlays inside the bounds of the thumbnail image and along the top edge. The constants in this type
 specify whether the overlay aligns to the leading or trailing edges of the thumbnail or to the center.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
typedef NS_ENUM(NSInteger, CPImageOverlayAlignment) {
    /// An option to align the overlay to the top leading edge of the thumbnail.
    CPImageOverlayAlignmentLeading,
    
    /// An option to align the overlay to the top center of the thumbnail.
    CPImageOverlayAlignmentCenter,
    
    /// An option to align the overlay to the top trailing edge of the thumbnail. 
    CPImageOverlayAlignmentTrailing
} NS_SWIFT_NAME(CPImageOverlay.Alignment);

/**
 A type that manages content you layer on top of a thumbnail image.

 Use a `CPImageOverlay` object to place text or a small image on top of the main image in a ``CPThumbnailImage`` object.
 Add text content when you want to display a badge on one of the thumbnail images you display in a list interface. Add an
 image to display an icon or other indicator on top of the thumbnail image instead. Because overlay content is separate from
 the thumbnail image, you can update it periodically. For example, you might update the badge value when someone reads some
 messages or plays some songs.

 You can add a `CPImageOverlay` object to a thumbnail image at creation time or any time later. Configure the content for the
 overlay and specify how you want to align the content. Overlays appear inside the top edge of the thumbnail image and
 with the alignment you specify.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPImageOverlay : NSObject <NSSecureCoding>

/**
 Creates an overlay that displays an image.

 - Parameters:
     - image: The image to display on top of the thumbnail image.
     - alignment: The placement of the image on the thumbnail. Overlays appear inside the top edge of the thumbnail image
        and with the placement you specify in this parameter.
 - Returns: An overlay object with the image.

 After creating the overlay object, initialize a ``CPThumbnailImage`` object with it or assign it to the thumbnail image’s
 ``CPThumbnailImage/imageOverlay`` property.
 */
- (instancetype)initWithImage:(UIImage *)image alignment:(CPImageOverlayAlignment)alignment API_AVAILABLE(ios(26.4));

/**
 Creates an overlay that displays text in a colored badge.

 - Parameters:
     - text: The text to display in the badge. Restrict the amount of text you provide to only a few characters. If the amount of text is
        too large to fit in the boundaries of the thumbnail image, CarPlay truncates the text to make it fit.
     - textColor: The color to apply to the text. Choose a color that contrasts with `backgroundColor`.
     - backgroundColor: The color to apply to the badge platter. Choose a color that contrasts with `textColor`.
     - alignment: The placement of the badge on the thumbnail. Overlays appear inside the top edge of the thumbnail image and
        with the placement you specify in this parameter.
 - Returns: An overlay object with the specified text information.

 After creating the overlay object, initialize a ``CPThumbnailImage`` object with it or assign it to the thumbnail image’s
 ``CPThumbnailImage/imageOverlay`` property.
 */
- (instancetype)initWithText:(NSString *)text
                   textColor:(UIColor *)textColor
             backgroundColor:(UIColor *)backgroundColor
                   alignment:(CPImageOverlayAlignment)alignment API_AVAILABLE(ios(26.4));

- (instancetype)init NS_UNAVAILABLE;

/**
 The text to display in a badge at the top of the thumbnail.

 Specify the text to display at initialization time. The text appears on a badge background using the colors you specified and
 with the placement in the ``CPImageOverlay/alignment`` property. If you initialized the overlay with an image, the
 value in this property is `nil`.
 */
@property (nonatomic, copy, nullable, readonly) NSString *text API_AVAILABLE(ios(26.4));

/**
 The color to apply to the badge's text.

 Specify the text color at initialization time.  If you initialized the overlay with an image, the value in this property is `nil`.
 */
@property (nonatomic, strong, nullable, readonly) UIColor *textColor API_AVAILABLE(ios(26.4));

/**
 The color to display behind the badge's text.

 Specify the background color at initialization time. If you initialized the overlay with an image, the value in this property is `nil`.
 */
@property (nonatomic, strong, nullable, readonly) UIColor *backgroundColor API_AVAILABLE(ios(26.4));

/**
 The image to display at top of the thumbnail.

 Specify the image at initialization time. The image appears on the top edge of the thumbnail and with the placement in the
 ``CPImageOverlay/alignment`` property. If you initialized the overlay with text information, the value in this property is `nil`.
 */
@property (nonatomic, strong, nullable, readonly) UIImage *image API_AVAILABLE(ios(26.4));

/**
 The alignment of the overlay inside the top edge of the thumbnail.

 Overlays appear inside the top edge of the thumbnail image and with the alignment in this property.
 */
@property (nonatomic, assign, readonly) CPImageOverlayAlignment alignment API_AVAILABLE(ios(26.4));

@end

NS_ASSUME_NONNULL_END
