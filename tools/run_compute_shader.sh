#!/usr/bin/env sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
CC=${CC:-cc}
COMPUTE_BIN=${COMPUTE_BIN:-/tmp/wgpu-zero-compute}

if [ -n "${WGPU_NATIVE_LIB_DIR:-}" ]; then
  NATIVE_LIB_DIR=$WGPU_NATIVE_LIB_DIR
elif [ -d /tmp/wgpu-native-v29/lib ]; then
  NATIVE_LIB_DIR=/tmp/wgpu-native-v29/lib
else
  printf '%s\n' 'error: set WGPU_NATIVE_LIB_DIR to a directory containing libwgpu_native.so' >&2
  exit 1
fi

cd "$ROOT_DIR"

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
