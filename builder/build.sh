#!/bin/sh
# builder/build.sh: build Final Fantasy VII Builder for macOS, Windows and Linux.
#
#   builder/build.sh [macos] [windows] [linux]   (none named: all three)
#
#   build/builder/dist/
#     FinalFantasyVIIBuilder-VERSION-macOS.zip              Final Fantasy VII Builder.app, universal: builds the game for
#                                                           the Mac, the iPhone and iPad, or Android
#     FinalFantasyVIIBuilder-VERSION-Windows.zip            Final Fantasy VII Builder\FinalFantasyVIIBuilder.exe and
#                                                           game\, x64: for Windows or Android
#     FinalFantasyVIIBuilder-VERSION-Linux-x86_64.AppImage  the GTK 3 builder with the game in it
#     FinalFantasyVIIBuilder-VERSION-Linux-arm64.AppImage   (usr/share/final-fantasy-vii-builder/game), for a PC and for
#                                                           a computer with an ARM processor: each for Linux on
#                                                           either, or Android
#     Every one of them builds for Android on ARM and on x86-64.
#
# Each carries the native game (native/) for each system it builds for, compiled with none of the discs' data
# (native/build.sh, BARE=1): the Builder's converter (src/convert) makes that of the player's own discs.
# check_payload.py proves it before anything is packed. All five disc images are needed for that proof, and for the MD5 of
# what is made of them, which the Builder checks its own against.
#
# All of it is built from a commit laid out in build/builder, never from the files being worked on: what is given away
# is what is committed.
#
#   env: REV         the commit (default: HEAD)
#        HERE=1      from the files as they are, to try something out: release.sh takes none of it
#        VERSION     MAJOR.MINOR (default: the commit's builder/VERSION). It is the game's version too, and Android's
#                    version number for it, which must never go down
#        CLEAN=1     compile everything again, not only what changed since the last run
#        ORIG        the folder with ff7.exe of your copy, from setup.sh (default: orig)
#        DISCS       the folder with FF7INSTALL.iso and psx/, with your PlayStation discs in it (default: reference)
#        TOOLCHAINS  the folder with linux/ and windows/ (default: ../brally/tools/toolchains, as for native/build.sh)
#        ANDROID_HOME, ANDROID_NDK_HOME
#
# Runs on a Mac. Needs what the game's builds need (native/build.sh, native/package_*.sh): Xcode with the iOS SDK, ninja,
# mingw-w64, the Android SDK and NDK; for Linux the two sysroots, LLVM's ld.lld, pkg-config, the two AppImage runtimes
# and mksquashfs.
set -eu
DO_MAC=1 DO_WIN=1 DO_LINUX=1
if [ $# -gt 0 ]; then
    DO_MAC= DO_WIN= DO_LINUX=
    for a in "$@"; do
        case $a in macos) DO_MAC=1;; windows) DO_WIN=1;; linux) DO_LINUX=1;;
                   *) echo "build.sh: macos, windows or linux (got $a)" >&2; exit 2;; esac
    done
fi
cd "$(dirname "$0")/.."
ROOT=$PWD
MAIN=$(dirname "$(git rev-parse --path-format=absolute --git-common-dir)")  # the checkout, where this is a worktree of it
NAME="Final Fantasy VII Builder"
EXE=FinalFantasyVIIBuilder
ID=final-fantasy-vii-builder
P=ff7                                   # the game's program
B=$ROOT/build/builder
DIST=$B/dist
T=$B/tree                               # the source
S=$T/builder
G=$B/gen
die() { echo "build.sh: $*" >&2; exit 1; }
ORIG=${ORIG:-$MAIN/orig}
DISCS=${DISCS:-$MAIN/reference}
export TOOLCHAINS="${TOOLCHAINS:-$(dirname "$MAIN")/brally/tools/toolchains}"
LLD=$(command -v ld.lld || echo /opt/homebrew/opt/lld/bin/ld.lld)
if command -v brew >/dev/null; then
    : "${ANDROID_HOME:=$(brew --prefix)/share/android-commandlinetools}"
    : "${ANDROID_NDK_HOME:=$(brew --prefix)/share/android-ndk}"
fi
export ANDROID_HOME ANDROID_NDK_HOME
LLVM=$(ls -d "$ANDROID_NDK_HOME"/toolchains/llvm/prebuilt/*/bin | head -1)    # its strip reads any system's files
[ -f "$ORIG/ff7.exe" ] || die "there is no $ORIG/ff7.exe (setup.sh)"
PC=$DISCS/FF7INSTALL.iso
disc() { find "$DISCS/psx" -name "$1" -type f | head -1; }
USA1=$(disc '*(USA) (Disc 1).bin') USA2=$(disc '*(USA) (Disc 2).bin') USA3=$(disc '*(USA) (Disc 3).bin')
JAPAN=$(disc '*International (Japan) (Disc 1).bin')
for f in "$PC" "$USA1" "$USA2" "$USA3" "$JAPAN"; do [ -f "$f" ] || die "a disc's image is missing in $DISCS"; done

clear_out() {                           # folders of build/builder
    for n in "$@"; do rm -rf "${B:?}/${n:?}"; done
}

# ---- the source: only what differs is written, so the rest is not compiled again
REV=$(git rev-parse --verify "${REV:-HEAD}^{commit}")
[ -z "${CLEAN:-}" ] || clear_out tree
clear_out new log
mkdir -p "$B/new" "$T" "$DIST" "$B/log" "$G"
if [ "${HERE:-0}" = 1 ]; then
    git ls-files -co --exclude-standard | while IFS= read -r f; do [ -L "$f" ] || [ ! -f "$f" ] || printf '%s\n' "$f"; done |
        rsync -a --files-from=- ./ "$B/new/"
    FROM="the files as they are"
else
    git archive "$REV" | tar -x -C "$B/new"
    FROM=$(git log -1 --format=%h "$REV")
fi
# (what is made in the tree stays: build/, and the parts of native/ that nativize and datalift.py write)
rsync -rlp --checksum --delete --exclude=/build --exclude=/orig --exclude=/native/src --exclude=/native/gen \
    --exclude=/native/include/game "$B/new/" "$T/"
clear_out new
ln -sfn "$ORIG" "$T/orig"

VERSION=${VERSION:-$(cat "$S/VERSION")}
case $VERSION in
    *[!0-9.]*|*.*.*|.*|*.) die "VERSION is MAJOR.MINOR (got $VERSION)";;
    *.*) ;;
    *) die "VERSION is MAJOR.MINOR (got $VERSION)";;
esac
MAJOR=${VERSION%%.*}
MINOR=$(echo "${VERSION#*.}" | sed 's/^0*\([0-9]\)/\1/')
export VERSION VERSION_CODE=$((MAJOR * 1000 + MINOR)) BUILD_NUMBER=$((MAJOR * 1000 + MINOR))
echo "$NAME $VERSION, from $FROM"

# ---- the game for each system, all at once, the processors shared out among them
# first, once, what they are all made of: the core and the lists of the data (ninja -n: nothing is compiled yet)
(cd "$T" && env -u FF7_DATA HOST=null RENDER=null BARE=1 GEN=1 DISCS=/nonexistent native/build.sh -n) > "$B/log/generate.log" 2>&1 ||
    { tail -20 "$B/log/generate.log" >&2; die "the game's source could not be made ($B/log/generate.log)"; }
TARGETS="android-arm64 android-x86_64"
[ -z "$DO_MAC" ] || TARGETS="$TARGETS macos-arm64 macos-x86_64 ios"
[ -z "$DO_WIN" ] || TARGETS="$TARGETS windows"
[ -z "$DO_LINUX" ] || TARGETS="$TARGETS linux-x86_64 linux-arm64"
# shellcheck disable=SC2086
set -- $TARGETS
JOBS=$(($(sysctl -n hw.ncpu) / $# + 1))
game() {                                # target
    cd "$T"
    export GEN=0 LOCK=0 BARE=1 JOBS
    case $1 in
        android-*) ARCH=${1#android-} native/package_android.sh --bare;;
        ios) native/package_ios.sh --bare;;
        *-*) HOST=${1%%-*} ARCH=${1#*-} native/build.sh;;
        *) HOST=$1 native/build.sh;;
    esac
}
clear_out failed
mkdir "$B/failed"
for t in $TARGETS; do
    { if (game "$t") > "$B/log/$t.log" 2>&1; then echo "built $t"; else : > "$B/failed/$t"; fi; } &
done
wait
if [ -n "$(ls "$B/failed")" ]; then
    for f in $(ls "$B/failed"); do
        grep -iE "error|package_|build:" "$B/log/$f.log" | head -10 >&2
        echo "build.sh: the game did not build ($B/log/$f.log)" >&2
    done
    exit 1
fi
N=$T/build/native

# ---- the payload: the game packed for each system
fill() {                                # a file with @TITLE@, @PROG@, @VERSION@ in it, where it goes
    sed -e "s/@TITLE@/Final Fantasy VII/g" -e "s/@PROG@/$P/g" -e "s/@VERSION@/$VERSION/g" "$1" > "$2"
}
# the libraries in it name the files that they were built from, in their assertions: without this machine's folders
unnamed() {
    python3 - "$1" "$HOME" <<'PY'
import re, sys
path, home = sys.argv[1], sys.argv[2].encode()
b = open(path, 'rb').read()
b = re.sub(re.escape(home) + rb'/[^\0]*?/((?:sysroot|sdl3)[^/\0]*/[^\0]*)', lambda m: m.group(1) + bytes(len(m.group(0)) - len(m.group(1))), b)
open(path, 'wb').write(b)
PY
}
clear_out payload
mkdir -p "$B/payload/android"
cp "$N/android-vulkan-bare/FinalFantasyVII.apk" "$B/payload/android/android-arm64.apk"
cp "$N/android-vulkan-x86_64-bare/FinalFantasyVII.apk" "$B/payload/android/android-x86_64.apk"
if [ -n "$DO_MAC" ]; then
    D=$B/payload/macos
    mkdir -p "$D"
    (cd "$T" && native/package_app.sh --bare --no-build) > "$B/log/macos.log" 2>&1 || { cat "$B/log/macos.log" >&2; exit 1; }
    cp -R "$N/macos-metal-bare/Final Fantasy VII.app" "$D/mac"
    codesign --force --sign - "$D/mac" 2>/dev/null
    cp -R "$N/ios-device-metal-bare/Final Fantasy VII.app" "$D/ios"
    xcrun vtool -show-build "$D/ios/$P" | grep -q 'platform IOS$' || die "the iPhone's game is not a device's"
    cp "$B/payload/android/"*.apk "$S/src/mac/ios_sign.sh" "$D/"
fi
if [ -n "$DO_WIN" ]; then
    D=$B/payload/windows
    mkdir -p "$D/windows"
    x86_64-w64-mingw32-strip -o "$D/windows/$P.exe" "$N/windows-d3d-bare/$P.exe"
    unnamed "$D/windows/$P.exe"
    fill "$S/README.game.txt" "$D/windows/README.txt"
    perl -pi -e 's/\n/\r\n/' "$D/windows/README.txt"
    cp "$B/payload/android/"*.apk "$D/"
fi
if [ -n "$DO_LINUX" ]; then
    for CPU in x86_64 aarch64; do
        D=$B/payload/linux/linux-$CPU
        [ $CPU = x86_64 ] && FROM=linux-vulkan-bare || FROM=linux-vulkan-arm64-bare
        mkdir -p "$D"
        "$LLVM/llvm-strip" -o "$D/$P" "$N/$FROM/$P"
        unnamed "$D/$P"
        cp "$N/$FROM/icon.png" "$D/"
        fill "$S/linux/game.desktop" "$D/$P.desktop"
        fill "$S/linux/install.sh" "$D/install.sh"
        fill "$S/README.game.txt" "$D/README.txt"
        chmod 755 "$D/$P" "$D/install.sh"
    done
    cp "$B/payload/android/"*.apk "$B/payload/linux/"
fi

# ---- the converter: its lists, and the sum of what it makes of the discs, with the Japanese one and without
clear_out data
"$S/tools/fc_build.sh" "$G/convert" "-ffile-prefix-map=$B=."
"$G/convert" - "$PC" "$USA1" "$USA2" "$USA3" > "$G/sum" 2> "$B/log/convert.log" &
"$G/convert" "$B/data" "$PC" "$USA1" "$USA2" "$USA3" "$JAPAN" > "$G/sum_japanese" 2> "$B/log/convert_japanese.log" ||
    { tail -3 "$B/log/convert_japanese.log" >&2; exit 1; }
wait $! || { tail -3 "$B/log/convert.log" >&2; exit 1; }
cat > "$G/data_md5.h" <<EOF
/* data_md5.h: made by builder/build.sh */
#define RB_DATA_MD5 "$(cat "$G/sum")"
#define RB_DATA_JAPANESE_MD5 "$(cat "$G/sum_japanese")"
EOF
CORE="-std=gnu11 -O2 -Wall -Wextra -Wno-missing-field-initializers -DRB_VERSION=\"$VERSION\" -I$S/src/core -I$S/src/convert -I$G"
CORE="$CORE -ffile-prefix-map=$B=."
SOURCES="$(ls "$S"/src/core/*.c "$S"/src/convert/*.c) $G/convert.tables.c"
set --                                  # what is given away, for the proofs

# shellcheck disable=SC2086
# ---- macOS: Final Fantasy VII Builder.app
if [ -n "$DO_MAC" ]; then
    APP="$B/mac/$NAME.app"
    clear_out mac
    mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources"
    clang -arch arm64 -arch x86_64 -mmacosx-version-min=12.0 -fobjc-arc $CORE $SOURCES "$S/src/mac/main.m" \
        -framework Cocoa -o "$APP/Contents/MacOS/$EXE"
    strip "$APP/Contents/MacOS/$EXE"
    cp "$T/native/icon/macos.icns" "$APP/Contents/Resources/AppIcon.icns"
    sed "s/@VERSION@/$VERSION/g" "$S/src/mac/Info.plist" > "$APP/Contents/Info.plist"
    printf 'APPL????' > "$APP/Contents/PkgInfo"
    cp -R "$B/payload/macos" "$APP/Contents/Resources/payload"
    codesign --force --sign - "$APP"
    codesign --verify --strict "$APP"
    set -- "$@" "$B/mac"
fi

# ---- Windows: the program, and the game beside it as plain files: it carries no program in itself
if [ -n "$DO_WIN" ]; then
    W="$B/win/$NAME"
    O=$B/win/obj
    clear_out win
    mkdir -p "$W" "$O"
    cat > "$O/payload.h" <<EOF
#define RB_VER_MAJOR $MAJOR
#define RB_VER_MINOR $MINOR
#define RB_VERSION_STR "$VERSION"
EOF
    cp "$T/native/icon/windows.ico" "$O/icon.ico"
    x86_64-w64-mingw32-windres -I"$O" -I"$S/src/win" "$S/src/win/builder.rc" -O coff -o "$O/res.o"
    # shellcheck disable=SC2086
    x86_64-w64-mingw32-gcc -municode -mwindows -static -s -DUNICODE -D_UNICODE $CORE $SOURCES "$S/src/win/main.c" "$O/res.o" \
        -lcomctl32 -lole32 -lshell32 -luuid -lbcrypt -o "$W/$EXE.exe"
    cp -R "$B/payload/windows" "$W/game"
    set -- "$@" "$W"
fi

# ---- Linux: what the AppImages hold. GTK is the Steam Runtime's for both: its headers are the same for either processor, and for ARM
# its libraries are turned into stubs, the names in them and no code, which is all that is linked against.
if [ -n "$DO_LINUX" ]; then
    SR=$TOOLCHAINS/linux/sysroot
    GTK_FLAGS=$(PKG_CONFIG_SYSROOT_DIR=$SR PKG_CONFIG_LIBDIR=$SR/usr/lib/x86_64-linux-gnu/pkgconfig:$SR/usr/share/pkgconfig \
                pkg-config --cflags gtk+-3.0 | sed "s|-I$SR/usr/include ||")     # (the C library's are the sysroot's own)
    GTK_LIBS="gtk-3 gdk-3 pango-1.0 gdk_pixbuf-2.0 gio-2.0 gobject-2.0 glib-2.0"
    clear_out linux
    mkdir -p "$B/linux/stubs"
    for l in $GTK_LIBS; do
        "$LLVM/llvm-ifs" --input-format=ELF --strip-ifs-target --output-ifs="$B/linux/stubs/lib$l.ifs" "$SR/usr/lib/x86_64-linux-gnu/lib$l.so"
        "$LLVM/llvm-ifs" --input-format=IFS --arch=AArch64 --bitwidth=64 --endianness=little \
            --output-elf="$B/linux/stubs/lib$l.so" "$B/linux/stubs/lib$l.ifs"
    done
    for CPU in x86_64 aarch64; do
        AD=$B/linux/$CPU/$EXE.AppDir
        mkdir -p "$AD/usr/bin" "$AD/usr/share/$ID"
        if [ $CPU = x86_64 ]; then LIBS=$SR/usr/lib/x86_64-linux-gnu CSR=$SR; else LIBS=$B/linux/stubs CSR=$TOOLCHAINS/linux/sysroot-arm64; fi
        # shellcheck disable=SC2086,SC2046
        clang --target=$CPU-linux-gnu --sysroot="$CSR" --ld-path="$LLD" $CORE -D_GNU_SOURCE -Wno-unused-command-line-argument $GTK_FLAGS \
            $SOURCES "$S/src/linux/main.c" -L"$LIBS" -Wl,--as-needed $(printf ' -l%s' $GTK_LIBS) -lpthread -lm -o "$AD/usr/bin/$EXE"
        "$LLVM/llvm-strip" "$AD/usr/bin/$EXE"
        chmod 755 "$AD/usr/bin/$EXE"
        cp -R "$B/payload/linux" "$AD/usr/share/$ID/game"
        ln -s usr/bin/$EXE "$AD/AppRun"
        cp "$T/native/icon/linux.png" "$AD/$ID.png"
        ln -s $ID.png "$AD/.DirIcon"
        cat > "$AD/$ID.desktop" <<EOF
[Desktop Entry]
Type=Application
Name=$NAME
Comment=Builds Final Fantasy VII from your own discs
Exec=$EXE
Icon=$ID
Terminal=false
Categories=Game;
X-AppImage-Version=$VERSION
EOF
        set -- "$@" "$AD"
    done
fi

# ---- the proofs: no data of the discs in it, no folder of this machine's and not its user's name
python3 "$S/check_payload.py" "$B/data" --in "$@"
if grep -rlaF -e "$HOME" -e "/$(id -un)/" "$@"; then
    die "those name this machine's folders"
fi
clear_out data

# ---- the downloads
clear_out dist/REV
if [ -n "$DO_MAC" ]; then
    find "$DIST" -name "$EXE-*-macOS.zip" -type f -delete
    ditto -c -k --norsrc --keepParent "$APP" "$DIST/$EXE-$VERSION-macOS.zip"
fi
if [ -n "$DO_WIN" ]; then
    find "$DIST" -name "$EXE-*-Windows.zip" -type f -delete
    (cd "$B/win" && zip -qrX "$DIST/$EXE-$VERSION-Windows.zip" "$NAME")
fi
if [ -n "$DO_LINUX" ]; then             # the AppImage's runtime with a squashfs of the AppDir after it
    find "$DIST" \( -name "$EXE-*-Linux-x86_64.AppImage" -o -name "$EXE-*-Linux-arm64.AppImage" \) -type f -delete
    for CPU in x86_64 aarch64; do
        [ $CPU = aarch64 ] && NAMED=arm64 || NAMED=x86_64
        IMAGE=$DIST/$EXE-$VERSION-Linux-$NAMED.AppImage
        mksquashfs "$B/linux/$CPU/$EXE.AppDir" "$B/linux/$CPU.squashfs" -root-owned -noappend -no-xattrs -comp zstd -quiet -no-progress
        cat "$TOOLCHAINS/linux/appimage/runtime-$CPU" "$B/linux/$CPU.squashfs" > "$IMAGE"
        chmod 755 "$IMAGE"
    done
fi
# the commit the files are from: said only when all three were made from it at once
[ "$DO_MAC$DO_WIN$DO_LINUX${HERE:-0}" != 1110 ] || echo "$REV" > "$DIST/REV"
ls -l "$DIST"
