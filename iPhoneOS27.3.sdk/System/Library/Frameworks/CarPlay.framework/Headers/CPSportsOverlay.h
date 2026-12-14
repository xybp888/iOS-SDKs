//
//  CPSportsOverlay.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <UIKit/UIKit.h>

@class CPNowPlayingSportsTeam;
@class CPNowPlayingSportsEventStatus;

NS_ASSUME_NONNULL_BEGIN

/**
 A type that displays sporting event details on top of a thumbnail image.

 Use a `CPSportsOverlay` object to place the score and details from a sporting event on top of the main image in a
 ``CPThumbnailImage`` object. Sports apps use this overlay to show multiple game scores in the rows of a list interface.
 For example, the app might display division matches in a row and use row elements to show the current scores of games in that division.

 You can add a `CPSportsOverlay` object to a thumbnail image at any time. CarPlay places the overlay content on the
 bottom half of the thumbnail image. Add a sports overlay to a thumbnail image close to the start of a match. When the match
 ends, remove the overlay after a reasonable delay to give someone time to see the final score. For example, remove the overlay
 an hour after the match finishes.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPSportsOverlay : NSObject <NSSecureCoding>

/**
 Creates a now playing mode object configured with the specified team and sporting event information.

 - Parameters:
     - leftTeam: The visiting team information. CarPlay displays this information on the left side of the thumbnail image.
     - rightTeam: The home team information. CarPlay displays this information on the right side of the thumbnail image.
     - eventStatus: The current state of the sports event. Specify the event clock information and event-specific details.
 - Returns: An initialized sports overlay object.

 After creating the overlay object, initialize a ``CPThumbnailImage`` object with it or assign it to the thumbnail image’s
 ``CPThumbnailImage/sportsOverlay`` property.
 */
- (instancetype)initWithLeftTeam:(CPNowPlayingSportsTeam *)leftTeam
                       rightTeam:(CPNowPlayingSportsTeam *)rightTeam
                     eventStatus:(nullable CPNowPlayingSportsEventStatus *)eventStatus API_AVAILABLE(ios(26.4));

/**
 Team-specific details to display in the left-bottom portion of the thumbnail image.

 This property contains information about the team, including its name, logo artwork, and the number of points the team scored. Typically, the
 visiting team appears on the left side of the element and the home team appears on the right side.
 */
@property (nonatomic, strong, readonly) CPNowPlayingSportsTeam *leftTeam API_AVAILABLE(ios(26.4));

/**
 Team-specific details to display in the right-bottom portion of the thumbnail image.

 This property contains information about the team, including its name, logo artwork, and the number of points the team scored. Typically, the
 visiting team appears on the left side of the element and the home team appears on the right side.
 */
@property (nonatomic, strong, readonly) CPNowPlayingSportsTeam *rightTeam API_AVAILABLE(ios(26.4));

/**
 Match details to display in the bottom center of the thumbnail image.

 Use this property to get details about the playing of the sports event. For example, a baseball game might display the inning number,
 the current runner positions, the number of outs, and the number of balls and strikes for the current batter.
 */
@property (nonatomic, strong, readonly, nullable) CPNowPlayingSportsEventStatus *eventStatus API_AVAILABLE(ios(26.4));

- (instancetype)init NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
