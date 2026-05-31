#ifndef WGPU_ZERO_H
#define WGPU_ZERO_H

#include <stddef.h>
#include <stdint.h>
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WGPU_ZERO_TRUE UINT32_C(1)
#define WGPU_ZERO_FALSE UINT32_C(0)
#define WGPU_ZERO_STRLEN SIZE_MAX
#define WGPU_ZERO_WHOLE_SIZE UINT64_MAX
#define WGPU_ZERO_WHOLE_MAP_SIZE SIZE_MAX
#define WGPU_ZERO_LIMIT_U32_UNDEFINED UINT32_MAX
#define WGPU_ZERO_LIMIT_U64_UNDEFINED UINT64_MAX
#define WGPU_NULLABLE
#define WGPU_TRUE WGPU_ZERO_TRUE
#define WGPU_FALSE WGPU_ZERO_FALSE
#define WGPU_ARRAY_LAYER_COUNT_UNDEFINED WGPU_ZERO_LIMIT_U32_UNDEFINED
#define WGPU_COPY_STRIDE_UNDEFINED WGPU_ZERO_LIMIT_U32_UNDEFINED
#define WGPU_DEPTH_CLEAR_VALUE_UNDEFINED NAN
#define WGPU_DEPTH_SLICE_UNDEFINED WGPU_ZERO_LIMIT_U32_UNDEFINED
#define WGPU_LIMIT_U32_UNDEFINED WGPU_ZERO_LIMIT_U32_UNDEFINED
#define WGPU_LIMIT_U64_UNDEFINED WGPU_ZERO_LIMIT_U64_UNDEFINED
#define WGPU_MIP_LEVEL_COUNT_UNDEFINED WGPU_ZERO_LIMIT_U32_UNDEFINED
#define WGPU_QUERY_SET_INDEX_UNDEFINED WGPU_ZERO_LIMIT_U32_UNDEFINED
#define WGPU_STRLEN WGPU_ZERO_STRLEN
#define WGPU_WHOLE_MAP_SIZE WGPU_ZERO_WHOLE_MAP_SIZE
#define WGPU_WHOLE_SIZE WGPU_ZERO_WHOLE_SIZE

typedef uint64_t WGPUFlags;
typedef uint32_t WGPUBool;
typedef WGPUFlags WGPUColorWriteMask;
typedef WGPUFlags WGPUMapMode;
typedef WGPUFlags WGPUShaderStage;
typedef WGPUFlags WGPUTextureUsage;
typedef uint64_t WGPUSubmissionIndex;
typedef void (*WGPUProc)(void);

#define WGPUColorWriteMask_None UINT64_C(0)
#define WGPUColorWriteMask_Red UINT64_C(1)
#define WGPUColorWriteMask_Green UINT64_C(2)
#define WGPUColorWriteMask_Blue UINT64_C(4)
#define WGPUColorWriteMask_Alpha UINT64_C(8)
#define WGPUColorWriteMask_All UINT64_C(15)
#define WGPUMapMode_None UINT64_C(0)
#define WGPUMapMode_Read UINT64_C(1)
#define WGPUMapMode_Write UINT64_C(2)
#define WGPUShaderStage_None UINT64_C(0)
#define WGPUShaderStage_Vertex UINT64_C(1)
#define WGPUShaderStage_Fragment UINT64_C(2)
#define WGPUShaderStage_Compute UINT64_C(4)
#define WGPUTextureUsage_None UINT64_C(0)
#define WGPUTextureUsage_CopySrc UINT64_C(1)
#define WGPUTextureUsage_CopyDst UINT64_C(2)
#define WGPUTextureUsage_TextureBinding UINT64_C(4)
#define WGPUTextureUsage_StorageBinding UINT64_C(8)
#define WGPUTextureUsage_RenderAttachment UINT64_C(16)
#define WGPUTextureUsage_TransientAttachment UINT64_C(32)

typedef struct WGPUAdapterImpl* WGPUAdapter;
typedef struct WGPUBindGroupImpl* WGPUBindGroup;
typedef struct WGPUBindGroupLayoutImpl* WGPUBindGroupLayout;
typedef struct WGPUBufferImpl* WGPUBuffer;
typedef struct WGPUCommandBufferImpl* WGPUCommandBuffer;
typedef struct WGPUCommandEncoderImpl* WGPUCommandEncoder;
typedef struct WGPUComputePassEncoderImpl* WGPUComputePassEncoder;
typedef struct WGPUComputePipelineImpl* WGPUComputePipeline;
typedef struct WGPUDeviceImpl* WGPUDevice;
typedef struct WGPUExternalTextureImpl* WGPUExternalTexture;
typedef struct WGPUInstanceImpl* WGPUInstance;
typedef struct WGPUPipelineLayoutImpl* WGPUPipelineLayout;
typedef struct WGPUQuerySetImpl* WGPUQuerySet;
typedef struct WGPUQueueImpl* WGPUQueue;
typedef struct WGPURenderBundleImpl* WGPURenderBundle;
typedef struct WGPURenderBundleEncoderImpl* WGPURenderBundleEncoder;
typedef struct WGPURenderPassEncoderImpl* WGPURenderPassEncoder;
typedef struct WGPURenderPipelineImpl* WGPURenderPipeline;
typedef struct WGPUSamplerImpl* WGPUSampler;
typedef struct WGPUShaderModuleImpl* WGPUShaderModule;
typedef struct WGPUSurfaceImpl* WGPUSurface;
typedef struct WGPUTextureImpl* WGPUTexture;
typedef struct WGPUTextureViewImpl* WGPUTextureView;
struct WGPUCompilationInfo;

typedef enum WGPULogLevel {
  WGPULogLevel_Off = 0,
  WGPULogLevel_Error = 1,
  WGPULogLevel_Warn = 2,
  WGPULogLevel_Info = 3,
  WGPULogLevel_Debug = 4,
  WGPULogLevel_Trace = 5
} WGPULogLevel;

typedef enum WGPUPowerPreference {
  WGPUPowerPreference_Undefined = 0,
  WGPUPowerPreference_LowPower = 1,
  WGPUPowerPreference_HighPerformance = 2
} WGPUPowerPreference;

typedef enum WGPUBackendType {
  WGPUBackendType_Undefined = 0,
  WGPUBackendType_Null = 1,
  WGPUBackendType_WebGPU = 2,
  WGPUBackendType_D3D11 = 3,
  WGPUBackendType_D3D12 = 4,
  WGPUBackendType_Metal = 5,
  WGPUBackendType_Vulkan = 6,
  WGPUBackendType_OpenGL = 7,
  WGPUBackendType_OpenGLES = 8
} WGPUBackendType;

typedef enum WGPUFeatureLevel {
  WGPUFeatureLevel_Undefined = 0,
  WGPUFeatureLevel_Compatibility = 1,
  WGPUFeatureLevel_Core = 2
} WGPUFeatureLevel;

typedef enum WGPUAdapterType {
  WGPUAdapterType_DiscreteGPU = 1,
  WGPUAdapterType_IntegratedGPU = 2,
  WGPUAdapterType_CPU = 3,
  WGPUAdapterType_Unknown = 4
} WGPUAdapterType;

typedef enum WGPUCallbackMode {
  WGPUCallbackMode_WaitAnyOnly = 1,
  WGPUCallbackMode_AllowProcessEvents = 2,
  WGPUCallbackMode_AllowSpontaneous = 3
} WGPUCallbackMode;

typedef enum WGPUCompareFunction {
  WGPUCompareFunction_Undefined = 0,
  WGPUCompareFunction_Never = 1,
  WGPUCompareFunction_Less = 2,
  WGPUCompareFunction_Equal = 3,
  WGPUCompareFunction_LessEqual = 4,
  WGPUCompareFunction_Greater = 5,
  WGPUCompareFunction_NotEqual = 6,
  WGPUCompareFunction_GreaterEqual = 7,
  WGPUCompareFunction_Always = 8
} WGPUCompareFunction;

typedef enum WGPUCompilationInfoRequestStatus {
  WGPUCompilationInfoRequestStatus_Success = 1,
  WGPUCompilationInfoRequestStatus_CallbackCancelled = 2
} WGPUCompilationInfoRequestStatus;

typedef enum WGPUCompilationMessageType {
  WGPUCompilationMessageType_Error = 1,
  WGPUCompilationMessageType_Warning = 2,
  WGPUCompilationMessageType_Info = 3
} WGPUCompilationMessageType;

typedef enum WGPURequestAdapterStatus {
  WGPURequestAdapterStatus_Success = 1,
  WGPURequestAdapterStatus_CallbackCancelled = 2,
  WGPURequestAdapterStatus_Unavailable = 3,
  WGPURequestAdapterStatus_Error = 4
} WGPURequestAdapterStatus;

typedef enum WGPURequestDeviceStatus {
  WGPURequestDeviceStatus_Success = 1,
  WGPURequestDeviceStatus_CallbackCancelled = 2,
  WGPURequestDeviceStatus_Error = 3
} WGPURequestDeviceStatus;

typedef enum WGPUDeviceLostReason {
  WGPUDeviceLostReason_Unknown = 1,
  WGPUDeviceLostReason_Destroyed = 2,
  WGPUDeviceLostReason_CallbackCancelled = 3,
  WGPUDeviceLostReason_FailedCreation = 4
} WGPUDeviceLostReason;

typedef enum WGPUErrorType {
  WGPUErrorType_NoError = 1,
  WGPUErrorType_Validation = 2,
  WGPUErrorType_OutOfMemory = 3,
  WGPUErrorType_Internal = 4,
  WGPUErrorType_Unknown = 5
} WGPUErrorType;

typedef enum WGPUErrorFilter {
  WGPUErrorFilter_Validation = 1,
  WGPUErrorFilter_OutOfMemory = 2,
  WGPUErrorFilter_Internal = 3
} WGPUErrorFilter;

typedef enum WGPUStatus {
  WGPUStatus_Success = 1,
  WGPUStatus_Error = 2
} WGPUStatus;

typedef enum WGPUWaitStatus {
  WGPUWaitStatus_Success = 1,
  WGPUWaitStatus_TimedOut = 2,
  WGPUWaitStatus_Error = 3
} WGPUWaitStatus;

typedef enum WGPUWGSLLanguageFeatureName {
  WGPUWGSLLanguageFeatureName_ReadonlyAndReadwriteStorageTextures = 1,
  WGPUWGSLLanguageFeatureName_Packed4x8IntegerDotProduct = 2,
  WGPUWGSLLanguageFeatureName_UnrestrictedPointerParameters = 3,
  WGPUWGSLLanguageFeatureName_PointerCompositeAccess = 4,
  WGPUWGSLLanguageFeatureName_UniformBufferStandardLayout = 5,
  WGPUWGSLLanguageFeatureName_SubgroupId = 6,
  WGPUWGSLLanguageFeatureName_TextureAndSamplerLet = 7,
  WGPUWGSLLanguageFeatureName_SubgroupUniformity = 8,
  WGPUWGSLLanguageFeatureName_TextureFormatsTier1 = 9,
  WGPUWGSLLanguageFeatureName_LinearIndexing = 10
} WGPUWGSLLanguageFeatureName;

typedef enum WGPUFeatureName {
  WGPUFeatureName_CoreFeaturesAndLimits = 1,
  WGPUFeatureName_DepthClipControl = 2,
  WGPUFeatureName_Depth32FloatStencil8 = 3,
  WGPUFeatureName_TextureCompressionBC = 4,
  WGPUFeatureName_TextureCompressionBCSliced3D = 5,
  WGPUFeatureName_TextureCompressionETC2 = 6,
  WGPUFeatureName_TextureCompressionASTC = 7,
  WGPUFeatureName_TextureCompressionASTCSliced3D = 8,
  WGPUFeatureName_TimestampQuery = 9,
  WGPUFeatureName_IndirectFirstInstance = 10,
  WGPUFeatureName_ShaderF16 = 11,
  WGPUFeatureName_RG11B10UfloatRenderable = 12,
  WGPUFeatureName_BGRA8UnormStorage = 13,
  WGPUFeatureName_Float32Filterable = 14,
  WGPUFeatureName_Float32Blendable = 15,
  WGPUFeatureName_ClipDistances = 16,
  WGPUFeatureName_DualSourceBlending = 17,
  WGPUFeatureName_Subgroups = 18,
  WGPUFeatureName_TextureFormatsTier1 = 19,
  WGPUFeatureName_TextureFormatsTier2 = 20,
  WGPUFeatureName_PrimitiveIndex = 21,
  WGPUFeatureName_TextureComponentSwizzle = 22
} WGPUFeatureName;

typedef enum WGPUNativeFeature {
  WGPUNativeFeature_Immediates = 0x00030001,
  WGPUNativeFeature_TextureAdapterSpecificFormatFeatures = 0x00030002,
  WGPUNativeFeature_MultiDrawIndirectCount = 0x00030004,
  WGPUNativeFeature_VertexWritableStorage = 0x00030005,
  WGPUNativeFeature_TextureBindingArray = 0x00030006,
  WGPUNativeFeature_SampledTextureAndStorageBufferArrayNonUniformIndexing = 0x00030007,
  WGPUNativeFeature_PipelineStatisticsQuery = 0x00030008,
  WGPUNativeFeature_StorageResourceBindingArray = 0x00030009,
  WGPUNativeFeature_PartiallyBoundBindingArray = 0x0003000A,
  WGPUNativeFeature_TextureFormat16bitNorm = 0x0003000B,
  WGPUNativeFeature_TextureCompressionAstcHdr = 0x0003000C,
  WGPUNativeFeature_MappablePrimaryBuffers = 0x0003000E,
  WGPUNativeFeature_BufferBindingArray = 0x0003000F,
  WGPUNativeFeature_StorageTextureArrayNonUniformIndexing = 0x00030010,
  WGPUNativeFeature_PolygonModeLine = 0x00030013,
  WGPUNativeFeature_PolygonModePoint = 0x00030014,
  WGPUNativeFeature_ConservativeRasterization = 0x00030015,
  WGPUNativeFeature_ClearTexture = 0x00030016,
  WGPUNativeFeature_Multiview = 0x00030018,
  WGPUNativeFeature_VertexAttribute64bit = 0x00030019,
  WGPUNativeFeature_TextureFormatNv12 = 0x0003001A,
  WGPUNativeFeature_RayQuery = 0x0003001C,
  WGPUNativeFeature_ShaderF64 = 0x0003001D,
  WGPUNativeFeature_ShaderI16 = 0x0003001E,
  WGPUNativeFeature_ShaderEarlyDepthTest = 0x00030020,
  WGPUNativeFeature_Subgroup = 0x00030021,
  WGPUNativeFeature_SubgroupVertex = 0x00030022,
  WGPUNativeFeature_SubgroupBarrier = 0x00030023,
  WGPUNativeFeature_TimestampQueryInsideEncoders = 0x00030024,
  WGPUNativeFeature_TimestampQueryInsidePasses = 0x00030025,
  WGPUNativeFeature_ShaderInt64 = 0x00030026,
  WGPUNativeFeature_ShaderFloat32Atomic = 0x00030027,
  WGPUNativeFeature_TextureAtomic = 0x00030028,
  WGPUNativeFeature_TextureFormatP010 = 0x00030029,
  WGPUNativeFeature_PipelineCache = 0x0003002B,
  WGPUNativeFeature_ShaderInt64AtomicMinMax = 0x0003002C,
  WGPUNativeFeature_ShaderInt64AtomicAllOps = 0x0003002D,
  WGPUNativeFeature_TextureInt64Atomic = 0x00030030,
  WGPUNativeFeature_ShaderBarycentrics = 0x00030037,
  WGPUNativeFeature_SelectiveMultiview = 0x00030038,
  WGPUNativeFeature_MultisampleArray = 0x0003003A,
  WGPUNativeFeature_CooperativeMatrix = 0x0003003B,
  WGPUNativeFeature_ShaderPerVertex = 0x0003003C,
  WGPUNativeFeature_ShaderDrawIndex = 0x0003003D,
  WGPUNativeFeature_AccelerationStructureBindingArray = 0x0003003E,
  WGPUNativeFeature_MemoryDecorationCoherent = 0x0003003F,
  WGPUNativeFeature_MemoryDecorationVolatile = 0x00030040,
  WGPUNativeFeature_Force32 = 0x7FFFFFFF
} WGPUNativeFeature;

typedef enum WGPUInstanceFeatureName {
  WGPUInstanceFeatureName_TimedWaitAny = 1,
  WGPUInstanceFeatureName_ShaderSourceSPIRV = 2,
  WGPUInstanceFeatureName_MultipleDevicesPerAdapter = 3
} WGPUInstanceFeatureName;

typedef enum WGPUAddressMode {
  WGPUAddressMode_Undefined = 0,
  WGPUAddressMode_ClampToEdge = 1,
  WGPUAddressMode_Repeat = 2,
  WGPUAddressMode_MirrorRepeat = 3
} WGPUAddressMode;

typedef enum WGPUBufferBindingType {
  WGPUBufferBindingType_BindingNotUsed = 0,
  WGPUBufferBindingType_Undefined = 1,
  WGPUBufferBindingType_Uniform = 2,
  WGPUBufferBindingType_Storage = 3,
  WGPUBufferBindingType_ReadOnlyStorage = 4
} WGPUBufferBindingType;

typedef enum WGPUFilterMode {
  WGPUFilterMode_Undefined = 0,
  WGPUFilterMode_Nearest = 1,
  WGPUFilterMode_Linear = 2
} WGPUFilterMode;

typedef enum WGPUMipmapFilterMode {
  WGPUMipmapFilterMode_Undefined = 0,
  WGPUMipmapFilterMode_Nearest = 1,
  WGPUMipmapFilterMode_Linear = 2
} WGPUMipmapFilterMode;

typedef enum WGPUSamplerBindingType {
  WGPUSamplerBindingType_BindingNotUsed = 0,
  WGPUSamplerBindingType_Undefined = 1,
  WGPUSamplerBindingType_Filtering = 2,
  WGPUSamplerBindingType_NonFiltering = 3,
  WGPUSamplerBindingType_Comparison = 4
} WGPUSamplerBindingType;

typedef enum WGPUStorageTextureAccess {
  WGPUStorageTextureAccess_BindingNotUsed = 0,
  WGPUStorageTextureAccess_Undefined = 1,
  WGPUStorageTextureAccess_WriteOnly = 2,
  WGPUStorageTextureAccess_ReadOnly = 3,
  WGPUStorageTextureAccess_ReadWrite = 4
} WGPUStorageTextureAccess;

typedef enum WGPUTextureSampleType {
  WGPUTextureSampleType_BindingNotUsed = 0,
  WGPUTextureSampleType_Undefined = 1,
  WGPUTextureSampleType_Float = 2,
  WGPUTextureSampleType_UnfilterableFloat = 3,
  WGPUTextureSampleType_Depth = 4,
  WGPUTextureSampleType_Sint = 5,
  WGPUTextureSampleType_Uint = 6
} WGPUTextureSampleType;

typedef enum WGPUVertexFormat {
  WGPUVertexFormat_Uint8 = 1,
  WGPUVertexFormat_Uint8x2 = 2,
  WGPUVertexFormat_Uint8x4 = 3,
  WGPUVertexFormat_Sint8 = 4,
  WGPUVertexFormat_Sint8x2 = 5,
  WGPUVertexFormat_Sint8x4 = 6,
  WGPUVertexFormat_Unorm8 = 7,
  WGPUVertexFormat_Unorm8x2 = 8,
  WGPUVertexFormat_Unorm8x4 = 9,
  WGPUVertexFormat_Snorm8 = 10,
  WGPUVertexFormat_Snorm8x2 = 11,
  WGPUVertexFormat_Snorm8x4 = 12,
  WGPUVertexFormat_Uint16 = 13,
  WGPUVertexFormat_Uint16x2 = 14,
  WGPUVertexFormat_Uint16x4 = 15,
  WGPUVertexFormat_Sint16 = 16,
  WGPUVertexFormat_Sint16x2 = 17,
  WGPUVertexFormat_Sint16x4 = 18,
  WGPUVertexFormat_Unorm16 = 19,
  WGPUVertexFormat_Unorm16x2 = 20,
  WGPUVertexFormat_Unorm16x4 = 21,
  WGPUVertexFormat_Snorm16 = 22,
  WGPUVertexFormat_Snorm16x2 = 23,
  WGPUVertexFormat_Snorm16x4 = 24,
  WGPUVertexFormat_Float16 = 25,
  WGPUVertexFormat_Float16x2 = 26,
  WGPUVertexFormat_Float16x4 = 27,
  WGPUVertexFormat_Float32 = 28,
  WGPUVertexFormat_Float32x2 = 29,
  WGPUVertexFormat_Float32x3 = 30,
  WGPUVertexFormat_Float32x4 = 31,
  WGPUVertexFormat_Uint32 = 32,
  WGPUVertexFormat_Uint32x2 = 33,
  WGPUVertexFormat_Uint32x3 = 34,
  WGPUVertexFormat_Uint32x4 = 35,
  WGPUVertexFormat_Sint32 = 36,
  WGPUVertexFormat_Sint32x2 = 37,
  WGPUVertexFormat_Sint32x3 = 38,
  WGPUVertexFormat_Sint32x4 = 39,
  WGPUVertexFormat_Unorm10_10_10_2 = 40,
  WGPUVertexFormat_Unorm8x4BGRA = 41
} WGPUVertexFormat;

typedef enum WGPUVertexStepMode {
  WGPUVertexStepMode_Undefined = 0,
  WGPUVertexStepMode_Vertex = 1,
  WGPUVertexStepMode_Instance = 2
} WGPUVertexStepMode;

typedef enum WGPUCompositeAlphaMode {
  WGPUCompositeAlphaMode_Auto = 0,
  WGPUCompositeAlphaMode_Opaque = 1,
  WGPUCompositeAlphaMode_Premultiplied = 2,
  WGPUCompositeAlphaMode_Unpremultiplied = 3,
  WGPUCompositeAlphaMode_Inherit = 4
} WGPUCompositeAlphaMode;

typedef enum WGPUComponentSwizzle {
  WGPUComponentSwizzle_Undefined = 0,
  WGPUComponentSwizzle_Zero = 1,
  WGPUComponentSwizzle_One = 2,
  WGPUComponentSwizzle_R = 3,
  WGPUComponentSwizzle_G = 4,
  WGPUComponentSwizzle_B = 5,
  WGPUComponentSwizzle_A = 6
} WGPUComponentSwizzle;

typedef enum WGPUCreatePipelineAsyncStatus {
  WGPUCreatePipelineAsyncStatus_Success = 1,
  WGPUCreatePipelineAsyncStatus_CallbackCancelled = 2,
  WGPUCreatePipelineAsyncStatus_ValidationError = 3,
  WGPUCreatePipelineAsyncStatus_InternalError = 4
} WGPUCreatePipelineAsyncStatus;

typedef enum WGPUPresentMode {
  WGPUPresentMode_Undefined = 0,
  WGPUPresentMode_Fifo = 1,
  WGPUPresentMode_FifoRelaxed = 2,
  WGPUPresentMode_Immediate = 3,
  WGPUPresentMode_Mailbox = 4
} WGPUPresentMode;

typedef enum WGPUPredefinedColorSpace {
  WGPUPredefinedColorSpace_SRGB = 1,
  WGPUPredefinedColorSpace_DisplayP3 = 2
} WGPUPredefinedColorSpace;

typedef enum WGPUToneMappingMode {
  WGPUToneMappingMode_Standard = 1,
  WGPUToneMappingMode_Extended = 2
} WGPUToneMappingMode;

typedef enum WGPUQueryType {
  WGPUQueryType_Occlusion = 1,
  WGPUQueryType_Timestamp = 2
} WGPUQueryType;

typedef enum WGPUPipelineStatisticName {
  WGPUPipelineStatisticName_VertexShaderInvocations = 0,
  WGPUPipelineStatisticName_ClipperInvocations = 1,
  WGPUPipelineStatisticName_ClipperPrimitivesOut = 2,
  WGPUPipelineStatisticName_FragmentShaderInvocations = 3,
  WGPUPipelineStatisticName_ComputeShaderInvocations = 4
} WGPUPipelineStatisticName;

typedef enum WGPUPolygonMode {
  WGPUPolygonMode_Fill = 0,
  WGPUPolygonMode_Line = 1,
  WGPUPolygonMode_Point = 2
} WGPUPolygonMode;

typedef enum WGPUSurfaceGetCurrentTextureStatus {
  WGPUSurfaceGetCurrentTextureStatus_SuccessOptimal = 1,
  WGPUSurfaceGetCurrentTextureStatus_SuccessSuboptimal = 2,
  WGPUSurfaceGetCurrentTextureStatus_Timeout = 3,
  WGPUSurfaceGetCurrentTextureStatus_Outdated = 4,
  WGPUSurfaceGetCurrentTextureStatus_Lost = 5,
  WGPUSurfaceGetCurrentTextureStatus_Error = 6,
  WGPUSurfaceGetCurrentTextureStatus_Occluded = 196609
} WGPUSurfaceGetCurrentTextureStatus;

typedef enum WGPUBufferUsage {
  WGPUBufferUsage_None = 0,
  WGPUBufferUsage_MapRead = 1,
  WGPUBufferUsage_MapWrite = 2,
  WGPUBufferUsage_CopySrc = 4,
  WGPUBufferUsage_CopyDst = 8,
  WGPUBufferUsage_Index = 16,
  WGPUBufferUsage_Vertex = 32,
  WGPUBufferUsage_Uniform = 64,
  WGPUBufferUsage_Storage = 128,
  WGPUBufferUsage_Indirect = 256,
  WGPUBufferUsage_QueryResolve = 512
} WGPUBufferUsage;

typedef enum WGPUBufferMapState {
  WGPUBufferMapState_Unmapped = 1,
  WGPUBufferMapState_Pending = 2,
  WGPUBufferMapState_Mapped = 3
} WGPUBufferMapState;

typedef enum WGPUMapAsyncStatus {
  WGPUMapAsyncStatus_Success = 1,
  WGPUMapAsyncStatus_CallbackCancelled = 2,
  WGPUMapAsyncStatus_Error = 3,
  WGPUMapAsyncStatus_Aborted = 4
} WGPUMapAsyncStatus;

typedef enum WGPUPopErrorScopeStatus {
  WGPUPopErrorScopeStatus_Success = 1,
  WGPUPopErrorScopeStatus_CallbackCancelled = 2,
  WGPUPopErrorScopeStatus_Error = 3
} WGPUPopErrorScopeStatus;

typedef enum WGPUOptionalBool {
  WGPUOptionalBool_False = 0,
  WGPUOptionalBool_True = 1,
  WGPUOptionalBool_Undefined = 2
} WGPUOptionalBool;

typedef enum WGPUQueueWorkDoneStatus {
  WGPUQueueWorkDoneStatus_Success = 1,
  WGPUQueueWorkDoneStatus_CallbackCancelled = 2,
  WGPUQueueWorkDoneStatus_Error = 3
} WGPUQueueWorkDoneStatus;

typedef enum WGPUTextureFormat {
  WGPUTextureFormat_Undefined = 0,
  WGPUTextureFormat_R8Unorm = 1,
  WGPUTextureFormat_R8Snorm = 2,
  WGPUTextureFormat_R8Uint = 3,
  WGPUTextureFormat_R8Sint = 4,
  WGPUTextureFormat_R16Unorm = 5,
  WGPUTextureFormat_R16Snorm = 6,
  WGPUTextureFormat_R16Uint = 7,
  WGPUTextureFormat_R16Sint = 8,
  WGPUTextureFormat_R16Float = 9,
  WGPUTextureFormat_RG8Unorm = 10,
  WGPUTextureFormat_RG8Snorm = 11,
  WGPUTextureFormat_RG8Uint = 12,
  WGPUTextureFormat_RG8Sint = 13,
  WGPUTextureFormat_R32Float = 14,
  WGPUTextureFormat_R32Uint = 15,
  WGPUTextureFormat_R32Sint = 16,
  WGPUTextureFormat_RG16Unorm = 17,
  WGPUTextureFormat_RG16Snorm = 18,
  WGPUTextureFormat_RG16Uint = 19,
  WGPUTextureFormat_RG16Sint = 20,
  WGPUTextureFormat_RG16Float = 21,
  WGPUTextureFormat_RGBA8Unorm = 22,
  WGPUTextureFormat_RGBA8UnormSrgb = 23,
  WGPUTextureFormat_RGBA8Snorm = 24,
  WGPUTextureFormat_RGBA8Uint = 25,
  WGPUTextureFormat_RGBA8Sint = 26,
  WGPUTextureFormat_BGRA8Unorm = 27,
  WGPUTextureFormat_BGRA8UnormSrgb = 28,
  WGPUTextureFormat_RGB10A2Uint = 29,
  WGPUTextureFormat_RGB10A2Unorm = 30,
  WGPUTextureFormat_RG11B10Ufloat = 31,
  WGPUTextureFormat_RGB9E5Ufloat = 32,
  WGPUTextureFormat_RG32Float = 33,
  WGPUTextureFormat_RG32Uint = 34,
  WGPUTextureFormat_RG32Sint = 35,
  WGPUTextureFormat_RGBA16Unorm = 36,
  WGPUTextureFormat_RGBA16Snorm = 37,
  WGPUTextureFormat_RGBA16Uint = 38,
  WGPUTextureFormat_RGBA16Sint = 39,
  WGPUTextureFormat_RGBA16Float = 40,
  WGPUTextureFormat_RGBA32Float = 41,
  WGPUTextureFormat_RGBA32Uint = 42,
  WGPUTextureFormat_RGBA32Sint = 43,
  WGPUTextureFormat_Stencil8 = 44,
  WGPUTextureFormat_Depth16Unorm = 45,
  WGPUTextureFormat_Depth24Plus = 46,
  WGPUTextureFormat_Depth24PlusStencil8 = 47,
  WGPUTextureFormat_Depth32Float = 48,
  WGPUTextureFormat_Depth32FloatStencil8 = 49,
  WGPUTextureFormat_BC1RGBAUnorm = 50,
  WGPUTextureFormat_BC1RGBAUnormSrgb = 51,
  WGPUTextureFormat_BC2RGBAUnorm = 52,
  WGPUTextureFormat_BC2RGBAUnormSrgb = 53,
  WGPUTextureFormat_BC3RGBAUnorm = 54,
  WGPUTextureFormat_BC3RGBAUnormSrgb = 55,
  WGPUTextureFormat_BC4RUnorm = 56,
  WGPUTextureFormat_BC4RSnorm = 57,
  WGPUTextureFormat_BC5RGUnorm = 58,
  WGPUTextureFormat_BC5RGSnorm = 59,
  WGPUTextureFormat_BC6HRGBUfloat = 60,
  WGPUTextureFormat_BC6HRGBFloat = 61,
  WGPUTextureFormat_BC7RGBAUnorm = 62,
  WGPUTextureFormat_BC7RGBAUnormSrgb = 63,
  WGPUTextureFormat_ETC2RGB8Unorm = 64,
  WGPUTextureFormat_ETC2RGB8UnormSrgb = 65,
  WGPUTextureFormat_ETC2RGB8A1Unorm = 66,
  WGPUTextureFormat_ETC2RGB8A1UnormSrgb = 67,
  WGPUTextureFormat_ETC2RGBA8Unorm = 68,
  WGPUTextureFormat_ETC2RGBA8UnormSrgb = 69,
  WGPUTextureFormat_EACR11Unorm = 70,
  WGPUTextureFormat_EACR11Snorm = 71,
  WGPUTextureFormat_EACRG11Unorm = 72,
  WGPUTextureFormat_EACRG11Snorm = 73,
  WGPUTextureFormat_ASTC4x4Unorm = 74,
  WGPUTextureFormat_ASTC4x4UnormSrgb = 75,
  WGPUTextureFormat_ASTC5x4Unorm = 76,
  WGPUTextureFormat_ASTC5x4UnormSrgb = 77,
  WGPUTextureFormat_ASTC5x5Unorm = 78,
  WGPUTextureFormat_ASTC5x5UnormSrgb = 79,
  WGPUTextureFormat_ASTC6x5Unorm = 80,
  WGPUTextureFormat_ASTC6x5UnormSrgb = 81,
  WGPUTextureFormat_ASTC6x6Unorm = 82,
  WGPUTextureFormat_ASTC6x6UnormSrgb = 83,
  WGPUTextureFormat_ASTC8x5Unorm = 84,
  WGPUTextureFormat_ASTC8x5UnormSrgb = 85,
  WGPUTextureFormat_ASTC8x6Unorm = 86,
  WGPUTextureFormat_ASTC8x6UnormSrgb = 87,
  WGPUTextureFormat_ASTC8x8Unorm = 88,
  WGPUTextureFormat_ASTC8x8UnormSrgb = 89,
  WGPUTextureFormat_ASTC10x5Unorm = 90,
  WGPUTextureFormat_ASTC10x5UnormSrgb = 91,
  WGPUTextureFormat_ASTC10x6Unorm = 92,
  WGPUTextureFormat_ASTC10x6UnormSrgb = 93,
  WGPUTextureFormat_ASTC10x8Unorm = 94,
  WGPUTextureFormat_ASTC10x8UnormSrgb = 95,
  WGPUTextureFormat_ASTC10x10Unorm = 96,
  WGPUTextureFormat_ASTC10x10UnormSrgb = 97,
  WGPUTextureFormat_ASTC12x10Unorm = 98,
  WGPUTextureFormat_ASTC12x10UnormSrgb = 99,
  WGPUTextureFormat_ASTC12x12Unorm = 100,
  WGPUTextureFormat_ASTC12x12UnormSrgb = 101
} WGPUTextureFormat;

typedef enum WGPUTextureDimension {
  WGPUTextureDimension_Undefined = 0,
  WGPUTextureDimension_1D = 1,
  WGPUTextureDimension_2D = 2,
  WGPUTextureDimension_3D = 3
} WGPUTextureDimension;

typedef enum WGPUTextureViewDimension {
  WGPUTextureViewDimension_Undefined = 0,
  WGPUTextureViewDimension_1D = 1,
  WGPUTextureViewDimension_2D = 2,
  WGPUTextureViewDimension_2DArray = 3,
  WGPUTextureViewDimension_Cube = 4,
  WGPUTextureViewDimension_CubeArray = 5,
  WGPUTextureViewDimension_3D = 6
} WGPUTextureViewDimension;

typedef enum WGPUTextureAspect {
  WGPUTextureAspect_Undefined = 0,
  WGPUTextureAspect_All = 1,
  WGPUTextureAspect_StencilOnly = 2,
  WGPUTextureAspect_DepthOnly = 3
} WGPUTextureAspect;

typedef enum WGPULoadOp {
  WGPULoadOp_Undefined = 0,
  WGPULoadOp_Load = 1,
  WGPULoadOp_Clear = 2
} WGPULoadOp;

typedef enum WGPUStoreOp {
  WGPUStoreOp_Undefined = 0,
  WGPUStoreOp_Store = 1,
  WGPUStoreOp_Discard = 2
} WGPUStoreOp;

typedef enum WGPUStencilOperation {
  WGPUStencilOperation_Undefined = 0,
  WGPUStencilOperation_Keep = 1,
  WGPUStencilOperation_Zero = 2,
  WGPUStencilOperation_Replace = 3,
  WGPUStencilOperation_Invert = 4,
  WGPUStencilOperation_IncrementClamp = 5,
  WGPUStencilOperation_DecrementClamp = 6,
  WGPUStencilOperation_IncrementWrap = 7,
  WGPUStencilOperation_DecrementWrap = 8
} WGPUStencilOperation;

typedef enum WGPUPrimitiveTopology {
  WGPUPrimitiveTopology_Undefined = 0,
  WGPUPrimitiveTopology_PointList = 1,
  WGPUPrimitiveTopology_LineList = 2,
  WGPUPrimitiveTopology_LineStrip = 3,
  WGPUPrimitiveTopology_TriangleList = 4,
  WGPUPrimitiveTopology_TriangleStrip = 5
} WGPUPrimitiveTopology;

typedef enum WGPUIndexFormat {
  WGPUIndexFormat_Undefined = 0,
  WGPUIndexFormat_Uint16 = 1,
  WGPUIndexFormat_Uint32 = 2
} WGPUIndexFormat;

typedef enum WGPUFrontFace {
  WGPUFrontFace_Undefined = 0,
  WGPUFrontFace_CCW = 1,
  WGPUFrontFace_CW = 2
} WGPUFrontFace;

typedef enum WGPUCullMode {
  WGPUCullMode_Undefined = 0,
  WGPUCullMode_None = 1,
  WGPUCullMode_Front = 2,
  WGPUCullMode_Back = 3
} WGPUCullMode;

typedef enum WGPUBlendFactor {
  WGPUBlendFactor_Undefined = 0,
  WGPUBlendFactor_Zero = 1,
  WGPUBlendFactor_One = 2,
  WGPUBlendFactor_Src = 3,
  WGPUBlendFactor_OneMinusSrc = 4,
  WGPUBlendFactor_SrcAlpha = 5,
  WGPUBlendFactor_OneMinusSrcAlpha = 6,
  WGPUBlendFactor_Dst = 7,
  WGPUBlendFactor_OneMinusDst = 8,
  WGPUBlendFactor_DstAlpha = 9,
  WGPUBlendFactor_OneMinusDstAlpha = 10,
  WGPUBlendFactor_SrcAlphaSaturated = 11,
  WGPUBlendFactor_Constant = 12,
  WGPUBlendFactor_OneMinusConstant = 13,
  WGPUBlendFactor_Src1 = 14,
  WGPUBlendFactor_OneMinusSrc1 = 15,
  WGPUBlendFactor_Src1Alpha = 16,
  WGPUBlendFactor_OneMinusSrc1Alpha = 17
} WGPUBlendFactor;

typedef enum WGPUBlendOperation {
  WGPUBlendOperation_Undefined = 0,
  WGPUBlendOperation_Add = 1,
  WGPUBlendOperation_Subtract = 2,
  WGPUBlendOperation_ReverseSubtract = 3,
  WGPUBlendOperation_Min = 4,
  WGPUBlendOperation_Max = 5
} WGPUBlendOperation;

typedef enum WGPUSType {
  WGPUSType_ShaderSourceSPIRV = 1,
  WGPUSType_ShaderSourceWGSL = 2,
  WGPUSType_RenderPassMaxDrawCount = 3,
  WGPUSType_SurfaceSourceMetalLayer = 4,
  WGPUSType_SurfaceSourceWindowsHWND = 5,
  WGPUSType_SurfaceSourceXlibWindow = 6,
  WGPUSType_SurfaceSourceWaylandSurface = 7,
  WGPUSType_SurfaceSourceAndroidNativeWindow = 8,
  WGPUSType_SurfaceSourceXCBWindow = 9,
  WGPUSType_SurfaceColorManagement = 10,
  WGPUSType_RequestAdapterWebXROptions = 11,
  WGPUSType_TextureComponentSwizzleDescriptor = 12,
  WGPUSType_ExternalTextureBindingLayout = 13,
  WGPUSType_ExternalTextureBindingEntry = 14,
  WGPUSType_CompatibilityModeLimits = 15,
  WGPUSType_TextureBindingViewDimension = 16,
  WGPUNativeSType_DeviceExtras = 196609,
  WGPUNativeSType_NativeLimits = 196610,
  WGPUNativeSType_PipelineLayoutExtras = 196611,
  WGPUNativeSType_ShaderSourceGLSL = 196612,
  WGPUNativeSType_InstanceExtras = 196614,
  WGPUNativeSType_BindGroupEntryExtras = 196615,
  WGPUNativeSType_BindGroupLayoutEntryExtras = 196616,
  WGPUNativeSType_QuerySetDescriptorExtras = 196617,
  WGPUNativeSType_SurfaceConfigurationExtras = 196618,
  WGPUNativeSType_SurfaceSourceSwapChainPanel = 196619,
  WGPUNativeSType_PrimitiveStateExtras = 196620
} WGPUSType;

typedef WGPUFlags WGPUInstanceBackend;
typedef WGPUFlags WGPUInstanceFlag;

#define WGPUInstanceBackend_All UINT64_C(0)
#define WGPUInstanceBackend_Vulkan UINT64_C(1)
#define WGPUInstanceBackend_GL UINT64_C(2)
#define WGPUInstanceBackend_Metal UINT64_C(4)
#define WGPUInstanceBackend_DX12 UINT64_C(8)
#define WGPUInstanceBackend_BrowserWebGPU UINT64_C(32)
#define WGPUInstanceBackend_Primary UINT64_C(45)
#define WGPUInstanceBackend_Secondary UINT64_C(2)

#define WGPUInstanceFlag_Empty UINT64_C(0)
#define WGPUInstanceFlag_Debug UINT64_C(1)
#define WGPUInstanceFlag_Validation UINT64_C(2)
#define WGPUInstanceFlag_DiscardHalLabels UINT64_C(4)
#define WGPUInstanceFlag_AllowUnderlyingNoncompliantAdapter UINT64_C(8)
#define WGPUInstanceFlag_GPUBasedValidation UINT64_C(16)
#define WGPUInstanceFlag_ValidationIndirectCall UINT64_C(32)
#define WGPUInstanceFlag_AutomaticTimestampNormalization UINT64_C(64)
#define WGPUInstanceFlag_Default UINT64_C(16777216)
#define WGPUInstanceFlag_Debugging UINT64_C(33554432)
#define WGPUInstanceFlag_AdvancedDebugging UINT64_C(67108864)
#define WGPUInstanceFlag_WithEnv UINT64_C(134217728)

typedef enum WGPUNativeSType {
  WGPUSType_DeviceExtras = 0x00030001,
  WGPUSType_NativeLimits = 0x00030002,
  WGPUSType_PipelineLayoutExtras = 0x00030003,
  WGPUSType_ShaderSourceGLSL = 0x00030004,
  WGPUSType_InstanceExtras = 0x00030006,
  WGPUSType_BindGroupEntryExtras = 0x00030007,
  WGPUSType_BindGroupLayoutEntryExtras = 0x00030008,
  WGPUSType_QuerySetDescriptorExtras = 0x00030009,
  WGPUSType_SurfaceConfigurationExtras = 0x0003000A,
  WGPUSType_SurfaceSourceSwapChainPanel = 0x0003000B,
  WGPUSType_PrimitiveStateExtras = 0x0003000C
} WGPUNativeSType;

typedef enum WGPUNativeSurfaceGetCurrentTextureStatus {
  WGPUNativeSurfaceGetCurrentTextureStatus_Occluded = 0x00030001
} WGPUNativeSurfaceGetCurrentTextureStatus;

typedef enum WGPUDx12Compiler {
  WGPUDx12Compiler_Undefined = 0,
  WGPUDx12Compiler_Fxc = 1,
  WGPUDx12Compiler_Dxc = 2
} WGPUDx12Compiler;

typedef enum WGPUGles3MinorVersion {
  WGPUGles3MinorVersion_Automatic = 0,
  WGPUGles3MinorVersion_Version0 = 1,
  WGPUGles3MinorVersion_Version1 = 2,
  WGPUGles3MinorVersion_Version2 = 3
} WGPUGles3MinorVersion;

typedef enum WGPUNativeQueryType {
  WGPUNativeQueryType_PipelineStatistics = 0x00030000
} WGPUNativeQueryType;

typedef enum WGPUDxcMaxShaderModel {
  WGPUDxcMaxShaderModel_V6_0 = 0,
  WGPUDxcMaxShaderModel_V6_1 = 1,
  WGPUDxcMaxShaderModel_V6_2 = 2,
  WGPUDxcMaxShaderModel_V6_3 = 3,
  WGPUDxcMaxShaderModel_V6_4 = 4,
  WGPUDxcMaxShaderModel_V6_5 = 5,
  WGPUDxcMaxShaderModel_V6_6 = 6,
  WGPUDxcMaxShaderModel_V6_7 = 7
} WGPUDxcMaxShaderModel;

typedef enum WGPUGLFenceBehaviour {
  WGPUGLFenceBehaviour_Normal = 0,
  WGPUGLFenceBehaviour_AutoFinish = 1
} WGPUGLFenceBehaviour;

typedef enum WGPUDx12SwapchainKind {
  WGPUDx12SwapchainKind_Undefined = 0,
  WGPUDx12SwapchainKind_DxgiFromHwnd = 1,
  WGPUDx12SwapchainKind_DxgiFromVisual = 2
} WGPUDx12SwapchainKind;

typedef enum WGPUNativeDisplayHandleType {
  WGPUNativeDisplayHandleType_None = 0,
  WGPUNativeDisplayHandleType_Xlib = 1,
  WGPUNativeDisplayHandleType_Xcb = 2,
  WGPUNativeDisplayHandleType_Wayland = 3
} WGPUNativeDisplayHandleType;

typedef enum WGPUNativeTextureFormat {
  WGPUNativeTextureFormat_R16Unorm = 0x00030001,
  WGPUNativeTextureFormat_R16Snorm = 0x00030002,
  WGPUNativeTextureFormat_Rg16Unorm = 0x00030003,
  WGPUNativeTextureFormat_Rg16Snorm = 0x00030004,
  WGPUNativeTextureFormat_Rgba16Unorm = 0x00030005,
  WGPUNativeTextureFormat_Rgba16Snorm = 0x00030006,
  WGPUNativeTextureFormat_NV12 = 0x00030007,
  WGPUNativeTextureFormat_P010 = 0x00030008
} WGPUNativeTextureFormat;

typedef struct WGPUXlibDisplayHandle {
  void *display;
  int screen;
} WGPUXlibDisplayHandle;

typedef struct WGPUXcbDisplayHandle {
  void *connection;
  int screen;
} WGPUXcbDisplayHandle;

typedef struct WGPUWaylandDisplayHandle {
  void *display;
} WGPUWaylandDisplayHandle;

typedef struct WGPUNativeDisplayHandle {
  WGPUNativeDisplayHandleType type;
  uint32_t padding;
  uint64_t data0;
  uint64_t data1;
} WGPUNativeDisplayHandle;

typedef struct WGPUStringView {
  char const *data;
  size_t length;
} WGPUStringView;

typedef struct WGPUChainedStruct {
  struct WGPUChainedStruct const *next;
  uint32_t sType;
} WGPUChainedStruct;

typedef void (*WGPUBufferMapCallback)(WGPUMapAsyncStatus status, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPUCompilationInfoCallback)(WGPUCompilationInfoRequestStatus status, struct WGPUCompilationInfo const *compilationInfo, void *userdata1, void *userdata2);
typedef void (*WGPUCreateComputePipelineAsyncCallback)(WGPUCreatePipelineAsyncStatus status, WGPUComputePipeline pipeline, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPUCreateRenderPipelineAsyncCallback)(WGPUCreatePipelineAsyncStatus status, WGPURenderPipeline pipeline, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPURequestAdapterCallback)(WGPURequestAdapterStatus status, WGPUAdapter adapter, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPURequestDeviceCallback)(WGPURequestDeviceStatus status, WGPUDevice device, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPUDeviceLostCallback)(WGPUDevice const *device, WGPUDeviceLostReason reason, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPULogCallback)(WGPULogLevel level, WGPUStringView message, void *userdata);
typedef void (*WGPUPopErrorScopeCallback)(WGPUPopErrorScopeStatus status, WGPUErrorType type, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPUQueueWorkDoneCallback)(WGPUQueueWorkDoneStatus status, WGPUStringView message, void *userdata1, void *userdata2);
typedef void (*WGPUUncapturedErrorCallback)(WGPUDevice const *device, WGPUErrorType type, WGPUStringView message, void *userdata1, void *userdata2);

typedef struct WGPUColor {
  double r;
  double g;
  double b;
  double a;
} WGPUColor;

typedef struct WGPUExtent3D {
  uint32_t width;
  uint32_t height;
  uint32_t depthOrArrayLayers;
} WGPUExtent3D;

typedef struct WGPUOrigin3D {
  uint32_t x;
  uint32_t y;
  uint32_t z;
} WGPUOrigin3D;

typedef struct WGPUFuture {
  uint64_t id;
} WGPUFuture;

typedef struct WGPUFutureWaitInfo {
  WGPUFuture future;
  WGPUBool completed;
} WGPUFutureWaitInfo;

typedef struct WGPUSupportedFeatures {
  size_t featureCount;
  WGPUFeatureName const *features;
} WGPUSupportedFeatures;

typedef struct WGPUSupportedInstanceFeatures {
  size_t featureCount;
  WGPUInstanceFeatureName const *features;
} WGPUSupportedInstanceFeatures;

typedef struct WGPUSupportedWGSLLanguageFeatures {
  size_t featureCount;
  WGPUWGSLLanguageFeatureName const *features;
} WGPUSupportedWGSLLanguageFeatures;

typedef struct WGPUInstanceLimits {
  WGPUChainedStruct *nextInChain;
  size_t timedWaitAnyMaxCount;
} WGPUInstanceLimits;

typedef struct WGPULimits {
  WGPUChainedStruct *nextInChain;
  uint32_t maxTextureDimension1D;
  uint32_t maxTextureDimension2D;
  uint32_t maxTextureDimension3D;
  uint32_t maxTextureArrayLayers;
  uint32_t maxBindGroups;
  uint32_t maxBindGroupsPlusVertexBuffers;
  uint32_t maxBindingsPerBindGroup;
  uint32_t maxDynamicUniformBuffersPerPipelineLayout;
  uint32_t maxDynamicStorageBuffersPerPipelineLayout;
  uint32_t maxSampledTexturesPerShaderStage;
  uint32_t maxSamplersPerShaderStage;
  uint32_t maxStorageBuffersPerShaderStage;
  uint32_t maxStorageTexturesPerShaderStage;
  uint32_t maxUniformBuffersPerShaderStage;
  uint64_t maxUniformBufferBindingSize;
  uint64_t maxStorageBufferBindingSize;
  uint32_t minUniformBufferOffsetAlignment;
  uint32_t minStorageBufferOffsetAlignment;
  uint32_t maxVertexBuffers;
  uint64_t maxBufferSize;
  uint32_t maxVertexAttributes;
  uint32_t maxVertexBufferArrayStride;
  uint32_t maxInterStageShaderVariables;
  uint32_t maxColorAttachments;
  uint32_t maxColorAttachmentBytesPerSample;
  uint32_t maxComputeWorkgroupStorageSize;
  uint32_t maxComputeInvocationsPerWorkgroup;
  uint32_t maxComputeWorkgroupSizeX;
  uint32_t maxComputeWorkgroupSizeY;
  uint32_t maxComputeWorkgroupSizeZ;
  uint32_t maxComputeWorkgroupsPerDimension;
  uint32_t maxImmediateSize;
} WGPULimits;

typedef struct WGPUCompatibilityModeLimits {
  WGPUChainedStruct chain;
  uint32_t maxStorageBuffersInVertexStage;
  uint32_t maxStorageTexturesInVertexStage;
  uint32_t maxStorageBuffersInFragmentStage;
  uint32_t maxStorageTexturesInFragmentStage;
} WGPUCompatibilityModeLimits;

typedef struct WGPUNativeLimits {
  WGPUChainedStruct chain;
  uint32_t maxImmediateSize;
  uint32_t maxNonSamplerBindings;
  uint32_t maxBindingArrayElementsPerShaderStage;
} WGPUNativeLimits;

typedef struct WGPUAdapterInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView vendor;
  WGPUStringView architecture;
  WGPUStringView device;
  WGPUStringView description;
  WGPUBackendType backendType;
  WGPUAdapterType adapterType;
  uint32_t vendorID;
  uint32_t deviceID;
  uint32_t subgroupMinSize;
  uint32_t subgroupMaxSize;
} WGPUAdapterInfo;

typedef struct WGPUInstanceDescriptor {
  WGPUChainedStruct const *nextInChain;
  size_t requiredFeatureCount;
  WGPUInstanceFeatureName const *requiredFeatures;
  WGPUInstanceLimits const *requiredLimits;
} WGPUInstanceDescriptor;

typedef struct WGPURequestAdapterOptions {
  WGPUChainedStruct const *nextInChain;
  WGPUFeatureLevel featureLevel;
  WGPUPowerPreference powerPreference;
  WGPUBool forceFallbackAdapter;
  WGPUBackendType backendType;
  WGPUSurface compatibleSurface;
} WGPURequestAdapterOptions;

typedef struct WGPURequestAdapterWebXROptions {
  WGPUChainedStruct chain;
  WGPUBool xrCompatible;
} WGPURequestAdapterWebXROptions;

typedef struct WGPUBufferDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUFlags usage;
  uint64_t size;
  WGPUBool mappedAtCreation;
} WGPUBufferDescriptor;

typedef struct WGPUBufferMapCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPUBufferMapCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUBufferMapCallbackInfo;

typedef struct WGPUCompilationInfoCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPUCompilationInfoCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUCompilationInfoCallbackInfo;

typedef struct WGPUCreateComputePipelineAsyncCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPUCreateComputePipelineAsyncCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUCreateComputePipelineAsyncCallbackInfo;

typedef struct WGPUCreateRenderPipelineAsyncCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPUCreateRenderPipelineAsyncCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUCreateRenderPipelineAsyncCallbackInfo;

typedef struct WGPUPopErrorScopeCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPUPopErrorScopeCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUPopErrorScopeCallbackInfo;

typedef struct WGPUQueueWorkDoneCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPUQueueWorkDoneCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUQueueWorkDoneCallbackInfo;

typedef struct WGPUQueueDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
} WGPUQueueDescriptor;

typedef struct WGPURenderBundleDescriptor {
  WGPUChainedStruct *nextInChain;
  WGPUStringView label;
} WGPURenderBundleDescriptor;

typedef struct WGPURenderBundleEncoderDescriptor {
  WGPUChainedStruct *nextInChain;
  WGPUStringView label;
  size_t colorFormatCount;
  WGPUTextureFormat const *colorFormats;
  WGPUTextureFormat depthStencilFormat;
  uint32_t sampleCount;
  WGPUBool depthReadOnly;
  WGPUBool stencilReadOnly;
} WGPURenderBundleEncoderDescriptor;

typedef struct WGPUBufferBindingLayout {
  WGPUChainedStruct const *nextInChain;
  WGPUBufferBindingType type;
  WGPUBool hasDynamicOffset;
  uint64_t minBindingSize;
} WGPUBufferBindingLayout;

typedef struct WGPUSamplerBindingLayout {
  WGPUChainedStruct const *nextInChain;
  WGPUSamplerBindingType type;
} WGPUSamplerBindingLayout;

typedef struct WGPUTextureBindingLayout {
  WGPUChainedStruct const *nextInChain;
  WGPUTextureSampleType sampleType;
  WGPUTextureViewDimension viewDimension;
  WGPUBool multisampled;
} WGPUTextureBindingLayout;

typedef struct WGPUStorageTextureBindingLayout {
  WGPUChainedStruct const *nextInChain;
  WGPUStorageTextureAccess access;
  WGPUTextureFormat format;
  WGPUTextureViewDimension viewDimension;
} WGPUStorageTextureBindingLayout;

typedef struct WGPUBindGroupLayoutEntry {
  WGPUChainedStruct const *nextInChain;
  uint32_t binding;
  WGPUFlags visibility;
  uint32_t bindingArraySize;
  WGPUBufferBindingLayout buffer;
  WGPUSamplerBindingLayout sampler;
  WGPUTextureBindingLayout texture;
  WGPUStorageTextureBindingLayout storageTexture;
} WGPUBindGroupLayoutEntry;

typedef struct WGPUBindGroupLayoutEntryExtras {
  WGPUChainedStruct chain;
  uint32_t count;
} WGPUBindGroupLayoutEntryExtras;

typedef struct WGPUExternalTextureBindingLayout {
  WGPUChainedStruct chain;
} WGPUExternalTextureBindingLayout;

typedef struct WGPUTextureBindingViewDimension {
  WGPUChainedStruct chain;
  WGPUTextureViewDimension textureBindingViewDimension;
} WGPUTextureBindingViewDimension;

typedef struct WGPUBindGroupLayoutDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  size_t entryCount;
  WGPUBindGroupLayoutEntry const *entries;
} WGPUBindGroupLayoutDescriptor;

typedef struct WGPUBindGroupEntry {
  WGPUChainedStruct const *nextInChain;
  uint32_t binding;
  WGPUBuffer buffer;
  uint64_t offset;
  uint64_t size;
  WGPUSampler sampler;
  WGPUTextureView textureView;
} WGPUBindGroupEntry;

typedef struct WGPUBindGroupEntryExtras {
  WGPUChainedStruct chain;
  WGPUBuffer const *buffers;
  size_t bufferCount;
  WGPUSampler const *samplers;
  size_t samplerCount;
  WGPUTextureView const *textureViews;
  size_t textureViewCount;
} WGPUBindGroupEntryExtras;

typedef struct WGPUExternalTextureBindingEntry {
  WGPUChainedStruct chain;
  WGPUExternalTexture externalTexture;
} WGPUExternalTextureBindingEntry;

typedef struct WGPUBindGroupDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUBindGroupLayout layout;
  size_t entryCount;
  WGPUBindGroupEntry const *entries;
} WGPUBindGroupDescriptor;

typedef struct WGPUPipelineLayoutDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  size_t bindGroupLayoutCount;
  WGPUBindGroupLayout const *bindGroupLayouts;
  uint32_t immediateSize;
} WGPUPipelineLayoutDescriptor;

typedef struct WGPUPipelineLayoutExtras {
  WGPUChainedStruct chain;
  uint32_t immediateDataSize;
} WGPUPipelineLayoutExtras;

typedef struct WGPUSamplerDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUAddressMode addressModeU;
  WGPUAddressMode addressModeV;
  WGPUAddressMode addressModeW;
  WGPUFilterMode magFilter;
  WGPUFilterMode minFilter;
  WGPUMipmapFilterMode mipmapFilter;
  float lodMinClamp;
  float lodMaxClamp;
  uint32_t compare;
  uint16_t maxAnisotropy;
} WGPUSamplerDescriptor;

typedef struct WGPUDeviceLostCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPUDeviceLostCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUDeviceLostCallbackInfo;

typedef struct WGPUUncapturedErrorCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUUncapturedErrorCallback callback;
  void *userdata1;
  void *userdata2;
} WGPUUncapturedErrorCallbackInfo;

typedef struct WGPUDeviceDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  size_t requiredFeatureCount;
  WGPUFeatureName const *requiredFeatures;
  WGPULimits const *requiredLimits;
  WGPUQueueDescriptor defaultQueue;
  WGPUDeviceLostCallbackInfo deviceLostCallbackInfo;
  WGPUUncapturedErrorCallbackInfo uncapturedErrorCallbackInfo;
} WGPUDeviceDescriptor;

typedef struct WGPUDeviceExtras {
  WGPUChainedStruct chain;
  WGPUStringView tracePath;
} WGPUDeviceExtras;

typedef struct WGPUTextureDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUTextureUsage usage;
  WGPUTextureDimension dimension;
  WGPUExtent3D size;
  WGPUTextureFormat format;
  uint32_t mipLevelCount;
  uint32_t sampleCount;
  size_t viewFormatCount;
  WGPUTextureFormat const *viewFormats;
} WGPUTextureDescriptor;

typedef struct WGPUTextureViewDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUTextureFormat format;
  WGPUTextureViewDimension dimension;
  uint32_t baseMipLevel;
  uint32_t mipLevelCount;
  uint32_t baseArrayLayer;
  uint32_t arrayLayerCount;
  WGPUTextureAspect aspect;
  WGPUTextureUsage usage;
} WGPUTextureViewDescriptor;

#include "wgpu_zero_support_types.h"

typedef struct WGPUTextureComponentSwizzle {
  WGPUComponentSwizzle r;
  WGPUComponentSwizzle g;
  WGPUComponentSwizzle b;
  WGPUComponentSwizzle a;
} WGPUTextureComponentSwizzle;

typedef struct WGPUTextureComponentSwizzleDescriptor {
  WGPUChainedStruct chain;
  WGPUTextureComponentSwizzle swizzle;
} WGPUTextureComponentSwizzleDescriptor;

typedef struct WGPUQuerySetDescriptor {
  WGPUChainedStruct *nextInChain;
  WGPUStringView label;
  WGPUQueryType type;
  uint32_t count;
} WGPUQuerySetDescriptor;

typedef struct WGPUQuerySetDescriptorExtras {
  WGPUChainedStruct chain;
  WGPUPipelineStatisticName const *pipelineStatistics;
  size_t pipelineStatisticCount;
} WGPUQuerySetDescriptorExtras;

typedef struct WGPUPassTimestampWrites {
  WGPUChainedStruct *nextInChain;
  WGPUQuerySet querySet;
  uint32_t beginningOfPassWriteIndex;
  uint32_t endOfPassWriteIndex;
} WGPUPassTimestampWrites;

typedef struct WGPUSurfaceDescriptor {
  WGPUChainedStruct *nextInChain;
  WGPUStringView label;
} WGPUSurfaceDescriptor;

typedef struct WGPUSurfaceCapabilities {
  WGPUChainedStruct *nextInChain;
  WGPUTextureUsage usages;
  size_t formatCount;
  WGPUTextureFormat const *formats;
  size_t presentModeCount;
  WGPUPresentMode const *presentModes;
  size_t alphaModeCount;
  WGPUCompositeAlphaMode const *alphaModes;
} WGPUSurfaceCapabilities;

typedef struct WGPUSurfaceConfiguration {
  WGPUChainedStruct *nextInChain;
  WGPUDevice device;
  WGPUTextureFormat format;
  WGPUTextureUsage usage;
  uint32_t width;
  uint32_t height;
  size_t viewFormatCount;
  WGPUTextureFormat const *viewFormats;
  WGPUCompositeAlphaMode alphaMode;
  WGPUPresentMode presentMode;
} WGPUSurfaceConfiguration;

typedef struct WGPUSurfaceConfigurationExtras {
  WGPUChainedStruct chain;
  uint32_t desiredMaximumFrameLatency;
} WGPUSurfaceConfigurationExtras;

typedef struct WGPUSurfaceColorManagement {
  WGPUChainedStruct chain;
  WGPUPredefinedColorSpace colorSpace;
  WGPUToneMappingMode toneMappingMode;
} WGPUSurfaceColorManagement;

typedef struct WGPUSurfaceSourceAndroidNativeWindow {
  WGPUChainedStruct chain;
  void *window;
} WGPUSurfaceSourceAndroidNativeWindow;

typedef struct WGPUSurfaceSourceMetalLayer {
  WGPUChainedStruct chain;
  void *layer;
} WGPUSurfaceSourceMetalLayer;

typedef struct WGPUSurfaceSourceWaylandSurface {
  WGPUChainedStruct chain;
  void *display;
  void *surface;
} WGPUSurfaceSourceWaylandSurface;

typedef struct WGPUSurfaceSourceWindowsHWND {
  WGPUChainedStruct chain;
  void *hinstance;
  void *hwnd;
} WGPUSurfaceSourceWindowsHWND;

typedef struct WGPUSurfaceSourceXCBWindow {
  WGPUChainedStruct chain;
  void *connection;
  uint32_t window;
} WGPUSurfaceSourceXCBWindow;

typedef struct WGPUSurfaceSourceXlibWindow {
  WGPUChainedStruct chain;
  void *display;
  uint64_t window;
} WGPUSurfaceSourceXlibWindow;

typedef struct WGPUSurfaceSourceSwapChainPanel {
  WGPUChainedStruct chain;
  void *panelNative;
} WGPUSurfaceSourceSwapChainPanel;

typedef struct WGPUSurfaceTexture {
  WGPUChainedStruct *nextInChain;
  WGPUTexture texture;
  WGPUSurfaceGetCurrentTextureStatus status;
} WGPUSurfaceTexture;

typedef struct WGPUTexelCopyBufferLayout {
  uint64_t offset;
  uint32_t bytesPerRow;
  uint32_t rowsPerImage;
} WGPUTexelCopyBufferLayout;

typedef struct WGPUTexelCopyBufferInfo {
  WGPUTexelCopyBufferLayout layout;
  WGPUBuffer buffer;
} WGPUTexelCopyBufferInfo;

typedef struct WGPUTexelCopyTextureInfo {
  WGPUTexture texture;
  uint32_t mipLevel;
  WGPUOrigin3D origin;
  WGPUTextureAspect aspect;
} WGPUTexelCopyTextureInfo;

typedef struct WGPUShaderSourceWGSL {
  WGPUChainedStruct chain;
  WGPUStringView code;
} WGPUShaderSourceWGSL;

typedef struct WGPUShaderSourceSPIRV {
  WGPUChainedStruct chain;
  uint32_t codeSize;
  uint32_t const *code;
} WGPUShaderSourceSPIRV;

typedef struct WGPUShaderDefine {
  WGPUStringView name;
  WGPUStringView value;
} WGPUShaderDefine;

typedef struct WGPUShaderSourceGLSL {
  WGPUChainedStruct chain;
  WGPUShaderStage stage;
  WGPUStringView code;
  uint32_t defineCount;
  WGPUShaderDefine const *defines;
} WGPUShaderSourceGLSL;

typedef struct WGPUShaderModuleDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
} WGPUShaderModuleDescriptor;

typedef struct WGPUShaderModuleDescriptorSpirV {
  WGPUStringView label;
  uint32_t sourceSize;
  uint32_t const *source;
} WGPUShaderModuleDescriptorSpirV;

typedef struct WGPURegistryReport {
  size_t numAllocated;
  size_t numKeptFromUser;
  size_t numReleasedFromUser;
  size_t elementSize;
} WGPURegistryReport;

typedef struct WGPUHubReport {
  WGPURegistryReport adapters;
  WGPURegistryReport devices;
  WGPURegistryReport queues;
  WGPURegistryReport pipelineLayouts;
  WGPURegistryReport shaderModules;
  WGPURegistryReport bindGroupLayouts;
  WGPURegistryReport bindGroups;
  WGPURegistryReport commandBuffers;
  WGPURegistryReport renderBundles;
  WGPURegistryReport renderPipelines;
  WGPURegistryReport computePipelines;
  WGPURegistryReport pipelineCaches;
  WGPURegistryReport querySets;
  WGPURegistryReport buffers;
  WGPURegistryReport textures;
  WGPURegistryReport textureViews;
  WGPURegistryReport samplers;
} WGPUHubReport;

typedef struct WGPUGlobalReport {
  WGPURegistryReport surfaces;
  WGPUHubReport hub;
} WGPUGlobalReport;

typedef struct WGPUInstanceEnumerateAdapterOptions {
  WGPUChainedStruct const *nextInChain;
  WGPUInstanceBackend backends;
} WGPUInstanceEnumerateAdapterOptions;

typedef struct WGPUCommandBufferDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
} WGPUCommandBufferDescriptor;

typedef struct WGPUCommandEncoderDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
} WGPUCommandEncoderDescriptor;

typedef struct WGPUBlendComponent {
  WGPUBlendOperation operation;
  WGPUBlendFactor srcFactor;
  WGPUBlendFactor dstFactor;
} WGPUBlendComponent;

typedef struct WGPUBlendState {
  WGPUBlendComponent color;
  WGPUBlendComponent alpha;
} WGPUBlendState;

typedef struct WGPUCompilationMessage {
  WGPUChainedStruct *nextInChain;
  WGPUStringView message;
  WGPUCompilationMessageType type;
  uint64_t lineNum;
  uint64_t linePos;
  uint64_t offset;
  uint64_t length;
} WGPUCompilationMessage;

typedef struct WGPUCompilationInfo {
  WGPUChainedStruct *nextInChain;
  size_t messageCount;
  WGPUCompilationMessage const *messages;
} WGPUCompilationInfo;

typedef struct WGPUConstantEntry {
  WGPUChainedStruct *nextInChain;
  WGPUStringView key;
  double value;
} WGPUConstantEntry;

typedef struct WGPUStencilFaceState {
  WGPUCompareFunction compare;
  WGPUStencilOperation failOp;
  WGPUStencilOperation depthFailOp;
  WGPUStencilOperation passOp;
} WGPUStencilFaceState;

typedef struct WGPUDepthStencilState {
  WGPUChainedStruct *nextInChain;
  WGPUTextureFormat format;
  WGPUOptionalBool depthWriteEnabled;
  WGPUCompareFunction depthCompare;
  WGPUStencilFaceState stencilFront;
  WGPUStencilFaceState stencilBack;
  uint32_t stencilReadMask;
  uint32_t stencilWriteMask;
  int32_t depthBias;
  float depthBiasSlopeScale;
  float depthBiasClamp;
} WGPUDepthStencilState;

typedef struct WGPUVertexAttribute {
  WGPUChainedStruct *nextInChain;
  WGPUVertexFormat format;
  uint64_t offset;
  uint32_t shaderLocation;
} WGPUVertexAttribute;

typedef struct WGPUVertexBufferLayout {
  WGPUChainedStruct *nextInChain;
  WGPUVertexStepMode stepMode;
  uint64_t arrayStride;
  size_t attributeCount;
  WGPUVertexAttribute const *attributes;
} WGPUVertexBufferLayout;

typedef struct WGPUColorTargetState {
  WGPUChainedStruct const *nextInChain;
  WGPUTextureFormat format;
  WGPUBlendState const *blend;
  WGPUColorWriteMask writeMask;
} WGPUColorTargetState;

typedef struct WGPUPrimitiveState {
  WGPUChainedStruct const *nextInChain;
  WGPUPrimitiveTopology topology;
  WGPUIndexFormat stripIndexFormat;
  WGPUFrontFace frontFace;
  WGPUCullMode cullMode;
  WGPUBool unclippedDepth;
} WGPUPrimitiveState;

typedef struct WGPUPrimitiveStateExtras {
  WGPUChainedStruct chain;
  WGPUPolygonMode polygonMode;
  WGPUBool conservative;
} WGPUPrimitiveStateExtras;

typedef struct WGPUMultisampleState {
  WGPUChainedStruct const *nextInChain;
  uint32_t count;
  uint32_t mask;
  WGPUBool alphaToCoverageEnabled;
} WGPUMultisampleState;

typedef struct WGPUVertexState {
  WGPUChainedStruct const *nextInChain;
  WGPUShaderModule module;
  WGPUStringView entryPoint;
  size_t constantCount;
  WGPUConstantEntry const *constants;
  size_t bufferCount;
  WGPUVertexBufferLayout const *buffers;
} WGPUVertexState;

typedef struct WGPUFragmentState {
  WGPUChainedStruct const *nextInChain;
  WGPUShaderModule module;
  WGPUStringView entryPoint;
  size_t constantCount;
  void const *constants;
  size_t targetCount;
  WGPUColorTargetState const *targets;
} WGPUFragmentState;

typedef struct WGPUComputePassDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUPassTimestampWrites const *timestampWrites;
} WGPUComputePassDescriptor;

typedef struct WGPUComputeState {
  WGPUChainedStruct const *nextInChain;
  WGPUShaderModule module;
  WGPUStringView entryPoint;
  size_t constantCount;
  WGPUConstantEntry const *constants;
} WGPUComputeState;

typedef struct WGPUComputePipelineDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUPipelineLayout layout;
  WGPUComputeState compute;
} WGPUComputePipelineDescriptor;

typedef struct WGPURenderPipelineDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUPipelineLayout layout;
  WGPUVertexState vertex;
  WGPUPrimitiveState primitive;
  WGPUDepthStencilState const *depthStencil;
  WGPUMultisampleState multisample;
  WGPUFragmentState const *fragment;
} WGPURenderPipelineDescriptor;

typedef struct WGPURenderPassColorAttachment {
  WGPUChainedStruct const *nextInChain;
  WGPUTextureView view;
  uint32_t depthSlice;
  WGPUTextureView resolveTarget;
  WGPULoadOp loadOp;
  WGPUStoreOp storeOp;
  WGPUColor clearValue;
} WGPURenderPassColorAttachment;

typedef struct WGPURenderPassDepthStencilAttachment {
  WGPUChainedStruct *nextInChain;
  WGPUTextureView view;
  WGPULoadOp depthLoadOp;
  WGPUStoreOp depthStoreOp;
  float depthClearValue;
  WGPUBool depthReadOnly;
  WGPULoadOp stencilLoadOp;
  WGPUStoreOp stencilStoreOp;
  uint32_t stencilClearValue;
  WGPUBool stencilReadOnly;
} WGPURenderPassDepthStencilAttachment;

typedef struct WGPURenderPassMaxDrawCount {
  WGPUChainedStruct chain;
  uint64_t maxDrawCount;
} WGPURenderPassMaxDrawCount;

typedef struct WGPURenderPassDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  size_t colorAttachmentCount;
  WGPURenderPassColorAttachment const *colorAttachments;
  WGPURenderPassDepthStencilAttachment const *depthStencilAttachment;
  WGPUQuerySet occlusionQuerySet;
  WGPUPassTimestampWrites const *timestampWrites;
} WGPURenderPassDescriptor;

typedef struct WGPUInstanceExtras {
  WGPUChainedStruct chain;
  WGPUInstanceBackend backends;
  WGPUInstanceFlag flags;
  WGPUDx12Compiler dx12ShaderCompiler;
  WGPUGles3MinorVersion gles3MinorVersion;
  WGPUGLFenceBehaviour glFenceBehaviour;
  WGPUStringView dxcPath;
  WGPUDxcMaxShaderModel dxcMaxShaderModel;
  WGPUDx12SwapchainKind dx12PresentationSystem;
  uint8_t const *budgetForDeviceCreation;
  uint8_t const *budgetForDeviceLoss;
  WGPUNativeDisplayHandle displayHandle;
} WGPUInstanceExtras;

typedef struct WGPURequestAdapterCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPURequestAdapterCallback callback;
  void *userdata1;
  void *userdata2;
} WGPURequestAdapterCallbackInfo;

typedef struct WGPURequestDeviceCallbackInfo {
  WGPUChainedStruct const *nextInChain;
  WGPUCallbackMode mode;
  WGPURequestDeviceCallback callback;
  void *userdata1;
  void *userdata2;
} WGPURequestDeviceCallbackInfo;

#include "wgpu_zero_proc_typedefs.h"
#include "wgpu_zero_proc_tables.h"

#include "wgpu_zero_function_decls.h"

#ifdef __cplusplus
}
#endif

#endif
