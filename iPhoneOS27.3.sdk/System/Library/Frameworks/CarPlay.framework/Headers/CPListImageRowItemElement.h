//
//  CPListImageRowItemElement.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <CarPlay/CPPlaybackConfiguration.h>
#import <CarPlay/CPTemplate.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 An abstract class for an element in a row of a list.

 The `CPListImageRowItemElement ` class is an abstract class that defines the shared behavior for row elements.
 Use properties of this type to access common information about an element, such as the image it displays. You can also
 change the state of the item to enable or disable interactions.
 
 Row item elements adopt the ``CPPlayableItem`` protocol, which adds media-related metadata to each element. Use
 this metadata to display playback-related information for each element. For example, add duration and elapsed time details
 to convey someone's playback progress. 
 */
API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListImageRowItemElement : NSObject

- (instancetype)init NS_UNAVAILABLE;

/**
 The image associated with the element.

 The image in this property constitutes the element’s primary content. If the image originates from an asset catalog, CarPlay
 manages the light and dark variants of your image and switches them when needed. If the image is smaller or larger than the dimensions
 in the ``CPListImageRowItemElement/maximumImageSize`` property, CarPlay scales the image as needed to fit the space.
 Don't specify an image object with an animated sequence of images.
 */
@property (nonatomic, copy) UIImage *image;

/**
 The maximum dimensions for the element’s image.

 Use this property to retrieve the standard maximum image dimensions for images. Card elements define an additional set of
 dimensions for images that fill the content.

 When the ``CPListImageRowItemCardElement/showsImageFullHeight`` property is `false`, this property defines the
 maximum size for images. When creating images, adjust the size of your image based on the current maximum value.
 */
@property (nonatomic, class, readonly) CGSize maximumImageSize;

/**
 A Boolean value that indicates whether the item is enabled.

 When the value of this property is `true`, CarPlay displays the item normally and allows interactions to occur. When the value of this
 property is `false`, CarPlay displays the item with a dimmed appearance and doesn’t allow interactions. The default value of this property is `true`.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled;

@end

API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPListImageRowItemElement() <CPPlayableItem>

/**
 Accessibility text to apply to the element’s image.

 Use this string to describe the contents of the image. Voice control and other system features can use this string to help people navigate your content.
 */
@property (nonatomic, copy, nullable) NSString *accessibilityLabel API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

@end

NS_ASSUME_NONNULL_END
