//
//  CPListItemTypes.h
//  CarPlay
//
//  Copyright © 2020 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 An interface that describes the common properties of all list item types.

 This protocol adds key behaviors to all system-provided list item types. Don’t add this protocol directly to your custom types.
 Instead, use it through a system type such as ``CPListItem``, ``CPListImageRowItem``, or ``CPMessageListItem``.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@protocol CPListTemplateItem <NSObject>

/**
 The primary text to display for the item.
 */
@property (nullable, nonatomic, copy, readonly) NSString *text;

/**
 App-specific data you associate with the item.

 Use this property to attach app-specific data to the item. For example, you might attach the model object from your app that
 corresponds to the item’s content. This information is just for your app, and CarPlay doesn’t use it. The default value
 of this property is `nil`.
 */
@property (nullable, nonatomic, strong) id userInfo;

/**
 A Boolean value that indicates whether the item is enabled.

 When the value of this property is `true`, CarPlay displays the item normally and allows interactions to occur. When the value of this
 property is `false`, CarPlay displays the item with a dimmed appearance and doesn’t allow interactions. The default value of this property is `true`.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled API_AVAILABLE(ios(15.0)) API_UNAVAILABLE(tvos);

@end

/**
 An interface for responding to selections in list items.

 This protocol provides system-provided list item types with the support they need to handle interactions. Don’t add this
 protocol directly to your custom types. Instead, use it through a system type such as ``CPListItem`` or ``CPListImageRowItem``.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@protocol CPSelectableListItem <CPListTemplateItem>

/**
 The closure to run when someone interacts with any part of the item.

 After creating an item, set the value of this property to the closure you want CarPlay to run when someone interacts with it.
 Define your closure to return no value and receive the following parameters:

 * The item the person selected
 * A completion closure to call when you finish processing the selection

 In your closure, perform any necessary work and call the provided completion closure. CarPlay runs the closure on your app’s main queue,
 so finish your tasks as quickly as possible. If you need to perform work that might take longer to finish, perform that work asynchronously
 or on a background queue to avoid tying up the main queue.

 As soon as you complete all your work, including any asynchronous work, call the provided completion closure to let CarPlay know you’re done.
 Until you run the completion closure, CarPlay displays an asynchronous progress indicator in your list item. Running the closure removes
 this indicator so that people know the task finished.
 */
@property (nullable, nonatomic, copy) void (^handler) (id <CPSelectableListItem> item,
                                                       dispatch_block_t completionBlock);

@end

NS_ASSUME_NONNULL_END
