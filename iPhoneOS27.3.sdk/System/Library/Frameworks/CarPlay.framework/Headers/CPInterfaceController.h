//
//  CPInterfaceController.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <CarPlay/CPAlertTemplate.h>
#import <CarPlay/CPTemplate.h>
#import <CarPlay/CPWindow.h>
#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@class CPManeuver, CPNavigationAlert;
@protocol CPInterfaceControllerDelegate;

extern NSString * const CarPlayErrorDomain;

/**
 The type you use to present your app’s CarPlay interface and change what appears on the vehicle’s display.

 When someone launches your app, CarPlay instantiates your app’s main scene so you can display your interface.
 Instead of creating your interface from views, you create it from system-provided templates, which specify how to
 lay out and present your content on the vehicle’s display. To display the templates you create, call the methods of
 the `CPInterfaceController` object your scene provides. The interface controller handles the presentation
 of your templates on the vehicle display, adjusting your content as needed to fit on different display sizes.

 You don’t create a `CPInterfaceController` object directly. After creating your app’s main scene, the system
 delivers the interface controller to the scene’s delegate object. You can also retrieve the interface controller from the
 scene’s ``CPTemplateApplicationScene/interfaceController`` property at other times. Use only the
 provided interface controller to display the content for your app’s main scene.

 CarPlay apps use a navigation-style interface, which uses a stack-based approach to manage your content. At startup,
 call the ``CPInterfaceController/setRootTemplate(_:animated:completion:)`` method to install the
 template with your app’s main content. This template sits at the bottom of the stack and is the starting point for navigating
 your content. To navigate one level deeper into your content, call the interface controller’s
 ``CPInterfaceController/pushTemplate(_:animated:completion:)`` method to push a new template onto
 the stack and display its content. To return to the previous template, call the
 ``CPInterfaceController/popTemplate(animated:completion:)`` method to remove the top-most template
 from the stack. You can pop any template off the stack except the root template.

 In addition to displaying content in your app’s navigation interface, you can present specific templates modally or as an
 overlay. You can present action sheet, alert, and voice-control templates modally. You can also present the voice-control
 template using an overlay.

 > Note: In navigation apps, dashboard and instrument cluster scenes present their content using ``CPDashboardController``
 or ``CPInstrumentClusterController`` types instead of `CPInterfaceControllerDelegate`.
*/
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPInterfaceController : NSObject

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 A custom object you use to respond when templates appear and disappear.

 When you push and pop templates from your navigation hierarchy, you change your app’s currently visible content.
 The interface controller reports these changes to the custom object you assign to this property. You might use your
 delegate object to perform additional tasks related to the interface changes. For example, you might want to perform
 additional cleanup only after a template’s content isn't visible. When defining your custom object, adopt the
 ``CPInterfaceControllerDelegate`` protocol and use its methods to implement your changes.
 */
@property (nonatomic, weak) id<CPInterfaceControllerDelegate> delegate;

/**
 A Boolean value that indicates whether you prefer Dark Mode for your interface.

 Before you push any templates or install a root template, set this property to `true` to display your app’s content
 with a dark user interface style. The default value of this property is `false`, which allows content to change between
 light and dark styles.
 */
@property (nonatomic, assign) BOOL prefersDarkUserInterfaceStyle API_AVAILABLE(ios(13.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos);

#pragma mark - Templates

/**
 Installs the root template of your app’s navigation hierarchy.

 - Parameters:
   - rootTemplate: The template to use as the root of your app’s navigation hierarchy. This template becomes the
    main interface for your app, so provide a template that people can use to navigate to the rest of your app’s content.
   - animated: `true` if you want CarPlay to animate the presentation of the template. When you set the root template
    for the first time, CarPlay ignores this parameter. CarPlay uses this parameter only when you replace the root template.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an
    optional error as parameters. The Boolean value is `true` if the installation of the new root template succeeded. If the
    value is `false`, CarPlay provides an error with information about what happened. If you don’t provide a closure, CarPlay
    throws an exception when an error occurs. CarPlay runs this closure on your app’s main thread.

 Call this method to install the root template of your app’s navigation interface. Typically, you call this method as part of the
 initial setup of your interface in the ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:)``
 or ``CPTemplateApplicationSceneDelegate/templateApplicationScene(_:didConnect:to:)`` method of your
 scene delegate. If the interface controller already has a root template, this method removes the existing root template and
 all other pushed templates, and installs the new root template.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous
 method without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)setRootTemplate:(__kindof CPTemplate *)rootTemplate
               animated:(BOOL)animated
             completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Adds the specified template to the navigation hierarchy and displays it.

 - Parameters:
   - templateToPush: The template to add to the navigation hierarchy. After a successful push operation, this template
    becomes the top template in the navigation hierarchy, and you can access it from the ``CPInterfaceController/topTemplate`` property.
   - animated: If `true`, CarPlay animates the transition between templates.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an optional
    error as parameters. The Boolean value is `true` if CarPlay successfully pushed the new template. If the value is `false`,
    CarPlay provides an error with information about what happened. If you don’t provide a closure, CarPlay throws an exception
    when an error occurs. CarPlay runs this closure on your app’s main thread.

 Call this method to update your navigation interface and display different content. Typically, you use this method to navigate deeper
 into your app’s content. For example, when someone selects a playlist in a music app, the app pushes a list template with the
 songs in the playlist. This method requires an already installed root template, which you install using the
 ``CPInterfaceController/setRootTemplate(_:animated:completion:)`` method. If no root template exists,
 the method reports an error.

 The type of app you create determines the maximum number of templates you can push onto your app’s navigation stack.
 The following table lists the total number of templates each app type supports; the root template counts as the first template in the total.
 For example, an audio app can push four additional templates after installing the root template.

 | App type | Maximum stack depth |
 |----------|----------|
 | Audio | 5 templates |
 | Communication | 5 templates |
 | Driving task | 3 templates (2 templates in iOS 26.3 and earlier) |
 | EV charging | 5 templates |
 | Fueling | 3 templates |
 | Navigation | 5 templates |
 | Parking | 5 templates |
 | Public safety | 5 templates |
 | Quick food ordering | 3 templates (2 templates in iOS 26.3 and earlier) |
 | Video | 5 templates |
 | Voice-based conversation | 3 templates |

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>. */
- (void)pushTemplate:(__kindof CPTemplate *)templateToPush
            animated:(BOOL)animated
          completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Removes the top-most template from your app’s navigation hierarchy.

 - Parameters:
   - animated: If `true`, CarPlay animates the transition between templates.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an
    optional error as parameters. The Boolean value is `true` if CarPlay successfully removes the top template. If the value
    is `false`, CarPlay provides an error with information about what happened. If you don’t provide a closure, CarPlay
    throws an exception when an error occurs. CarPlay runs this closure on your app’s main thread.

 Use this method to remove a template you previously added to the navigation stack with the
 ``CPInterfaceController/pushTemplate(_:animated:completion:)`` method. You can’t use this method to remove
 the root template, and this method reports an error if you try to do so. After the successful removal of the current top template,
 CarPlay displays the new top template on the navigation stack.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)popTemplateAnimated:(BOOL)animated
                 completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Removes all of the templates from your app’s navigation hierarchy except the root template.

 - Parameters:
   - animated: If `true`, CarPlay animates the transition between templates.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an
    optional error as parameters. The Boolean value is `true` if CarPlay successfully removes all previously pushed templates.
    If the value is `false`, CarPlay provides an error with information about what happened. If you don’t provide a closure, CarPlay
    throws an exception when an error occurs. CarPlay runs this closure on your app’s main thread.

 Use this method to remove all templates except the root template from the navigation stack. You might call this method to return
 someone back to your app’s main interface.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)popToRootTemplateAnimated:(BOOL)animated
                       completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Removes templates from your app’s navigation hierarchy until the specified template becomes visible.

 - Parameters:
   - targetTemplate: The template to make visible. If this template doesn’t exist in the navigation hierarchy, CarPlay
    reports an error. Typically, you retrieve this template from the ``CPInterfaceController/templates`` property to ensure it exists.
   - animated: If `true`, CarPlay animates the transition between templates.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an
    optional error as parameters. The Boolean value is `true` if CarPlay successfully restores the specified template to the top
    of the stack. If the value is `false`, CarPlay provides an error with information about what happened. If you don’t provide a closure,
    CarPlay throws an exception when an error occurs. CarPlay runs this closure on your app’s main thread.

 Use this method to return your interface to a specific point in your navigation. Verify that the specified template is in the current
 array of templates before calling this method.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)popToTemplate:(__kindof CPTemplate *)targetTemplate
             animated:(BOOL)animated
           completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Presents the template modally over your app’s navigation interface.

 - Parameters:
   - templateToPresent: The template to present modally. Specify only templates of type ``CPActionSheetTemplate``,
    ``CPAlertTemplate``, or ``CPVoiceControlTemplate``. All other template types generate an error.
   - animated: If `true`, CarPlay animates the presentation of the template.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an optional
    error as parameters. The Boolean value is `true` if CarPlay successfully presented the template modally. If the value is `false`,
    CarPlay provides an error with information about what happened. If you don’t provide a closure, CarPlay throws an exception
    when an error occurs. CarPlay runs this closure on your app’s main thread.

 You can present only one modal template at a time from your app. You can determine if there is an existing modal template using
 the ``CPInterfaceController/presentedTemplate`` property. To dismiss a previously presented template, call the
 ``CPInterfaceController/dismissTemplate(animated:completion:)`` method.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)presentTemplate:(__kindof CPTemplate *)templateToPresent
               animated:(BOOL)animated
             completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Dismisses the template you previously presented modally.

 - Parameters:
   - animated: If `true`, CarPlay animates the dismissal of the modal presentation.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an
    optional error as parameters. The Boolean value is `true` if CarPlay successfully dismissed the modal presentation.
    If the value is `false`, CarPlay provides an error with information about what happened. If you don’t provide a closure,
    CarPlay throws an exception when an error occurs. CarPlay runs this closure on your app’s main thread.

 Call this method to dismiss a template you presented using the ``CPInterfaceController/presentTemplate(_:animated:completion:)``
 method.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)dismissTemplateAnimated:(BOOL)animated
                     completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 Displays a voice-control template as an overlay on top of your app’s current content.

 - Parameters:
   - templateToShow: A template of type ``CPVoiceControlTemplate``. All other template types generate an error.
   - animated: If `true`, CarPlay animates the presentation of the template.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an
    optional error as parameters. The Boolean value is `true` if CarPlay successfully displays the template using an overlay.
    If the value is `false`, CarPlay provides an error with information about what happened. If you don’t provide a closure,
    CarPlay throws an exception when an error occurs. CarPlay runs this closure on your app’s main thread.

 You can present only one overlay template at a time from your app. To hide the overlay, call the
 ``CPInterfaceController/hideOverlayTemplate(animated:completion:)`` method.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)showOverlayTemplate:(__kindof CPTemplate *)templateToShow
                   animated:(BOOL)animated
                 completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(27.0));

/**
 Dismisses the template previously displayed as an overlay.

 - Parameters:
   - animated: If `true`, CarPlay animates the dismissal of the overlay.
   - completion: The closure to run with the results of the operation. This closure receives a Boolean value and an
    optional error as parameters. The Boolean value is `true` if CarPlay successfully dismissed the overlay. If the value
    is `false`, CarPlay provides an error with information about what happened. If you don’t provide a closure, CarPlay
    throws an exception when an error occurs. CarPlay runs this closure on your app’s main thread.

 Call this method to dismiss a template you presented using the ``CPInterfaceController/showOverlayTemplate(_:animated:completion:)`` method.

 > Note: You can call this method from synchronous code using a completion handler, or you can call it as an asynchronous method
 without the completion handler. For information about concurrency and asynchronous code in Swift, see
 <doc://com.apple.documentation/documentation/swift/calling-objective-c-apis-asynchronously>.
 */
- (void)hideOverlayTemplateAnimated:(BOOL)animated
                         completion:(nullable void (^)(BOOL success, NSError * _Nullable error))completion API_AVAILABLE(ios(27.0));

#pragma mark - Template Access

/**
 The current modally-presented template.

 To present a template modally from your app’s interface, call the ``CPInterfaceController/presentTemplate(_:animated:completion:)``
 method. If there isn't a modally presented template currently, the value of this property is `nil`.
 */
@property (nonatomic, readonly, nullable) __kindof CPTemplate *presentedTemplate;

/**
 The root template in the navigation hierarchy.

 The root template represents your app’s initial interface, and is the starting point from which someone explores your app's content.
 Use this property to get the root template. To install or change the root template, call the
 ``CPInterfaceController/setRootTemplate(_:animated:completion:)`` method.
 */
@property (nonatomic, readonly) __kindof CPTemplate *rootTemplate;

/**
 The top-most template in your app’s navigation hierarchy.

 This property stores the top-most template in your app’s navigation stack. The navigation stack includes the root template
 and the templates you pushed onto the stack using the ``CPInterfaceController/pushTemplate(_:animated:completion:)``
 method. It doesn’t include templates you removed from the stack or templates you presented modally or using an
 overlay. If you haven’t yet installed a root template, this property is `nil`.
 */
@property (nullable, nonatomic, readonly, strong) CPTemplate *topTemplate;

/**
 The templates currently in your app’s navigation hierarchy.

 This property includes the root template and the templates you pushed onto the stack using the
 ``CPInterfaceController/pushTemplate(_:animated:completion:)`` method. It doesn’t include templates you
 removed from the stack or templates you presented modally or using an overlay. If you haven’t yet installed a root template,
 this property is `nil`.
 */
@property (nonatomic, readonly, strong) NSArray<CPTemplate *> *templates;

/**
 The trait collection of the vehicle's primary screen.

 Use this trait collection to derive metrics for the content you display in your CarPlay interface. For example, create or
 select images at the display scale you get from this trait collection, and not from the display scale from the person’s iPhone.
 */
@property (nonatomic, readonly, strong) UITraitCollection *carTraitCollection API_AVAILABLE(ios(14.0));

#pragma mark - Deprecated

/**
 Set the root template. If no existing templates exist in the template navigation hierarchy, the animated flag will be ignored.
 If there is an existing template navigation hierarchy, the existing stack will be replaced by the new root template.
 */
- (void)setRootTemplate:(__kindof CPTemplate *)rootTemplate animated:(BOOL)animated API_DEPRECATED_WITH_REPLACEMENT("-setRootTemplate:animated:completion:", ios(12.0, 14.0));

/**
 Push a new template onto the template navigation hierarchy, showing it immediately.
 */
- (void)pushTemplate:(__kindof CPTemplate *)templateToPush animated:(BOOL)animated API_DEPRECATED_WITH_REPLACEMENT("-pushTemplate:animated:completion:", ios(12.0, 14.0));

/**
 Pop back a single level in the template navigation hierarchy.
 */
- (void)popTemplateAnimated:(BOOL)animated API_DEPRECATED_WITH_REPLACEMENT("-popTemplateAnimated:completion:", ios(12.0, 14.0));

/**
 Pop back to the first template in the template navigation hierarchy.
 */
- (void)popToRootTemplateAnimated:(BOOL)animated API_DEPRECATED_WITH_REPLACEMENT("-popToRootTemplateAnimated:completion:", ios(12.0, 14.0));

/**
 Pop back to a specified template.
 
 targetTemplate must exist in the current template navigation hierarchy.
 */
- (void)popToTemplate:(__kindof CPTemplate *)targetTemplate animated:(BOOL)animated API_DEPRECATED_WITH_REPLACEMENT("-popToTemplate:animated:completion:", ios(12.0, 14.0));

/**
 Present a template modally over the navigation hierarchy. Only one template may be presented at a time.

 @note Supported template types: @c CPActionSheetTemplate, @c CPAlertTemplate, @c CPVoiceControlTemplate
 */
- (void)presentTemplate:(__kindof CPTemplate *)templateToPresent animated:(BOOL)animated API_DEPRECATED_WITH_REPLACEMENT("-presentTemplate:animated:completion:", ios(12.0, 14.0));

/**
 Dismiss the current modally-presented template, optionally animating the dismissal.

 @note If there is no current modally-presented template, this method will have no effect.
 */
- (void)dismissTemplateAnimated:(BOOL)animated API_DEPRECATED_WITH_REPLACEMENT("-dismissTemplateAnimated:completion:", ios(12.0, 14.0));

@end

/**
 The methods you implement to observe the addition and removal of templates in your app’s interface.

 Adopt the `CPInterfaceControllerDelegate` protocol in an custom type when you want to respond to changes in
 your app’s visible content. When a transition causes a new template to appear, the ``CPInterfaceController`` object
 calls the methods of this protocol on its delegate before and after the transition. Use the methods to perform additional
 tasks related to the appearance of the content.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(macos, watchos, tvos)
CARPLAY_TEMPLATE_UI_ACTOR
@protocol CPInterfaceControllerDelegate <NSObject>

@optional

/**
 Tells the delegate that the controller is about to show the specified template in your interface.

 - Parameters:
     - aTemplate: The template that's about to appear.
     - animated: `true` if the system animates the appearance of the template.

 The interface controller calls this method before making the template’s content visible in your app’s interface. Use this
 method to perform additional tasks before the template’s appearance.
 */
- (void)templateWillAppear:(CPTemplate *)aTemplate animated:(BOOL)animated;

/**
 Tells the delegate that the controller showed the specified template in your interface.

 - Parameters:
     - aTemplate: The template that appeared.
     - animated: `true` if the system animates the appearance of the template.

 The interface controller calls this method shortly after the template becomes fully visible in your app’s interface. If `animated`
 is `true`, this method runs after the animations finish. Use this method to perform additional tasks after the template appears.
 */
- (void)templateDidAppear:(CPTemplate *)aTemplate animated:(BOOL)animated;

/**
 Tells the delegate that the controller is about to remove the specified template in your interface.

 - Parameters:
     - aTemplate: The template that's about to disappear.
     - animated: `true` if the system animates the disappearance of the template.

 The interface controller calls this method before removing `aTemplate` from your app’s interface. Use this
 method to perform additional tasks before the template’s disappears.
 */
- (void)templateWillDisappear:(CPTemplate *)aTemplate animated:(BOOL)animated;

/**
 Tells the delegate that the controller removed the specified template from your interface.

 - Parameters:
     - aTemplate: The template that disappeared.
     - animated: `true` if the system animated the disappearance of the template.

 The interface controller calls this method shortly after removing `aTemplate` from your app’s interface. If `animated`
 is `true`, this method runs after the animations finish. Use this method to perform additional tasks after the template disappears
 */
- (void)templateDidDisappear:(CPTemplate *)aTemplate animated:(BOOL)animated;

@end

/**
 A set of methods that are called by the @c UIApplication singleton in response to CarPlay lifecycle events.

 @discussion This must be implemented by the same object that serves as your application's delegate object.
 */
API_DEPRECATED_WITH_REPLACEMENT("CPTemplateApplicationSceneDelegate", ios(12.0, 13.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@protocol CPApplicationDelegate <UIApplicationDelegate>

@required

/**
 The CarPlay screen has connected and is ready to present content.

 Your app should create its view controller and assign it to the @c rootViewController property
 of this window.

 @note It is the responsibility of the delegate to maintain a reference to the interface controller beyond the scope of this method.
 */
- (void)application:(UIApplication *)application didConnectCarInterfaceController:(CPInterfaceController *)interfaceController toWindow:(CPWindow *)window;

/**
 The CarPlay screen has disconnected.
 */
- (void)application:(UIApplication *)application didDisconnectCarInterfaceController:(CPInterfaceController *)interfaceController fromWindow:(CPWindow *)window;

@optional

/**
 If your application posts a @c CPNavigationAlert while backgrounded, a notification banner may be presented to the user.
 If the user taps on that banner, your application will launch on the car screen and this method will be called
 with the alert the user tapped.
 */
- (void)application:(UIApplication *)application didSelectNavigationAlert:(CPNavigationAlert *)navigationAlert;

/**
 If your application posts a @c CPManeuver while backgrounded, a notification banner may be presented to the user.
 If the user taps on that banner, your application will launch on the car screen and this method will be called
 with the maneuver the user tapped.
 */
- (void)application:(UIApplication *)application didSelectManeuver:(CPManeuver *)maneuver;

@end

NS_ASSUME_NONNULL_END
