#ifndef WGPU_ZERO_H
#define WGPU_ZERO_H

#include <stddef.h>
#include <stdint.h>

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

typedef uint64_t WGPUFlags;
typedef uint32_t WGPUBool;

typedef struct WGPUAdapterImpl* WGPUAdapter;
typedef struct WGPUBindGroupImpl* WGPUBindGroup;
typedef struct WGPUBindGroupLayoutImpl* WGPUBindGroupLayout;
typedef struct WGPUBufferImpl* WGPUBuffer;
typedef struct WGPUCommandBufferImpl* WGPUCommandBuffer;
typedef struct WGPUCommandEncoderImpl* WGPUCommandEncoder;
typedef struct WGPUComputePassEncoderImpl* WGPUComputePassEncoder;
typedef struct WGPUComputePipelineImpl* WGPUComputePipeline;
typedef struct WGPUDeviceImpl* WGPUDevice;
typedef struct WGPUInstanceImpl* WGPUInstance;
typedef struct WGPUPipelineLayoutImpl* WGPUPipelineLayout;
typedef struct WGPUQueueImpl* WGPUQueue;
typedef struct WGPURenderPassEncoderImpl* WGPURenderPassEncoder;
typedef struct WGPURenderPipelineImpl* WGPURenderPipeline;
typedef struct WGPUSamplerImpl* WGPUSampler;
typedef struct WGPUShaderModuleImpl* WGPUShaderModule;
typedef struct WGPUSurfaceImpl* WGPUSurface;
typedef struct WGPUTextureImpl* WGPUTexture;
typedef struct WGPUTextureViewImpl* WGPUTextureView;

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

typedef enum WGPUTextureFormat {
  WGPUTextureFormat_Undefined = 0,
  WGPUTextureFormat_R8Unorm = 1,
  WGPUTextureFormat_R8Snorm = 2,
  WGPUTextureFormat_R8Uint = 3,
  WGPUTextureFormat_R8Sint = 4,
  WGPUTextureFormat_R16Uint = 5,
  WGPUTextureFormat_R16Sint = 6,
  WGPUTextureFormat_R16Float = 7,
  WGPUTextureFormat_RG8Unorm = 8,
  WGPUTextureFormat_RG8Snorm = 9,
  WGPUTextureFormat_RG8Uint = 10,
  WGPUTextureFormat_RG8Sint = 11,
  WGPUTextureFormat_R32Float = 12,
  WGPUTextureFormat_R32Uint = 13,
  WGPUTextureFormat_R32Sint = 14,
  WGPUTextureFormat_RG16Uint = 15,
  WGPUTextureFormat_RG16Sint = 16,
  WGPUTextureFormat_RG16Float = 17,
  WGPUTextureFormat_RGBA8Unorm = 18,
  WGPUTextureFormat_RGBA8UnormSrgb = 19,
  WGPUTextureFormat_RGBA8Snorm = 20,
  WGPUTextureFormat_RGBA8Uint = 21,
  WGPUTextureFormat_RGBA8Sint = 22,
  WGPUTextureFormat_BGRA8Unorm = 23,
  WGPUTextureFormat_BGRA8UnormSrgb = 24,
  WGPUTextureFormat_RGB10A2Uint = 25,
  WGPUTextureFormat_RGB10A2Unorm = 26,
  WGPUTextureFormat_RG11B10Ufloat = 27,
  WGPUTextureFormat_RGB9E5Ufloat = 28,
  WGPUTextureFormat_RG32Float = 29,
  WGPUTextureFormat_RG32Uint = 30,
  WGPUTextureFormat_RG32Sint = 31,
  WGPUTextureFormat_RGBA16Uint = 32,
  WGPUTextureFormat_RGBA16Sint = 33,
  WGPUTextureFormat_RGBA16Float = 34,
  WGPUTextureFormat_RGBA32Float = 35,
  WGPUTextureFormat_RGBA32Uint = 36,
  WGPUTextureFormat_RGBA32Sint = 37,
  WGPUTextureFormat_Depth16Unorm = 38,
  WGPUTextureFormat_Depth24Plus = 39,
  WGPUTextureFormat_Depth24PlusStencil8 = 40,
  WGPUTextureFormat_Depth32Float = 41
} WGPUTextureFormat;

typedef enum WGPUInstanceBackend {
  WGPUInstanceBackend_All = 0,
  WGPUInstanceBackend_Vulkan = 1,
  WGPUInstanceBackend_GL = 2,
  WGPUInstanceBackend_Metal = 4,
  WGPUInstanceBackend_DX12 = 8,
  WGPUInstanceBackend_BrowserWebGPU = 32,
  WGPUInstanceBackend_Primary = 45,
  WGPUInstanceBackend_Secondary = 2
} WGPUInstanceBackend;

typedef enum WGPUInstanceFlag {
  WGPUInstanceFlag_Empty = 0,
  WGPUInstanceFlag_Debug = 1,
  WGPUInstanceFlag_Validation = 2,
  WGPUInstanceFlag_DiscardHalLabels = 4,
  WGPUInstanceFlag_AllowUnderlyingNoncompliantAdapter = 8,
  WGPUInstanceFlag_GPUBasedValidation = 16,
  WGPUInstanceFlag_ValidationIndirectCall = 32,
  WGPUInstanceFlag_AutomaticTimestampNormalization = 64,
  WGPUInstanceFlag_Default = 16777216,
  WGPUInstanceFlag_Debugging = 33554432,
  WGPUInstanceFlag_AdvancedDebugging = 67108864,
  WGPUInstanceFlag_WithEnv = 134217728
} WGPUInstanceFlag;

typedef struct WGPUStringView {
  char const *data;
  size_t length;
} WGPUStringView;

typedef struct WGPUChainedStruct {
  struct WGPUChainedStruct const *next;
  uint32_t sType;
} WGPUChainedStruct;

typedef struct WGPUInstanceDescriptor {
  WGPUChainedStruct const *nextInChain;
} WGPUInstanceDescriptor;

typedef struct WGPURequestAdapterOptions {
  WGPUChainedStruct const *nextInChain;
  WGPUSurface compatibleSurface;
  WGPUPowerPreference powerPreference;
  WGPUBool forceFallbackAdapter;
} WGPURequestAdapterOptions;

typedef struct WGPUBufferDescriptor {
  WGPUChainedStruct const *nextInChain;
  WGPUStringView label;
  WGPUFlags usage;
  uint64_t size;
  WGPUBool mappedAtCreation;
} WGPUBufferDescriptor;

typedef struct WGPUInstanceExtras {
  WGPUChainedStruct chain;
  WGPUFlags backends;
  WGPUFlags flags;
} WGPUInstanceExtras;

WGPUInstance wgpuCreateInstance(WGPUInstanceDescriptor const *descriptor);
void wgpuInstanceRelease(WGPUInstance instance);
void wgpuAdapterRelease(WGPUAdapter adapter);
void wgpuDeviceRelease(WGPUDevice device);
WGPUQueue wgpuDeviceGetQueue(WGPUDevice device);
WGPUBuffer wgpuDeviceCreateBuffer(WGPUDevice device, WGPUBufferDescriptor const *descriptor);
void wgpuBufferDestroy(WGPUBuffer buffer);
void wgpuBufferRelease(WGPUBuffer buffer);
void wgpuSetLogLevel(WGPULogLevel level);
uint32_t wgpuGetVersion(void);

#ifdef __cplusplus
}
#endif

#endif
