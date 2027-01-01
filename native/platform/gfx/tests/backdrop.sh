#!/bin/sh
# Run from native/ on a Mac: every field's backdrop, drawn anew and held against the original (backdrop_test.c).
#   sh platform/gfx/tests/backdrop.sh [ARGUMENTS of backdrop_test after the archive]      default: all
set -eu
out=$(mktemp -d)
trap 'rm -f "$out/test"; rmdir "$out"' EXIT
clang -O2 -fobjc-arc -ffp-contract=off -std=gnu11 -Wall -DBACKDROP_CHECK -Iplatform/include -Iplatform/host platform/gfx/backdrop_draw.c \
    platform/gfx/tests/backdrop_test.c platform/host/posix/host_posix.c platform/host/apple/film_gpu.m -framework Foundation \
    -framework Metal -framework MetalPerformanceShadersGraph -framework MetalPerformanceShaders -o "$out/test"
[ $# != 0 ] || set -- all
NET=${NET:-models/full.ff7e} "$out/test" "${ARCHIVE:-../build/native/data/field/flevel.lgp}" "$@"
