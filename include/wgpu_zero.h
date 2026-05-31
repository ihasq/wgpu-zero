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
  uint32_t maxNonSamplerBindings;
  uint32_t maxBindingArrayElementsPerShaderStage;
  uint32_t maxBindingArraySamplerElementsPerShaderStage;
  uint32_t maxMultiviewViewCount;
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

typedef struct WGPUImageSubresourceRange {
  WGPUTextureAspect aspect;
  uint32_t baseMipLevel;
  uint32_t mipLevelCount;
  uint32_t baseArrayLayer;
  uint32_t arrayLayerCount;
} WGPUImageSubresourceRange;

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

typedef WGPUInstance (*WGPUProcCreateInstance)(WGPU_NULLABLE WGPUInstanceDescriptor const * descriptor);
typedef void (*WGPUProcGetInstanceFeatures)(WGPUSupportedInstanceFeatures * features);
typedef WGPUStatus (*WGPUProcGetInstanceLimits)(WGPUInstanceLimits * limits);
typedef WGPUBool (*WGPUProcHasInstanceFeature)(WGPUInstanceFeatureName feature);
typedef WGPUProc (*WGPUProcGetProcAddress)(WGPUStringView procName);
typedef void (*WGPUProcAdapterGetFeatures)(WGPUAdapter adapter, WGPUSupportedFeatures * features);
typedef WGPUStatus (*WGPUProcAdapterGetInfo)(WGPUAdapter adapter, WGPUAdapterInfo * info);
typedef WGPUStatus (*WGPUProcAdapterGetLimits)(WGPUAdapter adapter, WGPULimits * limits);
typedef WGPUBool (*WGPUProcAdapterHasFeature)(WGPUAdapter adapter, WGPUFeatureName feature);
typedef WGPUFuture (*WGPUProcAdapterRequestDevice)(WGPUAdapter adapter, WGPU_NULLABLE WGPUDeviceDescriptor const * descriptor, WGPURequestDeviceCallbackInfo callbackInfo);
typedef void (*WGPUProcAdapterAddRef)(WGPUAdapter adapter);
typedef void (*WGPUProcAdapterRelease)(WGPUAdapter adapter);
typedef void (*WGPUProcAdapterInfoFreeMembers)(WGPUAdapterInfo adapterInfo);
typedef void (*WGPUProcBindGroupSetLabel)(WGPUBindGroup bindGroup, WGPUStringView label);
typedef void (*WGPUProcBindGroupAddRef)(WGPUBindGroup bindGroup);
typedef void (*WGPUProcBindGroupRelease)(WGPUBindGroup bindGroup);
typedef void (*WGPUProcBindGroupLayoutSetLabel)(WGPUBindGroupLayout bindGroupLayout, WGPUStringView label);
typedef void (*WGPUProcBindGroupLayoutAddRef)(WGPUBindGroupLayout bindGroupLayout);
typedef void (*WGPUProcBindGroupLayoutRelease)(WGPUBindGroupLayout bindGroupLayout);
typedef void (*WGPUProcBufferDestroy)(WGPUBuffer buffer);
typedef void const * (*WGPUProcBufferGetConstMappedRange)(WGPUBuffer buffer, size_t offset, size_t size);
typedef void * (*WGPUProcBufferGetMappedRange)(WGPUBuffer buffer, size_t offset, size_t size);
typedef WGPUBufferMapState (*WGPUProcBufferGetMapState)(WGPUBuffer buffer);
typedef uint64_t (*WGPUProcBufferGetSize)(WGPUBuffer buffer);
typedef WGPUBufferUsage (*WGPUProcBufferGetUsage)(WGPUBuffer buffer);
typedef WGPUFuture (*WGPUProcBufferMapAsync)(WGPUBuffer buffer, WGPUMapMode mode, size_t offset, size_t size, WGPUBufferMapCallbackInfo callbackInfo);
typedef WGPUStatus (*WGPUProcBufferReadMappedRange)(WGPUBuffer buffer, size_t offset, void * data, size_t size);
typedef void (*WGPUProcBufferSetLabel)(WGPUBuffer buffer, WGPUStringView label);
typedef void (*WGPUProcBufferUnmap)(WGPUBuffer buffer);
typedef WGPUStatus (*WGPUProcBufferWriteMappedRange)(WGPUBuffer buffer, size_t offset, void const * data, size_t size);
typedef void (*WGPUProcBufferAddRef)(WGPUBuffer buffer);
typedef void (*WGPUProcBufferRelease)(WGPUBuffer buffer);
typedef void (*WGPUProcCommandBufferSetLabel)(WGPUCommandBuffer commandBuffer, WGPUStringView label);
typedef void (*WGPUProcCommandBufferAddRef)(WGPUCommandBuffer commandBuffer);
typedef void (*WGPUProcCommandBufferRelease)(WGPUCommandBuffer commandBuffer);
typedef WGPUComputePassEncoder (*WGPUProcCommandEncoderBeginComputePass)(WGPUCommandEncoder commandEncoder, WGPU_NULLABLE WGPUComputePassDescriptor const * descriptor);
typedef WGPURenderPassEncoder (*WGPUProcCommandEncoderBeginRenderPass)(WGPUCommandEncoder commandEncoder, WGPURenderPassDescriptor const * descriptor);
typedef void (*WGPUProcCommandEncoderClearBuffer)(WGPUCommandEncoder commandEncoder, WGPUBuffer buffer, uint64_t offset, uint64_t size);
typedef void (*WGPUProcCommandEncoderCopyBufferToBuffer)(WGPUCommandEncoder commandEncoder, WGPUBuffer source, uint64_t sourceOffset, WGPUBuffer destination, uint64_t destinationOffset, uint64_t size);
typedef void (*WGPUProcCommandEncoderCopyBufferToTexture)(WGPUCommandEncoder commandEncoder, WGPUTexelCopyBufferInfo const * source, WGPUTexelCopyTextureInfo const * destination, WGPUExtent3D const * copySize);
typedef void (*WGPUProcCommandEncoderCopyTextureToBuffer)(WGPUCommandEncoder commandEncoder, WGPUTexelCopyTextureInfo const * source, WGPUTexelCopyBufferInfo const * destination, WGPUExtent3D const * copySize);
typedef void (*WGPUProcCommandEncoderCopyTextureToTexture)(WGPUCommandEncoder commandEncoder, WGPUTexelCopyTextureInfo const * source, WGPUTexelCopyTextureInfo const * destination, WGPUExtent3D const * copySize);
typedef WGPUCommandBuffer (*WGPUProcCommandEncoderFinish)(WGPUCommandEncoder commandEncoder, WGPU_NULLABLE WGPUCommandBufferDescriptor const * descriptor);
typedef void (*WGPUProcCommandEncoderInsertDebugMarker)(WGPUCommandEncoder commandEncoder, WGPUStringView markerLabel);
typedef void (*WGPUProcCommandEncoderPopDebugGroup)(WGPUCommandEncoder commandEncoder);
typedef void (*WGPUProcCommandEncoderPushDebugGroup)(WGPUCommandEncoder commandEncoder, WGPUStringView groupLabel);
typedef void (*WGPUProcCommandEncoderResolveQuerySet)(WGPUCommandEncoder commandEncoder, WGPUQuerySet querySet, uint32_t firstQuery, uint32_t queryCount, WGPUBuffer destination, uint64_t destinationOffset);
typedef void (*WGPUProcCommandEncoderSetLabel)(WGPUCommandEncoder commandEncoder, WGPUStringView label);
typedef void (*WGPUProcCommandEncoderWriteTimestamp)(WGPUCommandEncoder commandEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
typedef void (*WGPUProcCommandEncoderAddRef)(WGPUCommandEncoder commandEncoder);
typedef void (*WGPUProcCommandEncoderRelease)(WGPUCommandEncoder commandEncoder);
typedef void (*WGPUProcComputePassEncoderDispatchWorkgroups)(WGPUComputePassEncoder computePassEncoder, uint32_t workgroupCountX, uint32_t workgroupCountY, uint32_t workgroupCountZ);
typedef void (*WGPUProcComputePassEncoderDispatchWorkgroupsIndirect)(WGPUComputePassEncoder computePassEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
typedef void (*WGPUProcComputePassEncoderEnd)(WGPUComputePassEncoder computePassEncoder);
typedef void (*WGPUProcComputePassEncoderInsertDebugMarker)(WGPUComputePassEncoder computePassEncoder, WGPUStringView markerLabel);
typedef void (*WGPUProcComputePassEncoderPopDebugGroup)(WGPUComputePassEncoder computePassEncoder);
typedef void (*WGPUProcComputePassEncoderPushDebugGroup)(WGPUComputePassEncoder computePassEncoder, WGPUStringView groupLabel);
typedef void (*WGPUProcComputePassEncoderSetBindGroup)(WGPUComputePassEncoder computePassEncoder, uint32_t groupIndex, WGPU_NULLABLE WGPUBindGroup group, size_t dynamicOffsetCount, uint32_t const * dynamicOffsets);
typedef void (*WGPUProcComputePassEncoderSetImmediates)(WGPUComputePassEncoder computePassEncoder, uint32_t offset, uint32_t sizeBytes, void const *data);
typedef void (*WGPUProcComputePassEncoderSetLabel)(WGPUComputePassEncoder computePassEncoder, WGPUStringView label);
typedef void (*WGPUProcComputePassEncoderSetPipeline)(WGPUComputePassEncoder computePassEncoder, WGPUComputePipeline pipeline);
typedef void (*WGPUProcComputePassEncoderAddRef)(WGPUComputePassEncoder computePassEncoder);
typedef void (*WGPUProcComputePassEncoderRelease)(WGPUComputePassEncoder computePassEncoder);
typedef WGPUBindGroupLayout (*WGPUProcComputePipelineGetBindGroupLayout)(WGPUComputePipeline computePipeline, uint32_t groupIndex);
typedef void (*WGPUProcComputePipelineSetLabel)(WGPUComputePipeline computePipeline, WGPUStringView label);
typedef void (*WGPUProcComputePipelineAddRef)(WGPUComputePipeline computePipeline);
typedef void (*WGPUProcComputePipelineRelease)(WGPUComputePipeline computePipeline);
typedef WGPUBindGroup (*WGPUProcDeviceCreateBindGroup)(WGPUDevice device, WGPUBindGroupDescriptor const * descriptor);
typedef WGPUBindGroupLayout (*WGPUProcDeviceCreateBindGroupLayout)(WGPUDevice device, WGPUBindGroupLayoutDescriptor const * descriptor);
typedef WGPU_NULLABLE WGPUBuffer (*WGPUProcDeviceCreateBuffer)(WGPUDevice device, WGPUBufferDescriptor const * descriptor);
typedef WGPUCommandEncoder (*WGPUProcDeviceCreateCommandEncoder)(WGPUDevice device, WGPU_NULLABLE WGPUCommandEncoderDescriptor const * descriptor);
typedef WGPUComputePipeline (*WGPUProcDeviceCreateComputePipeline)(WGPUDevice device, WGPUComputePipelineDescriptor const * descriptor);
typedef WGPUFuture (*WGPUProcDeviceCreateComputePipelineAsync)(WGPUDevice device, WGPUComputePipelineDescriptor const * descriptor, WGPUCreateComputePipelineAsyncCallbackInfo callbackInfo);
typedef WGPUPipelineLayout (*WGPUProcDeviceCreatePipelineLayout)(WGPUDevice device, WGPUPipelineLayoutDescriptor const * descriptor);
typedef WGPUQuerySet (*WGPUProcDeviceCreateQuerySet)(WGPUDevice device, WGPUQuerySetDescriptor const * descriptor);
typedef WGPURenderBundleEncoder (*WGPUProcDeviceCreateRenderBundleEncoder)(WGPUDevice device, WGPURenderBundleEncoderDescriptor const * descriptor);
typedef WGPURenderPipeline (*WGPUProcDeviceCreateRenderPipeline)(WGPUDevice device, WGPURenderPipelineDescriptor const * descriptor);
typedef WGPUFuture (*WGPUProcDeviceCreateRenderPipelineAsync)(WGPUDevice device, WGPURenderPipelineDescriptor const * descriptor, WGPUCreateRenderPipelineAsyncCallbackInfo callbackInfo);
typedef WGPUSampler (*WGPUProcDeviceCreateSampler)(WGPUDevice device, WGPU_NULLABLE WGPUSamplerDescriptor const * descriptor);
typedef WGPUShaderModule (*WGPUProcDeviceCreateShaderModule)(WGPUDevice device, WGPUShaderModuleDescriptor const * descriptor);
typedef WGPUTexture (*WGPUProcDeviceCreateTexture)(WGPUDevice device, WGPUTextureDescriptor const * descriptor);
typedef void (*WGPUProcDeviceDestroy)(WGPUDevice device);
typedef WGPUStatus (*WGPUProcDeviceGetAdapterInfo)(WGPUDevice device, WGPUAdapterInfo * adapterInfo);
typedef void (*WGPUProcDeviceGetFeatures)(WGPUDevice device, WGPUSupportedFeatures * features);
typedef WGPUStatus (*WGPUProcDeviceGetLimits)(WGPUDevice device, WGPULimits * limits);
typedef WGPUFuture (*WGPUProcDeviceGetLostFuture)(WGPUDevice device);
typedef WGPUQueue (*WGPUProcDeviceGetQueue)(WGPUDevice device);
typedef WGPUBool (*WGPUProcDeviceHasFeature)(WGPUDevice device, WGPUFeatureName feature);
typedef WGPUFuture (*WGPUProcDevicePopErrorScope)(WGPUDevice device, WGPUPopErrorScopeCallbackInfo callbackInfo);
typedef void (*WGPUProcDevicePushErrorScope)(WGPUDevice device, WGPUErrorFilter filter);
typedef void (*WGPUProcDeviceSetLabel)(WGPUDevice device, WGPUStringView label);
typedef void (*WGPUProcDeviceAddRef)(WGPUDevice device);
typedef void (*WGPUProcDeviceRelease)(WGPUDevice device);
typedef void (*WGPUProcExternalTextureSetLabel)(WGPUExternalTexture externalTexture, WGPUStringView label);
typedef void (*WGPUProcExternalTextureAddRef)(WGPUExternalTexture externalTexture);
typedef void (*WGPUProcExternalTextureRelease)(WGPUExternalTexture externalTexture);
typedef WGPUSurface (*WGPUProcInstanceCreateSurface)(WGPUInstance instance, WGPUSurfaceDescriptor const * descriptor);
typedef void (*WGPUProcInstanceGetWGSLLanguageFeatures)(WGPUInstance instance, WGPUSupportedWGSLLanguageFeatures * features);
typedef WGPUBool (*WGPUProcInstanceHasWGSLLanguageFeature)(WGPUInstance instance, WGPUWGSLLanguageFeatureName feature);
typedef void (*WGPUProcInstanceProcessEvents)(WGPUInstance instance);
typedef WGPUFuture (*WGPUProcInstanceRequestAdapter)(WGPUInstance instance, WGPU_NULLABLE WGPURequestAdapterOptions const * options, WGPURequestAdapterCallbackInfo callbackInfo);
typedef WGPUWaitStatus (*WGPUProcInstanceWaitAny)(WGPUInstance instance, size_t futureCount, WGPU_NULLABLE WGPUFutureWaitInfo * futures, uint64_t timeoutNS);
typedef void (*WGPUProcInstanceAddRef)(WGPUInstance instance);
typedef void (*WGPUProcInstanceRelease)(WGPUInstance instance);
typedef void (*WGPUProcPipelineLayoutSetLabel)(WGPUPipelineLayout pipelineLayout, WGPUStringView label);
typedef void (*WGPUProcPipelineLayoutAddRef)(WGPUPipelineLayout pipelineLayout);
typedef void (*WGPUProcPipelineLayoutRelease)(WGPUPipelineLayout pipelineLayout);
typedef void (*WGPUProcQuerySetDestroy)(WGPUQuerySet querySet);
typedef uint32_t (*WGPUProcQuerySetGetCount)(WGPUQuerySet querySet);
typedef WGPUQueryType (*WGPUProcQuerySetGetType)(WGPUQuerySet querySet);
typedef void (*WGPUProcQuerySetSetLabel)(WGPUQuerySet querySet, WGPUStringView label);
typedef void (*WGPUProcQuerySetAddRef)(WGPUQuerySet querySet);
typedef void (*WGPUProcQuerySetRelease)(WGPUQuerySet querySet);
typedef WGPUFuture (*WGPUProcQueueOnSubmittedWorkDone)(WGPUQueue queue, WGPUQueueWorkDoneCallbackInfo callbackInfo);
typedef void (*WGPUProcQueueSetLabel)(WGPUQueue queue, WGPUStringView label);
typedef void (*WGPUProcQueueSubmit)(WGPUQueue queue, size_t commandCount, WGPUCommandBuffer const * commands);
typedef void (*WGPUProcQueueWriteBuffer)(WGPUQueue queue, WGPUBuffer buffer, uint64_t bufferOffset, void const * data, size_t size);
typedef void (*WGPUProcQueueWriteTexture)(WGPUQueue queue, WGPUTexelCopyTextureInfo const * destination, void const * data, size_t dataSize, WGPUTexelCopyBufferLayout const * dataLayout, WGPUExtent3D const * writeSize);
typedef void (*WGPUProcQueueAddRef)(WGPUQueue queue);
typedef void (*WGPUProcQueueRelease)(WGPUQueue queue);
typedef void (*WGPUProcRenderBundleSetLabel)(WGPURenderBundle renderBundle, WGPUStringView label);
typedef void (*WGPUProcRenderBundleAddRef)(WGPURenderBundle renderBundle);
typedef void (*WGPUProcRenderBundleRelease)(WGPURenderBundle renderBundle);
typedef void (*WGPUProcRenderBundleEncoderDraw)(WGPURenderBundleEncoder renderBundleEncoder, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance);
typedef void (*WGPUProcRenderBundleEncoderDrawIndexed)(WGPURenderBundleEncoder renderBundleEncoder, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t baseVertex, uint32_t firstInstance);
typedef void (*WGPUProcRenderBundleEncoderDrawIndexedIndirect)(WGPURenderBundleEncoder renderBundleEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
typedef void (*WGPUProcRenderBundleEncoderDrawIndirect)(WGPURenderBundleEncoder renderBundleEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
typedef WGPURenderBundle (*WGPUProcRenderBundleEncoderFinish)(WGPURenderBundleEncoder renderBundleEncoder, WGPU_NULLABLE WGPURenderBundleDescriptor const * descriptor);
typedef void (*WGPUProcRenderBundleEncoderInsertDebugMarker)(WGPURenderBundleEncoder renderBundleEncoder, WGPUStringView markerLabel);
typedef void (*WGPUProcRenderBundleEncoderPopDebugGroup)(WGPURenderBundleEncoder renderBundleEncoder);
typedef void (*WGPUProcRenderBundleEncoderPushDebugGroup)(WGPURenderBundleEncoder renderBundleEncoder, WGPUStringView groupLabel);
typedef void (*WGPUProcRenderBundleEncoderSetBindGroup)(WGPURenderBundleEncoder renderBundleEncoder, uint32_t groupIndex, WGPU_NULLABLE WGPUBindGroup group, size_t dynamicOffsetCount, uint32_t const * dynamicOffsets);
typedef void (*WGPUProcRenderBundleEncoderSetImmediates)(WGPURenderBundleEncoder renderBundleEncoder, uint32_t offset, uint32_t sizeBytes, void const *data);
typedef void (*WGPUProcRenderBundleEncoderSetIndexBuffer)(WGPURenderBundleEncoder renderBundleEncoder, WGPUBuffer buffer, WGPUIndexFormat format, uint64_t offset, uint64_t size);
typedef void (*WGPUProcRenderBundleEncoderSetLabel)(WGPURenderBundleEncoder renderBundleEncoder, WGPUStringView label);
typedef void (*WGPUProcRenderBundleEncoderSetPipeline)(WGPURenderBundleEncoder renderBundleEncoder, WGPURenderPipeline pipeline);
typedef void (*WGPUProcRenderBundleEncoderSetVertexBuffer)(WGPURenderBundleEncoder renderBundleEncoder, uint32_t slot, WGPU_NULLABLE WGPUBuffer buffer, uint64_t offset, uint64_t size);
typedef void (*WGPUProcRenderBundleEncoderAddRef)(WGPURenderBundleEncoder renderBundleEncoder);
typedef void (*WGPUProcRenderBundleEncoderRelease)(WGPURenderBundleEncoder renderBundleEncoder);
typedef void (*WGPUProcRenderPassEncoderBeginOcclusionQuery)(WGPURenderPassEncoder renderPassEncoder, uint32_t queryIndex);
typedef void (*WGPUProcRenderPassEncoderDraw)(WGPURenderPassEncoder renderPassEncoder, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance);
typedef void (*WGPUProcRenderPassEncoderDrawIndexed)(WGPURenderPassEncoder renderPassEncoder, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t baseVertex, uint32_t firstInstance);
typedef void (*WGPUProcRenderPassEncoderDrawIndexedIndirect)(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
typedef void (*WGPUProcRenderPassEncoderDrawIndirect)(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
typedef void (*WGPUProcRenderPassEncoderEnd)(WGPURenderPassEncoder renderPassEncoder);
typedef void (*WGPUProcRenderPassEncoderEndOcclusionQuery)(WGPURenderPassEncoder renderPassEncoder);
typedef void (*WGPUProcRenderPassEncoderExecuteBundles)(WGPURenderPassEncoder renderPassEncoder, size_t bundleCount, WGPURenderBundle const * bundles);
typedef void (*WGPUProcRenderPassEncoderInsertDebugMarker)(WGPURenderPassEncoder renderPassEncoder, WGPUStringView markerLabel);
typedef void (*WGPUProcRenderPassEncoderPopDebugGroup)(WGPURenderPassEncoder renderPassEncoder);
typedef void (*WGPUProcRenderPassEncoderPushDebugGroup)(WGPURenderPassEncoder renderPassEncoder, WGPUStringView groupLabel);
typedef void (*WGPUProcRenderPassEncoderSetBindGroup)(WGPURenderPassEncoder renderPassEncoder, uint32_t groupIndex, WGPU_NULLABLE WGPUBindGroup group, size_t dynamicOffsetCount, uint32_t const * dynamicOffsets);
typedef void (*WGPUProcRenderPassEncoderSetBlendConstant)(WGPURenderPassEncoder renderPassEncoder, WGPUColor const * color);
typedef void (*WGPUProcRenderPassEncoderSetImmediates)(WGPURenderPassEncoder renderPassEncoder, uint32_t offset, uint32_t sizeBytes, void const *data);
typedef void (*WGPUProcRenderPassEncoderSetIndexBuffer)(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, WGPUIndexFormat format, uint64_t offset, uint64_t size);
typedef void (*WGPUProcRenderPassEncoderSetLabel)(WGPURenderPassEncoder renderPassEncoder, WGPUStringView label);
typedef void (*WGPUProcRenderPassEncoderSetPipeline)(WGPURenderPassEncoder renderPassEncoder, WGPURenderPipeline pipeline);
typedef void (*WGPUProcRenderPassEncoderSetScissorRect)(WGPURenderPassEncoder renderPassEncoder, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
typedef void (*WGPUProcRenderPassEncoderSetStencilReference)(WGPURenderPassEncoder renderPassEncoder, uint32_t reference);
typedef void (*WGPUProcRenderPassEncoderSetVertexBuffer)(WGPURenderPassEncoder renderPassEncoder, uint32_t slot, WGPU_NULLABLE WGPUBuffer buffer, uint64_t offset, uint64_t size);
typedef void (*WGPUProcRenderPassEncoderSetViewport)(WGPURenderPassEncoder renderPassEncoder, float x, float y, float width, float height, float minDepth, float maxDepth);
typedef void (*WGPUProcRenderPassEncoderAddRef)(WGPURenderPassEncoder renderPassEncoder);
typedef void (*WGPUProcRenderPassEncoderRelease)(WGPURenderPassEncoder renderPassEncoder);
typedef WGPUBindGroupLayout (*WGPUProcRenderPipelineGetBindGroupLayout)(WGPURenderPipeline renderPipeline, uint32_t groupIndex);
typedef void (*WGPUProcRenderPipelineSetLabel)(WGPURenderPipeline renderPipeline, WGPUStringView label);
typedef void (*WGPUProcRenderPipelineAddRef)(WGPURenderPipeline renderPipeline);
typedef void (*WGPUProcRenderPipelineRelease)(WGPURenderPipeline renderPipeline);
typedef void (*WGPUProcSamplerSetLabel)(WGPUSampler sampler, WGPUStringView label);
typedef void (*WGPUProcSamplerAddRef)(WGPUSampler sampler);
typedef void (*WGPUProcSamplerRelease)(WGPUSampler sampler);
typedef WGPUFuture (*WGPUProcShaderModuleGetCompilationInfo)(WGPUShaderModule shaderModule, WGPUCompilationInfoCallbackInfo callbackInfo);
typedef void (*WGPUProcShaderModuleSetLabel)(WGPUShaderModule shaderModule, WGPUStringView label);
typedef void (*WGPUProcShaderModuleAddRef)(WGPUShaderModule shaderModule);
typedef void (*WGPUProcShaderModuleRelease)(WGPUShaderModule shaderModule);
typedef void (*WGPUProcSupportedFeaturesFreeMembers)(WGPUSupportedFeatures supportedFeatures);
typedef void (*WGPUProcSupportedInstanceFeaturesFreeMembers)(WGPUSupportedInstanceFeatures supportedInstanceFeatures);
typedef void (*WGPUProcSupportedWGSLLanguageFeaturesFreeMembers)(WGPUSupportedWGSLLanguageFeatures supportedWGSLLanguageFeatures);
typedef void (*WGPUProcSurfaceConfigure)(WGPUSurface surface, WGPUSurfaceConfiguration const * config);
typedef WGPUStatus (*WGPUProcSurfaceGetCapabilities)(WGPUSurface surface, WGPUAdapter adapter, WGPUSurfaceCapabilities * capabilities);
typedef void (*WGPUProcSurfaceGetCurrentTexture)(WGPUSurface surface, WGPUSurfaceTexture * surfaceTexture);
typedef WGPUStatus (*WGPUProcSurfacePresent)(WGPUSurface surface);
typedef void (*WGPUProcSurfaceSetLabel)(WGPUSurface surface, WGPUStringView label);
typedef void (*WGPUProcSurfaceUnconfigure)(WGPUSurface surface);
typedef void (*WGPUProcSurfaceAddRef)(WGPUSurface surface);
typedef void (*WGPUProcSurfaceRelease)(WGPUSurface surface);
typedef void (*WGPUProcSurfaceCapabilitiesFreeMembers)(WGPUSurfaceCapabilities surfaceCapabilities);
typedef WGPUTextureView (*WGPUProcTextureCreateView)(WGPUTexture texture, WGPU_NULLABLE WGPUTextureViewDescriptor const * descriptor);
typedef void (*WGPUProcTextureDestroy)(WGPUTexture texture);
typedef uint32_t (*WGPUProcTextureGetDepthOrArrayLayers)(WGPUTexture texture);
typedef WGPUTextureDimension (*WGPUProcTextureGetDimension)(WGPUTexture texture);
typedef WGPUTextureFormat (*WGPUProcTextureGetFormat)(WGPUTexture texture);
typedef uint32_t (*WGPUProcTextureGetHeight)(WGPUTexture texture);
typedef uint32_t (*WGPUProcTextureGetMipLevelCount)(WGPUTexture texture);
typedef uint32_t (*WGPUProcTextureGetSampleCount)(WGPUTexture texture);
typedef WGPUTextureViewDimension (*WGPUProcTextureGetTextureBindingViewDimension)(WGPUTexture texture);
typedef WGPUTextureUsage (*WGPUProcTextureGetUsage)(WGPUTexture texture);
typedef uint32_t (*WGPUProcTextureGetWidth)(WGPUTexture texture);
typedef void (*WGPUProcTextureSetLabel)(WGPUTexture texture, WGPUStringView label);
typedef void (*WGPUProcTextureAddRef)(WGPUTexture texture);
typedef void (*WGPUProcTextureRelease)(WGPUTexture texture);
typedef void (*WGPUProcTextureViewSetLabel)(WGPUTextureView textureView, WGPUStringView label);
typedef void (*WGPUProcTextureViewAddRef)(WGPUTextureView textureView);
typedef void (*WGPUProcTextureViewRelease)(WGPUTextureView textureView);
typedef void (*WGPUProcGenerateReport)(WGPUInstance instance, WGPUGlobalReport *report);
typedef size_t (*WGPUProcInstanceEnumerateAdapters)(WGPUInstance instance, WGPUInstanceEnumerateAdapterOptions const *options, WGPUAdapter *adapters);
typedef WGPUBool (*WGPUProcDevicePoll)(WGPUDevice device, WGPUBool wait, WGPUSubmissionIndex const *submissionIndex);
typedef WGPUShaderModule (*WGPUProcDeviceCreateShaderModuleSpirV)(WGPUDevice device, WGPUShaderModuleDescriptorSpirV const *descriptor);
typedef void *(*WGPUProcDeviceGetNativeMetalDevice)(WGPUDevice device);
typedef WGPUBool (*WGPUProcDeviceStartGraphicsDebuggerCapture)(WGPUDevice device);
typedef void (*WGPUProcDeviceStopGraphicsDebuggerCapture)(WGPUDevice device);
typedef void (*WGPUProcCommandEncoderClearTexture)(WGPUCommandEncoder commandEncoder, WGPUTexture texture, WGPUImageSubresourceRange const *range);
typedef WGPUSubmissionIndex (*WGPUProcQueueSubmitForIndex)(WGPUQueue queue, size_t commandCount, WGPUCommandBuffer const *commands);
typedef float (*WGPUProcQueueGetTimestampPeriod)(WGPUQueue queue);
typedef void *(*WGPUProcQueueGetNativeMetalCommandQueue)(WGPUQueue queue);
typedef void (*WGPUProcComputePassEncoderBeginPipelineStatisticsQuery)(WGPUComputePassEncoder computePassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
typedef void (*WGPUProcComputePassEncoderEndPipelineStatisticsQuery)(WGPUComputePassEncoder computePassEncoder);
typedef void (*WGPUProcComputePassEncoderWriteTimestamp)(WGPUComputePassEncoder computePassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
typedef void (*WGPUProcRenderPassEncoderBeginPipelineStatisticsQuery)(WGPURenderPassEncoder renderPassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
typedef void (*WGPUProcRenderPassEncoderEndPipelineStatisticsQuery)(WGPURenderPassEncoder renderPassEncoder);
typedef void (*WGPUProcRenderPassEncoderMultiDrawIndirect)(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, uint32_t count);
typedef void (*WGPUProcRenderPassEncoderMultiDrawIndexedIndirect)(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, uint32_t count);
typedef void (*WGPUProcRenderPassEncoderMultiDrawIndirectCount)(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, WGPUBuffer countBuffer, uint64_t countBufferOffset, uint32_t maxCount);
typedef void (*WGPUProcRenderPassEncoderMultiDrawIndexedIndirectCount)(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, WGPUBuffer countBuffer, uint64_t countBufferOffset, uint32_t maxCount);
typedef void (*WGPUProcRenderPassEncoderWriteTimestamp)(WGPURenderPassEncoder renderPassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
typedef void *(*WGPUProcTextureGetNativeMetalTexture)(WGPUTexture texture);
typedef void (*WGPUProcSetLogCallback)(WGPULogCallback callback, void *userdata);
typedef void (*WGPUProcSetLogLevel)(WGPULogLevel level);
typedef uint32_t (*WGPUProcGetVersion)(void);

typedef struct WGPUZeroComputeApi {
  WGPUProcCreateInstance createInstance;
  WGPUProcInstanceRelease instanceRelease;
  WGPUProcInstanceProcessEvents instanceProcessEvents;
  WGPUProcInstanceRequestAdapter instanceRequestAdapter;
  WGPUProcInstanceWaitAny instanceWaitAny;
  WGPUProcAdapterRequestDevice adapterRequestDevice;
  WGPUProcAdapterRelease adapterRelease;
  WGPUProcDeviceGetQueue deviceGetQueue;
  WGPUProcDeviceCreateBuffer deviceCreateBuffer;
  WGPUProcDeviceCreateShaderModule deviceCreateShaderModule;
  WGPUProcDeviceCreateBindGroupLayout deviceCreateBindGroupLayout;
  WGPUProcDeviceCreateBindGroup deviceCreateBindGroup;
  WGPUProcDeviceCreatePipelineLayout deviceCreatePipelineLayout;
  WGPUProcDeviceCreateComputePipeline deviceCreateComputePipeline;
  WGPUProcDeviceCreateCommandEncoder deviceCreateCommandEncoder;
  WGPUProcDevicePoll devicePoll;
  WGPUProcDeviceRelease deviceRelease;
  WGPUProcQueueWriteBuffer queueWriteBuffer;
  WGPUProcQueueSubmit queueSubmit;
  WGPUProcQueueRelease queueRelease;
  WGPUProcBufferMapAsync bufferMapAsync;
  WGPUProcBufferGetConstMappedRange bufferGetConstMappedRange;
  WGPUProcBufferGetMappedRange bufferGetMappedRange;
  WGPUProcBufferUnmap bufferUnmap;
  WGPUProcBufferRelease bufferRelease;
  WGPUProcBindGroupLayoutRelease bindGroupLayoutRelease;
  WGPUProcBindGroupRelease bindGroupRelease;
  WGPUProcPipelineLayoutRelease pipelineLayoutRelease;
  WGPUProcComputePipelineRelease computePipelineRelease;
  WGPUProcCommandEncoderBeginComputePass commandEncoderBeginComputePass;
  WGPUProcCommandEncoderCopyBufferToBuffer commandEncoderCopyBufferToBuffer;
  WGPUProcCommandEncoderFinish commandEncoderFinish;
  WGPUProcCommandEncoderRelease commandEncoderRelease;
  WGPUProcComputePassEncoderSetPipeline computePassEncoderSetPipeline;
  WGPUProcComputePassEncoderSetBindGroup computePassEncoderSetBindGroup;
  WGPUProcComputePassEncoderDispatchWorkgroups computePassEncoderDispatchWorkgroups;
  WGPUProcComputePassEncoderEnd computePassEncoderEnd;
  WGPUProcComputePassEncoderRelease computePassEncoderRelease;
  WGPUProcCommandBufferRelease commandBufferRelease;
  WGPUProcShaderModuleRelease shaderModuleRelease;
  WGPUProcGetVersion getVersion;
} WGPUZeroComputeApi;

typedef struct WGPUZeroRenderApi {
  WGPUProcCreateInstance createInstance;
  WGPUProcInstanceRelease instanceRelease;
  WGPUProcInstanceProcessEvents instanceProcessEvents;
  WGPUProcInstanceRequestAdapter instanceRequestAdapter;
  WGPUProcAdapterRequestDevice adapterRequestDevice;
  WGPUProcAdapterRelease adapterRelease;
  WGPUProcDeviceGetQueue deviceGetQueue;
  WGPUProcDeviceCreateBuffer deviceCreateBuffer;
  WGPUProcDeviceCreateTexture deviceCreateTexture;
  WGPUProcTextureCreateView textureCreateView;
  WGPUProcDeviceCreateShaderModule deviceCreateShaderModule;
  WGPUProcDeviceCreatePipelineLayout deviceCreatePipelineLayout;
  WGPUProcDeviceCreateRenderPipeline deviceCreateRenderPipeline;
  WGPUProcDeviceCreateCommandEncoder deviceCreateCommandEncoder;
  WGPUProcDevicePoll devicePoll;
  WGPUProcDeviceRelease deviceRelease;
  WGPUProcQueueSubmit queueSubmit;
  WGPUProcQueueRelease queueRelease;
  WGPUProcBufferMapAsync bufferMapAsync;
  WGPUProcBufferGetConstMappedRange bufferGetConstMappedRange;
  WGPUProcBufferUnmap bufferUnmap;
  WGPUProcBufferRelease bufferRelease;
  WGPUProcPipelineLayoutRelease pipelineLayoutRelease;
  WGPUProcRenderPipelineRelease renderPipelineRelease;
  WGPUProcTextureRelease textureRelease;
  WGPUProcTextureViewRelease textureViewRelease;
  WGPUProcCommandEncoderBeginRenderPass commandEncoderBeginRenderPass;
  WGPUProcCommandEncoderCopyTextureToBuffer commandEncoderCopyTextureToBuffer;
  WGPUProcCommandEncoderFinish commandEncoderFinish;
  WGPUProcCommandEncoderRelease commandEncoderRelease;
  WGPUProcRenderPassEncoderSetPipeline renderPassEncoderSetPipeline;
  WGPUProcRenderPassEncoderDraw renderPassEncoderDraw;
  WGPUProcRenderPassEncoderEnd renderPassEncoderEnd;
  WGPUProcRenderPassEncoderRelease renderPassEncoderRelease;
  WGPUProcCommandBufferRelease commandBufferRelease;
  WGPUProcShaderModuleRelease shaderModuleRelease;
  WGPUProcGetVersion getVersion;
} WGPUZeroRenderApi;

WGPUInstance wgpuCreateInstance(WGPUInstanceDescriptor const *descriptor);
void wgpuGenerateReport(WGPUInstance instance, WGPUGlobalReport *report);
void wgpuGetInstanceFeatures(WGPUSupportedInstanceFeatures *features);
WGPUStatus wgpuGetInstanceLimits(WGPUInstanceLimits *limits);
WGPUBool wgpuHasInstanceFeature(WGPUInstanceFeatureName feature);
WGPUProc wgpuGetProcAddress(WGPUStringView procName);
size_t wgpuInstanceEnumerateAdapters(WGPUInstance instance, WGPUInstanceEnumerateAdapterOptions const *options, WGPUAdapter *adapters);
void wgpuInstanceRelease(WGPUInstance instance);
void wgpuInstanceProcessEvents(WGPUInstance instance);
void wgpuInstanceGetWGSLLanguageFeatures(WGPUInstance instance, WGPUSupportedWGSLLanguageFeatures *features);
WGPUBool wgpuInstanceHasWGSLLanguageFeature(WGPUInstance instance, WGPUWGSLLanguageFeatureName feature);
WGPUFuture wgpuInstanceRequestAdapter(WGPUInstance instance, WGPURequestAdapterOptions const *options, WGPURequestAdapterCallbackInfo callbackInfo);
WGPUWaitStatus wgpuInstanceWaitAny(WGPUInstance instance, size_t futureCount, WGPUFutureWaitInfo *futures, uint64_t timeoutNS);
WGPUSurface wgpuInstanceCreateSurface(WGPUInstance instance, WGPUSurfaceDescriptor const *descriptor);
void wgpuAdapterGetFeatures(WGPUAdapter adapter, WGPUSupportedFeatures *features);
WGPUStatus wgpuAdapterGetInfo(WGPUAdapter adapter, WGPUAdapterInfo *info);
WGPUStatus wgpuAdapterGetLimits(WGPUAdapter adapter, WGPULimits *limits);
WGPUBool wgpuAdapterHasFeature(WGPUAdapter adapter, WGPUFeatureName feature);
WGPUFuture wgpuAdapterRequestDevice(WGPUAdapter adapter, WGPUDeviceDescriptor const *descriptor, WGPURequestDeviceCallbackInfo callbackInfo);
void wgpuAdapterInfoFreeMembers(WGPUAdapterInfo adapterInfo);
void wgpuAdapterRelease(WGPUAdapter adapter);
void wgpuSupportedInstanceFeaturesFreeMembers(WGPUSupportedInstanceFeatures supportedInstanceFeatures);
void wgpuSupportedWGSLLanguageFeaturesFreeMembers(WGPUSupportedWGSLLanguageFeatures supportedWGSLLanguageFeatures);
void wgpuSupportedFeaturesFreeMembers(WGPUSupportedFeatures supportedFeatures);
void wgpuDeviceRelease(WGPUDevice device);
void wgpuDeviceDestroy(WGPUDevice device);
WGPUStatus wgpuDeviceGetAdapterInfo(WGPUDevice device, WGPUAdapterInfo *adapterInfo);
void wgpuDeviceGetFeatures(WGPUDevice device, WGPUSupportedFeatures *features);
WGPUStatus wgpuDeviceGetLimits(WGPUDevice device, WGPULimits *limits);
WGPUFuture wgpuDeviceGetLostFuture(WGPUDevice device);
WGPUQueue wgpuDeviceGetQueue(WGPUDevice device);
WGPUBool wgpuDevicePoll(WGPUDevice device, WGPUBool wait, WGPUSubmissionIndex const *submissionIndex);
WGPUBool wgpuDeviceHasFeature(WGPUDevice device, WGPUFeatureName feature);
WGPUBindGroup wgpuDeviceCreateBindGroup(WGPUDevice device, WGPUBindGroupDescriptor const *descriptor);
WGPUBindGroupLayout wgpuDeviceCreateBindGroupLayout(WGPUDevice device, WGPUBindGroupLayoutDescriptor const *descriptor);
WGPUBuffer wgpuDeviceCreateBuffer(WGPUDevice device, WGPUBufferDescriptor const *descriptor);
WGPUComputePipeline wgpuDeviceCreateComputePipeline(WGPUDevice device, WGPUComputePipelineDescriptor const *descriptor);
WGPUFuture wgpuDeviceCreateComputePipelineAsync(WGPUDevice device, WGPUComputePipelineDescriptor const *descriptor, WGPUCreateComputePipelineAsyncCallbackInfo callbackInfo);
void *wgpuDeviceGetNativeMetalDevice(WGPUDevice device);
WGPUPipelineLayout wgpuDeviceCreatePipelineLayout(WGPUDevice device, WGPUPipelineLayoutDescriptor const *descriptor);
WGPUQuerySet wgpuDeviceCreateQuerySet(WGPUDevice device, WGPUQuerySetDescriptor const *descriptor);
WGPUSampler wgpuDeviceCreateSampler(WGPUDevice device, WGPUSamplerDescriptor const *descriptor);
WGPUTexture wgpuDeviceCreateTexture(WGPUDevice device, WGPUTextureDescriptor const *descriptor);
WGPUShaderModule wgpuDeviceCreateShaderModule(WGPUDevice device, WGPUShaderModuleDescriptor const *descriptor);
WGPUShaderModule wgpuDeviceCreateShaderModuleSpirV(WGPUDevice device, WGPUShaderModuleDescriptorSpirV const *descriptor);
WGPURenderPipeline wgpuDeviceCreateRenderPipeline(WGPUDevice device, WGPURenderPipelineDescriptor const *descriptor);
WGPUFuture wgpuDeviceCreateRenderPipelineAsync(WGPUDevice device, WGPURenderPipelineDescriptor const *descriptor, WGPUCreateRenderPipelineAsyncCallbackInfo callbackInfo);
WGPURenderBundleEncoder wgpuDeviceCreateRenderBundleEncoder(WGPUDevice device, WGPURenderBundleEncoderDescriptor const *descriptor);
WGPUCommandEncoder wgpuDeviceCreateCommandEncoder(WGPUDevice device, WGPUCommandEncoderDescriptor const *descriptor);
WGPUFuture wgpuDevicePopErrorScope(WGPUDevice device, WGPUPopErrorScopeCallbackInfo callbackInfo);
void wgpuDevicePushErrorScope(WGPUDevice device, WGPUErrorFilter filter);
WGPUBool wgpuDeviceStartGraphicsDebuggerCapture(WGPUDevice device);
void wgpuDeviceStopGraphicsDebuggerCapture(WGPUDevice device);
void wgpuExternalTextureSetLabel(WGPUExternalTexture externalTexture, WGPUStringView label);
void wgpuExternalTextureRelease(WGPUExternalTexture externalTexture);
WGPUComputePassEncoder wgpuCommandEncoderBeginComputePass(WGPUCommandEncoder commandEncoder, WGPUComputePassDescriptor const *descriptor);
WGPURenderPassEncoder wgpuCommandEncoderBeginRenderPass(WGPUCommandEncoder commandEncoder, WGPURenderPassDescriptor const *descriptor);
void wgpuCommandEncoderClearBuffer(WGPUCommandEncoder commandEncoder, WGPUBuffer buffer, uint64_t offset, uint64_t size);
void wgpuCommandEncoderClearTexture(WGPUCommandEncoder commandEncoder, WGPUTexture texture, WGPUImageSubresourceRange const *range);
void wgpuCommandEncoderCopyBufferToBuffer(WGPUCommandEncoder commandEncoder, WGPUBuffer source, uint64_t sourceOffset, WGPUBuffer destination, uint64_t destinationOffset, uint64_t size);
void wgpuCommandEncoderCopyBufferToTexture(WGPUCommandEncoder commandEncoder, WGPUTexelCopyBufferInfo const *source, WGPUTexelCopyTextureInfo const *destination, WGPUExtent3D const *copySize);
void wgpuCommandEncoderCopyTextureToBuffer(WGPUCommandEncoder commandEncoder, WGPUTexelCopyTextureInfo const *source, WGPUTexelCopyBufferInfo const *destination, WGPUExtent3D const *copySize);
void wgpuCommandEncoderCopyTextureToTexture(WGPUCommandEncoder commandEncoder, WGPUTexelCopyTextureInfo const *source, WGPUTexelCopyTextureInfo const *destination, WGPUExtent3D const *copySize);
void wgpuCommandEncoderResolveQuerySet(WGPUCommandEncoder commandEncoder, WGPUQuerySet querySet, uint32_t firstQuery, uint32_t queryCount, WGPUBuffer destination, uint64_t destinationOffset);
WGPUCommandBuffer wgpuCommandEncoderFinish(WGPUCommandEncoder commandEncoder, WGPUCommandBufferDescriptor const *descriptor);
void wgpuCommandEncoderInsertDebugMarker(WGPUCommandEncoder commandEncoder, WGPUStringView markerLabel);
void wgpuCommandEncoderPopDebugGroup(WGPUCommandEncoder commandEncoder);
void wgpuCommandEncoderPushDebugGroup(WGPUCommandEncoder commandEncoder, WGPUStringView groupLabel);
void wgpuCommandEncoderWriteTimestamp(WGPUCommandEncoder commandEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuQueueSubmit(WGPUQueue queue, size_t commandCount, WGPUCommandBuffer const *commands);
WGPUSubmissionIndex wgpuQueueSubmitForIndex(WGPUQueue queue, size_t commandCount, WGPUCommandBuffer const *commands);
float wgpuQueueGetTimestampPeriod(WGPUQueue queue);
void *wgpuQueueGetNativeMetalCommandQueue(WGPUQueue queue);
WGPUFuture wgpuQueueOnSubmittedWorkDone(WGPUQueue queue, WGPUQueueWorkDoneCallbackInfo callbackInfo);
void wgpuQueueWriteBuffer(WGPUQueue queue, WGPUBuffer buffer, uint64_t bufferOffset, void const *data, size_t size);
void wgpuQueueWriteTexture(WGPUQueue queue, WGPUTexelCopyTextureInfo const *destination, void const *data, size_t dataSize, WGPUTexelCopyBufferLayout const *dataLayout, WGPUExtent3D const *writeSize);
void const *wgpuBufferGetConstMappedRange(WGPUBuffer buffer, size_t offset, size_t size);
void *wgpuBufferGetMappedRange(WGPUBuffer buffer, size_t offset, size_t size);
WGPUFuture wgpuBufferMapAsync(WGPUBuffer buffer, WGPUMapMode mode, size_t offset, size_t size, WGPUBufferMapCallbackInfo callbackInfo);
void wgpuBufferUnmap(WGPUBuffer buffer);
WGPUBufferMapState wgpuBufferGetMapState(WGPUBuffer buffer);
uint64_t wgpuBufferGetSize(WGPUBuffer buffer);
WGPUBufferUsage wgpuBufferGetUsage(WGPUBuffer buffer);
WGPUStatus wgpuBufferReadMappedRange(WGPUBuffer buffer, size_t offset, void *data, size_t size);
WGPUStatus wgpuBufferWriteMappedRange(WGPUBuffer buffer, size_t offset, void const *data, size_t size);
void wgpuBufferSetLabel(WGPUBuffer buffer, WGPUStringView label);
void wgpuBindGroupSetLabel(WGPUBindGroup bindGroup, WGPUStringView label);
void wgpuBindGroupLayoutSetLabel(WGPUBindGroupLayout bindGroupLayout, WGPUStringView label);
void wgpuCommandBufferSetLabel(WGPUCommandBuffer commandBuffer, WGPUStringView label);
void wgpuCommandEncoderSetLabel(WGPUCommandEncoder commandEncoder, WGPUStringView label);
void wgpuComputePassEncoderDispatchWorkgroups(WGPUComputePassEncoder computePassEncoder, uint32_t workgroupCountX, uint32_t workgroupCountY, uint32_t workgroupCountZ);
void wgpuComputePassEncoderDispatchWorkgroupsIndirect(WGPUComputePassEncoder computePassEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
void wgpuComputePassEncoderEnd(WGPUComputePassEncoder computePassEncoder);
void wgpuComputePassEncoderInsertDebugMarker(WGPUComputePassEncoder computePassEncoder, WGPUStringView markerLabel);
void wgpuComputePassEncoderPopDebugGroup(WGPUComputePassEncoder computePassEncoder);
void wgpuComputePassEncoderPushDebugGroup(WGPUComputePassEncoder computePassEncoder, WGPUStringView groupLabel);
void wgpuComputePassEncoderSetBindGroup(WGPUComputePassEncoder computePassEncoder, uint32_t groupIndex, WGPUBindGroup group, size_t dynamicOffsetCount, uint32_t const *dynamicOffsets);
void wgpuComputePassEncoderBeginPipelineStatisticsQuery(WGPUComputePassEncoder computePassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuComputePassEncoderEndPipelineStatisticsQuery(WGPUComputePassEncoder computePassEncoder);
void wgpuComputePassEncoderWriteTimestamp(WGPUComputePassEncoder computePassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuComputePassEncoderSetImmediates(WGPUComputePassEncoder computePassEncoder, uint32_t offset, uint32_t sizeBytes, void const *data);
void wgpuComputePassEncoderSetLabel(WGPUComputePassEncoder computePassEncoder, WGPUStringView label);
void wgpuComputePassEncoderSetPipeline(WGPUComputePassEncoder computePassEncoder, WGPUComputePipeline pipeline);
WGPUBindGroupLayout wgpuComputePipelineGetBindGroupLayout(WGPUComputePipeline computePipeline, uint32_t groupIndex);
void wgpuComputePipelineSetLabel(WGPUComputePipeline computePipeline, WGPUStringView label);
void wgpuDeviceSetLabel(WGPUDevice device, WGPUStringView label);
void wgpuPipelineLayoutSetLabel(WGPUPipelineLayout pipelineLayout, WGPUStringView label);
void wgpuQuerySetDestroy(WGPUQuerySet querySet);
uint32_t wgpuQuerySetGetCount(WGPUQuerySet querySet);
WGPUQueryType wgpuQuerySetGetType(WGPUQuerySet querySet);
void wgpuQuerySetSetLabel(WGPUQuerySet querySet, WGPUStringView label);
void wgpuQuerySetRelease(WGPUQuerySet querySet);
void wgpuQueueSetLabel(WGPUQueue queue, WGPUStringView label);
void wgpuQueueRelease(WGPUQueue queue);
void wgpuRenderBundleSetLabel(WGPURenderBundle renderBundle, WGPUStringView label);
void wgpuRenderBundleRelease(WGPURenderBundle renderBundle);
void wgpuRenderBundleEncoderDraw(WGPURenderBundleEncoder renderBundleEncoder, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance);
void wgpuRenderBundleEncoderDrawIndexed(WGPURenderBundleEncoder renderBundleEncoder, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t baseVertex, uint32_t firstInstance);
void wgpuRenderBundleEncoderDrawIndexedIndirect(WGPURenderBundleEncoder renderBundleEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
void wgpuRenderBundleEncoderDrawIndirect(WGPURenderBundleEncoder renderBundleEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
WGPURenderBundle wgpuRenderBundleEncoderFinish(WGPURenderBundleEncoder renderBundleEncoder, WGPURenderBundleDescriptor const *descriptor);
void wgpuRenderBundleEncoderInsertDebugMarker(WGPURenderBundleEncoder renderBundleEncoder, WGPUStringView markerLabel);
void wgpuRenderBundleEncoderPopDebugGroup(WGPURenderBundleEncoder renderBundleEncoder);
void wgpuRenderBundleEncoderPushDebugGroup(WGPURenderBundleEncoder renderBundleEncoder, WGPUStringView groupLabel);
void wgpuRenderBundleEncoderSetBindGroup(WGPURenderBundleEncoder renderBundleEncoder, uint32_t groupIndex, WGPUBindGroup group, size_t dynamicOffsetCount, uint32_t const *dynamicOffsets);
void wgpuRenderBundleEncoderSetImmediates(WGPURenderBundleEncoder renderBundleEncoder, uint32_t offset, uint32_t sizeBytes, void const *data);
void wgpuRenderBundleEncoderSetIndexBuffer(WGPURenderBundleEncoder renderBundleEncoder, WGPUBuffer buffer, WGPUIndexFormat format, uint64_t offset, uint64_t size);
void wgpuRenderBundleEncoderSetLabel(WGPURenderBundleEncoder renderBundleEncoder, WGPUStringView label);
void wgpuRenderBundleEncoderSetPipeline(WGPURenderBundleEncoder renderBundleEncoder, WGPURenderPipeline pipeline);
void wgpuRenderBundleEncoderSetVertexBuffer(WGPURenderBundleEncoder renderBundleEncoder, uint32_t slot, WGPUBuffer buffer, uint64_t offset, uint64_t size);
void wgpuRenderBundleEncoderRelease(WGPURenderBundleEncoder renderBundleEncoder);
void wgpuRenderPassEncoderBeginOcclusionQuery(WGPURenderPassEncoder renderPassEncoder, uint32_t queryIndex);
void wgpuRenderPassEncoderBeginPipelineStatisticsQuery(WGPURenderPassEncoder renderPassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuRenderPassEncoderExecuteBundles(WGPURenderPassEncoder renderPassEncoder, size_t bundleCount, WGPURenderBundle const *bundles);
void wgpuRenderPassEncoderInsertDebugMarker(WGPURenderPassEncoder renderPassEncoder, WGPUStringView markerLabel);
void wgpuRenderPassEncoderPopDebugGroup(WGPURenderPassEncoder renderPassEncoder);
void wgpuRenderPassEncoderPushDebugGroup(WGPURenderPassEncoder renderPassEncoder, WGPUStringView groupLabel);
void wgpuRenderPassEncoderEndOcclusionQuery(WGPURenderPassEncoder renderPassEncoder);
void wgpuRenderPassEncoderEndPipelineStatisticsQuery(WGPURenderPassEncoder renderPassEncoder);
void wgpuRenderPassEncoderSetBindGroup(WGPURenderPassEncoder renderPassEncoder, uint32_t groupIndex, WGPUBindGroup group, size_t dynamicOffsetCount, uint32_t const *dynamicOffsets);
void wgpuRenderPassEncoderSetBlendConstant(WGPURenderPassEncoder renderPassEncoder, WGPUColor const *color);
void wgpuRenderPassEncoderSetIndexBuffer(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, WGPUIndexFormat format, uint64_t offset, uint64_t size);
void wgpuRenderPassEncoderSetImmediates(WGPURenderPassEncoder renderPassEncoder, uint32_t offset, uint32_t sizeBytes, void const *data);
void wgpuRenderPassEncoderSetLabel(WGPURenderPassEncoder renderPassEncoder, WGPUStringView label);
void wgpuRenderPassEncoderSetPipeline(WGPURenderPassEncoder renderPassEncoder, WGPURenderPipeline pipeline);
void wgpuRenderPassEncoderSetScissorRect(WGPURenderPassEncoder renderPassEncoder, uint32_t x, uint32_t y, uint32_t width, uint32_t height);
void wgpuRenderPassEncoderSetStencilReference(WGPURenderPassEncoder renderPassEncoder, uint32_t reference);
void wgpuRenderPassEncoderSetVertexBuffer(WGPURenderPassEncoder renderPassEncoder, uint32_t slot, WGPUBuffer buffer, uint64_t offset, uint64_t size);
void wgpuRenderPassEncoderSetViewport(WGPURenderPassEncoder renderPassEncoder, float x, float y, float width, float height, float minDepth, float maxDepth);
void wgpuRenderPassEncoderDraw(WGPURenderPassEncoder renderPassEncoder, uint32_t vertexCount, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance);
void wgpuRenderPassEncoderDrawIndexed(WGPURenderPassEncoder renderPassEncoder, uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t baseVertex, uint32_t firstInstance);
void wgpuRenderPassEncoderDrawIndirect(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
void wgpuRenderPassEncoderDrawIndexedIndirect(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer indirectBuffer, uint64_t indirectOffset);
void wgpuRenderPassEncoderMultiDrawIndirect(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, uint32_t count);
void wgpuRenderPassEncoderMultiDrawIndexedIndirect(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, uint32_t count);
void wgpuRenderPassEncoderMultiDrawIndirectCount(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, WGPUBuffer countBuffer, uint64_t countBufferOffset, uint32_t maxCount);
void wgpuRenderPassEncoderMultiDrawIndexedIndirectCount(WGPURenderPassEncoder renderPassEncoder, WGPUBuffer buffer, uint64_t offset, WGPUBuffer countBuffer, uint64_t countBufferOffset, uint32_t maxCount);
void wgpuRenderPassEncoderWriteTimestamp(WGPURenderPassEncoder renderPassEncoder, WGPUQuerySet querySet, uint32_t queryIndex);
void wgpuRenderPassEncoderEnd(WGPURenderPassEncoder renderPassEncoder);
WGPUBindGroupLayout wgpuRenderPipelineGetBindGroupLayout(WGPURenderPipeline renderPipeline, uint32_t groupIndex);
void wgpuRenderPipelineSetLabel(WGPURenderPipeline renderPipeline, WGPUStringView label);
void wgpuSamplerSetLabel(WGPUSampler sampler, WGPUStringView label);
WGPUFuture wgpuShaderModuleGetCompilationInfo(WGPUShaderModule shaderModule, WGPUCompilationInfoCallbackInfo callbackInfo);
void wgpuShaderModuleSetLabel(WGPUShaderModule shaderModule, WGPUStringView label);
void wgpuSurfaceConfigure(WGPUSurface surface, WGPUSurfaceConfiguration const *config);
WGPUStatus wgpuSurfaceGetCapabilities(WGPUSurface surface, WGPUAdapter adapter, WGPUSurfaceCapabilities *capabilities);
void wgpuSurfaceGetCurrentTexture(WGPUSurface surface, WGPUSurfaceTexture *surfaceTexture);
WGPUStatus wgpuSurfacePresent(WGPUSurface surface);
void wgpuSurfaceSetLabel(WGPUSurface surface, WGPUStringView label);
void wgpuSurfaceUnconfigure(WGPUSurface surface);
void wgpuSurfaceRelease(WGPUSurface surface);
void wgpuSurfaceCapabilitiesFreeMembers(WGPUSurfaceCapabilities surfaceCapabilities);
WGPUTextureView wgpuTextureCreateView(WGPUTexture texture, WGPUTextureViewDescriptor const *descriptor);
uint32_t wgpuTextureGetDepthOrArrayLayers(WGPUTexture texture);
WGPUTextureDimension wgpuTextureGetDimension(WGPUTexture texture);
WGPUTextureFormat wgpuTextureGetFormat(WGPUTexture texture);
uint32_t wgpuTextureGetHeight(WGPUTexture texture);
uint32_t wgpuTextureGetMipLevelCount(WGPUTexture texture);
void *wgpuTextureGetNativeMetalTexture(WGPUTexture texture);
uint32_t wgpuTextureGetSampleCount(WGPUTexture texture);
WGPUTextureViewDimension wgpuTextureGetTextureBindingViewDimension(WGPUTexture texture);
WGPUTextureUsage wgpuTextureGetUsage(WGPUTexture texture);
uint32_t wgpuTextureGetWidth(WGPUTexture texture);
void wgpuTextureSetLabel(WGPUTexture texture, WGPUStringView label);
void wgpuTextureViewSetLabel(WGPUTextureView textureView, WGPUStringView label);
void wgpuBindGroupRelease(WGPUBindGroup bindGroup);
void wgpuBindGroupLayoutRelease(WGPUBindGroupLayout bindGroupLayout);
void wgpuBufferDestroy(WGPUBuffer buffer);
void wgpuBufferRelease(WGPUBuffer buffer);
void wgpuComputePassEncoderRelease(WGPUComputePassEncoder computePassEncoder);
void wgpuComputePipelineRelease(WGPUComputePipeline computePipeline);
void wgpuCommandBufferRelease(WGPUCommandBuffer commandBuffer);
void wgpuCommandEncoderRelease(WGPUCommandEncoder commandEncoder);
void wgpuPipelineLayoutRelease(WGPUPipelineLayout pipelineLayout);
void wgpuRenderPassEncoderRelease(WGPURenderPassEncoder renderPassEncoder);
void wgpuRenderPipelineRelease(WGPURenderPipeline renderPipeline);
void wgpuSamplerRelease(WGPUSampler sampler);
void wgpuShaderModuleRelease(WGPUShaderModule shaderModule);
void wgpuTextureDestroy(WGPUTexture texture);
void wgpuTextureRelease(WGPUTexture texture);
void wgpuTextureViewRelease(WGPUTextureView textureView);
void wgpuSetLogCallback(WGPULogCallback callback, void *userdata);
void wgpuSetLogLevel(WGPULogLevel level);
uint32_t wgpuGetVersion(void);
void wgpuAdapterAddRef(WGPUAdapter adapter);
void wgpuBindGroupAddRef(WGPUBindGroup bindGroup);
void wgpuBindGroupLayoutAddRef(WGPUBindGroupLayout bindGroupLayout);
void wgpuBufferAddRef(WGPUBuffer buffer);
void wgpuCommandBufferAddRef(WGPUCommandBuffer commandBuffer);
void wgpuCommandEncoderAddRef(WGPUCommandEncoder commandEncoder);
void wgpuComputePassEncoderAddRef(WGPUComputePassEncoder computePassEncoder);
void wgpuComputePipelineAddRef(WGPUComputePipeline computePipeline);
void wgpuDeviceAddRef(WGPUDevice device);
void wgpuExternalTextureAddRef(WGPUExternalTexture externalTexture);
void wgpuInstanceAddRef(WGPUInstance instance);
void wgpuPipelineLayoutAddRef(WGPUPipelineLayout pipelineLayout);
void wgpuQuerySetAddRef(WGPUQuerySet querySet);
void wgpuQueueAddRef(WGPUQueue queue);
void wgpuRenderBundleAddRef(WGPURenderBundle renderBundle);
void wgpuRenderBundleEncoderAddRef(WGPURenderBundleEncoder renderBundleEncoder);
void wgpuRenderPassEncoderAddRef(WGPURenderPassEncoder renderPassEncoder);
void wgpuRenderPipelineAddRef(WGPURenderPipeline renderPipeline);
void wgpuSamplerAddRef(WGPUSampler sampler);
void wgpuShaderModuleAddRef(WGPUShaderModule shaderModule);
void wgpuSurfaceAddRef(WGPUSurface surface);
void wgpuTextureAddRef(WGPUTexture texture);
void wgpuTextureViewAddRef(WGPUTextureView textureView);

#ifdef __cplusplus
}
#endif

#endif
