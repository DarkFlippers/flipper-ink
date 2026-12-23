#!/bin/sh
# Render every screen on the PC and check its layout.
# FW      = firmware checkout, for lib/u8g2 (default: Unleashed next to this repo)
# SCREENS = C file that defines ink_screens[] and ink_screens_count (default: ../gallery/screens.c)
# CC      = any gcc
set -e
unset CDPATH
full() { (cd "$(dirname "$1")" && echo "$(pwd)/$(basename "$1")"); }
HERE=$(cd "$(dirname "$0")" && pwd)
FW=$(full "${FW:-$HERE/../../Unleashed}"); SCREENS=$(full "${SCREENS:-$HERE/../gallery/screens.c}"); CC=${CC:-gcc}
[ -f "$FW/lib/u8g2/u8g2.h" ] || { echo "No lib/u8g2 in $FW. Set FW to a firmware checkout"; exit 1; }
cd "$HERE"; mkdir -p out; rm -f out/*.raw
# Built every time: a kept copy could belong to another firmware
cd out; rm -f ./*.o u8g2.a
for f in "$FW"/lib/u8g2/u8g2_*.c "$FW"/lib/u8g2/u8x8_*.c; do
  case $f in *u8g2_glue.c|*u8g2_fonts.c) ;; *) $CC -O1 -w -I"$FW/lib/u8g2" -c "$f" & ;; esac
done
$CC -O0 -w -I"$FW/lib/u8g2" -c "$FW/lib/u8g2/u8g2_fonts.c"
wait; ar rcs u8g2.a ./*.o; cd ..
$CC -std=gnu11 -O1 -Wall -Wextra -Wno-unused-parameter -Ishim -I.. -I../ink -I../gallery -I"$FW/lib/u8g2" render.c stubs.c ../ink/ink.c "$SCREENS" out/u8g2.a -lm -o out/render
./out/render out
