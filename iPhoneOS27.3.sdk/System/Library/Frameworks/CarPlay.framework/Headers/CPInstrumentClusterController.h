//
//  CPInstrumentClusterController.h
//  CarPlay
//
//  Copyright © 2021 Apple Inc. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@protocol CPInstrumentClusterControllerDelegate;

/**
 Constants that indicate when to include or exclude vehicle-related data in your custom content.

 In an instrument cluster interface, the vehicle’s system can ask your app to display specific types of information with
 navigation or other app-specific content. For example, the vehicle can ask you to display the current compass heading
 or speed limits for the current road. Use these settings to determine when to include or exclude information from your interface.
 */
typedef NS_ENUM(NSUInteger, CPInstrumentClusterSetting) {
    /**
     An option that represents no configured value.

     The vehicle didn’t specify an option, so you have discretion about when to display the information.
     */
    CPInstrumentClusterSettingUnspecified,
    
    /**
     An option to enable the specified setting.

     Display information for the associated setting if you’re able to do so.
     */
    CPInstrumentClusterSettingEnabled,
    
    /**
     An option to disable the specified setting.

     Don’t display information for the associated setting, even if your app supports doing so.
     */
    CPInstrumentClusterSettingDisabled,
    
    /**
     An option to enable the setting according to personal preferences your app manages.

     Use your app’s preferences to determine whether to display the setting.
     */
    CPInstrumentClusterSettingUserPreference,
} API_AVAILABLE(ios(15.4)) API_UNAVAILABLE(macos, watchos, tvos);

/**
 The controller you use to configure and manage your instrument cluster interface.

 During the creation of an instrument cluster scene, CarPlay creates a `CPInstrumentClusterController` object to
 manage the scene’s content. Use this object to configure the UI you want to display in the instrument cluster. To build
 your instrument cluster UI, create a <doc://com.apple.documentation/documentation/uikit/uiviewcontroller>,
 fill it with your app-specific content, and attach it to the window provided by this controller object.

 Don’t instantiate this type directly. If your app and the vehicle support content in the instrument cluster, CarPlay creates
 a ``CPTemplateApplicationInstrumentClusterScene``, the scene’s delegate object, and an instance of this
 type automatically. The system passes the newly created `CPInstrumentClusterController` object to the
 delegate object at startup. You can also access the object from the scene’s
 ``CPTemplateApplicationInstrumentClusterScene/instrumentClusterController`` property.

 When the instrument cluster settings change, the `CPInstrumentClusterController` object notifies its associated
 delegate object. To receive the notifications, implement the ``CPInstrumentClusterControllerDelegate`` protocol
 in a custom type and assign an instance of that type to the ``CPInstrumentClusterController/delegate``
 property of the controller. Assign your delegate object to the controller at the same time you set up the interface for your
 instrument cluster scene.
 */
API_AVAILABLE(ios(15.4)) API_UNAVAILABLE(macos, watchos, tvos)
@interface CPInstrumentClusterController : NSObject

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 The custom object you provide to handle controller-related events.

 Assign a custom object to this property to receive information about events related to your instrument cluster UI.
 Make sure your custom object adopts the ``CPInstrumentClusterControllerDelegate`` protocol and implements
 the required methods. The controller notifies your delegate when the window changes, when vehicle settings change,
 and when the vehicle directs you to change the zoom level of your map content.
 */
@property (nonatomic, weak) id<CPInstrumentClusterControllerDelegate> delegate;

/**
 The window you use to display your instrument cluster interface.

 Use the window in this property to configure your instrument cluster interface. Specifically, instantiate a custom
 view controller your app uses to display content in the instrument cluster and assign it to the window’s
 <doc://com.apple.documentation/documentation/uikit/uiwindow/rootviewcontroller> property.
 Maintain a reference to your view controller so you can update its content when the vehicle settings change.
 */
@property (nullable, nonatomic, strong, readonly) UIWindow *instrumentClusterWindow;

/**
 A value that indicates whether to show speed limit information as part of your content.

 Use the value in this property to determine when to include speed limit information with the rest of your app’s content.
 For information about how to interpret the individual setting values, see the ``CPInstrumentClusterSetting`` type.
 */
@property (nonatomic, readonly) CPInstrumentClusterSetting speedLimitSetting;

/**
 A value that indicates whether to show compass information as part of your content.

 Use the value in this property to determine when to include compass heading information with the rest of your app’s
 content. For information about how to interpret the individual setting values, see the ``CPInstrumentClusterSetting`` type.
 */
@property (nonatomic, readonly) CPInstrumentClusterSetting compassSetting;

/**
 Strings for the vehicle to display in the instrument cluster when navigation isn’t active for your app.

 When your app’s navigation isn’t active, configure this property with strings that offer relevant information. For example,
 you might specify the road on which the person is driving. Provide strings of different lengths and place the more
 preferred strings at the beginning of the array, followed by the remaining strings. When the vehicle has a place to put
 your text, it chooses the most preferred string in the array that also fits the available space.

 When setting a value, this property makes a copy of the string you provide. If the vehicle supports styled text, the system prefers
 the values in the ``CPInstrumentClusterController/attributedInactiveDescriptionVariants`` property over
 the values in this array.
 */
@property (nonatomic, copy) NSArray <NSString *> *inactiveDescriptionVariants;

/**
 Attributed strings for the vehicle to display in the instrument cluster when navigation isn’t active for your app.

 When your app’s navigation isn’t active, configure this property with attributed strings that offer relevant information. For example,
 you might specify the road on which the person is driving. Provide attributed strings of different lengths and place the
 more preferred strings at the beginning of the array, followed by the remaining strings. When the vehicle has a place to put
 your text, it chooses the most preferred attributed string in the array that also fits the available space.

 When creating your attributed strings, the only supported attribute is the
 <doc://com.apple.documentation/documentation/foundation/nsattributedstring/key/attachment> attribute.
 Use this attribute to annotate the string with images. The maximum allowed size for images is 64x25 points. CarPlay removes
 all other attributes from your attributed string.

 When setting a value, this property makes a copy of the string you provide. If the vehicle supports styled text, the system
 prefers the values in this property over the values in the ``CPInstrumentClusterController/inactiveDescriptionVariants`` property.
 */
@property (nonatomic, copy) NSArray <NSAttributedString *> *attributedInactiveDescriptionVariants;

@end

/**
 The methods for responding to changes to instrument cluster settings.

 When the instrument cluster settings change, a ``CPInstrumentClusterController`` object notifies its associated
 delegate object. The `CPInstrumentClusterControllerDelegate` protocol defines the methods you implement in that
 delegate object to receive and handle the changes. The system notifies your delegate object when the window you use to
 display your interface changes, when speed limit and compass settings change, or when there’s a request to change the
 zoom level of the map content you’re displaying.

 Adopt this protocol in a custom type you define. When CarPlay creates your app’s instrument cluster scene, instantiate
 your custom type and assign it to the ``CPInstrumentClusterController/delegate`` property of the controller
 object you use to configure your UI.
 */
API_AVAILABLE(ios(15.4)) API_UNAVAILABLE(macos, watchos, tvos)
@protocol CPInstrumentClusterControllerDelegate <NSObject>

/**
 Tells the delegate that there’s a new window for displaying your content.

 - Parameters:
     - instrumentClusterWindow: The window object for displaying your content. Install the view controller with your
    custom content in the window’s <doc://com.apple.documentation/documentation/uikit/uiwindow/rootviewcontroller> property.

 The system creates the window as part of the initial scene setup. However, when you assign a new delegate object to the
 ``CPInstrumentClusterController/delegate`` property of the controller, the system calls this method on your
 delegate object to give it a chance to handle the event.
 */
- (void)instrumentClusterControllerDidConnectWindow:(UIWindow *)instrumentClusterWindow;

/**
 Tells the delegate that the system removed the window you use to draw your content.

 - Parameters:
     - instrumentClusterWindow: The window that the system removed. This parameter can be `nil`.

 When CarPlay stops displaying your content in the instrument cluster, it removes the window and calls this method. In your
 implementation, perform any needed cleanup of your app-specific content.
 */
- (void)instrumentClusterControllerDidDisconnectWindow:(UIWindow *)instrumentClusterWindow;

@optional

/**
 Tells the delegate to increase map magnification by one level.

 - Parameters:
     - instrumentClusterController: The controller object associated with your interface.

 Using vehicle controls, someone can change the magnification level of the map you display in the instrument cluster.
 You define the magnification levels for your content. Each time the system calls this method, increase
 the magnification of your map’s content by one level. If your map is already at the maximum supported magnification level,
 don’t magnify it any further.
 */
- (void)instrumentClusterControllerDidZoomIn:(CPInstrumentClusterController *)instrumentClusterController;

/**
 Tells the delegate to decrease map magnification by one level.

 - Parameters:
     - instrumentClusterController: The controller object associated with your interface.

 Using vehicle controls, someone can change the magnification level of the map you display in the instrument cluster.
 You define the magnification levels for your content. Each time the system calls this method, decrease
 the magnification of your map’s content by one level. If your map is already at the minimum supported magnification level,
 don’t reduce magnification any further.  
 */
- (void)instrumentClusterControllerDidZoomOut:(CPInstrumentClusterController *)instrumentClusterController;

/**
 Tells the delegate to adjust how your app displays compass information.

 - Parameters:
     - instrumentClusterController: The controller object with the new setting.
     - compassSetting: The new setting to apply to your content.

 Some vehicles can ask your app to display the current compass heading along with the app’s other content. Use this method
 to either show or hide the information based on the provided setting value.
 */
- (void)instrumentClusterController:(CPInstrumentClusterController *)instrumentClusterController didChangeCompassSetting:(CPInstrumentClusterSetting)compassSetting;

/**
 Tells the delegate to adjust how your app displays speed limit information.

 - Parameters:
     - instrumentClusterController: The controller object with the new setting.
     - speedLimitSetting: The new setting to apply to your content.

 Some vehicles can ask your app to display speed limit information along with the app’s other content. Use this method to
 either show or hide the information based on the provided setting value.
 */
- (void)instrumentClusterController:(CPInstrumentClusterController *)instrumentClusterController didChangeSpeedLimitSetting:(CPInstrumentClusterSetting)speedLimitSetting;

@end

NS_ASSUME_NONNULL_END
