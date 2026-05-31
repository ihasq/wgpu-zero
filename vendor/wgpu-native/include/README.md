# wgpu-native headers

This directory vendors the `wgpu-native` native extension header used by
`tools/generate_wgpu_zero.py`.

- Source: `gfx-rs/wgpu-native`
- Release tag: `v29.0.0.0`
- File: `webgpu/wgpu.h`

The standard WebGPU metadata is generated from `vendor/wgpu-native-meta`; this
header is used for native-only extension constants and flags not present in
`webgpu.yml`.
