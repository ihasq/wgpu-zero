# wgpu-zero

Zero bindings for the `wgpu-native` C ABI.

`wgpu-zero` is a thin package that lets Zero projects declare and audit a native WebGPU boundary through `wgpu-native`. It currently focuses on a compact, compiler-checkable ABI surface: handle aliases, common descriptor shapes, constants, flag helpers, and a small C facade for core `wgpu-native` entry points.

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
src/lib.0             Zero aliases, descriptor types, constants, helpers
src/main.0            Minimal package check entry point
examples/metadata.0   Standalone C import metadata smoke test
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
~/.zero/bin/zero check .
~/.zero/bin/zero test .
~/.zero/bin/zero check examples/metadata.0
~/.zero/bin/zero graph --json .
```

The graph output should include a `cImports` entry for `include/wgpu_zero.h`. It should also report the `wgpu_native` C library with `linkMode` set to `dynamic`.

## Current ABI Surface

The facade currently includes:

- Opaque handles for instance, adapter, device, queue, buffer, texture, texture view, shader module, and surface.
- `WGPUStringView`, `WGPUChainedStruct`, `WGPUInstanceDescriptor`, `WGPURequestAdapterOptions`, `WGPUBufferDescriptor`, and `WGPUInstanceExtras`.
- Log level, power preference, texture format, buffer usage, backend, and instance flag declarations.
- `wgpuCreateInstance`, release helpers, queue lookup, buffer creation/destruction, log-level configuration, and `wgpuGetVersion`.

Expand the facade by adding declarations to `include/wgpu_zero.h`, then mirror stable Zero-facing aliases or helpers in `src/lib.0`.

## Notes

`wgpu-native` is maintained by `gfx-rs` and publishes native WebGPU C bindings based on `webgpu.h` plus native extension declarations. This package intentionally keeps a local facade instead of importing upstream headers directly, because Zero's C importer currently works best with a narrow, explicit header.
