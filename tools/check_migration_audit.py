#!/usr/bin/env python3
"""Validate generated migration audit invariants that are expected to be clean."""

from __future__ import annotations

import json
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_AUDIT = ROOT / "generated" / "migration_audit.json"


def main() -> int:
    audit_path = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_AUDIT
    audit = json.loads(audit_path.read_text())
    summary = audit["summary"]
    required_zero = {
        "enumDrift",
        "flagValueDrift",
        "nativeFlagValueDrift",
        "nativeU32ValueDrift",
        "aliasDrift",
        "constDrift",
        "procTableDrift",
        "cProcTableDrift",
        "structDrift",
        "nativeStructDrift",
        "supportStructDrift",
    }
    failures = {
        name: summary.get(name)
        for name in sorted(required_zero)
        if summary.get(name) != 0
    }
    if failures:
        print(f"migration audit drift remains: {failures}", file=sys.stderr)
        return 1
    missing = audit["missingFromCurrent"]
    missing_generated = {
        name: values for name, values in sorted(missing.items()) if values
    }
    native = audit["nativeOverlay"]
    missing_native = {
        "missingEnumsFromCurrent": native["missingEnumsFromCurrent"],
        "missingFlagHelpersFromCurrent": native["missingFlagHelpersFromCurrent"],
        "missingU32HelpersFromCurrent": native["missingU32HelpersFromCurrent"],
        "missingStructsFromCurrent": native["missingStructsFromCurrent"],
    }
    missing_native = {
        name: values for name, values in sorted(missing_native.items()) if values
    }
    if missing_generated or missing_native:
        print(
            f"generated surfaces missing from current: standard={missing_generated} native={missing_native}",
            file=sys.stderr,
        )
        return 1
    c_proc_drift = audit["cProcTables"]["drift"]
    if c_proc_drift:
        print(f"C proc table drift remains: {c_proc_drift}", file=sys.stderr)
        return 1
    c_proc_includes = audit["cProcTables"]["includes"]
    missing_includes = [
        name for name, present in sorted(c_proc_includes.items()) if not present
    ]
    if missing_includes:
        print(f"generated C proc includes missing: {missing_includes}", file=sys.stderr)
        return 1
    print("wgpu-zero migration audit invariants ok")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
