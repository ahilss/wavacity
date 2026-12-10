#!/bin/bash
set -euo pipefail

exec python3 - "$(dirname "$0")" "$@" <<'PY'
import argparse
import os
from pathlib import Path
import re
import subprocess
import sys


PARENTS = (
    ".github", "cmake-proxies", "conan", "crashreporter", "help", "images",
    "include", "libraries", "linux", "locale", "mac", "modules", "nyq-po",
    "resources", "scripts", "src", "tests", "win",
)
FILES = (
    ".gitignore", "ABOUT-NLS", "CMakeLists.txt", "CMakePresets.json",
    "audacity.dox", "audacity.dox.in", "nographs.dox",
    "emscripten/apps/wavacity/Makefile",
    "emscripten/libs/wavacity/build.sh",
    "emscripten/tools/preflight.py",
)
BROWSER_PATHS = (
    "emscripten/apps/wavacity/AudacityApp.cpp",
    "emscripten/apps/wavacity/locale",
    "emscripten/apps/wavacity/share",
)
EXCLUDED = (
    ".github/ISSUE_TEMPLATE", ".github/workflows/winget.yml",
    "libraries/lib-theme-resources/audacity4",
)
NAMES = {
    "audacity": "wavacity",
    "Audacity": "Wavacity",
    "AUdacity": "Wavacity",
    "AUDACITY": "WAVACITY",
}
TOKENS = re.compile(
    r'(?P<keep>'
    r'https?://[^\s"<>\\|\]]+|audacity://[^\s"<>\\|\]]*'
    r'|(?:git@github\.com:|github\.com/)audacity/[^\s"<>\\|\]]+'
    r'|\baudacity/audacity(?:-actions)?(?:/[\w./-]+)?'
    r'|@audacity/[\w.-]+|[\w.]+-audacity(?=@audacity/)'
    r'|\baudacity-(?:recipes-conan2|binaries-conan2|dependencies)'
    r'|[a-zA-Z0-9.-]+@audacityteam\.org\b'
    r'|(?:org\.)audacityteam\.(?:audacity|Audacity)\b'
    r'|audacityteam\.org\b|audacity\.sourceforge\.net\b|audacity\.gitbook\.io\b'
    r'|Audacity Team\b|Audacity: A Digital Audio Editor'
    r'|Audacity - A Digital Audio Editor|Audacity®'
    r'|Based on Audacity %s|Audacity commit\b'
    r'|\b(?:Audacity|AUdacity)[ \t]+4\b'
    r'|(?:Audacity|audacity)(?:40|4Release|FeatureSurvey|MerchStore|Promo|Revision)'
    r'|\b(?:audacityversion|audacityproject|audacitydoc|audacitykeyboard)\b'
    r'|(?<=")AudacityProject(?=")|(?i:\*audacity(?:-[\w-]+)?\*)'
    r'|sal-compile-audacity'
    r'|x-audacity-instance-id|x-scheme-handler/audacity\b'
    r'|\baudacity(?=::)|(?<=namespace )audacity\b'
    r'|\b(?:FAQ|Error):[^\s"<>\\|\]]+'
    r')|(?P<brand>Audacity|AUdacity|AUDACITY|audacity)'
)
ATTRIBUTION = re.compile(r'copyright|&copy;', re.IGNORECASE)


def under(path, prefixes):
    return any(path == prefix or path.startswith(prefix + "/")
               for prefix in prefixes)


def name_token(match):
    name = match.group("brand")
    return NAMES[name] if name else match.group()


def rebrand(text):
    return TOKENS.sub(name_token, text)


def rebrand_line(line, relative):
    if ATTRIBUTION.search(line) and "Audacity" in line:
        return line
    if (relative.startswith("modules/sharing/mod-cloud-audiocom/") and
            '.Scheme != "audacity"' in line):
        return line
    if (relative.startswith(".github/workflows/") and
            re.match(r"\s*AUDACITY_BUILD_(?:DIR|TYPE|LEVEL):", line)):
        return line
    renamed = rebrand(line.replace("org.audacityteam.audacity",
                                   "com.wavacity.wavacity"))
    if renamed == line:
        return line
    renamed = re.sub(r"\b([Aa])n (?=[Ww]avacity)", r"\1 ", renamed)
    if not relative.endswith(".md"):
        renamed = re.sub(r"[ \t]+(?=\r?$)", "", renamed)
    return renamed


def main():
    tools = Path(sys.argv[1]).resolve()
    root = tools.parents[1]
    parser = argparse.ArgumentParser(description="Apply the Wavacity rename.")
    parser.add_argument("--dry-run", action="store_true",
                        help="list the planned edits without changing files")
    args = parser.parse_args(sys.argv[2:])
    git = ["git", "-C", str(root)]
    if not args.dry_run:
        status = subprocess.check_output(git + ["status", "--porcelain",
                                                 "--untracked-files=no"])
        if status:
            parser.error("commit tracked changes before applying the rename")

    edits = []
    destinations = set()
    entries = subprocess.check_output(git + ["ls-files", "-z"]).split(b"\0")
    for entry in filter(None, entries):
        relative = os.fsdecode(entry)
        if (under(relative, EXCLUDED) or
                relative.startswith(".github/workflows/au4_")):
            continue
        source = root / relative
        if not (under(relative, PARENTS) or relative in FILES or
                under(relative, BROWSER_PATHS)):
            continue

        destination = root / rebrand(relative)
        if destination != source and os.path.lexists(destination):
            parser.error(f"rename destination already exists: {destination}")
        if destination in destinations:
            parser.error(f"multiple files map to {destination}")
        destinations.add(destination)

        changed = None
        if source.is_symlink():
            target = os.readlink(source)
            new_target = rebrand(target)
            if new_target != target:
                changed = new_target
        elif not under(relative, ("emscripten/apps/wavacity/share",)):
            data = source.read_bytes()
            if b"\0" not in data:
                try:
                    text = data.decode("utf-8")
                except UnicodeDecodeError:
                    text = None
                if text is not None:
                    new_text = "".join(
                        rebrand_line(line, relative)
                        for line in text.splitlines(keepends=True))
                    if new_text != text:
                        changed = new_text.encode("utf-8")
        if destination != source or changed is not None:
            edits.append((source, destination, changed))

    for source, destination, changed in edits:
        if args.dry_run:
            description = str(source.relative_to(root))
            if source != destination:
                description += f" -> {destination.relative_to(root)}"
            print(description)
            continue
        if source != destination:
            destination.parent.mkdir(parents=True, exist_ok=True)
            source.rename(destination)
        if isinstance(changed, str):
            replacement = destination.with_name(destination.name + ".rename-link")
            replacement.symlink_to(changed)
            replacement.replace(destination)
        elif changed is not None:
            destination.write_bytes(changed)

    moved = sum(source != destination for source, destination, _ in edits)
    verb = "Would update" if args.dry_run else "Updated"
    print(f"{verb} {len(edits)} tracked paths ({moved} renamed).")


if __name__ == "__main__":
    main()
PY
