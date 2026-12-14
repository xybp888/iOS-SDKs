//
//  CPListTemplateDetailsHeader.h
//  CarPlay
//
//  Copyright © 2025 Apple Inc. All rights reserved.
//

#import <CarPlay/CPButton.h>
#import <CarPlay/CPPlaybackConfiguration.h>
#import <CarPlay/CPTemplate.h>
#import <CarPlay/CPThumbnailImage.h>

NS_ASSUME_NONNULL_BEGIN

/**
 A header section that displays rich media content and action buttons above a list of items.

 A `CPListTemplateDetailsHeader` object stores header content to display at the top of a list interface. You create this type
 and specify the title and subtitle text, thumbnail image, and optional action buttons you want to display in the header section of your list.
 CarPlay takes the content you provide and displays it for you, adapting the content automatically to different screen sizes and interface styles.

 To add a header to your list interface, create a `CPListTemplateDetailsHeader` and assign it to your ``CPListTemplate`` object.
 After creating the list template object, assign your header to the template’s ``CPListTemplate/listHeader`` property. If you
 assign a header to your list template after the template is visible on the vehicle’s display, CarPlay updates the list interface to display the header.
 */
API_AVAILABLE(ios(26.4)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
CARPLAY_TEMPLATE_UI_ACTOR
@interface CPListTemplateDetailsHeader: NSObject <NSSecureCoding, CPPlayableItem>

/**
 Creates a details header with a thumbnail image, optional text, and action buttons.

 - Parameters:
     - thumbnail: The thumbnail image to display in the header. This type displays the image you specify and any optional overlay content.
     - title: The primary text to display in the header. Specify `nil` if you don’t want to display the title text.
     - subtitle: The secondary text to display below the title. Specify `nil` if you don’t want to display the secondary text.
     - actionButtons: An array of actions someone can perform. CarPlay displays the buttons in the same order they appear in the array.
        The ``CPListTemplateDetailsHeader/maximumActionButtonCount`` property specifies the maximum number of buttons
        that CarPlay includes in the header. If your array contains more buttons than the maximum, CarPlay ignores any extra buttons.
 - Returns: An initialized details header you can assign to your ``CPListTemplate`` object.

 Although the `title` and `subtitle` parameters are optional, specify one or both whenever possible to convey meaningful information.
 For example, if the list shows the songs of an album, you might display the album title in the header.
 */
- (instancetype)initWithThumbnail:(CPThumbnailImage *)thumbnail
                            title:(nullable NSString *)title
                         subtitle:(nullable NSString *)subtitle
                    actionButtons:(NSArray <CPButton *> *)actionButton API_AVAILABLE(ios(26.4));

/**
 Creates a details header with a thumbnail image, optional text, and action buttons.

- Parameters:
    - thumbnail: The thumbnail image to display in the header. This type displays the image you specify plus optional overlay content.
    - title: The primary text to display in the header. Specify `nil` if you don’t want to display the title text.
    - subtitle: The secondary text to display below the title. Specify `nil` if you don’t want to display the subtitle text.
    - bodyVariants: Additional text to display below the `subtitle`. Specify strings in the preferred display order, and provide strings of
        different lengths. CarPlay chooses the first string from the array that fits the available space. Specify `nil` if you don’t want to
        display any text below the subtitle.
    - actionButtons: An array of actions someone can perform. CarPlay displays the buttons in the same order they appear in the array.
        The ``CPListTemplateDetailsHeader/maximumActionButtonCount`` property specifies the maximum number of buttons that
        CarPlay includes in the header. If your array contains more buttons than the maximum, CarPlay ignores any extra buttons.
- Returns: An initialized header object you can assign to your ``CPListTemplate`` object.

 Although the `title` and `subtitle` parameters are optional, provide one or both whenever possible to convey meaningful information.
 For example, if the list shows the songs of an album, you might display the album title in the header.
 */
- (instancetype)initWithThumbnail:(CPThumbnailImage *)thumbnail
                            title:(nullable NSString *)title
                         subtitle:(nullable NSString *)subtitle
                     bodyVariants:(NSArray<NSAttributedString *> *)bodyVariants
                    actionButtons:(NSArray<CPButton *> *)actionButtons API_AVAILABLE(ios(26.4));

/**
 The thumbnail image to display in the header.

 The image in this property represents the primary visual content of the header. You can augment the thumbnail image to include
 overlays or playback progress indicators. For example, you can place sports scores on top the image using a sports overlay.
 */
@property (nonatomic, strong) CPThumbnailImage *thumbnail API_AVAILABLE(ios(26.4));

/**
 The primary text to display in the header.

 Use this property to specify song titles, show names, or primary content descriptions. The text from this property appears prominently
 below or alongside the thumbnail image in the header area.
 */
@property (nonatomic, copy, nullable) NSString *title API_AVAILABLE(ios(26.4));

/**
 The text to display in the header below the title.

 Use this property to specify additional metadata or contextual information about the content. For example, you might specify the name
 of an artist or a description of an episode. The text from this property appears below the title, and it displays with reduced visual prominence.
 */
@property (nonatomic, copy, nullable) NSString *subtitle API_AVAILABLE(ios(26.4));

/**
 An optional array of localized strings to display beneath the subtitle.

 Specify strings in the array from most to least preferred. The system chooses the first string that fits the available space and displays it below the subtitle.
 */
@property (nonatomic, copy) NSArray<NSAttributedString *> *bodyVariants API_AVAILABLE(ios(26.4));

/**
 An array of action buttons to display in the header.

 Use the buttons to give people a way to perform relevant interactions on your content. Limit the number of buttons to the maximum value, which is
 available in the ``CPListTemplateDetailsHeader/maximumActionButtonCount`` property. The system displays the buttons horizontally in
 the header in the same order they appear in this array.
 
 If you assign a ``CPPlaybackConfiguration`` object to the header's inherited ``CPPlayableItem/playbackConfiguration`` property, that
 object replaces the appearance of the first button in the array. The new appearance contains play/pause controls and other media-related information
 to support media playback. When someone interacts with the play/pause controls, CarPlay calls your button's handler, which you use to start or stop playback.
 */
@property (nonatomic, copy) NSArray <CPButton *> *actionButtons API_AVAILABLE(ios(26.4));

/**
 A Boolean value that indicates whether to apply a custom background style to the header.

When the value of this property is `true`, the system uses perceptually aware color transformations to create a background from the
 header’s thumbnail image. The background adapts to the current interface style preferences and adjusts automatically to light and
 dark interfaces. When the value of this property is `false`, CarPlay displays the standard background. The default value of this property is `false`.
 */
@property (nonatomic, assign, getter=wantsAdaptiveBackgroundStyle) BOOL adaptiveBackgroundStyle API_AVAILABLE(ios(26.4));

/**
 The maximum number of action buttons the header can display.

 When configuring a header, use this class property to determine how many ``CPButton`` types you can include in the header.
 CarPlay limits the total number of buttons to ensure usability and a readable layout. If you configure the header with more than the maximum
 number of buttons, CarPlay ignores any extra buttons.
 */
@property (nonatomic, readonly, class) NSInteger maximumActionButtonCount API_AVAILABLE(ios(26.4));

/**
 The maximum size of the images you use to create action buttons.

 An action button displays an image to represent the intended action. This property contains the maximum supported image dimensions in points.
 */
@property (nonatomic, readonly, class) CGSize maximumActionButtonSize API_AVAILABLE(ios(26.4));

@end


NS_ASSUME_NONNULL_END
