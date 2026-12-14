//
//  CPBarButton.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 Constants for the available button styles.
 */
typedef NS_ENUM(NSInteger, CPBarButtonStyle) {
    /// The default button style.
    CPBarButtonStyleNone,   // The button will be displayed with no additional styling.
    
    /// A rounded button style.
    CPBarButtonStyleRounded // The button will be displayed with a rounded background.
} API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos);

/**
 Specifies the type of a @c CPBarButton.
 */
typedef NS_ENUM(NSUInteger, CPBarButtonType) {
    CPBarButtonTypeText,
    CPBarButtonTypeImage
} API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos) API_DEPRECATED_WITH_REPLACEMENT("-[CPBarButton initWithImage:handler:] or -[CPBarButton initWithTitle:handler:]", ios(12.0, 14.0));

/**
 A button that appears in a navigation bar.

 A `CPBarButton` object is a button you display in the navigation bar of one of your app’s templates. Create buttons when you
 want to make custom actions available at all times from the template. For example, you might add a plus button to a list template
 to support adding items to the list. Configure buttons with either an image or custom text you provide.

 > Note: The back button always displays the system standard appearance, even if you provide a button with a custom image or text.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPBarButton : NSObject <NSSecureCoding>

/**
 The handler to run when someone interacts with a bar button.

 Provide a handler when you create a ``CPBarButton`` object, and use the code in your handler to perform the associated action.
 The handler takes a ``CPBarButton`` object as a parameter and returns no value.
 */
typedef void (^CPBarButtonHandler) (CPBarButton *);

+ (instancetype)new NS_UNAVAILABLE;
- (instancetype)init NS_UNAVAILABLE;

/**
 Creates a bar button that displays an image.

 - Parameters:
     - image: The image to display in the button. Provide an image that scales readily to different interface sizes.
        For best results, initialize your image object with an SF Symbol.
     - handler: The code to run when someone selects the button. You might use this handler to display another template,
        change the sort order of list items, or perform other app-specific actions.
 - Returns: An initialized button.
 */
- (instancetype)initWithImage:(UIImage *)image
                      handler:(nullable CPBarButtonHandler)handler API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Creates a bar button that displays a text string.

 - Parameters:
     - title: The text to display in the button. CarPlay sizes the button to fit the entire string, so keep the text short.
        Buttons with too much text don't leave enough room for other content in the navigation bar.
     - handler: The code to run when someone selects the button. You might use this handler to display another template,
        change the sort order of list items, or perform other app-specific actions.
 - Returns: An initialized button.
 */
- (instancetype)initWithTitle:(NSString *)title
                      handler:(nullable CPBarButtonHandler)handler API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 A Boolean value that indicates whether the button is enabled.

 When the value of this property is `true`, the button displays an enabled appearance and calls the attached handler in response
 to interactions. When the value of this property is `false`, the button displays a disabled appearance and doesn’t call the
 attached handler. The default value of this property is `true`.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled;

/**
 The style to apply to the button.

 The default value of this property is ``CPBarButtonStyle/none``.
 */
@property (nonatomic, assign) CPBarButtonStyle buttonStyle API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The image to display in the button.

 Specify the button’s image at initialization time and use this property to update it. If you initialize the button with text
 instead of an image, this property is `nil`.
 */
@property (nullable, nonatomic, strong) UIImage *image;

/**
 The text to display in the button.

 Specify the button’s text at initialization time and use this property to update it. If you initialize the button with an image
 instead of text, this property is `nil`.
 */
@property (nullable, nonatomic, copy) NSString *title;

#pragma mark - Deprecated

- (instancetype)initWithType:(CPBarButtonType)type handler:(nullable CPBarButtonHandler)handler API_DEPRECATED_WITH_REPLACEMENT("-[CPBarButton initWithImage:handler:] or -[CPBarButton buttonWithTitle:handler:]", ios(12.0, 14.0));

@property (nonatomic, readonly) CPBarButtonType buttonType API_DEPRECATED_WITH_REPLACEMENT("-[CPBarButton initWithImage:handler:] or -[CPBarButton initWithTitle:handler:]", ios(12.0, 14.0));

@end

NS_ASSUME_NONNULL_END
