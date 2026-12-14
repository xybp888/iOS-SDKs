//
//  CPNowPlayingButton.h
//  CarPlay
//
//  Copyright © 2019 Apple Inc. All rights reserved.
//

#import <CarPlay/CPTemplate.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 The dimensions for images in custom buttons.

 This constant specifies the expected dimensions for images you use with a ``CPNowPlayingImageButton`` object.
 The image dimensions are in points. To get the image dimensions in pixels, multiple the width and height values by the
 current display scale from the vehicle’s trait collection. You can get the current traits from the
 ``CPInterfaceController/carTraitCollection`` property of your interface controller.
 */
extern CGSize const CPNowPlayingButtonMaximumImageSize;

/**
 The abstract base class for buttons in the Now Playing interface.

 `CPNowPlayingButton` is an abstract base class that provides common behavior for buttons you add to a
 ``CPNowPlayingTemplate`` object. Don’t instantiate this class directly or define any custom subclasses. Instead, use
 the properties of this class to affect the behavior of concrete subclasses such as ``CPNowPlayingImageButton``
 or ``CPNowPlayingShuffleButton``.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingButton : NSObject <NSSecureCoding>

+ (instancetype)new NS_UNAVAILABLE;
- (instancetype)init NS_UNAVAILABLE;

/**
 Creates a button and sets its action to the provided handler.

 - Parameters:
     - handler: The handler to run when someone interacts with the button. This closure takes the button as a parameter and returns no value.
 - Returns: An initialized button.

 When you instantiate a concrete subclass of ``CPNowPlayingButton``, use this initializer to specify the code to run when
 someone interacts with the button.
 */
- (instancetype)initWithHandler:(void (^ _Nullable)(__kindof CPNowPlayingButton *))handler;

/**
 A Boolean value that indicates whether the button is enabled.

 When the value of this property is `true`, CarPlay draws the button with an enabled appearance and reports interactions to the handler you
 provided at initialization time. When the value of this property is `false`, CarPlay draws the button with a dimmed appearance and doesn’t
 report interactions. The default value of this property is `true`.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled;

/**
 A Boolean value that indicates the selected state of a custom button.

 Use this property in ``CPNowPlayingImageButton`` objects to change the selected state of your button. Setting this property
 to `true` draws the button with a selected appearance. Setting the property to `false` draws the button with its unselected appearance.
 The default value of this property is `false`.

 > Note: You can’t change the selected state of system-provided button types such as ``CPNowPlayingShuffleButton`` or
 ``CPNowPlayingRepeatButton``. Those buttons manage their own selected state and ignore any attempts to change this value.
 */
@property (nonatomic, assign, getter=isSelected) BOOL selected;

@end

/**
 A button for toggling shuffle mode on and off.

 Include the `CPNowPlayingShuffleButton` in your Now Playing template if your app supports different shuffle modes.
 The system provides the appearance of the button and automatically updates the appearance in response to interactions.
 You use the button to update your app’s behavior when someone enables or disables shuffle mode.

 Create the button and add it as one of the ``CPNowPlayingTemplate/nowPlayingButtons`` in your Now Playing template.
 At creation time, provide a handler you want the system to call when someone interacts with the button, and use your handler
 to enable and disable shuffle mode for your app’s playback queue.

 > Note: CarPlay uses the shared <doc://com.apple.documentation/documentation/mediaplayer/mpremotecommandcenter>
 object to observe changes to shuffle mode and update the button’s appearance. If your app supports the command center object,
 provide the same behavior in your button’s handler as you provide for the
 <doc://com.apple.documentation/documentation/mediaplayer/mpchangeshufflemodecommand> type.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingShuffleButton : CPNowPlayingButton
@end

/**
 A button for adding the current item to a collection, such as the person’s library.

 Include the `CPNowPlayingAddToLibraryButton ` in your Now Playing template if your app supports adding items to playlists
 or other collections. The system provides the appearance of the button. Respond to button interactions by adding the item to the
 appropriate collection in your app.

 Create the button and add it as one of the ``CPNowPlayingTemplate/nowPlayingButtons`` in your Now Playing template.
 At creation time, provide a handler you want the system to call when someone interacts with the button, and use your handler
 to update your app’s data structures.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingAddToLibraryButton : CPNowPlayingButton
@end

/**
 A button for displaying additional playback options.

 Include a `CPNowPlayingMoreButton` object in your Now Playing template if your app can display additional options.
 The system provides the appearance of the button, and you provide the button’s response in a custom handler. Use your handler
 to display additional content relevant to your app. For example, if your app is playing a podcast, you might display information
 about the podcast using an alert template.

 Create the button and add it as one of the ``CPNowPlayingTemplate/nowPlayingButtons`` in your Now Playing template.
 At creation time, provide the handler you want the system to call when someone interacts with the button.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingMoreButton : CPNowPlayingButton
@end

/**
 A button for changing the playback rate of the media.

 Include the `CPNowPlayingRepeatButton ` in your Now Playing template if your app supports different playback rates for
 content. The system provides the appearance of the button and automatically updates the appearance to reflect the playback rate
 of the current media file. When someone interacts with the button, respond by changing the playback rate programmatically from your app.

 Create the button and add it as one of the ``CPNowPlayingTemplate/nowPlayingButtons`` in your Now Playing template.
 At creation time, provide a handler you want the system to call when someone interacts with the button, and use your handler
 to change the current playback speed.

 > Note: CarPlay uses the shared <doc://com.apple.documentation/documentation/mediaplayer/mpremotecommandcenter>
 object to observe changes to the playback rate and update the button’s appearance. If your app supports the command center object,
 provide the same behavior in your button’s handler as you provide for the
 <doc://com.apple.documentation/documentation/mediaplayer/mpchangeplaybackratecommand> type.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingPlaybackRateButton : CPNowPlayingButton
@end

/**
 A button for cycling through the available repeat modes.

 Include the `CPNowPlayingRepeatButton ` in your Now Playing template if your app supports repeating one or more tracks
 in the queue. The system provides the appearance of the button and automatically updates the appearance in response to interactions.
 You use the button to update your app’s behavior when someone changes the repeat mode.

 Create the button and add it as one of the ``CPNowPlayingTemplate/nowPlayingButtons`` in your Now Playing template.
 At creation time, provide a handler you want the system to call when someone interacts with the button, and use your handler to
 update the repeat mode for your app’s playback queue.

 > Note: CarPlay uses the shared <doc://com.apple.documentation/documentation/mediaplayer/mpremotecommandcenter>
 object to observe changes to repeat mode and update the button’s appearance. If your app supports the command center object,
 provide the same behavior in your button’s handler as you provide for the
 <doc://com.apple.documentation/documentation/mediaplayer/mpchangerepeatmodecommand> type.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingRepeatButton : CPNowPlayingButton
@end

/**
 A custom Now Playing button that displays an image.

 Use a `CPNowPlayingImageButton` object to add custom actions to the Now Playing interface. This button type displays the
 image you provide and calls your handler in response to interactions. The system displays your image with a tint color, so specify
 images with a single color for the best results.

 Create the button and add it as one of the ``CPNowPlayingTemplate/nowPlayingButtons`` in your Now Playing template.
 Create this type of button only for custom actions, and don’t use it to replicate the behavior of system-provided types like
 ``CPNowPlayingShuffleButton`` or ``CPNowPlayingRepeatButton``.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingImageButton : CPNowPlayingButton

/**
 Creates a button with the specified image and handler.

 - Parameters:
     - image: The image to display for the button. Specify an SF Symbol or an image with the dimensions in
        ``CPNowPlayingButtonMaximumImageSize``. This method scales images to the expected dimensions
        as needed. If you specify an animated image, the system uses only the first image in the animation sequence.
     - handler: The handler to run when someone interacts with the button. This closure takes the button as a parameter and returns no value.
 - Returns: An initialized image button.

 When calculating the size of your image, multiply the dimensions in ``CPNowPlayingButtonMaximumImageSize`` by the current
 display scale to get the image size in pixels. You can retrieve the current display scale from the vehicle’s trait collection, which you get
 from the ``CPInterfaceController/carTraitCollection`` property of your interface controller.
 */
- (instancetype)initWithImage:(UIImage *)image
                      handler:(void (^ _Nullable)(__kindof CPNowPlayingButton *))handler;

/**
 The image to display for the button.

 If you specified an image with a width and height of zero, the system displays a placeholder image instead.
 */
@property (nullable, nonatomic, readonly, strong) UIImage *image;

@end

NS_ASSUME_NONNULL_END
