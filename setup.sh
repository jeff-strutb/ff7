#!/bin/sh
# Stage everything the matching build needs INSIDE this repo. Nothing is installed on the
# host: no package manager, no /Applications, no ~/.wine. A fresh clone plus this script
# plus the media under reference/ is a complete matching build, and deleting tools/wine/,
# tools/msvc5sp3/, .venv/ and orig/ puts the machine back exactly as it was.
#
# What gets staged, all from this repo's own reference/ (see README.md for MD5s):
#
#   orig/                 ff7.exe + siblings, extracted from reference/FF7INSTALL.iso.
#   tools/wine/           Portable macOS Wine build, downloaded, pinned and checksummed.
#   tools/msvc5sp3/       Visual C++ 5.0 compiler (bin/include/lib), extracted from
#                         reference/msvc/VCPP-5.00.iso. The SP3 linker (bin-sp3/) is staged
#                         from reference/msvc/sp3/ when a .cab extractor is available.
#   .venv/                Python venv with capstone (the scorers disassemble).
set -e
ROOT=$(cd "$(dirname "$0")" && pwd); cd "$ROOT"

# A previous layout symlinked the toolchain in from a neighbouring repo. This repo owns its
# toolchain now; drop any such symlinks so the staging below writes real copies.
for l in tools/wine tools/msvc5sp3 .venv; do [ -L "$l" ] && { echo "== removing legacy symlink $l"; rm -f "$l"; }; done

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

echo "== wine"
# Pinned deliberately: the exact build the match counts were produced with. Bumping it means
# re-verifying every matched function.
WINE_VERSION="11.0_1"
WINE_URL="https://github.com/Gcenx/macOS_Wine_builds/releases/download/11.0_1/wine-stable-11.0_1-osx64.tar.xz"
WINE_SHA256="b50dc50ec7f41d58b115a6b685d4d1315ba3c797bd3aa0f49213f2703cb82388"
WINE_BIN="tools/wine/Wine Stable.app/Contents/Resources/wine/bin/wine"
if [ -x "$WINE_BIN" ]; then
  echo "   wine $WINE_VERSION present"
else
  echo "   fetching Wine $WINE_VERSION (~185 MB)"
  mkdir -p tools/wine
  TARBALL="tools/wine/wine-$WINE_VERSION.tar.xz"
  if [ ! -f "$TARBALL" ]; then
    curl -L --fail --progress-bar -o "$TARBALL.part" "$WINE_URL" || { echo "   FAILED to download Wine from $WINE_URL"; rm -f "$TARBALL.part"; exit 1; }
    mv "$TARBALL.part" "$TARBALL"
  fi
  GOT=$(shasum -a 256 "$TARBALL" | cut -d' ' -f1)
  [ "$GOT" = "$WINE_SHA256" ] || { echo "   CHECKSUM MISMATCH -- refusing to unpack (expected $WINE_SHA256, got $GOT)"; rm -f "$TARBALL"; exit 1; }
  tar -xJf "$TARBALL" -C tools/wine && rm -f "$TARBALL"
  xattr -dr com.apple.quarantine tools/wine 2>/dev/null || true   # downloaded: else Gatekeeper blocks Wine's helpers
  [ -x "$WINE_BIN" ] && echo "   wine staged" || { echo "   FAIL: no wine binary at $WINE_BIN"; exit 1; }
fi
# The Wine build is x86_64; on Apple Silicon it runs under Rosetta 2.
if [ "$(uname -m)" = "arm64" ] && ! /usr/bin/arch -x86_64 /usr/bin/true 2>/dev/null; then
  echo "   WARNING: Rosetta 2 not available -- install with: softwareupdate --install-rosetta --agree-to-license"
fi

echo "== msvc (Visual C++ 5.0 compiler)"
MSVC_DIR="tools/msvc5sp3"
VC_ISO="reference/msvc/VCPP-5.00.iso"
if [ -f "$MSVC_DIR/bin/CL.EXE" ]; then
  echo "   compiler present at $MSVC_DIR/bin/CL.EXE"
elif [ ! -f "$VC_ISO" ]; then
  echo "   $VC_ISO missing -- put the Visual C++ 5.0 CD image there (see README.md)"
else
  echo "   extracting from $VC_ISO"
  TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
  # bsdtar treats each argument as a glob; a bare directory name matches nothing, so glob its contents.
  bsdtar -xf "$VC_ISO" -C "$TMP" 'DEVSTUDIO/VC/BIN/*' 'DEVSTUDIO/VC/INCLUDE/*' 'DEVSTUDIO/VC/LIB/*' DEVSTUDIO/SHAREDIDE/BIN/MSPDB50.DLL 2>/dev/null || true
  mkdir -p "$MSVC_DIR/bin" "$MSVC_DIR/include" "$MSVC_DIR/lib"
  cp -f  "$TMP"/DEVSTUDIO/VC/BIN/*     "$MSVC_DIR/bin/"     2>/dev/null || true
  cp -Rf "$TMP"/DEVSTUDIO/VC/INCLUDE/* "$MSVC_DIR/include/" 2>/dev/null || true
  cp -Rf "$TMP"/DEVSTUDIO/VC/LIB/*     "$MSVC_DIR/lib/"     2>/dev/null || true
  # cl.exe shells out to the compiler passes and the PDB writer; the PDB writer ships with the shared IDE, not VC/BIN.
  [ -f "$TMP/DEVSTUDIO/SHAREDIDE/BIN/MSPDB50.DLL" ] && cp -f "$TMP/DEVSTUDIO/SHAREDIDE/BIN/MSPDB50.DLL" "$MSVC_DIR/bin/"
  chmod -R u+rw "$MSVC_DIR" 2>/dev/null || true
  rm -rf "$TMP"; trap - EXIT
  [ -f "$MSVC_DIR/bin/CL.EXE" ] && echo "   compiler staged: $(ls "$MSVC_DIR/bin" | wc -l | tr -d ' ') bin, $(ls "$MSVC_DIR/include" | wc -l | tr -d ' ') include, $(ls "$MSVC_DIR/lib" | wc -l | tr -d ' ') lib" || { echo "   FAIL: no CL.EXE in $MSVC_DIR/bin"; exit 1; }
fi

# The linker, which tools/behave.py builds its test program with, needs two more libraries from the disc.
if [ -f "$MSVC_DIR/bin/LINK.EXE" ] && [ ! -f "$MSVC_DIR/bin/MSDIS100.DLL" ] && [ -f "$VC_ISO" ]; then
  bsdtar -xOf "$VC_ISO" DEVSTUDIO/SHAREDIDE/BIN/MSDIS100.DLL > "$MSVC_DIR/bin/MSDIS100.DLL"
  bsdtar -xOf "$VC_ISO" DEVSTUDIO/VC/REDIST/MSVCP50.DLL > "$MSVC_DIR/bin/MSVCP50.DLL"
  echo "   MSDIS100.DLL and MSVCP50.DLL staged"
fi

echo "== msvc SP3 linker (optional)"
# The SP3 compiler passes (CL/C1XX/C2) are byte-identical to base 5.0, so the compile-and-diff
# sweep does not need SP3. Only the LINKER changed in SP3 (5.10, the linker that stamped
# ff7.exe), which matters once whole-image linking is gated -- not yet. The SP3 media is an
# InstallShield self-extractor; staging it needs a .cab extractor (cabextract or 7z).
SP3_EXE="reference/msvc/sp3/vssp3_1.exe"
if [ -f "$MSVC_DIR/bin-sp3/LINK.EXE" ]; then
  echo "   SP3 linker present"
elif [ ! -f "$SP3_EXE" ]; then
  echo "   $SP3_EXE missing -- skip (SP3 linker not needed for the current compile-and-diff sweep)"
elif command -v 7z >/dev/null 2>&1 || command -v cabextract >/dev/null 2>&1; then
  echo "   extracting SP3 from $SP3_EXE"
  TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
  if command -v 7z >/dev/null 2>&1; then 7z x -y -o"$TMP" "$SP3_EXE" >/dev/null 2>&1 || true
  else cabextract -q -d "$TMP" "$SP3_EXE" 2>/dev/null || true; fi
  mkdir -p "$MSVC_DIR/bin-sp3"; cp -f "$MSVC_DIR/bin/"* "$MSVC_DIR/bin-sp3/" 2>/dev/null || true
  L=$(find "$TMP" -iname LINK.EXE 2>/dev/null | head -1)
  [ -n "$L" ] && { cp -f "$L" "$MSVC_DIR/bin-sp3/LINK.EXE"; chmod u+rw "$MSVC_DIR/bin-sp3/LINK.EXE"; echo "   SP3 linker staged"; } || echo "   WARNING: no LINK.EXE found inside $SP3_EXE"
  rm -rf "$TMP"; trap - EXIT
else
  echo "   no .cab extractor (cabextract or 7z) -- skip. Install one and re-run to stage the SP3 linker;"
  echo "   the compile-and-diff sweep does not need it."
fi

echo "== python"
if [ ! -x .venv/bin/python ]; then
  python3 -m venv .venv && .venv/bin/pip -q install capstone && echo "   .venv created"
else
  echo "   .venv present"
fi

echo "== extract reference bytes for every mapped function"
.venv/bin/python tools/extract_ref.py
echo "done. Next: .venv/bin/python tools/match_sweep.py"
