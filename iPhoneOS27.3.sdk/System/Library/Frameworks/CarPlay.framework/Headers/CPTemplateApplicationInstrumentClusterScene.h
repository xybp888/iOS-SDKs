//
//  CPTemplateApplicationInstrumentClusterScene.h
//  CarPlay
//
//  Copyright © 2021 Apple Inc. All rights reserved.
//

#import <CarPlay/CarPlay.h>
#import <CarPlay/CPInstrumentClusterController.h>
#import <CarPlay/CPTemplate.h>

NS_ASSUME_NONNULL_BEGIN
@class CPTemplateApplicationInstrumentClusterScene;

/**
 The methods for responding to the life cycle events in your app's instrument cluster scene.

 This protocol defines methods that CarPlay calls when it connects or disconnects an instrument cluster scene, as well
 as a method for updating the style of your interface. Adopt this protocol in one of your app’s custom types and use
 its methods to implement the expected behaviors. Your delegate object is responsible for setting up the instrument
 cluster content and handling any cleanup when the scene closes.

 After you adopt this protocol in a custom type, you don’t instantiate that type directly. Instead, you specify the name
 of that type in your app’s scene manifest along with rest of your app’s scene information. In a vehicle that supports
 instrument cluster content, CarPlay instantiates the scene and your delegate type at appropriate times using the
 information in the scene manifest. The following example shows the keys and values for an instrument cluster scene.
 The `MyInstrumentClusterSceneDelegate ` string is the name of an app-specific type that implements this protocol.

 ```plist
 <key>CPSupportsInstrumentClusterNavigationScene</key>
 <bool>YES</bool>
 <key>CPTemplateApplicationInstrumentClusterSceneSessionRoleApplication</key>
 <array>
     <dict>
         <!-- Specify the name of the scene class. -->
         <key>UISceneClassName</key>
         <string> CPTemplateApplicationInstrumentClusterScene </string>
         <key>UISceneConfigurationName</key>
         <string>MyInstrumentClusterSceneConfiguration</string>
         <key>UISceneDelegateClassName</key>
         <string>MyInstrumentClusterSceneDelegate</string>
     </dict>
 </array>
 ```

 When CarPlay connects a new scene to your app, use the information in the ``CPInstrumentClusterController`` to
 configure your instrument cluster interface. The controller object contains the window you use to display your content
 and additional properties to consider when building your content.

 For information about how to specify your app’s scene manifest, see
 <doc://com.apple.documentation/documentation/uikit/specifying-the-scenes-your-app-supports>.
 */
API_AVAILABLE(ios(15.4)) API_UNAVAILABLE(macos, watchos, tvos)
CARPLAY_TEMPLATE_UI_ACTOR
@protocol CPTemplateApplicationInstrumentClusterSceneDelegate <UISceneDelegate>

@optional

/**
 Tells the delegate that CarPlay added an instrument cluster scene to your app.

 - Parameters:
   - templateApplicationInstrumentClusterScene: The instrument cluster scene that CarPlay added.
   - instrumentClusterController: The object you use to manage the scene’s interface. This type contains the
    scene’s window in its ``CPInstrumentClusterController/instrumentClusterWindow`` property.

 CarPlay calls this method when it adds an instrument cluster scene to your app. The object in the `instrumentClusterController`
 parameter provides a window you can use to install your custom content and details about additional content to show. Set the
 <doc://com.apple.documentation/documentation/uikit/uiwindow/rootviewcontroller> property of this window
 to the view controller you use to manage the content. Present your content using the scene’s suggested interface style,
 which can get from the scene’s ``CPTemplateApplicationInstrumentClusterScene/contentStyle`` property.
 */
- (void)templateApplicationInstrumentClusterScene:(CPTemplateApplicationInstrumentClusterScene *)templateApplicationInstrumentClusterScene didConnectInstrumentClusterController:(CPInstrumentClusterController *)instrumentClusterController;

/**
 Tells the delegate about the removal of an instrument cluster scene from your app.

 - Parameters:
   - templateApplicationInstrumentClusterScene: The scene that CarPlay disconnected from your app.
   - didDisconnectInstrumentClusterController: The controller you used to manage the interface for the scene.

 When CarPlay disconnects an instrument cluster scene from your app, it calls this method so you can perform any app-specific cleanup.
 */
- (void)templateApplicationInstrumentClusterScene:(CPTemplateApplicationInstrumentClusterScene *)templateApplicationInstrumentClusterScene didDisconnectInstrumentClusterController:(CPInstrumentClusterController *)instrumentClusterController;

/**
 Tells your app that the suggested content style for this scene changed.

 - Parameters:
     - contentStyle: The new content style to apply to your instrument cluster interface.

 Refresh your instrument cluster interface as needed to match the specified content style. For more information about managing interface
 style changes for your content, see <doc://com.apple.documentation/documentation/uikit/supporting-dark-mode-in-your-interface>.
 */
- (void)contentStyleDidChange:(UIUserInterfaceStyle)contentStyle;

@end

/**
 A CarPlay scene that presents navigation-related instructions in the vehicle’s instrument display.

 A `CPTemplateApplicationInstrumentClusterScene` object manages the content that appears in a vehicle’s instrument
 cluster display. When you implement a navigation app, add support for this scene type to your app and use it to display
 navigation-related details. For example, you might use it to display upcoming maneuvers, arrival times, or other information.
 The scene provides the interface controller you use to display your content and reports scene-related events to its associated delegate object.

 You don’t create a `CPTemplateApplicationInstrumentClusterScene ` object directly. Instead, you specify the type name
 in your app’s scene manifest along with other information about the scene such as the type of its associated delegate object. In a vehicle
 with an instrument cluster display, CarPlay instantiates the scene and delegate types at appropriate times using the information in
 the scene manifest. The following example shows the keys and values for an instrument cluster scene. The
 <doc://com.apple.documentation/documentation/bundleresources/information-property-list/uiapplicationscenemanifest/uisceneconfigurations/cptemplateapplicationinstrumentclusterscenesessionroleapplication/uisceneclassname>
 key contains the name of this scene class. The
 <doc://com.apple.documentation/documentation/bundleresources/information-property-list/uiapplicationscenemanifest/cpsupportsinstrumentclusternavigationscene>
 key tells CarPlay that your app supports this type of scene.

 ```plist
 <key>CPSupportsInstrumentClusterNavigationScene</key>
 <bool>YES</bool>
 <key>CPTemplateApplicationInstrumentClusterSceneSessionRoleApplication</key>
 <array>
     <dict>
         <!-- Specify the name of the scene class. -->
         <key>UISceneClassName</key>
         <string> CPTemplateApplicationInstrumentClusterScene </string>
         <key>UISceneConfigurationName</key>
         <string>MyInstrumentClusterSceneConfiguration</string>
         <key>UISceneDelegateClassName</key>
         <string>MyInstrumentClusterSceneDelegate</string>
     </dict>
 </array>
 ```

 At the start of a session, the system delivers a ``CPInstrumentClusterController`` object to the delegate’s
 ``CPTemplateApplicationSceneDelegate/instrumentClusterControllerDidConnect(_:)`` method. You can also retrieve
 this object from the scene’s ``CPTemplateApplicationScene/instrumentClusterController `` property at any time.
 Use this controller object to present the instrument cluster content.
 */
API_AVAILABLE(ios(15.4)) API_UNAVAILABLE(macos, watchos, tvos)
@interface CPTemplateApplicationInstrumentClusterScene : UIScene

/**
 The custom object you provide to handle scene’s life-cycle events.

 The scene’s delegate object serves as the entry point to your CarPlay app and handles high-level interactions involving the scene.
 The delegate is a custom type you define in your app and associate with your scene in the scene manifest of your app’s
 information property list file. When launching your CarPlay app, the system instantiates your delegate type and places the
 resulting object in this property.
 */
@property (nullable, nonatomic, strong) id<CPTemplateApplicationInstrumentClusterSceneDelegate> delegate;

/**
 The controller object you use to present your map content in the instrument cluster.

 This property contains the interface controller you use to build your app’s instrument-cluster interface. CarPlay apps use a
 template-based approach to presenting content, which automatically adapts your interface to different vehicles and display
 sizes. Each template contains the data to display and the expected presentation style. The interface controller creates the
 views necessary to display that content in the instrument cluster.
 */
@property (nonnull, nonatomic, strong, readonly) CPInstrumentClusterController *instrumentClusterController;

/**
 The current interface style for the instrument-cluster content.

 This property indicates whether your app displays instrument-cluster content using a light, dark, or unspecified appearance.
 The vehicle settings define the style, which can change while CarPlay is active. When the style changes, CarPlay reports the
 change to the ``CPTemplateApplicationInstrumentClusterSceneDelegate/contentStyleDidChange(_:)``
 method of the scene’s delegate object.
 */
@property (nonatomic, readonly) UIUserInterfaceStyle contentStyle;

@end

// A session role which defines a typical interactive application in the CarPlay instrument cluster
extern UISceneSessionRole const CPTemplateApplicationInstrumentClusterSceneSessionRoleApplication API_AVAILABLE(ios(15.4));

NS_ASSUME_NONNULL_END
