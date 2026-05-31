#!/usr/bin/env python3
"""Generate Zero binding scaffolding from wgpu-native metadata.

This is the first migration step away from hand-maintained ABI mirrors.  It
currently emits the stable metadata layer: opaque handle aliases, standard
sentinel constants, enum declarations, bitflag helper functions, and a JSON
manifest.  Struct defaults and curated proc tables remain hand-reviewed until
the generated output fully matches the existing public API.
"""

from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
from pathlib import Path
from typing import Any

import yaml


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_META = ROOT / "vendor" / "wgpu-native-meta" / "webgpu.yml"
DEFAULT_TAG = ROOT / "vendor" / "wgpu-native-meta" / "wgpu-native-git-tag"
DEFAULT_OUT = ROOT / "generated"
DEFAULT_CURRENT_LIB = ROOT / "src" / "lib.0"
DEFAULT_PUBLIC_LIB = ROOT / "src" / "lib.0"
DEFAULT_NATIVE_HEADER = ROOT / "vendor" / "wgpu-native" / "include" / "webgpu" / "wgpu.h"
DEFAULT_WEBGPU_HEADER = ROOT / "vendor" / "wgpu-native" / "include" / "webgpu" / "webgpu.h"
DEFAULT_C_HEADER = ROOT / "include" / "wgpu_zero.h"
DEFAULT_C_SUPPORT_TYPES = ROOT / "include" / "wgpu_zero_support_types.h"
DEFAULT_C_PROC_TYPEDEFS = ROOT / "include" / "wgpu_zero_proc_typedefs.h"
DEFAULT_C_PROC_HEADER = ROOT / "include" / "wgpu_zero_proc_tables.h"
DEFAULT_C_FUNCTION_DECLS = ROOT / "include" / "wgpu_zero_function_decls.h"
DEFAULT_SHIM_HEADER = ROOT / "include" / "wgpu_zero_shim.h"
DEFAULT_SHIM_C = ROOT / "c" / "wgpu_zero_shim.c"
DEFAULT_C_PROC_LOADERS = ROOT / "c" / "wgpu_zero_proc_table_loaders.inc"

PROC_TABLES = {
    "ComputeApi": [
        "createInstance",
        "instanceRelease",
        "instanceProcessEvents",
        "instanceRequestAdapter",
        "instanceWaitAny",
        "adapterRequestDevice",
        "adapterRelease",
        "deviceGetQueue",
        "deviceCreateBuffer",
        "deviceCreateShaderModule",
        "deviceCreateBindGroupLayout",
        "deviceCreateBindGroup",
        "deviceCreatePipelineLayout",
        "deviceCreateComputePipeline",
        "deviceCreateCommandEncoder",
        "devicePoll",
        "deviceRelease",
        "queueWriteBuffer",
        "queueSubmit",
        "queueRelease",
        "bufferMapAsync",
        "bufferGetConstMappedRange",
        "bufferGetMappedRange",
        "bufferUnmap",
        "bufferRelease",
        "bindGroupLayoutRelease",
        "bindGroupRelease",
        "pipelineLayoutRelease",
        "computePipelineRelease",
        "commandEncoderBeginComputePass",
        "commandEncoderCopyBufferToBuffer",
        "commandEncoderFinish",
        "commandEncoderRelease",
        "computePassEncoderSetPipeline",
        "computePassEncoderSetBindGroup",
        "computePassEncoderDispatchWorkgroups",
        "computePassEncoderEnd",
        "computePassEncoderRelease",
        "commandBufferRelease",
        "shaderModuleRelease",
        "getVersion",
    ],
    "RenderApi": [
        "createInstance",
        "instanceRelease",
        "instanceProcessEvents",
        "instanceRequestAdapter",
        "adapterRequestDevice",
        "adapterRelease",
        "deviceGetQueue",
        "deviceCreateBuffer",
        "deviceCreateTexture",
        "textureCreateView",
        "deviceCreateShaderModule",
        "deviceCreatePipelineLayout",
        "deviceCreateRenderPipeline",
        "deviceCreateCommandEncoder",
        "devicePoll",
        "deviceRelease",
        "queueSubmit",
        "queueRelease",
        "bufferMapAsync",
        "bufferGetConstMappedRange",
        "bufferUnmap",
        "bufferRelease",
        "pipelineLayoutRelease",
        "renderPipelineRelease",
        "textureRelease",
        "textureViewRelease",
        "commandEncoderBeginRenderPass",
        "commandEncoderCopyTextureToBuffer",
        "commandEncoderFinish",
        "commandEncoderRelease",
        "renderPassEncoderSetPipeline",
        "renderPassEncoderDraw",
        "renderPassEncoderEnd",
        "renderPassEncoderRelease",
        "commandBufferRelease",
        "shaderModuleRelease",
        "getVersion",
    ],
}

PROC_TABLE_C_NAMES = {
    "ComputeApi": {
        "macro": "WGPU_ZERO_COMPUTE_API_PROC_COUNT",
        "c_struct": "WGPUZeroComputeApi",
        "count_fn": "wgpuZeroComputeApiProcCount",
        "clear_fn": "wgpuZeroComputeApiClear",
        "ready_fn": "wgpuZeroComputeApiReady",
        "load_fn": "wgpuZeroLoadComputeApi",
    },
    "RenderApi": {
        "macro": "WGPU_ZERO_RENDER_API_PROC_COUNT",
        "c_struct": "WGPUZeroRenderApi",
        "count_fn": "wgpuZeroRenderApiProcCount",
        "clear_fn": "wgpuZeroRenderApiClear",
        "ready_fn": "wgpuZeroRenderApiReady",
        "load_fn": "wgpuZeroLoadRenderApi",
    },
}

ZERO_RESERVED = {
    "and",
    "as",
    "break",
    "check",
    "else",
    "enum",
    "extern",
    "false",
    "fn",
    "for",
    "if",
    "in",
    "let",
    "null",
    "or",
    "pub",
    "raises",
    "return",
    "true",
    "type",
    "use",
    "while",
}

NATIVE_ENUMS = {
    "WGPULogLevel": ("LogLevel", "WGPULogLevel_"),
    "WGPUPipelineStatisticName": ("PipelineStatisticName", "WGPUPipelineStatisticName_"),
    "WGPUPolygonMode": ("PolygonMode", "WGPUPolygonMode_"),
}


def words(name: str) -> list[str]:
    return [part for part in re.split(r"[_\-\s]+", name) if part]


def normalize_token(token: str) -> str:
    token = re.sub(r"^([A-Za-z]+)(\d.*)$", r"\1_\2", token)
    token = token.replace("3_D", "3D")
    token = token.replace("2_D", "2D")
    token = token.replace("1_D", "1D")
    return token


def pascal_token(token: str) -> str:
    token = normalize_token(token)
    if not token:
        return token
    if "_" in token:
        return "".join(pascal_token(part) for part in token.split("_") if part)
    if token[0].isdigit():
        return token
    if token.isupper():
        return token
    return token[0].upper() + token[1:]


def pascal(name: str) -> str:
    return "".join(pascal_token(part) for part in words(name))


def lower_camel(name: str) -> str:
    parts = words(name)
    if not parts:
        return name
    first = normalize_token(parts[0])
    if "_" in first:
        split = [part for part in first.split("_") if part]
        return lower_camel("_".join(split + parts[1:]))
    if first[0].isdigit():
        out = "d" + first
    elif first.isupper():
        out = first.lower()
    else:
        out = first[0].lower() + first[1:]
    out += "".join(pascal_token(part) for part in parts[1:])
    if out in ZERO_RESERVED:
        out += "Value"
    return out


def zero_int(value: int, suffix: str) -> str:
    return f"{value}_{suffix}"


def constant_value(value: str) -> tuple[str, str]:
    if value == "uint32_max":
        return "u32", "4294967295_u32"
    if value == "uint64_max":
        return "u64", "18446744073709551615_u64"
    if value == "usize_max":
        return "usize", "18446744073709551615_usize"
    if value == "nan":
        return "f32", "0.0 / 0.0"
    raise ValueError(f"unsupported constant value: {value}")


def public_case_name(owner: str, raw_name: str) -> str:
    if owner == "optional_bool":
        names = {
            "false": "optionalFalse",
            "true": "optionalTrue",
            "undefined": "optionalUndefined",
        }
        if raw_name in names:
            return names[raw_name]
    if owner == "blend_factor" and raw_name == "constant":
        return "constantValue"
    if owner == "backend_type" and raw_name == "null":
        return "nullBackend"
    if owner == "backend_type" and raw_name in {"D3D11", "D3D12"}:
        return raw_name.lower()
    if owner in {"texture_dimension", "texture_view_dimension"}:
        dimensions = {
            "1D": "d1",
            "2D": "d2",
            "3D": "d3",
            "2D_array": "d2Array",
        }
        if raw_name in dimensions:
            return dimensions[raw_name]
    if owner == "texture_format":
        if raw_name.startswith("EAC_R11"):
            return "eacr11" + pascal(raw_name.removeprefix("EAC_R11"))
        if raw_name.startswith("EAC_RG11"):
            return "eacrg11" + pascal(raw_name.removeprefix("EAC_RG11"))
    if owner == "vertex_format" and raw_name in {"unorm10_10_10_2", "unorm10__10__10__2"}:
        return "unorm10_10_10_2"
    return lower_camel(raw_name)


def enum_entries(owner: str, entries: list[Any]) -> list[tuple[str, int]]:
    out: list[tuple[str, int]] = []
    next_value = 0
    for entry in entries:
        if entry is None:
            out.append(("undefined", next_value))
            next_value += 1
            continue
        name = public_case_name(owner, entry["name"])
        out.append((name, next_value))
        next_value += 1
    return out


ENUM_HELPER_PREFIXES = {
    "feature_name": "feature",
    "instance_feature_name": "instanceFeature",
    "wgsl_language_feature_name": "wgslFeature",
    "buffer_binding_type": "bufferBinding",
    "sampler_binding_type": "samplerBinding",
    "texture_sample_type": "textureSample",
    "surface_get_current_texture_status": "surfaceTextureStatus",
}


def enum_helper_prefix(owner: str) -> str:
    return ENUM_HELPER_PREFIXES.get(owner, ENUM_HELPER_PREFIXES.get(owner.lower(), lower_camel(owner)))


def enum_helper_suffix(owner: str, raw_name: str | None, public_name: str) -> str:
    if raw_name is None:
        return "Undefined"
    if owner == "backend_type" and raw_name == "null":
        return "Null"
    return pascal(raw_name)


def enum_helper_entries(owner: str, entries: list[Any]) -> list[tuple[str, int]]:
    out: list[tuple[str, int]] = []
    prefix = enum_helper_prefix(owner)
    for index, entry in enumerate(entries):
        raw_name = None if entry is None else entry["name"]
        public_name = "undefined" if entry is None else public_case_name(owner, raw_name)
        helper = prefix + enum_helper_suffix(owner, raw_name, public_name)
        out.append((helper, index))
    return out


def bitflag_entries(entries: list[dict[str, Any]]) -> list[tuple[str, int]]:
    values: dict[str, int] = {}
    out: list[tuple[str, int]] = []
    next_bit = 0
    for entry in entries:
        name = entry["name"]
        if "value_combination" in entry:
            value = 0
            for component in entry["value_combination"]:
                value |= values[component]
        elif name == "none":
            value = 0
        else:
            value = 1 << next_bit
            next_bit += 1
        values[name] = value
        out.append((lower_camel(name), value))
    return out


def singular(name: str) -> str:
    if name.endswith("ies"):
        return name[:-3] + "y"
    if name.endswith("s"):
        return name[:-1]
    return name


def callback_info_name(name: str) -> str:
    return pascal(name) + "CallbackInfo"


def zero_type(type_name: str, pointer: str | None = None) -> str:
    if type_name.startswith("array<"):
        return "usize"
    if pointer is not None:
        return "usize"
    primitives = {
        "bool": "Bool32",
        "uint16": "u16",
        "uint32": "u32",
        "uint64": "u64",
        "int32": "i32",
        "sint32": "i32",
        "usize": "usize",
        "float32": "f32",
        "nullable_float32": "f32",
        "float64": "f64",
        "float64_supertype": "f64",
        "c_void": "usize",
        "string_with_default_empty": "StringView",
        "nullable_string": "StringView",
        "out_string": "StringView",
    }
    if type_name in primitives:
        return primitives[type_name]
    if type_name.startswith("object."):
        return pascal(type_name.split(".", 1)[1])
    if type_name.startswith("enum."):
        return "u32"
    if type_name.startswith("bitflag."):
        return "Flags"
    if type_name.startswith("struct."):
        return pascal(type_name.split(".", 1)[1])
    if type_name.startswith("callback."):
        return callback_info_name(type_name.split(".", 1)[1])
    return "usize"


def default_expr(type_name: str, field_type: str, default: Any = None, pointer: str | None = None) -> str:
    if pointer is not None or type_name.startswith("array<"):
        return "nullHandle"
    if default is not None:
        if default is False:
            return "false32"
        if default is True:
            return "true32"
        if isinstance(default, int):
            suffix = {
                "u16": "u16",
                "u32": "u32",
                "u64": "u64",
                "usize": "usize",
                "Flags": "u64",
            }.get(field_type, "u32")
            if field_type == "i32":
                return str(default)
            return zero_int(default, suffix)
        if isinstance(default, float):
            return str(default)
        if isinstance(default, str):
            if default == "constant.query_set_index_undefined":
                return "querySetIndexUndefined()"
            if default.startswith("0x"):
                return f"{int(default, 16)}_u32"
            if default.startswith("constant."):
                return lower_camel(default.split(".", 1)[1])
            if type_name.startswith("bitflag."):
                return f"{lower_camel(type_name.split('.', 1)[1])}{pascal(default)}()"
            if type_name.startswith("enum."):
                return "0_u32"
    if field_type == "Bool32":
        return "false32"
    if field_type == "StringView":
        return "emptyStringView()"
    if field_type == "Flags":
        return "0_u64"
    if field_type == "u16":
        return "0_u16"
    if field_type == "u32":
        return "0_u32"
    if field_type == "u64":
        return "0_u64"
    if field_type == "usize":
        return "0_usize"
    if field_type == "i32":
        return "0"
    if field_type in {"f32", "f64"}:
        return "0.0"
    if type_name.startswith("object."):
        return "nullHandle"
    if type_name.startswith("struct."):
        return f"default{pascal(type_name.split('.', 1)[1])}()"
    if type_name.startswith("callback."):
        return f"default{callback_info_name(type_name.split('.', 1)[1])}()"
    return "nullHandle"


def generated_field_name(struct_name: str, member_name: str) -> str:
    if member_name == "type":
        return {
            "buffer_binding_layout": "bindingType",
            "sampler_binding_layout": "bindingType",
            "compilation_message": "messageType",
            "query_set_descriptor": "queryType",
        }.get(struct_name, "typeValue")
    return lower_camel(member_name)


def struct_fields(struct: dict[str, Any]) -> list[tuple[str, str, str]]:
    fields: list[tuple[str, str, str]] = []
    struct_type = struct.get("type")
    if struct_type in {"extensible", "extensible_callback_arg"}:
        fields.append(("nextInChain", "usize", "nullHandle"))
    elif struct_type == "extension":
        fields.append(("chain", "ChainedStruct", "chainedStruct(nullHandle, 0_u32)"))

    for member in struct.get("members", []):
        raw_type = member["type"]
        pointer = member.get("pointer")
        default = member.get("default")
        if raw_type.startswith("array<"):
            name = generated_field_name(struct["name"], member["name"])
            fields.append((generated_field_name(struct["name"], singular(member["name"])) + "Count", "usize", "0_usize"))
            fields.append((name, "usize", "nullHandle"))
            continue
        field_type = zero_type(raw_type, pointer)
        fields.append(
            (
                generated_field_name(struct["name"], member["name"]),
                field_type,
                default_expr(raw_type, field_type, default, pointer),
            )
        )
    return fields


def render_callback_info(callbacks: list[dict[str, Any]]) -> list[str]:
    lines: list[str] = []
    for callback in callbacks:
        name = callback_info_name(callback["name"])
        lines.append(f"pub type {name} {{")
        lines.append("    nextInChain: usize,")
        if callback.get("style") == "callback_mode":
            lines.append("    mode: u32,")
        lines.append("    callback: usize,")
        lines.append("    userdata1: usize,")
        lines.append("    userdata2: usize,")
        lines.append("}")
        lines.append("")
        lines.append(f"pub fn default{name}() -> {name} {{")
        if callback.get("style") == "callback_mode":
            lines.append(
                f"    return {name} {{ nextInChain: nullHandle, mode: 0_u32, callback: nullHandle, userdata1: nullHandle, userdata2: nullHandle }}"
            )
        else:
            lines.append(
                f"    return {name} {{ nextInChain: nullHandle, callback: nullHandle, userdata1: nullHandle, userdata2: nullHandle }}"
            )
        lines.append("}")
        lines.append("")
    return lines


def render_structs(structs: list[dict[str, Any]]) -> list[str]:
    lines: list[str] = [
        "pub type StringView {",
        "    data: usize,",
        "    length: usize,",
        "}",
        "",
        "pub type ChainedStruct {",
        "    next: usize,",
        "    sType: u32,",
        "}",
        "",
        "pub fn emptyStringView() -> StringView {",
        "    return StringView { data: nullHandle, length: strlen }",
        "}",
        "",
        "pub fn chainedStruct(next: usize, sType: u32) -> ChainedStruct {",
        "    return ChainedStruct { next: next, sType: sType }",
        "}",
        "",
    ]
    for struct in structs:
        name = pascal(struct["name"])
        fields = struct_fields(struct)
        lines.append(f"pub type {name} {{")
        for field_name, field_type, _default in fields:
            lines.append(f"    {field_name}: {field_type},")
        lines.append("}")
        lines.append("")
    for struct in structs:
        name = pascal(struct["name"])
        fields = struct_fields(struct)
        values = ", ".join(f"{field_name}: {default}" for field_name, _field_type, default in fields)
        lines.append(f"pub fn default{name}() -> {name} {{")
        lines.append(f"    return {name} {{ {values} }}")
        lines.append("}")
        lines.append("")
    return lines


def render_standard_stype_helpers(header: Path) -> list[str]:
    if not header.exists():
        return []
    text = strip_c_comments(header.read_text())
    match = re.search(r"typedef enum WGPUSType\s*\{(.*?)\}\s*WGPUSType", text, re.S)
    if match is None:
        return []
    known: dict[str, int] = {}
    helpers: list[tuple[str, int]] = []
    for c_name, expr in re.findall(r"\b(WGPUSType_\w+)\s*=\s*([^,\n]+)", match.group(1)):
        if c_name.endswith("Force32"):
            continue
        value = eval_c_expr(expr, known)
        known[c_name] = value
        helper = lower_camel(c_name.removeprefix("WGPUSType_")) + "SType"
        helpers.append((helper, value))
    lines: list[str] = []
    for helper, value in helpers:
        lines.append(f"pub fn {helper}() -> u32 {{")
        lines.append(f"    return {value}_u32")
        lines.append("}")
        lines.append("")
    return lines


def render_zero(data: dict[str, Any], tag: str, webgpu_header: Path) -> str:
    lines: list[str] = [
        "// @generated by tools/generate_wgpu_zero.py; do not edit by hand.",
        f"// source: wgpu-native {tag} wgpu-native-meta/webgpu.yml",
        "// phase: standard metadata public API fragment.",
        "",
        "pub alias Handle = usize",
        "pub alias Flags = u64",
        "pub alias Bool32 = u32",
        "pub alias FutureId = u64",
        "pub alias SubmissionIndex = u64",
        "pub alias Proc = usize",
        "",
        "pub const false32: Bool32 = 0_u32",
        "pub const true32: Bool32 = 1_u32",
        "pub const nullHandle: Handle = 0_usize",
    ]

    for constant in data.get("constants", []):
        if constant["name"] == "query_set_index_undefined":
            continue
        typ, value = constant_value(constant["value"])
        lines.append(f"pub const {lower_camel(constant['name'])}: {typ} = {value}")
    lines.append("")
    lines.append("pub fn querySetIndexUndefined() -> u32 {")
    lines.append("    return limitU32Undefined")
    lines.append("}")
    lines.append("")

    for obj in data.get("objects", []):
        lines.append(f"pub alias {pascal(obj['name'])} = Handle")
    lines.append("")

    for enum in data.get("enums", []):
        lines.append(f"pub enum {pascal(enum['name'])} : u32 {{")
        for name, _value in enum_entries(enum["name"], enum.get("entries", [])):
            lines.append(f"    {name},")
        lines.append("}")
        lines.append("")

    for flags in data.get("bitflags", []):
        prefix = lower_camel(flags["name"])
        for name, value in bitflag_entries(flags.get("entries", [])):
            lines.append(f"pub fn {prefix}{pascal(name)}() -> Flags {{")
            lines.append(f"    return {zero_int(value, 'u64')}")
            lines.append("}")
            lines.append("")

    generated_helpers: set[str] = set()
    for enum in data.get("enums", []):
        for helper, value in enum_helper_entries(enum["name"], enum.get("entries", [])):
            if helper in generated_helpers:
                continue
            generated_helpers.add(helper)
            lines.append(f"pub fn {helper}() -> u32 {{")
            lines.append(f"    return {zero_int(value, 'u32')}")
            lines.append("}")
            lines.append("")

    lines.extend(render_callback_info(data.get("callbacks", [])))
    lines.extend(render_structs(data.get("structs", [])))
    lines.extend(render_standard_stype_helpers(webgpu_header))

    return "\n".join(lines).rstrip() + "\n"


def lower_initial(name: str) -> str:
    return name[0].lower() + name[1:]


def c_proc_typedef(field_name: str) -> str:
    return "WGPUProc" + pascal(field_name)


def c_proc_symbol(field_name: str) -> str:
    return "wgpu" + pascal(field_name)


def render_proc_tables(tag: str) -> str:
    lines = [
        "// @generated by tools/generate_wgpu_zero.py; do not edit by hand.",
        f"// source: wgpu-zero curated proc table set for wgpu-native {tag}",
        "// phase: Zero proc table public API fragment.",
        "",
        "pub fn isProcPresent(proc: Proc) -> Bool {",
        "    return proc != nullHandle",
        "}",
        "",
    ]
    for table_name, fields in PROC_TABLES.items():
        lines.append(f"pub type {table_name} {{")
        for field in fields:
            lines.append(f"    {field}: Proc,")
        lines.append("}")
        lines.append("")

    for table_name, fields in PROC_TABLES.items():
        values = ", ".join(f"{field}: nullHandle" for field in fields)
        prefix = lower_initial(table_name)
        lines.append(f"pub fn default{table_name}() -> {table_name} {{")
        lines.append(f"    return {table_name} {{ {values} }}")
        lines.append("}")
        lines.append("")
        lines.append(f"pub fn {prefix}ProcCount() -> usize {{")
        lines.append(f"    return {len(fields)}_usize")
        lines.append("}")
        lines.append("")
        ready = " && ".join(f"isProcPresent(api.{field})" for field in fields)
        lines.append(f"pub fn {prefix}Ready(api: {table_name}) -> Bool {{")
        lines.append(f"    return {ready}")
        lines.append("}")
        lines.append("")
    return "\n".join(lines).rstrip() + "\n"


def render_zero_support(tag: str) -> str:
    lines = [
        "// @generated by tools/generate_wgpu_zero.py; do not edit by hand.",
        f"// source: wgpu-zero support surface for wgpu-native {tag}",
        "// phase: local support types required by the current facade.",
        "",
        "pub type CallbackInfo {",
        "    nextInChain: usize,",
        "    mode: u32,",
        "    callback: usize,",
        "    userdata1: usize,",
        "    userdata2: usize,",
        "}",
        "",
        "pub fn defaultCallbackInfo() -> CallbackInfo {",
        "    return CallbackInfo { nextInChain: nullHandle, mode: 0_u32, callback: nullHandle, userdata1: nullHandle, userdata2: nullHandle }",
        "}",
        "",
        "pub type ImageSubresourceRange {",
        "    aspect: u32,",
        "    baseMipLevel: u32,",
        "    mipLevelCount: u32,",
        "    baseArrayLayer: u32,",
        "    arrayLayerCount: u32,",
        "}",
        "",
        "pub fn defaultImageSubresourceRange() -> ImageSubresourceRange {",
        "    return ImageSubresourceRange { aspect: 1_u32, baseMipLevel: 0_u32, mipLevelCount: limitU32Undefined, baseArrayLayer: 0_u32, arrayLayerCount: limitU32Undefined }",
        "}",
        "",
        "pub fn stencilReferenceDefault() -> u32 {",
        "    return 0_u32",
        "}",
        "",
        "pub fn wgslFeatureLinearIndexing() -> u32 {",
        "    return 10_u32",
        "}",
        "",
    ]
    return "\n".join(lines).rstrip() + "\n"


def render_proc_table_manifest(tag: str) -> str:
    tables = {}
    for table_name, fields in PROC_TABLES.items():
        c_names = PROC_TABLE_C_NAMES[table_name]
        tables[table_name] = {
            "slots": [
                {
                    "name": field,
                    "zeroType": "Proc",
                    "cType": c_proc_typedef(field),
                    "symbol": c_proc_symbol(field),
                }
                for field in fields
            ],
            **c_names,
        }
    manifest = {
        "schema": 1,
        "sourceTag": tag,
        "tables": tables,
    }
    return json.dumps(manifest, indent=2, sort_keys=True) + "\n"


def render_c_proc_table_header(tag: str) -> str:
    lines = [
        "/* @generated by tools/generate_wgpu_zero.py; do not edit by hand. */",
        f"/* source: wgpu-zero curated proc table set for wgpu-native {tag} */",
        "#ifndef WGPU_ZERO_PROC_TABLES_H_",
        "#define WGPU_ZERO_PROC_TABLES_H_",
        "",
        "/* Included by wgpu_zero.h after WGPUProc* typedef declarations. */",
        "",
    ]
    for table_name, fields in PROC_TABLES.items():
        c_names = PROC_TABLE_C_NAMES[table_name]
        lines.append(f"typedef struct {c_names['c_struct']} {{")
        for field in fields:
            lines.append(f"  {c_proc_typedef(field)} {field};")
        lines.append(f"}} {c_names['c_struct']};")
        lines.append("")
    lines.append("#endif")
    return "\n".join(lines).rstrip() + "\n"


def render_public_lib(
    generated_zero: str,
    generated_native: str,
    generated_support: str,
    generated_proc: str,
) -> str:
    fragments = [
        'extern c "include/wgpu_zero.h" as wgpu_native',
        generated_zero.rstrip(),
        generated_native.rstrip(),
        generated_support.rstrip(),
        generated_proc.rstrip(),
    ]
    return "\n\n".join(fragments).rstrip() + "\n"


def render_c_support_types_header(tag: str) -> str:
    lines = [
        "/* @generated by tools/generate_wgpu_zero.py; do not edit by hand. */",
        f"/* source: wgpu-zero support surface for wgpu-native {tag} */",
        "#ifndef WGPU_ZERO_SUPPORT_TYPES_H_",
        "#define WGPU_ZERO_SUPPORT_TYPES_H_",
        "",
        "/* Included by wgpu_zero.h after WGPUTextureViewDescriptor. */",
        "",
        "typedef struct WGPUImageSubresourceRange {",
        "  WGPUTextureAspect aspect;",
        "  uint32_t baseMipLevel;",
        "  uint32_t mipLevelCount;",
        "  uint32_t baseArrayLayer;",
        "  uint32_t arrayLayerCount;",
        "} WGPUImageSubresourceRange;",
        "",
        "#endif",
    ]
    return "\n".join(lines).rstrip() + "\n"


def proc_typedef_name_from_symbol(symbol: str) -> str:
    return "WGPUProc" + symbol.removeprefix("wgpu")


def parse_standard_proc_typedefs(header: Path) -> dict[str, str]:
    if not header.exists():
        return {}
    text = header.read_text()
    pattern = re.compile(
        r"^\s*typedef\s+([^;\n]*\(\*\s*(WGPUProc\w+)\s*\)\s*\([^;\n]*\))\s*WGPU_FUNCTION_ATTRIBUTE\s*;",
        re.M,
    )
    typedefs: dict[str, str] = {}
    for declaration, name in pattern.findall(text):
        if name == "WGPUProc":
            continue
        typedefs[name] = " ".join(declaration.split())
    return typedefs


def parse_native_proc_typedefs(header: Path) -> dict[str, str]:
    if not header.exists():
        return {}
    text = strip_c_comments(header.read_text())
    typedefs: dict[str, str] = {}
    pattern = re.compile(r"^\s*([A-Za-z_][^;{}]*?\bwgpu\w+\s*\([^;{}]*\))\s*;", re.M)
    for prototype in pattern.findall(text):
        match = re.match(r"(.+?)(wgpu\w+)\s*\((.*)\)$", " ".join(prototype.split()))
        if match is None:
            continue
        return_type, symbol, args = match.groups()
        name = proc_typedef_name_from_symbol(symbol)
        return_type = return_type.strip()
        args = args.strip()
        typedefs[name] = f"{return_type} (*{name})({args})"
    return typedefs


def render_c_proc_typedef_header(webgpu_header: Path, native_header: Path, tag: str) -> str:
    typedefs = parse_standard_proc_typedefs(webgpu_header)
    typedefs.update(parse_native_proc_typedefs(native_header))
    ordered_names: list[str] = []
    for source in (parse_standard_proc_typedefs(webgpu_header), parse_native_proc_typedefs(native_header)):
        for name in source:
            if name not in ordered_names:
                ordered_names.append(name)
    lines = [
        "/* @generated by tools/generate_wgpu_zero.py; do not edit by hand. */",
        f"/* source: wgpu-native {tag} include/webgpu/webgpu.h and include/webgpu/wgpu.h */",
        "#ifndef WGPU_ZERO_PROC_TYPEDEFS_H_",
        "#define WGPU_ZERO_PROC_TYPEDEFS_H_",
        "",
        "/* Included by wgpu_zero.h after all WGPU handle and descriptor declarations. */",
        "",
    ]
    for name in ordered_names:
        lines.append(f"typedef {typedefs[name]};")
    lines.append("")
    lines.append("#endif")
    return "\n".join(lines).rstrip() + "\n"


def parse_standard_function_decls(header: Path) -> dict[str, str]:
    if not header.exists():
        return {}
    text = header.read_text()
    pattern = re.compile(
        r"^\s*WGPU_EXPORT\s+([^;\n]*?\b(wgpu\w+)\s*\([^;\n]*\))\s*WGPU_FUNCTION_ATTRIBUTE\s*;",
        re.M,
    )
    decls: dict[str, str] = {}
    for declaration, symbol in pattern.findall(text):
        decls[symbol] = " ".join(declaration.split())
    return decls


def parse_native_function_decls(header: Path) -> dict[str, str]:
    if not header.exists():
        return {}
    text = strip_c_comments(header.read_text())
    pattern = re.compile(r"^\s*([A-Za-z_][^;{}]*?\b(wgpu\w+)\s*\([^;{}]*\))\s*;", re.M)
    decls: dict[str, str] = {}
    for declaration, symbol in pattern.findall(text):
        decls[symbol] = " ".join(declaration.split())
    return decls


def render_c_function_decl_header(webgpu_header: Path, native_header: Path, tag: str) -> str:
    decls = parse_standard_function_decls(webgpu_header)
    decls.update(parse_native_function_decls(native_header))
    ordered_symbols: list[str] = []
    for source in (parse_standard_function_decls(webgpu_header), parse_native_function_decls(native_header)):
        for symbol in source:
            if symbol not in ordered_symbols:
                ordered_symbols.append(symbol)
    lines = [
        "/* @generated by tools/generate_wgpu_zero.py; do not edit by hand. */",
        f"/* source: wgpu-native {tag} include/webgpu/webgpu.h and include/webgpu/wgpu.h */",
        "#ifndef WGPU_ZERO_FUNCTION_DECLS_H_",
        "#define WGPU_ZERO_FUNCTION_DECLS_H_",
        "",
        "/* Included by wgpu_zero.h after all WGPU type declarations. */",
        "",
    ]
    for symbol in ordered_symbols:
        lines.append(f"{decls[symbol]};")
    lines.append("")
    lines.append("#endif")
    return "\n".join(lines).rstrip() + "\n"


def render_c_proc_table_loaders(tag: str) -> str:
    lines = [
        "/* @generated by tools/generate_wgpu_zero.py; do not edit by hand. */",
        f"/* source: wgpu-zero curated proc table set for wgpu-native {tag} */",
        "",
    ]
    for table_name, fields in PROC_TABLES.items():
        c_names = PROC_TABLE_C_NAMES[table_name]
        lines.append(f"uint32_t {c_names['count_fn']}(void) {{")
        lines.append(f"  return {c_names['macro']};")
        lines.append("}")
        lines.append("")
        lines.append(f"void {c_names['clear_fn']}({c_names['c_struct']} *api) {{")
        lines.append("  if (api != NULL) {")
        lines.append("    memset(api, 0, sizeof(*api));")
        lines.append("  }")
        lines.append("}")
        lines.append("")
        lines.append(f"WGPUBool {c_names['ready_fn']}({c_names['c_struct']} const *api) {{")
        lines.append("  if (api == NULL) {")
        lines.append("    return WGPU_FALSE;")
        lines.append("  }")
        lines.append("")
        for i, field in enumerate(fields):
            prefix = "  return " if i == 0 else "         "
            suffix = ";" if i == len(fields) - 1 else " &&"
            lines.append(f"{prefix}api->{field} != NULL{suffix}")
        lines.append("}")
        lines.append("")
        lines.append(f"WGPUBool {c_names['load_fn']}({c_names['c_struct']} *api) {{")
        lines.append("  if (api == NULL) {")
        lines.append("    return WGPU_FALSE;")
        lines.append("  }")
        lines.append("")
        lines.append(f"  {c_names['clear_fn']}(api);")
        lines.append("")
        for field in fields:
            lines.append(f"  api->{field} = {c_proc_symbol(field)};")
        lines.append("")
        lines.append(f"  return {c_names['ready_fn']}(api);")
        lines.append("}")
        lines.append("")
    return "\n".join(lines).rstrip() + "\n"


def render_manifest(data: dict[str, Any], tag: str, native_header: Path) -> str:
    objects = data.get("objects", [])
    methods = sum(len(obj.get("methods", [])) for obj in objects)
    native_structs = parse_native_structs(strip_c_comments(native_header.read_text()))
    manifest = {
        "schema": 1,
        "source": {
            "name": data.get("name"),
            "wgpuNativeTag": tag,
            "metadata": "vendor/wgpu-native-meta/webgpu.yml",
            "nativeHeader": "vendor/wgpu-native/include/webgpu/wgpu.h",
        },
        "counts": {
            "constants": len(data.get("constants", [])),
            "enums": len(data.get("enums", [])),
            "bitflags": len(data.get("bitflags", [])),
            "structs": len(data.get("structs", [])),
            "callbacks": len(data.get("callbacks", [])),
            "functions": len(data.get("functions", [])),
            "objects": len(objects),
            "objectMethods": methods,
            "nativeStructs": len(native_structs),
            "supportStructs": 2,
            "procTables": len(PROC_TABLES),
            "procTableSlots": sum(len(fields) for fields in PROC_TABLES.values()),
        },
        "phase": {
            "generatedZero": "src/lib.0, metadata fragments, native extension fragments, support structs, Zero proc tables, C support types, C proc typedefs, C function declarations, and C proc table loaders",
            "authoritativeLib": "generated from tools/generate_wgpu_zero.py",
            "remainingManualSurfaces": [],
        },
    }
    return json.dumps(manifest, indent=2, sort_keys=True) + "\n"


def eval_c_expr(expr: str, known: dict[str, int]) -> int:
    expr = expr.strip().rstrip(",")
    expr = re.sub(r"/\*.*?\*/", "", expr)
    expr = expr.replace("UINT64_C", "")
    expr = expr.replace("UINT32_C", "")
    expr = expr.replace("(", " ( ").replace(")", " ) ")
    tokens = re.findall(r"0x[0-9A-Fa-f]+|\d+|[A-Za-z_][A-Za-z0-9_]*|<<|\||\(|\)", expr)
    converted: list[str] = []
    for token in tokens:
        if token in {"<<", "|", "(", ")"}:
            converted.append(token)
        elif re.match(r"0x[0-9A-Fa-f]+|\d+", token):
            converted.append(token)
        elif token in known:
            converted.append(str(known[token]))
        else:
            raise ValueError(f"unknown C expression token {token!r} in {expr!r}")
    return int(eval(" ".join(converted), {"__builtins__": {}}, {}))


def native_helper_name(c_name: str) -> str:
    if c_name.startswith("WGPUGles3MinorVersion_Version"):
        return "gles3MinorVersion" + c_name.rsplit("Version", 1)[1]
    if c_name.startswith("WGPUDxcMaxShaderModel_V"):
        suffix = c_name.removeprefix("WGPUDxcMaxShaderModel_V").replace("_", "_")
        return "dxcMaxShaderModelV" + suffix
    prefixes = [
        ("WGPUSType_", ""),
        ("WGPUNativeFeature_", "nativeFeature"),
        ("WGPUSurfaceGetCurrentTextureStatus_", "surfaceTextureStatusNative"),
        ("WGPUNativeQueryType_", "nativeQueryType"),
        ("WGPUNativeTextureFormat_", "nativeTextureFormat"),
        ("WGPUInstanceBackend_", "instanceBackend"),
        ("WGPUInstanceFlag_", "instanceFlag"),
        ("WGPULogLevel_", "logLevel"),
        ("WGPUDx12Compiler_", "dx12Compiler"),
        ("WGPUGles3MinorVersion_", "gles3MinorVersion"),
        ("WGPUPipelineStatisticName_", "pipelineStatistic"),
        ("WGPUDxcMaxShaderModel_", "dxcMaxShaderModel"),
        ("WGPUGLFenceBehaviour_", "glFenceBehaviour"),
        ("WGPUDx12SwapchainKind_", "dx12SwapchainKind"),
        ("WGPUNativeDisplayHandleType_", "nativeDisplayHandleType"),
        ("WGPUPolygonMode_", "polygonMode"),
    ]
    for prefix, helper_prefix in prefixes:
        if c_name.startswith(prefix):
            suffix = c_name.removeprefix(prefix)
            if helper_prefix == "":
                return lower_camel(suffix) + "SType"
            return helper_prefix + pascal(suffix)
    return lower_camel(c_name)


def zero_native_struct_name(c_name: str) -> str:
    if c_name.startswith("WGPU"):
        return c_name.removeprefix("WGPU")
    return c_name


def strip_c_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//.*", "", text)
    return text


def parse_native_structs(text: str) -> list[dict[str, Any]]:
    structs: list[dict[str, Any]] = []
    struct_re = re.compile(
        r"typedef struct\s+(WGPU\w+)\s*\{(.*?)\}\s*(WGPU\w+)\s*(?:WGPU_STRUCTURE_ATTRIBUTE)?\s*;",
        re.S,
    )
    c_structs = struct_re.findall(text)
    native_struct_names = {zero_native_struct_name(typedef_name) for _declared, _body, typedef_name in c_structs}
    for declared_name, body, typedef_name in c_structs:
        if declared_name != typedef_name:
            continue
        name = zero_native_struct_name(typedef_name)
        if name == "NativeDisplayHandle":
            structs.append(
                {
                    "name": name,
                    "fields": [
                        ("handleType", "u32", "nativeDisplayHandleTypeNone()"),
                        ("padding", "u32", "0_u32"),
                        ("data0", "u64", "0_u64"),
                        ("data1", "u64", "0_u64"),
                    ],
                }
            )
            continue

        fields: list[tuple[str, str, str]] = []
        for raw_field in body.split(";"):
            field = " ".join(raw_field.split())
            if not field or "{" in field or "}" in field:
                continue
            parsed = parse_native_field(field, native_struct_names)
            if parsed is None:
                continue
            field_name, field_type, pointer = parsed
            fields.append(
                (
                    field_name,
                    field_type,
                    native_default_expr(name, field_name, field_type, pointer),
                )
            )
        structs.append({"name": name, "fields": fields})
    return structs


def parse_native_enums(text: str) -> list[dict[str, Any]]:
    enums: list[dict[str, Any]] = []
    enum_re = re.compile(r"typedef enum\s+(WGPU\w+)\s*\{(.*?)\}\s*\w+\s*(?:WGPU_ENUM_ATTRIBUTE)?\s*;", re.S)
    value_re = re.compile(r"\b(WGPU\w+)\s*=")
    for c_name, body in enum_re.findall(text):
        if c_name not in NATIVE_ENUMS:
            continue
        zero_name, prefix = NATIVE_ENUMS[c_name]
        entries: list[str] = []
        for value_name in value_re.findall(body):
            if value_name.endswith("_Force32") or value_name.endswith("Force32"):
                continue
            if not value_name.startswith(prefix):
                continue
            entries.append(lower_camel(value_name.removeprefix(prefix)))
        enums.append({"name": zero_name, "entries": entries})
    return enums


def render_native_enums(enums: list[dict[str, Any]]) -> list[str]:
    lines: list[str] = []
    for enum in enums:
        lines.append(f"pub enum {enum['name']} : u32 {{")
        for entry in enum["entries"]:
            lines.append(f"    {entry},")
        lines.append("}")
        lines.append("")
    return lines


def parse_native_field(
    field: str, native_struct_names: set[str]
) -> tuple[str, str, bool] | None:
    field = field.replace("WGPU_NULLABLE", " ")
    field = field.replace("*", " * ")
    tokens = [token for token in field.split() if token]
    if not tokens:
        return None
    field_name = tokens[-1]
    pointer = "*" in tokens
    type_tokens = [
        token
        for token in tokens[:-1]
        if token not in {"*", "const", "volatile", "struct"}
    ]
    if not type_tokens:
        return None
    c_type = " ".join(type_tokens)
    return lower_camel(field_name), native_zero_type(c_type, pointer, native_struct_names), pointer


def native_zero_type(c_type: str, pointer: bool, native_struct_names: set[str]) -> str:
    if pointer:
        return "usize"
    primitives = {
        "void": "usize",
        "size_t": "usize",
        "uint8_t": "u8",
        "uint16_t": "u16",
        "uint32_t": "u32",
        "uint64_t": "u64",
        "int": "i32",
        "float": "f32",
        "double": "f64",
        "WGPUBool": "Bool32",
        "WGPUFlags": "Flags",
        "WGPUInstanceBackend": "Flags",
        "WGPUInstanceFlag": "Flags",
        "WGPUShaderStage": "Flags",
        "WGPUStringView": "StringView",
        "WGPUChainedStruct": "ChainedStruct",
        "WGPUSubmissionIndex": "SubmissionIndex",
    }
    if c_type in primitives:
        return primitives[c_type]
    if c_type.startswith("WGPU"):
        name = zero_native_struct_name(c_type)
        if name in native_struct_names:
            return name
        return "u32"
    return "usize"


NATIVE_STYPE_DEFAULTS = {
    "DeviceExtras": "deviceExtrasSType()",
    "NativeLimits": "nativeLimitsSType()",
    "PipelineLayoutExtras": "pipelineLayoutExtrasSType()",
    "ShaderSourceGLSL": "shaderSourceGLSLSType()",
    "InstanceExtras": "instanceExtrasSType()",
    "BindGroupEntryExtras": "bindGroupEntryExtrasSType()",
    "BindGroupLayoutEntryExtras": "bindGroupLayoutEntryExtrasSType()",
    "QuerySetDescriptorExtras": "querySetDescriptorExtrasSType()",
    "SurfaceConfigurationExtras": "surfaceConfigurationExtrasSType()",
    "SurfaceSourceSwapChainPanel": "surfaceSourceSwapChainPanelSType()",
    "PrimitiveStateExtras": "primitiveStateExtrasSType()",
}

LEGACY_NATIVE_U32_HELPERS = {
    "nativeFeatureClearTexture": 196630,
    "nativeFeatureMultiview": 196632,
    "nativeFeatureShaderFloat32Atomic": 196647,
    "nativeFeatureTextureAtomic": 196648,
    "nativeFeatureTextureFormatP010": 196649,
    "nativeFeaturePipelineCache": 196651,
    "nativeFeatureShaderInt64AtomicMinMax": 196652,
    "nativeFeatureShaderInt64AtomicAllOps": 196653,
    "nativeFeatureTextureInt64Atomic": 196656,
    "nativeFeatureShaderBarycentrics": 196663,
    "nativeFeatureSelectiveMultiview": 196664,
    "nativeFeatureMultisampleArray": 196666,
    "nativeFeatureCooperativeMatrix": 196667,
    "nativeFeatureShaderPerVertex": 196668,
    "nativeFeatureShaderDrawIndex": 196669,
    "nativeFeatureAccelerationStructureBindingArray": 196670,
    "nativeFeatureMemoryDecorationCoherent": 196671,
    "nativeFeatureMemoryDecorationVolatile": 196672,
}


def native_default_expr(
    struct_name: str, field_name: str, field_type: str, pointer: bool
) -> str:
    if field_name == "chain" and field_type == "ChainedStruct":
        s_type = NATIVE_STYPE_DEFAULTS.get(struct_name, "0_u32")
        return f"chainedStruct(nullHandle, {s_type})"
    if field_name == "nextInChain":
        return "nullHandle"
    if pointer:
        return "nullHandle"
    if struct_name == "NativeLimits" and field_name in {
        "maxImmediateSize",
        "maxBindingArrayElementsPerShaderStage",
    }:
        return "0_u32"
    if struct_name == "NativeLimits" and field_name == "maxNonSamplerBindings":
        return "1000000_u32"
    if struct_name == "SurfaceConfigurationExtras" and field_name == "desiredMaximumFrameLatency":
        return "2_u32"
    if struct_name == "PrimitiveStateExtras" and field_name == "polygonMode":
        return "polygonModeFill()"
    if field_type == "Bool32":
        return "false32"
    if field_type == "StringView":
        return "emptyStringView()"
    if field_type == "Flags":
        return "0_u64"
    if field_type == "u8":
        return "0_u8"
    if field_type == "u16":
        return "0_u16"
    if field_type == "u32":
        return "0_u32"
    if field_type == "u64":
        return "0_u64"
    if field_type == "usize":
        return "0_usize"
    if field_type == "i32":
        return "0"
    if field_type in {"f32", "f64"}:
        return "0.0"
    return f"default{field_type}()"


def render_native_structs(structs: list[dict[str, Any]]) -> list[str]:
    lines: list[str] = []
    for struct in structs:
        lines.append(f"pub type {struct['name']} {{")
        for field_name, field_type, _default in struct["fields"]:
            lines.append(f"    {field_name}: {field_type},")
        lines.append("}")
        lines.append("")
    for struct in structs:
        values = ", ".join(
            f"{field_name}: {default}" for field_name, _field_type, default in struct["fields"]
        )
        lines.append(f"pub fn default{struct['name']}() -> {struct['name']} {{")
        lines.append(f"    return {struct['name']} {{ {values} }}")
        lines.append("}")
        lines.append("")
    return lines


def render_native_overlay(header: Path, tag: str) -> str:
    text = strip_c_comments(header.read_text())
    lines = [
        "// @generated by tools/generate_wgpu_zero.py; do not edit by hand.",
        f"// source: wgpu-native {tag} include/webgpu/wgpu.h",
        "// phase: native constants and extension structs public API fragment.",
        "",
    ]
    lines.extend(render_native_enums(parse_native_enums(text)))
    known: dict[str, int] = {}
    entries: list[tuple[str, int, str]] = []

    enum_re = re.compile(r"typedef enum\s+\w+\s*\{(.*?)\}\s*\w+\s*;", re.S)
    const_re = re.compile(
        r"static const\s+(WGPU\w+)\s+(WGPU\w+)\s*=\s*(.*?);",
        re.S,
    )
    enum_value_re = re.compile(r"\b(WGPU\w+)\s*=\s*([^,\n]+)")

    for body in enum_re.findall(text):
        for c_name, expr in enum_value_re.findall(body):
            if c_name.endswith("_Force32") or c_name.endswith("Force32"):
                continue
            try:
                value = eval_c_expr(expr, known)
            except ValueError:
                continue
            known[c_name] = value
            entries.append((native_helper_name(c_name), value, c_name))

    for _ctype, c_name, expr in const_re.findall(text):
        if c_name.endswith("_Force32") or c_name.endswith("Force32"):
            continue
        try:
            value = eval_c_expr(expr, known)
        except ValueError:
            continue
        known[c_name] = value
        entries.append((native_helper_name(c_name), value, c_name))

    seen: set[str] = set()
    for helper, value, c_name in entries:
        if helper in seen:
            continue
        seen.add(helper)
        lines.append(f"pub fn {helper}() -> u32 {{")
        if helper.startswith("instanceBackend") or helper.startswith("instanceFlag"):
            lines[-1] = f"pub fn {helper}() -> Flags {{"
            lines.append(f"    return {value}_u64")
        else:
            lines.append(f"    return {value}_u32")
        lines.append("}")
        lines.append("")
    for helper, value in LEGACY_NATIVE_U32_HELPERS.items():
        if helper in seen:
            continue
        seen.add(helper)
        lines.append(f"pub fn {helper}() -> u32 {{")
        lines.append(f"    return {value}_u32")
        lines.append("}")
        lines.append("")
    lines.extend(render_native_structs(parse_native_structs(text)))
    return "\n".join(lines).rstrip() + "\n"


def parse_zero_enums(source: str) -> dict[str, list[str]]:
    pattern = re.compile(r"pub enum\s+(\w+)\s*:\s*u32\s*\{(.*?)\}", re.S)
    enums: dict[str, list[str]] = {}
    for name, body in pattern.findall(source):
        entries: list[str] = []
        for line in body.splitlines():
            stripped = line.strip()
            if not stripped or stripped.startswith("//"):
                continue
            entries.append(stripped.rstrip(","))
        enums[name] = entries
    return enums


def parse_zero_flag_fns(source: str) -> dict[str, int]:
    pattern = re.compile(
        r"pub fn\s+(\w+)\(\)\s*->\s*Flags\s*\{\s*return\s+(\d+)_u64\s*\}",
        re.S,
    )
    return {name: int(value) for name, value in pattern.findall(source)}


def parse_zero_u32_fns(source: str) -> dict[str, int]:
    pattern = re.compile(
        r"pub fn\s+(\w+)\(\)\s*->\s*u32\s*\{\s*return\s+(\d+)_u32\s*\}",
        re.S,
    )
    return {name: int(value) for name, value in pattern.findall(source)}


def parse_zero_aliases(source: str) -> dict[str, str]:
    pattern = re.compile(r"pub alias\s+(\w+)\s*=\s*([^\n]+)")
    return {name: value.strip() for name, value in pattern.findall(source)}


def parse_zero_consts(source: str) -> dict[str, str]:
    pattern = re.compile(r"pub const\s+(\w+)\s*:[^=]+=\s*([^\n]+)")
    return {name: value.strip() for name, value in pattern.findall(source)}


def canonical_zero_field_type(field_type: str, aliases: dict[str, str] | None = None) -> str:
    aliases = aliases or {}
    seen: set[str] = set()
    while field_type in aliases and field_type not in seen:
        seen.add(field_type)
        field_type = aliases[field_type]
    return {
        "Bool32": "u32",
        "Flags": "u64",
        "Handle": "usize",
        "Proc": "usize",
    }.get(field_type, field_type)


def parse_zero_structs(
    source: str, aliases: dict[str, str] | None = None
) -> dict[str, list[tuple[str, str]]]:
    pattern = re.compile(r"pub\s+(?:extern\s+)?type\s+(\w+)\s*\{(.*?)\}", re.S)
    structs: dict[str, list[tuple[str, str]]] = {}
    field_re = re.compile(r"^\s*(\w+)\s*:\s*([^,\n]+),?\s*$")
    for name, body in pattern.findall(source):
        fields: list[tuple[str, str]] = []
        for line in body.splitlines():
            match = field_re.match(line)
            if match is None:
                continue
            fields.append((match.group(1), canonical_zero_field_type(match.group(2).strip(), aliases)))
        structs[name] = fields
    return structs


def parse_proc_tables(source: str) -> dict[str, list[str]]:
    structs = parse_zero_structs(source)
    out: dict[str, list[str]] = {}
    for name in PROC_TABLES:
        fields = structs.get(name)
        if fields is not None:
            out[name] = [field_name for field_name, field_type in fields if field_type == "usize"]
    return out


def parse_c_proc_table_structs(source: str) -> dict[str, dict[str, str]]:
    out: dict[str, dict[str, str]] = {}
    for table_name, c_names in PROC_TABLE_C_NAMES.items():
        pattern = re.compile(
            rf"typedef\s+struct\s+{c_names['c_struct']}\s*\{{(.*?)\}}\s+{c_names['c_struct']}\s*;",
            re.S,
        )
        match = pattern.search(source)
        if match is None:
            continue
        fields: dict[str, str] = {}
        for c_type, field_name in re.findall(r"\b(WGPUProc\w+)\s+(\w+)\s*;", match.group(1)):
            fields[field_name] = c_type
        out[table_name] = fields
    return out


def parse_c_proc_typedefs(source: str) -> dict[str, str]:
    pattern = re.compile(r"typedef\s+(.+?\(\*\s*(WGPUProc\w+)\s*\)\s*\([^;]*?\))\s*;", re.S)
    typedefs: dict[str, str] = {}
    for declaration, name in pattern.findall(source):
        if name == "WGPUProc":
            continue
        typedefs[name] = " ".join(declaration.split())
    return typedefs


def parse_c_proc_count_macros(source: str) -> dict[str, int]:
    macros = dict(re.findall(r"#define\s+(WGPU_ZERO_\w+_API_PROC_COUNT)\s+(\d+)u", source))
    return {name: int(value) for name, value in macros.items()}


def parse_c_ready_fields(source: str) -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    for table_name, c_names in PROC_TABLE_C_NAMES.items():
        pattern = re.compile(
            rf"WGPUBool\s+{c_names['ready_fn']}\s*\([^)]*\)\s*\{{(.*?)\n\}}",
            re.S,
        )
        match = pattern.search(source)
        if match is None:
            continue
        out[table_name] = re.findall(r"api->(\w+)\s*!=\s*NULL", match.group(1))
    return out


def parse_c_loader_assignments(source: str) -> dict[str, dict[str, str]]:
    out: dict[str, dict[str, str]] = {}
    for table_name, c_names in PROC_TABLE_C_NAMES.items():
        pattern = re.compile(
            rf"WGPUBool\s+{c_names['load_fn']}\s*\([^)]*\)\s*\{{(.*?)\n\}}",
            re.S,
        )
        match = pattern.search(source)
        if match is None:
            continue
        assignments: dict[str, str] = {}
        for field_name, symbol in re.findall(r"api->(\w+)\s*=\s*(wgpu\w+)\s*;", match.group(1)):
            assignments[field_name] = symbol
        out[table_name] = assignments
    return out


def audit_c_proc_tables(
    c_header: Path,
    c_support_types: Path,
    c_proc_typedefs: Path,
    c_proc_header: Path,
    c_function_decls: Path,
    shim_header: Path,
    shim_c: Path,
    c_proc_loaders: Path,
    generated_c_proc_header: str = "",
    generated_c_proc_loaders: str = "",
    generated_c_support_types: str = "",
    generated_c_proc_typedefs: str = "",
    generated_c_function_decls: str = "",
) -> dict[str, Any]:
    header_text = c_header.read_text() if c_header.exists() else ""
    support_type_text = c_support_types.read_text() if c_support_types.exists() else ""
    proc_typedef_text = c_proc_typedefs.read_text() if c_proc_typedefs.exists() else ""
    proc_header_text = c_proc_header.read_text() if c_proc_header.exists() else ""
    function_decl_text = c_function_decls.read_text() if c_function_decls.exists() else ""
    shim_header_text = shim_header.read_text() if shim_header.exists() else ""
    shim_c_text = shim_c.read_text() if shim_c.exists() else ""
    loader_text = c_proc_loaders.read_text() if c_proc_loaders.exists() else ""
    if generated_c_proc_header:
        proc_header_text = generated_c_proc_header
    if generated_c_proc_loaders:
        loader_text = generated_c_proc_loaders
    if generated_c_support_types:
        support_type_text = generated_c_support_types
    if generated_c_proc_typedefs:
        proc_typedef_text = generated_c_proc_typedefs
    if generated_c_function_decls:
        function_decl_text = generated_c_function_decls
    c_structs = parse_c_proc_table_structs(header_text + "\n" + proc_header_text)
    c_proc_typedefs = parse_c_proc_typedefs(header_text + "\n" + proc_typedef_text)
    c_macros = parse_c_proc_count_macros(shim_header_text)
    ready_fields = parse_c_ready_fields(shim_c_text + "\n" + loader_text)
    loader_assignments = parse_c_loader_assignments(shim_c_text + "\n" + loader_text)
    tables: dict[str, Any] = {}
    drift: list[dict[str, Any]] = []

    for table_name, fields in PROC_TABLES.items():
        c_names = PROC_TABLE_C_NAMES[table_name]
        expected_types = {field: c_proc_typedef(field) for field in fields}
        expected_symbols = {field: c_proc_symbol(field) for field in fields}
        actual_types = c_structs.get(table_name, {})
        actual_ready = ready_fields.get(table_name, [])
        actual_load = loader_assignments.get(table_name, {})
        actual_count = c_macros.get(c_names["macro"])
        table_drift = {
            "missingFields": [field for field in fields if field not in actual_types],
            "extraFields": [field for field in actual_types if field not in fields],
            "typeDrift": [
                {
                    "field": field,
                    "expected": expected,
                    "actual": actual_types.get(field),
                }
                for field, expected in expected_types.items()
                if actual_types.get(field) != expected
            ],
            "readyOrderDrift": actual_ready != fields,
            "loadDrift": [
                {
                    "field": field,
                    "expected": expected,
                    "actual": actual_load.get(field),
                }
                for field, expected in expected_symbols.items()
                if actual_load.get(field) != expected
            ],
            "countDrift": actual_count != len(fields),
            "typedefDrift": [
                {
                    "field": field,
                    "expected": expected,
                    "actual": c_proc_typedefs.get(expected),
                }
                for field, expected in expected_types.items()
                if expected not in c_proc_typedefs
            ],
        }
        table_ok = not any(
            [
                table_drift["missingFields"],
                table_drift["extraFields"],
                table_drift["typeDrift"],
                table_drift["readyOrderDrift"],
                table_drift["loadDrift"],
                table_drift["countDrift"],
                table_drift["typedefDrift"],
            ]
        )
        tables[table_name] = {
            "expectedCount": len(fields),
            "actualCount": actual_count,
            "fieldCount": len(actual_types),
            "readyFieldCount": len(actual_ready),
            "loadFieldCount": len(actual_load),
            "drift": table_drift,
        }
        if not table_ok:
            drift.append({"name": table_name, **table_drift})

    return {
        "generatedTables": len(PROC_TABLES),
        "includes": {
            "procTypedefs": '#include "wgpu_zero_proc_typedefs.h"' in header_text,
            "supportTypes": '#include "wgpu_zero_support_types.h"' in header_text,
            "procTables": '#include "wgpu_zero_proc_tables.h"' in header_text,
            "functionDecls": '#include "wgpu_zero_function_decls.h"' in header_text,
            "procLoaders": '#include "wgpu_zero_proc_table_loaders.inc"' in shim_c_text,
        },
        "functionDecls": {
            "generated": len(re.findall(r"\bwgpu\w+\s*\(", function_decl_text)),
        },
        "supportTypes": {
            "generated": len(re.findall(r"\bWGPUImageSubresourceRange\b", support_type_text)),
        },
        "tables": tables,
        "drift": drift,
    }


def render_audit(
    generated: str,
    generated_native: str,
    generated_support: str,
    generated_proc: str,
    current_lib: Path,
    tag: str,
    c_header: Path,
    c_support_types: Path,
    c_proc_typedefs: Path,
    c_proc_header: Path,
    c_function_decls: Path,
    shim_header: Path,
    shim_c: Path,
    c_proc_loaders: Path,
    generated_c_proc_header: str = "",
    generated_c_proc_loaders: str = "",
    generated_c_support_types: str = "",
    generated_c_proc_typedefs: str = "",
    generated_c_function_decls: str = "",
) -> str:
    current = current_lib.read_text() if current_lib.exists() else ""
    gen_enums = parse_zero_enums(generated)
    cur_enums = parse_zero_enums(current)
    gen_flags = parse_zero_flag_fns(generated)
    cur_flags = parse_zero_flag_fns(current)
    gen_native_enums = parse_zero_enums(generated_native)
    gen_native_flags = parse_zero_flag_fns(generated_native)
    gen_native_u32 = parse_zero_u32_fns(generated_native)
    cur_u32 = parse_zero_u32_fns(current)
    gen_aliases = parse_zero_aliases(generated)
    cur_aliases = parse_zero_aliases(current)
    gen_consts = parse_zero_consts(generated)
    cur_consts = parse_zero_consts(current)
    gen_structs = parse_zero_structs(generated, gen_aliases)
    gen_native_structs = parse_zero_structs(generated_native, gen_aliases)
    gen_support_structs = parse_zero_structs(generated_support, gen_aliases)
    cur_structs = parse_zero_structs(current, cur_aliases)
    gen_proc_tables = parse_proc_tables(generated_proc)
    cur_proc_tables = parse_proc_tables(current)
    c_proc_audit = audit_c_proc_tables(
        c_header,
        c_support_types,
        c_proc_typedefs,
        c_proc_header,
        c_function_decls,
        shim_header,
        shim_c,
        c_proc_loaders,
        generated_c_proc_header,
        generated_c_proc_loaders,
        generated_c_support_types,
        generated_c_proc_typedefs,
        generated_c_function_decls,
    )
    native_prefixes = (
        "native",
        "instanceBackend",
        "instanceFlag",
        "dx12",
        "dxc",
        "gles3",
        "glFence",
        "pipelineStatistic",
        "polygonMode",
        "surfaceTextureStatusNative",
        "deviceExtrasSType",
        "nativeLimitsSType",
        "pipelineLayoutExtrasSType",
        "shaderSourceGLSLSType",
        "instanceExtrasSType",
        "bindGroupEntryExtrasSType",
        "bindGroupLayoutEntryExtrasSType",
        "querySetDescriptorExtrasSType",
        "surfaceConfigurationExtrasSType",
        "surfaceSourceSwapChainPanelSType",
        "primitiveStateExtrasSType",
        "logLevel",
    )
    cur_native_u32 = {
        name: value for name, value in cur_u32.items() if name.startswith(native_prefixes)
    }

    enum_drift = []
    for name in sorted(set(gen_enums) & set(cur_enums)):
        if gen_enums[name] != cur_enums[name]:
            enum_drift.append(
                {
                    "name": name,
                    "generated": gen_enums[name],
                    "current": cur_enums[name],
                }
            )

    flag_drift = []
    for name in sorted(set(gen_flags) & set(cur_flags)):
        if gen_flags[name] != cur_flags[name]:
            flag_drift.append(
                {
                    "name": name,
                    "generated": gen_flags[name],
                    "current": cur_flags[name],
                }
            )

    native_flag_drift = []
    for name in sorted(set(gen_native_flags) & set(cur_flags)):
        if gen_native_flags[name] != cur_flags[name]:
            native_flag_drift.append(
                {
                    "name": name,
                    "generated": gen_native_flags[name],
                    "current": cur_flags[name],
                }
            )

    native_u32_drift = []
    for name in sorted(set(gen_native_u32) & set(cur_native_u32)):
        if gen_native_u32[name] != cur_native_u32[name]:
            native_u32_drift.append(
                {
                    "name": name,
                    "generated": gen_native_u32[name],
                    "current": cur_native_u32[name],
                }
            )

    alias_drift = []
    for name in sorted(set(gen_aliases) & set(cur_aliases)):
        if gen_aliases[name] != cur_aliases[name]:
            alias_drift.append(
                {
                    "name": name,
                    "generated": gen_aliases[name],
                    "current": cur_aliases[name],
                }
            )

    current_const_names = set(cur_consts) | set(cur_u32) | set(cur_flags)
    const_drift = []
    for name in sorted(set(gen_consts) & set(cur_consts)):
        if gen_consts[name] != cur_consts[name]:
            const_drift.append(
                {
                    "name": name,
                    "generated": gen_consts[name],
                    "current": cur_consts[name],
                }
            )

    struct_drift = []
    for name in sorted(set(gen_structs) & set(cur_structs)):
        if gen_structs[name] != cur_structs[name]:
            struct_drift.append(
                {
                    "name": name,
                    "generated": gen_structs[name],
                    "current": cur_structs[name],
                }
            )

    native_struct_drift = []
    for name in sorted(set(gen_native_structs) & set(cur_structs)):
        if gen_native_structs[name] != cur_structs[name]:
            native_struct_drift.append(
                {
                    "name": name,
                    "generated": gen_native_structs[name],
                    "current": cur_structs[name],
                }
            )

    support_struct_drift = []
    for name in sorted(set(gen_support_structs) & set(cur_structs)):
        if gen_support_structs[name] != cur_structs[name]:
            support_struct_drift.append(
                {
                    "name": name,
                    "generated": gen_support_structs[name],
                    "current": cur_structs[name],
                }
            )

    proc_table_drift = []
    for name in sorted(set(gen_proc_tables) & set(cur_proc_tables)):
        if gen_proc_tables[name] != cur_proc_tables[name]:
            proc_table_drift.append(
                {
                    "name": name,
                    "generated": gen_proc_tables[name],
                    "current": cur_proc_tables[name],
                }
            )

    audit = {
        "schema": 1,
        "sourceTag": tag,
        "currentLib": str(current_lib.relative_to(ROOT)),
        "summary": {
            "generatedEnums": len(gen_enums),
            "currentEnums": len(cur_enums),
            "commonEnums": len(set(gen_enums) & set(cur_enums)),
            "enumDrift": len(enum_drift),
            "flagValueDrift": len(flag_drift),
            "nativeFlagValueDrift": len(native_flag_drift),
            "nativeU32ValueDrift": len(native_u32_drift),
            "nativeEnums": len(gen_native_enums),
            "aliasDrift": len(alias_drift),
            "constDrift": len(const_drift),
            "structDrift": len(struct_drift),
            "supportStructs": len(gen_support_structs),
            "nativeStructDrift": len(native_struct_drift),
            "supportStructDrift": len(support_struct_drift),
            "procTableDrift": len(proc_table_drift),
            "cProcTableDrift": len(c_proc_audit["drift"]),
        },
        "nativeOverlay": {
            "generatedFlagHelpers": len(gen_native_flags),
            "generatedU32Helpers": len(gen_native_u32),
            "generatedEnums": len(gen_native_enums),
            "generatedStructs": len(gen_native_structs),
            "missingFlagHelpersFromCurrent": sorted(set(gen_native_flags) - set(cur_flags)),
            "missingU32HelpersFromCurrent": sorted(set(gen_native_u32) - set(cur_native_u32)),
            "missingEnumsFromCurrent": sorted(set(gen_native_enums) - set(cur_enums)),
            "missingStructsFromCurrent": sorted(set(gen_native_structs) - set(cur_structs)),
            "manualOnlyNativeFlagHelpers": sorted(set(cur_flags) - set(gen_flags) - set(gen_native_flags)),
            "manualOnlyU32Helpers": sorted(set(cur_native_u32) - set(gen_native_u32)),
            "drift": {
                "flagHelpers": native_flag_drift,
                "u32Helpers": native_u32_drift,
                "structs": native_struct_drift,
            },
        },
        "cProcTables": c_proc_audit,
        "missingFromCurrent": {
            "enums": sorted(set(gen_enums) - set(cur_enums)),
            "flagHelpers": sorted(set(gen_flags) - set(cur_flags)),
            "aliases": sorted(set(gen_aliases) - set(cur_aliases)),
            "constants": sorted(set(gen_consts) - current_const_names),
            "structs": sorted(set(gen_structs) - set(cur_structs)),
            "supportStructs": sorted(set(gen_support_structs) - set(cur_structs)),
            "procTables": sorted(set(gen_proc_tables) - set(cur_proc_tables)),
        },
        "manualOnlyCurrent": {
            "enums": sorted(set(cur_enums) - set(gen_enums) - set(gen_native_enums)),
            "flagHelpers": sorted(set(cur_flags) - set(gen_flags) - set(gen_native_flags)),
            "aliases": sorted(set(cur_aliases) - set(gen_aliases)),
            "constants": sorted(set(cur_consts) - set(gen_consts)),
            "structs": sorted(
                set(cur_structs)
                - set(gen_structs)
                - set(gen_native_structs)
                - set(gen_support_structs)
                - set(gen_proc_tables)
            ),
            "procTables": sorted(set(cur_proc_tables) - set(gen_proc_tables)),
        },
        "drift": {
            "enums": enum_drift,
            "flagHelpers": flag_drift,
            "aliases": alias_drift,
            "constants": const_drift,
            "structs": struct_drift,
            "supportStructs": support_struct_drift,
            "procTables": proc_table_drift,
        },
    }
    return json.dumps(audit, indent=2, sort_keys=True) + "\n"


def write_or_check(path: Path, content: str, check: bool) -> bool:
    if check:
        existing = path.read_text() if path.exists() else ""
        if existing != content:
            diff = difflib.unified_diff(
                existing.splitlines(),
                content.splitlines(),
                fromfile=str(path),
                tofile=str(path) + " (generated)",
                lineterm="",
            )
            print("\n".join(diff), file=sys.stderr)
            return False
        return True
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content)
    return True


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--metadata", type=Path, default=DEFAULT_META)
    parser.add_argument("--tag-file", type=Path, default=DEFAULT_TAG)
    parser.add_argument("--out-dir", type=Path, default=DEFAULT_OUT)
    parser.add_argument("--current-lib", type=Path, default=DEFAULT_CURRENT_LIB)
    parser.add_argument("--public-lib", type=Path, default=DEFAULT_PUBLIC_LIB)
    parser.add_argument("--native-header", type=Path, default=DEFAULT_NATIVE_HEADER)
    parser.add_argument("--webgpu-header", type=Path, default=DEFAULT_WEBGPU_HEADER)
    parser.add_argument("--c-header", type=Path, default=DEFAULT_C_HEADER)
    parser.add_argument("--c-support-types", type=Path, default=DEFAULT_C_SUPPORT_TYPES)
    parser.add_argument("--c-proc-typedefs", type=Path, default=DEFAULT_C_PROC_TYPEDEFS)
    parser.add_argument("--c-proc-header", type=Path, default=DEFAULT_C_PROC_HEADER)
    parser.add_argument("--c-function-decls", type=Path, default=DEFAULT_C_FUNCTION_DECLS)
    parser.add_argument("--shim-header", type=Path, default=DEFAULT_SHIM_HEADER)
    parser.add_argument("--shim-c", type=Path, default=DEFAULT_SHIM_C)
    parser.add_argument("--c-proc-loaders", type=Path, default=DEFAULT_C_PROC_LOADERS)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()

    data = yaml.safe_load(args.metadata.read_text())
    tag = args.tag_file.read_text().strip() if args.tag_file.exists() else "unknown"

    generated_zero = render_zero(data, tag, args.webgpu_header)
    generated_native = render_native_overlay(args.native_header, tag)
    generated_support = render_zero_support(tag)
    generated_proc = render_proc_tables(tag)
    generated_public_lib = render_public_lib(
        generated_zero,
        generated_native,
        generated_support,
        generated_proc,
    )
    generated_c_proc_typedefs = render_c_proc_typedef_header(args.webgpu_header, args.native_header, tag)
    generated_c_proc_header = render_c_proc_table_header(tag)
    generated_c_support_types = render_c_support_types_header(tag)
    generated_c_function_decls = render_c_function_decl_header(args.webgpu_header, args.native_header, tag)
    generated_c_proc_loaders = render_c_proc_table_loaders(tag)
    outputs = {
        args.public_lib: generated_public_lib,
        args.out_dir / "lib.webgpu.generated.0": generated_zero,
        args.out_dir / "lib.wgpu_native.generated.0": generated_native,
        args.out_dir / "lib.wgpu_zero.support.generated.0": generated_support,
        args.out_dir / "lib.wgpu_zero.proc_tables.generated.0": generated_proc,
        args.c_support_types: generated_c_support_types,
        args.c_proc_typedefs: generated_c_proc_typedefs,
        args.c_proc_header: generated_c_proc_header,
        args.c_function_decls: generated_c_function_decls,
        args.c_proc_loaders: generated_c_proc_loaders,
        args.out_dir / "wgpu_zero_proc_tables.json": render_proc_table_manifest(tag),
        args.out_dir / "wgpu_zero_manifest.json": render_manifest(data, tag, args.native_header),
        args.out_dir / "migration_audit.json": render_audit(
            generated_zero,
            generated_native,
            generated_support,
            generated_proc,
            args.public_lib,
            tag,
            args.c_header,
            args.c_support_types,
            args.c_proc_typedefs,
            args.c_proc_header,
            args.c_function_decls,
            args.shim_header,
            args.shim_c,
            args.c_proc_loaders,
            generated_c_proc_header,
            generated_c_proc_loaders,
            generated_c_support_types,
            generated_c_proc_typedefs,
            generated_c_function_decls,
        ),
    }

    ok = True
    for path, content in outputs.items():
        ok = write_or_check(path, content, args.check) and ok
    if args.check and ok:
        print("generated wgpu-zero metadata is up to date")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
