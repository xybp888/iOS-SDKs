//
//  MTL4ComputePipeline.h
//  Metal
//
//  Copyright © 2024 Apple, Inc. All rights reserved.
//

#ifndef MTL4ComputePipeline_h
#define MTL4ComputePipeline_h

#import <Metal/MTLDefines.h>

#import <Foundation/Foundation.h>
#import <Metal/MTL4PipelineState.h>
#import <Metal/MTLComputePipeline.h>

NS_ASSUME_NONNULL_BEGIN
@protocol MTL4BinaryFunction;
@protocol MTLDynamicLibrary;
@class MTL4FunctionDescriptor;
@class MTLComputePipelineReflection;
@class MTL4StaticLinkingDescriptor;

/// Describes a compute pipeline state.
MTL_EXPORT
API_AVAILABLE(macos(26.0), ios(26.0))
@interface MTL4ComputePipelineDescriptor : MTL4PipelineDescriptor

/// A descriptor representing the compute pipeline's function.
///
/// You don't assign instances of ``MTL4FunctionDescriptor`` to this property directly, instead
/// assign an instance of one of its subclasses, such as ``MTL4LibraryFunctionDescriptor``, which
/// represents a function from a Metal library.
@property (nullable, readwrite, nonatomic, copy) MTL4FunctionDescriptor* computeFunctionDescriptor;

/// A boolean value indicating whether each dimension of the threadgroup size is a multiple of its
/// corresponding thread execution width.
@property (readwrite, nonatomic) BOOL threadGroupSizeIsMultipleOfThreadExecutionWidth;

/// The maximum total number of threads that Metal can execute in a single threadgroup for the
/// compute function.
@property (readwrite, nonatomic) NSUInteger maxTotalThreadsPerThreadgroup;

/// The required number of threads per threadgroup for compute dispatches.
///
/// When you set this value, you are responsible for ensuring that the `threadsPerThreadgroup` argument of any compute
/// dispatch matches it.
///
/// Setting this property is optional, except in cases where the pipeline uses *CooperativeTensors*.
///
/// This property's default value is `0`, which disables its effect.
@property(readwrite, nonatomic) MTLSize requiredThreadsPerThreadgroup;

/// A boolean value indicating whether the compute pipeline supports linking binary functions.
@property (readwrite, nonatomic) BOOL supportBinaryLinking;

/// An object that contains information about functions to link to the compute pipeline.
@property (nullable, copy, nonatomic) MTL4StaticLinkingDescriptor* staticLinkingDescriptor;

/// A value indicating whether the pipeline supports Metal indirect command buffers.
@property (readwrite, nonatomic) MTL4IndirectCommandBufferSupportState supportIndirectCommandBuffers;

/// A scheduling strategy for code that blocks across SIMD groups.
///
/// Metal resolves scheduling automatically when either this value is
/// ``MTLForwardProgressUsage/MTLForwardProgressUsageAutomatic`` or the
/// kernel's `[[forward_progress_usage]]` attribute is `automatic`.
/// When both are explicit, this property takes priority.
///
/// The default value is
/// ``MTLForwardProgressUsage/MTLForwardProgressUsageAutomatic``.
@property(readwrite, nonatomic) MTLForwardProgressUsage forwardProgressUsage API_AVAILABLE(macos(27.0), ios(27.0));

/// A contention relief strategy the compiler applies to the pipeline.
///
/// The contention relief strategy applies to all pipeline functions
/// except for functions you compile separately which retain the contention 
/// relief they were compiled with.
///
/// This property sets the contention relief only for functions with
/// a `contention_relief` attribute equal to `default`, which includes functions
/// that don't specify the attribute. Functions you write with the `automatic` 
/// or `none` attribute ignore this property.
///
/// The default value is
/// ``MTLContentionRelief/MTLContentionReliefAutomatic``.
@property(readwrite, nonatomic) MTLContentionRelief contentionRelief API_AVAILABLE(macos(27.0), ios(27.0));

/// A Boolean value that indicates whether Metal tunes the pipeline for
/// persistent threads.
///
/// Set to `true` to tune the pipeline for long-lived kernels with
/// non-specific grid sizes, such as producer-consumer models. When `true`,
/// call the resulting ``MTLComputePipelineState`` instance's
/// ``MTLComputePipelineState/recommendedPersistentThreadgroupsPerGridForThreadsPerThreadgroup:``
/// method to get the optimal dispatch size.
///
/// This property can't be `true` when ``forwardProgressUsage`` is
/// ``MTLForwardProgressUsage/MTLForwardProgressUsageWeak`` because
/// it's an invalid configuration which may trigger unpredictable behavior 
/// or an error.
///
/// The default value is `false`.
@property(readwrite, nonatomic) BOOL optimizeForPersistentKernel API_AVAILABLE(macos(27.0), ios(27.0));

/// Resets the descriptor to its default values.
- (void)reset;
@end

NS_ASSUME_NONNULL_END

#endif // MTL4ComputePipeline_h
