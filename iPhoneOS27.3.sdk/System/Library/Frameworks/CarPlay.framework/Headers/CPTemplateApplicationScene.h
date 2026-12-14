//
//  CPTemplateApplicationScene.h
//  CarPlay
//
//  Copyright © 2019 Apple Inc. All rights reserved.
//

#import <UIKit/UIKit.h>
#import <CarPlay/CPInterfaceController.h>
#import <CarPlay/CPWindow.h>

NS_ASSUME_NONNULL_BEGIN

@class CPTemplateApplicationScene;

/**
 Methods for responding to  life-cycle events in your app's scene.

 This protocol defines methods that CarPlay calls when it connects or disconnects a scene, as well as methods for responding
 to specific interactions with your interface. Adopt this protocol in one of your app’s custom types and use its methods to
 implement the expected behaviors. Your delegate object is responsible for setting up your app’s initial interface and handling
 any cleanup when the scene closes.

 After you adopt this protocol in a custom type, you don’t instantiate that type directly. Instead, you specify the name of that
 type in your app’s scene manifest along with rest of the scene information. When someone launches your app, CarPlay instantiates
 the scene and your delegate type using the information in the scene manifest. The following example shows the keys and
 values from an app’s main CarPlay scene. The `MyCarPlaySceneDelegate` string is the name of an app-specific type
 that implements this protocol.

 ```plist
 <key>CPTemplateApplicationSceneSessionRoleApplication</key>
 <array>
     <dict>
         <key>UISceneClassName</key>
         <string>CPTemplateApplicationScene</string>
         <key>UISceneConfigurationName</key>
         <string>MyCarPlaySceneConfiguration</string>
         <!-- Specify the name of your scene delegate class. -->
         <key>UISceneDelegateClassName</key>
         <string>MyCarPlaySceneDelegate</string>
     </dict>
 </array>
 ```

 At the start of a session, the system delivers a ``CPInterfaceController`` object to your delegate’s
 ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:)`` or
 ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:to:)`` method. You can also
 retrieve this object from the scene’s ``CPTemplateApplicationScene/interfaceController`` property at any time.
 Use this controller object to present the content for your app’s interface. If you’re creating a navigation app, you also need
 to present your map content using the scene’s window object.

 For information about how to specify your app’s scene manifest, see
 <doc://com.apple.documentation/documentation/uikit/specifying-the-scenes-your-app-supports>.
 */
API_AVAILABLE(ios(13.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@protocol CPTemplateApplicationSceneDelegate <UISceneDelegate>

@optional

/**
 Tells the delegate that CarPlay added a main scene to your navigation app.

 - Parameters:
   - templateApplicationScene: The new scene that CarPlay creates.
   - interfaceController: The object you use to manage the interface for the scene.
   - window: The window you use to draw your app’s map content.

 CarPlay calls this method when it launches your navigation app and connects a scene. This method is the entry point for your app,
 and you use it to prepare your app and configure its interface. In your implementation, set the root view controller of the provided
 `window` object to the view controller object you use to display your custom map content. In addition, set the root template
 of the provided `interfaceController` object to an instance of the ``CPMapTemplate`` type. CarPlay requires you to
 install the root template and set the window’s view controller before this method returns.

 > Important: CarPlay calls this method exclusively for navigation apps. If you create a different type of app, implement the
 ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didDisconnect:from:)`` method
 instead of this one.
 */
- (void)templateApplicationScene:(CPTemplateApplicationScene *)templateApplicationScene
   didConnectInterfaceController:(CPInterfaceController *)interfaceController
                        toWindow:(CPWindow *)window;

/**
 Tells the delegate that CarPlay added a main scene to your app.

 - Parameters:
   - templateApplicationScene: The new scene that CarPlay creates.
   - interfaceController: The object you use to manage the interface for the scene.

 CarPlay calls this method when it connects a new scene to a non-navigation app. This method is an entry point for your app,
 and you use it to prepare your app’s interface and any other content you need. In your implementation of this method, prepare
 the root template for your interface and install it using the object in the `interfaceController` parameter. CarPlay requires
 you to install a root template before this method returns.

 > Important: CarPlay calls this method for all app types except navigation apps. If you create a navigation app,
 implement the ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:to:)``
 method instead of this one.
 */
- (void)templateApplicationScene:(CPTemplateApplicationScene *)templateApplicationScene
   didConnectInterfaceController:(CPInterfaceController *)interfaceController API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Tells the delegate about the removal of a CarPlay scene from your navigation app.

 - Parameters:
   - templateApplicationScene: The scene that CarPlay disconnects from your app.
   - interfaceController: The controller you use to manage the interface for the scene.
   - window: The window you use to draw your app’s map content.

 When CarPlay disconnects a scene from your navigation app, it calls this method so you can perform any app-specific cleanup.

 > Important: CarPlay calls this method exclusively for navigation apps. If you create a different type of app, implement the
 ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didDisconnectInterfaceController:)`` method
 instead of this one.
 */
- (void)templateApplicationScene:(CPTemplateApplicationScene *)templateApplicationScene
didDisconnectInterfaceController:(CPInterfaceController *)interfaceController
                      fromWindow:(CPWindow *)window;

/**
 Tells the delegate about the removal of a CarPlay scene from your app.

 - Parameters:
   - templateApplicationScene: The scene that CarPlay disconnects from your app.
   - interfaceController: The controller you use to manage the interface for the scene.

 When CarPlay disconnects a scene from your app, it calls this method so you can perform any app-specific cleanup.

 > Important: CarPlay calls this method for all app types except navigation apps. If you create a navigation app, implement the
 ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didDisconnect:from:)`` method
 instead of this one.
 */
- (void)templateApplicationScene:(CPTemplateApplicationScene *)templateApplicationScene
didDisconnectInterfaceController:(CPInterfaceController *)interfaceController API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Tells your navigation app that someone selected a navigation alert while your app was in the background.

 - Parameters:
   - templateApplicationScene: The active scene.
   - navigationAlert: The selected navigation alert.

 If your navigation app posts a navigation alert while in the background, CarPlay displays a notification banner on the vehicle
 display. If the person taps the banner, CarPlay brings your app to the foreground and calls this method.
 */
- (void)templateApplicationScene:(CPTemplateApplicationScene *)templateApplicationScene didSelectNavigationAlert:(CPNavigationAlert *)navigationAlert;

/**
 Tells your navigation app when someone selects a maneuver while your app is in the background.

 - Parameters:
   - templateApplicationScene: The active scene.
   - maneuver: The selected maneuver.

 If your navigation app posts a maneuver while in the background, CarPlay displays a notification banner on the vehicle display.
 If the person taps the banner, CarPlay brings your app to the foreground and calls this method.
 */
- (void)templateApplicationScene:(CPTemplateApplicationScene *)templateApplicationScene didSelectManeuver:(CPManeuver *)maneuver;

/**
 Tells your app that the suggested content style for this scene changed.

 - Parameters:
     - contentStyle: The new content style to apply to your interface.

 Refresh your app’s interface as needed to match the specified content style. For more information about managing interface
 style changes for your content, see <doc://com.apple.documentation/documentation/uikit/supporting-dark-mode-in-your-interface>.
 */
- (void)contentStyleDidChange:(UIUserInterfaceStyle)contentStyle API_AVAILABLE(ios(15.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos);

@end


/**
 A CarPlay scene that manages your app's interface on the vehicle’s center display.

 The `CPTemplateApplicationScene` class is an extension of the <doc://com.apple.documentation/documentation/uikit/uiscene> type,
 and it manages an instance of your app’s CarPlay interface. Scenes serve as the main entry point to your CarPlay app. When someone launches
 your app from their vehicle, CarPlay starts a session and creates your app’s main scene. During the session, use the scene object to
 retrieve the interface controller you need to create your app’s interface.

 You don’t create a `CPTemplateApplicationScene` object directly. Instead, you specify the type name in your app’s
 scene manifest, along with other information about the scene such as the type of its associated delegate object. When someone
 launches your app, CarPlay instantiates the scene and delegate types using the information in the scene manifest. The following
 example shows the keys and values from an app’s main CarPlay scene. The
 <doc://com.apple.documentation/documentation/bundleresources/information-property-list/uiapplicationscenemanifest/uisceneconfigurations/cptemplateapplicationinstrumentclusterscenesessionroleapplication/uisceneclassname>
 key contains the name of this scene class.

 ```plist
 <key>CPTemplateApplicationSceneSessionRoleApplication</key>
 <array>
     <dict>
         <!-- Specify the name of the scene class. -->
         <key>UISceneClassName</key>
         <string>CPTemplateApplicationScene</string>
         <key>UISceneConfigurationName</key>
         <string>MyCarPlaySceneConfiguration</string>
         <key>UISceneDelegateClassName</key>
         <string>MyCarPlaySceneDelegate</string>
     </dict>
 </array>
 ```

 At the start of a session, the system delivers a ``CPInterfaceController`` object to the delegate’s
 ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:)`` or
 ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:to:)`` method. You can also
 retrieve this object from the scene’s ``CPTemplateApplicationScene/interfaceController`` property at any time.
 Use this controller object to present the content for your app’s interface. If you’re creating a navigation app, you also need to
 present your map content using the scene’s window object.

 For information about how to specify your app’s scene manifest, see
 <doc://com.apple.documentation/documentation/uikit/specifying-the-scenes-your-app-supports>.
 */
API_AVAILABLE(ios(13.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPTemplateApplicationScene : UIScene

/**
 The custom object you provide to handle scene’s life-cycle events.

 The scene’s delegate object serves as the entry point to your CarPlay app and handles high-level interactions involving the scene.
 The delegate is a custom type you define in your app and associate with your scene in the scene manifest of your app’s
 information property list file. When launching your CarPlay app, the system instantiates your delegate type and places
 the resulting object in this property.
 */
@property (nullable, nonatomic, strong) id<CPTemplateApplicationSceneDelegate> delegate;

/**
 The controller object you use to present your app’s interface.

 This property contains the interface controller you use to build the interface for your CarPlay app. CarPlay apps use a
 template-based approach to presenting content, which insulates you from having to customize your interface for different
 vehicles and different display sizes. Each template contains the data to display and the expected presentation style.
 The interface controller creates the views necessary to display that content on the current vehicle’s display.

 All apps use the interface controller in this property to build their interface. If you’re building a navigation app, you present
 most of your content using this interface controller but also add your custom map content to the scene’s window.
 */
@property (nonnull, nonatomic, strong, readonly) CPInterfaceController *interfaceController;

/**
 The window that displays the scene’s content.

 The system uses the scene’s window to manage its content. Navigation apps also use this window to display their custom
 map content. All other apps use a ``CPInterfaceController`` to present their interface content and don’t use this window.
 */
@property (nonnull, nonatomic, strong, readonly) CPWindow *carWindow;

/**
 The current interface style for your app’s content.

 This property indicates whether your app displays content using a light, dark, or unspecified appearance. The vehicle settings
 define the style, which can change while CarPlay is active. When the style changes, CarPlay reports the change to the
 ``CPTemplateApplicationSceneDelegate/contentStyleDidChange(_:)`` method of the scene’s delegate object.
 */
@property (nonatomic, readonly) UIUserInterfaceStyle contentStyle API_AVAILABLE(ios(15.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos);

@end

// A session role which defines a typical interactive application on the car display
extern UISceneSessionRole const CPTemplateApplicationSceneSessionRoleApplication API_AVAILABLE(ios(13.0)) API_UNAVAILABLE(tvos);

NS_ASSUME_NONNULL_END
