#!/bin/sh
# Update an app from 1.0.0 and from this version, in a throwaway clone. Tests committed code
set -e
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
git clone -q "$(dirname "$0")/.." "$T/repo"; cd "$T/repo"
V=$(sed -n 's/^#define INK_VERSION *"\([^"]*\)".*/\1/p' ink/ink.h)
git tag -f "v$V" >/dev/null
mkdir -p app/ink; touch app/application.fam
for f in ink.c ink.h; do git show "v1.0.0:$f" > "app/ink/$f"; done
refused() {
  rm -rf edited; cp -r app edited; echo "// mine" >> edited/ink/ink.c
  python tools/install.py edited 2>&1 | grep -q "was edited" || { echo "FAIL: edit of $1 not seen"; exit 1; }
}
refused 1.0.0
out=$(python tools/install.py app)
case $out in
  *Warning*) echo "FAIL: $out"; exit 1;;
  *"1.0.0 -> $V"*) ;;
  *) echo "FAIL: $out"; exit 1;;
esac
refused "$V"
echo "installer ok"
