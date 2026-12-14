//
//  CPNowPlayingMode.h
//  CarPlay
//
//  Copyright © 2024 Apple Inc. All rights reserved.
//

#import <CarPlay/CPTemplate.h>
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 A type that defines the appearance and layout of the Now Playing interface.

 Use the `CPNowPlayingMode` type to retrieve the default mode for the Now Playing interface. The default mode specifies
 a layout suitable for showing the currently playing audio track from a playlist. For example, it shows the track title, artist information,
 album artwork, and any custom controls to manage playback behaviors.

 You don’t create an instance of this class directly. When you need to return the Now Playing interface to the default mode,
 retrieve the ``CPNowPlayingMode/default`` object and assign it to the ``CPNowPlayingTemplate/nowPlayingMode``
 property of the Now Playing template. Return the interface to the default mode when you’re not actively using a different mode.
 For example, a sports app might return the interface to the default mode after a match finishes.
 */
API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingMode : NSObject <NSSecureCoding>

/**
 The default appearance and layout for the Now Playing interface.

 This mode shows the currently playing audio track, either on its own or as part of a playlist. With this layout, you
 specify artist, album, and track information for the current content. You can also add buttons for playlist-related behaviors
 such as shuffle and repeat modes.

 If you change the mode of the Now Playing interface, return the interface to the default mode after the sporting event ends.
 */
@property (nonatomic, class, readonly) CPNowPlayingMode *defaultNowPlayingMode;

@end

@class CPNowPlayingSportsClock;
@class CPNowPlayingSportsTeam;
@class CPNowPlayingSportsTeamLogo;
@class CPNowPlayingSportsEventStatus;

/**
 A mode that manages the sporting event details to display in the Now Playing interface.

 The `CPNowPlayingModeSports` type reconfigures the Now Playing interface to display information from a sporting event.
 This type is for apps that want to show information about the sporting event while they play event-related audio. When you apply
 this mode to your app’s ``CPNowPlayingTemplate`` object, the Now Playing interface displays match information you specify
 instead of information about the current audio track. For example, while your app plays audio for a football match, the interface
 displays the team names and logos, the current score, and the elapsed or remaining time.

 At the start of a sporting event, create an instance of this type and configure it with the team information and other event details.
 To display the information, assign your `CPNowPlayingModeSports` object to the ``CPNowPlayingTemplate/nowPlayingMode``
 property of your app’s ``CPNowPlayingTemplate`` object. As the event progresses, update the team and event information to
 reflect changes to the score or match state. For example, update the game clock information when gameplay pauses or resumes.
 When the match ends, restore the ``CPNowPlayingMode/default`` mode to the ``CPNowPlayingTemplate``
 object to return the interface to its standard configuration.

 Play audio or video for a match using the <doc://com.apple.documentation/documentation/mediaplayer> or
 <doc://com.apple.documentation/documentation/avkit> framework. Each framework has its own form of Now Playing support,
 which CarPlay uses to manage interactions with the controls of the Now Playing interface.
 */
API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingModeSports : CPNowPlayingMode <NSSecureCoding>

/**
 Creates an object with information about a sporting event and the teams playing.

 - Parameters:
     - leftTeam: The visiting team information to display on the left side of the display.
     - rightTeam: The home team information to display on the right side of the display.
     - eventStatus: The current state of the match. Specify the match clock information and match-specific details. For example,
        a baseball game might display the inning number, the current runner positions, the number of outs, and the number
        of balls and strikes for the current batter.
     - backgroundArtwork: An image to display behind the match information. Specify an image that is 500 by 500 points in size.
        CarPlay scales images to the expected size.
 - Returns: An initialized sports mode object.

 After creating this object, assign it to the ``CPNowPlayingTemplate/nowPlayingMode`` property of your app’s
 ``CPNowPlayingTemplate`` object to display the information.
 */
- (instancetype)initWithLeftTeam:(CPNowPlayingSportsTeam *)leftTeam
                       rightTeam:(CPNowPlayingSportsTeam *)rightTeam
                     eventStatus:(nullable CPNowPlayingSportsEventStatus *)eventStatus
               backgroundArtwork:(nullable UIImage *)backgroundArtwork;

/**
 Team-specific details to display on the left side of the Now Playing interface.

 This property displays information about the team, including its name, logo artwork, and the team’s current points. CarPlay displays
 this information on the left side of the display, even for right-to-left languages and right-hand-drive vehicles. Typically, the
 visiting team appears on the left side and the home team appears on the right side of the display.
 */
@property (nonatomic, strong, readonly) CPNowPlayingSportsTeam *leftTeam;

/**
 Details for the team that appears on the right side of the display.

 This property displays information about a team, including its name, logo artwork, and the team’s current points. CarPlay displays
 this information on the right side of the display, even for right-to-left languages and right-hand-drive vehicles. Typically, the
 visiting team appears on the left side and the home team appears on the right side of the display.
 */
@property (nonatomic, strong, readonly) CPNowPlayingSportsTeam *rightTeam;

/**
 Match details to display in the center of the Now Playing interface.

 Use this property to get details about the playing of the match. For example, a baseball game might display the inning number,
 the current runner positions, the number of outs, and the number of balls and strikes for the current batter.
 */
@property (nonatomic, strong, nullable, readonly) CPNowPlayingSportsEventStatus *eventStatus;

/**
 The image to display behind the match information.

 This property stores the image at the expected size, which is 500 by 500 points. A gradient or crossfade image works
 best for backgrounds, especially when it includes the primary colors of the competing teams.
 */
@property (nonatomic, copy, nullable, readonly) UIImage *backgroundArtwork;

@end

/**
 A type that specifies team-specific details, including the name, standings, and current score in the match.

 A `CPNowPlayingSportsTeam` object manages the details for one of the opponents in a match. This type stores team-specific
 information, such as the team’s name, logo artwork, their standings, and whether it’s a person’s favorite team. This type also
 stores the current score for the team, which you update each time the team scores. CarPlay displays team information prominently
 in the Now Playing interface on the left or ride side of the display.

 At the start of a match, create two `CPNowPlayingSportsTeam` objects and fill them with information about the opposing teams.
 To display the team information in the Now Playing interface, create a ``CPNowPlayingModeSports`` object, initialize it with
 the teams you created, and assign it to the ``CPNowPlayingTemplate/nowPlayingMode`` property of the shared
 ``CPNowPlayingTemplate`` object. When the score changes during the match, recreate the team objects with the new score
 values and update the object in the ``CPNowPlayingTemplate/nowPlayingMode`` property.
 */
API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingSportsTeam : NSObject <NSSecureCoding>

/**
 Creates an object using a team's name, logo, and other information.

 - Parameters:
     - name: The name of the team. Specify the name as a string localized for the current language settings.
     - logo: The team’s logo information. Specify an image or a text abbreviation people can use to identify the team.
     - teamStandings: Additional information about the team. Specify the team’s win-loss record, the team standings, or other
        relevant statistics. The amount of text CarPlay can display depends on the vehicle, but is typically no more than 15 to 20 characters.
     - eventScore: The team’s current score. The amount of text you can display depends on the vehicle, but limit strings to no more than
        three to five characters.
     - possessionIndicator: An image to indicate the team has possession of the ball. If the team isn’t in possession of the ball, or the sport
        doesn’t support the concept of possession, specify `nil`.
     - favorite: `true` if the person marked this as one of their favorite teams. Specify `false` if the team isn’t one of the person’s
        favorites or if your app doesn’t support this information. Set the value of this property based on data you manage for a person’s favorite teams.
 - Returns: An initialized team object to display in the Now Playing interface.
 */
- (instancetype)initWithName:(NSString *)name
                        logo:(CPNowPlayingSportsTeamLogo *)logo
               teamStandings:(nullable NSString *)teamStandings
                  eventScore:(NSString *)eventScore
         possessionIndicator:(nullable UIImage *)possessionIndicator
                    favorite:(BOOL)favorite;

/**
 The localized name of the team.

 CarPlay displays this string with the team logo in the Now Playing interface.
 */
@property (nonatomic, copy, readonly) NSString *name;

/**
 The logo information for the team.

 Logo information can include either an image with the team’s logo or an abbreviation of the team’s name.
 */
@property (nonatomic, copy, readonly) CPNowPlayingSportsTeamLogo *logo;

/**
 Team-specific information to display with the team’s name and logo.

 This property stores additional team-specific information that people might find interesting. For example, it can display
 the team’s win-loss record, their standings in the league, or other relevant statistics. The amount of text CarPlay can show
 depends on the display, but is typically no more than 15 to 20 characters.
 */
@property (nonatomic, copy, nullable, readonly) NSString *teamStandings;

/**
 The number of points or current score for the team.

 The amount of text CarPlay can show depends on the available space, but is typically no more than three to five characters.
 */
@property (nonatomic, copy, readonly) NSString *eventScore;

/**
 An optional image to display next to the team in possession of the ball.

 For sports that have a concept of possession, this property stores the image to display next to the team in possession
 of the ball. For example, one team in American football has possession of the ball and drives toward the goal while the other team
 plays defense. This property can be `nil` if the sport doesn’t have the concept of possession, or if displaying an indicator doesn’t make sense.
 */
@property (nonatomic, copy, nullable, readonly) UIImage *possessionIndicator;

/**
 A Boolean value that indicates whether the team is one of the person’s favorites.

 When the value of this property is `true`, CarPlay displays a star next to the team information.
 */
@property (nonatomic, assign, readonly, getter=isFavorite) BOOL favorite;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 A type that manages match-focused information, including the event clock.

 A `CPNowPlayingSportsEventStatus` object contains information that isn’t tied to a particular team. You specify this
 content using a combination of text and images, so it can be anything that’s relevant for the sport. For example, a baseball game
 might display the inning information, the bases that have runners, the number of outs, and the number of balls and strikes for
 the current batter. CarPlay displays this information in the center area of the Now Playing interface between the team details.

 Create a `CPNowPlayingSportsEventStatus` object during the creation of match-related content for the Now Playing interface.
 Use the object you create to initialize the ``CPNowPlayingModeSports`` objects you assign to the ``CPNowPlayingTemplate/nowPlayingMode``
 property of the shared ``CPNowPlayingTemplate`` object. During the course of the event, update the information in this
 object as needed to reflect changes. For example, update the inning information in a baseball match, or update the clock information
 when the play clock pauses and resumes.
 */
API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingSportsEventStatus : NSObject <NSSecureCoding>

/**
 Creates an event status object from information you provide.

 - Parameters:
     - eventStatusText: An array of up to three strings. The system displays the strings in the center of the Now Playing interface,
        stacking them vertically with the first string in the array at the top. If you specify more than three strings, the interface displays
        only the first three in the array. Specify `nil` if you don’t want to display any additional strings.
     - eventStatusImage: An image to display above the event status text. Specify an image that is 30 by 30 points in size. For example,
        a baseball app might display an image that shows which bases have runners. Specify `nil` if you don’t want to display an image.
     - eventClock: The current event clock information. You can specify a clock that counts up or down from an initial value. When the clock
        is running, CarPlay increments or decrements the clock value automatically. Specify a new clock object only when there's a pause or
        resumption in gameplay, or to adjust the current clock time. Specify `nil`if the sport doesn’t use an event clock.

 If the `eventClock` parameter has a valid value, CarPlay displays the clock information next to the first string from the `eventStatusText`
 array, using the same font for both. For sports with an event clock, choose an initial string that makes sense for the event. For example, you
 might specify the current period of a basketball or hockey game in this string.
 */
- (instancetype)initWithEventStatusText:(nullable NSArray <NSString *> *)eventStatusText
                       eventStatusImage:(nullable UIImage *)eventStatusImage
                             eventClock:(nullable CPNowPlayingSportsClock *)eventClock;

/**
 One to three strings you use to convey event-related details in the Now Playing interface.

 If the array contains more than three strings, CarPlay displays only the first three. If the sport has an event clock, CarPlay combines the
 clock information with the first string in this array before displaying it. In that situation, choose an initial string that combines well with the
 event. For example, specify a string with the current period of a basketball or hockey game.
 */
@property (nonatomic, copy, nullable, readonly) NSArray <NSString *> *eventStatusText;

/**
 The clock information you provided for the event.

 If you specify clock information for the event, CarPlay combines the current clock time with the first string from the
 ``CPNowPlayingSportsEventStatus/eventStatusText`` property.
 
 CarPlay increments and decrements the clock value once a second. You don’t have to
 update the clock information manually. However, CarPlay doesn’t make the incremented or decremented value available to your app.
 Initialize new ``CPNowPlayingSportsClock`` objects from actual game data when a game pauses or resumes to ensure the content
 synchronizes.
 */
@property (nonatomic, copy, nullable, readonly) CPNowPlayingSportsClock *eventClock;

/**
 An image you use to convey event-related details in the Now Playing interface.

 CarPlay displays this image above the strings in the `eventStatusText` property. Use the image to convey information graphically.
 For example, you might use the image to show the positions of runners in a baseball game. If the property is `nil`, CarPlay doesn’t display
 an image. */
@property (nonatomic, copy, nullable, readonly) UIImage *eventStatusImage;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 A type that specifies the elapsed or remaining time in a match and the state of the clock.

 Use a `CPNowPlayingSportsClock` object to specify clock-related information for the current section of a sporting event. Clocks in
 sporting events either count up to reflect the elapsed time of the match or count down to indicate the amount of time remaining. For example,
 the clock in a hockey game counts down from an initial value of 20 minutes.

 Create a `CPNowPlayingSportsClock` object with the initial time information when configuring the Now Playing interface. Create additional
 instances throughout the match when gameplay pauses or resumes, or when you need to adjust the time on the clock. Assign your clock
 objects to the ``CPNowPlayingSportsEventStatus`` object you use to report the state of the match to the Now Playing interface.

 Keep the clock in the Now Playing interface synchronized with the rest of your content. When the
 ``CPNowPlayingSportsClock/isPaused`` property is `false`, CarPlay increments and decrements the clock value once a second as a
 convenience so you don’t have to update the clock information yourself. However, CarPlay doesn’t make the updated clock value available
 to your app. When you need to create new ``CPNowPlayingSportsClock`` objects, initialize them with actual game data to ensure
 the displayed clock remains synchronized with the rest of your content.
 */
API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingSportsClock : NSObject <NSSecureCoding>

/**
 Creates a clock that counts up to measure the elapsed time from the specified value.

 - Parameters:
     - elapsedTime: The number of elapsed seconds in the match. Specify `0` to represent the start of the match.
     - paused: `true` to prevent CarPlay from incrementing the time value automatically, or `false` to start counting up.

 Use this method for sports events in which the game clock counts up from `0`. After updating the Now Playing interface with this information,
 CarPlay starts the clock if the `paused` parameter is `false`.
 */
- (instancetype)initWithElapsedTime:(NSTimeInterval)elapsedTime
                             paused:(BOOL)paused;

/**
 Creates a clock that counts down from the specified value.

 - Parameters:
     - timeRemaining: The number of seconds remaining in the match or period.
     - paused: `true` to prevent CarPlay from decrementing the time value automatically, or `false` to start counting down.

 Use this method for sports events in which the game clock counts down for the current period or the overall match. After updating the
 Now Playing interface with this information, CarPlay starts the clock if the `paused` parameter is `false`.
 */
- (instancetype)initWithTimeRemaining:(NSTimeInterval)timeRemaining
                               paused:(BOOL)paused;

/**
 The time value you specify at initialization.

 This property contains the time value you specify at initialization time. Use this value as a reference for when you initialized
 the clock object. CarPlay doesn’t change the value in this property.
 */
@property (nonatomic, assign, readonly) NSTimeInterval timeValue;

/**
 A Boolean value that indicates whether the clock is paused.

 When the value of this property is `true`, CarPlay holds the clock at the value in ``CPNowPlayingSportsClock/timeValue``
 and doesn’t increment or decrement it. When the value of this property is `false`, CarPlay updates the clock every second,
 counting up or down based on the clock’s configuration.
 */
@property (nonatomic, assign, readonly, getter=isPaused) BOOL paused;

/**
 A Boolean value that indicates whether the event clock counts up.

 When the value of this property is `true`, the clock counts up from ``CPNowPlayingSportsClock/timeValue`` to show the
 elapsed time of the match or current period. When the value of this property is `false`, the clock counts down from the initial time
 to show the time remaining in the sports event or in the current period. The clock starts counting from the value you provide at initialization time.
 If the clock counts down, CarPlay automatically stops the countdown when the number of seconds reaches `0`. CarPlay doesn’t
 stop a clock that counts upward.
 */
@property (nonatomic, assign, readonly) BOOL countsUp;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/**
 A type that manages logo information for a sports team.

 A `CPNowPlayingSportsTeamLogo` object manages the identifying content for a team. Specify a team’s logo using an image
 or an abbreviation of the team’s name. For example, an American football team might display an image with the team’s helmet design.
 CarPlay displays logo information prominently for each team in the Now Playing interface.

 Create two `CPNowPlayingSportsTeamLogo` objects during the creation of sports event-related information for the Now Playing interface.
 Use the logo objects you create to initialize the ``CPNowPlayingSportsTeam`` objects you use to specify the team information.
 */
API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPNowPlayingSportsTeamLogo : NSObject <NSSecureCoding>

/**
 Creates a logo object using a team-specific image.

 - Parameters:
     - teamLogo: The official logo of the team. Specify an image that is 350 by 350 points in size. This method resizes
        larger or smaller images to fit the expected size.
 - Returns: An initialized logo object.

 If the team doesn’t have an official logo, use the ``CPNowPlayingSportsTeamLogo/init(teamInitials:)`` method to
 specify the team’s initials instead.
 */
- (instancetype)initWithTeamLogo:(UIImage *)teamLogo;

/**
 Creates a logo object using the team’s initials or the official abbreviation of the team name.

 - Parameters:
     - teamInitials: An abbreviation of the team name. If the team name has an official abbreviation in the league, specify that abbreviation.
        Otherwise, specify the team’s initials. Specify no more than three characters in this string. If your string contains more
        than three characters, this method uses only the first three.
 - Returns: An initialized logo object.

 Use this initializer when you don’t have relevant artwork to display for the team’s logo.
 */
- (instancetype)initWithTeamInitials:(NSString *)teamInitials;

/**
 The image with the team’s logo.

 This property contains an image that is 350 by 350 points in size. If you initialize the logo object with the team’s initials, this property is `nil`.
 */
@property (nonatomic, copy, nullable, readonly) UIImage *logo;

/**
 The team’s initials or official team-name abbreviation.

 This property contains only the first three characters of the string you specify at initialization time.
 If you initialize the logo object with an image, this property is `nil`.
 */
@property (nonatomic, copy, nullable, readonly) NSString *initials;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
