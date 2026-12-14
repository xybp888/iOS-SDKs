#import <TargetConditionals.h>
#if !TARGET_OS_TV
//
//  SWCollaborationToolbarItem.h
//  SharedWithYouMac
//
//  Created by Lance Parker on 3/30/22.
//

#import <SharedWithYouCore/SWDefines.h>

#if TARGET_OS_OSX
#import <AppKit/AppKit.h>

NS_ASSUME_NONNULL_BEGIN

API_AVAILABLE(macos(27.3)) API_UNAVAILABLE(tvos, ios, visionos)
@interface SWCollaborationToolbarItem : NSToolbarItem

@property (nonatomic, assign) NSInteger activeParticipantCount;
/// Whether the collaboration button should show the participant count. Defaults to YES.
@property (nonatomic, assign) BOOL showsParticipantCount;
@property (nonatomic, assign) NSInteger pendingAccessRequestsCount;
/// Whether the detail view should show the built-in manage share button. Defaults to YES.
@property (nonatomic, assign) BOOL showManageButton;
/// The title of the built-in manage share button. Defaults to "Manage Share".
@property (nonatomic, copy) NSString *manageButtonTitle;
@property (nonatomic, strong, nullable) NSView *detailViewListContent;

- (instancetype)initWithItemProvider:(NSItemProvider *)itemProvider;

- (void)dismissPopoverAnimated:(BOOL)animated completion:(void (^_Nullable)(void))completion;
@end

NS_ASSUME_NONNULL_END
#endif

#endif // !TARGET_OS_TV
