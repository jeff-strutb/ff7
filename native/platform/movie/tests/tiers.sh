#!/bin/sh
# Run from native/. Each net is made too slow in turn: the next one must be taken. Supply a directory with full.ff7e and
# light.ff7y, or nothing for native/models.
set -eu
export FF7_FILM_AUTO="${1:-models}"
unset FF7_PLAIN_FILMS FF7_STEADY_FILMS FF7_FILM_GPU
testdir=$(mktemp -d)
trap 'rm -f "$testdir/play" "$testdir/log" "$testdir/library.log"; rmdir "$testdir"' EXIT
for target in 2 1 0; do
    clang -O3 -fobjc-arc -std=gnu11 -DFF7_FILM_COMPUTE -DFILM_TEST_REQUIRE_GPU -DFILM_TEST_SLOW_ABOVE=$target \
        -Iplatform/include -Iplatform/host platform/movie/str.c platform/movie/mdec.c \
        platform/movie/xa.c platform/movie/mov.c platform/movie/sharp.c platform/movie/window.c platform/movie/motion.c platform/movie/dots.c \
        platform/movie/tests/movie_test.c platform/host/posix/host_posix.c \
        platform/host/apple/film_gpu.m -framework Foundation -framework Metal \
        -framework MetalPerformanceShadersGraph -framework MetalPerformanceShaders -o "$testdir/play"
    "$testdir/play" shutter ../build/native/data/psx/movies/OPENINGE.MOV ../build/native/data/psx/movies/ENDING2E.MOV >"$testdir/log" 2>&1 ||
        { cat "$testdir/log"; exit 1; }
    cat "$testdir/log"
    "$testdir/play" library ../build/native/data/psx/movies "$target" 2>"$testdir/library.log" ||
        { tail "$testdir/library.log"; exit 1; }
    grep -q "^startup net $target " "$testdir/log" || exit 1
done
