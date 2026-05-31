#include "wgpu_zero_shim.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum {
  IMAGE_WIDTH = 64,
  IMAGE_HEIGHT = 64,
  BYTES_PER_PIXEL = 4,
  BYTES_PER_ROW = 256,
  READBACK_SIZE = IMAGE_HEIGHT * BYTES_PER_ROW
};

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

static int pump_until_done(WGPUZeroRenderApi const *api,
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
  WGPUZeroRenderApi api;
  if (!wgpuZeroLoadRenderApi(&api)) {
    fputs("wgpu-zero: render API table is incomplete\n", stderr);
    return 1;
  }

  int rc = 1;
  WGPUInstance instance = NULL;
  WGPUAdapter adapter = NULL;
  WGPUDevice device = NULL;
  WGPUQueue queue = NULL;
  WGPUTexture color_texture = NULL;
  WGPUTextureView color_view = NULL;
  WGPUBuffer readback_buffer = NULL;
  WGPUShaderModule shader = NULL;
  WGPUPipelineLayout pipeline_layout = NULL;
  WGPURenderPipeline pipeline = NULL;
  WGPUCommandEncoder encoder = NULL;
  WGPURenderPassEncoder pass = NULL;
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
  device_desc.label = sv("wgpu-zero render device");
  device_desc.defaultQueue.label = sv("wgpu-zero render queue");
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

  WGPUTextureDescriptor texture_desc = {0};
  texture_desc.label = sv("wgpu-zero offscreen cube target");
  texture_desc.usage = WGPUTextureUsage_RenderAttachment | WGPUTextureUsage_CopySrc;
  texture_desc.dimension = WGPUTextureDimension_2D;
  texture_desc.size = (WGPUExtent3D){IMAGE_WIDTH, IMAGE_HEIGHT, 1};
  texture_desc.format = WGPUTextureFormat_RGBA8Unorm;
  texture_desc.mipLevelCount = 1;
  texture_desc.sampleCount = 1;
  color_texture = api.deviceCreateTexture(device, &texture_desc);
  if (color_texture == NULL) {
    fputs("wgpu-zero: failed to create color texture\n", stderr);
    goto cleanup;
  }
  color_view = api.textureCreateView(color_texture, NULL);
  if (color_view == NULL) {
    fputs("wgpu-zero: failed to create color texture view\n", stderr);
    goto cleanup;
  }

  WGPUBufferDescriptor readback_desc = {0};
  readback_desc.label = sv("wgpu-zero render readback");
  readback_desc.usage = WGPUBufferUsage_MapRead | WGPUBufferUsage_CopyDst;
  readback_desc.size = READBACK_SIZE;
  readback_buffer = api.deviceCreateBuffer(device, &readback_desc);
  if (readback_buffer == NULL) {
    fputs("wgpu-zero: failed to create readback buffer\n", stderr);
    goto cleanup;
  }

  static char const shader_source[] =
      "struct VertexOut {\n"
      "  @builtin(position) pos: vec4<f32>,\n"
      "  @location(0) color: vec3<f32>,\n"
      "};\n"
      "@vertex\n"
      "fn vs_main(@builtin(vertex_index) vertex_index: u32) -> VertexOut {\n"
      "  var p = array<vec3<f32>, 36>(\n"
      "    vec3<f32>(-0.5,-0.5, 0.5), vec3<f32>( 0.5,-0.5, 0.5), vec3<f32>( 0.5, 0.5, 0.5),\n"
      "    vec3<f32>(-0.5,-0.5, 0.5), vec3<f32>( 0.5, 0.5, 0.5), vec3<f32>(-0.5, 0.5, 0.5),\n"
      "    vec3<f32>( 0.5,-0.5, 0.5), vec3<f32>( 0.5,-0.5,-0.5), vec3<f32>( 0.5, 0.5,-0.5),\n"
      "    vec3<f32>( 0.5,-0.5, 0.5), vec3<f32>( 0.5, 0.5,-0.5), vec3<f32>( 0.5, 0.5, 0.5),\n"
      "    vec3<f32>( 0.5,-0.5,-0.5), vec3<f32>(-0.5,-0.5,-0.5), vec3<f32>(-0.5, 0.5,-0.5),\n"
      "    vec3<f32>( 0.5,-0.5,-0.5), vec3<f32>(-0.5, 0.5,-0.5), vec3<f32>( 0.5, 0.5,-0.5),\n"
      "    vec3<f32>(-0.5,-0.5,-0.5), vec3<f32>(-0.5,-0.5, 0.5), vec3<f32>(-0.5, 0.5, 0.5),\n"
      "    vec3<f32>(-0.5,-0.5,-0.5), vec3<f32>(-0.5, 0.5, 0.5), vec3<f32>(-0.5, 0.5,-0.5),\n"
      "    vec3<f32>(-0.5, 0.5, 0.5), vec3<f32>( 0.5, 0.5, 0.5), vec3<f32>( 0.5, 0.5,-0.5),\n"
      "    vec3<f32>(-0.5, 0.5, 0.5), vec3<f32>( 0.5, 0.5,-0.5), vec3<f32>(-0.5, 0.5,-0.5),\n"
      "    vec3<f32>(-0.5,-0.5,-0.5), vec3<f32>( 0.5,-0.5,-0.5), vec3<f32>( 0.5,-0.5, 0.5),\n"
      "    vec3<f32>(-0.5,-0.5,-0.5), vec3<f32>( 0.5,-0.5, 0.5), vec3<f32>(-0.5,-0.5, 0.5));\n"
      "  var out: VertexOut;\n"
      "  let v = p[vertex_index];\n"
      "  let x = v.x + v.z * 0.45;\n"
      "  let y = v.y + v.z * 0.28;\n"
      "  out.pos = vec4<f32>(x * 0.72, y * 0.72, 0.0, 1.0);\n"
      "  out.color = vec3<f32>(0.35 + v.z * 0.45, 0.45 + v.x * 0.35, 0.55 + v.y * 0.35);\n"
      "  return out;\n"
      "}\n"
      "@fragment\n"
      "fn fs_main(in: VertexOut) -> @location(0) vec4<f32> {\n"
      "  return vec4<f32>(in.color, 1.0);\n"
      "}\n";
  WGPUShaderSourceWGSL wgsl = {{NULL, WGPUSType_ShaderSourceWGSL}, sv(shader_source)};
  WGPUShaderModuleDescriptor shader_desc = {
      (WGPUChainedStruct const *)&wgsl.chain, sv("wgpu-zero cube shader")};
  shader = api.deviceCreateShaderModule(device, &shader_desc);
  if (shader == NULL) {
    fputs("wgpu-zero: failed to create shader module\n", stderr);
    goto cleanup;
  }

  WGPUPipelineLayoutDescriptor pipeline_layout_desc = {0};
  pipeline_layout_desc.label = sv("wgpu-zero cube pipeline layout");
  pipeline_layout = api.deviceCreatePipelineLayout(device, &pipeline_layout_desc);
  if (pipeline_layout == NULL) {
    fputs("wgpu-zero: failed to create pipeline layout\n", stderr);
    goto cleanup;
  }

  WGPUColorTargetState color_target = {0};
  color_target.format = WGPUTextureFormat_RGBA8Unorm;
  color_target.writeMask = WGPUColorWriteMask_All;
  WGPUFragmentState fragment = {0};
  fragment.module = shader;
  fragment.entryPoint = sv("fs_main");
  fragment.targetCount = 1;
  fragment.targets = &color_target;

  WGPURenderPipelineDescriptor pipeline_desc = {0};
  pipeline_desc.label = sv("wgpu-zero cube render pipeline");
  pipeline_desc.layout = pipeline_layout;
  pipeline_desc.vertex.module = shader;
  pipeline_desc.vertex.entryPoint = sv("vs_main");
  pipeline_desc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
  pipeline_desc.primitive.frontFace = WGPUFrontFace_CCW;
  pipeline_desc.primitive.cullMode = WGPUCullMode_None;
  pipeline_desc.multisample.count = 1;
  pipeline_desc.multisample.mask = 0xFFFFFFFFu;
  pipeline_desc.fragment = &fragment;
  pipeline = api.deviceCreateRenderPipeline(device, &pipeline_desc);
  if (pipeline == NULL) {
    fputs("wgpu-zero: failed to create render pipeline\n", stderr);
    goto cleanup;
  }

  WGPUCommandEncoderDescriptor encoder_desc = {0};
  encoder_desc.label = sv("wgpu-zero cube command encoder");
  encoder = api.deviceCreateCommandEncoder(device, &encoder_desc);
  if (encoder == NULL) {
    fputs("wgpu-zero: failed to create command encoder\n", stderr);
    goto cleanup;
  }

  WGPURenderPassColorAttachment color_attachment = {0};
  color_attachment.view = color_view;
  color_attachment.depthSlice = WGPU_DEPTH_SLICE_UNDEFINED;
  color_attachment.loadOp = WGPULoadOp_Clear;
  color_attachment.storeOp = WGPUStoreOp_Store;
  color_attachment.clearValue = (WGPUColor){0.02, 0.03, 0.05, 1.0};
  WGPURenderPassDescriptor pass_desc = {0};
  pass_desc.label = sv("wgpu-zero cube render pass");
  pass_desc.colorAttachmentCount = 1;
  pass_desc.colorAttachments = &color_attachment;
  pass = api.commandEncoderBeginRenderPass(encoder, &pass_desc);
  if (pass == NULL) {
    fputs("wgpu-zero: failed to begin render pass\n", stderr);
    goto cleanup;
  }
  api.renderPassEncoderSetPipeline(pass, pipeline);
  api.renderPassEncoderDraw(pass, 36, 1, 0, 0);
  api.renderPassEncoderEnd(pass);
  api.renderPassEncoderRelease(pass);
  pass = NULL;

  WGPUTexelCopyTextureInfo source = {0};
  source.texture = color_texture;
  source.aspect = WGPUTextureAspect_All;
  WGPUTexelCopyBufferInfo destination = {0};
  destination.buffer = readback_buffer;
  destination.layout.bytesPerRow = BYTES_PER_ROW;
  destination.layout.rowsPerImage = IMAGE_HEIGHT;
  WGPUExtent3D copy_size = {IMAGE_WIDTH, IMAGE_HEIGHT, 1};
  api.commandEncoderCopyTextureToBuffer(encoder, &source, &destination, &copy_size);

  WGPUCommandBufferDescriptor command_buffer_desc = {0};
  command_buffer_desc.label = sv("wgpu-zero cube command buffer");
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
  (void)api.bufferMapAsync(readback_buffer, WGPUMapMode_Read, 0, READBACK_SIZE,
                           map_callback);
  if (!pump_until_done(&api, instance, device, &map_request.done) ||
      map_request.status != WGPUMapAsyncStatus_Success) {
    fprintf(stderr, "wgpu-zero: readback map failed with status %u\n",
            map_request.status);
    goto cleanup;
  }

  uint8_t const *pixels =
      (uint8_t const *)api.bufferGetConstMappedRange(readback_buffer, 0, READBACK_SIZE);
  if (pixels == NULL) {
    fputs("wgpu-zero: mapped readback range is null\n", stderr);
    goto cleanup;
  }

  uint32_t colored_pixels = 0;
  for (uint32_t y = 0; y < IMAGE_HEIGHT; ++y) {
    for (uint32_t x = 0; x < IMAGE_WIDTH; ++x) {
      uint8_t const *pixel = pixels + y * BYTES_PER_ROW + x * BYTES_PER_PIXEL;
      if (pixel[0] > 60 || pixel[1] > 60 || pixel[2] > 80) {
        ++colored_pixels;
      }
    }
  }
  api.bufferUnmap(readback_buffer);

  if (colored_pixels < 256) {
    fprintf(stderr, "wgpu-zero: cube render produced too few colored pixels: %u\n",
            colored_pixels);
    goto cleanup;
  }

  printf("wgpu-zero render cube result: colored_pixels=%u\n", colored_pixels);
  rc = 0;

cleanup:
  if (command_buffer != NULL) api.commandBufferRelease(command_buffer);
  if (pass != NULL) api.renderPassEncoderRelease(pass);
  if (encoder != NULL) api.commandEncoderRelease(encoder);
  if (pipeline != NULL) api.renderPipelineRelease(pipeline);
  if (pipeline_layout != NULL) api.pipelineLayoutRelease(pipeline_layout);
  if (shader != NULL) api.shaderModuleRelease(shader);
  if (readback_buffer != NULL) api.bufferRelease(readback_buffer);
  if (color_view != NULL) api.textureViewRelease(color_view);
  if (color_texture != NULL) api.textureRelease(color_texture);
  if (queue != NULL) api.queueRelease(queue);
  if (device != NULL) api.deviceRelease(device);
  if (adapter != NULL) api.adapterRelease(adapter);
  if (instance != NULL) api.instanceRelease(instance);
  return rc;
}
