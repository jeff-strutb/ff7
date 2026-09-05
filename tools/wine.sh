#!/bin/sh
# Run Wine for the matching build. The toolchain is staged INSIDE the repo by setup.sh
# (tools/wine, tools/msvc5sp3 -- both gitignored); a system Wine is only a fallback.
ROOT=$(cd "$(dirname "$0")/.." && pwd)
LOCAL_WINE="$ROOT/tools/wine/Wine Stable.app/Contents/Resources/wine/bin/wine"
if [ -x "$LOCAL_WINE" ]; then WINE="$LOCAL_WINE"
elif command -v wine >/dev/null 2>&1; then WINE=$(command -v wine)
else echo "wine not found -- run: sh setup.sh" >&2; exit 1; fi
export WINEPREFIX="${WINEPREFIX:-$ROOT/build/wineprefix}"
export WINEDEBUG="${WINEDEBUG:--all}"
exec "$WINE" "$@"
