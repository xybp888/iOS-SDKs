//
//  CPListImageRowItemImageGridElement.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <CarPlay/CPListImageRowItemElement.h>
#import <CarPlay/CPTemplate.h>

NS_ASSUME_NONNULL_BEGIN

API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
/**
 Shapes you can apply to an element’s image.

 When creating an image grid row element, use the constants in this type to specify the shape to apply to the image in each element.
 */
typedef NS_ENUM(NSInteger, CPListImageRowItemImageGridElementShape) {
    /**
     A circular shape for the element’s image.
     */
    CPListImageRowItemImageGridElementShapeCircular NS_SWIFT_NAME(circular),

    /**
     A rounded rectangle shape for the element’s image.
     */
    CPListImageRowItemImageGridElementShapeRoundedRectangle NS_SWIFT_NAME(roundedRectangle),
} NS_SWIFT_NAME(CPListImageRowItemImageGridElement.Shape);

/**
 A row element that displays an image with a custom cutout shape and a title.

 The `CPListImageRowItemImageGridElement ` class defines an element you add to a row in a list template. Use this class
 in conjunction with the ``CPListImageRowItem`` type to include more content in each row of your list. This element type displays
 an image for the specified item with a title string below the image. You can also include an SF Symbol or other image to display
 next to the title. For example, you might display the “heart.fill” SF Symbol next to someone’s favorite items.

 When building a list interface, create instances of this class and use them to populate your ``CPListImageRowItem`` type.
 To handle row-related interactions with elements in a row, configure the ``CPListImageRowItem/listImageRowHandler``
 property of the row itself.
 */
API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListImageRowItemImageGridElement: CPListImageRowItemElement

/**
 Creates a row element with the specified image, text, and attributes.

 - Parameters:
     - image: The image to display as the element’s primary content. If the image originates from an asset catalog, CarPlay
        manages the light and dark variants of your image and switches them when needed. Specify images with the dimensions listed
 in the ``CPListImageRowItemCardElement/maximumImageSize`` property. If your image is smaller or larger than the maximum dimensions,
        CarPlay scales the image as needed to fit the space. Don't specify an image object with an animated sequence of images.
     - imageShape: The shape to apply to `image`.
     - title: The primary text to display beneath the image. CarPlay displays this string with a visually prominent style.
     - accessorySymbolName: The name of an image to display next to the title. Specify the name of an SF Symbol or the name of a custom
        image resource in your app’s main bundle. Specify `nil` to omit this image.
 - Returns: An initialized element you can add to a row.
 */
- (instancetype)initWithImage:(UIImage *)image
                   imageShape:(CPListImageRowItemImageGridElementShape)imageShape
                        title:(NSString *)title
          accessorySymbolName:(nullable NSString *)accessorySymbolName;

/**
 The primary text for the element.

 CarPlay displays this text prominently below the element’s image.
 */
@property (nonatomic, copy) NSString *title;

/**
 The name of an image to display next to the element’s title.

 This property contains the name of an SF Symbol or the name of a custom image resource in your app’s main bundle. If the value of this
 property is `nil`, or if the system can’t find the image using the provided name, the element doesn’t display the image.
 */
@property (nonatomic, copy, nullable) NSString *accessorySymbolName;

/**
 The shape to apply to the current element’s image.
 */
@property (nonatomic, assign, readonly) CPListImageRowItemImageGridElementShape imageShape;

@end

NS_ASSUME_NONNULL_END
