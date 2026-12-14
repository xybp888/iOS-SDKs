//
//  CPListImageRowItemRowElement.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <CarPlay/CPListImageRowItemElement.h>
#import <CarPlay/CPTemplate.h>

NS_ASSUME_NONNULL_BEGIN

/**
 A row element that displays an image, title, and subtitle.

 The `CPListImageRowItemRowElement` class defines an element you add to a row in a list template. Use this class in
 conjunction with the ``CPListImageRowItem`` type to include more content in each row of your list. This element type
 displays a required image and an optional title and subtitle on top of the standard background. Provide the text values when
 possible to add meaningful information. For example, an element displaying the artwork for an album might display the album’s
 name and band information in the text fields.

 When building a list interface, create instances of this class and use them to populate your ``CPListImageRowItem`` type.
 To handle row-related interactions with elements in a row, configure the ``CPListImageRowItem/listImageRowHandler``
 property of the row itself.
 */
API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListImageRowItemRowElement: CPListImageRowItemElement

/**
 Creates a row element with the specified image and optional text.

 - Parameters:
     - image: The image to display as the element’s primary content. If the image originates from an asset catalog, CarPlay
        manages light and dark variants of your image and switches them when needed. Specify images with the dimensions
        listed in the ``CPListImageRowItemCardElement/maximumImageSize`` property. If your image is smaller or larger than the
        maximum dimensions, CarPlay scales the image as needed to fit the space. Don't specify an image object with an animated sequence of images.
     - title: The primary text to display beneath the image. CarPlay displays this string with a visually prominent style.
     - subtitle: The secondary text to display beneath the title. CarPlay displays this string less prominently than the title.
 - Returns: An initialized element you can add to a row.
 */
- (instancetype)initWithImage:(UIImage *)image
                        title:(nullable NSString *)title
                     subtitle:(nullable NSString *)subtitle;

/**
 The primary text for the element.

 CarPlay displays this text prominently below the element’s image.
 */
@property (nonatomic, copy, nullable) NSString *title;

/**
 The secondary text for the element.

 CarPlay displays this text below the element’s title with a less prominent appearance.
 */
@property (nonatomic, copy, nullable) NSString *subtitle;

@end

NS_ASSUME_NONNULL_END
