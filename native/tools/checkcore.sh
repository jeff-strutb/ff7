#!/bin/sh
# Compiles the native core (or the files named) without linking, and says what is wrong with it.
#   checkcore.sh [FILE...]    env: JOBS (default 4), CFLAGS, TOP
# The shared headers are read once, into a precompiled header.
cd "$(dirname "$0")/../.."
W=build/native/check/core
mkdir -p "$W/err"
. native/tools/lock.sh
lock "$W/lock"
if [ $# -gt 0 ]; then printf '%s\n' "$@"; else find native/src -name '*.cpp'; fi > "$W/files.txt"
FLAGS="-std=c++14 -fms-extensions -fno-strict-aliasing -fwrapv -fno-exceptions -fno-rtti \
 -Wno-everything -Werror=int-to-pointer-cast -Werror=shorten-64-to-32 -ferror-limit=0 $CFLAGS \
 -Inative/include/game -Inative/include -Inative/platform/include"
# shellcheck disable=SC2086
clang++ $FLAGS -x c++-header native/include/game/game.h -o "$W/game.pch" || exit 1
export W FLAGS
: > "$W/result.txt"
# shellcheck disable=SC2016
xargs -P "${JOBS:-4}" -n 1 sh -c '
    e=$W/err/$(echo "$1" | tr / _).txt
    if clang++ $FLAGS -fsyntax-only -include-pch "$W/game.pch" "$1" 2> "$e"; then echo "OK $1"; rm -f "$e"; else echo "FAIL $1"; fi' _ < "$W/files.txt" >> "$W/result.txt"
cut -d' ' -f1 "$W/result.txt" | sort | uniq -c
grep '^FAIL' "$W/result.txt" | while read -r _ f; do cat "$W/err/$(echo "$f" | tr / _).txt"; done > "$W/errors.txt"
grep 'error:' "$W/errors.txt" | sed -E "s/^[^ ]+ //; s/'[^']*'/X/g" | sort | uniq -c | sort -rn | head -"${TOP:-25}"
