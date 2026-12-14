//
//  MTLArgument.h
//  Metal
//
//  Copyright (c) 2014 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <Metal/MTLDefines.h>
#import <Metal/MTLTexture.h>
#import <Metal/MTLCommandEncoder.h>
#import <Metal/MTLDataType.h>
#import <Metal/MTLTensor.h>


NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, MTLIndexType) {
    MTLIndexTypeUInt16 = 0,
    MTLIndexTypeUInt32 = 1,
} API_AVAILABLE(macos(10.11), ios(8.0));

@class MTLArgument;

/// The kinds of resources that you bind to a shader function or pipeline.
typedef NS_ENUM(NSInteger, MTLBindingType) {
    
    /// A binding point for a buffer.
    MTLBindingTypeBuffer = 0,
    
    /// A binding point for threadgroup memory.
    MTLBindingTypeThreadgroupMemory = 1,
    
    /// A binding point for a texture.
    MTLBindingTypeTexture = 2,
    
    /// A binding point for a sampler.
    MTLBindingTypeSampler = 3,
    
    /// A binding point for imageblock data.
    MTLBindingTypeImageblockData = 16,
    
    /// A binding point for an imageblock.
    MTLBindingTypeImageblock = 17,
    
    /// A binding point for a visible function table.
    MTLBindingTypeVisibleFunctionTable = 24,
    
    /// A binding point for a primitive acceleration structure.
    MTLBindingTypePrimitiveAccelerationStructure = 25,
    
    /// A binding point for an instance acceleration structure.
    MTLBindingTypeInstanceAccelerationStructure = 26,
    
    /// A binding point for an intersection function table.
    MTLBindingTypeIntersectionFunctionTable = 27,
    
    /// A binding point for an object payload.
    MTLBindingTypeObjectPayload = 34,
    
    /// A binding point for a tensor.
    MTLBindingTypeTensor API_AVAILABLE(macos(26.0), ios(26.0)) = 37,
} API_AVAILABLE(macos(11.0), ios(14.0));

/*!
 @enum MTLArgumentType
 @abstract The type for an input to a MTLRenderPipelineState or a MTLComputePipelineState
 
 @constant MTLArgumentTypeBuffer
 This input is a MTLBuffer
 
 @constant MTLArgumentTypeThreadgroupMemory
 This input is a pointer to the threadgroup memory.
 
 @constant MTLArgumentTypeTexture
 This input is a MTLTexture.
 
 @constant MTLArgumentTypeSampler
 This input is a sampler.
*/
typedef NS_ENUM(NSUInteger, MTLArgumentType) {

    MTLArgumentTypeBuffer = 0,
    MTLArgumentTypeThreadgroupMemory= 1,
    MTLArgumentTypeTexture = 2,
    MTLArgumentTypeSampler = 3,

    MTLArgumentTypeImageblockData API_AVAILABLE(macos(11.0), macCatalyst(14.0), ios(11.0), tvos(14.5))     = 16,
    MTLArgumentTypeImageblock API_AVAILABLE(macos(11.0), macCatalyst(14.0), ios(11.0), tvos(14.5))         = 17,
    MTLArgumentTypeVisibleFunctionTable API_AVAILABLE(macos(11.0), ios(14.0), tvos(16.0)) = 24,
    MTLArgumentTypePrimitiveAccelerationStructure API_AVAILABLE(macos(11.0), ios(14.0), tvos(16.0)) = 25,
    MTLArgumentTypeInstanceAccelerationStructure API_AVAILABLE(macos(11.0), ios(14.0), tvos(16.0)) = 26,
    MTLArgumentTypeIntersectionFunctionTable API_AVAILABLE(macos(11.0), ios(14.0), tvos(16.0)) = 27,
} API_DEPRECATED_WITH_REPLACEMENT("MTLBindingType", macos(10.11, 13.0), ios(8.0, 16.0));


typedef NS_ENUM(NSUInteger, MTLBindingAccess) {
    MTLBindingAccessReadOnly   = 0,
    MTLBindingAccessReadWrite  = 1,
    MTLBindingAccessWriteOnly  = 2,
    MTLArgumentAccessReadOnly API_DEPRECATED_WITH_REPLACEMENT("MTLBindingAccessReadOnly", macos(10.13, 14.0), ios(8.0, 17.0)) = MTLBindingAccessReadOnly,
    MTLArgumentAccessReadWrite API_DEPRECATED_WITH_REPLACEMENT("MTLBindingAccessReadWrite", macos(10.13, 14.0), ios(8.0, 17.0)) = MTLBindingAccessReadWrite,
    MTLArgumentAccessWriteOnly API_DEPRECATED_WITH_REPLACEMENT("MTLBindingAccessWriteOnly", macos(10.13, 14.0), ios(8.0, 17.0)) = MTLBindingAccessWriteOnly,
};

typedef MTLBindingAccess MTLArgumentAccess API_DEPRECATED_WITH_REPLACEMENT("MTLBindingAccess", macos(10.11, 14.0), ios(8.0, 17.0));


@class MTLStructType;
@class MTLArrayType;
@class MTLTextureReferenceType;
@class MTLPointerType;
@class MTLTensorReferenceType;

MTL_EXPORT API_AVAILABLE(macos(10.13), ios(11.0))
@interface MTLType : NSObject
@property (readonly) MTLDataType dataType;
@end

MTL_EXPORT API_AVAILABLE(macos(10.11), ios(8.0))
@interface MTLStructMember : NSObject
 
@property (readonly) NSString *name;
@property (readonly) NSUInteger offset;
@property (readonly) MTLDataType dataType;


- (nullable MTLStructType *)structType;
- (nullable MTLArrayType *)arrayType;

- (nullable MTLTextureReferenceType *)textureReferenceType  API_AVAILABLE(macos(10.13), ios(11.0));
- (nullable MTLPointerType *)pointerType  API_AVAILABLE(macos(10.13), ios(11.0));
/// Provides a description of the underlying tensor type when this struct member holds a tensor.
///
/// - Returns: A description of the tensor type that this struct member holds, or `nil` if this struct member doesn't hold a tensor.
- (nullable MTLTensorReferenceType *)tensorReferenceType API_AVAILABLE(macos(26.0), ios(26.0));

@property (readonly) NSUInteger argumentIndex API_AVAILABLE(macos(10.13), ios(11.0));


@end
 
MTL_EXPORT API_AVAILABLE(macos(10.11), ios(8.0))
@interface MTLStructType  : MTLType

@property (readonly) NSArray <MTLStructMember *> *members;

- (nullable MTLStructMember *)memberByName:(NSString *)name;

@end

MTL_EXPORT API_AVAILABLE(macos(10.11), ios(8.0))
@interface MTLArrayType  : MTLType

@property (readonly) MTLDataType elementType;

@property (readonly) NSUInteger arrayLength;
@property (readonly) NSUInteger stride;
@property (readonly) NSUInteger argumentIndexStride API_AVAILABLE(macos(10.13), ios(11.0));
- (nullable MTLStructType *)elementStructType;
- (nullable MTLArrayType *)elementArrayType;
- (nullable MTLTextureReferenceType *)elementTextureReferenceType  API_AVAILABLE(macos(10.13), ios(11.0));
- (nullable MTLPointerType *)elementPointerType  API_AVAILABLE(macos(10.13), ios(11.0));
/// Provides a description of the underlying tensor type when this array holds tensors as its elements.
///
/// - Returns: A description of the tensor type that this array holds, or `nil` if this struct member doesn't hold a tensor.
- (nullable MTLTensorReferenceType *)elementTensorReferenceType API_AVAILABLE(macos(26.0), ios(26.0));


@end

MTL_EXPORT API_AVAILABLE(macos(10.13), ios(11.0))
@interface MTLPointerType : MTLType

@property (readonly) MTLDataType elementType;           // MTLDataTypeFloat, MTLDataTypeFloat4, MTLDataTypeStruct, ...
@property (readonly) MTLBindingAccess access;
@property (readonly) NSUInteger alignment;              // min alignment for the element data
@property (readonly) NSUInteger dataSize;               // sizeof(T) for T *argName

@property (readonly) BOOL elementIsArgumentBuffer API_AVAILABLE(macos(10.13), ios(11.0));

- (nullable MTLStructType *)elementStructType  API_AVAILABLE(macos(10.13), ios(11.0));
- (nullable MTLArrayType *)elementArrayType  API_AVAILABLE(macos(10.13), ios(11.0));

@end

MTL_EXPORT API_AVAILABLE(macos(10.13), ios(11.0))
@interface MTLTextureReferenceType : MTLType

@property (readonly) MTLDataType textureDataType; // half, float, int, or uint.
@property (readonly) MTLTextureType textureType;  // texture1D, texture2D...
@property (readonly) MTLBindingAccess access;    // read, write, read-write
@property (readonly) BOOL isDepthTexture;         // true for depth textures

@end

/// An auxiliary plane that a shader's tensor argument requires.
MTL_EXPORT API_AVAILABLE(macos(27.0), ios(27.0))
@interface MTLTensorAuxiliaryPlaneType : NSObject

/// The data format of all elements in the plane.
@property (readonly) MTLTensorDataType dataType;

/// The number of data plane elements that correspond to one element in this plane.
@property (readonly) MTLTensorExtents *blockFactors;

/// The type of information this plane stores.
@property (readonly) MTLTensorPlaneType planeType;

@end

/// An object that represents a tensor in the shading language in a struct or array.
MTL_EXPORT API_AVAILABLE(macos(26.0), ios(26.0))
@interface MTLTensorReferenceType : MTLType

/// The underlying data format of the tensor.
@property (readonly) MTLTensorDataType tensorDataType;

/// The data format you use for indexing into the tensor.
@property (readonly) MTLDataType indexType;

/// The array of sizes, in elements, one for each dimension of this tensor.
///
/// For shader-bound tensors with dynamic extents, the ``MTLTensorExtents/rank`` of `dimensions` corresponds to the rank the shader
/// function specifies, and ``MTLTensorExtents/extentAtDimensionIndex:`` always returns a value of -1.
@property (nullable, readonly) MTLTensorExtents *dimensions;


/// The auxiliary planes that this tensor reference requires.
///
/// Returns an array of ``MTLTensorAuxiliaryPlaneType`` objects describing
/// each auxiliary plane the shader expects. Empty if the tensor has no
/// auxiliary planes.
@property (readonly) NSArray<MTLTensorAuxiliaryPlaneType *> *auxiliaryPlanes API_AVAILABLE(macos(27.0), ios(27.0));


/// A value that represents the read/write permissions of the tensor.
@property (readonly) MTLBindingAccess access;

@end

/*!
 MTLArgument
*/
MTL_EXPORT NS_SWIFT_SENDABLE
API_DEPRECATED_WITH_REPLACEMENT("MTLBinding", macos(10.11, 13.0), ios(8.0, 16.0))
@interface MTLArgument : NSObject

@property (readonly) NSString *name;
@property (readonly) MTLArgumentType type;
@property (readonly) MTLBindingAccess access;
@property (readonly) NSUInteger index;

@property (readonly, getter=isActive) BOOL active;

// for buffer arguments
@property (readonly) NSUInteger      bufferAlignment;		// min alignment of starting offset in the buffer
@property (readonly) NSUInteger      bufferDataSize; 		// sizeof(T) for T *argName
@property (readonly) MTLDataType     bufferDataType; 		// MTLDataTypeFloat, MTLDataTypeFloat4, MTLDataTypeStruct, ...
@property (readonly, nullable) MTLStructType  *bufferStructType;
@property (readonly, nullable) MTLPointerType *bufferPointerType API_AVAILABLE(macos(10.13), ios(11.0));

// for threadgroup memory arguments
@property (readonly) NSUInteger     threadgroupMemoryAlignment;
@property (readonly) NSUInteger     threadgroupMemoryDataSize; // sizeof(T) for T *argName

// for texture arguments
@property (readonly) MTLTextureType textureType; // texture1D, texture2D...
@property (readonly) MTLDataType    textureDataType; // half, float, int, or uint.
@property (readonly) BOOL           isDepthTexture API_AVAILABLE(macos(10.12), ios(10.0)); // true for depth textures
@property (readonly) NSUInteger     arrayLength API_AVAILABLE(macos(10.13), ios(10.0));

@end

/// Properties that all bindings share.
///
/// A description of one resource that a shader function uses, such as a buffer, texture, or sampler.
///
/// To get binding objects for a pipeline state, request binding information when you create the pipeline state:
/// - For a Metal 3 pipeline state, use ``MTLPipelineOption/MTLPipelineOptionBindingInfo``.
/// - For a Metal 4 pipeline state, include ``MTL4ShaderReflection/MTL4ShaderReflectionBindingInfo`` in an instance of
///   ``MTL4PipelineOptions/shaderReflection``.
///
/// Then read the bindings from the pipeline reflection object, such as ``MTLComputePipelineReflection/bindings``
/// or ``MTLRenderPipelineReflection/vertexBindings``.
///
/// You obtain the binding objects for a function in a Metal library by calling ``MTLLibrary/reflectionForFunctionWithName:``
/// to get its reflection data, and accessing its ``MTLFunctionReflection/bindings`` property.
///
/// Some kinds of bindings provide more information through a more specific protocol, such as ``MTLBufferBinding``
/// or ``MTLTextureBinding``. To read that information, check the ``MTLBinding/type`` property first. Then cast the
/// binding to the protocol for that kind.
MTL_EXPORT API_AVAILABLE(macos(13.0), ios(16.0)) NS_SWIFT_SENDABLE
@protocol MTLBinding<NSObject>

/// The name that identifies the resource.
///
/// When a shader function declares the resource, this value is the name of the parameter or the global variable.
///
/// For a tensor in a machine learning pipeline, this value is the name of the model input or output.
@property (readonly) NSString *name;

/// The kind of resource that the binding describes.
///
/// Check this value before you cast the binding to a more specific protocol, such as ``MTLBufferBinding``.
@property (readonly) MTLBindingType type;

/// The read and write access that the function has to the resource.
///
/// The value shows whether the function reads the resource, writes it, or does both. For the list of values, see ``MTLBindingAccess``.
@property (readonly) MTLBindingAccess access;

/// The index that identifies where the resource binds.
///
/// When a shader attribute declares the resource, this value is the index in that attribute, such as `n` in
/// `[[buffer(n)]]` or `[[texture(n)]]`. Each kind of attribute has a separate set of slots.
///
/// For a tensor in a machine learning pipeline, this value is the position of the tensor in the pipeline's inputs
/// and outputs, with the inputs first. For an imageblock or an object payload, this value has no meaning.
@property (readonly) NSUInteger index;

/// A Boolean value that indicates whether the function code uses the binding.
///
/// The value is `YES` when the function uses the binding. The value is `NO` when the function declares the binding but never uses it.
@property (readonly, getter=isUsed) BOOL used;

/// A Boolean value that indicates whether the binding is a parameter of the function.
@property (readonly, getter=isArgument) BOOL argument;

@end

/// A description of a buffer that a shader function uses.
///
/// Metal returns an object of this type when the ``MTLBinding/type`` property is ``MTLBindingType/MTLBindingTypeBuffer``.
MTL_EXPORT API_AVAILABLE(macos(13.0), ios(16.0))
@protocol MTLBufferBinding<MTLBinding>

/// The minimum alignment, in bytes, of the start offset in the buffer.
///
/// This value is the alignment of the element type `T` for a parameter such as `device T *argName`.
@property (readonly) NSUInteger      bufferAlignment;

/// The size, in bytes, of each element in the buffer.
///
/// This value is `sizeof(T)` for a parameter such as `device T *argName`.
@property (readonly) NSUInteger      bufferDataSize;

/// The data type of each element in the buffer.
///
/// For example, the value is ``MTLDataType/MTLDataTypeFloat4`` for a parameter such as `device float4 *argName`.
/// When the element is a struct, the value is ``MTLDataType/MTLDataTypeStruct``.
@property (readonly) MTLDataType     bufferDataType;

/// The struct layout of each element in the buffer.
///
/// The value is `nil` unless both of these conditions are true:
/// - ``MTLBufferBinding/bufferDataType`` is ``MTLDataType/MTLDataTypeStruct``.
/// - You request buffer type information when you create the pipeline state.
///
/// To request buffer type information:
/// - For a Metal 3 pipeline state, use ``MTLPipelineOption/MTLPipelineOptionBufferTypeInfo``.
/// - For a Metal 4 pipeline state, include ``MTL4ShaderReflection/MTL4ShaderReflectionBufferTypeInfo`` in an instance of
///   ``MTL4PipelineOptions/shaderReflection``.
@property (readonly, nullable) MTLStructType  *bufferStructType;

/// An object that describes the properties of the buffer's pointer type.
@property (readonly, nullable) MTLPointerType *bufferPointerType;

@end

/// A description of threadgroup memory that a shader function uses.
///
/// Metal returns an object of this type when the ``MTLBinding/type`` property is ``MTLBindingType/MTLBindingTypeThreadgroupMemory``.
MTL_EXPORT API_AVAILABLE(macos(13.0), ios(16.0))
@protocol MTLThreadgroupBinding<MTLBinding>

/// The alignment, in bytes, of each element in threadgroup memory.
///
/// This value is the alignment of the element type `T` for a parameter such as `threadgroup T *argName`.
@property (readonly) NSUInteger     threadgroupMemoryAlignment;

/// The size, in bytes, of each element in threadgroup memory.
///
/// This value is `sizeof(T)` for a parameter such as `threadgroup T *argName`.
@property (readonly) NSUInteger     threadgroupMemoryDataSize;

@end

/// A description of a texture that a shader function uses.
///
/// Metal returns an object of this type when the ``MTLBinding/type`` property is ``MTLBindingType/MTLBindingTypeTexture``.
MTL_EXPORT API_AVAILABLE(macos(13.0), ios(16.0))
@protocol MTLTextureBinding<MTLBinding>
@property (readonly) MTLTextureType textureType; // texture1D, texture2D...
@property (readonly) MTLDataType    textureDataType; // half, float, int, or uint.
@property (readonly, getter=isDepthTexture) BOOL           depthTexture; // true for depth textures
@property (readonly) NSUInteger     arrayLength;
@end

/// A description of the payload that an object function passes to a mesh function.
///
/// Metal returns an object of this type when the ``MTLBinding/type`` property is ``MTLBindingType/MTLBindingTypeObjectPayload``.
///
/// The payload appears in ``MTLRenderPipelineReflection/objectBindings`` with read-write access when the object function writes into it.
/// The payload appears in ``MTLRenderPipelineReflection/meshBindings`` with read-only access when the mesh function reads from it.
/// The ``MTLBinding/index`` property has no meaning for this binding.
MTL_EXPORT API_AVAILABLE(macos(13.0), ios(16.0))
@protocol MTLObjectPayloadBinding<MTLBinding>

/// The alignment, in bytes, of the payload type.
@property (readonly) NSUInteger      objectPayloadAlignment;

/// The size, in bytes, of the payload type as the shader declares it.
///
/// This value is `sizeof(T)` for the payload type `T`.
@property (readonly) NSUInteger      objectPayloadDataSize;

@end

/// A description of a tensor that a shader function or a machine learning pipeline uses.
///
/// Metal returns an object of this type when the ``MTLBinding/type`` property is ``MTLBindingType/MTLBindingTypeTensor``.
MTL_EXPORT API_AVAILABLE(macos(26.0), ios(26.0))
@protocol MTLTensorBinding<MTLBinding>

/// The underlying data format of this tensor.
@property (readonly) MTLTensorDataType tensorDataType;

/// The data format you use for indexing into the tensor.
@property (readonly) MTLDataType indexType;

/// The array of sizes, in elements, one for each dimension of this tensor.
///
/// For shader-bound tensors with dynamic extents, the ``MTLTensorExtents/rank`` of `dimensions` corresponds to the rank the shader
/// function specifies, and ``MTLTensorExtents/extentAtDimensionIndex:`` always returns a value of -1.
///
/// For machine learning pipelines, `dimensions` corresponds to the default shape, if you provide one. Otherwise, it's `nil` in the case of an undefined shape.
@property (nullable, readonly) MTLTensorExtents *dimensions;

/// An array of the tensor's auxiliary planes.
@property (readonly) NSArray<MTLTensorAuxiliaryPlaneType *> *auxiliaryPlanes API_AVAILABLE(macos(27.0), ios(27.0));

@end

NS_ASSUME_NONNULL_END

