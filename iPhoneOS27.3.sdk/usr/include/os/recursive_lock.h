/*
 * Copyright (c) 2026 Apple Inc. All rights reserved.
 *
 * @APPLE_APACHE_LICENSE_HEADER_START@
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * @APPLE_APACHE_LICENSE_HEADER_END@
 */

#ifndef __OS_RECURSIVE_LOCK__
#define __OS_RECURSIVE_LOCK__

#include <Availability.h>
#include <sys/cdefs.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <os/base.h>

OS_ASSUME_NONNULL_BEGIN

/*! @header
 * Low-level recursive lock API.
 */

#define OS_RECURSIVE_LOCK_API_VERSION 20260112

__BEGIN_DECLS

#define OS_RECURSIVE_LOCK_SUPPORTS_AT_LEAST(macos, ios, tvos, watchos, visionos, driverkit) \
	 ( (defined(__MAC_OS_X_VERSION_MIN_REQUIRED) &&__MAC_OS_X_VERSION_MIN_REQUIRED >= macos) \
	|| (defined(__IPHONE_OS_VERSION_MIN_REQUIRED) && __IPHONE_OS_VERSION_MIN_REQUIRED >= ios) \
	|| (defined(__TV_OS_VERSION_MIN_REQUIRED) && __TV_OS_VERSION_MIN_REQUIRED >= tvos) \
	|| (defined(__WATCH_OS_VERSION_MIN_REQUIRED) && __WATCH_OS_VERSION_MIN_REQUIRED >= watchos) \
	|| (defined(__VISION_OS_VERSION_MIN_REQUIRED) && __VISION_OS_VERSION_MIN_REQUIRED >= visionos) \
	|| (defined(__DRIVERKIT_VERSION_MIN_REQUIRED) && __DRIVERKIT_VERSION_MIN_REQUIRED >= driverkit) \
	)
#define OS_UNFAIR_RECURSIVE_LOCK_NO_BACKDEPLOY \
		OS_RECURSIVE_LOCK_SUPPORTS_AT_LEAST(__MAC_27_3, __IPHONE_27_3, \
		__TVOS_27_3, __WATCHOS_27_3, __VISIONOS_27_3, __DRIVERKIT_27_3)




/*! @group os_unfair_recursive_lock API
 *
 * @abstract
 * Similar to os_unfair_lock, but recursive.
 *
 * @discussion
 * Must be initialized with OS_UNFAIR_RECURSIVE_LOCK_INIT
 */

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#define OS_UNFAIR_RECURSIVE_LOCK_INIT \
		((os_unfair_recursive_lock){0, 0})
#elif defined(__cplusplus) && __cplusplus >= 201103L
#define OS_UNFAIR_RECURSIVE_LOCK_INIT \
		(os_unfair_recursive_lock{0, 0})
#elif defined(__cplusplus)
#define OS_UNFAIR_RECURSIVE_LOCK_INIT (os_unfair_recursive_lock(\
		(os_unfair_recursive_lock){0, 0}))
#else
#define OS_UNFAIR_RECURSIVE_LOCK_INIT \
		{0, 0}
#endif // OS_UNFAIR_RECURSIVE_LOCK_INIT

/*!
 * @typedef os_unfair_recursive_lock
 *
 * @abstract
 * Low-level recursive lock that allows waiters to block efficiently on contention.
 *
 * @discussion
 * Must be initialized with OS_UNFAIR_RECURSIVE_LOCK_INIT.
 */
__API_AVAILABLE(ios(12.0), macos(10.14), tvos(12.0), watchos(5.0))
typedef struct os_unfair_recursive_lock_s {
    uint32_t _os_unfair_recursive_lock_opaque[2];
} os_unfair_recursive_lock, *os_unfair_recursive_lock_t;

/*!
 * @typedef os_unfair_recursive_lock_flags_t
 *
 * @const OS_UNFAIR_RECURSIVE_LOCK_FLAG_ADAPTIVE_SPIN
 * This flag allows the caller of os_unfair_recursive_lock_lock_with_flags API
 * to spin temporarily before blocking, particularly useful when the holder of
 * the lock is on core. This should only be used for locks where the protected
 * critical section is always extremely short. When reacquiring a lock already
 * held by the calling thread, this flag does nothing.
 */
OS_REFINED_FOR_SWIFT
OS_OPTIONS(os_unfair_recursive_lock_flags, uint32_t,
	OS_UNFAIR_RECURSIVE_LOCK_FLAG_NONE
		__API_AVAILABLE(macos(27.3), ios(27.3),
		tvos(27.3), watchos(27.3), visionos(27.3))
		OS_SWIFT_UNAVAILABLE("Use OSUnfairRecursiveLock APIs that do not require flags.")
		= 0x00000000,
	OS_UNFAIR_RECURSIVE_LOCK_FLAG_ADAPTIVE_SPIN
		__API_AVAILABLE(macos(27.3), ios(27.3),
		tvos(27.3), watchos(27.3), visionos(27.3))
		OS_SWIFT_UNAVAILABLE("Use OSUnfairRecursiveLock.Flags.AdaptiveSpin")
		= 0x00040000,
);

/*!
 * @function os_unfair_recursive_lock_lock_with_flags
 *
 * @abstract
 * Locks an os_unfair_recursive_lock
 *
 * @param flags
 * Flags to alter the behavior of the lock. See os_unfair_recursive_lock_flags_t.
 */
__API_AVAILABLE(ios(27.3), macos(27.3), tvos(27.3), watchos(27.3), visionos(27.3))
OS_EXPORT OS_NOTHROW OS_NONNULL_ALL
OS_SWIFT_UNAVAILABLE_FROM_ASYNC("Use OSUnfairRecursiveLock for async-safe scoped locking")
void os_unfair_recursive_lock_lock_with_flags(os_unfair_recursive_lock_t lock,
        os_unfair_recursive_lock_flags_t options);

/*!
 * @function os_unfair_recursive_lock_lock
 *
 * @abstract
 * Locks an os_unfair_recursive_lock */
#if OS_UNFAIR_RECURSIVE_LOCK_NO_BACKDEPLOY
__API_AVAILABLE(ios(27.3), macos(27.3), tvos(27.3), watchos(27.3), visionos(27.3))
OS_EXPORT OS_NOTHROW OS_NONNULL_ALL
OS_SWIFT_UNAVAILABLE_FROM_ASYNC("Use OSUnfairRecursiveLock for async-safe scoped locking")
void
os_unfair_recursive_lock_lock(os_unfair_recursive_lock_t lock);
#else
__API_AVAILABLE(ios(12.0), macos(10.14), tvos(12.0), watchos(5.0))
OS_EXPORT OS_NOTHROW OS_NONNULL_ALL
void
__os_unfair_recursive_lock_lock_with_options_impl(os_unfair_recursive_lock_t l,
        uint32_t options)
        __asm__("_os_unfair_recursive_lock_lock_with_options");
__API_AVAILABLE(ios(12.0), macos(10.14), tvos(12.0), watchos(5.0))
OS_INLINE OS_ALWAYS_INLINE OS_NOTHROW OS_NONNULL_ALL
OS_SWIFT_UNAVAILABLE_FROM_ASYNC("Use OSUnfairRecursiveLock for async-safe scoped locking")
void
os_unfair_recursive_lock_lock(os_unfair_recursive_lock_t lock)
{
    __os_unfair_recursive_lock_lock_with_options_impl(lock, 0);
}
#endif

/*!
 * @function os_unfair_recursive_lock_trylock
 *
 * @abstract
 * Locks an os_unfair_recursive_lock if it is not already locked by another thread.
 *
 * @discussion
 * It is invalid to surround this function with a retry loop, if this function
 * returns false, the program must be able to proceed without having acquired
 * the lock, or it must call os_unfair_recursive_lock_lock() directly (a retry
 * loop around os_unfair_recursive_lock_trylock() amounts to an inefficient
 * implementation of os_unfair_recursive_lock_lock() that hides the lock waiter
 * from the system and prevents resolution of priority inversions).
 *
 * @result
 * Returns true if the lock was successfully locked and false if the lock was
 * already locked by another thread
 */
__API_AVAILABLE(ios(12.0), macos(10.14), tvos(12.0), watchos(5.0))
OS_EXPORT OS_NOTHROW OS_WARN_RESULT OS_NONNULL_ALL
OS_SWIFT_UNAVAILABLE_FROM_ASYNC("Use OSUnfairRecursiveLock for async-safe scoped locking")
bool os_unfair_recursive_lock_trylock(os_unfair_recursive_lock_t lock);

/*!
 * @function os_unfair_recursive_lock_unlock
 *
 * @abstract
 * Unlocks an os_unfair_recursive_lock
 */
__API_AVAILABLE(ios(12.0), macos(10.14), tvos(12.0), watchos(5.0))
OS_EXPORT OS_NOTHROW OS_NONNULL_ALL
OS_SWIFT_UNAVAILABLE_FROM_ASYNC("Use OSUnfairRecursiveLock for async-safe scoped locking")
void os_unfair_recursive_lock_unlock(os_unfair_recursive_lock_t lock);

/*!
 * @function os_unfair_recursive_lock_assert_owned_by_self
 *
 * @abstract
 * Asserts that the calling thread is the current owner of the specified lock.
 *
 * @discussion
 * If the lock is currently owned by the calling thread, this function returns.
 *
 * If the lock is unlocked or owned by a different thread, this function
 * asserts and terminates the process.
 */
__API_AVAILABLE(ios(27.3), macos(27.3), tvos(27.3), watchos(27.3), visionos(27.3))
OS_EXPORT OS_NOTHROW OS_NONNULL_ALL
void
os_unfair_recursive_lock_assert_owned_by_self(const os_unfair_recursive_lock *lock);

/*!
 * @function os_unfair_recursive_lock_assert_not_owned_by_self
 *
 * @abstract
 * Asserts that the calling thread is not the current owner of the specified
 * unfair recursive lock.
 *
 * @discussion
 * If the lock is unlocked or owned by a different thread, this function
 * returns.
 *
 * If the lock is currently owned by the current thread, this function asserts
 * and terminates the process.
 */
__API_AVAILABLE(ios(27.3), macos(27.3), tvos(27.3), watchos(27.3), visionos(27.3))
OS_EXPORT OS_NOTHROW OS_NONNULL_ALL
void
os_unfair_recursive_lock_assert_not_owned_by_self(const os_unfair_recursive_lock *lock);

__END_DECLS

OS_ASSUME_NONNULL_END

#endif // __OS_RECURSIVE_LOCK__
