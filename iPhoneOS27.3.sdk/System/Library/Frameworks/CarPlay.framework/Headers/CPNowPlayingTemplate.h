//
//  CPNowPlayingTemplate.h
//  CarPlay
//
//  Copyright © 2019 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CarPlay/CPTemplate.h>
#import <UIKit/UIKit.h>
#import <CarPlay/CPNowPlayingButton.h>
#import <CarPlay/CPNowPlayingMode.h>

NS_ASSUME_NONNULL_BEGIN

@class CPNowPlayingTemplate;

/**
 Methods for responding to interactions with buttons in the Now Playing template.

 If you enable the Album Artist or Up Next button in the Now Playing interface, use this protocol to respond to interactions with
 those buttons. Implement this protocol in one of your app’s custom objects, and register the object as an observer using the
 ``CPNowPlayingTemplate/add(_:)`` method of ``CPNowPlayingTemplate``. For each of the protocol’s methods,
 provide a response when someone interacts with the button. For example, when someone selects the Album Artist
 button, update your app’s interface to display the artist information for the currently playing item.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@protocol CPNowPlayingTemplateObserver <NSObject>
@optional

/**
 Tells the delegate that someone wants to view the Up Next content.

 - Parameters:
   - nowPlayingTemplate: The Now Playing template that originated the request.

 In your implementation of this method, push a ``CPListTemplate`` object onto your interface and fill it with the upcoming or
 queued content. Don’t push other types of templates.
 */
- (void)nowPlayingTemplateUpNextButtonTapped:(CPNowPlayingTemplate *)nowPlayingTemplate;

/**
 Tells the delegate that someone wants to view album artist information.

 - Parameters:
   - nowPlayingTemplate: The Now Playing template that originated the request.

 In your implementation of this method, present or push a new template to display content for the current album, playlist, or podcast.
 */
- (void)nowPlayingTemplateAlbumArtistButtonTapped:(CPNowPlayingTemplate *)nowPlayingTemplate;

@end

/**
 A shared system template that shows the currently selected audio content and offers controls to manage playback.

 Apps that play audio or video content update the `CPNowPlayingTemplate` to reflect their current and queued content.
 When visible, the default template layout shows information about the currently playing item and offers controls for someone
 to start and stop playback, play the next queued item, and manage other playback-related features. If your app manages sports
 content, you can change the layout to show team and score information for a live or prerecorded sporting event.

 Access the shared `CPNowPlayingTemplate` from the ``CPNowPlayingTemplate/shared`` property and configure it when
 your CarPlay app launches. You can push the Now Playing template onto your app’s navigation stack, but the system also displays it
 in other situations. For example, the Now Playing app shows the interface from the app responsible for the most recently played content.
 Configuring the template at launch time ensures it’s available when the system needs it. The actual configuration of the template depends
 on the features you support. If you support the Album Artist or Up Next buttons, call the ``CPNowPlayingTemplate/add(_:)`` method
 to register an observer to respond to interactions with those buttons.

 To provide the Now Playing interface with information about the media you’re playing, play your media using the types of the
 <doc://com.apple.documentation/documentation/mediaplayer> and <doc://com.apple.documentation/documentation/avkit>
 frameworks. Each framework has its own form of Now Playing support, which CarPlay uses to populate the template. For example, a
 type like <doc://com.apple.documentation/documentation/mediaplayer/mpmusicplayercontroller> manages a queue
 of songs to play, and communicates the current and next song directly to the Now Playing interface. CarPlay also starts and stops
 playback and performs other media-related tasks using the framework types.

 When designing your interface hierarchy, you typically don’t push other templates on top of the Now Playing interface. However, if you
 support the Up Next button, you can push a list template with the queued items on top of the `CPNowPlayingTemplate` type.
 Don’t push other types of templates.

 > Note: Audio, video, communication, and public safety apps can display the Now Playing template.
 You can’t use this template from other types of apps.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingTemplate : CPTemplate

/**
 The shared Now Playing template for you to configure and display.

 Use this property to access the singleton `CPNowPlayingTemplate` object and configure it. At launch time, configure this
 instance and register an observer to support features like the Album Artist and Up Next button. While your app is running, you
 can present the template directly from your interface to reflect the currently playing item. For example, if someone plays
 an album, you might show this interface so the person can monitor playback and see upcoming tracks. The system can also
 present your app's shared Now Playing interface from the Now Playing app.
 */
@property (nonatomic, strong, class, readonly) CPNowPlayingTemplate *sharedTemplate;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 Registers an observer to handle events related to the Now Playing interface.

 - Parameters:
   - observer: An object that implements the ``CPNowPlayingTemplateObserver`` protocol.

 Call this method if your app supports the Album Artist or Up Next buttons in the Now Playing interface. The template directs
 interactions with these buttons to all registered observers.
 */
- (void)addObserver:(id <CPNowPlayingTemplateObserver>)observer;

/**
 Unregisters an observer and stops it from receiving events related to the Now Playing interface.

 - Parameters:
   - observer: An object you previously registered as an observer.

 Call this method to remove an observer object you previously registered with a call to the ``CPNowPlayingTemplate/add(_:)`` method.
 */
- (void)removeObserver:(id <CPNowPlayingTemplateObserver>)observer;

/**
 Additional app-specific playback controls to display in the lower region of the Now Playing interface.

 This property contains the buttons for any additional features your app supports during playback. The template places the
 buttons in the lower region of the interface starting at the leading edge, and displays them in the same order as they appear in the array.

 The default value of this property is an empty array. To specify buttons for your interface, call the
 ``CPNowPlayingTemplate/updateNowPlayingButtons(_:)`` method. For example, you might include buttons to shuffle
 the queued songs, repeat songs, or change the playback rate.
 */
@property (nonatomic, strong, readonly) NSArray<__kindof CPNowPlayingButton *> *nowPlayingButtons;

/**
 A Boolean value that indicates whether the Now Playing interface displays the Up Next button.

 When the value of this property is `true`, the Now Playing interface displays an Up Next button in the upper-right corner of the
 Now Playing interface. This button provides access to content that’s queued and ready for playback. The default value of this
 property is `false`.

 If you set this property to `true`, add an observer object to the Now Playing template. When someone taps the Up Next button,
 the template calls your observer’s  ``CPNowPlayingTemplateDelegate/nowPlayingTemplateUpNextButtonTapped(_:)``
 method to notify you of the interaction.
 */
@property (nonatomic, assign, getter=isUpNextButtonEnabled) BOOL upNextButtonEnabled;

/**
 A Boolean value that indicates whether the app supports the mini-player interface.

 When the Now Playing template isn’t visible, the system adds a mini-player interface to the navigation bar of your app’s other templates.
 This interface summarizes the currently playing content and offers a way to start and stop playback, change tracks, and navigate back
 to the Now Playing interface. If your app has its own compact interface for currently playing content, you can set this property to
 `false` to disable the system-provided miniature interface. The default value of this property is `true`, which displays the mini-player
 interface in your other templates.
 */
@property (nonatomic, assign) BOOL allowsMiniPlayer API_AVAILABLE(ios(27.0)) API_UNAVAILABLE(tvos);

/**
 The text to display in the Up Next button.

 Set this property to the text you want to display in the Up Next button of the Now Playing interface. When the
 ``CPNowPlayingTemplate/isUpNextButtonEnabled`` property is `true`, the system displays the button and sets its title to
 the provided text. If you don’t specify a value for this property, the system supplies a default value for the button title.
 */
@property (nonatomic, copy) NSString *upNextTitle;

/**
 A Boolean value that indicates whether the album and artist information is a tappable button.

 The Now Playing interface displays album and artist information above the playback controls. When the value of this property is `true`,
 the interface displays this information using a button that makes the content interactive. When the value of this property is `false`,
 the system displays the album and artist information as static text. The default value of this property is `false`.

 If you set this property to `true`, add an observer object to the Now Playing template. When someone taps the Up Next button, the
 template calls your observer’s  ``CPNowPlayingTemplateDelegate/nowPlayingTemplateAlbumArtistButtonTapped(_:)``
 method to notify you of the interaction.
 */
@property (nonatomic, assign, getter=isAlbumArtistButtonEnabled) BOOL albumArtistButtonEnabled;

/**
 Updates the app-specific playback controls that appear in the lower region of the Now Playing interface.

 - Parameters:
   - nowPlayingButtons: The array of buttons to display. Specify a maximum of five buttons in this array, and specify the
        buttons in the order you want them to appear.

 The template arranges the buttons in the same order as they appear in the array, starting from the leading edge of the interface.
 */
- (void)updateNowPlayingButtons:(NSArray <__kindof CPNowPlayingButton *> *)nowPlayingButtons;

/**
 The type that determines the layout of the Now Playing interface.

 The default value of this property is the ``CPNowPlayingMode/default`` type, which configures the Now Playing interface to
 display audio-related content. To change the interface layout, assign a different type to this property. For example, to display sports
 information, assign a ``CPNowPlayingModeSports`` type with the information you want to display.
 */
@property (nonatomic, strong, nullable) CPNowPlayingMode *nowPlayingMode API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos);

@end

NS_ASSUME_NONNULL_END
