#ifndef WGPU_ZERO_SHIM_H_
#define WGPU_ZERO_SHIM_H_

#include "wgpu_zero.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WGPU_ZERO_COMPUTE_API_PROC_COUNT 41u
#define WGPU_ZERO_RENDER_API_PROC_COUNT 37u

uint32_t wgpuZeroComputeApiProcCount(void);
void wgpuZeroComputeApiClear(WGPUZeroComputeApi *api);
WGPUBool wgpuZeroComputeApiReady(WGPUZeroComputeApi const *api);
WGPUBool wgpuZeroLoadComputeApi(WGPUZeroComputeApi *api);

uint32_t wgpuZeroRenderApiProcCount(void);
void wgpuZeroRenderApiClear(WGPUZeroRenderApi *api);
WGPUBool wgpuZeroRenderApiReady(WGPUZeroRenderApi const *api);
WGPUBool wgpuZeroLoadRenderApi(WGPUZeroRenderApi *api);

#ifdef __cplusplus
}
#endif

#endif
