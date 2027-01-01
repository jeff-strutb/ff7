#!/bin/sh
# release/build.sh: build the downloads: the finished game for each system, with none of the discs' data in it. The player's own
# discs are asked for on the first launch (native/setup). Runs on a Mac.
#
#   release/build.sh [macos] [windows] [linux] [ios] [android]      (none named: all)
#
#   build/release/dist/
#     FinalFantasyVII-VERSION-macOS.zip             Final Fantasy VII.app, universal, signed and notarized
#     FinalFantasyVII-VERSION-Windows.zip           a folder with ff7.exe, x64
#     FinalFantasyVII-VERSION-Linux-x86_64.tar.gz   a folder with ff7
#     FinalFantasyVII-VERSION-Linux-arm64.tar.gz
#     FinalFantasyVII-VERSION-iOS.ipa               for iPhone and iPad, unsigned: the player signs it
#     FinalFantasyVII-VERSION-Android-arm64.apk     signed with the key given
#     FinalFantasyVII-VERSION-Android-x86_64.apk
#     REV                                          the commit they are all from (empty: not all, or not from one)
#     NOT-READY                                    why they are not to be published; not there when they are
#
# It is built from a commit laid out in build/release, never from the files being worked on: what is released is what is
# committed. Every program is looked through before it is packaged: check_payload.py finds none of the discs' data in it, and
# check_starts.py nothing that starts another program.
#
#   env: REV         the commit (default: HEAD). REV=work: the files being worked on, to try them
#        VERSION     MAJOR.MINOR (default: the commit's release/VERSION). Android's version number is made of it, which must
#                    never go down
#        CLEAN=1     compile everything again, not only what changed since the last run
#        ORIG        the folder with ff7.exe of your copy, from setup.sh (default: orig)
#        DISCS       the folder with FF7INSTALL.iso and psx/, with your PlayStation discs in it (default: reference): to
#                    see that what the setup makes of them is what native/setup/sums.h says, and for check_payload.py
#        MAC_IDENTITY    what signs the Mac's app (default: the Developer ID Application certificate, by its
#                    fingerprint); "-": nothing but the machine's own mark
#        NOTARIZE=1  the Mac's app is notarized, sent to Apple with the account Xcode is signed in to (Xcode, Settings,
#                    Accounts); without it it is not, and macOS stops the player
#        ANDROID_KEYSTORE, ANDROID_KEY_ALIAS, ANDROID_KEY_PASS   the key of the Android releases. Always the same one: an
#                    app is updated only by one with the same key. Default: the one release/android_key.sh made, its
#                    password from the keychain; without that a test key is used
#        AT_ONCE     systems built at the same time (default 4)
#        TOOLCHAINS  the folder with linux/ and windows/ (default: ../brally/tools/toolchains, as for native/build.sh)
#        ANDROID_HOME, ANDROID_NDK_HOME
#
# Needs what the game's builds need (native/build.sh, native/package_*.sh): Xcode with the iOS SDK, ninja, mingw-w64, the
# Android SDK and NDK with a JDK; for Linux the two sysroots, LLVM's ld.lld and pkg-config.
set -eu
ALL=1 WANT=" macos windows linux ios android "
[ $# = 0 ] || ALL='' WANT=" $* "
for a in "$@"; do
    case $a in macos|windows|linux|ios|android) ;; *) echo "build.sh: macos, windows, linux, ios or android (got $a)" >&2; exit 2;; esac
done
want() { case $WANT in *" $1 "*) return 0;; *) return 1;; esac; }
die() { echo "build.sh: $*" >&2; exit 1; }
cd "$(dirname "$0")/.."
ROOT=$PWD
TITLE="Final Fantasy VII"
P=ff7                                   # the program
ID=com.strutb.finalfantasyvii
FILE=FinalFantasyVII                    # the downloads
B=$ROOT/build/release
DIST=$B/dist
T=$B/tree                               # the commit
LOG=$B/log
PACKED=$B/packed                        # what goes into the downloads, in the open: what is looked through
ORIG=${ORIG:-$ROOT/orig}
DISCS=${DISCS:-$ROOT/reference}
export TOOLCHAINS="${TOOLCHAINS:-$(dirname "$ROOT")/brally/tools/toolchains}"
MAC_IDENTITY=${MAC_IDENTITY:-E9985B2397FCF7554ACB8A8EC73B3F4F292C92B1}      # Developer ID Application: Strut B, LLC
if command -v brew >/dev/null; then
    : "${ANDROID_HOME:=$(brew --prefix)/share/android-commandlinetools}"
    : "${ANDROID_NDK_HOME:=$(brew --prefix)/share/android-ndk}"
fi
export ANDROID_HOME ANDROID_NDK_HOME
LLVM=$(ls -d "$ANDROID_NDK_HOME"/toolchains/llvm/prebuilt/*/bin | head -1)    # its tools read any system's files
[ -f "$ORIG/ff7.exe" ] || die "there is no $ORIG/ff7.exe (setup.sh)"
PC=$DISCS/FF7INSTALL.iso
disc() { find "$DISCS/psx" -name "$1" -type f | head -1; }
USA1=$(disc '*(USA) (Disc 1).bin') USA2=$(disc '*(USA) (Disc 2).bin') USA3=$(disc '*(USA) (Disc 3).bin')
JAPAN=$(disc '*International (Japan) (Disc 1).bin')
for f in "$PC" "$USA1" "$USA2" "$USA3" "$JAPAN"; do [ -f "$f" ] || die "a disc's image is missing in $DISCS"; done
if [ -z "${ANDROID_KEYSTORE:-}" ] && [ -f "$HOME/ff7-android.keystore" ]; then ANDROID_KEYSTORE=$HOME/ff7-android.keystore; fi
if [ -n "${ANDROID_KEYSTORE:-}" ]; then
    [ -f "$ANDROID_KEYSTORE" ] || die "there is no $ANDROID_KEYSTORE"
    ANDROID_KEY_ALIAS=${ANDROID_KEY_ALIAS:-release}
    ANDROID_KEY_PASS=${ANDROID_KEY_PASS:-$(security find-generic-password -a release -s "${ANDROID_KEY_ITEM:-ff7-android-key}" -w)}
fi

# ---- the source: only what differs is written, so the rest is not compiled again
clear_out() {                           # folders of build/release. A game that was played there keeps its saves: in kept
    for n in "$@"; do
        [ ! -d "$B/$n" ] || find "$B/$n" -type d -name 'saves*' -not -empty -prune | while IFS= read -r f; do
            k=1
            while [ -e "$B/kept/$k" ]; do k=$((k + 1)); done
            mkdir -p "$B/kept"
            mv "$f" "$B/kept/$k"
            echo "build.sh: saved games were in $f: they are in $B/kept/$k now" >&2
        done
        rm -rf "${B:?}/${n:?}"
    done
}
REV=${REV:-HEAD}
[ "$REV" = work ] || REV=$(git rev-parse --verify "$REV^{commit}")
[ -z "${CLEAN:-}" ] || clear_out tree
clear_out new log failed packed dist/REV
mkdir -p "$B/new" "$T" "$DIST" "$LOG" "$PACKED"
if [ "$REV" = work ]; then
    git ls-files -co --exclude-standard | while IFS= read -r f; do [ -L "$f" ] || [ ! -f "$f" ] || printf '%s\n' "$f"; done |
        rsync -a --files-from=- ./ "$B/new/"
else
    git archive "$REV" | tar -x -C "$B/new"
fi
# (what is made in the tree stays: build/, and the parts of native/ that nativize and datalift.py write)
rsync -rlp --checksum --delete --exclude=/build --exclude=/orig --exclude=/native/src --exclude=/native/gen \
    --exclude=/native/include/game "$B/new/" "$T/"
clear_out new
ln -sfn "$ORIG" "$T/orig"
S=$T/release
export VERSION="${VERSION:-$(cat "$S/VERSION")}"
case $VERSION in
    *[!0-9.]*|*.*.*|.*|*.) die "VERSION is MAJOR.MINOR (got $VERSION)";;
    *.*) ;;
    *) die "VERSION is MAJOR.MINOR (got $VERSION)";;
esac
# (well over what the Builder's games had, 1000 to 1003: Android installs nothing lower over them)
export VERSION_CODE=$((${VERSION%%.*} * 10000 + $(echo "${VERSION#*.}" | sed 's/^0*\([0-9]\)/\1/')))
export BUILD_NUMBER=$VERSION_CODE
NAME=$FILE-$VERSION
WHY=''                                  # why they are not to be published
why() { WHY="$WHY$1
"; echo "build.sh: $1" >&2; }
echo "$TITLE $VERSION, from $REV"
[ -n "$ALL" ] && [ "$REV" != work ] || why "not all of them, or not from a commit"

# ---- the game for each system, AT_ONCE of them side by side, the processors shared out among them
# first, once, what they are all made of: the core and the lists of the data (ninja -n: nothing is compiled yet)
(cd "$T" && env -u FF7_DATA HOST=null RENDER=null BARE=1 GEN=1 DISCS=/nonexistent native/build.sh -n) > "$LOG/generate.log" 2>&1 ||
    { tail -20 "$LOG/generate.log" >&2; die "the game's source could not be made ($LOG/generate.log)"; }
if want android && [ -z "${ANDROID_KEYSTORE:-}" ]; then
    why "the Android apps are signed with a test key (run release/android_key.sh once)"
    ANDROID_KEYSTORE=$B/test.keystore ANDROID_KEY_ALIAS=test ANDROID_KEY_PASS=testing
    [ -f "$ANDROID_KEYSTORE" ] || keytool -genkeypair -keystore "$ANDROID_KEYSTORE" -storepass testing -alias test -keyalg RSA \
        -keysize 2048 -validity 10000 -dname "CN=test" 2>/dev/null
fi
CPUS=$(sysctl -n hw.ncpu)
AT_ONCE=${AT_ONCE:-4}
game() {                                # target
    cd "$T"
    export GEN=0 LOCK=0 BARE=1 JOBS=$(((CPUS + AT_ONCE - 1) / AT_ONCE))
    unset FF7_DATA TAG
    case $1 in
        android-*) export ANDROID_KEYSTORE ANDROID_KEY_ALIAS ANDROID_KEY_PASS
                   ARCH=${1#android-} native/package_android.sh --bare;;
        ios) native/package_ios.sh --bare;;
        *-*) HOST=${1%%-*} ARCH=${1#*-} native/build.sh;;
        *) HOST=$1 native/build.sh;;
    esac
}
# the setup's converter, by itself: what it makes of the discs has to be what the game expects
convert() {
    clear_out data
    "$S/../native/setup/tools/build.sh" "$B/convert" "-ffile-prefix-map=$B=." &&
        "$B/convert" "$B/data" "$PC" "$USA1" "$USA2" "$USA3" "$JAPAN" > "$B/sums" &&
        while read -r _ name sum; do
            grep -q "^#define $name  *$sum" "$T/native/setup/sums.h" || { echo "error: $name is $sum, not native/setup/sums.h's"; return 1; }
        done < "$B/sums"
}
TARGETS=convert
! want macos || TARGETS="$TARGETS macos-arm64 macos-x86_64"
! want windows || TARGETS="$TARGETS windows"
! want linux || TARGETS="$TARGETS linux-x86_64 linux-arm64"
! want ios || TARGETS="$TARGETS ios"
! want android || TARGETS="$TARGETS android-arm64 android-x86_64"
mkdir "$B/failed"
i=0
while [ $i -lt "$AT_ONCE" ]; do
    { n=0
      for t in $TARGETS; do
          if [ $((n % AT_ONCE)) = $i ]; then
              if [ "$t" = convert ]; then what=convert; else what="game $t"; fi
              if ($what) > "$LOG/$t.log" 2>&1; then echo "built $t"; else : > "$B/failed/$t"; fi
          fi
          n=$((n + 1))
      done; } &
    i=$((i + 1))
done
wait
if [ -n "$(ls "$B/failed")" ]; then
    for f in "$B"/failed/*; do
        f=$(basename "$f")
        grep -iE "error|package_|build:" "$LOG/$f.log" | head -10 >&2
        echo "build.sh: $f did not build ($LOG/$f.log)" >&2
    done
    exit 1
fi
N=$T/build/native

# ---- packaged ----------------------------------------------------------------------------------------
readme() {                              # what to open, the system's own folder, the file
    sed "s/@VERSION@/$VERSION/g" "$S/README.game.txt" > "$3"
    perl -pi -e 'BEGIN { ($o, $s) = splice @ARGV, 0, 2 } s/\@OPEN\@/$o/; s/\@SYSTEM\@/$s/' "$1" "$2" "$3"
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
if want macos; then
    (cd "$T" && env -u TAG native/package_app.sh --bare --no-build) > "$LOG/macos.log" 2>&1 || { cat "$LOG/macos.log" >&2; exit 1; }
    APP="$PACKED/macos/$TITLE.app"
    mkdir -p "$PACKED/macos"
    cp -R "$N/macos-metal-bare/$TITLE.app" "$APP"
    printf 'APPL????' > "$APP/Contents/PkgInfo"
    if [ "$MAC_IDENTITY" = - ]; then
        why "the Mac's app is not signed (MAC_IDENTITY)"
        codesign --force --sign - "$APP"
    else
        codesign --force --sign "$MAC_IDENTITY" --options runtime --timestamp "$APP"
    fi
    codesign --verify --deep --strict "$APP"
fi
if want windows; then
    D="$PACKED/windows/$TITLE"
    mkdir -p "$D"
    x86_64-w64-mingw32-strip -o "$D/$P.exe" "$N/windows-d3d-bare/$P.exe"
    unnamed "$D/$P.exe"
    readme "$P.exe" "%APPDATA%\\$TITLE" "$D/README.txt"
    perl -pi -e 's/\n/\r\n/' "$D/README.txt"
fi
if want linux; then
    for CPU in x86_64 arm64; do
        [ $CPU = x86_64 ] && FROM=linux-vulkan-bare || FROM=linux-vulkan-arm64-bare
        D="$PACKED/linux-$CPU/$TITLE"
        mkdir -p "$D"
        "$LLVM/llvm-strip" -o "$D/$P" "$N/$FROM/$P"
        unnamed "$D/$P"
        chmod 755 "$D/$P"
        cp "$N/$FROM/icon.png" "$D/"
        readme "$P" "~/.local/share/$TITLE" "$D/README.txt"
    done
fi
if want ios; then
    mkdir -p "$PACKED/ios/Payload"
    cp -R "$N/ios-device-metal-bare/$TITLE.app" "$PACKED/ios/Payload/"
    xcrun vtool -show-build "$PACKED/ios/Payload/$TITLE.app/$P" | grep -q 'platform IOS$' || die "the iPhone's game is not a device's"
fi
if want android; then
    mkdir -p "$PACKED/android"
    cp "$N/android-vulkan-bare/FinalFantasyVII.apk" "$PACKED/android/arm64.apk"
    cp "$N/android-vulkan-x86_64-bare/FinalFantasyVII.apk" "$PACKED/android/x86_64.apk"
fi

# ---- looked through: no data of the discs, nothing that starts another program, no folder of this machine's
clear_out failed
mkdir "$B/failed"
{ python3 "$S/check_payload.py" "$B/data" --in "$PACKED"/* > "$LOG/check-payload.log" 2>&1 || : > "$B/failed/payload"
  cat "$LOG/check-payload.log"; } &
for d in "$PACKED"/*; do
    n=$(basename "$d")
    set -- "$d"
    [ "$n" != android ] || set -- "$d"/*.apk
    { { ! grep -rlaF -e "$HOME" -e "/$(id -un)/" "$d" && python3 "$S/check_starts.py" "$LLVM" "$@"; } > "$LOG/check-$n.log" 2>&1 ||
          : > "$B/failed/$n"
      sed "s/^/$n: /" "$LOG/check-$n.log"; } &
done
wait
[ -z "$(ls "$B/failed")" ] || die "not packaged"
clear_out data failed

# the Mac's app sent to Apple's notary service and fetched back with its ticket, into notary/done: as an archive Xcode
# would make, which it sends with the Apple account it is signed in to, so no password or key is kept for this
notarize() {
    W=$B/notary
    AR=$W/game.xcarchive
    clear_out notary
    mkdir -p "$AR/Products/Applications"
    ditto "$APP" "$AR/Products/Applications/$TITLE.app"
    TEAM=$(codesign -dvv "$APP" 2>&1 | sed -n 's/^TeamIdentifier=//p')
    HEAD='<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>'
    cat > "$AR/Info.plist" <<EOF
$HEAD
<key>ApplicationProperties</key><dict>
<key>ApplicationPath</key><string>Applications/$TITLE.app</string>
<key>CFBundleIdentifier</key><string>$ID</string>
<key>CFBundleShortVersionString</key><string>$VERSION</string>
<key>CFBundleVersion</key><string>$VERSION</string>
<key>Team</key><string>$TEAM</string>
</dict>
<key>ArchiveVersion</key><integer>2</integer>
<key>CreationDate</key><date>$(date -u +%Y-%m-%dT%H:%M:%SZ)</date>
<key>Name</key><string>$TITLE</string>
<key>SchemeName</key><string>$TITLE</string>
</dict></plist>
EOF
    cat > "$W/options.plist" <<EOF
$HEAD
<key>method</key><string>developer-id</string>
<key>destination</key><string>upload</string>
<key>teamID</key><string>$TEAM</string>
<key>signingStyle</key><string>manual</string>
<key>signingCertificate</key><string>$MAC_IDENTITY</string>
</dict></plist>
EOF
    xcodebuild -exportArchive -archivePath "$AR" -exportOptionsPlist "$W/options.plist" -exportPath "$W/sent" || return 1
    for n in $(seq 1 60); do            # (usually a minute; it fails until Apple has answered)
        xcodebuild -exportNotarizedApp -archivePath "$AR" -exportPath "$W/done" && return 0
        sleep 10
    done
    return 1
}

# ---- the downloads ----------------------------------------------------------------------------------------
drop() { rm -f "${DIST:?}/$FILE"-*-"$1"; }      # (an earlier version's)
if want macos; then
    drop macOS.zip
    if [ -n "${NOTARIZE:-}" ] && [ "$MAC_IDENTITY" != - ]; then
        notarize > "$LOG/notary.log" 2>&1 || { tail -30 "$LOG/notary.log" >&2; die "not notarized ($LOG/notary.log)"; }
        APP="$B/notary/done/$TITLE.app"
        codesign --verify --deep --strict "$APP"
        xcrun stapler validate -q "$APP"
        echo "notarized"
    else
        why "the Mac's app is not notarized (NOTARIZE=1)"
    fi
    ditto -c -k --norsrc --keepParent "$APP" "$DIST/$NAME-macOS.zip"
fi
if want windows; then
    drop Windows.zip
    (cd "$PACKED/windows" && zip -qrX "$DIST/$NAME-Windows.zip" "$TITLE")
fi
if want linux; then
    for CPU in x86_64 arm64; do
        drop Linux-$CPU.tar.gz
        COPYFILE_DISABLE=1 tar --no-xattrs --uid 0 --gid 0 --uname root --gname root -czf "$DIST/$NAME-Linux-$CPU.tar.gz" \
            -C "$PACKED/linux-$CPU" "$TITLE"
    done
fi
if want ios; then
    drop iOS.ipa
    (cd "$PACKED/ios" && zip -qrX "$DIST/$NAME-iOS.ipa" Payload)
fi
if want android; then
    for CPU in arm64 x86_64; do
        drop Android-$CPU.apk
        cp "$PACKED/android/$CPU.apk" "$DIST/$NAME-Android-$CPU.apk"
    done
fi
if [ -n "$ALL" ] && [ "$REV" != work ]; then echo "$REV" > "$DIST/REV"; else : > "$DIST/REV"; fi
if [ -n "$WHY" ]; then printf '%s' "$WHY" > "$DIST/NOT-READY"; else rm -f "$DIST/NOT-READY"; fi
ls -l "$DIST"
