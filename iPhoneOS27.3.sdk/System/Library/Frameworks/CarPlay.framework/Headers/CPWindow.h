//
//  CPWindow.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@class CPTemplateApplicationScene;

/**
 A type that navigation apps use to present their map content.

 The `CPWindow` type provides navigation apps with the environment for displaying their map imagery. When implementing
 a navigation app, fetch this type and assign a view controller with your map content to the window’s
 <doc://com.apple.documentation/documentation/uikit/uiwindow/rootviewcontroller> property. For the
 rest of your navigation app’s content, present templates using the ``CPInterfaceController`` object of your app’s
 main scene. If you’re not implementing a navigation app, don’t use this type at all.

 You don’t create `CPWindow` objects directly. When CarPlay creates the scene for your navigation app, it creates a window
 object and delivers it to the ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:to:)``
 method of your scene delegate. In that method, configure a view controller with your map content and assign it as the
 window’s root view controller. The window provides a layout guide for its _safe area_, which you use to ensure important
 content remains visible. If you need to change your content, you can access the window from the scene’s
 ``CPTemplateApplicationScene/carWindow`` property.

 CarPlay doesn’t deliver tap or drag events to the view controller you associate with a `CPWindow` object. All interactions
 with your map content occur through the ``CPMapTemplate`` type you add as the root template of your app’s interface.
 When interactions occur, the map template reports them to its delegate object. Implement a custom type that adopts the
 ``CPMapTemplateDelegate`` protocol to receive the data you need to update your view controller’s content.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPWindow : UIWindow

/**
 A layout guide that represents the portion of the window unobscured by other content.

 The ``CPMapTemplate`` type adds buttons and other content to your navigation interface. When displaying map content
 in your custom view controller, this layout guide defines the area not covered by that other content. Use this guide to position
 map-related content that needs to remain visible.
 */
@property (nonatomic, readonly) UILayoutGuide *mapButtonSafeAreaLayoutGuide;

/**
 @c windowScene is not available for CPWindow's
 */
@property(nullable, nonatomic, weak) UIWindowScene *windowScene NS_UNAVAILABLE;

/**
 The scene associated with the window.

 While the window’s associated scene is active, you can access it from this property.
 */
@property(nullable, nonatomic, weak) CPTemplateApplicationScene *templateApplicationScene;

@end

NS_ASSUME_NONNULL_END
