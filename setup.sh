#!/bin/sh
# Stage everything the matching build needs inside the repo. Nothing is installed on the host.
#
#   reference/FF7INSTALL.iso        US retail install CD (you supply; gitignored)
#   orig/ff7.exe ...                extracted from the ISO by this script (gitignored)
#   tools/wine, tools/msvc5sp3      Wine + Visual C++ 5.0 SP3 (gitignored). Staged from the Boss Rally
#                                   repo's copies when it is checked out beside this one (../brally),
#                                   or point BRALLY at it. Its setup.sh documents staging them from the
#                                   VC++ 5.0 / VS97 SP3 media.
#   .venv                           python venv with capstone (the scorers disassemble)
set -e
ROOT=$(cd "$(dirname "$0")" && pwd); cd "$ROOT"
BRALLY=${BRALLY:-$ROOT/../brally}

echo "== original binaries"
if [ -f reference/FF7INSTALL.iso ]; then
  mkdir -p orig && (cd orig && bsdtar -xf ../reference/FF7INSTALL.iso ff7.exe FF7Config.exe cdcheck.exe ff7dll.dll 2>/dev/null || true)
  for f in ff7.exe FF7Config.exe cdcheck.exe ff7dll.dll; do [ -f orig/$f ] && chmod u+rw orig/$f; done
  if command -v md5 >/dev/null 2>&1; then
    m=$(md5 -q orig/ff7.exe); [ "$m" = e1a6875b37540d616d34f14102d9c2fc ] && echo "   ff7.exe 1.00 OK" || echo "   WARNING: orig/ff7.exe md5 $m is not the 1.00 image the match counts were made against"
  fi
else
  echo "   reference/FF7INSTALL.iso missing -- the matching pipeline cannot run without it"
fi

echo "== toolchain"
for d in wine msvc5sp3; do
  if [ -e tools/$d ]; then echo "   tools/$d present"
  elif [ -e "$BRALLY/tools/$d" ]; then ln -s "$BRALLY/tools/$d" tools/$d && echo "   tools/$d -> $BRALLY/tools/$d"
  else echo "   tools/$d missing: stage Wine and VC5 SP3 there (see $BRALLY/setup.sh)"; fi
done

echo "== python"
if [ ! -x .venv/bin/python ]; then
  if [ -x "$BRALLY/.venv/bin/python" ]; then ln -s "$BRALLY/.venv" .venv && echo "   .venv -> $BRALLY/.venv"
  else python3 -m venv .venv && .venv/bin/pip -q install capstone && echo "   .venv created"; fi
else echo "   .venv present"; fi

echo "== extract reference bytes for every mapped function"
.venv/bin/python tools/extract_ref.py
echo "done. Next: .venv/bin/python tools/match_sweep.py"
