//
//  CPBarButtonProviding.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <CarPlay/CPBarButton.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 The interface templates you use to manage buttons in the navigation bar.

 This protocol adds support for displaying custom buttons in the navigation bar that appears above your app’s template-based content.
 CarPlay implements a navigation-style interface for apps, which allows your app to make changes to the interface by pushing and
 popping templates off the system-managed navigation stack. The navigation bar at the top of each template offers a place to add
 custom actions relevant to the current content.

 System-provided templates adopt this protocol to support the addition of buttons to the navigation bar when the template is visible.
 You don’t adopt this protocol in your app’s custom types. When you prepare a template for display, add buttons to the properties of
 this protocol if you have actions you want to make available.

 > Note: The ``CPNowPlayingTemplate``, ``CPSearchTemplate``, ``CPTabBarTemplate``, and ``CPActionSheetTemplate``
 types don’t support navigation bar buttons. The ``CPVoiceControlTemplate`` type supports navigation bar buttons only in iOS 26.4 and later.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@protocol CPBarButtonProviding <NSObject>

/**
 Additional buttons to display at the leading edge of the navigation bar.

 Add no more than two buttons to this property. If you specify more than two buttons, CarPlay displays the first two in the array
 and ignores the rest. In CarPlay template implementations, the default value of this property is an empty array.
 */
@property (nonatomic, strong) NSArray<CPBarButton *> *leadingNavigationBarButtons;

/**
 Additional buttons to display at the trailing edge of the navigation bar.

 Add no more than two buttons to this property. If you specify more than two buttons, CarPlay displays the first two in the array
 and ignores the rest. In CarPlay template implementations, the default value of this property is an empty array.
 */
@property (nonatomic, strong) NSArray<CPBarButton *> *trailingNavigationBarButtons;

/**
 A button you use to implement custom transitions.

 All CarPlay templates except the root template have a back button with a standard appearance. When the value of this property is `nil`,
 the button responds to interactions by dismissing the current template and displaying the previous template on the navigation stack.
 In CarPlay template implementations, the default value of this property is `nil`.

 To provide an app-specific action for the back button, assign a custom button to this property. CarPlay doesn’t use your custom button’s
 appearance, but it does run your handler when interactions with the back button occur.
 */
@property (nonatomic, strong, nullable) CPBarButton *backButton;

@end

NS_ASSUME_NONNULL_END
