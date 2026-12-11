import ast
import os
from pathlib import Path
import hashlib
import re
import shutil
import subprocess


repo = Path(os.environ["WAVACITY_SOURCE_ROOT"]).resolve()
build = repo / "build/emscripten"
tools = repo / "emscripten/tools"
version = (tools / "emscripten-version.txt").read_text().strip()
out = build / "out" / version
cache = build / "out/cache"
app = repo / "emscripten/apps/wavacity"
recipes = repo / "emscripten/libs"
sdk = build / "sdk"
em = sdk / f"{version}-wasm32/emscripten"
prefix = em / "system/local"


def output(*args, **kwargs):
    return subprocess.check_output(args, text=True, **kwargs).strip()


def verify(label, actual, expected):
    path = Path(actual).resolve()
    if path != expected or not path.is_relative_to(repo):
        raise ValueError(f"{label} resolves to {path}, expected {expected}")
    print(f"{label} {path}", flush=True)


for name in ("emcc", "em++", "em-config"):
    verify(name, shutil.which(name), em / name)

for setting, path in {
    "EM_CONFIG": tools / "config.py",
    "LLVM_ROOT": em.parent / "bin",
    "BINARYEN_ROOT": em.parent,
    "CACHE": build / "cache" / version,
}.items():
    verify(setting, output("em-config", setting), path)
node, = ast.literal_eval(output("em-config", "NODE_JS"))
verify("NODE_JS", node, sdk / "node-22.16.0/bin/node")
verify("node", shutil.which("node"), sdk / "node-22.16.0/bin/node")

if (em / "emscripten-version.txt").read_text().strip().strip('"') != version:
    raise ValueError(f"Wavacity requires Emscripten {version}")
verify("ports compiler", os.environ["EMSCRIPTEN"] + "-wasm32/emscripten", em)
verify("temporary directory", os.environ["TMPDIR"], build / "tmp" / version)
verify("Pepper SDK", os.environ["NACL_SDK_ROOT"], sdk / "pepper_49")
verify("download cache", os.environ["WAVACITY_DOWNLOAD_CACHE"], cache)
verify("wrapper source", app / "WavacityApp.cpp", repo / "src/WavacityApp.cpp")
print("checkout", output("git", "-C", str(repo), "rev-parse", "HEAD"))

query = (
    "from webports import configuration, util, paths; "
    "install = util.GetInstallRoot(configuration.Configuration()); "
    "print(paths.OUT_DIR); print(install)"
)
values = output(str(tools / "build_tools/python_wrapper"), "-c", query)
ports_out, install = values.splitlines()[-2:]
verify("webports output", ports_out, out)
verify("webports install prefix", install, prefix)

rule = (
    'audit:\n\t@echo "$(CC)|$(CXX)|$(WXCONFIG)|$(WAVACITY_ROOT)|'
    '$(OUTDIR)|$(EXTRA_INC_PATHS)"\n'
)
args = ["make", "-s", "-f", "Makefile", "-f", "-", "audit",
        "WX_CXXFLAGS=", "WX_LDFLAGS="]
settings = output(*args, input=rule, cwd=app).split("|")
for actual, (label, expected) in zip(settings, (
    ("wrapper cc", em / "emcc"),
    ("wrapper c++", em / "em++"),
    ("wx-config", prefix / "bin/wx-config"),
    ("engine source", repo),
    ("browser output", out / "browser/wasm32/Release"),
)):
    verify(label, actual, expected)
engine_build = out / "build/wavacity/build_wasm32_emscripten"
includes = settings[5].split()
expected = [repo / "include", repo / "src", engine_build / "src/private"]
if includes != ["-I" + str(path) for path in expected]:
    raise ValueError(f"Unexpected wrapper include paths {includes}")

for tree in (sdk, app, cache):
    for directory, dirs, files in os.walk(tree):
        for name in dirs + files:
            path = Path(directory) / name
            if path.is_symlink() and not path.resolve().is_relative_to(repo):
                raise ValueError(f"{path} points outside the checkout")

for recipe in sorted(recipes.glob("*/pkg_info")):
    info = recipe.read_text()
    url = re.search(r"^URL=(.+)$", info, re.M)
    if url:
        git_url, _, revision = url[1].partition("@")
        if git_url.endswith(".git"):
            if not re.fullmatch(r"[0-9a-f]{40}", revision):
                raise ValueError(f"Git dependency requires a full commit ID: {recipe.parent.name}")
            print(f"{recipe.parent.name} Git pin {revision}")
            continue
        filename = re.search(r"^URL_FILENAME=(.+)$", info, re.M)
        archive = cache / (filename[1] if filename else url[1].rsplit("/", 1)[1])
        if not archive.exists():
            subprocess.run([str(tools / "bin/webports"), "download",
                            recipe.parent.name], check=True)
        expected = re.search(r"^SHA1=(.+)$", info, re.M)[1]
        if hashlib.sha1(archive.read_bytes()).hexdigest() != expected:
            raise ValueError(f"Invalid archive checksum for {recipe.parent.name}")
print("Verified standalone paths and dependency archive checksums.")
