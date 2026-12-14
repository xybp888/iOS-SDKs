//
//  CPMessageComposeBarButton.h
//  CarPlay
//
//  Copyright © 2020 Apple Inc. All rights reserved.
//

#import <CarPlay/CarPlay.h>

NS_ASSUME_NONNULL_BEGIN

/**
 A button that activates Siri and initiates the process for composing a message.

 Include a `CPMessageComposeBarButton` in your template’s navigation bar to support the creation of new messages
 in your communication app. When someone taps the button, CarPlay launches Siri to compose the message. The message composition
 workflow relies on your app’s SiriKit support for messages to build and send the message.

 > Note: This button works only in communication apps.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPMessageComposeBarButton : CPBarButton

/**
 Creates a button for composing messages that uses the system-provided image.

 - Returns: An initialized message compose bar button.
 */
- (instancetype)init;
+ (instancetype)new NS_SWIFT_UNAVAILABLE("-init");

/**
 Creates a button for composing messages that uses a custom image you provide.

 - Parameters:
     - image: The image to display in the button. Provide an image that scales to different sizes.
        For best results, initialize your image object with an SF Symbol.
 - Returns: An initialized bar button for composing messages
 */
- (instancetype)initWithImage:(UIImage *)image;

@property (nullable, nonatomic, copy) NSString *title NS_UNAVAILABLE;

- (instancetype)initWithImage:(UIImage *)image
                      handler:(nullable CPBarButtonHandler)handler NS_UNAVAILABLE;
- (instancetype)initWithTitle:(NSString *)title
                      handler:(nullable CPBarButtonHandler)handler NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
