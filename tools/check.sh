#!/usr/bin/env sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
ZERO_BIN=${ZERO_BIN:-/home/ihasq/.zero/bin/zero}
CC=${CC:-cc}
ABI_BIN=${ABI_BIN:-/tmp/wgpu-zero-abi-layout}
COMPUTE_BIN=${COMPUTE_BIN:-/tmp/wgpu-zero-compute}
RENDER_BIN=${RENDER_BIN:-/tmp/wgpu-zero-render-cube}

cd "$ROOT_DIR"

"$ZERO_BIN" check .
"$ZERO_BIN" test .
"$ZERO_BIN" check examples/metadata.0
"$ZERO_BIN" graph --json . >/tmp/wgpu-zero-graph.json

tools/generate_wgpu_zero.py --check
tools/check_migration_audit.py
GENERATED_SMOKE=${GENERATED_SMOKE:-/tmp/wgpu-zero-generated-smoke.0}
{
  cat generated/lib.webgpu.generated.0
  cat generated/lib.wgpu_native.generated.0
  cat generated/lib.wgpu_zero.support.generated.0
  cat generated/lib.wgpu_zero.proc_tables.generated.0
  printf '%s\n' ''
  printf '%s\n' 'pub fn main(world: World) -> Void raises {'
  printf '%s\n' '    if nullHandle == 0_usize && textureUsageRenderAttachment() == 16_u64 && nativeTextureFormatP010() == 196616_u32 && instanceBackendPrimary() == 45_u64 && computeApiProcCount() == 41_usize && renderApiProcCount() == 37_usize {'
  printf '%s\n' '        check world.out.write("wgpu-zero generated metadata ok\n")'
  printf '%s\n' '    }'
  printf '%s\n' '}'
} >"$GENERATED_SMOKE"
"$ZERO_BIN" check "$GENERATED_SMOKE"

"$CC" -Iinclude -fsyntax-only c/wgpu_zero_shim.c
"$CC" -Iinclude -fsyntax-only examples/compute_shader.c
"$CC" -Iinclude -fsyntax-only examples/render_cube.c
"$CC" -Iinclude tests/abi_layout.c -o "$ABI_BIN"
"$ABI_BIN"

if [ -n "${WGPU_NATIVE_LIB_DIR:-}" ]; then
  NATIVE_LIB_DIR=$WGPU_NATIVE_LIB_DIR
elif [ -d /tmp/wgpu-native-v29/lib ]; then
  NATIVE_LIB_DIR=/tmp/wgpu-native-v29/lib
else
  NATIVE_LIB_DIR=
fi

if [ -n "$NATIVE_LIB_DIR" ]; then
  "$CC" -Iinclude c/wgpu_zero_shim.c examples/compute_shader.c \
    -L"$NATIVE_LIB_DIR" -Wl,-rpath,"$NATIVE_LIB_DIR" -lwgpu_native \
    -o "$COMPUTE_BIN"

  if [ -z "${VK_ICD_FILENAMES:-}" ] &&
     [ -f "$HOME/.local/share/wgpu-cpu-backend/lvp_icd.local.json" ]; then
    export VK_ICD_FILENAMES="$HOME/.local/share/wgpu-cpu-backend/lvp_icd.local.json"
  fi

  CPU_LIB_DIR="$HOME/.local/share/wgpu-cpu-backend/usr/lib/x86_64-linux-gnu"
  if [ -d "$CPU_LIB_DIR" ]; then
    export LD_LIBRARY_PATH="$NATIVE_LIB_DIR:$CPU_LIB_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
  else
    export LD_LIBRARY_PATH="$NATIVE_LIB_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
  fi
  export XDG_CACHE_HOME="${XDG_CACHE_HOME:-/tmp/wgpu-zero-cache}"

  "$COMPUTE_BIN"

  "$CC" -Iinclude c/wgpu_zero_shim.c examples/render_cube.c \
    -L"$NATIVE_LIB_DIR" -Wl,-rpath,"$NATIVE_LIB_DIR" -lwgpu_native \
    -o "$RENDER_BIN"
  "$RENDER_BIN"
else
  printf '%s\n' 'skipping native runs: set WGPU_NATIVE_LIB_DIR to a directory containing libwgpu_native.so'
fi
