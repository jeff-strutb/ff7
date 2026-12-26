#!/bin/sh
# game_rc.sh OUT_O [ICO]: game.rc compiled for the Windows build, at VERSION (default 1.0), with
# the icon ICO when that file is there.
set -e
O=$1 ICO=$2
V=${VERSION:-1.0}
HERE=$(cd "$(dirname "$0")" && pwd)
D=$(dirname "$O")
mkdir -p "$D"
# windres resolves a file from its include folders: the icon goes in the output's
if [ -n "$ICO" ] && [ -f "$ICO" ]; then cp "$ICO" "$D/game.ico"; ICON='#define GAME_ICON "game.ico"'; else ICON=; fi
minor=${V#*.}; [ "$minor" = "$V" ] && minor=0
minor=$(echo "${minor%%.*}" | sed 's/^0*\([0-9]\)/\1/')
cat > "$D/game_rc.h" <<EOH
#define GAME_VERSION "$V"
#define GAME_VER_MAJOR ${V%%.*}
#define GAME_VER_MINOR $minor
$ICON
EOH
${WINDRES:-x86_64-w64-mingw32-windres} -I"$D" -I"$HERE" "$HERE/game.rc" -O coff -o "$O"
