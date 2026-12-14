//
//  CPListItem.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <CarPlay/CPListItemTypes.h>
#import <CarPlay/CPPlaybackConfiguration.h>
#import <CarPlay/CPTemplate.h>

NS_ASSUME_NONNULL_BEGIN

@class CPListSection;

/**
 A selectable row in a list interface.

 A `CPListItem` object manages the content for a single row in a list interface. The row contains primary and secondary
 text elements and an image to describe one piece of your app’s content. For example, a row of this type might describe
 a single song, album, or playlist. CarPlay handles the presentation of the data you provide, adjusting the row’s layout
 automatically to accommodate additional elements such as an accessory or Now Playing indicator.

 Create one or more `CPListItem` objects when building the content for your list interface, and add them to a ``CPListSection``
 object. Specify the text and optional image and accessory information for your row initially, and add an optional ``handler``
 to respond when someone selects the row. If your row represents media content, you can also configure any playback-related
 information using the properties of this type. If you want to associate app-specific data with the row, put that content into
 the provided ``CPListItem/userInfo`` property.

 Use this type for simple lists in which each row corresponds to a single data item or selectable choice in your app. To build a more
 information-dense interface, create rows using the ``CPListImageRowItem`` type instead.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListItem : NSObject <CPSelectableListItem>

/**
 The standard image types a list item can display in its accessory region.

 Use these constants to set the value of a list item's ``CPListItem/accessoryType`` property. Assigning one of these
 values displays the specified image in the accessory region of the list item’s row. Choose an accessory type that provides
 relevant context about the item’s purpose. For example, display a disclosure indicator to signify that tapping the row takes
 the person to a new page of content.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
typedef NS_ENUM(NSInteger, CPListItemAccessoryType) {
    /**
     A value that indicates the list item has no standard accessory type.

     Specify this value when you don’t want to display an accessory image or when you want to display a custom image you provided.
     For more information, see ``CPListItem/accessoryType``.
     */
    CPListItemAccessoryTypeNone = 0,             // The list item will render without a trailing accessory, or using your custom image.
    
    /// A chevron image that signifies the item displays new content.
    CPListItemAccessoryTypeDisclosureIndicator,  // The list item will display a disclosure indicator on its trailing side.
    
    /// A cloud image that signifies the item contains cloud-based content.
    CPListItemAccessoryTypeCloud                 // The list item will display a cloud image on its trailing side, perhaps indicating remotely-available content.
};

/**
 The locations where a list item can display the Now Playing indicator.

 Use these constants to configure the ``CPListItem/playingIndicatorLocation`` property of the list item. When you set
 a list item's ``CPListItem/isPlaying`` property to `true`, CarPlay displays Now Playing information the item’s row and
 positions it according to the constant you specified.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
typedef NS_ENUM(NSInteger, CPListItemPlayingIndicatorLocation) {
    /// An option to display the Now Playing indicator on the leading edge of the list item’s row.
    CPListItemPlayingIndicatorLocationLeading = 0, // The list item will display its now playing indicator on the leading side.
    
    /// An option to display the Now Playing indicator on the trailing edge of the list item’s row.
    CPListItemPlayingIndicatorLocationTrailing,    // The list item will display its now playing indicator on the trailing side.
};

/**
 Creates a list item that displays an accessory beside its content.

 - Parameters:
     - text: The primary text to show in the list item’s row.
     - detailText: Secondary text to display below the primary text.
     - image: An image to display on the leading edge of the list item’s row. If the image originates from an asset catalog, CarPlay
        manages light and dark variants of your image and switches them when needed.
     - accessoryImage: An image to display on the trailing edge of the item’s row. Use this parameter to specify a custom accessory image.
        If you specify a value for the `accessoryType` parameter, set this parameter to `nil`.
     - accessoryType: The accessory that the list item displays in its trailing region. If you specify an image in the `accessoryImage` parameter,
        CarPlay ignores the value in this parameter and sets the ``CPListItem/accessoryType`` property to ``CPListItemAccessoryType/none``.

 If you create the images for the `image` and `accessoryImage` parameters from an asset catalog resource, CarPlay manages
 light and dark variants of your image and switches them when needed. Specify images with the dimensions listed in the ``CPListItem/maximumImageSize``
 property. If your image is smaller or larger than the maximum dimensions, CarPlay scales the image as needed to fit the space. If the image
 contains an animated sequence, CarPlay shows only the first image in the sequence.

 To determine the maximum pixel dimensions for images, multiply the value in the ``CPListItem/maximumImageSize`` property by the
 current scale factor for your CarPlay interface. Get the interface scale factor from the traits in the ``CPInterfaceController/carTraitCollection``
 property of your interface controller.
 */
- (instancetype)initWithText:(nullable NSString *)text
                  detailText:(nullable NSString *)detailText
                       image:(nullable UIImage *)image
              accessoryImage:(nullable UIImage *)accessoryImage
               accessoryType:(CPListItemAccessoryType)accessoryType API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Creates a list item with primary text, secondary text, and an image.

 - Parameters:
      - text: The primary text to show in the list item’s row.
      - detailText: Secondary text to display below the primary text.
     - image: An image to display on the leading edge of the list item’s row. If the image originates from an asset catalog, CarPlay
        manages light and dark variants of your image and switches them when needed. Specify images with the dimensions
        listed in the ``CPListItem/maximumImageSize`` property. If your image is smaller or larger than the maximum dimensions,
        CarPlay scales the image as needed to fit the space. Don't specify an image object with an animated sequence of images.
 - Returns: A newly initialized list item.
 */
- (instancetype)initWithText:(nullable NSString *)text
                  detailText:(nullable NSString *)detailText
                       image:(nullable UIImage *)image;

/**
 Creates a list item with primary and secondary text.

 - Parameters:
   - text: The primary text to show in the list item’s row.
   - detailText: Secondary text to display below the primary text.
 - Returns: A newly initialized list item.
 */
- (instancetype)initWithText:(nullable NSString *)text
                  detailText:(nullable NSString *)detailText;

/**
 A Boolean value that indicates whether the item is enabled.

 The default value of this property is `true`. Set the property to `false` to disable the item in your list interface. CarPlay doesn’t
 report interactions with disabled items and changes their appearance to reflect their disabled state.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled API_AVAILABLE(ios(15.0)) API_UNAVAILABLE(tvos);

/**
 The standard accessory type to display on the trailing edge of the list item.

 The value in this property determines whether to show a standard accessory image such as a disclosure chevron or a custom image
 you supply. When the value in this property is a value other than ``CPListItemAccessoryType/none``, the list item displays the
 specified standard accessory image. Setting the value to ``CPListItemAccessoryType/none`` displays the custom image in
 the ``CPListItem/accessoryImage`` property if you provided one; otherwise, the item omits the accessory image.
 */
@property (nonatomic, assign) CPListItemAccessoryType accessoryType API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 A Boolean value that indicates whether the list item displays an explicit content indicator.

 Set the value of this property to `true` to display an explicit content indicator next to the primary text. The default value
 of this property is `false`.
 */
@property (nonatomic, assign, getter=isExplicitContent) BOOL explicitContent API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The current playback progress for a media item.

 Set the value of this property to a floating-point value between `0.0` and `1.0`, with `0.0` indicating the start of playback
 and `1.0` indicating the end of playback.

 When the ``CPListItem/isPlaying`` property is `true`, CarPlay displays a progress bar and configures it with the value in
 this property. If you change the value of this property while the list item is visible, CarPlay updates the interface to reflect the new value.
 */
@property (nonatomic, assign) CGFloat playbackProgress API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 A Boolean value that indicates whether the list item displays the Now Playing indicator.

 Set this property to `true` to display the Now Playing indicator for the item. CarPlay places this indicator using the information in
 the ``CPListItem/playingIndicatorLocation`` property of the item. The default value of this property is `false`.
 */
@property (nonatomic, assign, getter=isPlaying) BOOL playing API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The placement of the Now Playing indicator in the list item’s row.

 When the ``CPListItem/isPlaying`` property is `true`, CarPlay displays the Now Playing indicator for the list item and places it
 according to the value in this property. The default value of this property is ``CPListItemPlayingIndicatorLocation/leading``.
 */
@property (nonatomic, assign) CPListItemPlayingIndicatorLocation playingIndicatorLocation API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The maximum dimensions for the list item images.

 This property contains the maximum permissible dimensions, in points, for the images in the ``CPListItem/image`` and
 ``CPListItem/accessoryImage`` properties. When creating images for your items, use this information to determine the
 maximum size of your images.

 To determine the maximum pixel dimensions for images, multiply the value in this property by the current scale factor for your
 CarPlay interface. Get the interface scale factor from the traits in the ``CPInterfaceController/carTraitCollection``
 property of your interface controller.
 */
@property (nonatomic, class, readonly) CGSize maximumImageSize API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

#pragma mark - Dynamic List Item Updates

/**
 Updates the secondary text of the list item.

 - Parameters:
   - detailText: The secondary text to display below the primary text in the list item’s row.
 */
- (void)setDetailText:(nullable NSString *)detailText API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Updates the leading image of the list item.

 - Parameters:
     - image: An image to display on the leading edge of the list item’s row. If the image originates from an asset catalog, CarPlay
        manages light and dark variants of your image and switches them when needed. Specify images with the dimensions listed in
        the ``CPListItem/maximumImageSize`` property. If your image is smaller or larger than the maximum dimensions, CarPlay scales
        the image as needed to fit the space. Don't specify an image object with an animated sequence of images.
 */
- (void)setImage:(nullable UIImage *)image API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The custom accessory image to display on the trailing edge of the list item.

 If the ``CPListItem/accessoryType`` property is set to ``CPListItemAccessoryType/none``, the list item displays the image
 in this property. If the value of this property is `nil`, the system omits the accessory image. To change the accessory image in this
 property, call the ``CPListItem/setAccessoryImage(_:)`` method.
 */
- (void)setAccessoryImage:(nullable UIImage *)accessoryImage API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Updates the primary text of the list item.

 - Parameters:
   - text: The primary text to show in the list item’s row.
 */
- (void)setText:(NSString *)text API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The closure to run when someone interacts with any part of the list item.

 After you create a `CPListItem`, set the value of this property to the closure you want CarPlay to run when someone interacts with it.
 Define your closure to return no value and receive the following parameters:

 * The item the person selected, which is typically a `CPListItem` object.
 * A completion closure to call when you finish processing the selection

 In your closure, perform any necessary work and call the provided completion closure. CarPlay runs the closure on your app’s main queue,
 so finish your tasks as quickly as possible. If you need to perform work that might take longer to finish, perform that work asynchronously
 or on a background queue to avoid blocking the main queue.

 As soon as you complete all your work, including any asynchronous work, call the provided completion closure to let CarPlay know you’re done.
 Until you run the completion closure, CarPlay displays an asynchronous progress indicator in your list item. Running the closure removes
 this indicator so that people know the task finished.

 The following example shows the handler for a list item that pushes a new page onto the app’s navigation stack. The parent type stores the
 current ``CPInterfaceController``  object in the `interfaceController` property and stores the template for the new page
 in the `newListPage` variable.

 ```swift
 myListItem.handler = { item, completion in
     guard self.interfaceController != nil else {
         completion()
         return
     }
             
     self.interfaceController!.pushTemplate(newListPage, animated: true) { displayed, error in
         let result = displayed ? "appeared" : "returned an error"
         Swift.print(“Page \(result)")
     }
     completion()
 }
 ```
 */
@property (nullable, nonatomic, copy) void (^handler) (id <CPSelectableListItem> item,
                                                       dispatch_block_t completionBlock) API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The primary text for the list item.

 CarPlay displays this text prominently in the row, starting at the leading edge. To change the value of this property after creating
 the list item, call the ``CPListItem/setText(_:)`` method.
 */
@property (nullable, nonatomic, copy, readonly) NSString *text;

/**
 App-specific data you associate with the item.

 Use this property to attach app-specific data to the list item. For example, you might attach the model object from your app that
 corresponds to the list item’s content. This information is just for your app, and CarPlay doesn’t use it. The default value
 of this property is `nil`.
 */
@property (nullable, nonatomic, strong) id userInfo;

/**
 The secondary text for the list item.

 CarPlay displays this text below the primary text with a less prominent font. To change the value of this property after creating
 the list item, call the ``CPListItem/setDetailText(_:)`` method.
 */
@property (nullable, nonatomic, copy, readonly) NSString *detailText;

/**
 The image to display on the leading edge of the cell.

 Use this property to access the image for your row. To change the value of this property after creating the list item, call
 the ``CPListItem/setImage(_:)`` method.

 If your image originates from an asset catalog, CarPlay manages light and dark variants of your image and switches
 them when needed. If the image is smaller or larger than the dimensions in the ``CPListItem/maximumImageSize`` property,
 CarPlay scales the image as needed to fit the space. Don't specify an image object with an animated sequence of images.

 To change the value of this property after creating the list item, call the ``CPListItem/setImage(_:)`` method.
 */
@property (nullable, nonatomic, strong, readonly) UIImage *image;

/**
 The custom accessory image to display on the trailing edge of the list item.

 If the ``CPListItem/accessoryType`` property is set to ``CPListItemAccessoryType/none``, the list item displays
 the image in this property. To change the accessory image in this property, call the ``CPListItem/setAccessoryImage(_:)`` method.
 */
@property (nullable, nonatomic, strong, readonly) UIImage *accessoryImage;

#pragma mark - Deprecated

/**
 If YES, a cell displaying this list item will render with a disclosure indicator
 in the trailing side of the cell.
 
 @note If set, this property takes precedence over showsCloudLabel.

 Defaults to NO.
 */
@property (nonatomic, readonly, assign) BOOL showsDisclosureIndicator API_DEPRECATED_WITH_REPLACEMENT("CPListItemAccessoryType", ios(12.0, 14.0));


/**
 If YES, a cell displaying this list item will render with an explicit label to the trailing edge of the text
 
 Defaults to NO.
 */
@property (nonatomic, assign) BOOL showsExplicitLabel API_DEPRECATED_WITH_REPLACEMENT("-explicitContent", ios(14.0, 14.0));

@end

@interface CPListItem (Deprecated)

/**
 Initialize a list item with text, detailtext, an image, and a disclosure indicator.

 @note The maximum size of the image is given by +[CPListItem maximumImageSize].
 
 @discussion To properly size your list images, your app should size them to the display scale of the car screen.
 See -[CPInterfaceController carTraitCollection].
 */
- (instancetype)initWithText:(nullable NSString *)text
                  detailText:(nullable NSString *)detailText
                       image:(nullable UIImage *)image
    showsDisclosureIndicator:(BOOL)showsDisclosureIndicator API_DEPRECATED_WITH_REPLACEMENT("initWithText:detailText:image:accessoryImage:accessoryType:", ios(12.0, 14.0));

@end

API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPListItem() <CPPlayableItem>

@end

NS_ASSUME_NONNULL_END
