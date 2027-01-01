#!/bin/sh
# From native/, compare the player's final pixels on matching moving sequences.
set -eu
before=${1:?baseline model root}
after=${2:?candidate model root}
unset FF7_PLAIN_FILMS FF7_STEADY_FILMS FF7_FILM_GPU
dir=$(mktemp -d)
trap 'rm -f "$dir/measure"; rmdir "$dir"' EXIT
clang -O3 -std=gnu11 -fobjc-arc -DFF7_FILM_COMPUTE -DFILM_TEST_REQUIRE_GPU \
    -Iplatform/include -Iplatform/host platform/movie/str.c platform/movie/mdec.c \
    platform/movie/sharp.c platform/movie/window.c platform/movie/motion.c platform/movie/dots.c platform/movie/tests/steady.c platform/host/posix/host_posix.c \
    platform/host/apple/film_gpu.m -framework Foundation -framework Metal \
    -framework MetalPerformanceShadersGraph -framework MetalPerformanceShaders -o "$dir/measure"
for net in 1 2; do
    for clip in OPENINGE.MOV:980 BIKEGET.MOV:102 FUNERAL.STR:220 ENDING2E.MOV:1020; do
        for root in "$before" "$after"; do
            echo "$net $clip $root"
            FF7_FILM_AUTO="$root" "$dir/measure" "../build/native/data/psx/movies/${clip%:*}" "${clip#*:}" 40 "$net"
        done
    done
done
