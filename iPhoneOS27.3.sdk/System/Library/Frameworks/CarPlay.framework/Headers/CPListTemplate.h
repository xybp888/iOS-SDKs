//
//  CPListTemplate.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <CarPlay/CPBarButtonProviding.h>
#import <CarPlay/CPGridButton.h>
#import <CarPlay/CPListItemTypes.h>
#import <CarPlay/CPListSection.h>
#import <CarPlay/CPListTemplateDetailsHeader.h>
#import <CarPlay/CPTemplate.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 The supported actions of the assistant cell.

 The assistant cell supports a specific set of actions, and you use these constants to specify
 an action when configuring the cell. These actions require you to support SiriKit intents and
 support only audio, video, or communication apps.
 */
typedef NS_ENUM(NSInteger, CPAssistantCellActionType) {
    /**
     An option to to play audio or video content.

     To respond to this action, make sure your app implements an Intents extension capable of handling the
     <doc://com.apple.documentation/documentation/intents/inplaymediaintent> type. When someone chooses
     this action, Siri prompts the person to specify the media item to play and passes that information to your app extension.
     Use the information to locate the specified media item, start playback, and display the ``CPNowPlayingTemplate``.

     > Note: This action is available only to audio or video apps.

     For more information about how to implement an Intents extension, see
     <doc://com.apple.documentation/documentation/sirikit/creating-an-intents-app-extension>.
     */
    CPAssistantCellActionTypePlayMedia = 0,
    
    /**
     An option to call a person, group, or business.

     To respond to this action, make sure your app implements an Intents extension capable of handling the
     <doc://com.apple.documentation/documentation/intents/instartcallintent> type. When someone chooses
     this action, Siri prompts the person to specify the person, group, or business to call. Use the information to locate the
     appropriate contact details and start a voice call.

     > Note: This action is available only to communication apps.

     For more information about how to implement an Intents extension, see
     <doc://com.apple.documentation/documentation/sirikit/creating-an-intents-app-extension>.
     */
    CPAssistantCellActionTypeStartCall,
} API_AVAILABLE(ios(15.0));

/**
 The visibility options for the assistant cell.

 Specify when you want the assistant cell to be visible from your list interface. You can show or hide
 the cell at all times, or enable it only at relevant moments.
 */
typedef NS_ENUM(NSInteger, CPAssistantCellVisibility) {
    /// An option to hide the assistant cell.
    CPAssistantCellVisibilityOff = 0,               // The list template will render without an assistant cell.
    
    /// An option to show the assistant cell only when Limited UI mode is active.
    CPAssistantCellVisibilityWhileLimitedUIActive,  // The list template will render with an assistant cell, only while Limited UI is active.
    
    /// An option to always show the assistant cell.
    CPAssistantCellVisibilityAlways,                // the list template will render with an assistant cell at all times.
} API_AVAILABLE(ios(15.0));

/**
 The supported placement options for the assistant cell.

 The assistant cell supports a specific set of placement options, and you use these constants to indicate
 whether to place the cell before or after your app’s content.
 */
typedef NS_ENUM(NSInteger, CPAssistantCellPosition) {
    /// An option to place the assistant cell below all visible cells in your list template.
    CPAssistantCellPositionTop = 0, // The list template will display the assistant cell at the top of all visible cells.
    
    /// An option to place the assistant cell above all visible cells in your list template.
    CPAssistantCellPositionBottom,  // The list template will display the assistant cell at the bottom of all visible cells.
} API_AVAILABLE(ios(15.0));

@protocol CPListTemplateDelegate;
@class CPListItem;

API_AVAILABLE(ios(15.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
/**
 A type that configures a special row in for performing app-related actions using Siri.

 The `CPAssistantCellConfiguration` type tells CarPlay how to display the _assistant cell_ in a list interface. The assistant cell
 is a system-provided row that allows people to play audio or video content or start a call using Siri. If you’re building an audio, video,
 or communication app, you can add this cell to your list to give people the ability a hands-free way to perform these actions.

 > Important: The assistant cell is available only in audio, video, and communication apps. Trying to display it in other app types
 generates a build-time error.

 To add an assistant cell to your app’s interface, create a `CPAssistantCellConfiguration` type and configure it with the type of
 action to perform and the placement of the cell in your list. When your ``CPListTemplate`` object contains a cell configuration,
 the list displays an extra row with instructions on how to perform the action you specified. A person can then use Siri to complete
 the action and deliver details back to your app.

 CarPlay reports Siri-based interactions to your app’s Intents extension, which you implement using
 <doc://com.apple.documentation/documentation/sirikit>. To play a media file from your audio or video app, CarPlay
 expects this extension to implement the <doc://com.apple.documentation/documentation/intents/inplaymediaintent> type.
 To start a call, CarPlay expects the extension to implement the <doc://com.apple.documentation/documentation/intents/instartcallintent> type.
 If your app extension doesn’t implement the expected type, CarPlay raises an exception. For more information about how to
 implement an Intents extension, see <doc://com.apple.documentation/documentation/sirikit/creating-an-intents-app-extension>.
 */
@interface CPAssistantCellConfiguration : NSObject <NSSecureCoding>

/**
 Creates a configuration object with the specified position, visibility, and action.

 - Parameters:
     - position: The placement option within your list interface. For a list of possible values, see ``CPListItem/AssistantCellPosition``.
     - visibility: The visibility option for the assistant cell. You can display the cell at all times or only in specific situations. For a list of
    possible values, see ``CPListItem/AssistantCellVisibility``.
     - assistantAction: The type of action you want Siri to perform. CarPlay uses this value to determine which SiriKit intent to send to
    your app’s Intents extension. For a list of possible values, see ``CPAssistantCellActionType``.
 - Returns: A configuration object with the specified information.

 Pass the object you receive from this method to your ``CPListTemplate`` type, either at initialization time or by assigning it
 to the type’s ``CPListTemplate/assistantCellConfiguration`` property.
 */
- (instancetype)initWithPosition:(CPAssistantCellPosition)position visibility:(CPAssistantCellVisibility)visibility assistantAction:(CPAssistantCellActionType)assistantAction;

/**
 The position of the assistant cell in the list template.

 Specify the value of this property when creating the assistant cell configuration object.
 */
@property (nonatomic, readonly) CPAssistantCellPosition position;

/**
 The visibility of the assistant cell in the list template.

 Specify the value of this property when creating the assistant cell configuration object.
 */
@property (nonatomic, readonly) CPAssistantCellVisibility visibility;

/**
 The action that Siri performs when the user selects the assistant cell.

 Specify the value of this property when creating the assistant cell configuration object. Actions require you to support
 SiriKit intents and support a implement a specific type of CarPlay app. For more information, see ``CPAssistantCellActionType``.
 */
@property (nonatomic, readonly) CPAssistantCellActionType assistantAction;

@end

/**
 A template that displays a single-column list of items in one of several visual styles.

 A `CPListTemplate` template presents a single column of items in a scrollable interface. Lists are a versatile way to
 display content, and frequently play a role in interfaces with hierarchical content. For example, an audio app might display playlists or
 albums using a list template on one page and allow someone to navigate to a second page with a list of individual songs. Similarly,
 a communication app might display a list of conversations on one page and a list of messages for a selected conversation on another.

 To create a list interface, assemble the rows of content you want to display, organize them into sections, and create a `CPListTemplate`
 object with your data. Display a list template as the root template of your interface or in a tab of a tab bar template. You can also push
 a list template onto your app’s navigation stack using the ``CPInterfaceController/pushTemplate(_:animated:completion:)`` method.

 For a list template, choosing the right row type is the most important consideration because it determines the appearance of your content.
 Rows support a variety of formats and visual styles, including grid-like appearances. You can create rows with a single row type or mix and match
 types to create hybrid experiences. When creating the rows of your template, start with one of the following types:

 - term ``CPListItem``: A type that displays a single item in the row. Present the row content using strings and an optional image.
 - term ``CPListImageRowItem``:  A versatile type that supports visually rich layouts and multiple items per row. Row elements present a grid-like appearance.
 - term ``CPMessageListItem``: A type that displays message-specific conversation or contact details in a row. This row type is available only to communication apps.
 - term ``CPAssistantCellConfiguration``: A type that adds support for app-based interactions using Siri to your list interface. This row type is available only to audio and communication apps.

 When configuring the sections and rows of your list template, keep in mind that list interfaces support a
 finite number of rows and sections. The ``CPListTemplate/maximumSectionCount`` and ``CPListTemplate/maximumItemCount``
 properties indicate the limits. If you include more items than the maximum values, CarPlay discards items past the specified limits.

 In addition to rows, a list interface can display a prominent header with text, images, and interactive buttons above your row content.
 Specify the header when creating the template, or add it dynamically using the ``CPListTemplate/listHeader`` property.
 You can also add header content to each section object to make the start of the section more prominent.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListTemplate : CPTemplate <CPBarButtonProviding>

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 Creates a list template with a title and sections to display.

 - Parameters:
   - title: The text to display in the navigation bar while the template is visible.
   - sections: An array of sections, each with zero or more items. This initializer copies the array, trimming sections and
    items as needed to fit within the limits in the ``CPListTemplate/maximumSectionCount`` and ``CPListTemplate/maximumItemCount``
    properties. The initializer trims sections from the end of the array, and keeps adding items section by section until it reaches the maximum.
 - Returns: A newly initialized list template.
 */
- (instancetype)initWithTitle:(nullable NSString *)title
                     sections:(NSArray <CPListSection *> *)sections;

/**
 Creates a list template with a title, sections, and an assistant cell.

 - Parameters:
   - title: The text to display in the navigation bar while the template is visible.
   - sections: An array of sections, each with zero or more items. This initializer copies the array, trimming sections and items
    as needed to fit within the limits in the ``CPListTemplate/maximumSectionCount`` and ``CPListTemplate/maximumItemCount`` properties.
    The initializer trims sections from the end of the array, and keeps adding items section by section until it reaches the maximum.
   - assistantCellConfiguration: The configuration attributes for the assistant cell. Audio, video, and communication apps use
   this cell to facilitate interactions with Siri. Specify `nil` for all other types of apps.
 - Returns: A newly initialized list template.

 The system provides the text and accessory image for the assistant cell; you can't change these. Use the ``CPListTemplate/assistantCellConfiguration``
 property to update the cell's configuration after you initialize the template. CarPlay observes this property and automatically updates your
 app's interface in response to any changes.

 Your app doesn't receive a callback when the user selects the assistant cell. Instead, you configure an Intents extension to handle the
 type of intent you specify in the cell's configuration; audio apps must support <doc://com.apple.documentation/documentation/intents/inplaymediaintent>
 and communication apps must support <doc://com.apple.documentation/documentation/intents/instartcallintent>.
 */
- (instancetype)initWithTitle:(nullable NSString *)title
                     sections:(NSArray <CPListSection *> *)sections
   assistantCellConfiguration:(nullable CPAssistantCellConfiguration *)assistantCellConfiguration API_AVAILABLE(ios(15.0)) API_UNAVAILABLE(tvos);

/**
 Creates a list template with a title, sections, an optional assistant cell, and one or more buttons to display in the header.

 - Parameters:
   - title: The text to display in the navigation bar while the template is visible.
   - sections: An array of sections, each with zero or more items. This initializer copies the array, trimming sections and items
    as needed to fit within the limits in the ``CPListTemplate/maximumSectionCount`` and ``CPListTemplate/maximumItemCount`` properties.
    The initializer trims sections from the end of the array, and keeps adding items section by section until it reaches the maximum.
   - assistantCellConfiguration: The configuration attributes for the assistant cell. Audio, video, and communication apps use
    this cell to facilitate interactions with Siri. Specify `nil` for all other types of apps.
   - headerGridButtons: An array of buttons to display in a header section at the top of the list. Use these buttons to specify common actions someone might perform.
 - Returns: A newly initialized list template.

 If you add a header to your list using the ``CPListTemplate/listHeader`` property, the header appears above the buttons in the `headerGridButtons` parameter.
 */
- (instancetype)initWithTitle:(nullable NSString *)title
                     sections:(NSArray <CPListSection *> *)sections
   assistantCellConfiguration:(nullable CPAssistantCellConfiguration *)assistantCellConfiguration
   headerGridButtons:(nullable NSArray<CPGridButton *> *)headerGridButtons API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos);

/**
 Creates a list template with a title, sections, and a header and assistant cell with optional details.

 - Parameters:
   - title: The text to display in the navigation bar while the template is visible.
   - listHeader: The header section to display above the list of items.
   - sections: An array of sections, each with zero or more items. This initializer copies the array, trimming sections and items
    as needed to fit within the limits in the ``CPListTemplate/maximumSectionCount`` and ``CPListTemplate/maximumItemCount`` properties.
    The initializer trims sections from the end of the array, and keeps adding items section by section until it reaches the maximum.
   - assistantCellConfiguration: The configuration attributes for the assistant cell. Audio, video, and communication apps use
    this cell to facilitate interactions with Siri. Specify `nil` for all other types of apps.
 - Returns: A newly initialized list template.

 If you add grid buttons to your list using the ``CPListTemplate/headerGridButtons`` property, the grid buttons appear below the header section.
 */
- (instancetype)initWithTitle:(nullable NSString *)title
                   listHeader:(nullable CPListTemplateDetailsHeader *)listHeader
                     sections:(NSArray <CPListSection *> *)sections
   assistantCellConfiguration:(nullable CPAssistantCellConfiguration *)assistantCellConfiguration API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos);

/**
 An optional header to display between the navigation bar and first section of content.

 The list header displays additional context or summary information above the sections of the list. Use this property to retrieve the
 previously configured header. If you modify this property when the list is visible, CarPlay refreshes the appearance of the header to reflect the new content.
 */
@property (nonatomic, strong, nullable) CPListTemplateDetailsHeader *listHeader API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos);

/**
 The list template's delegate is informed of list selection events.
 */
@property (nullable, nonatomic, weak) id<CPListTemplateDelegate> delegate API_DEPRECATED_WITH_REPLACEMENT("-[CPListItem handler]", ios(12.0, 14.0));

/**
 The maximum number of items, across all sections, that the template can display.

 When building your content, use this value to determine the maximum number of items to create. A vehicle can provide a specific value
 for this property to accommodate any user interface limits. You can determine if vehicle-specific limits are in place using the
 ``CPSessionConfiguration/limitedUserInterfaces`` property of ``CPSessionConfiguration``. Even without
 vehicle-specific limits, different app types support different limits on the amount of information to display.
 */
@property (nonatomic, class, readonly) NSUInteger maximumItemCount API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The maximum number of sections the template can display.

 When building your content, use this value to determine the maximum number of sections to create. A vehicle can provide a specific value
 for this property to accommodate any user interface limits. Determine if vehicle-specific limits are in place using the
 ``CPSessionConfiguration/limitedUserInterfaces`` property of ``CPSessionConfiguration``.
 */
@property (nonatomic, class, readonly) NSUInteger maximumSectionCount API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The sections that the list displays.

 Specify the sections for your list when creating your list template. To add, remove, reorder, or update the current sections,
 call the ``CPListTemplate/updateSections(_:)`` method.
 */
@property (nonatomic, readonly, copy) NSArray <CPListSection *> *sections;

/**
 The title to display in the navigation bar when the list is visible.
 */
@property (nullable, nonatomic, readonly, copy) NSString *title;

/**
 Adds, removes, reorders, or updates the current sections in the list.

 - Parameters:
   - sections: The array of sections to display in your list. This initializer copies the array, trimming sections and items
    as needed to fit within the limits in the ``CPListTemplate/maximumSectionCount`` and ``CPListTemplate/maximumItemCount``properties.
    The initializer trims sections from the end of the array, and keeps adding items section by section until it reaches the maximum.

 If the list is visible when you call this method, CarPlay refreshes the list’s appearance to reflect the new items.
 */
- (void)updateSections:(NSArray <CPListSection *> *)sections;

/**
 The current number of sections in the list.

 This property reflects the total number of sections in the list. The value never exceeds the maximum number of supported sections,
 as set in the ``CPListTemplate/maximumSectionCount`` property. If you initialize or update the list with more sections
 than the allowed maximum, CarPlay discards any sections past the maximum number.
 */
@property (nonatomic, readonly) NSUInteger sectionCount API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 The total number of items, across all sections, in the list.

 The value in this property never exceeds the maximum number of items, as set in the ``CPListTemplate/maximumItemCount`` property.
 If you initialize or update the list with more items than the allowed maximum, CarPlay adds items until it reaches the maximum and discards the rest.
 */
@property (nonatomic, readonly) NSUInteger itemCount API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

#pragma mark - Item Access

/**
 Returns the index path for the specified item.

 - Parameters:
   - item: A row in the list.
 - Returns: The index path to the item, or `nil` if `item` doesn’t appear in the list. This method configures the
 <doc://com.apple.documentation/documentation/foundation/nsindexpath/section> and
 <doc://com.apple.documentation/documentation/foundation/nsindexpath/row> properties of the returned type with
 the index and row information.
 */
- (nullable NSIndexPath *)indexPathForItem:(id <CPListTemplateItem>)item API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

#pragma mark - Empty View

/**
 An array of localized title strings to display when the list contains no items.

 When the list contains no items in any of its sections, the template displays an empty view with a title and a subtitle string.
 This property contains the potential strings to display in the title position of the view. CarPlay displays the first string from the
 array that fits the available space, so arrange your strings in the array from most to least-preferred.

 When you update the list and add one or more items, CarPlay removes the empty view.
 */
@property (nonatomic, copy) NSArray<NSString *> *emptyViewTitleVariants API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 An array of localized subtitle strings to display when the list contains no items.

 When the list contains no items in any of its sections, the template displays an empty view with a title and a subtitle string.
 This property contains the potential strings to display in the subtitle position of the view. CarPlay displays the first string from the
 array that fits the available space, so arrange your strings in the array from most- to least-preferred.

 When you update the list and add one or more items, CarPlay removes the empty view.
 */
@property (nonatomic, copy) NSArray<NSString *> *emptyViewSubtitleVariants API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 A Boolean value that indicates whether to display a spinning activity indicator when the list contains no items.

 If the value of this property is `true` and the list contains no items, the list interface displays a spinning activity indicator
 in addition to content from the ``CPListTemplate/emptyViewTitleVariants`` and ``CPListTemplate/emptyViewSubtitleVariants``
 properties. You might enable this property if you display your list interface first and load its contents asynchronously.
 */
@property (nonatomic, assign) BOOL showsSpinnerWhileEmpty API_AVAILABLE(ios(18.4)) API_UNAVAILABLE(tvos);

#pragma mark - Assistant Cell

/**
 The object that provides the configuration attributes for the assistant cell.

 In an audio, video, or communication app, this property tells CarPlay whether to configure an additional row with a Siri action.
 The object in this property tells CarPlay the type of action to perform and where to display the row in your list interface.
 If you’re not creating an audio, video, or communication app, leave the value of this property set to `nil`.

 An audio or video app uses this cell to play media files, and a communication app uses this cell to initiate a call using Siri.
 CarPlay handles all interactions with the cell and reports results to your Intents extension using one of the following SiriKit intents:

 * The <doc://com.apple.documentation/documentation/intents/inplaymediaintent> type tells your audio or video app to play the specified media file.
 * The <doc://com.apple.documentation/documentation/intents/instartcallintent> type tells your communication app to start a call.

 If you modify this property when the list is visible, CarPlay automatically refreshes your app's interface to reflect the new value.
 */
@property (nonatomic, nullable, strong) CPAssistantCellConfiguration *assistantCellConfiguration API_AVAILABLE(ios(15.0)) API_UNAVAILABLE(tvos);


#pragma mark - Header Grid Buttons

/**
 The maximum number of grid buttons you can display in the header.

 If you initialize your list template with more buttons than the maximum, the list template ignores any buttons in your array past the specified maximum.
 */
@property (nonatomic, class, readonly) NSUInteger maximumHeaderGridButtonCount API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos);

/**
 The expected image size for any grid buttons you add to the header.

 This property specifies the size of the image in points. The trait collection in your ``CPInterfaceController`` provides
 the scale factor to apply to this size to get the image's dimensions in pixels. 
 */
@property (nonatomic, class, readonly) CGSize maximumGridButtonImageSize API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos);

/**
 Buttons to display in the header area above the list content.

 The list displays these buttons below the header in ``CPListTemplate/listHeader`` and above the items in the list.
 If you modify this property when the list is visible, CarPlay automatically refreshes the appearance of the header to reflect the new content.
 */
@property (nonatomic, nullable, copy) NSArray<CPGridButton *> *headerGridButtons API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(macos, watchos);

@end

API_UNAVAILABLE(macos, watchos, tvos)
API_DEPRECATED_WITH_REPLACEMENT("-[CPListItem handler]", ios(12.0, 14.0))
@protocol CPListTemplateDelegate <NSObject>

/**
 The user has selected an item in the list template.
 
 Your app has an opportunity to perform any necessary operations to prepare for completing
 this item selection. The list template will display a spinner after a short delay.
 
 You must call the completion block after your app has finished loading and updated its UI.
 
 @param listTemplate The list template containing this item
 @param item The item selected by the user
 @param completionHandler A completion block you must call after you have updated your UI.
 */
- (void)listTemplate:(CPListTemplate *)listTemplate didSelectListItem:(CPListItem *)item completionHandler:(void (^)(void))completionHandler API_DEPRECATED_WITH_REPLACEMENT("-[CPListItem handler]", ios(12.0, 14.0));

@end

NS_ASSUME_NONNULL_END
