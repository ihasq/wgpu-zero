#include "wgpu_zero_shim.h"

#include <stddef.h>
#include <stdio.h>

#define STATIC_ASSERT(name, condition) _Static_assert(condition, name)

STATIC_ASSERT("WGPUStringView.data offset", offsetof(WGPUStringView, data) == 0);
STATIC_ASSERT("WGPUStringView.length offset",
              offsetof(WGPUStringView, length) == sizeof(char const *));
STATIC_ASSERT("WGPUFuture is a uint64 payload", sizeof(WGPUFuture) == sizeof(uint64_t));
STATIC_ASSERT("WGPUFutureWaitInfo.future first",
              offsetof(WGPUFutureWaitInfo, future) == 0);
STATIC_ASSERT("WGPUFutureWaitInfo.completed follows future",
              offsetof(WGPUFutureWaitInfo, completed) >= sizeof(WGPUFuture));
STATIC_ASSERT("WGPUBufferDescriptor.nextInChain first",
              offsetof(WGPUBufferDescriptor, nextInChain) == 0);
STATIC_ASSERT("WGPUBufferDescriptor.usage follows label",
              offsetof(WGPUBufferDescriptor, usage) >
                  offsetof(WGPUBufferDescriptor, label));
STATIC_ASSERT("WGPUInstanceBackend is flags-sized",
              sizeof(WGPUInstanceBackend) == sizeof(WGPUFlags));
STATIC_ASSERT("WGPUInstanceFlag is flags-sized",
              sizeof(WGPUInstanceFlag) == sizeof(WGPUFlags));
STATIC_ASSERT("WGPUInstanceExtras.backends follows chain",
              offsetof(WGPUInstanceExtras, backends) >= sizeof(WGPUChainedStruct));
STATIC_ASSERT("WGPUInstanceExtras.flags follows backends",
              offsetof(WGPUInstanceExtras, flags) >
                  offsetof(WGPUInstanceExtras, backends));
STATIC_ASSERT("WGPUNativeLimits.maxImmediateSize follows chain",
              offsetof(WGPUNativeLimits, maxImmediateSize) >=
                  sizeof(WGPUChainedStruct));
STATIC_ASSERT("WGPUNativeLimits.maxNonSamplerBindings follows immediate size",
              offsetof(WGPUNativeLimits, maxNonSamplerBindings) >
                  offsetof(WGPUNativeLimits, maxImmediateSize));
STATIC_ASSERT("WGPUNativeLimits.maxBindingArrayElements follows non-sampler limit",
              offsetof(WGPUNativeLimits, maxBindingArrayElementsPerShaderStage) >
                  offsetof(WGPUNativeLimits, maxNonSamplerBindings));
STATIC_ASSERT("WGPUAdapterInfo.subgroupMinSize follows device id",
              offsetof(WGPUAdapterInfo, subgroupMinSize) >
                  offsetof(WGPUAdapterInfo, deviceID));
STATIC_ASSERT("WGPUAdapterInfo.subgroupMaxSize follows subgroup min",
              offsetof(WGPUAdapterInfo, subgroupMaxSize) >
                  offsetof(WGPUAdapterInfo, subgroupMinSize));
STATIC_ASSERT("WGPUBindGroupLayoutEntry.buffer follows binding metadata",
              offsetof(WGPUBindGroupLayoutEntry, buffer) >
                  offsetof(WGPUBindGroupLayoutEntry, bindingArraySize));
STATIC_ASSERT("WGPUComputePipelineDescriptor.compute follows layout",
              offsetof(WGPUComputePipelineDescriptor, compute) >
                  offsetof(WGPUComputePipelineDescriptor, layout));
STATIC_ASSERT("WGPUZeroComputeApi has expected proc count",
              WGPU_ZERO_COMPUTE_API_PROC_COUNT == 41u);
STATIC_ASSERT("WGPUZeroComputeApi is a dense proc table",
              sizeof(WGPUZeroComputeApi) ==
                  WGPU_ZERO_COMPUTE_API_PROC_COUNT * sizeof(WGPUProc));
STATIC_ASSERT("WGPUZeroComputeApi.queueWriteBuffer is ordered after deviceRelease",
              offsetof(WGPUZeroComputeApi, queueWriteBuffer) >
                  offsetof(WGPUZeroComputeApi, deviceRelease));
STATIC_ASSERT("WGPUZeroComputeApi.getVersion is final slot",
              offsetof(WGPUZeroComputeApi, getVersion) ==
                  (WGPU_ZERO_COMPUTE_API_PROC_COUNT - 1u) * sizeof(WGPUProc));
STATIC_ASSERT("WGPUZeroRenderApi has expected proc count",
              WGPU_ZERO_RENDER_API_PROC_COUNT == 37u);
STATIC_ASSERT("WGPUZeroRenderApi is a dense proc table",
              sizeof(WGPUZeroRenderApi) ==
                  WGPU_ZERO_RENDER_API_PROC_COUNT * sizeof(WGPUProc));
STATIC_ASSERT("WGPUZeroRenderApi.renderPassEncoderDraw is ordered after pipeline set",
              offsetof(WGPUZeroRenderApi, renderPassEncoderDraw) >
                  offsetof(WGPUZeroRenderApi, renderPassEncoderSetPipeline));
STATIC_ASSERT("WGPUZeroRenderApi.getVersion is final slot",
              offsetof(WGPUZeroRenderApi, getVersion) ==
                  (WGPU_ZERO_RENDER_API_PROC_COUNT - 1u) * sizeof(WGPUProc));

int main(void) {
  printf("wgpu-zero ABI layout ok: compute_proc_count=%u compute_table_size=%zu render_proc_count=%u render_table_size=%zu\n",
         WGPU_ZERO_COMPUTE_API_PROC_COUNT, sizeof(WGPUZeroComputeApi),
         WGPU_ZERO_RENDER_API_PROC_COUNT, sizeof(WGPUZeroRenderApi));
  return 0;
}
