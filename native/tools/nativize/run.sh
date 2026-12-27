#!/bin/sh
# Makes the native core (native/src, native/include/game) from the decompilation (src, include).
#   run.sh [FILE...]     all of it, or the source files named
#   env: JOBS (default 4), LLVM (default: Homebrew's)
# A file under native/patch (the source's path with .patch behind it) is applied to what was made;
# one that no longer applies stops the run.
set -e
cd "$(dirname "$0")/../../.."
T=native/tools/nativize
W=build/native/nativize
LLVM=${LLVM:-$(brew --prefix llvm 2>/dev/null || echo /usr/lib/llvm)}
mkdir -p "$W/err"
. native/tools/lock.sh
lock "$W/lock"
# build.sh's note that all is up to date: it writes a new one when this has gone well
rm -f build/native/nativize.stamp

if [ ! -x "$W/nativize" ] || [ "$T/nativize.cpp" -nt "$W/nativize" ]; then
    # shellcheck disable=SC2046
    "$LLVM/bin/clang++" $("$LLVM/bin/llvm-config" --cxxflags) -fno-rtti -O1 -w "$T/nativize.cpp" -o "$W/nativize" \
        -L"$LLVM/lib" -Wl,-rpath,"$LLVM/lib" -lclang-cpp -lLLVM
fi
python3 "$T/headers.py" native/include/game "$W"

# a file that a part has replaced since leaves no old translation behind (native/src is all made here)
find native/src -name '*.cpp' 2>/dev/null | sed 's|^native/||' | grep -vxF -f "$W/files.txt" | while read -r f; do
    rm -f "native/$f" "$W/stamp/$(echo "$f" | tr / _)"
done

# only what changed: the source, its patch, the converter, or what the lists and headers say. A stamp says whether a
# patch went in, for one that is gone since has no date to go by
if [ $# -gt 0 ]; then printf '%s\n' "$@" > "$W/todo.txt"; else
    while read -r f; do
        s=$W/stamp/$(echo "$f" | tr / _)
        now=plain; if [ -f "native/patch/$f.patch" ]; then now=patched; fi
        was=; if [ -e "$s" ]; then read -r was < "$s" || was=; fi
        if [ "$was" != $now ]; then echo "$f"; continue; fi
        for n in "$f" "native/patch/$f.patch" "$W/nativize" "$W/left_out.txt" "$W/by_address.txt" "$W/game.txt" "$W/passes.txt" "$W/texts.txt" include/types.h include/globals.h include/functions.h; do
            if [ ! -e "native/$f" ] || [ ! -e "$s" ] || [ "$n" -nt "$s" ]; then echo "$f"; break; fi
        done
    done < "$W/files.txt" > "$W/todo.txt"
fi
mkdir -p "$W/stamp"
RES=$("$LLVM/bin/clang" -print-resource-dir)
FLAGS="-target i686-pc-windows-msvc -fms-extensions -std=c++98 -w -Wno-error -ferror-limit=0 -resource-dir $RES -Iinclude"
# the shared headers are read once
if [ ! -e "$W/game.pch" ] || [ "$W/nativize" -nt "$W/game.pch" ] || [ -n "$(find include -newer "$W/game.pch" -name '*.h')" ]; then
    # shellcheck disable=SC2086
    "$LLVM/bin/clang++" $FLAGS -x c++-header include/game.h -o "$W/game.pch"
fi
export W FLAGS
: > "$W/result.txt"
# shellcheck disable=SC2016
xargs -P "${JOBS:-4}" -n 1 sh -c '
    f=$1; o=native/$f; e=$W/err/$(echo "$f" | tr / _).txt; t=$W/$(echo "$f" | tr / _)
    mkdir -p "$(dirname "$o")"
    pch=; if grep -q "^#include \"game.h\"" "$f"; then pch="-include-pch $W/game.pch"; fi
    if NATIVIZE_TEXTS="$W/texts.txt" "$W/nativize" "$f" "$t" "$W/left_out.txt" "$W/by_address.txt" "$W/game.txt" "$W/passes.txt" -- $FLAGS $pch 2> "$e"; then
        how=plain
        if [ -f "native/patch/$f.patch" ]; then
            how=patched
            patch -s -F0 "$t" "native/patch/$f.patch" || { echo "FAIL $f: its patch no longer applies"; exit 0; }
        fi
        if cmp -s "$t" "$o"; then rm -f "$t"; else mv "$t" "$o"; fi
        echo $how > "$W/stamp/$(echo "$f" | tr / _)"
        if [ -s "$e" ]; then echo "NOTE $f"; else echo "OK $f"; fi
    else
        echo "FAIL $f"
    fi' _ < "$W/todo.txt" >> "$W/result.txt"
cut -d' ' -f1 "$W/result.txt" | sort | uniq -c
grep '^FAIL' "$W/result.txt" >&2 && exit 1
exit 0
