//
//  CPMessageListItem.h
//  CarPlay
//
//  Copyright © 2019 Apple Inc. All rights reserved.
//

#import <CarPlay/CPListItemTypes.h>

NS_ASSUME_NONNULL_BEGIN

/**
 The maximum size for images in the leading and trailing regions of a message list item.

 This constant contains the maximum size for custom images you use with the ``CPMessageListItemLeadingConfiguration``
 and ``CPMessageListItemTrailingConfiguration`` types. The size values are in points. To get the pixel values, multiply
 this constant by the scale factor in the current traits collection for the vehicle, which you can get from the current
 ``CPInterfaceController`` object.
 */
extern CGSize const CPMaximumMessageItemImageSize;

/**
 The maximum size for images in the detail text image of a message list item.

 This constant contains the maximum size for images you assign to the ``CPMessageListItem/leadingDetailTextImage``
 property of a message list item. The size values are in points. To get the pixel values, multiply this constant by the scale factor
 in the current traits collection for the vehicle, which you can get from the current ``CPInterfaceController`` object.
 */
extern CGSize const CPMaximumMessageItemLeadingDetailTextImageSize;

/**
 Constants that indicate the type of symbol to display at the leading edge of a message list row.

 Use these constants to specify symbols that are common to conversations and contacts.
 */
typedef NS_ENUM(NSInteger, CPMessageLeadingItem) {
    /// An option to display no symbol.
    CPMessageLeadingItemNone = 0,

    /// An option to display a pin image in the row.
    CPMessageLeadingItemPin,
    
    /**
     An option to display a star image in the row.

     Use this option to mark a conversation or contact as a favorite item.
     */
    CPMessageLeadingItemStar
};

/**
 Constants that indicate the type of symbol to display at the trailing edge of a message list row.

 Use these constants to specify relevant symbols for the conversation or contact.
 */
typedef NS_ENUM(NSInteger, CPMessageTrailingItem) {
    /// An option to display no symbol.
    CPMessageTrailingItemNone,
    
    /// An option to display a mute symbol.
    CPMessageTrailingItemMute
};

/**
 A type that defines the content at the leading edge of a message list item’s row.

 A `CPMessageListItemLeadingConfiguration` object contains the content to display at the leading edge of the row for a
 ``CPMessageListItem``. Use this type to specify standard visual elements such as a symbol that indicates something is unread, or a star symbol
 for a favorite item. You can also specify a custom image to display before the rest of the message information. CarPlay places
 this content before the portion of the row that shows the conversation name, contact name, and other primary text.

 Create an instance of this type and configure it with the information you want to display for the current message list item. Initialize
 your ``CPMessageListItem`` object with the instance you create. You can also change the leading information later by assigning
 a new instance of this class to the ``CPMessageListItem/leadingConfiguration`` property of the item.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPMessageListItemLeadingConfiguration : NSObject

/**
 A Boolean value that indicates the unread status of the conversation.

 Specify this value at initialization time. When the value of this property is `true`, CarPlay displays an unread indicator in the
 row’s leading region. When the value is `false`, CarPlay doesn’t display this indicator.
 */
@property (nonatomic, readonly, getter=isUnread) BOOL unread;

/**
 The standard system symbol to display in the row’s leading region.

 Specify this information at initialization time.
 */
@property (nonatomic, readonly) CPMessageLeadingItem leadingItem;

/**
 The custom image to display in the row’s leading region.

 Specify this image at initialization time.
 */
@property (nonatomic, readonly, nullable) UIImage *leadingImage;

/**
 Creates the configuration object with the items to display at the leading edge of the row.

 - Parameters:
     - leadingItem: A standard system symbol to display. Specify ``CPMessageLeadingItem/none`` if you don’t want to display a standard symbol.
     - leadingImage: A custom image you provide. If the image originates from an asset catalog, CarPlay manages
        light and dark variants of your image and switches them when needed. If you specify an image larger or smaller than the value in
        ``CPMaximumMessageItemImageSize``, the initializer scales the image to that size. If the image contains an animated sequence,
        CarPlay shows only the first image in the sequence.
     - unread: A Boolean that indicates the unread status of the message. When you specify `true`, CarPlay marks the message as unread
        and tells Siri to read the message when someone interacts with the row. When you specify `false`, CarPlay doesn’t display an unread
        indicator and tells Siri to initiate a workflow for composing a message in response to interactions.
 - Returns: An initialized configuration object.
 */
- (instancetype)initWithLeadingItem:(CPMessageLeadingItem)leadingItem
                       leadingImage:(nullable UIImage *)leadingImage
                             unread:(BOOL)unread NS_SWIFT_NAME(init(leadingItem:leadingImage:unread:));

@end

/**
 A type that defines the content at the trailing edge of a message list item’s row.

 A `CPMessageListItemLeadingConfiguration` object contains the content to display at the trailing edge of the row for a
 ``CPMessageListItem``. Use this type to specify standard visual elements such as a mute button. You can also specify a custom
 image to display after the rest of the message information. CarPlay places this content after the portion of the row that shows
 the conversation name, contact name, and other primary text.

 Create an instance of this type and configure it with the information you want to display for the current message list item. Initialize
 your ``CPMessageListItem`` object with the instance you create. You can also change the trailing information later by assigning
 a new instance of this class to the ``CPMessageListItem/trailingConfiguration`` property of the item.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPMessageListItemTrailingConfiguration : NSObject

/**
 The standard system symbol to display in the row’s trailing region.

 Specify this information at initialization time.
 */
@property (nonatomic, readonly) CPMessageTrailingItem trailingItem;

/**
 The custom image to display in the row’s trailing region.

 Specify this image at initialization time.
 */

@property (nonatomic, readonly, nullable) UIImage *trailingImage;

/**
 Creates the configuration object with the items to display at the leading edge of the row.

 - Parameters:
     - trailingItem: A standard system symbol to display. Specify ``CPMessageTrailingItem/none`` if you don’t want to display a standard symbol.
     - trailingImage: A custom image you provide. If the image originates from an asset catalog, CarPlay manages
        light and dark variants of your image and switches them when needed. If you specify an image larger or smaller than the value in
        ``CPMaximumMessageItemImageSize``, the initializer scales the image to that size. If the image contains an animated sequence,
        CarPlay shows only the first image in the sequence.
 - Returns: An initialized configuration object.
 */
- (instancetype)initWithTrailingItem:(CPMessageTrailingItem)trailingItem
                       trailingImage:(nullable UIImage *)trailingImage;

@end

/**
 A list template row that manages a text message thread or contact.

 When your communication app displays a list of someone’s contacts or conversations, create the rows of your list using
 `CPMessageListItem` objects instead of a custom type. Message list items offer a standard way for communication apps to
 share conversation and contact information, while still giving you ways to customize the content for your app. Each row shows
 the name of the thread or contact and offers ways to display additional text and images. Rows also offer ways to show common
 information. For example, message list items offer standard ways to mark a conversation as unread or mark a contact as a favorite.

 Unlike most rows in a list, `CPMessageListItem` objects don’t require you to provide a handler to respond to interactions with
 the row. Interactions occur via Siri, which uses your app’s existing SiriKit support to compose, read, and reply to messages or
 phone calls. If you create the item with a phone number or email address, Siri initiates your app’s workflow for composing a message.
 If an item has an unread indicator, Siri reads the message. In all other cases, Siri initiates the message reply workflow. To support the
 required workflows, make sure to handle the <doc://com.apple.documentation/documentation/intents/insendmessageintent>,
 <doc://com.apple.documentation/documentation/intents/insearchformessagesintent>, and
 <doc://com.apple.documentation/documentation/intents/insetmessageattributeintent> types in your app’s SiriKit code.

 Each `CPMessageListItem` object you create has three regions: a leading region, a content region, and a trailing region. The leading
 region displays unread or favorite indicators and an optional image. The trailing region displays optional images and text that are
 relevant for your content. The content region contains the name of the contact or message thread and additional information you
 want the person to know. For example, a contact row might have additional text to explain whether it’s the person’s work or personal
 phone number. Configure this information when you first create the row and update it as needed using the properties of this class.

 > Note: You can use this class in your app only if it has the CarPlay communication entitlement.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPMessageListItem : NSObject <CPListTemplateItem>

/**
 Creates a message list item with the identifier for one of your app’s conversations.

 - Parameters:
     - conversationIdentifier: An app-specific conversation identifier. Specify a unique string your app can use to differentiate
        the conversation from others. CarPlay doesn’t display the provided string in the row. When someone selects the row, SiriKit provides
        this identifier to your app so you can identify the referenced conversation.
     - text: The main text to display in the row. When someone selects the row, Siri speaks the text.
     - leadingConfiguration: Configuration options for the leading edge of the row.
     - trailingConfiguration: Configuration options for the trailing edge of the row.
     - detailText: Additional text to display below the main text string. Specify `nil` to omit this string from the row.
     - trailingText: Additional text to display at the trailing edge of the row. Specify `nil` to omit this string from the row.
 - Returns: An initialized message list item to add to your list content.

 Use this initializer to create a row that represents a conversation with one or more people.
 */
- (instancetype)initWithConversationIdentifier:(NSString *)conversationIdentifier
                                          text:(NSString *)text
                          leadingConfiguration:(CPMessageListItemLeadingConfiguration *)leadingConfiguration
                         trailingConfiguration:(nullable CPMessageListItemTrailingConfiguration *)trailingConfiguration
                                    detailText:(nullable NSString *)detailText
                                  trailingText:(nullable NSString *)trailingText;

/**
 Creates a message list item with the identifier for one of your app’s conversations.

 - Parameters:
     - fullName: The full name of the contact. CarPlay displays this text prominently in the row. When someone selects the row,
        Siri speaks this name as part of the workflow for composing a message.
     - phoneOrEmailAddress: The contact’s phone or email address. Siri composes a message that targets the value you
        provide. CarPlay doesn’t display this text in the row.
     - leadingConfiguration: Configuration options for the leading edge of the row.
     - trailingConfiguration: Configuration options for the trailing edge of the row.
     - detailText: Additional text to display below the main text string. Specify `nil` to omit this string from the row.
     - trailingText: Additional text to display at the trailing edge of the row. Specify `nil` to omit this string from the row.
 - Returns: An initialized message list item to add to your list content.

 Use this initializer to create a row that represents a conversation with one or more people.
 */
- (instancetype)initWithFullName:(NSString *)fullName
             phoneOrEmailAddress:(NSString *)phoneOrEmailAddress
            leadingConfiguration:(CPMessageListItemLeadingConfiguration *)leadingConfiguration
           trailingConfiguration:(nullable CPMessageListItemTrailingConfiguration *)trailingConfiguration
                      detailText:(nullable NSString *)detailText
                    trailingText:(nullable NSString *)trailingText;

/**
 The primary text to display in the message list item’s row.

 CarPlay displays this string prominently in the message list item’s row. If you initialize the message list item with a conversation
 identifier, this property contains the string from the `text` parameter of the initializer. If you initialize it with a contact, this
 property contains the contact name.
 */
@property (nonatomic, copy, nullable) NSString *text;

/**
 The app-specific identifier for the message conversation.

 This property represents a unique string your app can use to identify the message conversation. CarPlay passes this string to
 your SiriKit intents during the message flows, but doesn’t use it otherwise. If you initialized the message list item with a contact,
 the value of this property is `nil`.
 */
@property (nonatomic, copy, nullable) NSString *conversationIdentifier;

/**
 The phone or email address of the contact.

 This property represents the primary way to communicate with the contact. CarPlay passes this string to your SiriKit intents during
 message flows, but doesn’t use it otherwise. If you initialized the message list item with a conversation identifier, the value of this property is `nil`.
 */
@property (nonatomic, copy, nullable) NSString *phoneOrEmailAddress;

/**
 Additional content to display at the leading edge of the row.

 This property specifies visual elements to display before the row text. For example, you can tell CarPlay to display an unread
 indicator or a custom image.
 */
@property (nonatomic, strong) CPMessageListItemLeadingConfiguration *leadingConfiguration;

/**
 Additional content to display at the trailing edge of the row.

 This property specifies visual elements to display after the row text. For example, you can tell CarPlay to display a mute button or a custom image.
 */
@property (nonatomic, strong, nullable) CPMessageListItemTrailingConfiguration *trailingConfiguration;

/**
 Additional text to display less prominently below the row’s main text.

 Specify the detail text at initialization time.
 */
@property (nonatomic, copy, nullable) NSString *detailText;

/**
 Additional text to display after the trailing configuration items.

 Specify the trailing text at initialization time. CarPlay places the text after any content from the ``CPMessageListItem/trailingConfiguration`` property.
 */
@property (nonatomic, copy, nullable) NSString *trailingText;

/**
 A Boolean value that indicates whether the row is enabled.

 When the value of this property is `true`, interactions with the row cause CarPlay to launch Siri to perform message-related tasks.
 When the value of this property is `false`, interactions with the row don’t trigger Siri.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled API_AVAILABLE(ios(15.0));

/**
 Custom information you want to store with the message list item.

 Store any app-specific data for the item in this property. For example, store the unique ID of the conversation or contact object.
 The item maintains a strong reference to the object you specify.
 */
@property (nonatomic, strong, nullable) id userInfo;

/**
 An image to display before the row’s detail text.

 CarPlay places the image in front of the text in ``CPMessageListItem/detailText`` and on the same line. If you specify an
 image larger or smaller than ``CPMaximumMessageItemLeadingDetailTextImageSize``, CarPlay scales your image to those
 dimensions. Use the image to add a visual element for your conversation or contact. For example, if you display the person’s
 phone number in the detail text, you might display an icon to indicate whether it’s their home or cellular phone.
 */
@property (nonatomic, copy, nullable) UIImage *leadingDetailTextImage API_AVAILABLE(ios(26.0));

@end

NS_ASSUME_NONNULL_END
