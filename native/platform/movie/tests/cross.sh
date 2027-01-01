#!/bin/sh
# From the repository's root: the film tests for another machine.
#   cross.sh windows|linux|android [OUTDIR]
# makes OUTDIR/compute (every number of both nets, compare it with another
# machine's by compare.py) and OUTDIR/movie (movie_test over the real decoder).
set -eu
target=${1:?windows, linux or android}
out=${2:-build/film-port/cross}/$target
mkdir -p "$out"
ninja=build/native/$target-$([ "$target" = windows ] && echo d3d || echo vulkan)/build.ninja
# the game's own compiler and flags, so that what is tested is what ships
cc=$(awk '/^rule c$/ { getline; sub(/^ *command = /, ""); sub(/ -MMD.*/, ""); print; exit }' "$ninja")
hostcc=$(awk '/^rule hostc$/ { getline; sub(/^ *command = /, ""); sub(/ -MMD.*/, ""); print; exit }' "$ninja")
asm=$(awk '/^rule asm$/ { getline; sub(/^ *command = /, ""); sub(/ -MMD.*/, ""); print; exit }' "$ninja")
m=native/platform/movie r=native/platform/render
obj() { # COMPILER SOURCE NAME [FLAGS]
    c=$1 s=$2 n=$3
    shift 3
    $c "$@" -c "$s" -o "$out/$n.o"
}
for f in str mdec xa mov window motion; do obj "$cc" $m/$f.c $f; done
obj "$cc" $m/sharp.c sharp -DFILM_TEST_REQUIRE_GPU -DFILM_TEST_TIMING
obj "$asm" native/models/films.S films
common="$out/films.o"
case $target in
windows)
    api=-DFILM_TEST_D3D
    obj "$hostcc" native/platform/host/win32/host_win32.c host
    for f in film_d3d rdr_d3d rdr_d3d11 rdr_d3d12; do obj "$cc" $r/d3d/$f.c $f -DFILM_TEST_TIMING; common="$common $out/$f.o"; done
    link="x86_64-w64-mingw32-g++ -static" libs="-lkernel32 -luser32 -lgdi32 -lwinmm -lole32 -luuid -ladvapi32 -lshell32" exe=.exe ;;
*)
    api=-DFILM_TEST_VK
    obj "$hostcc" native/platform/host/posix/host_posix.c host
    obj "$cc" $r/vulkan/rdr_vulkan.c rdr_vulkan -DFILM_TEST_TIMING
    common="$common $out/rdr_vulkan.o"
    link=$(awk '/^rule link$/ { getline; sub(/^ *command = /, ""); sub(/ -o .*/, ""); print; exit }' "$ninja" |
           sed 's/ -shared//; s/ -Wl,-soname,[^ ]*//; s/ -Wl,-u,[^ ]*//; s/ -Wl,--wrap=[a-z]*//g')
    libs="-ldl -lm" exe=
    [ "$target" = android ] || libs="$libs -lpthread -static-libstdc++ -static-libgcc" ;;
esac
[ "$target" != android ] || { obj "$hostcc" $m/tests/no_apk.c no_apk; common="$common $out/no_apk.o"; }
obj "$cc" $m/tests/compute.c compute $api
obj "$cc" $m/tests/vulkan_movie.c movie $api -DFILM_TEST_TIMING
$link -o "$out/compute$exe" "$out/compute.o" $common "$out/host.o" $libs
$link -o "$out/movie$exe" "$out/movie.o" "$out/str.o" "$out/mdec.o" "$out/xa.o" "$out/mov.o" "$out/sharp.o" "$out/window.o" "$out/motion.o" $common "$out/host.o" $libs
rm -f "$out"/*.o
ls -l "$out"
