#import <TargetConditionals.h>
#if !TARGET_OS_TV
//
//  SWCollaborationBarButtonItem.h
//  SocialLayer
//
//  Created by Lance Parker on 3/30/22.
//

#import <SharedWithYouCore/SWDefines.h>

#if TARGET_OS_IOS

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

API_AVAILABLE(ios(27.3), visionos(27.3)) API_UNAVAILABLE(tvos, macos)
@interface SWCollaborationBarButtonItem : UIBarButtonItem

/// The delegate forwarded to the `UICloudSharingController` presented by the built-in manage
/// share button. Held weakly and may be `nil`, so the caller is responsible for keeping it alive.
@property (nonatomic, weak, nullable) id<UICloudSharingControllerDelegate> cloudSharingControllerDelegate;
@property (nonatomic, assign) NSInteger activeParticipantCount;
/// Whether the collaboration button should show the participant count. Defaults to YES.
@property (nonatomic, assign) BOOL showsParticipantCount;
@property (nonatomic, assign) NSInteger pendingAccessRequestsCount;
/// Whether the detail view should show the built-in manage share button. Defaults to YES.
@property (nonatomic, assign) BOOL showManageButton;
/// The title of the built-in manage share button. Defaults to "Manage Share".
@property (nonatomic, copy) NSString *manageButtonTitle;
@property (nonatomic, strong, nullable) UIView *detailViewListContent;

- (instancetype)initWithItemProvider:(NSItemProvider *)itemProvider;

- (void)dismissPopoverAnimated:(BOOL)animated completion:(void (^_Nullable)(void))completion;

@end

NS_ASSUME_NONNULL_END

#endif

#endif // !TARGET_OS_TV
