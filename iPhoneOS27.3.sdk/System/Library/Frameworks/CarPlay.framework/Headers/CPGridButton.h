//
//  CPGridButton.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 A type that associates message-related information with a grid button.

 Add a `CPMessageGridItemConfiguration` object to a ``CPGridButton`` that represents one of your app’s conversations.
 This type stores an app-specific conversation identifier, which you can use to look up the conversation in your app’s data structures.
 It also contains a Boolean value to indicate whether the conversation contains unread messages.
 */
API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos)
@interface CPMessageGridItemConfiguration : NSObject

/**
 Creates the configuration object with a conversation identifier and Boolean value.

 - Parameters:
     - conversationIdentifier: A string you use to uniquely identify the conversation in your app. Choose a value that is
        unique for the conversation. For example, if you assign a <doc://com.apple.documentation/documentation/foundation/uuid>
        type to each conversation, specify that value as a string.
     - unread: A Boolean value to set the conversation status to unread. Specify `true` if the conversation contains unread messages, or `false` if it doesn’t.
 - Returns: An initialized configuration object.
*/
- (instancetype)initWithConversationIdentifier:(NSString *)conversationIdentifier
                                        unread:(BOOL)unread;

/**
 A Boolean value that indicates whether the conversation contains unread messages.

 The value of this property is `true` if the conversation contains unread messages, or `false` if it doesn’t.
 */
@property (nonatomic, getter=isUnread) BOOL unread;

/**
 The string you use to uniquely identify the conversation in your app.

 Specify this value at initialization time from the value you use to identify the conversation in your app. 
 */
@property (nonatomic, readonly) NSString *conversationIdentifier;

@end


API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPGridButton : NSObject <NSSecureCoding>

+ (instancetype)new NS_UNAVAILABLE;
- (instancetype)init NS_UNAVAILABLE;

/**
 Initialize a button with a title and image.

 @param titleVariants An array of title variants for this button, arranged from most to least preferred. You must provide at least one title.
 @param image The image displayed on the button. It must be non-nil for the button to be displayed.
 @param handler A block to execute when the user selects the button. The block has no return value and takes the selected button as its only parameter.

 The image must be non-nil and the title must be a non-zero length string for the button to be displayed.
 
 @discussion To properly size your images, your app should size them to the display scale of the car screen.
 See -[CPInterfaceController carTraitCollection].
 */
- (instancetype)initWithTitleVariants:(NSArray <NSString *> *)titleVariants image:(UIImage *)image handler:(void (^ _Nullable)(CPGridButton *gridButton))handler;

/**
 Initialize a button with a title, image, and message configuration.
 */
- (instancetype)initWithTitleVariants:(NSArray <NSString *> *)titleVariants
                                image:(UIImage *)image
                 messageConfiguration:(nullable CPMessageGridItemConfiguration *)messageConfiguration
                              handler:(void (^ _Nullable)(CPGridButton *gridButton))handler NS_SWIFT_NAME(init(titleVariants:image:messageConfiguration:handler:)) API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos) NS_DESIGNATED_INITIALIZER;
/**
 A Boolean value indicating whether the button is enabled.

 @discussion Set the value of this property to @c YES to enable the button or @c NO to disable it. The default value of this property is @c YES.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled;

@property (nonatomic, readonly, nullable) CPMessageGridItemConfiguration *messageConfiguration API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos);

/**
 The image displayed on the button.

 @discussion Animated images are not supported. If an animated image is assigned, only the first image will be used.
 To properly size your list images, your app should size them to the display scale of the car screen.
 See -[CPInterfaceController carTraitCollection].
 */
@property (nonatomic, readonly) UIImage *image;

- (void)updateImage:(UIImage *)image API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos);

/**
 An array of title variants for this button, arranged from most to least preferred.
 The system will select a title from your list of provided variants that fits the available space.
 The variant strings should be provided as localized, displayable content.
 */
@property (nonatomic, readonly) NSArray <NSString *> *titleVariants;

- (void)updateTitleVariants:(NSArray <NSString *> *)titleVariants API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos);

@end

NS_ASSUME_NONNULL_END
