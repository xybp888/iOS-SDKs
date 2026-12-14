//
//  CPListImageRowItemCardElement.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//


#import <CarPlay/CPListImageRowItemElement.h>
#import <CarPlay/CPThumbnailImage.h>
#import <CarPlay/CPTemplate.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN


/**
 A row element that displays an image and text on a card-style background.

 The `CPListImageRowItemCardElement ` class defines an element you add to a row in a list template. Use this class
 with the ``CPListImageRowItem`` type to place multiple items in each row of your list. This element type displays a required image
 and an optional title and subtitle on top of a tinted background with a card shape. When possible, provide text values with
 meaningful information. For example, an element displaying the artwork for an album might display the album’s name and band
 information in the text fields.

 When building a list interface, create instances of this class and use them to populate your ``CPListImageRowItem`` type.
 When configuring elements using a thumbnail image, the aspect ratio of the first image defines the layout of the remaining elements.
 To handle row-related interactions with elements in a row, configure the ``CPListImageRowItem/listImageRowHandler``
 property of the row itself.
 */
API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListImageRowItemCardElement: CPListImageRowItemElement <NSSecureCoding>

/**
 Creates a card row element with the specified image, text, and card background color.

 - Parameters:
     - image: The image to display as the element’s primary content. If the image originates from an asset catalog, CarPlay
        manages the light and dark variants of your image and switches them when needed. Specify images at the expected maximum dimensions.
        If your image is smaller or larger than the maximum dimensions, CarPlay scales the image as needed to fit the space. If the image contains
        an animated sequence, CarPlay shows only the first image in the sequence.
     -showsImageFullHeight: When`true`, the element displays the image as the card background instead of the tint color. Specify `false` to display a
        background color with the image on top.
     - title: The primary text to display beneath the image. CarPlay displays this string with a visually prominent style.
     - subtitle: The secondary text to display beneath the title. CarPlay displays this string less prominently than the title.
     - tintColor: The color to apply to the card’s background.
 - Returns: An initialized element you can add to a row.

 This method stores the provided image in the inherited ``CPListImageRowItemElement/image`` property and doesn’t populate
the ``CPListImageRowItemCardElement/thumbnail`` property. If `showsImageFullHeight` is true, the
 ``CPListImageRowItemCardElement/maximumFullHeightImageSize`` property species the expected dimensions of your image;
 otherwise, use the value in the ``CPListImageRowItemCardElement/maximumImageSize`` property.
 */
- (instancetype)initWithImage:(UIImage *)image
         showsImageFullHeight:(BOOL)showsImageFullHeight
                        title:(nullable NSString *)title
                     subtitle:(nullable NSString *)subtitle
                    tintColor:(nullable UIColor *)tintColor;

/**
 Creates a card row element with a thumbnail image, text, and background color.

 - Parameters:
     - thumbnail: The thumbnail to display as the element’s primary content. If the image you used to create the thumbnail originates from an
        asset catalog, CarPlay manages the light and dark variants of the image and switches them when needed. Specify images with
        the dimensions listed in the ``CPListImageRowItemCardElement/maximumFullHeightImageSize`` property. If your image is smaller or
        larger than the maximum dimensions, CarPlay scales the image as needed to fit the space. Don't specify an image with an animated sequence.
     - title: The primary text to display beneath the image. CarPlay displays this string with a visually prominent style.
     - subtitle: The secondary text to display beneath the title. CarPlay displays this string less prominently than the title.
     - tintColor: The color to apply to the card’s background. Specify `nil` to use the
        <doc://com.apple.documentation/documentation/uikit/uicolor/secondarysystembackground> color.
 - Returns: An initialized element you can add to a row.

 CarPlay stores the `thumbnail` image in the ``CPListImageRowItemCardElement/thumbnail`` property. This method also stores a
 version of the image in the inherited ``CPListImageRowItemElement/image`` property.
 
 When using this method to initialize the elements of a row, the aspect ratio of the first element you specify dictates the layout for the rest of
 the row. For example, if the first element contains a landscape image, the row lays out all other elements with the landscape aspect ratio. 
 */
- (instancetype)initWithThumbnail:(CPThumbnailImage *)thumbnail
                            title:(nullable NSString *)title
                         subtitle:(nullable NSString *)subtitle
                        tintColor:(nullable UIColor *)tintColor API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

/**
 The thumbnail object that provides the image content.

 If you initialized the element with a thumbnail image, use this property to update the thumbnail image for your type. For example, you might
 assign a new thumbnail with updated overlay content. If you didn’t initialize your type with a thumbnail object, the value in this property is `nil` initially.
 */
@property (nonatomic, strong, nullable) CPThumbnailImage *thumbnail API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

/**
 The primary text for the element.

 CarPlay displays this text prominently below the element’s image.
 */
@property (nonatomic, copy) NSString *title;

/**
 The secondary text for the element.

 CarPlay displays this text below the element’s title with a less prominent appearance.
 */
@property (nonatomic, copy, nullable) NSString *subtitle;

/**
 A Boolean value that indicates whether to use a full-height image for the card.

 When the value of this property is `true`, the element scales its image to fill the entire card. A card with a full-height image doesn’t draw a
 background color, and it layers the title and subtitle text over a portion of the image. When the value of this property is `false`, the card
 fills the background with the tint color and scales the image to fit only a portion of the total space.

 The value in this property affects the maximum dimensions you use for your images. When the value is `true`, use the dimensions in
 the ``CPListImageRowItemCardElement/maximumFullHeightImageSize`` property. When the value is `false`, use the
 dimensions in the ``CPListImageRowItemCardElement/maximumImageSize`` property.
 */
@property (nonatomic, assign, readonly) BOOL showsImageFullHeight;

/**
 The color to use for the card’s background.

 When the value in the `showsImageFullHeight` property is `false`, CarPlay fills the card shape with this color before layering
 the image and text on top of the card. When the value in `showsImageFullHeight` is `true`, CarPlay applies the tint color behind
 the labels at the bottom of the card.

 If the value in this property is `nil`, CarPlay uses the
 <doc://com.apple.documentation/documentation/uikit/uicolor/secondarysystembackground> color.
 */
@property (nonatomic, copy, nullable) UIColor *tintColor;

/**
 The maximum dimensions for normal-height images.

 When the ``CPListImageRowItemCardElement/showsImageFullHeight`` property is `false`, this property defines the
 maximum size for images. When creating images, adjust the size of your image to match the maximum value.
 
 To determine the maximum pixel dimensions for images, multiply the value in this property by the current scale factor for your
 CarPlay interface. Get the interface scale factor from the traits in the ``CPInterfaceController/carTraitCollection``
 property of your interface controller.
 */
@property (nonatomic, class, readonly) CGSize maximumImageSize;

/**
 The maximum dimensions for full-height images.

 When the ``CPListImageRowItemCardElement/showsImageFullHeight`` property is `true`, this property defines the
 maximum size for images. When creating images, adjust the size of your image to match the maximum value.
 
 To determine the maximum pixel dimensions for images, multiply the value in this property by the current scale factor for your
 CarPlay interface. Get the interface scale factor from the traits in the ``CPInterfaceController/carTraitCollection``
 property of your interface controller.
 */
@property (nonatomic, class, readonly) CGSize maximumFullHeightImageSize;

@end

NS_ASSUME_NONNULL_END
