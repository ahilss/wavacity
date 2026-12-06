#!/usr/bin/env python3
import argparse
import os
import shutil
import tempfile
from pathlib import Path


parser = argparse.ArgumentParser(
    description="Copy the recovered 0.1.37 SDK into this checkout.")
parser.add_argument("sdk", type=Path, help="directory containing 3.1.12-wasm32, "
                    "pepper_49, node and python")
parser.add_argument("--archives", type=Path, help="webports download cache")
args = parser.parse_args()
source = args.sdk.resolve()
repo = Path(__file__).resolve().parents[2]
build = repo / "build/emscripten"
destination = build / "sdk"
compiler = Path("3.1.12-wasm32/emscripten")
version = (source / compiler / "emscripten-version.txt").read_text()
if version.strip().strip('"') != "3.1.12":
    parser.error("the supplied compiler must be Emscripten 3.1.12")
for name in ["pepper_49/tools/getos.py", "python/bin/python3", "node/bin/node"]:
    if not (source / name).is_file():
        parser.error(f"missing {name} under {source}")
if destination.exists():
    parser.error(f"SDK already present at {destination}")

build.mkdir(parents=True, exist_ok=True)
with tempfile.TemporaryDirectory(dir=build) as directory:
    staged = Path(directory) / "sdk"
    staged.mkdir()
    for name in ("3.1.12-wasm32", "pepper_49", "node", "python"):
        shutil.copytree(source / name, staged / name, symlinks=True,
                        ignore=shutil.ignore_patterns("__pycache__", "*.pyc"))
    prefix = staged / compiler / "system/local"
    if prefix.is_symlink():
        prefix.unlink()
    elif prefix.exists():
        shutil.rmtree(prefix)
    prefix.mkdir()
    for base, dirs, files in os.walk(staged):
        for name in dirs + files:
            path = Path(base) / name
            if path.is_symlink():
                link = Path(os.readlink(path))
                if link.is_absolute() and link.is_relative_to(source):
                    path.unlink()
                    target = staged / link.relative_to(source)
                    path.symlink_to(os.path.relpath(target, path.parent))
                if not path.resolve().is_relative_to(staged):
                    raise ValueError(f"external SDK link {path}: {link}")
    header = staged / compiler / "system/include/emscripten/html5.h"
    data = header.read_text()
    header.write_text(data.replace("#/define DOM_KEY_LOCATION_STANDARD",
                                   "#define DOM_KEY_LOCATION_STANDARD"))
    staged.rename(destination)

cache = build / "out/cache"
cache.mkdir(parents=True, exist_ok=True)
if args.archives:
    for archive in args.archives.iterdir():
        if archive.is_file() and archive.name.endswith((".gz", ".bz2", ".xz")):
            shutil.copy2(archive, cache / archive.name)
print(destination)
