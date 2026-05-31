# wgpu-zero

Zero bindings for the `wgpu-native` C ABI.

`wgpu-zero` is a thin package that lets Zero projects declare and audit a native WebGPU boundary through `wgpu-native`. It currently focuses on a compiler-checkable ABI surface: handle aliases, common descriptor shapes, constants, flag helpers, and a C facade for core `wgpu-native` entry points.

## Status

This repository targets Zero `0.2.0`.

Zero can parse C headers through `extern c` and expose typed C import metadata. Direct, ergonomic calls into imported C functions are still a moving target, so this package keeps the callable surface deliberately small and explicit:

- `include/wgpu_zero.h` declares a parseable `wgpu-native` ABI facade.
- `src/lib.0` exposes Zero names for opaque handles, descriptors, flags, and small helper constructors.
- `zero.json` records the dynamic link metadata for `libwgpu_native`.

The binding is not yet a complete WebGPU API wrapper.

## Requirements

- Zero `0.2.0` or newer.
- A `wgpu-native` shared library available to the platform linker as `wgpu_native`.
- The `wgpu-native` headers are not required at build time for this package; `include/wgpu_zero.h` is the local facade that Zero imports.

Install or upgrade Zero:

```sh
curl -fsSL https://zerolang.ai/install.sh | sh
```

Check the installed compiler:

```sh
~/.zero/bin/zero --version
```

## Repository Layout

```text
include/wgpu_zero.h   C ABI facade imported by Zero
include/wgpu_zero_shim.h
c/wgpu_zero_shim.c    C shim that fills the compute proc table
src/lib.0             Zero aliases, descriptor types, constants, helpers
src/main.0            Minimal package check entry point
examples/metadata.0   Standalone C import metadata smoke test
examples/compute_shader.c
                      Native smoke test that dispatches a WGSL compute shader
examples/render_cube.c
                      Native smoke test that renders an offscreen cube
tests/abi_layout.c    C ABI layout checks for selected structs and proc tables
tools/check.sh        Full Zero/C/ABI validation helper
tools/run_compute_shader.sh
                      Build and run the native compute smoke test
tools/run_render_cube.sh
                      Build and run the native offscreen cube smoke test
zero.json             Package manifest and C library link metadata
```

## Usage

Import the package module from Zero code:

```zero
use lib

pub fn main(world: World) -> Void raises {
    let desc: InstanceDescriptor = defaultInstanceDescriptor()
    if desc.nextInChain == nullHandle {
        check world.out.write("wgpu-zero ready\n")
    }
}
```

The exposed handle aliases are pointer-sized integers:

```zero
pub alias Instance = Handle
pub alias Device = Handle
pub alias Buffer = Handle
```

Use helper functions for common flags until Zero's C import call surface is stable:

```zero
let usage: Flags = bufferUsageCopyDst()
```

## wgpu-native Linking

The manifest declares:

```json
"c": {
  "libs": {
    "wgpu_native": {
      "headers": ["include/wgpu_zero.h"],
      "include": ["include"],
      "link": ["wgpu_native"],
      "mode": "dynamic"
    }
  }
}
```

At link or run time, make sure the platform can find the library. Typical options are:

```sh
export LD_LIBRARY_PATH=/path/to/wgpu-native/lib:$LD_LIBRARY_PATH
```

or install `libwgpu_native.so` into a standard linker search path.

## Validation

Run from the repository root:

```sh
tools/check.sh
```

The helper runs:

```sh
~/.zero/bin/zero check .
~/.zero/bin/zero test .
~/.zero/bin/zero check examples/metadata.0
~/.zero/bin/zero graph --json .
cc -Iinclude -fsyntax-only c/wgpu_zero_shim.c
cc -Iinclude -fsyntax-only examples/compute_shader.c
cc -Iinclude -fsyntax-only examples/render_cube.c
cc -Iinclude tests/abi_layout.c -o /tmp/wgpu-zero-abi-layout
/tmp/wgpu-zero-abi-layout
```

The graph output is written to `/tmp/wgpu-zero-graph.json`; it should include a `cImports` entry for `include/wgpu_zero.h` and report the `wgpu_native` C library with `linkMode` set to `dynamic`.

If `libwgpu_native` is installed, build and run the native compute smoke test:

```sh
WGPU_NATIVE_LIB_DIR=/path/to/wgpu-native/lib tools/run_compute_shader.sh
WGPU_NATIVE_LIB_DIR=/path/to/wgpu-native/lib tools/run_render_cube.sh
```

The expected output is:

```text
wgpu-zero compute result: 2 4 6 8
wgpu-zero render cube result: colored_pixels=<non-zero count>
```

On headless systems without a GPU or software Vulkan adapter, the executable can stop at adapter selection with `RequestAdapterStatus_Unavailable`. In that case the ABI/link path is still validated, but the compute dispatch cannot run until a backend such as Vulkan/Metal/DX12/OpenGL is available to `wgpu-native`.

For a user-space CPU backend on Linux, install or unpack Mesa Lavapipe and point Vulkan at the Lavapipe ICD:

```sh
export VK_ICD_FILENAMES=$HOME/.local/share/wgpu-cpu-backend/lvp_icd.local.json
export LD_LIBRARY_PATH=/path/to/wgpu-native/lib:$HOME/.local/share/wgpu-cpu-backend/usr/lib/x86_64-linux-gnu:$LD_LIBRARY_PATH
export XDG_CACHE_HOME=/tmp/wgpu-zero-cache
WGPU_NATIVE_LIB_DIR=/path/to/wgpu-native/lib tools/run_compute_shader.sh
```

`tools/run_compute_shader.sh` automatically uses `$HOME/.local/share/wgpu-cpu-backend/lvp_icd.local.json` when it exists and `VK_ICD_FILENAMES` is not already set.

## Current ABI Surface

The facade currently includes:

- Opaque handles for instance, adapter, device, queue, bind group, bind group layout, buffer, command buffer, command encoder, compute pass encoder, compute pipeline, pipeline layout, render pass encoder, render pipeline, sampler, texture, texture view, shader module, and surface.
- Core descriptor structs for instance/device/compatibility/native limits, adapter selection and native adapter enumeration, WebXR adapter options, expanded wgpu-native instance extras, native display handles, device creation and native device extras, queue setup, bind groups, bind group layouts, external texture binding, texture binding view dimension/component swizzle and subresource ranges, native binding-array extras, pipeline layouts and native immediate-data extras, samplers, buffers, buffer mapping, texel copy layouts, textures, texture views, WGSL/SPIR-V/GLSL shader sources, shader compilation info, pipeline constant entries, command encoders, compute pipelines, compute passes, pass timestamp writes, vertex attributes/buffer layouts, depth/stencil state, native primitive state extras, render pipelines, render bundles, render pass color/depth-stencil attachments, render passes, query sets and native query statistics extras, surface color management/configuration/presentation, and native registry reports.
- Callback/future structs for adapter and device requests, async pipeline creation, device error scopes, queue work completion, plus adapter info and supported-feature query structs.
- Log level, power preference, backend type, adapter type, callback mode, feature level, adapter/device/map/wait status helpers, standard and native feature constants, complete standard texture format constants including BC/ETC2/ASTC compression, texture dimension/aspect, native texture formats, native query type, DX12/GL instance settings, display-handle type, load/store operation, primitive state, blend state, color write mask, buffer usage, texture usage, standard sentinel macros, wgpu-native instance backend flags, and wgpu-native instance flags.
- C declarations for instance creation, proc lookup, exact standard and native-extension proc function-pointer typedefs, instance feature/limit/WGSL-language-feature queries, native reports and adapter enumeration, surface creation/configuration/acquisition/presentation, adapter/device request, adapter/device feature and limit introspection, async pipeline creation, device lost future/polling/error scopes, graphics debugger capture, event processing/waiting, adapter info/features/limits queries, queue lookup/write/submission/work completion/submission index/timestamp period, Metal native handle accessors, bind group/layout, sampler, buffer, texture, shader, shader compilation info, pipeline bind-group-layout lookup, pipeline, query set, render bundle, and command creation, buffer mapping and mapped-range read/write, buffer/texture copy/clear commands, texture/buffer getters, debug markers/groups, immediate data, object labels, query resolution, timestamps, occlusion and pipeline-statistics query control, compute/render pass binding, compute/render pass encoding, direct/indirect/multi-draw submission, AddRef/release helpers, log callback/level configuration, and `wgpuGetVersion`.
- A Zero-facing compute call surface: `ComputeApi` mirrors `WGPUZeroComputeApi` as a table of 41 procedure pointers for instance/device setup, event pumping, queue writes/submission, compute pipeline creation, dispatch, buffer mapping/readback, and resource cleanup. `defaultComputeApi`, `computeApiProcCount`, and `computeApiReady` define the boundary for a C loader/shim or future Zero C-call support.
- A Zero-facing render call surface: `RenderApi` mirrors `WGPUZeroRenderApi` as a table of 37 procedure pointers for instance/device setup, offscreen texture creation, render pipeline creation, render pass encoding, texture-to-buffer readback, and resource cleanup. `defaultRenderApi`, `renderApiProcCount`, and `renderApiReady` define the render boundary.
- `include/wgpu_zero_shim.h` and `c/wgpu_zero_shim.c` provide the native loaders that fill these tables from linked `wgpu-native` symbols.

## Compute Shader Smoke Test

`examples/compute_shader.c` exercises the finalized compute API boundary through the C shim. It requests an adapter/device, pumps asynchronous callbacks with `wgpuInstanceProcessEvents`, uploads four `u32` values, dispatches a WGSL compute shader that doubles each value, copies the storage buffer to a readback buffer, maps it, and verifies `2 4 6 8`.

This is intentionally a C executable today because Zero `0.2.0` can parse the C ABI metadata but does not yet expose direct ergonomic calls into imported C functions. The `ComputeApi`/`WGPUZeroComputeApi` table is the stable handoff layer for a future Zero-callable wrapper or for a tiny native host that invokes Zero-managed data through these slots.

## Offscreen Cube Smoke Test

`examples/render_cube.c` exercises the render API boundary without requiring a window system. It creates a 64x64 `RGBA8Unorm` texture, builds a render pipeline, generates cube vertices in WGSL from `vertex_index`, draws 36 vertices, copies the texture into a readback buffer, maps it, and verifies that the frame contains a non-trivial number of colored pixels.

This proves the package can drive a real render pipeline through `wgpu-native` on the configured backend. Presenting a rotating cube in a window is the next layer on top: it requires adding surface creation/configuration/current-texture/present calls to a separate surface-capable API and binding a platform window provider.

Expand the facade by adding declarations to `include/wgpu_zero.h`, then mirror stable Zero-facing aliases or helpers in `src/lib.0`.

## Notes

`wgpu-native` is maintained by `gfx-rs` and publishes native WebGPU C bindings based on `webgpu.h` plus native extension declarations. This package intentionally keeps a local facade instead of importing upstream headers directly, because Zero's C importer currently works best with a narrow, explicit header.
