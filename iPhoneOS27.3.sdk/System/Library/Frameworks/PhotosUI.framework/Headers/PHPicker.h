//
//  PHPicker.h
//  PhotosUI
//
//  Copyright © 2020 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>

#if TARGET_OS_IPHONE
#import <UIKit/UIKit.h>
#else
#import <AppKit/AppKit.h>
#endif // TARGET_OS_IPHONE

NS_ASSUME_NONNULL_BEGIN

@class PHPhotoLibrary;

NS_REFINED_FOR_SWIFT
typedef NS_ENUM(NSInteger, PHAssetPlaybackStyle);

/// A mode that determines which representation \c PHPickerViewController should provide for an asset given a type identifier, if multiple representations are available.
typedef NS_ENUM(NSInteger, PHPickerConfigurationAssetRepresentationMode) {
    /// Uses the best representation determined by the system. This may change in future releases.
    PHPickerConfigurationAssetRepresentationModeAutomatic = 0,
    /// Uses the current representation to avoid transcoding if possible.
    PHPickerConfigurationAssetRepresentationModeCurrent = 1,
    /// Uses the most compatible representation if possible, even if transcoding is required.
    PHPickerConfigurationAssetRepresentationModeCompatible = 2,
} NS_SWIFT_SENDABLE API_AVAILABLE(ios(14), macos(13)) API_UNAVAILABLE(watchos) API_UNAVAILABLE(tvos);

/// An enum that determines how \c PHPickerViewController handles user selection.
typedef NS_ENUM(NSInteger, PHPickerConfigurationSelection) {
    /// Uses the default selection behavior.
    PHPickerConfigurationSelectionDefault = 0,
    /// Uses the selection order made by the user. Selected assets are numbered.
    PHPickerConfigurationSelectionOrdered = 1,
    /// Selection can be delivered continuously.
    PHPickerConfigurationSelectionContinuous API_AVAILABLE(ios(17), macos(14)) API_UNAVAILABLE(watchos) = 2,
    /// Selection can be delivered continuously and uses the selection order made by the user. Selected assets are numbered.
    PHPickerConfigurationSelectionContinuousAndOrdered API_AVAILABLE(ios(17), macos(14)) API_UNAVAILABLE(watchos) = 3,
} NS_SWIFT_SENDABLE API_AVAILABLE(ios(15), macos(13)) API_UNAVAILABLE(watchos) API_UNAVAILABLE(tvos);

/// An enum that determines the mode of \c PHPickerViewController.
typedef NS_ENUM(NSInteger, PHPickerMode) {
    /// Default picker mode.
    PHPickerModeDefault API_AVAILABLE(ios(17), macos(14)) API_UNAVAILABLE(watchos) = 0,
    /// Compact picker mode (single row).
    PHPickerModeCompact API_AVAILABLE(ios(17), macos(14)) API_UNAVAILABLE(watchos) = 1,
} NS_REFINED_FOR_SWIFT API_AVAILABLE(ios(17), macos(14)) API_UNAVAILABLE(watchos) API_UNAVAILABLE(tvos);

/// Constants that specify one or a set of \c PHPickerViewController capabilities.
typedef NS_OPTIONS(NSUInteger, PHPickerCapabilities) {
    /// No specified capabilities.
    PHPickerCapabilitiesNone = 0,
    /// The search bar.
    PHPickerCapabilitiesSearch = 1 << 0,
    /// The staging area.
    PHPickerCapabilitiesStagingArea = 1 << 1,
    /// The sidebar or the albums tab.
    PHPickerCapabilitiesCollectionNavigation = 1 << 2,
    /// The "Cancel" and the "Add" (if possible) button.
    PHPickerCapabilitiesSelectionActions = 1 << 3,
    /// The intervention UI explaining potential risks for kids or teens if a sensitive asset is selected. Analysis and intervention will only be performed if "Communication Safety" is enabled in ScreenTime.
    PHPickerCapabilitiesSensitivityAnalysisIntervention = 1 << 4,
    /// Automatically updates the interactive dismissal state.
    PHPickerCapabilitiesAutomaticInteractiveDismissal API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3)) = 1 << 5,
    /// Automatically updates the preferred content size.
    PHPickerCapabilitiesAutomaticPreferredContentSize API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3)) = 1 << 6,
    /// The sidebar for navigation.
    PHPickerCapabilitiesSidebar API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3)) = 1 << 7,
} API_AVAILABLE(ios(17), macos(14)) API_UNAVAILABLE(watchos, tvos);

/// Constants that specify metadata options for \c PHPickerViewController.
typedef NS_OPTIONS(NSUInteger, PHPickerMetadataOptions) {
    /// No metadata options.
    PHPickerMetadataOptionsNone = 0,
    /// Remove location metadata.
    PHPickerMetadataOptionsRemoveLocation = 1 << 0,
    /// Remove captions metadata.
    PHPickerMetadataOptionsRemoveCaptions = 1 << 1,
    /// Remove the metadata that marks the asset as an Apple Reference Image.
    PHPickerMetadataOptionsRemoveAppleReferenceImage API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3)) = 1 << 2,
    /// Remove keyword metadata.
    PHPickerMetadataOptionsRemoveKeywords API_AVAILABLE(ios(27), macos(27), visionos(27)) = 1 << 3,
} API_AVAILABLE(ios(27), macos(27), visionos(27)) API_UNAVAILABLE(watchos, tvos);

/// An enum that determines the minimum length for the thumbnail.
typedef NS_ENUM(NSInteger, PHPickerThumbnailSize) {
    /// Minimum length is about 100 pixels.
    PHPickerThumbnailSizeSmall = 1,
    /// Minimum length is about 360 pixels.
    PHPickerThumbnailSizeStandard = 2,
} API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3)) API_UNAVAILABLE(watchos, tvos);

/// An enum that determines the primary button type for the picker.
typedef NS_ENUM(NSInteger, PHPickerPrimaryButtonType) {
    /// The system chooses the primary button based on context.
    PHPickerPrimaryButtonTypeAutomatic = 0,
    /// No primary button is shown.
    PHPickerPrimaryButtonTypeHidden = 1,
    /// An "Add" button.
    PHPickerPrimaryButtonTypeAdd = 2,
    /// A "Done" button.
    PHPickerPrimaryButtonTypeDone = 3,
    /// An "Edit" button.
    PHPickerPrimaryButtonTypeEdit = 4,
    /// A "Save" button.
    PHPickerPrimaryButtonTypeSave = 5,
    /// A "Next" button.
    PHPickerPrimaryButtonTypeNext = 6,
    /// A "Choose" button.
    PHPickerPrimaryButtonTypeChoose = 7,
    /// A "Continue" button.
    PHPickerPrimaryButtonTypeContinue = 8,
} API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3)) API_UNAVAILABLE(watchos, tvos);

/// An enum that determines the secondary button type for the picker.
typedef NS_ENUM(NSInteger, PHPickerSecondaryButtonType) {
    /// The system chooses the secondary button based on context.
    PHPickerSecondaryButtonTypeAutomatic = 0,
    /// No secondary button is shown.
    PHPickerSecondaryButtonTypeHidden = 1,
    /// A "Cancel" button.
    PHPickerSecondaryButtonTypeCancel = 2,
    /// A "Back" button.
    PHPickerSecondaryButtonTypeBack = 3,
    /// A "Close" button.
    PHPickerSecondaryButtonTypeClose = 4,
    /// A "Clear" button that clears the current selection.
    PHPickerSecondaryButtonTypeClear = 5,
} API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3)) API_UNAVAILABLE(watchos, tvos);

NS_ASSUME_NONNULL_END

API_AVAILABLE_BEGIN(ios(14), macos(13))
API_UNAVAILABLE_BEGIN(tvos, watchos)
NS_ASSUME_NONNULL_BEGIN

/// A search text for \c PHPickerViewController.
OS_EXPORT
NS_REFINED_FOR_SWIFT
API_AVAILABLE(ios(27), macos(27), visionos(27))
API_UNAVAILABLE(watchos)
@interface PHPickerSearchText : NSObject <NSCopying>

/// Whether the search field should be focused when the picker opens, or when this search text is updated via \c PHPickerUpdateConfiguration. Default is \c NO.
@property (nonatomic) BOOL prefersAutomaticFocus API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// Creates a search text from a string.
- (instancetype)initWithString:(NSString *)string API_AVAILABLE(ios(27), macos(27), visionos(27));

#if TARGET_OS_IOS && !TARGET_OS_VISION
/// Creates a search text from a photo search suggestion.
- (instancetype)initWithPhotoSearchSuggestion:(UIPhotoSearchSuggestion *)suggestion API_AVAILABLE(ios(27)) API_UNAVAILABLE(macCatalyst, macos, visionos);
#endif

- (instancetype)init NS_UNAVAILABLE;

@end

/// A filter that restricts which types of assets \c PHPickerViewController can show.
OS_EXPORT
NS_REFINED_FOR_SWIFT
API_UNAVAILABLE(watchos)
@interface PHPickerFilter : NSObject <NSCopying>

/// The filter for images.
@property (nonatomic, class, readonly) PHPickerFilter *imagesFilter API_UNAVAILABLE(watchos);

/// The filter for videos.
@property (nonatomic, class, readonly) PHPickerFilter *videosFilter;

/// The filter for live photos.
@property (nonatomic, class, readonly) PHPickerFilter *livePhotosFilter;

/// The filter for Depth Effect photos.
@property (nonatomic, class, readonly) PHPickerFilter *depthEffectPhotosFilter API_AVAILABLE(ios(16));

/// The filter for bursts.
@property (nonatomic, class, readonly) PHPickerFilter *burstsFilter API_AVAILABLE(ios(16));

/// The filter for panorama photos.
@property (nonatomic, class, readonly) PHPickerFilter *panoramasFilter API_AVAILABLE(ios(15));

/// The filter for screenshots.
@property (nonatomic, class, readonly) PHPickerFilter *screenshotsFilter API_AVAILABLE(ios(15));

/// The filter for screen recordings.
@property (nonatomic, class, readonly) PHPickerFilter *screenRecordingsFilter API_AVAILABLE(ios(15));

/// The filter for Cinematic videos.
@property (nonatomic, class, readonly) PHPickerFilter *cinematicVideosFilter API_AVAILABLE(ios(16));

/// The filter for Slow-Mo videos.
@property (nonatomic, class, readonly) PHPickerFilter *slomoVideosFilter API_AVAILABLE(ios(15));

/// The filter for time-lapse videos.
@property (nonatomic, class, readonly) PHPickerFilter *timelapseVideosFilter API_AVAILABLE(ios(15));

/// The filter for spatial media.
@property (nonatomic, class, readonly) PHPickerFilter *spatialMediaFilter API_AVAILABLE(ios(18), macos(15), visionos(2));

/// The filter for media with a landscape aspect ratio.
@property (nonatomic, class, readonly) PHPickerFilter *landscapeAspectRatioFilter API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The filter for media with a portrait aspect ratio.
@property (nonatomic, class, readonly) PHPickerFilter *portraitAspectRatioFilter API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// Returns a new filter based on the asset playback style.
+ (PHPickerFilter *)playbackStyleFilter:(PHAssetPlaybackStyle)playbackStyle API_AVAILABLE(ios(15));

/// Returns a new filter formed by OR-ing the filters in a given array.
+ (PHPickerFilter *)anyFilterMatchingSubfilters:(NSArray<PHPickerFilter *> *)subfilters;

/// Returns a new filter formed by AND-ing the filters in a given array.
+ (PHPickerFilter *)allFilterMatchingSubfilters:(NSArray<PHPickerFilter *> *)subfilters API_AVAILABLE(ios(15));

/// Returns a new filter formed by negating the given filter.
+ (PHPickerFilter *)notFilterOfSubfilter:(PHPickerFilter *)subfilter API_AVAILABLE(ios(15));

- (instancetype)init NS_UNAVAILABLE;

@end

/// An aspect ratio for the items that \c PHPickerViewController shows.
OS_EXPORT
NS_REFINED_FOR_SWIFT
API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3))
@interface PHPickerAspectRatio : NSObject <NSCopying>

/// Aspect ratio based on the device.
@property (nonatomic, class, readonly) PHPickerAspectRatio *deviceAspectRatio API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// Creates a custom aspect ratio (width / height).
/// @param aspectRatio The ratio of an item's width to its height. Must be greater than 0.
- (instancetype)initWithAspectRatio:(CGFloat)aspectRatio NS_DESIGNATED_INITIALIZER API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

- (instancetype)init NS_UNAVAILABLE;

@end

/// An update configuration for \c PHPickerViewController.
OS_EXPORT
NS_REFINED_FOR_SWIFT
API_AVAILABLE(ios(17), macos(14))
@interface PHPickerUpdateConfiguration : NSObject <NSCopying>

/// The maximum number of assets that can be selected.
@property (nonatomic) NSInteger selectionLimit API_AVAILABLE(ios(17), macos(14));

/// The minimum number of items that should be selected. Default is \c NSNotFound.
/// @discussion Setting \c minimumSelectionLimit to \c NSNotFound means 1 without preselection and 0 with preselection.
@property (nonatomic) NSInteger minimumSelectionLimit API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// Edges of the picker that have no margin between the content and the edge (e.g. without bars in between).
@property (nonatomic) NSDirectionalRectEdge edgesWithoutContentMargins API_AVAILABLE(ios(17), macos(14));

/// The search text for the picker.
@property (nonatomic, copy, nullable) PHPickerSearchText *searchText API_AVAILABLE(ios(27), macos(27), visionos(27));

/// The localized title to override the default title when the picker is presented. Default is \c nil.
@property (nonatomic, copy, nullable) NSString *title API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The localized string to be shown when the picker is presented. Default is \c nil.
@property (nonatomic, copy, nullable) NSString *prompt API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The primary button type. Default is \c PHPickerPrimaryButtonTypeAutomatic.
@property (nonatomic) PHPickerPrimaryButtonType primaryButtonType API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The secondary button type. Default is \c PHPickerSecondaryButtonTypeAutomatic.
@property (nonatomic) PHPickerSecondaryButtonType secondaryButtonType API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The collection of items to be shown. Default is \c nil.
/// @discussion An identifier that doesn't resolve is treated as \c nil.
@property (nonatomic, copy, nullable) NSString *containerIdentifier API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

@end

/// A configuration for \c PHPickerViewController.
OS_EXPORT
NS_REFINED_FOR_SWIFT
API_UNAVAILABLE(watchos)
@interface PHPickerConfiguration : NSObject <NSCopying>

/// The preferred representation mode of selected assets. Default is \c PHPickerConfigurationAssetRepresentationModeAutomatic.
/// @discussion Setting \c preferredAssetRepresentationMode to \c PHPickerConfigurationAssetRepresentationModeAutomatic means the best representation determined by the system will be used.
@property (nonatomic) PHPickerConfigurationAssetRepresentationMode preferredAssetRepresentationMode API_UNAVAILABLE(watchos);

/// The selection behavior of the picker. Default is \c PHPickerConfigurationSelectionDefault.
@property (nonatomic) PHPickerConfigurationSelection selection API_AVAILABLE(ios(15)) API_UNAVAILABLE(watchos);

/// The maximum number of assets that can be selected. Default is 1.
/// @discussion Setting \c selectionLimit to 0 means maximum supported by the system.
@property (nonatomic) NSInteger selectionLimit API_UNAVAILABLE(watchos);

/// The minimum number of items that should be selected. Default is \c NSNotFound.
/// @discussion Setting \c minimumSelectionLimit to \c NSNotFound means 1 without preselection and 0 with preselection.
@property (nonatomic) NSInteger minimumSelectionLimit API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// Types of assets that can be shown. Default is \c nil.
/// @discussion Setting \c filter to \c nil means all asset types can be shown.
@property (nonatomic, copy, nullable) PHPickerFilter *filter API_UNAVAILABLE(watchos);

/// Local identifiers of assets to be shown as selected when the picker is presented. Default is an empty array.
/// @discussion \c preselectedAssetIdentifiers should be an empty array if \c selectionLimit is 1 or \c photoLibrary is not specified. Returned item providers for preselected assets are always empty.
@property (nonatomic, copy) NSArray<NSString *> *preselectedAssetIdentifiers API_AVAILABLE(ios(15)) API_UNAVAILABLE(watchos);

/// The mode of the picker. Default is \c PHPickerModeDefault.
@property (nonatomic) PHPickerMode mode API_AVAILABLE(ios(17), macos(14)) API_UNAVAILABLE(watchos);

/// Edges of the picker that have no margin between the content and the edge (e.g. without bars in between). Default is \c NSDirectionalRectEdgeNone.
@property (nonatomic) NSDirectionalRectEdge edgesWithoutContentMargins API_AVAILABLE(ios(17), macos(14));

/// Capabilities of the picker that should be disabled. Default is \c PHPickerCapabilitiesNone.
@property (nonatomic) PHPickerCapabilities disabledCapabilities API_AVAILABLE(ios(17), macos(14));

/// Metadata options for the picker. Default is \c PHPickerMetadataOptionsNone.
@property (nonatomic) PHPickerMetadataOptions metadataOptions API_AVAILABLE(ios(27), macos(27), visionos(27));

/// The search text for the picker. Default is \c nil.
@property (nonatomic, copy, nullable) PHPickerSearchText *searchText API_AVAILABLE(ios(27), macos(27), visionos(27));

/// The primary button type. Default is \c PHPickerPrimaryButtonTypeAutomatic.
@property (nonatomic) PHPickerPrimaryButtonType primaryButtonType API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The secondary button type. Default is \c PHPickerSecondaryButtonTypeAutomatic.
@property (nonatomic) PHPickerSecondaryButtonType secondaryButtonType API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The aspect ratio of items in the picker. Default is \c nil.
@property (nonatomic, copy, nullable) PHPickerAspectRatio *aspectRatio API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The collection of items that can be shown. Default is \c nil.
/// @discussion Setting \c containerIdentifier to \c nil means items in any collection can be shown. An identifier that doesn't resolve is treated as \c nil.
@property (nonatomic, copy, nullable) NSString *containerIdentifier API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The localized title to override the default title when the picker is presented. Default is \c nil.
@property (nonatomic, copy, nullable) NSString *title API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// The localized string to be shown when the picker is presented. Default is \c nil.
@property (nonatomic, copy, nullable) NSString *prompt API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// Initializes a new configuration with the \c photoLibrary the picker should use.
- (instancetype)initWithPhotoLibrary:(PHPhotoLibrary *)photoLibrary API_UNAVAILABLE(watchos);

/// Initializes a new configuration with the system photo library. This configuration never returns asset identifiers.
- (instancetype)init API_UNAVAILABLE(watchos);

@end

/// A user selected asset from \c PHPickerViewController.
OS_EXPORT
NS_REFINED_FOR_SWIFT
API_UNAVAILABLE(watchos)
@interface PHPickerResult : NSObject

/// Representations of the selected asset.
@property (nonatomic, readonly) NSItemProvider *itemProvider API_UNAVAILABLE(watchos);

/// The local identifier of the selected asset.
@property (nonatomic, readonly, nullable) NSString *assetIdentifier API_UNAVAILABLE(watchos);

/// Returns a thumbnail using the provided \c PHPickerThumbnailSize.
/// @param preferredSize A size recommendation for the thumbnail.
/// @param resultHandler Completion handler which returns either the thumbnail URL or an error. On success \c url is non-nil and \c error is \c nil; on failure \c url is \c nil and \c error is non-nil. The file at the URL is removed when the handler returns, so copy it to keep it.
- (void)requestThumbnailImageURLForPreferredSize:(PHPickerThumbnailSize)preferredSize resultHandler:(void (^)(NSURL * _Nullable url, NSError * _Nullable error))resultHandler API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

- (instancetype)init NS_UNAVAILABLE;

@end

@class PHPickerViewController;

/// A set of methods that the delegate must implement to respond to \c PHPickerViewController user events.
OS_EXPORT
NS_SWIFT_UI_ACTOR
NS_REFINED_FOR_SWIFT
API_UNAVAILABLE(watchos)
@protocol PHPickerViewControllerDelegate <NSObject>

/// Called when the user completes a selection or dismisses \c PHPickerViewController using the cancel button.
/// @discussion The picker won't be automatically dismissed when this method is called.
- (void)picker:(PHPickerViewController *)picker didFinishPicking:(NSArray<PHPickerResult *> *)results API_UNAVAILABLE(watchos);

@optional

/// Called when the user taps the primary button.
/// @discussion The picker won't be automatically dismissed when this method is called.
- (void)pickerDidPerformPrimaryAction:(PHPickerViewController *)picker API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

/// Called when the user taps the secondary button.
/// @discussion The picker won't be automatically dismissed when this method is called.
- (void)pickerDidPerformSecondaryAction:(PHPickerViewController *)picker API_AVAILABLE(ios(27.3), macos(27.3), visionos(27.3));

@end

/// A picker that manages the system interfaces for choosing assets from the user's photo library and delivers the results of those interactions to a delegate.
/// @discussion The picker is intended to be used as-is and does not support subclassing. It is out-of-process, so photo library access authorization is not needed. The view hierarchy for the picker is private and must not be modified.
OS_EXPORT
API_UNAVAILABLE(watchos)
#if __has_include(<UIKit/UIViewController.h>) && TARGET_OS_IPHONE
@interface PHPickerViewController : UIViewController
#elif __has_include(<AppKit/NSViewController.h>)
@interface PHPickerViewController : NSViewController
#else
@interface PHPickerViewController : NSObject
#endif // __has_include(<UIKit/UIViewController.h>) && TARGET_OS_IPHONE

/// The configuration passed in during initialization.
@property (nonatomic, copy, readonly) PHPickerConfiguration *configuration NS_REFINED_FOR_SWIFT API_UNAVAILABLE(watchos);

/// The delegate to be notified.
@property (nonatomic, weak) id<PHPickerViewControllerDelegate> delegate NS_REFINED_FOR_SWIFT API_UNAVAILABLE(watchos);

/// Initializes a new picker with the \c configuration the picker should use.
- (instancetype)initWithConfiguration:(PHPickerConfiguration *)configuration NS_DESIGNATED_INITIALIZER NS_REFINED_FOR_SWIFT API_UNAVAILABLE(watchos);

/// Updates the picker using the configuration.
- (void)updatePickerUsingConfiguration:(PHPickerUpdateConfiguration *)configuration API_AVAILABLE(ios(17), macos(14)) NS_REFINED_FOR_SWIFT;

/// Deselects selected assets in the picker.
/// @discussion Does nothing if asset identifiers are invalid or not selected, or \c photoLibrary is not specified in the configuration.
- (void)deselectAssetsWithIdentifiers:(NSArray<NSString *> *)identifiers API_AVAILABLE(ios(16));

/// Reorders selected assets in the picker. A \c nil \c afterIdentifier means moving to the front.
/// @discussion Does nothing if asset identifiers are invalid or not selected, or \c photoLibrary is not specified in the configuration.
- (void)moveAssetWithIdentifier:(NSString *)identifier afterAssetWithIdentifier:(nullable NSString *)afterIdentifier API_AVAILABLE(ios(16));

/// Scrolls content to the initial position if possible.
- (void)scrollToInitialPosition API_AVAILABLE(ios(17), macos(14));

/// Zooms in content if possible.
- (void)zoomIn API_AVAILABLE(ios(17), macos(14));

/// Zooms out content if possible.
- (void)zoomOut API_AVAILABLE(ios(17), macos(14));

- (instancetype)init NS_UNAVAILABLE;
#if __has_include(<UIKit/UIViewController.h>) && TARGET_OS_IPHONE
- (instancetype)initWithNibName:(nullable NSString *)nibNameOrNil bundle:(nullable NSBundle *)nibBundleOrNil NS_UNAVAILABLE;
#elif __has_include(<AppKit/NSViewController.h>)
- (instancetype)initWithNibName:(nullable NSNibName)nibNameOrNil bundle:(nullable NSBundle *)nibBundleOrNil NS_UNAVAILABLE;
#endif // __has_include(<UIKit/UIViewController.h>) && TARGET_OS_IPHONE
- (nullable instancetype)initWithCoder:(NSCoder *)coder NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END
API_UNAVAILABLE_END // (tvos, watchos)
API_AVAILABLE_END // (ios(14), macos(13))
