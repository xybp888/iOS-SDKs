//
//  CPThumbnail.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <CarPlay/CPImageOverlay.h>
#import <CarPlay/CPSportsOverlay.h>
#import <UIKit/UIKit.h>

/**
 An image that can display overlays and metadata on top of the image.

 A `CPThumbnailImage` provides an alternative to a plain image in the rows or header of a list. A thumbnail image contains
 a base image and optional overlay content. Use the overlays to add a badge to the image, tag it with a specific icon, or
 display information from a sporting event.

 When creating a list, configure row elements with `CPThumbnailImage` objects if you think you might need overlays later.
 You can add overlays at creation time or after you create the thumbnail image. For example, a sports app might create thumbnail
 images for different sports events and update the overlays each time the scores change.
 */
NS_ASSUME_NONNULL_BEGIN
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPThumbnailImage : NSObject <NSSecureCoding>

/**
 Creates a thumbnail with an image object.

 - Parameters:
     - image: The image to display. Get the maximum image size from the ``CPThumbnailImage/maximumImageSize(forAspectRatio:)``
        method. If you specify a larger or smaller image, this initializer scales the image to the maximum size. When scaling the image,
        the method retains the image’s width/height aspect ratio if that ratio is greater than `0.5` and less than `1.8`. If the image’s
        aspect ratio is outside those bounds, the method changes the aspect ratio to the nearest boundary before rescaling.
 - Returns: An initialized thumbnail image without any overlays.
 */
- (instancetype)initWithImage:(UIImage *)image API_AVAILABLE(ios(26.4));

/**
 Creates a thumbnail with an image object and optional overlays.

 - Parameters:
     - image: The image to display. Get the maximum image size from the ``CPThumbnailImage/maximumImageSize(forAspectRatio:)``
        method. If you specify a larger or smaller image, this initializer scales the image to the maximum size. When scaling the image,
        the method retains the image’s width/height aspect ratio if that ratio is greater than `0.5` and less than `1.8`. If the image’s
        aspect ratio is outside those bounds, the method changes the aspect ratio to the nearest boundary before rescaling.
     - imageOverlay: An overlay to display on top of the thumbnail image. Specify `nil` to omit this overlay.
     - sportsOverlay: A sports overlay to display on top of the thumbnail image. Specify `nil` to omit this overlay.
 - Returns: An initialized thumbnail image with optional overlays.

 You can combine an image and sports overlay on the same thumbnail image. Sports overlays have a fixed placement for content,
 but you can customize the placement of an image overlay.
 */
- (instancetype)initWithImage:(UIImage *)image
                 imageOverlay:(nullable CPImageOverlay *)imageOverlay
                sportsOverlay:(nullable CPSportsOverlay *)sportsOverlay API_AVAILABLE(ios(26.4));

- (instancetype)init NS_UNAVAILABLE;

/**
 The main image to display.

 This method resizes the image to fit the expected size of row elements. If you assign a new image to this property, make sure the
 image’s width/height aspect ratio is in the range `0.5` to `1.8`. If the aspect ratio is outside those bounds, the method changes
 the aspect ratio to the nearest boundary before resizing.
 */
@property (nonatomic, strong) UIImage *image API_AVAILABLE(ios(26.4));

/**
 An overlay with a custom image or text badge.

 Use this property to add or update the overlay for the thumbnail image. This overlay displays the specified image or text with the alignment
 your overlay specifies. If you didn’t provide an overlay at initialization time, the default value of this property is `nil`.
 */
@property (nonatomic, strong, nullable) CPImageOverlay *imageOverlay API_AVAILABLE(ios(26.4));

/**
 An overlay with sporting event details, including the teams and current score.

 Use this property to add or update the overlay for the thumbnail image. This overlay displays the team, score, and event information you
 provide. If you didn’t provide an overlay at initialization time, the default value of this property is `nil`.
 */
@property (nonatomic, strong, nullable) CPSportsOverlay *sportsOverlay API_AVAILABLE(ios(26.4));

/**
 Calculates the maximum image size for a thumbnail image with the specified aspect ratio.

 - Parameters:
     - aspectRatio: The width-to-height ratio of the image. Divide the width of the image by its height to get this value.
 - Returns: The maximum size of the thumbnail image in points. To calculate the image dimensions in pixels, multiply the returned
        value by the scale factor from the current CarPlay traits, which you can get from your scene’s ``CPInterfaceController`` object.

 Call this method to calculate the maximum size of the image you use for the main image of a ``CPThumbnailImage`` object.
 */
+ (CGSize)maximumImageSizeForAspectRatio:(CGFloat)aspectRatio API_AVAILABLE(ios(27.0));

@end

NS_ASSUME_NONNULL_END
