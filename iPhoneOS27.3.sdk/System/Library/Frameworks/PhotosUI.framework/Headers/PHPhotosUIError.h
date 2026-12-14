//
//  PHPhotosUIError.h
//  PhotosUI
//
//  Copyright © 2026 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
API_AVAILABLE_BEGIN(ios(27.3), macos(27.3), visionos(27.3))
API_UNAVAILABLE_BEGIN(tvos, watchos)

/**
 * @abstract The error domain for errors produced by PhotosUI.
 */
OS_EXPORT NSErrorDomain const PHPhotosUIErrorDomain;

/**
 * @abstract Error codes delivered via `PHPhotosUIErrorDomain` describing why an
 * operation failed.
 *
 * @discussion Every error in this domain carries a user-presentable `localizedDescription`.
 */
typedef NS_ERROR_ENUM(PHPhotosUIErrorDomain, PHPhotosUIError) {
    /// No album could be resolved for the supplied local identifier in the specified photo library.
    PHPhotosUIAssetCollectionNotFoundError NS_SWIFT_NAME(assetCollectionNotFound) = 1,

    /// The user does not have permission to add content to the target album.
    PHPhotosUIAssetCollectionNotWritableError NS_SWIFT_NAME(assetCollectionNotWritable) = 2,

    /// Album creation did not produce an asset collection.
    PHPhotosUIAssetCollectionCreationFailedError NS_SWIFT_NAME(assetCollectionCreationFailed) = 3,

    /// The target shared album is in the process of migrating and can't accept new content until migration completes.
    PHPhotosUISharedAlbumMigrationInProgressError NS_SWIFT_NAME(sharedAlbumMigrationInProgress) = 100,

    /// The requested operation requires iCloud Photos, which is not enabled on this device.
    PHPhotosUIICloudPhotosNotEnabledError NS_SWIFT_NAME(iCloudPhotosNotEnabled) = 101,
};

API_UNAVAILABLE_END // tvos, watchos
API_AVAILABLE_END // ios(27.3), macos(27.3), visionos(27.3)
NS_ASSUME_NONNULL_END
