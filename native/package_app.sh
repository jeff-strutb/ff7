#!/bin/sh
# Makes "build/native/macos-metal/Final Fantasy VII.app": the game (native/build.sh) with the
# player's own data in it, so that it runs with no disc and no source tree beside it.
#
#   native/package_app.sh --data DIR [--made DIR] [--no-build]
#   native/package_app.sh --bare [--no-build]
#
#   --data DIR     the game's data folder, from the player's install or disc (battle, field, ...).
#                  FF7_DATA does as well.
#   --made DIR     what native/tools made from the player's discs (default: build/native/data):
#                  psx/ the PlayStation's music, sound and films (psxsound.py, psxmovies.py),
#                  field/ and wm/ the two English scripts (uncensor.py), which take the originals' places
#   FILM_MODELS    root of trained c96/library.bin and c160/library.bin for Metal
#   --bare         without any of the game's data and for both processors, not signed: what the builder (builder/)
#                  puts the player's data in. Goes to build/native/macos-metal-bare
#
#   Contents/MacOS/ff7              the game; what it needs of ff7.exe is compiled in
#   Contents/Resources/data/        the data, the PlayStation's under data/psx
#   Contents/Resources/FF7.icns     the icon, native/icon
#
# Saves and settings go to the folder "Final Fantasy VII Saves" beside the app, which stays when the app is made again
# (where that cannot be written, ~/Library/Application Support/Final Fantasy VII).
set -e
CALLED=$(pwd)
cd "$(dirname "$0")/.."

die() { echo "package_app: $*" >&2; exit 1; }
. native/platform/host/appdata.sh

DATA=$FF7_DATA
MADE=build/native/data
BUILD=1 BARE=0
while [ $# -gt 0 ]; do
    case $1 in
        --data) [ $# -gt 1 ] || die "--data needs a folder"; DATA=$2; shift 2 ;;
        --made) [ $# -gt 1 ] || die "--made needs a folder"; MADE=$(full "$2"); shift 2 ;;
        --bare) BARE=1; shift ;;
        --no-build) BUILD=0; shift ;;
        *) die "unknown argument $1" ;;
    esac
done
export BARE
data_check

OUT=build/native/macos-metal
[ $BARE = 0 ] || OUT=$OUT-bare
[ $BARE = 1 ] || OUT=$OUT${TAG:+-$TAG}
APP="$OUT/Final Fantasy VII.app"
if [ $BARE = 1 ]; then
    ARCHS='arm64 x86_64'
else
    ARCHS=$(uname -m)
fi
PARTS=
for a in $ARCHS; do
    [ $BUILD = 0 ] || HOST=macos RENDER=metal ARCH=$a native/build.sh
    # (build.sh names the folder of the processor that is not this machine's)
    p=$OUT/ff7
    [ "$a" = "$(uname -m)" ] || p=build/native/macos-metal-$a-bare/ff7
    [ -f "$p" ] || die "$p is not there (run without --no-build)"
    PARTS="$PARTS $p"
done

rm -rf "$APP"
RES="$APP/Contents/Resources"
mkdir -p "$APP/Contents/MacOS" "$RES"
# shellcheck disable=SC2086
lipo -create $PARTS -output "$APP/Contents/MacOS/ff7"
strip -S "$APP/Contents/MacOS/ff7"
data_put "$RES/data"
if [ "$BARE" = 0 ] && [ -n "$FILM_MODELS" ]; then
    for width in 96 160; do
        mkdir -p "$RES/film-models/c$width"
        cp "$FILM_MODELS/c$width/library.bin" "$RES/film-models/c$width/"
    done
fi

cp native/icon/macos.icns "$RES/FF7.icns"

VERSION=${VERSION:-1.0}
cat > "$APP/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key><string>Final Fantasy VII</string>
    <key>CFBundleDisplayName</key><string>Final Fantasy VII</string>
    <key>CFBundleIdentifier</key><string>local.finalfantasyvii.native</string>
    <key>CFBundleExecutable</key><string>ff7</string>
    <key>CFBundlePackageType</key><string>APPL</string>
    <key>CFBundleShortVersionString</key><string>$VERSION</string>
    <key>CFBundleVersion</key><string>$VERSION</string>
    <key>CFBundleIconFile</key><string>FF7</string>
    <key>LSApplicationCategoryType</key><string>public.app-category.role-playing-games</string>
    <key>LSMinimumSystemVersion</key><string>12.0</string>
    <key>NSHighResolutionCapable</key><true/>
    <key>NSPrincipalClass</key><string>NSApplication</string>
    <key>GCSupportsControllerUserInteraction</key><true/>
</dict>
</plist>
EOF
plutil -lint -s "$APP/Contents/Info.plist"
[ $BARE = 1 ] || codesign --force --sign - "$APP"
echo "packaged: $APP ($(du -sh "$APP" | cut -f1 | tr -d ' '))"
