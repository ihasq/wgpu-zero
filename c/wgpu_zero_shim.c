#include "wgpu_zero_shim.h"

#include <string.h>

uint32_t wgpuZeroComputeApiProcCount(void) {
  return WGPU_ZERO_COMPUTE_API_PROC_COUNT;
}

void wgpuZeroComputeApiClear(WGPUZeroComputeApi *api) {
  if (api != NULL) {
    memset(api, 0, sizeof(*api));
  }
}

WGPUBool wgpuZeroComputeApiReady(WGPUZeroComputeApi const *api) {
  if (api == NULL) {
    return WGPU_FALSE;
  }

  return api->createInstance != NULL &&
         api->instanceRelease != NULL &&
         api->instanceProcessEvents != NULL &&
         api->instanceRequestAdapter != NULL &&
         api->instanceWaitAny != NULL &&
         api->adapterRequestDevice != NULL &&
         api->adapterRelease != NULL &&
         api->deviceGetQueue != NULL &&
         api->deviceCreateBuffer != NULL &&
         api->deviceCreateShaderModule != NULL &&
         api->deviceCreateBindGroupLayout != NULL &&
         api->deviceCreateBindGroup != NULL &&
         api->deviceCreatePipelineLayout != NULL &&
         api->deviceCreateComputePipeline != NULL &&
         api->deviceCreateCommandEncoder != NULL &&
         api->devicePoll != NULL &&
         api->deviceRelease != NULL &&
         api->queueWriteBuffer != NULL &&
         api->queueSubmit != NULL &&
         api->queueRelease != NULL &&
         api->bufferMapAsync != NULL &&
         api->bufferGetConstMappedRange != NULL &&
         api->bufferGetMappedRange != NULL &&
         api->bufferUnmap != NULL &&
         api->bufferRelease != NULL &&
         api->bindGroupLayoutRelease != NULL &&
         api->bindGroupRelease != NULL &&
         api->pipelineLayoutRelease != NULL &&
         api->computePipelineRelease != NULL &&
         api->commandEncoderBeginComputePass != NULL &&
         api->commandEncoderCopyBufferToBuffer != NULL &&
         api->commandEncoderFinish != NULL &&
         api->commandEncoderRelease != NULL &&
         api->computePassEncoderSetPipeline != NULL &&
         api->computePassEncoderSetBindGroup != NULL &&
         api->computePassEncoderDispatchWorkgroups != NULL &&
         api->computePassEncoderEnd != NULL &&
         api->computePassEncoderRelease != NULL &&
         api->commandBufferRelease != NULL &&
         api->shaderModuleRelease != NULL &&
         api->getVersion != NULL;
}

WGPUBool wgpuZeroLoadComputeApi(WGPUZeroComputeApi *api) {
  if (api == NULL) {
    return WGPU_FALSE;
  }

  wgpuZeroComputeApiClear(api);

  api->createInstance = wgpuCreateInstance;
  api->instanceRelease = wgpuInstanceRelease;
  api->instanceProcessEvents = wgpuInstanceProcessEvents;
  api->instanceRequestAdapter = wgpuInstanceRequestAdapter;
  api->instanceWaitAny = wgpuInstanceWaitAny;
  api->adapterRequestDevice = wgpuAdapterRequestDevice;
  api->adapterRelease = wgpuAdapterRelease;
  api->deviceGetQueue = wgpuDeviceGetQueue;
  api->deviceCreateBuffer = wgpuDeviceCreateBuffer;
  api->deviceCreateShaderModule = wgpuDeviceCreateShaderModule;
  api->deviceCreateBindGroupLayout = wgpuDeviceCreateBindGroupLayout;
  api->deviceCreateBindGroup = wgpuDeviceCreateBindGroup;
  api->deviceCreatePipelineLayout = wgpuDeviceCreatePipelineLayout;
  api->deviceCreateComputePipeline = wgpuDeviceCreateComputePipeline;
  api->deviceCreateCommandEncoder = wgpuDeviceCreateCommandEncoder;
  api->devicePoll = wgpuDevicePoll;
  api->deviceRelease = wgpuDeviceRelease;
  api->queueWriteBuffer = wgpuQueueWriteBuffer;
  api->queueSubmit = wgpuQueueSubmit;
  api->queueRelease = wgpuQueueRelease;
  api->bufferMapAsync = wgpuBufferMapAsync;
  api->bufferGetConstMappedRange = wgpuBufferGetConstMappedRange;
  api->bufferGetMappedRange = wgpuBufferGetMappedRange;
  api->bufferUnmap = wgpuBufferUnmap;
  api->bufferRelease = wgpuBufferRelease;
  api->bindGroupLayoutRelease = wgpuBindGroupLayoutRelease;
  api->bindGroupRelease = wgpuBindGroupRelease;
  api->pipelineLayoutRelease = wgpuPipelineLayoutRelease;
  api->computePipelineRelease = wgpuComputePipelineRelease;
  api->commandEncoderBeginComputePass = wgpuCommandEncoderBeginComputePass;
  api->commandEncoderCopyBufferToBuffer = wgpuCommandEncoderCopyBufferToBuffer;
  api->commandEncoderFinish = wgpuCommandEncoderFinish;
  api->commandEncoderRelease = wgpuCommandEncoderRelease;
  api->computePassEncoderSetPipeline = wgpuComputePassEncoderSetPipeline;
  api->computePassEncoderSetBindGroup = wgpuComputePassEncoderSetBindGroup;
  api->computePassEncoderDispatchWorkgroups = wgpuComputePassEncoderDispatchWorkgroups;
  api->computePassEncoderEnd = wgpuComputePassEncoderEnd;
  api->computePassEncoderRelease = wgpuComputePassEncoderRelease;
  api->commandBufferRelease = wgpuCommandBufferRelease;
  api->shaderModuleRelease = wgpuShaderModuleRelease;
  api->getVersion = wgpuGetVersion;

  return wgpuZeroComputeApiReady(api);
}

uint32_t wgpuZeroRenderApiProcCount(void) {
  return WGPU_ZERO_RENDER_API_PROC_COUNT;
}

void wgpuZeroRenderApiClear(WGPUZeroRenderApi *api) {
  if (api != NULL) {
    memset(api, 0, sizeof(*api));
  }
}

WGPUBool wgpuZeroRenderApiReady(WGPUZeroRenderApi const *api) {
  if (api == NULL) {
    return WGPU_FALSE;
  }

  return api->createInstance != NULL &&
         api->instanceRelease != NULL &&
         api->instanceProcessEvents != NULL &&
         api->instanceRequestAdapter != NULL &&
         api->adapterRequestDevice != NULL &&
         api->adapterRelease != NULL &&
         api->deviceGetQueue != NULL &&
         api->deviceCreateBuffer != NULL &&
         api->deviceCreateTexture != NULL &&
         api->textureCreateView != NULL &&
         api->deviceCreateShaderModule != NULL &&
         api->deviceCreatePipelineLayout != NULL &&
         api->deviceCreateRenderPipeline != NULL &&
         api->deviceCreateCommandEncoder != NULL &&
         api->devicePoll != NULL &&
         api->deviceRelease != NULL &&
         api->queueSubmit != NULL &&
         api->queueRelease != NULL &&
         api->bufferMapAsync != NULL &&
         api->bufferGetConstMappedRange != NULL &&
         api->bufferUnmap != NULL &&
         api->bufferRelease != NULL &&
         api->pipelineLayoutRelease != NULL &&
         api->renderPipelineRelease != NULL &&
         api->textureRelease != NULL &&
         api->textureViewRelease != NULL &&
         api->commandEncoderBeginRenderPass != NULL &&
         api->commandEncoderCopyTextureToBuffer != NULL &&
         api->commandEncoderFinish != NULL &&
         api->commandEncoderRelease != NULL &&
         api->renderPassEncoderSetPipeline != NULL &&
         api->renderPassEncoderDraw != NULL &&
         api->renderPassEncoderEnd != NULL &&
         api->renderPassEncoderRelease != NULL &&
         api->commandBufferRelease != NULL &&
         api->shaderModuleRelease != NULL &&
         api->getVersion != NULL;
}

WGPUBool wgpuZeroLoadRenderApi(WGPUZeroRenderApi *api) {
  if (api == NULL) {
    return WGPU_FALSE;
  }

  wgpuZeroRenderApiClear(api);

  api->createInstance = wgpuCreateInstance;
  api->instanceRelease = wgpuInstanceRelease;
  api->instanceProcessEvents = wgpuInstanceProcessEvents;
  api->instanceRequestAdapter = wgpuInstanceRequestAdapter;
  api->adapterRequestDevice = wgpuAdapterRequestDevice;
  api->adapterRelease = wgpuAdapterRelease;
  api->deviceGetQueue = wgpuDeviceGetQueue;
  api->deviceCreateBuffer = wgpuDeviceCreateBuffer;
  api->deviceCreateTexture = wgpuDeviceCreateTexture;
  api->textureCreateView = wgpuTextureCreateView;
  api->deviceCreateShaderModule = wgpuDeviceCreateShaderModule;
  api->deviceCreatePipelineLayout = wgpuDeviceCreatePipelineLayout;
  api->deviceCreateRenderPipeline = wgpuDeviceCreateRenderPipeline;
  api->deviceCreateCommandEncoder = wgpuDeviceCreateCommandEncoder;
  api->devicePoll = wgpuDevicePoll;
  api->deviceRelease = wgpuDeviceRelease;
  api->queueSubmit = wgpuQueueSubmit;
  api->queueRelease = wgpuQueueRelease;
  api->bufferMapAsync = wgpuBufferMapAsync;
  api->bufferGetConstMappedRange = wgpuBufferGetConstMappedRange;
  api->bufferUnmap = wgpuBufferUnmap;
  api->bufferRelease = wgpuBufferRelease;
  api->pipelineLayoutRelease = wgpuPipelineLayoutRelease;
  api->renderPipelineRelease = wgpuRenderPipelineRelease;
  api->textureRelease = wgpuTextureRelease;
  api->textureViewRelease = wgpuTextureViewRelease;
  api->commandEncoderBeginRenderPass = wgpuCommandEncoderBeginRenderPass;
  api->commandEncoderCopyTextureToBuffer = wgpuCommandEncoderCopyTextureToBuffer;
  api->commandEncoderFinish = wgpuCommandEncoderFinish;
  api->commandEncoderRelease = wgpuCommandEncoderRelease;
  api->renderPassEncoderSetPipeline = wgpuRenderPassEncoderSetPipeline;
  api->renderPassEncoderDraw = wgpuRenderPassEncoderDraw;
  api->renderPassEncoderEnd = wgpuRenderPassEncoderEnd;
  api->renderPassEncoderRelease = wgpuRenderPassEncoderRelease;
  api->commandBufferRelease = wgpuCommandBufferRelease;
  api->shaderModuleRelease = wgpuShaderModuleRelease;
  api->getVersion = wgpuGetVersion;

  return wgpuZeroRenderApiReady(api);
}
