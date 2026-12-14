//
//  CPListImageRowItem.h
//  CarPlay
//
//  Copyright © 2019 Apple Inc. All rights reserved.
//

#import <CarPlay/CPImageSet.h>
#import <CarPlay/CPListImageRowItemElement.h>
#import <CarPlay/CPListImageRowItemCardElement.h>
#import <CarPlay/CPListImageRowItemCondensedElement.h>
#import <CarPlay/CPListImageRowItemGridElement.h>
#import <CarPlay/CPListImageRowItemImageGridElement.h>
#import <CarPlay/CPListImageRowItemRowElement.h>
#import <CarPlay/CPListItemTypes.h>
#import <CarPlay/CPListSection.h>
#import <CarPlay/CPTemplate.h>

/**
 The maximum number of elements the row can display.

 This value impacts the number of items you can add to the ``CPListImageRowItem/elements`` array, which displays elements in a single row.
 */
extern NSUInteger const CPMaximumNumberOfGridImages;

NS_ASSUME_NONNULL_BEGIN

/**
 A row type that displays multiple sub-elements horizontally in a variety of styles.

 Create a `CPListImageRowItem` to display image-based content in the rows of your list interface. Each `CPListImageRowItem` represents
 a single row of content and displays one or more images side-by-side, giving the row a more grid-like appearance. You specify the images in each
 row using row elements, which are subclasses of `CPListImageRowItemElement`. Each row element subclass defines a unique visual style to apply
 to the image. You use elements to represent part of your app's content. For example, a music app might display a row for each
 playlist and fill the row with elements that represent albums in the playlist.

 Create one or more `CPListImageRowItem` types when building the content for your list interface, configure it with elements, and add them
 to a ``CPListSection`` object. For each element in the row, specify the image to display and any other relevant content. Use the same type
 for all elements in a single row. Configure the new row with optional closures if you want to respond when someone interacts with the
 row or one of its elements. Associate any app-specific data with the row using the ``CPListItem/userInfo`` property.

 Use one of the following types to specify the elements of a row:

 - term ``CPListImageRowItemRowElement``:  The type displays an image with some descriptive text.
 - term  ``CPListImageRowItemCardElement``: The type displays an image and text inside a card-like shape.
 - term ``CPListImageRowItemCondensedElement``: The type displays an image and text in a vertically condensed shape.
 - term ``CPListImageRowItemGridElement``: The type displays an image with a border shape.
 - term ``CPListImageRowItemImageGridElement``: The type displays text and an image with a border shape.

 Rows support a variable number of items, either on a single line or spread across multiple lines. The ``CPMaximumNumberOfGridImages``
 constant defines the maximum number of items you can include in a single row. If the row supports multiple lines, CarPlay adds extra lines as needed
 until it displays the items you provided. If the row supports only a single line, CarPlay displays as many elements as it can fit into one line and
 ignores the rest. Configure a single- or multi-line layout when initializing the row.

 To create a simpler layout with only one item per row, use the ``CPListItem`` type instead.
 */
API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListImageRowItem : NSObject <CPSelectableListItem>

/**
 Initialize a list image row item with a text string and an array of @c UIImage
 for the grid of images.
  
 When providing an image, your app should provide a @c UIImage that is display-ready. If necessary for the image, provide
 light and dark styles by using an asset from your asset catalog, prepared with light and dark styles
 or by using @c UIImageAsset to combine two @c UIImage instances into a single image with
 both styles.

 UIImageAsset is used to combine multiple UIImages with different trait collections into a single UIImage.
 
 @note The expected image size is given by +[CPListImageRowItem maximumImageSize]. Images provided will be resized to this size if necessary.

 @discussion To properly size your images, your app should size them to the display scale of the car screen.
 See -[CPInterfaceController carTraitCollection].
 */
- (instancetype)initWithText:(NSString *)text 
                      images:(NSArray<UIImage *> *)images API_DEPRECATED("Use initWithText:elements:allowsMultipleLines:", ios(14.0, 26.0));

/**
 Initialize a list image row item with a text string, an array of @c UIImage
 for the grid of images, and an array of @c NSString titles, one displayed below each image.

 The number of titles in the @c imageTitles list should be equal to the number of images in the
 @c images list.

 When providing an image, your app should provide a @c UIImage that is display-ready. If necessary for the image, provide
 light and dark styles by using an asset from your asset catalog, prepared with light and dark styles
 or by using @c UIImageAsset to combine two @c UIImage instances into a single image with
 both styles.

 UIImageAsset is used to combine multiple UIImages with different trait collections into a single UIImage.

 @note The expected image size is given by +[CPListImageRowItem maximumImageSize]. Images provided will be resized to this size if necessary.

 @discussion To properly size your images, your app should size them to the display scale of the car screen.
 See -[CPInterfaceController carTraitCollection].
 */
- (instancetype)initWithText:(NSString *)text
                      images:(NSArray<UIImage *> *)images
                 imageTitles:(NSArray<NSString *> *)imageTitles API_DEPRECATED("Use initWithText:elements:allowsMultipleLines:", ios(17.4, 26.0));

/**
 Initializes the row with the specified text and row elements.

 - Parameters:
     - text: The text to display above the row. Specify `nil` to omit the text.
     - elements: The row element types to display. Each row element type contains an image and some descriptive text.
        Limit the number of items in this parameter to the value in ``CPMaximumNumberOfGridImages``. If your array contains
        more elements than the maximum, CarPlay doesn’t store references to elements past the maximum number.
     - allowsMultipleLines: `true` if you allow the row to display multiple lines of elements. Specify `false` to display only
        one line of elements. If this parameter is `false` and the number of displayable elements don’t fit on one line, CarPlay displays
        only as many elements as it can and ignores the rest.
 - Returns: An initialized row with the specified row elements.
 */
- (instancetype)initWithText:(NSString * _Nullable)text
                    elements:(NSArray<CPListImageRowItemRowElement *> *)elements
         allowsMultipleLines:(BOOL)allowsMultipleLines API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos);

/**
 Initializes the row with the specified text and card-style elements.

 - Parameters:
     - text: The text to display above the row. Specify `nil` to omit the text.
     - elements: The card elements to display. Each element displays its image and text with a background tint color in a
        playing card shape. Limit the number of items in this parameter to the value in ``CPMaximumNumberOfGridImages``. If your array
        contains more elements than the maximum, CarPlay doesn’t store references to elements past the maximum number.
     - allowsMultipleLines: `true` if you allow the row to display multiple lines of elements. Specify `false` to display only one line of
        elements. If this parameter is `false` and the number of displayable elements don’t fit on one line, CarPlay displays only as many
        elements as it can and ignores the rest.
 - Returns: An initialized row with the specified card elements.
 */
- (instancetype)initWithText:(NSString * _Nullable)text
                cardElements:(NSArray<CPListImageRowItemCardElement *> *)elements
         allowsMultipleLines:(BOOL)allowsMultipleLines API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos);

/**
 Initializes the row with the specified text and condensed-height elements.

- Parameters:
    - text: The text to display above the row. Specify `nil` to omit the text.
    - elements: The condensed elements to display. Each element displays its image and text in a condensed-height format.
        Limit the number of items in this parameter to the value in ``CPMaximumNumberOfGridImages``. If your array contains more
        elements than the maximum, CarPlay doesn’t store references to elements past the maximum number.
    - allowsMultipleLines: `true` if you allow the row to display multiple lines of elements. Specify `false` to display only one line
        of elements. If this parameter is `false` and the number of displayable elements don’t fit on one line, CarPlay displays only as
        many elements as it can and ignores the rest.
- Returns: An initialized row with the specified condensed elements.
 */
- (instancetype)initWithText:(NSString * _Nullable)text
           condensedElements:(NSArray<CPListImageRowItemCondensedElement *> *)elements
         allowsMultipleLines:(BOOL)allowsMultipleLines API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos);

/**
 Initializes the row with the specified text and grid elements.

- Parameters:
    - text: The text to display above the row. Specify `nil` to omit the text.
    - elements: The grid elements to display. Each element displays only an image. Limit the number of items in this parameter to
        the value in ``CPMaximumNumberOfGridImages``. If your array contains more elements than the maximum, CarPlay doesn’t
        store references to elements past the maximum number.
    - allowsMultipleLines: `true` if you allow the row to display multiple lines of elements. Specify `false` to display only
        one line of elements. If this parameter is `false` and the number of displayable elements don’t fit on one line, CarPlay displays only
        as many elements as it can and ignores the rest.
- Returns: An initialized row with the specified grid elements.
 */
- (instancetype)initWithText:(NSString * _Nullable)text
                gridElements:(NSArray<CPListImageRowItemGridElement *> *)elements
         allowsMultipleLines:(BOOL)allowsMultipleLines API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos);

/**
 Initializes the row with the specified text and image grid elements.

- Parameters:
    - text: The text to display above the row. Specify `nil` to omit the text.
    - elements: The grid elements to display. Each element displays an image and minimal text. Limit the number of items in this
        parameter to the value in ``CPMaximumNumberOfGridImages``. If your array contains more elements than the maximum,
        CarPlay doesn’t store references to elements past the maximum number.
    - allowsMultipleLines: `true` if you allow the row to display multiple lines of elements. Specify `false` to display only one
        line of elements. If this parameter is `false` and the number of displayable elements don’t fit on one line, CarPlay displays only
        as many elements as it can and ignores the rest.
- Returns: An initialized row with the specified image grid elements.
 */
- (instancetype)initWithText:(NSString * _Nullable)text
           imageGridElements:(NSArray<CPListImageRowItemImageGridElement *> *)elements
         allowsMultipleLines:(BOOL)allowsMultipleLines API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos);

/**
 The row’s primary text.

 The row displays this text above the row’s elements.
 */
@property (nonatomic, copy, nullable) NSString *text;

/**
 App-specific data you associate with the item.

 Use this property to attach app-specific data to the row. For example, you might attach the model object from your app that
 corresponds to the data for the row and its elements. This information is strictly for your app’s usage, and CarPlay doesn’t use it.
 The default value of this property is `nil`.
 */
@property (nullable, nonatomic, strong) id userInfo;

/**
 The closure to run when someone interacts with any part of the row.

 After creating a `CPListImageRowItem`, set the value of this property to the closure you want CarPlay to run when someone
 interacts with the row. Define your closure to return no value and receive the following parameters:

 * The row the person selected, which is typically a `CPListImageRowItem` object.
 * A completion closure to call when you finish processing the selection

 In your closure, perform any necessary work and call the provided completion closure. CarPlay runs the closure on your app’s main queue,
 so finish your tasks as quickly as possible. If you need to perform work that might take longer to finish, perform that work asynchronously
 or on a background queue to avoid tying up the main queue.

 As soon as you complete all your work, including any asynchronous work, call the provided completion closure to let CarPlay know
 you’re done. Until you run the completion closure, CarPlay displays an asynchronous progress indicator in your list item. Running the
 closure removes this indicator so that people know the task finished.

 The following example shows the handler for a row that pushes a new page onto the app’s navigation stack. The owning type stores
 the current ``CPInterfaceController``  object in the `interfaceController` property and stores the template for the
 new page in the `newListPage` variable.

 ```swift
 myImageRow.handler = { row, completion in
     guard self.interfaceController != nil else {
         completion()
         return
     }
             
     self.interfaceController!.pushTemplate(newListPage, animated: true) { displayed, error in
         let result = displayed ? "appeared" : "returned an error"
         Swift.print(“Page \(result)")
     }
     completion()
 }
 ```

 To detect which of the row's elements someone selected, provide a closure in the ``CPListImageRowItem/listImageRowHandler`` property.
 */
@property (nullable, nonatomic, copy) void (^handler) (id <CPSelectableListItem> item,
                                                       dispatch_block_t completionBlock) API_AVAILABLE(ios(14.0)) API_UNAVAILABLE(tvos);

/**
 A Boolean value that indicates whether the item is enabled.

 When the value of this property is `true`, CarPlay displays the item normally and forwards interactions to the ``CPListImageRowItem/handler``
 and ``CPListImageRowItem/listImageRowHandler`` handlers. When the value of this property is `false`, CarPlay displays
 the item with a dimmed appearance and doesn’t forward interactions to your handlers. The default value of this property is `true`.
 */
@property (nonatomic, assign, getter=isEnabled) BOOL enabled API_AVAILABLE(ios(15.0));

/**
 Read-only access to the grid images shown in a row in the cell.
 
 @note The maximum number of images shown is @c CPMaximumNumberOfGridImages.
 If you supply more images, only the first @c CPMaximumNumberOfGridImages will be used.
 */
@property (nonatomic, strong, readonly) NSArray<UIImage *> *gridImages API_DEPRECATED("No longer supported", ios(14.0, 26.0));

/**
 Update the images displayed in this image row item. If this image row
 item is already displayed in a list template, this image row item will be
 automatically reloaded.
 
 When providing an image, your app should provide a @c UIImage that is display-ready. If necessary for the image, provide
 light and dark styles by using an asset from your asset catalog, prepared with light and dark styles
 or by using @c UIImageAsset to combine two @c UIImage instances into a single image with
 both styles.

 UIImageAsset is used to combine multiple UIImages with different trait collections into a single UIImage.
 
 @see To update/reload the title of the image row item, assign to
 the @c text property of the image row item.
 @see To update/reload the title labels displayed below each image, assign to
 the @c imageTitles property of the image row item.
 */
- (void)updateImages:(NSArray <UIImage *> *)gridImages API_DEPRECATED("No longer supported", ios(14.0, 26.0));

/**
 The titles displayed for each image in this image row item.

 @see To update/reload the title of the image row item, assign to
 the @c text property of the image row item.
 */
@property (nonatomic, copy, readonly) NSArray <NSString *> *imageTitles API_DEPRECATED("No longer supported", ios(17.4, 26.0));

/**
 The elements to display in the row.

 This property contains the elements you provided at initialization time. The type of the elements in this array depends on the initializer
 you used when you created the ``CPListImageRowItem`` object.

 To change the elements in the array, assign an updated value to this property. Make sure every element in the new array has the same type.
 If your array contains multiple element types, CarPlay chooses the first element type it finds and discards elements of other types.
 After you assign the new value, CarPlay refreshes the appearance of your list interface.
 */
@property (nonatomic, copy) NSArray<CPListImageRowItemElement *> *elements API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos);

/**
 A Boolean value that indicates whether the row displays elements on more than one line.

 When the value of this property is `true`, CarPlay adds extra lines until it displays all the elements. When the value of this property is
 `false`, CarPlay displays only a single line of elements. If there isn’t enough room to display all of the elements in a single line, CarPlay
 displays only as many elements as fit and ignores the rest.
 */
@property (nonatomic, readonly) BOOL allowsMultipleLines API_AVAILABLE(ios(26.0)) API_UNAVAILABLE(tvos);

/**
 The closure to run when someone interacts with one of the elements in the row.

 After creating a `CPListImageRowItem`, set the value of this property to the closure you want CarPlay to run when someone interacts
 with one of the row’s elements. Define your closure to return no value and receive the following parameters:

 * The row the person selected.
 * The zero-based index of the element the person selected. Use this value to fetch the element from the row’s ``CPListImageRowItem/elements`` array.
 * A completion closure to call when you finish processing the selection

 In your closure, perform any necessary work and call the provided completion closure. CarPlay runs the closure on your app’s main queue,
 so finish your tasks as quickly as possible. If you need to perform work that might take longer to finish, perform that work asynchronously
 or on a background queue to avoid tying up the main queue.

 As soon as you complete all your work, including any asynchronous work, call the provided completion closure to let CarPlay know you’re done.
 Until you run the completion closure, CarPlay displays an asynchronous progress indicator in your list item. Running the closure removes this
 indicator so that people know the task finished.

 The following example shows a handler for a row that contains ``CPListImageRowItemRowElement`` types. When someone selects an
 element, the handler validates the selected item and processes the selection before running the completion closure.

 ```swift
 row1.listImageRowHandler = { item, index, completion in
     guard let selectedItem = item.elements[index] as? CPListImageRowItemRowElement else {
         Swift.print("Expected a row element but got an unknown type.")
         completion()
         return
     }

     // Process the selected item...

     // Call the completion closure.
     completion()
 }
 ```
 */
@property (nullable, nonatomic, copy) void (^listImageRowHandler) (CPListImageRowItem *item,          // The image row item that the user selected.
                                                                   NSInteger index,                   // The index of the image in the image row item that the user selected.
                                                                   dispatch_block_t completionBlock); // A completion block you must call after processing the user's selection.


/**
 The expected image size for the grid images in your @c CPListImageRowItem. Images provided
 will be resized to this size.
 
 @discussion To properly size your images, your app should size them to the display scale of the car screen.
 See -[CPInterfaceController carTraitCollection].
 */
@property (nonatomic, class, readonly) CGSize maximumImageSize API_DEPRECATED("Use +[CPListImageRowItemElement maximumImageSize] on an appropriate element", ios(14.0, 26.0));

@end

NS_ASSUME_NONNULL_END
