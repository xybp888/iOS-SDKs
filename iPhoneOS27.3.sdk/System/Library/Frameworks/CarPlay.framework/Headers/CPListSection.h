//
//  CPListSection.h
//  CarPlay
//
//  Copyright © 2018 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <CarPlay/CPListItemTypes.h>
#import <CarPlay/CPButton.h>

NS_ASSUME_NONNULL_BEGIN

/**
 The maximum size of images you include in section headers.

 This value is in points. To get the image dimensions in pixels, multiple the size values by the scale factor
 in the ``CPInterfaceController/carTraitCollection`` property of your interface controller.
 */
extern CGSize const CPMaximumListSectionImageSize;

/**
 A container that groups related items in a list interface.

 A `CPListSection` object contains one or more rows of a list interface and optional header information. In a list with a large number of rows,
 sections organize your content into logical groups so people can navigate it more easily. For example, an alphabetical list of songs
 might have sections for each letter of the alphabet. The section presents the rows in the order you specify and precedes them with
 any header information you provide.

 Create a `CPSection` item and fill it with the items you want to display. A single section can mix and match different item types; for example,
 you can include ``CPListItem`` and ``CPListImageRowItem`` objects in the same section. If you want to display a header
 for the section, provide that information at creation time along with the items. To display the sections in a list, initialize your
 ``CPListTemplate`` with the sections or call its ``CPListTemplate/updateSections(_:)`` method.

 > Note: The list interface displays a section only if it contains one or more items. Lists don’t display sections with zero items.

 Vehicles can impose restrictions on the number of sections and items in a single list. Get the maximum number of supported sections
 from the ``CPListTemplate/maximumSectionCount`` property of ``CPListTemplate``. Similarly, get the maximum number
 of items from the ``CPListTemplate/maximumItemCount`` property.
 */
API_AVAILABLE(ios(12.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPListSection : NSObject <NSSecureCoding>

#if __swift__
/**
 Creates a section with list items, a header, and a section index title.

 - Parameters:
     - items: An array of list items to include in the section. CarPlay displays your items in the same order as your array.
    Specify only ``CPListItem`` types with this initializer. If you specify an empty array, the list interface hides the section.
    Empty sections count against the maximum number of allowed sections.
     - header: Text to display in the area immediately above the items.    - headerSubtitle: Secondary text to display below the `header` text.
     - sectionIndexTitle: The string to display for this section in the index. For long lists, an index helps people navigate quickly to specific sections of content.
    If you specify a string with more than one character, CarPlay uses only the first character in the string.
 - Returns: A newly initialized list section.
 */
- (instancetype)initWithItems:(NSArray *)items
                       header:(nullable NSString *)header
            sectionIndexTitle:(nullable NSString *)sectionIndexTitle NS_REFINED_FOR_SWIFT;
#else
/**
 Creates a section with the provided items and header information.

 - Parameters:
     - items: The items to include in the section. CarPlay displays your items in the same order as your array. You can specify
    only ``CPListItem``, ``CPListImageRowItem``, and ``CPMessageListItem`` types in your array. You can’t specify custom types
    that conform to the ``CPListTemplateItem`` protocol. If you specify an empty array, the list interface hides the section.
    Empty sections count against the maximum number of allowed sections.
     - header: Text to display in the area immediately above the items. CarPlay formats the string to stand out in the list interface.
     - sectionIndexTitle: The string to display for this section in the index. For long lists, an index helps people navigate quickly to specific sections of content.
    If you specify a string with more than one character, CarPlay uses only the first character in the string.
 - Return: An initialized section object.
 */
- (instancetype)initWithItems:(NSArray <id <CPListTemplateItem>> *)items
                       header:(nullable NSString *)header
            sectionIndexTitle:(nullable NSString *)sectionIndexTitle;
#endif

/**
 Creates a section with list items, a header, a section index title, and section header details.

 - Parameters:
     - items: The items to include in the section. CarPlay displays your items in the same order as your array. You can specify only
    ``CPListItem``, ``CPListImageRowItem``, and ``CPMessageListItem`` types in your array. You can’t specify custom types
    that conform to the ``CPListTemplateItem`` protocol. If you specify an empty array, the list interface hides the section.
    Empty sections count against the maximum number of allowed sections.
     - header: Text to display in the area immediately above the items.    - headerSubtitle: Secondary text to display below the `header` text.
     - headerImage: An image to display in the header. If you initialize your image from an asset catalog resource, CarPlay manages
    light and dark variants of your image and switches them when needed. The ``CPMaximumListSectionImageSize`` constant
    contains the maximum dimensions for the image.
     - headerButton: An interactive button to display in the header. Include a button to give someone the ability to perform some section-related task.
     - sectionIndexTitle: The string to display for this section in the index. For long lists, an index helps people navigate quickly to specific sections of content.
    If you specify a string with more than one character, CarPlay uses only the first character in the string.
 - Returns: A newly initialized list section.

 CarPlay formats the header content based on the information you provide.
 */
- (instancetype)initWithItems:(NSArray <id <CPListTemplateItem>> *)items
                       header:(NSString *)header
               headerSubtitle:(nullable NSString *)headerSubtitle
                  headerImage:(nullable UIImage *)headerImage
                 headerButton:(nullable CPButton *)headerButton
            sectionIndexTitle:(nullable NSString *)sectionIndexTitle API_AVAILABLE(ios(15.0));

#if __swift__
/**
 Creates a section with the provided list items.

 - Parameters:
     - items: An array of list items to include in the section. CarPlay displays your items in the same order as your array.
    Specify only ``CPListItem`` types with this initializer. If you specify an empty array, the list interface hides the section.
    Empty sections count against the maximum number of allowed sections.
 - Return: An initialized section object.
 */
- (instancetype)initWithItems:(NSArray *)items NS_REFINED_FOR_SWIFT;
#else
/**
 Creates a section with the provided items.

 - Parameters:
     - items: The items to include in the section. CarPlay displays your items in the same order as your array. You can specify
    only ``CPListItem``, ``CPListImageRowItem``, and ``CPMessageListItem`` types in your array. You can’t specify custom types that
    conform to the ``CPListTemplateItem`` protocol. If you specify an empty array, the list interface hides the section. Empty sections
    count against the maximum number of allowed sections.
 - Return: An initialized section object.
 */
- (instancetype)initWithItems:(NSArray <id <CPListTemplateItem>> *)items;
#endif

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/**
 The main text to display in the header area of the section.
 */
@property (nullable, nonatomic, readonly, copy) NSString *header;


/// The secondary text to display in the header area of the section.
@property (nullable, nonatomic, readonly, copy) NSString *headerSubtitle API_AVAILABLE(ios(15.0));

/**
 The image to display in the header area of the section.

 This property contains the image you specified at initialization time. If you assign a new image to this property, create your
 <doc://com.apple.documentation/documentation/uikit/uiimage> type with an asset catalog resource whenever possible.
 From the asset catalog resources, CarPlay chooses the appropriate image resource automatically. For example, CarPlay chooses
 the light and dark variant of your image to match the vehicle settings.

 The ``CPMaximumListSectionImageSize`` constant contains the maximum supported size for images. To get the maximum image
 dimensions in pixels, multiple the maximum size values by the scale factor in the ``CPInterfaceController/carTraitCollection``
 property of your interface controller.
 */
@property (nullable, nonatomic, copy) UIImage *headerImage API_AVAILABLE(ios(15.0));

/// The button to display in the header area of the section.
@property (nullable, nonatomic, readonly, copy) CPButton *headerButton API_AVAILABLE(ios(15.0));

/**
 The string that identifies the current session in an index.

 For long lists, an index helps people navigate quickly to specific sections of content. This property contains the string you
 specified at initialization time. If your string contains more than one character, CarPlay displays only the first character in the index.
 */
@property (nullable, nonatomic, readonly, copy) NSString *sectionIndexTitle;

/**
 The items in the section.

 CarPlay displays items in the same order as the array in this property. This property contains only ``CPListItem``, ``CPListImageRowItem``,
 and ``CPMessageListItem`` item types.
 */
@property (nonatomic, readonly, copy) NSArray <id <CPListTemplateItem>> *items;

/**
 Returns the zero-based index of an item in the section.

 - Parameters:
   - item: The item to find in the section.
 - Returns: The zero-based index of the item, or <doc://com.apple.documentation/documentation/foundation/nsnotfound-4qp9h>
    if the item isn’t in the section.

 Call this method to retrieve the index of an item in the ``CPListSection/items`` array.
 */
- (NSUInteger)indexOfItem:(id <CPListTemplateItem>)item;

/**
 Returns the item at the specified index in the section.

 - Parameters:
   - index: The item's zero-based index in the section. If you specify an index outside of the bounds of the
    ``CPListSection/items`` array, this method raises an exception.
 - Returns: The item at the specified index.
 */
- (id <CPListTemplateItem>)itemAtIndex:(NSUInteger)index;

@end

NS_ASSUME_NONNULL_END
