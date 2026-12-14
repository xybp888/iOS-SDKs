//
//  CPPlaybackConfiguration.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <CarPlay/CPTemplate.h>
#import <CoreGraphics/CoreGraphics.h>
#import <CoreMedia/CoreMedia.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 Constants that specify the presentation style for the media of a selected item.

 These constants specify the presentation style to apply to media items in a list when someone selects them. The system can
 present system media interfaces automatically in response to interactions. For example, when someone selects an audio item,
 the system can show your app’s Now Playing interface and configure it to display the item. If you prefer to present your app’s
 media interface, choose the ``CPPlaybackConfiguration/Presentation/none`` option and configure the interface
 using your custom code.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
typedef NS_ENUM(NSInteger, CPPlaybackPresentation) {
    /**
     An option to handle media selections from your app.

     When someone selects an item, the system doesn’t provide an automatic response. Use your app’s handler code to
     display the appropriate interface and begin playback of the item.
     */
    CPPlaybackPresentationNone = 0, // Playback will not present directly from selection of this item
    
    /**
     An option to display the Now Playing interface automatically and configure it with the item.

     When someone selects the item, the system automatically displays your app’s shared ``CPNowPlayingTemplate`` object.
     You don't need to push the ``CPNowPlayingTemplate`` object programmatically from your app when someone selects the item.
     */
    CPPlaybackPresentationAudio,    // Show now playing
    
    /**
     An option to display the system video player automatically if it’s available and supported.

     If video playback isn’t available, the system displays your app’s shared ``CPNowPlayingTemplate`` instead. You don't need to push the
     ``CPNowPlayingTemplate`` object programmatically from your app in response to the item’s selection.
     */
    CPPlaybackPresentationVideo     // Present video if available, otherwise show now playing
} NS_SWIFT_NAME(CPPlaybackConfiguration.Presentation);

/**
 The action to perform when someone selects the item.

 These constants specify the automatic actions the system can take when someone selects media items in a list. These actions
 offer a convenient way to start, stop, or restart playback of an item when someone selects it in your app’s interface. If you prefer
 to handle these actions yourself, choose the ``CPPlaybackConfiguration/Action/none`` option and use your app’s
 code to manage playback.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
typedef NS_ENUM(NSInteger, CPPlaybackAction) {
    /// An option to do nothing when someone selects the item.
    CPPlaybackActionNone = 0,   // No representation of playback action for this item
    
    /// An option to start or resume playback.
    CPPlaybackActionPlay,       // Start or resume playback
    
    /// An option to pause playback.
    CPPlaybackActionPause,      // Pause playback
    
    /// An option to start playback of the item from the beginning.
    CPPlaybackActionReplay      // Replay content from the beginning
} NS_SWIFT_NAME(CPPlaybackConfiguration.Action);

/**
 Media metadata you add to audio or video items to support automatic system behaviors.

 When your app displays audio or video content in a list, create `CPPlaybackConfiguration` objects for your list’s rows
 and row elements to enable automatic system behaviors. Specifically, the system can display playback progress as part of
 your row or row element’s content. When someone interacts with the item, the system can also display the relevant system
 interface and automatically start playing the media item. Specify the behaviors you want individually for each item in your list.

 Create an instance of this class for each row or row element in your interface that contains playable audio or video content.
 For each instance you create, enable the behaviors you want and assign the instance to the ``CPPlayableItem/playbackConfiguration``
 property of the item. You can assign playback configuration objects to ``CPListItem`` objects, to instances of the
 system-defined ``CPListImageRowItem`` subclasses, and to the ``CPListTemplateDetailsHeader`` type. If you don’t provide
 a `CPPlaybackConfiguration` object for an item, the system doesn’t provide any automatic behaviors for it.
 
 > Note: To determine if video playback is available, check the ``CPSessionConfiguration/videoPlaybackSupported`` property
 of the session configuration object.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPPlaybackConfiguration : NSObject <NSCopying, NSSecureCoding>

/**
 Creates a playback configuration object with the specified presentation style, playback action, and media details.

 - Parameters:
     - preferredPresentation: The preferred way to present the media when someone selects it. The system can configure a playback
        interface automatically, or you can present the interface yourself.
     - playbackAction: The action to take when someone selects the item.
     - elapsedTime: The elapsed playback time for the media. This parameter indicates at which point to start playing the media.
     - duration: The duration of the media content in seconds. Specify `0` if the duration is unknown or unavailable. For example,
        you might specify `0` for live-streaming content.
 - Returns: An initialized configuration object.
 */
- (instancetype)initWithPreferredPresentation:(CPPlaybackPresentation)preferredPresentation
                               playbackAction:(CPPlaybackAction)playbackAction
                                  elapsedTime:(CMTime)elapsedTime
                                     duration:(CMTime)duration API_AVAILABLE(ios(26.4));

/**
 The preferred presentation behavior when someone selects the media item.

 When someone selects a media item, this property tells the system whether to update the app’s interface automatically to reflect
 the selection. For example, when someone selects an audio file, the system can display the app’s shared ``CPNowPlayingTemplate``
 interface automatically. If the value of this property is ``CPPlaybackConfiguration/Presentation/none``, the system
 doesn’t provide any automatic behavior and your app is responsible for updating its interface.
 */
@property(nonatomic, assign, readonly) CPPlaybackPresentation preferredPresentation API_AVAILABLE(ios(26.4));

/**
 The action to perform on the media item when someone selects it.

 When someone selects an item, this property tells the system whether to begin playing the item. You can direct the system to play or
 pause the item, play the item from the beginning, or do nothing.
 */
@property (nonatomic, assign, readonly) CPPlaybackAction playbackAction API_AVAILABLE(ios(26.4));

/**
 The elapsed time since the start of playback.

 For a paused item, this value represents the amount of the media file already played. For live-streamed content, this value might
 represent the amount of time from the beginning of the event or the point at which someone joined the stream. The system uses
 this value and the value in the ``CPPlaybackConfiguration/duration`` property to determine the playback progress.
 */
@property (nonatomic, assign, readonly) CMTime elapsedTime API_AVAILABLE(ios(26.4));

/**
 The duration of the media file in seconds.

 The system uses this value and the value in the ``CPPlaybackConfiguration/elapsedTime`` property to determine the
 playback progress. If the duration of the media file is unknown or unavailable, the value of this property is `0`. For example, the
 value is typically `0` for live-streaming content.
 */
@property (nonatomic, assign, readonly) CMTime duration API_AVAILABLE(ios(26.4));

@end

/**
 An interface that adds media-based metadata to items with audio or video content.

 In list interfaces, row and row elements adopt this protocol to support audio and video content. This protocol allows items to
 display playback progress, and it allows the system to perform automatic actions on your app’s behalf. For example, the system
 can open the appropriate player interface and automatically start playing an item in response to interactions. These behaviors
 improve the experience of viewing media in CarPlay and minimize the amount of code you need to provide.

 Don’t adopt this protocol in custom types you define. The system uses this protocol only with the following types:

 * ``CPListItem``
 * ``CPListImageRowItem``
 * ``CPListTemplateDetailsHeader``

 When creating a list interface with the above items, configure the playback configuration data for each item. This data includes
 the item’s duration and elapsed time. It also includes the actions you want the system to perform automatically.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@protocol CPPlayableItem <NSObject>

/**
 The media-related metadata to associate with the item.

 Assign a value to this property to associate media-related metadata with an item. The default value of this property is `nil`.
 */
@property (nonatomic, copy, nullable) CPPlaybackConfiguration *playbackConfiguration API_AVAILABLE(ios(26.4));

@end

NS_ASSUME_NONNULL_END
