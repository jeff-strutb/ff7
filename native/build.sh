#!/bin/sh
# Builds the native port into build/native/$HOST-$RENDER (ff7, ff7.exe, or libff7.so for Android).
# package_app.sh, package_ios.sh and package_android.sh make an app of it.
#
#   native/build.sh [ninja or make arguments]
#
#   HOST     macos | linux | windows | ios | android | null (no window, sound or input: for checks)
#            default: this machine
#   RENDER   metal | vulkan | d3d | null      default: metal, vulkan or d3d by HOST
#            (d3d is Direct3D 12, with 11 behind it)
#   IOS_SDK  iphonesimulator | iphoneos       default: iphonesimulator. A device's build goes to
#            ios-device-$RENDER
#   ARCH     arm64 | x86_64, for macOS, Linux and Android        default: this machine's; arm64 for Android, and
#            x86_64 for Linux from another system. A build for the other one goes to $HOST-$RENDER-$ARCH
#   BARE=1   a release (release/build.sh): with none of the game's data in it. At its first start it makes that of the
#            player's own discs (native/setup). Goes to a folder of its own, ...-bare
#   ANDROID_NDK_HOME   the Android NDK        default: Homebrew's, else the newest of the SDK's
#   JOBS     compile jobs at once             default: ninja's own choice
#   FF7_REF_CHECK=1   every pointer that goes into a record is checked (include/ref.h)
#   CFLAGS, LDFLAGS   added at the end of each command
#   VERSION  the Windows build's version      default: 1.0
#   GEN=0    leave native/src, native/gen and build/native/data as they are
#   FILM_NETS=1  the null host gets the films' large nets too (every other has them)
#   LOCK=0   with GEN=0: beside other builds, each of another kind (release/build.sh makes all of them at once)
#   TAG      a second build of the same kind, in a folder of its own
#   DISCS    the folder with your USA PlayStation discs (.bin)     default: reference/psx
#            and, for the Japanese texts, one of Final Fantasy VII International (Japan)
#   FF7_DATA your PC game's data folder; the fields with the English scripts and the list of the faces are made from it
#   TOOLCHAINS   what a build for another system needs: linux/{sysroot,sdl3}, windows/sdl3, and for Linux on ARM
#            linux/{sysroot-arm64,sdl3-arm64}
#            default: ../brally/tools/toolchains
#
# First the parts made from the player's own copy, when what they are made from has changed: the
# core (tools/nativize) and the game's data (tools/datalift.py, from orig/ff7.exe). Then
# a build file is written, for ninja or, without it, make, and run; it follows every header.
set -e
cd "$(dirname "$0")/.."
ROOT=$(pwd)
P=native/platform
B=build/native

die() { echo "build: $*" >&2; exit 1; }

case "$(uname -s)" in
    Darwin) HERE=macos ;;
    Linux) HERE=linux ;;
    MINGW*|MSYS*|CYGWIN*) HERE=windows ;;
    *) HERE=null ;;
esac
HOST=${HOST:-$HERE}
case $HOST in
    macos) RENDER=${RENDER:-metal} ;;
    linux) RENDER=${RENDER:-vulkan} ;;
    windows) RENDER=${RENDER:-d3d} ;;
    ios) RENDER=${RENDER:-metal} ;;
    android) RENDER=${RENDER:-vulkan} ;;
    null) RENDER=${RENDER:-null} ;;
    *) die "HOST is macos, linux, windows, ios, android or null, not $HOST" ;;
esac
# the system the program is for: the null host runs on this one
SYS=$HOST; [ $HOST = null ] && SYS=$HERE
case $RENDER in
    metal) [ $SYS = macos ] || [ $SYS = ios ] || die "RENDER=metal is for macOS and iOS" ;;
    d3d) [ $SYS = windows ] || die "RENDER=d3d is for Windows" ;;
    vulkan|null) ;;
    *) die "RENDER is metal, vulkan, d3d or null, not $RENDER" ;;
esac
case $SYS in macos|ios) [ $HERE = macos ] || die "a $HOST build needs a Mac" ;; esac
[ $SYS != ios ] || [ $RENDER != vulkan ] || die "RENDER=vulkan is not for iOS"
IOS_SDK=${IOS_SDK:-iphonesimulator}
case "$(uname -m)" in arm64|aarch64) MINE=arm64 ;; *) MINE=x86_64 ;; esac
case $SYS in
    ios|android) MINE=arm64 ;;
    windows) MINE=x86_64 ;;
    linux) [ $HERE = linux ] || MINE=x86_64 ;;
esac
ARCH=${ARCH:-$MINE}
case $SYS-$ARCH in
    macos-arm64|macos-x86_64|linux-arm64|linux-x86_64|android-arm64|android-x86_64|ios-arm64|windows-x86_64|null-*) ;;
    *) die "ARCH=$ARCH is not one for $HOST" ;;
esac
OUT=$HOST-$RENDER
[ $HOST-$IOS_SDK != ios-iphoneos ] || OUT=ios-device-$RENDER
[ $ARCH = $MINE ] || OUT=$OUT-$ARCH
[ "${BARE:-0}" != 1 ] || OUT=$OUT-bare
OUT=$B/$OUT${TAG:+-$TAG}
DISCS=${DISCS:-reference/psx}
TC=${TOOLCHAINS:-$ROOT/../brally/tools/toolchains}
mkdir -p "$OUT/obj"
# one build at a time: they share native/src, native/gen and the lists behind them
if [ "${LOCK:-1}" = 1 ] || [ "${GEN:-1}" = 1 ]; then
    . native/tools/lock.sh
    lock "$B/lock"
fi

# ---- what is made from the player's copy -------------------------------------------------------
# changed STAMP PATH...: something under the paths is newer than STAMP, or has come or gone
changed() {
    s=$1; shift
    find "$@" -type f ! -name '.*' ! -name '*.pyc' 2>/dev/null | LC_ALL=C sort > "$s.now"
    [ -f "$s" ] && cmp -s "$s" "$s.now" || return 0
    [ -n "$(find "$@" -type f ! -name '.*' ! -name '*.pyc' -newer "$s" 2>/dev/null | head -1)" ]
}
# the stamp has the time its step began, so that a file saved while it ran counts as newer
done_with() { mv "$1.now" "$1"; }

if [ "${GEN:-1}" = 1 ]; then
    [ -d native/src ] || rm -f $B/nativize.stamp
    [ -d native/gen ] || rm -f $B/datalift.stamp
    S=$B/nativize.stamp
    if changed $S src include native/tools/nativize native/patch native/config; then
        echo "build: the core, from src/"
        native/tools/nativize/run.sh || die "tools/nativize failed"
        done_with $S
    fi
    S=$B/datalift.stamp
    # (it reads the sources for the names they use, the platform's too)
    LIFT="orig/ff7.exe native/tools/datalift.py native/config native/patch include src $P"
    # shellcheck disable=SC2086
    if changed $S $LIFT; then
        [ -f orig/ff7.exe ] || die "orig/ff7.exe is not there: it is your own copy's (see setup.sh)"
        echo "build: the game's data, from orig/ff7.exe"
        python3 native/tools/datalift.py || die "tools/datalift.py failed"
        done_with $S
    fi
fi
# ---- what is taken from the player's PlayStation discs and PC data -----------------------------
if [ "${GEN:-1}" = 1 ]; then
    if [ -d "$DISCS" ]; then
        [ -f $B/data/psx/DRIVER.TAB ] || { echo "build: the music and sound, from the discs"
            python3 native/tools/psxsound.py --discs "$DISCS" --out $B/data/psx || die "tools/psxsound.py failed"; }
        [ -f $B/data/psx/movies/films.txt ] || { echo "build: the films, from the discs"
            python3 native/tools/psxmovies.py "$DISCS" --out $B/data/psx/movies || die "tools/psxmovies.py failed"; }
    fi
    DISC1=$(find "$DISCS" -name '*USA*Disc 1*.bin' 2>/dev/null | head -1)
    S=$B/uncensor.stamp
    [ -f $B/data/field/flevel.lgp ] && [ -f $B/data/field/english.bin ] && [ -f $B/data/wm/world_us.lgp ] || rm -f $S
    if [ -n "$FF7_DATA" ] && [ -n "$DISC1" ] && changed $S native/tools/uncensor.py native/config/script; then
        echo "build: the English scripts and the fields"
        python3 native/tools/uncensor.py --pc "$FF7_DATA" --psx "$DISC1" --out $B/data || die "tools/uncensor.py failed"
        done_with $S
    fi
    S=$B/pictures.stamp
    [ -f $B/data/psx/faces/faces.tab ] || rm -f $S
    if [ -n "$FF7_DATA" ] && [ -n "$DISC1" ] && changed $S native/tools/psxpictures.py "$DISCS"; then
        echo "build: the pictures the PC release left out, from the discs"
        python3 native/tools/psxpictures.py --pc "$FF7_DATA" --discs "$DISCS" --out $B/data/psx || die "tools/psxpictures.py failed"
        done_with $S
    fi
    # after the fields: the texts are found by places in their scripts
    S=$B/japanese_fields.stamp
    [ -f $B/data/ja/field.bin ] && [ -f $B/data/ja/world.bin ] || rm -f $S
    if [ -n "$FF7_DATA" ] && [ -n "$(find "$DISCS" -name '*Japan*.bin' 2>/dev/null | head -1)" ] &&
       changed $S native/tools/japanese_fields.py native/tools/ja_letters.py native/tools/uncensor.py native/tools/psxsound.py $B/data/field $B/data/wm "$DISCS"; then
        echo "build: the Japanese text of the fields and the world map, from the discs"
        python3 native/tools/japanese_fields.py --pc "$FF7_DATA" --discs "$DISCS" --out $B/data || die "tools/japanese_fields.py failed"
        done_with $S
    fi
    S=$B/japanese.stamp
    [ -f $B/data/ja/font.tex ] && [ -f $B/data/ja/words.bin ] && [ -f $B/data/ja/pic/ehelp1.tim ] || rm -f $S
    if [ -n "$FF7_DATA" ] && [ -n "$(find "$DISCS" -name '*Japan*.bin' 2>/dev/null | head -1)" ] &&
       changed $S native/tools/japanese.py native/tools/japanese_pictures.py native/tools/ja_letters.py native/tools/psxpictures.py \
               native/tools/psxsound.py native/config/japanese "$DISCS"; then
        echo "build: the Japanese letters, words and pictures, from the discs"
        python3 native/tools/japanese.py --pc "$FF7_DATA" --discs "$DISCS" --out $B/data/ja || die "tools/japanese.py failed"
        done_with $S
    fi
fi

# ---- the compiler and the system's libraries ------------------------------------------------------
CC=${CC:-clang}
OPT="-O2 -g -fsigned-char -fno-strict-aliasing -fwrapv -ffp-contract=off"
[ "${FF7_REF_CHECK:-0}" = 1 ] && OPT="$OPT -DFF7_REF_CHECK"
# (it is given away: no file is named by where it is on this machine)
[ "${BARE:-0}" != 1 ] || OPT="$OPT -DFF7_BARE -ffile-prefix-map=$ROOT=."
INC="-I$P/include -I$P/host -I$P/render -Inative/include"
EXE='' BIN='' HOSTFLAGS='' PLATFLAGS='' LIBS='' CXXTARGET='' TARGET_C=''
case $SYS in
macos)
    TARGET="-arch $ARCH -mmacosx-version-min=12.0"
    LINK="$CC $TARGET --driver-mode=g++"
    OSDIRS="posix macos"
    LIBS="-framework Foundation"
    [ $HOST != macos ] || LIBS="$LIBS -framework Cocoa -framework QuartzCore -framework AudioToolbox -framework GameController -framework CoreHaptics"
    ;;
ios)
    # Xcode's clang, for iOS and iPadOS 15 and later
    OSDIRS="posix ios"
    case $IOS_SDK in
    iphonesimulator) TARGET="-target arm64-apple-ios15.0-simulator" ;;
    iphoneos) TARGET="-target arm64-apple-ios15.0" ;;
    *) die "IOS_SDK is iphonesimulator or iphoneos, not $IOS_SDK" ;;
    esac
    unset MACOSX_DEPLOYMENT_TARGET
    CC=$(xcrun -sdk $IOS_SDK -f clang) || die "no Xcode with the $IOS_SDK SDK"
    TARGET="$TARGET -isysroot $(xcrun -sdk $IOS_SDK --show-sdk-path) -fno-math-errno"
    LINK="$CC $TARGET --driver-mode=g++"
    LIBS="-framework Foundation -framework UIKit -framework QuartzCore -framework CoreGraphics -framework AudioToolbox"
    LIBS="$LIBS -framework AVFoundation -framework GameController -framework CoreHaptics"
    ;;
android)
    # the NDK's clang, for Android 8 (API 26) and later
    OSDIRS="posix android"
    NDK=${ANDROID_NDK_HOME:-}
    if [ -z "$NDK" ]; then
        for d in /opt/homebrew/share/android-ndk /usr/local/share/android-ndk \
                 "${ANDROID_HOME:-$HOME/Library/Android/sdk}"/ndk/* "$HOME"/Android/Sdk/ndk/*; do
            [ -d "$d/toolchains/llvm/prebuilt" ] || continue
            NDK=$d
            case $d in */share/*) break ;; esac
        done
    fi
    [ -d "$NDK/toolchains/llvm/prebuilt" ] || die "no Android NDK (ANDROID_NDK_HOME)"
    for CC in "$NDK"/toolchains/llvm/prebuilt/*/bin/clang; do :; done
    case $ARCH in arm64) TARGET=aarch64 ;; *) TARGET=$ARCH ;; esac
    TARGET="--target=$TARGET-linux-android26 -fPIC -fvisibility=hidden -fno-math-errno"
    BIN=libff7.so
    # the system loads it as a library, on phones with pages of 16 KB too; the files in the package are
    # found by host/android/apk.c
    LINK="$CC $TARGET --driver-mode=g++ -shared -static-libstdc++ -Wl,-soname,$BIN -Wl,-z,max-page-size=16384"
    LINK="$LINK -Wl,--no-undefined -Wl,-u,ANativeActivity_onCreate -Wl,--wrap=fopen -Wl,--wrap=stat"
    HOSTFLAGS="-I$NDK/sources/android/native_app_glue -Wno-unused-parameter"
    LIBS="-landroid -llog -laaudio -ldl -lm"
    ;;
linux)
    OSDIRS="posix linux"
    # The program lies low in memory, not where the system would put it: include/ref.h
    if [ $HERE = linux ]; then
        TARGET="-fno-pie"
        LINK="$CC --driver-mode=g++"
        SDL=${SDL3:-$TC/linux/sdl3}
        [ $ARCH = $MINE ] || die "a Linux build for the other processor is made on a Mac"
    else
        LLD=${LD_LLD:-$(command -v ld.lld || echo /opt/homebrew/opt/lld/bin/ld.lld)}
        case $ARCH in arm64) CPU=aarch64 OF=-arm64 ;; *) CPU=x86_64 OF='' ;; esac
        SYSROOT=${LINUX_SYSROOT:-$TC/linux/sysroot$OF}
        [ -d "$SYSROOT/usr/include" ] || die "no Linux sysroot at $SYSROOT"
        [ -x "$LLD" ] || die "no ld.lld (LLVM's linker) for a Linux build"
        TARGET="--target=$CPU-linux-gnu --sysroot=$SYSROOT -fno-pie"
        LINK="$CC --target=$CPU-linux-gnu --sysroot=$SYSROOT --driver-mode=g++ --ld-path=$LLD"
        SDL=${SDL3:-$TC/linux/sdl3$OF}
    fi
    [ $ARCH != x86_64 ] || TARGET="$TARGET -march=x86-64-v2"
    TARGET="$TARGET -fno-math-errno"
    LINK="$LINK -no-pie"
    if [ $HOST = linux ]; then
        if [ -f "$SDL/lib/libSDL3.a" ]; then
            HOSTFLAGS="-I$SDL/include" LIBS="$SDL/lib/libSDL3.a"
        elif pkg-config --exists sdl3 2>/dev/null; then
            HOSTFLAGS=$(pkg-config --cflags sdl3) LIBS=$(pkg-config --libs sdl3)
        else
            die "no SDL 3 at $SDL"
        fi
        [ $RENDER != vulkan ] || HOSTFLAGS="$HOSTFLAGS -DHOST_LINUX_VULKAN"
    fi
    ;;
windows)
    EXE=.exe
    OSDIRS="win32 windows"
    MW=${MINGW:-x86_64-w64-mingw32}
    command -v "$MW-g++" >/dev/null || die "no $MW toolchain"
    SR=$($MW-gcc -print-sysroot 2>/dev/null)/x86_64-w64-mingw32
    [ -d "$SR/include" ] || SR=$(dirname "$(dirname "$(command -v "$MW-gcc")")")
    # its C++ headers, where clang does not look
    CXXTARGET="$($MW-g++ -xc++ -E -v /dev/null 2>&1 | sed -n 's/^ \(.*c++[^ ]*\)$/-isystem \1/p' | tr '\n' ' ')-isystem $SR/include"
    TARGET="--target=x86_64-w64-mingw32 --sysroot=$SR -march=x86-64-v2 -fno-math-errno"
    TARGET_C="-isystem $SR/include"
    # Low in memory and always at the same place, for include/ref.h: a fixed base, and no
    # address space layout randomisation to move it
    LINK="$MW-g++ -static -Wl,--image-base,0x400000 -Wl,--disable-dynamicbase -Wl,--disable-high-entropy-va"
    if [ $HOST = windows ]; then
        SDL=${SDL3:-$TC/windows/sdl3}
        [ -f "$SDL/lib/libSDL3.a" ] || die "no SDL 3 for the controllers at $SDL"
        HOSTFLAGS="-I$SDL/include"
        LINK="$LINK -mwindows"
        LIBS="$SDL/lib/libSDL3.a -lkernel32 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lversion -luuid -ladvapi32 -lsetupapi -lshell32 -ldinput8"
    fi
    ;;
*) die "this system is not one the port knows" ;;
esac
case $RENDER in
metal) LIBS="$LIBS -framework QuartzCore -framework Metal" ;;
d3d) LIBS="$LIBS -luser32" ;;         # Direct3D, DXGI and the shader compiler are loaded at run time
vulkan)
    # the headers alone: the loader is opened at run time
    if [ $SYS = android ]; then
        :                                 # (the NDK has them)
    elif [ $SYS != linux ] || [ -n "$VULKAN_SDK" ] || [ $ARCH != $MINE ]; then      # (those of the ARM sysroot are too old)
        VKH=${VULKAN_SDK:-$(brew --prefix vulkan-headers 2>/dev/null)}/include
        [ -f "$VKH/vulkan/vulkan.h" ] || die "no Vulkan headers (VULKAN_SDK)"
        # by themselves: the folder may hold this machine's other headers, which are not the target's
        mkdir -p "$OUT/vk"
        ln -sfn "$VKH/vulkan" "$OUT/vk/vulkan"
        ln -sfn "$VKH/vk_video" "$OUT/vk/vk_video"
        PLATFLAGS="-I$OUT/vk"
    fi ;;
esac
case $SYS in
linux) LIBS="$LIBS -static-libstdc++ -static-libgcc -lpthread -ldl -lm -lrt" ;;
windows) LIBS="$LIBS -lole32 -luuid -lwinmm" ;;
esac

# The last one: the game calls some functions through a pointer of another type and drops the result.
# On x86-64 clang makes a plain call of that and leaves "a defined result" on it, which its own
# optimiser falls over (highway_11.cpp). The game also reads variables it never set.
CXXBASE="-std=c++14 -fms-extensions -fno-exceptions -fno-rtti -Xclang -no-enable-noundef-analysis"
GAME="-Inative/include/game $INC -Inative/gen"
# The films' large nets, on the GPU. The checks' null host has them only with FILM_NETS=1.
FILMS=$([ "$RENDER" != null ] && { [ "$HOST" != null ] || [ "${FILM_NETS:-0}" = 1 ]; } && echo 1 || echo 0)
if [ $FILMS = 1 ]; then
    PLATFLAGS="$PLATFLAGS -DFF7_FILM_COMPUTE -DFF7_FILM_EMBED"
fi
if [ $FILMS = 1 ] && [ "$RENDER" = metal ]; then
    LIBS="$LIBS -framework Metal -framework MetalPerformanceShadersGraph -framework MetalPerformanceShaders"
fi
PWARN="-Wall -Wno-unused-function"
C_CMD="$CC $TARGET $TARGET_C $OPT -std=gnu11 $PWARN $INC $PLATFLAGS"
HC_CMD="$C_CMD -I$P/host/sdl $HOSTFLAGS"
M_CMD="$CC $TARGET $OPT -fobjc-arc $PWARN $INC -I$P/host/apple -I$P/host/phone $PLATFLAGS"
CXX_CMD="$CC $TARGET $CXXTARGET $OPT $CXXBASE $PWARN -Wno-ignored-attributes -Wno-writable-strings $GAME $PLATFLAGS"
# the decompilation's own code: its casts are the original's; the two that lose a pointer are not
COREFLAGS="$TARGET $CXXTARGET $OPT $CXXBASE -D_FORTIFY_SOURCE=0 -Wno-everything -Werror=int-to-pointer-cast -Werror=shorten-64-to-32 $GAME"
# its shared headers are two megabytes: read once, and kept compiled
PCH=$OUT/game.pch
PCH_CMD="$CC $COREFLAGS"
CORE_CMD="$CC $COREFLAGS -include-pch $PCH"
GENC_CMD="$CC $TARGET $TARGET_C $OPT -std=gnu11 -w $GAME"
S_CMD="$CC $TARGET $GAME"
[ "${BARE:-0}" != 1 ] || S_CMD="$S_CMD -DFF7_BARE"

# a release's first launch: its screens are the system's own, GTK 3 on Linux, which is only loaded when they are shown
SU=native/setup
SU_CMD="$CC $TARGET $TARGET_C $OPT -std=gnu11 $PWARN -I$SU -I$SU/convert"
SUM_CMD="$CC $TARGET $OPT -fobjc-arc $PWARN -Wno-nullability-completeness -I$SU"
if [ "${BARE:-0}" = 1 ]; then
    mkdir -p "$OUT/gen"
    python3 $SU/tools/tables.py "$OUT/gen/tables.new"
    cmp -s "$OUT/gen/tables.new" "$OUT/gen/tables.c" || cp "$OUT/gen/tables.new" "$OUT/gen/tables.c"
    rm -f "$OUT/gen/tables.new"
    case $HOST in
    macos) LIBS="$LIBS -framework Cocoa" ;;
    ios) SUM_CMD="$SUM_CMD -DSETUP_PHONE" SU_CMD="$SU_CMD -DSETUP_PHONE"
         LIBS="$LIBS -framework UniformTypeIdentifiers" ;;
    android) SU_CMD="$SU_CMD -DSETUP_PHONE" ;;
    windows) LIBS="$LIBS -lcomctl32 -lshlwapi" ;;
    linux)
        # only the headers, which are the same for either processor: those of the x86-64 sysroot
        if [ $HERE = linux ]; then
            GTK=$(pkg-config --cflags-only-I gtk+-3.0) || die "no GTK 3 headers"
        else
            GS=$TC/linux/sysroot
            GTK=$(PKG_CONFIG_SYSROOT_DIR=$GS PKG_CONFIG_LIBDIR=$GS/usr/lib/x86_64-linux-gnu/pkgconfig:$GS/usr/share/pkgconfig \
                  pkg-config --cflags-only-I gtk+-3.0 | tr ' ' '\n' | grep '^-I' | grep -v "^-I$GS/usr/include/*\$" | tr '\n' ' ') ||
                die "no GTK 3 headers in $GS"
        fi
        SU_CMD="$SU_CMD $GTK" ;;
    esac
fi

# ---- the sources: a command's name, the source, the object ------------------------------------------
# another system's folders, and files named for one (dec_win.c), are left out wherever they are
others=''
for d in posix macos ios linux android win32 windows; do
    case " $OSDIRS " in *" $d "*) ;; *) others="$others|$d" ;; esac
done
case $SYS in macos|ios) named='win|linux' ;; linux|android) named='mac|win' ;; *) named='mac|linux' ;; esac
{
    # the core is what nativize lists: a file the platform replaces may still lie in native/src
    if [ -f $B/nativize/files.txt ]; then
        sed 's#^#native/#' $B/nativize/files.txt
    else
        find native/src -name '*.cpp'
    fi | LC_ALL=C sort | sed 's/^/core /'
    if [ -d native/gen ]; then
        find native/gen -type f | LC_ALL=C sort |
            sed -n -e 's/^.*\.cpp$/core &/p' -e 's/^.*\.c$/genc &/p' -e 's/^.*\.[sS]$/asm &/p'
    fi
    {
        find $P -path $P/host -prune -o -path $P/render -prune -o -type f -print
        find $P/render -maxdepth 1 -type f
        find $P/render/$RENDER -type f
    } | grep -vE "/(tests?|tools|shaders${others})/|_($named)\.[a-z]+\$" | LC_ALL=C sort |
        sed -n -e 's/^.*\.cpp$/cxx &/p' -e 's/^.*\.m$/objc &/p' -e 's/^.*\.c$/c &/p'
    echo "asm native/pictures/opening.S"
    if [ $FILMS = 1 ]; then
        echo "asm native/models/films.S"
        [ "$RENDER" != metal ] || echo "objc $P/host/apple/film_gpu.m"
    fi
    echo "hostc $P/host/host_common.c"
    case $SYS in windows) echo "hostc $P/host/win32/host_win32.c" ;; *) echo "hostc $P/host/posix/host_posix.c" ;; esac
    case $HOST in
    null) echo "hostc $P/host/null/host_null.c" ;;
    macos) echo "objc $P/host/macos/host_macos.m"; echo "objc $P/host/apple/pads_gc.m" ;;
    ios) echo "objc $P/host/ios/host_ios.m"; echo "objc $P/host/apple/pads_gc.m" ;;
    android) echo "hostc $P/host/android/host_android.c"; echo "hostc $P/host/android/apk.c" ;;
    *) echo "hostc $P/host/$HOST/host_$HOST.c"; echo "hostc $P/host/sdl/sdl_pads.c"
       [ $HOST != linux ] || echo "hostc $P/host/linux/no_programs.c" ;;
    esac
    case $HOST in
    ios|android) echo "hostc $P/host/phone/phone.c" ;;
    *) echo "hostc $P/host/desktop/host_desktop.c" ;;
    esac
    if [ "${BARE:-0}" = 1 ]; then
        for f in setup setup_start places files md5; do echo "setup $SU/$f.c"; done
        for f in $SU/convert/*.c; do echo "setup $f"; done
        echo "setup $OUT/gen/tables.c"
        case $HOST in
        macos|ios) echo "setupm $SU/setup_$HOST.m" ;;
        *) echo "setup $SU/setup_$HOST.c" ;;
        esac
    fi
} | awk -v out="$OUT/obj/" '{ o = $2; gsub("/", "__", o); sub(/^native__/, "", o); print $1, $2, out o ".o" }' > "$OUT/sources.txt"
cut -d' ' -f3 "$OUT/sources.txt" > "$OUT/objects.new"

RES=''
if [ $HOST = windows ]; then
    RES=$OUT/obj/game.res.o
    echo "$RES" >> "$OUT/objects.new"
fi
# objects.txt is the linker's list too: rewritten only when a file came or went
cmp -s "$OUT/objects.new" "$OUT/objects.txt" || cp "$OUT/objects.new" "$OUT/objects.txt"
rm -f "$OUT/objects.new"

# ---- the build file ------------------------------------------------------------------------------
ICO=native/icon/windows.ico
RC="VERSION=${VERSION:-1.0} $P/host/windows/game_rc.sh"
RCDEPS="$P/host/windows/game_rc.sh $P/host/windows/game.rc $P/host/windows/game.manifest $ICO"
BIN=$OUT/${BIN:-ff7$EXE}
if command -v ninja >/dev/null 2>&1; then
    F=$OUT/build.ninja
    rule() {
        printf 'rule %s\n  command = %s %s -MMD -MF $out.d -c $in -o $out\n  depfile = $out.d\n  deps = gcc\n  description = %s $in\n' \
            "$1" "$2" "$CFLAGS" "$1"
    }
    {
        echo "# written by native/build.sh"
        echo "builddir = $OUT"
        printf 'rule pch\n  command = %s %s -MMD -MF $out.d -x c++-header $in -o $out\n  depfile = $out.d\n  deps = gcc\n  description = pch $in\n' \
            "$PCH_CMD" "$CFLAGS"
        echo "build $PCH: pch native/include/game/game.h"
        rule core "$CORE_CMD"; rule cxx "$CXX_CMD"; rule c "$C_CMD"; rule hostc "$HC_CMD"
        rule objc "$M_CMD"; rule genc "$GENC_CMD"; rule asm "$S_CMD"; rule setup "$SU_CMD"; rule setupm "$SUM_CMD"
        printf 'rule rc\n  command = %s $out %s\n  description = rc $out\n' "$RC" "$ICO"
        printf 'rule link\n  command = %s -o $out @%s %s %s\n  description = link $out\n' "$LINK" "$OUT/objects.txt" "$LIBS" "$LDFLAGS"
        # (the data's bytes come into the assembler's file by .incbin, which no dependency file tells)
        awk -v pch="$PCH" '{ print "build " $3 ": " $1 " " $2 ($1 == "core" ? " | " pch : $2 == "native/models/films.S" ? " | native/models/light.ff7y native/models/full.ff7e" : $2 == "native/pictures/opening.S" ? " | native/pictures/opening.ff7p" : $1 == "asm" ? " | native/gen/data.bin" : "") }' "$OUT/sources.txt"
        [ -z "$RES" ] || echo "build $RES: rc | $RCDEPS"
        echo "build $BIN: link $(tr '\n' ' ' < "$OUT/objects.txt") | $OUT/objects.txt"
        echo "default $BIN"
    } > "$F"
    ninja -f "$F" ${JOBS:+-j "$JOBS"} "$@"
else
    F=$OUT/Makefile
    cmd() { printf 'CMD_%s = %s %s\n' "$1" "$2" "$CFLAGS"; }
    {
        echo "# written by native/build.sh"
        cmd core "$CORE_CMD"; cmd cxx "$CXX_CMD"; cmd c "$C_CMD"; cmd hostc "$HC_CMD"
        cmd objc "$M_CMD"; cmd genc "$GENC_CMD"; cmd asm "$S_CMD"; cmd setup "$SU_CMD"; cmd setupm "$SUM_CMD"
        printf '%s: %s %s\n' "$BIN" "$OUT/objects.txt" "$(tr '\n' ' ' < "$OUT/objects.txt")"
        printf '\t@echo link $@\n\t@%s -o $@ @%s %s %s\n' "$LINK" "$OUT/objects.txt" "$LIBS" "$LDFLAGS"
        [ -z "$RES" ] || printf '%s: %s\n\t@%s $@ %s\n' "$RES" "$RCDEPS" "$RC" "$ICO"
        printf '%s: native/include/game/game.h %s\n\t@echo pch $<\n\t@%s %s -MMD -MP -MF $@.d -x c++-header $< -o $@\n' "$PCH" "$F" "$PCH_CMD" "$CFLAGS"
        awk -v mk="$F" -v pch="$PCH" '{
            also = $1 == "core" ? pch : $2 == "native/models/films.S" ? "native/models/light.ff7y native/models/full.ff7e" : $2 == "native/pictures/opening.S" ? "native/pictures/opening.ff7p" : $1 == "asm" ? "native/gen/data.bin" : ""
            printf "%s: %s %s %s\n\t@echo %s %s\n\t@$(CMD_%s) -MMD -MP -MF $@.d -c %s -o $@\n", $3, $2, mk, also, $1, $2, $1, $2 }' "$OUT/sources.txt"
        echo "-include \$(wildcard $OUT/obj/*.d $OUT/*.d)"
    } > "$F.new"
    # every object follows the makefile, for the commands are in it: replaced only when it changed
    if cmp -s "$F.new" "$F"; then rm -f "$F.new"; else mv "$F.new" "$F"; fi
    make -f "$F" -j"${JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4)}" "$@"
fi

[ $HOST != linux ] || cp native/icon/linux.png "$OUT/icon.png"
[ ! -f "$BIN" ] || echo "build: $BIN"
