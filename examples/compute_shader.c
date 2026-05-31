#include "wgpu_zero_shim.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct AdapterRequest {
  WGPUBool done;
  WGPURequestAdapterStatus status;
  WGPUAdapter adapter;
} AdapterRequest;

typedef struct DeviceRequest {
  WGPUBool done;
  WGPURequestDeviceStatus status;
  WGPUDevice device;
} DeviceRequest;

typedef struct MapRequest {
  WGPUBool done;
  WGPUMapAsyncStatus status;
} MapRequest;

static WGPUStringView sv(char const *text) {
  WGPUStringView view = {text, WGPU_STRLEN};
  return view;
}

static void on_adapter(WGPURequestAdapterStatus status,
                       WGPUAdapter adapter,
                       WGPUStringView message,
                       void *userdata1,
                       void *userdata2) {
  (void)message;
  (void)userdata2;
  AdapterRequest *request = (AdapterRequest *)userdata1;
  request->done = WGPU_TRUE;
  request->status = status;
  request->adapter = adapter;
}

static void on_device(WGPURequestDeviceStatus status,
                      WGPUDevice device,
                      WGPUStringView message,
                      void *userdata1,
                      void *userdata2) {
  (void)message;
  (void)userdata2;
  DeviceRequest *request = (DeviceRequest *)userdata1;
  request->done = WGPU_TRUE;
  request->status = status;
  request->device = device;
}

static void on_map(WGPUMapAsyncStatus status,
                   WGPUStringView message,
                   void *userdata1,
                   void *userdata2) {
  (void)message;
  (void)userdata2;
  MapRequest *request = (MapRequest *)userdata1;
  request->done = WGPU_TRUE;
  request->status = status;
}

static int pump_until_done(WGPUZeroComputeApi const *api,
                           WGPUInstance instance,
                           WGPUDevice device,
                           WGPUBool const *done) {
  for (uint32_t i = 0; i < 100000 && *done == WGPU_FALSE; ++i) {
    api->instanceProcessEvents(instance);
    if (device != NULL) {
      api->devicePoll(device, WGPU_FALSE, NULL);
    }
  }
  return *done == WGPU_TRUE;
}

int main(void) {
  WGPUZeroComputeApi api;
  if (!wgpuZeroLoadComputeApi(&api)) {
    fputs("wgpu-zero: compute API table is incomplete\n", stderr);
    return 1;
  }

  int rc = 1;
  WGPUInstance instance = NULL;
  WGPUAdapter adapter = NULL;
  WGPUDevice device = NULL;
  WGPUQueue queue = NULL;
  WGPUBuffer storage_buffer = NULL;
  WGPUBuffer readback_buffer = NULL;
  WGPUShaderModule shader = NULL;
  WGPUBindGroupLayout bind_group_layout = NULL;
  WGPUBindGroup bind_group = NULL;
  WGPUPipelineLayout pipeline_layout = NULL;
  WGPUComputePipeline pipeline = NULL;
  WGPUCommandEncoder encoder = NULL;
  WGPUComputePassEncoder pass = NULL;
  WGPUCommandBuffer command_buffer = NULL;

  WGPUInstanceExtras instance_extras = {
      {NULL, WGPUSType_InstanceExtras},
      WGPUInstanceBackend_All,
      0,
      0,
      0,
      0,
      {NULL, 0},
      0,
      0,
      0,
      0,
      {0}};
  WGPUInstanceDescriptor instance_desc = {0};
  instance_desc.nextInChain = (WGPUChainedStruct const *)&instance_extras.chain;
  instance = api.createInstance(&instance_desc);
  if (instance == NULL) {
    fputs("wgpu-zero: failed to create instance\n", stderr);
    goto cleanup;
  }

  AdapterRequest adapter_request = {0};
  WGPURequestAdapterCallbackInfo adapter_callback = {
      NULL, WGPUCallbackMode_AllowProcessEvents, on_adapter, &adapter_request, NULL};
  WGPURequestAdapterOptions adapter_options = {0};
  adapter_options.featureLevel = WGPUFeatureLevel_Core;
  adapter_options.powerPreference = WGPUPowerPreference_LowPower;
  (void)api.instanceRequestAdapter(instance, &adapter_options, adapter_callback);
  if (!pump_until_done(&api, instance, NULL, &adapter_request.done) ||
      adapter_request.status != WGPURequestAdapterStatus_Success ||
      adapter_request.adapter == NULL) {
    fprintf(stderr, "wgpu-zero: adapter request failed with status %u\n",
            adapter_request.status);
    goto cleanup;
  }
  adapter = adapter_request.adapter;

  DeviceRequest device_request = {0};
  WGPURequestDeviceCallbackInfo device_callback = {
      NULL, WGPUCallbackMode_AllowProcessEvents, on_device, &device_request, NULL};
  WGPUDeviceDescriptor device_desc = {0};
  device_desc.label = sv("wgpu-zero compute device");
  device_desc.defaultQueue.label = sv("wgpu-zero queue");
  (void)api.adapterRequestDevice(adapter, &device_desc, device_callback);
  if (!pump_until_done(&api, instance, NULL, &device_request.done) ||
      device_request.status != WGPURequestDeviceStatus_Success ||
      device_request.device == NULL) {
    fprintf(stderr, "wgpu-zero: device request failed with status %u\n",
            device_request.status);
    goto cleanup;
  }
  device = device_request.device;
  queue = api.deviceGetQueue(device);
  if (queue == NULL) {
    fputs("wgpu-zero: failed to get queue\n", stderr);
    goto cleanup;
  }

  uint32_t input[4] = {1, 2, 3, 4};
  uint32_t output[4] = {0, 0, 0, 0};
  uint64_t byte_size = sizeof(input);

  WGPUBufferDescriptor storage_desc = {0};
  storage_desc.label = sv("wgpu-zero storage");
  storage_desc.usage =
      WGPUBufferUsage_Storage | WGPUBufferUsage_CopySrc | WGPUBufferUsage_CopyDst;
  storage_desc.size = byte_size;
  storage_buffer = api.deviceCreateBuffer(device, &storage_desc);

  WGPUBufferDescriptor readback_desc = {0};
  readback_desc.label = sv("wgpu-zero readback");
  readback_desc.usage = WGPUBufferUsage_MapRead | WGPUBufferUsage_CopyDst;
  readback_desc.size = byte_size;
  readback_buffer = api.deviceCreateBuffer(device, &readback_desc);
  if (storage_buffer == NULL || readback_buffer == NULL) {
    fputs("wgpu-zero: failed to create buffers\n", stderr);
    goto cleanup;
  }

  api.queueWriteBuffer(queue, storage_buffer, 0, input, sizeof(input));

  static char const shader_source[] =
      "@group(0) @binding(0) var<storage, read_write> data: array<u32>;\n"
      "@compute @workgroup_size(1)\n"
      "fn main(@builtin(global_invocation_id) id: vec3<u32>) {\n"
      "  let i = id.x;\n"
      "  data[i] = data[i] * 2u;\n"
      "}\n";
  WGPUShaderSourceWGSL wgsl = {{NULL, WGPUSType_ShaderSourceWGSL}, sv(shader_source)};
  WGPUShaderModuleDescriptor shader_desc = {
      (WGPUChainedStruct const *)&wgsl.chain, sv("wgpu-zero compute shader")};
  shader = api.deviceCreateShaderModule(device, &shader_desc);
  if (shader == NULL) {
    fputs("wgpu-zero: failed to create shader module\n", stderr);
    goto cleanup;
  }

  WGPUBindGroupLayoutEntry layout_entry = {0};
  layout_entry.binding = 0;
  layout_entry.visibility = WGPUShaderStage_Compute;
  layout_entry.buffer.type = WGPUBufferBindingType_Storage;
  layout_entry.buffer.minBindingSize = byte_size;

  WGPUBindGroupLayoutDescriptor layout_desc = {0};
  layout_desc.label = sv("wgpu-zero bind group layout");
  layout_desc.entryCount = 1;
  layout_desc.entries = &layout_entry;
  bind_group_layout = api.deviceCreateBindGroupLayout(device, &layout_desc);
  if (bind_group_layout == NULL) {
    fputs("wgpu-zero: failed to create bind group layout\n", stderr);
    goto cleanup;
  }

  WGPUBindGroupEntry bind_entry = {0};
  bind_entry.binding = 0;
  bind_entry.buffer = storage_buffer;
  bind_entry.size = byte_size;
  WGPUBindGroupDescriptor bind_desc = {0};
  bind_desc.label = sv("wgpu-zero bind group");
  bind_desc.layout = bind_group_layout;
  bind_desc.entryCount = 1;
  bind_desc.entries = &bind_entry;
  bind_group = api.deviceCreateBindGroup(device, &bind_desc);
  if (bind_group == NULL) {
    fputs("wgpu-zero: failed to create bind group\n", stderr);
    goto cleanup;
  }

  WGPUPipelineLayoutDescriptor pipeline_layout_desc = {0};
  pipeline_layout_desc.label = sv("wgpu-zero pipeline layout");
  pipeline_layout_desc.bindGroupLayoutCount = 1;
  pipeline_layout_desc.bindGroupLayouts = &bind_group_layout;
  pipeline_layout = api.deviceCreatePipelineLayout(device, &pipeline_layout_desc);
  if (pipeline_layout == NULL) {
    fputs("wgpu-zero: failed to create pipeline layout\n", stderr);
    goto cleanup;
  }

  WGPUComputePipelineDescriptor pipeline_desc = {0};
  pipeline_desc.label = sv("wgpu-zero compute pipeline");
  pipeline_desc.layout = pipeline_layout;
  pipeline_desc.compute.module = shader;
  pipeline_desc.compute.entryPoint = sv("main");
  pipeline = api.deviceCreateComputePipeline(device, &pipeline_desc);
  if (pipeline == NULL) {
    fputs("wgpu-zero: failed to create compute pipeline\n", stderr);
    goto cleanup;
  }

  WGPUCommandEncoderDescriptor encoder_desc = {0};
  encoder_desc.label = sv("wgpu-zero command encoder");
  encoder = api.deviceCreateCommandEncoder(device, &encoder_desc);
  if (encoder == NULL) {
    fputs("wgpu-zero: failed to create command encoder\n", stderr);
    goto cleanup;
  }

  WGPUComputePassDescriptor pass_desc = {0};
  pass_desc.label = sv("wgpu-zero compute pass");
  pass = api.commandEncoderBeginComputePass(encoder, &pass_desc);
  if (pass == NULL) {
    fputs("wgpu-zero: failed to begin compute pass\n", stderr);
    goto cleanup;
  }
  api.computePassEncoderSetPipeline(pass, pipeline);
  api.computePassEncoderSetBindGroup(pass, 0, bind_group, 0, NULL);
  api.computePassEncoderDispatchWorkgroups(pass, 4, 1, 1);
  api.computePassEncoderEnd(pass);
  api.computePassEncoderRelease(pass);
  pass = NULL;

  api.commandEncoderCopyBufferToBuffer(encoder, storage_buffer, 0, readback_buffer, 0,
                                       byte_size);
  WGPUCommandBufferDescriptor command_buffer_desc = {0};
  command_buffer_desc.label = sv("wgpu-zero command buffer");
  command_buffer = api.commandEncoderFinish(encoder, &command_buffer_desc);
  api.commandEncoderRelease(encoder);
  encoder = NULL;
  if (command_buffer == NULL) {
    fputs("wgpu-zero: failed to finish command buffer\n", stderr);
    goto cleanup;
  }

  api.queueSubmit(queue, 1, &command_buffer);
  api.devicePoll(device, WGPU_TRUE, NULL);

  MapRequest map_request = {0};
  WGPUBufferMapCallbackInfo map_callback = {
      NULL, WGPUCallbackMode_AllowProcessEvents, on_map, &map_request, NULL};
  (void)api.bufferMapAsync(readback_buffer, WGPUMapMode_Read, 0, sizeof(output),
                           map_callback);
  if (!pump_until_done(&api, instance, device, &map_request.done) ||
      map_request.status != WGPUMapAsyncStatus_Success) {
    fprintf(stderr, "wgpu-zero: readback map failed with status %u\n",
            map_request.status);
    goto cleanup;
  }

  void const *mapped = api.bufferGetConstMappedRange(readback_buffer, 0, sizeof(output));
  if (mapped == NULL) {
    fputs("wgpu-zero: mapped readback range is null\n", stderr);
    goto cleanup;
  }
  memcpy(output, mapped, sizeof(output));
  api.bufferUnmap(readback_buffer);

  if (output[0] != 2 || output[1] != 4 || output[2] != 6 || output[3] != 8) {
    fprintf(stderr, "wgpu-zero: unexpected result: %u %u %u %u\n",
            output[0], output[1], output[2], output[3]);
    goto cleanup;
  }

  printf("wgpu-zero compute result: %u %u %u %u\n",
         output[0], output[1], output[2], output[3]);
  rc = 0;

cleanup:
  if (command_buffer != NULL) api.commandBufferRelease(command_buffer);
  if (pass != NULL) api.computePassEncoderRelease(pass);
  if (encoder != NULL) api.commandEncoderRelease(encoder);
  if (pipeline != NULL) api.computePipelineRelease(pipeline);
  if (pipeline_layout != NULL) api.pipelineLayoutRelease(pipeline_layout);
  if (bind_group != NULL) api.bindGroupRelease(bind_group);
  if (bind_group_layout != NULL) api.bindGroupLayoutRelease(bind_group_layout);
  if (shader != NULL) api.shaderModuleRelease(shader);
  if (readback_buffer != NULL) api.bufferRelease(readback_buffer);
  if (storage_buffer != NULL) api.bufferRelease(storage_buffer);
  if (queue != NULL) api.queueRelease(queue);
  if (device != NULL) api.deviceRelease(device);
  if (adapter != NULL) api.adapterRelease(adapter);
  if (instance != NULL) api.instanceRelease(instance);
  return rc;
}
