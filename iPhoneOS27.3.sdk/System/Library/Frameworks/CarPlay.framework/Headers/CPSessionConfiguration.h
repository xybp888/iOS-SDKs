//
//  CPSessionConfiguration.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <CarPlay/CPTemplate.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 The types of interfaces to which a vehicle can limit access.

 A vehicle might limit access to specific features for safety reasons or to support vehicle constraints. For example, a
 vehicle might limit access to virtual keyboards when the vehicle is in motion. A ``CPSessionConfiguration``
 object reports these limitations in its ``CPSessionConfiguration/limitedUserInterfaces`` property,
 which stores a bitmask of the available constants.
 */
typedef NS_OPTIONS(NSUInteger, CPLimitableUserInterface) {
    /// A type that indicates the vehicle limits the display of virtual keyboards.
    CPLimitableUserInterfaceKeyboard        = 1 << 0,
    
    /// A type that indicates the vehicle limits the number of items you can display in lists.
    CPLimitableUserInterfaceLists           = 1 << 1,
} API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

typedef NS_OPTIONS(NSUInteger, CPContentStyle) {
    CPContentStyleLight = 1 << 0,
    CPContentStyleDark  = 1 << 1,
} API_AVAILABLE(ios(13.0)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

@protocol CPSessionConfigurationDelegate;

/**
 An object that keeps you informed of changes to the CarPlay environment.

 A `CPSessionConfiguration` object provides your app with the current configuration of the CarPlay environment.
 When building a CarPlay app, use the information in this object to make decisions about what content to display and
 how to display it. For example, you might disable your app’s video features if the ``supportsVideoPlayback``
 property is `false`.

 Create an instance of `CPSessionConfiguration` when your app starts and use it to get the current values. When
 instantiating this type, you also provide a custom delegate object to respond to subsequent environment changes.
 Define this type in your code and use the methods of the ``CPSessionConfigurationDelegate`` protocol to
 receive the updated values. Keep a strong reference to the `CPSessionConfiguration` object and your
 custom delegate object while your app runs.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos)
@interface CPSessionConfiguration : NSObject

/**
 Configures a session configuration with the custom delegate object you provide.

 - Parameters:
     - delegate: A custom type you use to handle subsequent changes to environment values.
 - Returns: A new session configuration object with the specified delegate.
 */
- (instancetype)initWithDelegate:(id <CPSessionConfigurationDelegate>)delegate NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 A bitmask of the interface restrictions that currently apply to your app.

 Use this property to determine which interface features are unavailable or limited. A vehicle might limit interface features
 for safety reasons or to support vehicle constraints. For example, a vehicle might prevent an app from displaying a keyboard
 while the vehicle is in motion. The following example shows how to check for the available features from a delegate method:

 @TabNavigator {
     @Tab("Swift") {
         ```swift
         func sessionConfiguration(_ sessionConfiguration: CPSessionConfiguration,
                                                    limitedUserInterfacesChanged limitedUserInterfaces: CPLimitableUserInterface) {
             let hasKeyboard = limitedUserInterfaces.contains(.keyboard)
             // Do something with the value.
         }
         ```
     }
     @Tab("Objective-C") {
         ```objc
         - (void)sessionConfiguration:(CPSessionConfiguration *)sessionConfiguration limitedUserInterfacesChanged:(CPLimitableUserInterface)limitedUserInterfaces {
             Boolean hasKeyboard = limitedUserInterfaces & CPLimitableUserInterfaceKeyboard;
             // Do something with the value.
         }
         ```
     }
 }
 */
@property (nonatomic, readonly) CPLimitableUserInterface limitedUserInterfaces;

/**
 The preferred interface style for your app’s content.

 The value in this property tells you whether to render your app using a light or dark style. A vehicle might set
 the value in this property based on ambient light levels and update the value as the levels change.
 */
@property (nonatomic, readonly) CPContentStyle contentStyle API_AVAILABLE(ios(13.0)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

/**
 The custom object you use to handle changes to environment values.

 This property stores the object you provide at initialization time, but you can change it later if needed. When environment
 values change, the ``CPSessionConfiguration`` object responds by calling the methods of the object in this property.
 */
@property (nonatomic, weak) id<CPSessionConfigurationDelegate> delegate;

/**
 A Boolean value that indicates whether CarPlay supports playing video content.

 Use this property to determine when to enable your app’s video playback interface. The value of this property doesn’t
 change while your app runs. If a vehicle supports video playback, that support remains available throughout the
 current session. However, the system might disable the rendering of video content to ensure the safe operation of the vehicle.
 For example, the vehicle might play only the audio portion of a video while it's in motion.
 */
@property (nonatomic, readonly) BOOL supportsVideoPlayback API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

@end

/**
 Methods you use to respond to changes in the CarPlay environment.

 Implement this protocol in the custom delegate object you create and assign to a ``CPSessionConfiguration`` object.
 When the CarPlay environment changes, the session configuration reports the changes to the methods of this protocol.
 For example, vehicles typically disable keyboard input when the vehicle starts moving and reenable it when the vehicle
 parks. Use your implementations of these methods to update your app’s interface.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@protocol CPSessionConfigurationDelegate <NSObject>

@optional

/**
 Tells the delegate about changes to the availability of interface features.

 - Parameters:
     - sessionConfiguration: The session configuration object that reports the change.
     - limitedUserInterfaces: The new set of limited user interfaces. Use this value to determine which features to enable or
    disable in your app. For example, if this value contains the ``CPLimitableUserInterface/keyboard`` value, don’t
    display any templates that show a virtual keyboard.

 The following example shows how to determine if keyboard interfaces are supported.

 @TabNavigator {
     @Tab("Swift") {
         ```swift
         func sessionConfiguration(_ sessionConfiguration: CPSessionConfiguration,
                                                    limitedUserInterfacesChanged limitedUserInterfaces: CPLimitableUserInterface) {
             let hasKeyboard = limitedUserInterfaces.contains(.keyboard)
             // Do something with the value.
         }
         ```
     }
     @Tab("Objective-C") {
         ```objc
         - (void)sessionConfiguration:(CPSessionConfiguration *)sessionConfiguration limitedUserInterfacesChanged:(CPLimitableUserInterface)limitedUserInterfaces {
             Boolean hasKeyboard = limitedUserInterfaces & CPLimitableUserInterfaceKeyboard;
             // Do something with the value.
         }
         ```
     }
 }
 */
- (void)sessionConfiguration:(CPSessionConfiguration *)sessionConfiguration limitedUserInterfacesChanged:(CPLimitableUserInterface)limitedUserInterfaces;

/**
 Tells the delegate about changes to the interface’s appearance.

 - Parameters:
     - sessionConfiguration: The session configuration object that reports the change.
     - contentStyleChanged: The new content style to apply to your interface.

 Use this method to toggle your interface between a light or dark style. When the ambient light levels change, a vehicle
 might update this value to ensure content on the center display remains easy to see.
 */
- (void)sessionConfiguration:(CPSessionConfiguration *)sessionConfiguration contentStyleChanged:(CPContentStyle)contentStyle API_AVAILABLE(ios(13.0)) API_UNAVAILABLE(tvos, visionos) API_UNAVAILABLE(macos, watchos);

@end

NS_ASSUME_NONNULL_END
