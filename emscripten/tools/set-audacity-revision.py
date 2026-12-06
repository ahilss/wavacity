import argparse
from pathlib import Path
import re
import subprocess


def git(*args):
    return subprocess.check_output(["git", *args], text=True).strip()


parser = argparse.ArgumentParser()
parser.add_argument("base", help="Audacity commit used for this rebase")
parser.add_argument("--checkpoint-merge", action="store_true",
                    help="identify the upstream parents of a local checkpoint")
args = parser.parse_args()
base = git("rev-parse", "--verify", args.base + "^{commit}")
cmake = git("show", base + ":CMakeLists.txt")
parts = []
for field in ("VERSION", "RELEASE", "REVISION"):
    match = re.search(r"(?im)^set\(\s*AUDACITY_" + field +
                      r"\s+(\d+)\s*\)", cmake)
    if not match:
        parser.error("Missing Audacity version field " + field)
    parts.append(match[1])

commits = [base]
checkpoint = ""
if args.checkpoint_merge:
    commits = git("show", "-s", "--format=%P", base).split()
    if len(commits) < 2:
        parser.error("Expected a merge with multiple upstream parents")
    checkpoint = base

header = Path(__file__).resolve().parents[1] / "apps/wavacity/AudacityRevision.h"
lines = [
    "#pragma once", "",
    "namespace WavacityUpstream {",
    'constexpr char Version[] = "' + ".".join(parts) + '";',
    'constexpr char Checkpoint[] = "' + checkpoint + '";',
    "constexpr const char *Commits[] = {",
    *['   "' + commit + '",' for commit in commits],
    "};", "}", "",
]
header.write_text("\n".join(lines))
