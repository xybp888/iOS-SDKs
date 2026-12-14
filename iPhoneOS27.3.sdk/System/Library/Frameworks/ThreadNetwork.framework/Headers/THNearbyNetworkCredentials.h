//
//  THNearbyNetworkCredentials.h
//  ThreadNetwork
//
//  Created by Roman Onyshkevych on 10/1/26.
//  Copyright © 2026 Apple. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <ThreadNetwork/THCredentials.h>


NS_ASSUME_NONNULL_BEGIN

extern __attribute__((visibility ("default")))

/// Credentials for a Thread network discovered nearby
API_AVAILABLE(ios(27.3))
@interface THNearbyNetworkCredentials : THCredentials

/// A Boolean value that indicates whether these credentials belong to the preferred network.
///
/// `YES` when this nearby network is the user/system-preferred network to join, `NO` otherwise.
/// - Note: The value is a snapshot and doesn't update if the preferred network changes.
@property (assign, nonatomic, readonly) BOOL isForPreferredNetwork;

@end

NS_ASSUME_NONNULL_END
