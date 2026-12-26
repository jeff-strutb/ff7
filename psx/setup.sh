#!/bin/sh
# Stage what the PlayStation build needs inside this repository. Nothing is installed.
#
#   orig/psx/                     the game's programs, taken off reference/Final Fantasy VII (USA) (Disc 1)/*.bin
#   orig/psx-jp/                  the Japanese International release's, when
#                                 reference/Final Fantasy VII International (Japan) (Disc 1)/*.bin is there
#   psx/tools/toolchain/gcc272/   GCC 2.7.2's cpp and cc1, copied from where GCC272 points
#                                 (default: ../snowboardkids/tools/toolchains/kmcgcc272)
#   psx/tools/toolchain/gcc263/   GCC 2.6.3's cpp and cc1, made by psx/tools/build_gcc263.sh;
#                                 looked for here, not made
#
# None of it is ever tracked. It also looks for python3 and LLVM's assembler. Safe to run again.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT"
sum() { shasum -a 256 "$1" | cut -d' ' -f1; }

echo "== disc"
DISC="reference/psx/Final Fantasy VII (USA) (Disc 1)/Final Fantasy VII (USA) (Disc 1).bin"
[ -f "$DISC" ] || DISC="reference/Final Fantasy VII (USA) (Disc 1)/Final Fantasy VII (USA) (Disc 1).bin"
[ -f "$DISC" ] || { echo "   missing: $DISC"; exit 1; }
if [ "$(sum "$DISC")" = 385d416b651f8ab2a9dee78718e6dd7ae5d83af37507395b990c4d7923d9e5bd ]; then echo "   SCUS-94163, disc 1, OK"
else echo "   WRONG: $DISC is not the image this tree was made from"; exit 1; fi

echo "== programs"
python3 psx/tools/extract.py
[ "$(sum orig/psx/SCUS_941.63)" = 5ea17f96e634a408151cdaa4c5c9c338a329971ca9ad479e22f14218cb79baa5 ] || { echo "   WRONG: orig/psx/SCUS_941.63"; exit 1; }

echo "== the Japanese release"
DISC="reference/psx/Final Fantasy VII International (Japan) (Disc 1)/Final Fantasy VII International (Japan) (Disc 1).bin"
[ -f "$DISC" ] || DISC="reference/Final Fantasy VII International (Japan) (Disc 1)/Final Fantasy VII International (Japan) (Disc 1).bin"
if [ ! -f "$DISC" ]; then echo "   not there; FF7_RELEASE=jp needs it, nothing else does"
elif [ "$(sum "$DISC")" = 7315f7e2a34011f0b81666c438c00dd7321c9b828123121d20a627bc288c5f3d ]; then
  echo "   SLPS-01057, disc 1, OK"
  FF7_RELEASE=jp python3 psx/tools/extract.py
  [ "$(sum orig/psx-jp/SLPS_010.57)" = 4f478678c6307254bc2a97570d877e36386aee70c4891a2fda54dafdd1caea23 ] || { echo "   WRONG: orig/psx-jp/SLPS_010.57"; exit 1; }
else echo "   WRONG: $DISC is not the image this tree was made from"; exit 1; fi

echo "== compiler"
FROM=${GCC272:-../snowboardkids/tools/toolchains/kmcgcc272}
TO=psx/tools/toolchain/gcc272
mkdir -p "$TO"
stage() {
  if [ ! -f "$TO/$1" ] || [ "$(sum "$TO/$1")" != "$2" ]; then
    [ -f "$FROM/$1" ] || { echo "   missing: $FROM/$1; set GCC272 to the directory that has it"; exit 1; }
    [ "$(sum "$FROM/$1")" = "$2" ] || { echo "   WRONG: $FROM/$1 is another release"; exit 1; }
    cp "$FROM/$1" "$TO/$1" && chmod 755 "$TO/$1"
  fi
  echo "   $1 OK"
}
stage cc1 0a6c32e4f7b44ebec2f7ad33d660d8c5861c6d25837e879a3ed06ca99b1e17eb
stage cpp e87852bd6f9a63168f1bb65c647a7811c5f2351221dc3ea87180c6cffc85c5fe
OLD=psx/tools/toolchain/gcc263
if [ -x "$OLD/cc1" ] && [ -x "$OLD/cpp" ]; then echo "   GCC 2.6.3 is there"
else echo "   missing: $OLD/cc1 and cpp; run psx/tools/build_gcc263.sh with the source of GCC 2.6.3"; exit 1; fi

echo "== assembler"
for p in /opt/homebrew/opt/llvm/bin/llvm-mc /usr/local/opt/llvm/bin/llvm-mc /usr/bin/llvm-mc "$(command -v llvm-mc || true)"; do
  [ -x "$p" ] && { echo "   $p"; MC=$p; break; }
done
[ -n "$MC" ] || { echo "   missing: llvm-mc (part of LLVM)"; exit 1; }

for p in orig/psx orig/psx-jp build/psx build/psx-jp "$TO/cc1" "$OLD/cc1"; do
  git check-ignore -q "$p" || { echo "   WRONG: git does not ignore $p"; exit 1; }
done
echo "done. Next: python3 psx/tools/asmgen.py, psx/tools/grade.py, psx/tools/build.py, psx/tools/progress.py; FF7_RELEASE=jp in front of the same for the Japanese release"
