#!/usr/bin/env python3

import argparse
import os
import re
import tempfile


def replace_exact(source, pattern, replacement, description):
    result, count = re.subn(pattern, replacement, source)
    if count != 1:
        raise RuntimeError(
            f"Expected one {description} replacement, found {count}")
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--wrapper", required=True)
    parser.add_argument("--runtime", required=True)
    parser.add_argument("--output", required=True)
    args = parser.parse_args()

    with open(args.wrapper, encoding="utf-8") as wrapper_file:
        source = wrapper_file.read()
    with open(args.runtime, encoding="utf-8") as runtime_file:
        source += runtime_file.read()
    source += "\n}\n"

    source = replace_exact(
        source,
        r'var Module\s*=\s*typeof Module\s*!=\s*["\']undefined["\']\s*'
        r'\?\s*Module\s*:\s*\{\};',
        "",
        "Module declaration")
    source = replace_exact(
        source,
        r'var ENVIRONMENT_IS_WORKER\s*=\s*typeof WorkerGlobalScope[^;]*;',
        "var ENVIRONMENT_IS_WORKER = true;",
        "worker environment declaration")
    source = replace_exact(
        source,
        r'var ENVIRONMENT_IS_PTHREAD\s*=\s*ENVIRONMENT_IS_WORKER[^;]*;',
        "var ENVIRONMENT_IS_PTHREAD = true;\nvar self = {};",
        "pthread environment declaration")
    source = replace_exact(
        source,
        r'var wasmModule\s*;',
        "",
        "wasmModule declaration")
    source = replace_exact(
        source,
        r'var wasmMemory\s*;',
        "",
        "wasmMemory declaration")

    location_count = source.count("self.location.href")
    if location_count == 0:
        raise RuntimeError(
            "Expected at least one self.location.href replacement")
    source = source.replace("self.location.href", "''")

    source, package_count = re.subn(
        r'loadPackage\(\{',
        r'false && loadPackage({',
        source)
    if package_count > 1:
        raise RuntimeError(
            f"Expected at most one loadPackage call replacement, found "
            f"{package_count}")

    if len(re.findall(r'function\s+updateMemoryViews\s*\(', source)) != 1:
        raise RuntimeError("Expected one updateMemoryViews definition")
    if len(re.findall(r'updateMemoryViews\s*\(\s*\)', source)) < 2:
        raise RuntimeError(
            "Expected wrapper and runtime updateMemoryViews calls")
    if package_count == 1 and source.count("false && loadPackage({") != 1:
        raise RuntimeError("Active loadPackage call remains")

    output_dir = os.path.dirname(os.path.abspath(args.output))
    fd, temp_path = tempfile.mkstemp(
        dir=output_dir, prefix=".audioworklet-")
    try:
        os.fchmod(fd, 0o644)
        with os.fdopen(fd, "w", encoding="utf-8") as output_file:
            output_file.write(source)
        os.replace(temp_path, args.output)
    except BaseException:
        os.unlink(temp_path)
        raise


if __name__ == "__main__":
    main()
