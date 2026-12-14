//
//  CPListImageRowItemGridElement.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <CarPlay/CPListImageRowItemElement.h>
#import <CarPlay/CPTemplate.h>

NS_ASSUME_NONNULL_BEGIN

/**
 A row element that displays an image.

 The `CPListImageRowItemGridElement ` class defines an element you add to a row in a list template. Use this class
 with the ``CPListImageRowItem`` type to include more content in each row of your list. This element type displays an image for
 the specified item without any additional text.

 When building a list interface, create instances of this class and use them to populate your ``CPListImageRowItem`` type.
 To handle row-related interactions with elements in a row, configure the ``CPListImageRowItem/listImageRowHandler``
 property of the row itself.
 */
API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListImageRowItemGridElement: CPListImageRowItemElement

/**
 Creates a grid row element with the specified image.

 - Parameters:
     - image: The image to display as the element’s primary content. If the image originates from an asset catalog, CarPlay
        manages the light and dark variants of your image and switches them when needed. Specify images with the dimensions listed
        in the ``CPListImageRowItemCardElement/maximumImageSize`` property. If your image is smaller or larger than the maximum
        dimensions, CarPlay scales the image to fit the space. Don't specify an image object with an animated sequence of images.
 - Returns: An initialized element you can add to a row.

 This method stores a copy of `image` in the inherited ``CPListImageRowItemElement/image`` property.
 */
- (instancetype)initWithImage:(UIImage *)image;

@end

NS_ASSUME_NONNULL_END
