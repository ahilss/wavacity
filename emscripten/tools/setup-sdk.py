#!/usr/bin/env python3
import argparse
import hashlib
import os
import platform
import shutil
import subprocess
import tempfile
from pathlib import Path


def install_archive(url, checksum, cache, destination):
    if destination.exists():
        return

    archive = cache / url.rsplit("/", 1)[1]
    with tempfile.TemporaryDirectory(dir=cache) as directory:
        stage = Path(directory)
        if not archive.exists():
            download = stage / archive.name
            subprocess.run(["curl", "--fail", "--location", "--silent",
                            "--show-error", "--retry", "2", url,
                            "-o", str(download)], check=True)
        else:
            download = archive
        digest = hashlib.sha256()
        with download.open("rb") as source:
            for block in iter(lambda: source.read(1024 * 1024), b""):
                digest.update(block)
        if digest.hexdigest() != checksum:
            raise ValueError(f"Checksum mismatch for {download}")
        if download != archive:
            download.rename(archive)
        extracted = stage / "contents"
        extracted.mkdir()
        subprocess.run(["tar", "-xf", str(archive), "--strip-components=1",
                        "-C", str(extracted)], check=True)
        extracted.rename(destination)


parser = argparse.ArgumentParser(description="Set up the isolated Wavacity SDK.")
parser.add_argument("sdk", type=Path, nargs="?",
                    help="recovered SDK with the legacy webports host tools")
parser.add_argument("--archives", type=Path, help="webports download cache")
args = parser.parse_args()
tools = Path(__file__).resolve().parent
version = (tools / "emscripten-version.txt").read_text().strip()
build = tools.parents[1] / "build/emscripten"
sdk = build / "sdk"
archives = build / "out/cache"
cache = archives / f"sdk-{version}"
if (platform.system() != "Darwin" or subprocess.check_output(
        ["sysctl", "-n", "hw.optional.arm64"], text=True).strip() != "1"):
    parser.error("the pinned SDK installer targets Apple silicon macOS")

for name, executable in (("pepper_49", "tools/getos.py"), ("python", "bin/python3")):
    destination = sdk / name
    if (destination / executable).is_file():
        continue
    if destination.exists():
        parser.error(f"incomplete host tools at {destination}")
    if args.sdk is None or not (args.sdk / name / executable).is_file():
        parser.error(f"supply a recovered SDK containing {name}/{executable}")
    source = (args.sdk / name).resolve()
    sdk.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=sdk) as directory:
        staged = Path(directory) / name
        shutil.copytree(source, staged, symlinks=True)
        for path in staged.rglob("*"):
            if path.is_symlink():
                target = path.readlink()
                if target.is_absolute() and target.is_relative_to(source):
                    target = staged / target.relative_to(source)
                    relative = os.path.relpath(target, path.parent)
                    path.unlink()
                    path.symlink_to(relative)
                if not path.resolve().is_relative_to(staged):
                    raise ValueError(f"External link in {source}: {path.name}")
        staged.rename(destination)

cache.mkdir(parents=True, exist_ok=True)
compiler = sdk / f"{version}-wasm32"
install_archive(
    "https://storage.googleapis.com/webassembly/emscripten-releases-builds/mac/"
    "d7f8ff5e2ca3539c33fae81e98f7c56ef9fa1239/wasm-binaries-arm64.tar.xz",
    "b8b93190fa17afe32a5eaa7120b807767b1c9d6e1d4ae6b9a2c6adb231758683",
    cache, compiler)
install_archive(
    "https://nodejs.org/dist/v22.16.0/node-v22.16.0-darwin-arm64.tar.gz",
    "1d7f34ec4c03e12d8b33481e5c4560432d7dc31a0ef3ff5a4d9a8ada7cf6ecc9",
    cache, sdk / "node-22.16.0")
version_path = compiler / "emscripten/emscripten-version.txt"
installed_version = version_path.read_text().strip().strip('"')
if installed_version == f"{version}-git":
    version_path.write_text(f'"{version}"\n')
elif installed_version != version:
    raise ValueError(f"Incorrect compiler version in {version_path}")
(compiler / "emscripten/system/local").mkdir(parents=True, exist_ok=True)

if args.archives:
    for archive in args.archives.iterdir():
        if archive.is_file() and archive.name.endswith((".gz", ".bz2", ".xz")):
            shutil.copy2(archive, archives / archive.name)
print(compiler)
