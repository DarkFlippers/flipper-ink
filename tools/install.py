"""Copy Ink into an app, or update the copy it has. Usage: install.py <app folder> [--force]"""
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
SDK = REPO / "ink"
FILES = ("ink.c", "ink.h")


def version(header):
    found = re.search(rb'#define INK_VERSION\s+"([^"]+)"', header)
    return found[1].decode() if found else None


def same(a, b):
    return a.replace(b"\r\n", b"\n") == b.replace(b"\r\n", b"\n")


def released(ver, name):
    """The file as it was tagged, or None if git can't show it."""
    for path in (f"ink/{name}", name):  # 1.0.0 had the files at the top of the repo
        try:
            run = subprocess.run(["git", "-C", REPO, "show", f"v{ver}:{path}"], capture_output=True)
        except FileNotFoundError:
            return None
        if run.returncode == 0:
            return run.stdout
    return None


force = "--force" in sys.argv
args = [a for a in sys.argv[1:] if a != "--force"]
if len(args) != 1:
    sys.exit(__doc__)
app = Path(args[0])
if not (app / "application.fam").is_file():
    sys.exit(f"{app} has no application.fam, so it is not an app folder")

new = {name: (SDK / name).read_bytes() for name in FILES}
new_version = version(new["ink.h"])
copies = [p for p in app.rglob("ink.h") if version(p.read_bytes())]
if len(copies) > 1:
    sys.exit("More than one copy of Ink: " + ", ".join(map(str, copies)))
target = copies[0].parent if copies else app / "ink"

old = {name: (target / name).read_bytes() for name in FILES if (target / name).is_file()}
old_version = version(old["ink.h"]) if copies else None
if len(old) == len(FILES) and all(same(old[name], new[name]) for name in FILES):
    print(f"Ink {new_version} is already in {target}")
    sys.exit()
if copies and "ink.c" not in old:
    sys.exit(f"{target} has ink.h but no ink.c. Put both files in one folder, then run this again")
for name in old:
    if force or same(old[name], new[name]):
        continue
    if not copies:
        sys.exit(f"{target / name} exists but is not a known copy of Ink. Move it, or use --force to lose it")
    original = released(old_version, name)
    if original is None:
        sys.exit(
            f"Can't read v{old_version} from git, so edits can't be ruled out. "
            "In a git clone run git fetch --tags, or use --force"
        )
    if not same(old[name], original):
        sys.exit(f"{target / name} was edited. Move the edits out of it, or use --force to lose them")

tagged = [released(new_version, name) for name in FILES]
if not all(t is not None and same(t, new[name]) for t, name in zip(tagged, FILES)):
    print(f"Warning: this is not the tagged v{new_version}, so a later update may report it as edited")

target.mkdir(exist_ok=True)
for name in FILES:
    (target / name).write_bytes(new[name])
print(f"Ink {old_version or 'none'} -> {new_version} in {target}")
if old_version and old_version.split(".")[0] != new_version.split(".")[0]:
    print("Different major version: calls or key rules changed. Read CHANGELOG.md before building")
if not old_version:
    print("Add this line to the app's AGENTS.md or CLAUDE.md, if it has one:")
    print("  Screens the app draws itself use Ink: read the top of ink/ink.h first, and never edit ink/.")
