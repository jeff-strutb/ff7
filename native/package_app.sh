#!/bin/sh
# Makes "build/native/macos-metal/Final Fantasy VII.app": the game (native/build.sh) with the
# player's own data in it, so that it runs with no disc and no source tree beside it.
#
#   native/package_app.sh --data DIR [--made DIR] [--no-build]
#
#   --data DIR     the game's data folder, from the player's install or disc (battle, field, ...).
#                  FF7_DATA does as well.
#   --made DIR     what native/tools made from the player's discs (default: build/native/data):
#                  psx/ the PlayStation's music, sound and films (psxsound.py, psxmovies.py),
#                  field/ and wm/ the uncensored script (uncensor.py), which take the originals' places
#
#   Contents/MacOS/ff7              the game; what it needs of ff7.exe is compiled in
#   Contents/Resources/data/        the data, the PlayStation's under data/psx
#   Contents/Resources/FF7.icns     the icon in the player's ff7.exe
#
# Saves and settings go to ~/Library/Application Support/Final Fantasy VII.
set -e
CALLED=$(pwd)
cd "$(dirname "$0")/.."

die() { echo "package_app: $*" >&2; exit 1; }
. native/platform/host/appdata.sh

DATA=$FF7_DATA
MADE=build/native/data
BUILD=1
while [ $# -gt 0 ]; do
    case $1 in
        --data) [ $# -gt 1 ] || die "--data needs a folder"; DATA=$2; shift 2 ;;
        --made) [ $# -gt 1 ] || die "--made needs a folder"; MADE=$(full "$2"); shift 2 ;;
        --no-build) BUILD=0; shift ;;
        *) die "unknown argument $1" ;;
    esac
done
data_check

OUT=build/native/macos-metal
APP="$OUT/Final Fantasy VII.app"
[ $BUILD = 0 ] || HOST=macos RENDER=metal native/build.sh
[ -f $OUT/ff7 ] || die "$OUT/ff7 is not there (run without --no-build)"

rm -rf "$APP"
RES="$APP/Contents/Resources"
mkdir -p "$APP/Contents/MacOS" "$RES"
cp $OUT/ff7 "$APP/Contents/MacOS/ff7"
strip -S "$APP/Contents/MacOS/ff7"
data_put "$RES/data"

ICON=
icon_make
if [ -d build/native/icon/game.iconset ]; then
    iconutil -c icns build/native/icon/game.iconset -o "$RES/FF7.icns"
    ICON="<key>CFBundleIconFile</key><string>FF7</string>"
fi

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
    $ICON
    <key>LSApplicationCategoryType</key><string>public.app-category.role-playing-games</string>
    <key>LSMinimumSystemVersion</key><string>12.0</string>
    <key>NSHighResolutionCapable</key><true/>
    <key>NSPrincipalClass</key><string>NSApplication</string>
    <key>GCSupportsControllerUserInteraction</key><true/>
</dict>
</plist>
EOF
plutil -lint -s "$APP/Contents/Info.plist"
codesign --force --sign - "$APP"
echo "packaged: $APP ($(du -sh "$APP" | cut -f1 | tr -d ' '))"
