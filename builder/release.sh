#!/bin/sh
# builder/release.sh: build Final Fantasy VII Builder for macOS, Windows and Linux and publish the
# four files on the repository's GitHub Releases page as vVERSION (builder/VERSION).
#
# The release is tagged at HEAD as it is when this starts, which must already be on GitHub.
# Run again at the same version it replaces the files of that release.
#
# Usage: builder/release.sh [--dry-run]     (the files and the notes, nothing published)
set -eu
cd "$(dirname "$0")/.."
DRY=0
[ "${1:-}" != --dry-run ] || DRY=1
VERSION=$(cat builder/VERSION)
TAG=v$VERSION
D=build/builder/dist/FinalFantasyVIIBuilder-$VERSION
REPO=https://github.com/jeff-strutb/ff7

if [ -n "$(git status --porcelain -- builder native src include | grep -v '^??' || true)" ]; then
    echo "release: there are uncommitted changes; commit them first" >&2
    exit 1
fi
git fetch -q origin
REV=$(git rev-parse HEAD)               # the commit checked here is the one built and tagged, whatever lands meanwhile
if [ $DRY = 0 ] && ! git merge-base --is-ancestor "$REV" origin/main; then
    echo "release: HEAD is not on origin/main; push it first" >&2
    exit 1
fi
HERE=0 REV=$REV VERSION=$VERSION builder/build.sh

NOTES=build/builder/notes.md
cat > $NOTES <<EOF
Final Fantasy VII Builder makes a native build of Final Fantasy VII from your own discs: the PC game of 1998 with the PlayStation's music, sound and films.

### What the game has
- **Native, with no emulation**: written in C and C++ from the decompilation and compiled for each system.
- **60 steps a second in every part of the game**, drawn at your display's own rate, and pictures as sharp as the window is large.
- **Wide screens filled**, on computers, phones and tablets.
- **Nothing pops in**: the world map's land shows up to the horizon, and the races, the snowboard, the submarine and the motorcycle chase show their ways far ahead.
- **The PlayStation's music, sound effects and films**, as they are on the discs, played by the game itself; nothing is converted a second time.
- **Two English scripts**: Restored, with back what the PC release had censored, and English, as it was in 1998. Spelling and grammar are corrected in both, and the pause menu switches between them at any time.
- **What the PC release had lost is back**, eyes and mouths among it, and [bugs of the original are put right](${REPO}/blob/$REV/native/ORIGINAL_BUGS.md).
- **Japanese in the same game**, if you have disc 1 of Final Fantasy VII International: one more choice in the pause menu.
- **A pause menu** with a quick save that can be made anywhere, and with every key and button to be changed. Names can be typed.
- **Touch controls** on phones and tablets, which are held on their side.

| The Builder on | builds for |
|---|---|
| macOS | the Mac, the iPhone and iPad, Android on ARM or x86-64 |
| Windows | Windows, Android on ARM or x86-64 |
| Linux, x86-64 or ARM | Linux on either processor, Android on ARM or x86-64 |

The game's data is copyrighted, so the Builder does not include it: you provide an image of each of your discs, the Builder checks it, takes the data the game needs from it, and makes a game that runs on its own. Nothing you provide is needed once the build is done.

### Download
- **macOS** (12 or later, Apple silicon and Intel): \`FinalFantasyVIIBuilder-$VERSION-macOS.zip\`. Unzip and open Final Fantasy VII Builder. It is not notarized: if macOS refuses to open it, allow it in System Settings, Privacy & Security.
- **Windows** (10 or later, 64-bit): \`FinalFantasyVIIBuilder-$VERSION-Windows.zip\`. Unzip all of it and run \`FinalFantasyVIIBuilder.exe\` from the unzipped folder (the \`game\` folder beside it holds the game's code). It is not signed: if SmartScreen stops it, choose More info, then Run anyway.
- **Linux** (GTK 3; the game needs a Vulkan driver): \`FinalFantasyVIIBuilder-$VERSION-Linux-x86_64.AppImage\` for PCs and the Steam Deck (glibc 2.31 or later), \`FinalFantasyVIIBuilder-$VERSION-Linux-arm64.AppImage\` for 64-bit ARM (glibc 2.35 or later). Make it executable (\`chmod +x\`) and run it. On a Steam Deck, do this in Desktop Mode. If your system has no FUSE, run it with \`--appimage-extract-and-run\`.

### What it needs
| Disc | | MD5 |
|---|---|---|
| Final Fantasy VII for the PC (1998), install disc | needed | \`a38f7d7db1579126b6de2a6596a92bbc\` |
| Final Fantasy VII (USA) (Disc 1), PlayStation | needed | \`cce4e76d020b47847fe8e2f81ff613db\` |
| Final Fantasy VII (USA) (Disc 2), PlayStation | needed | \`ccf63cd314d3e79878323199eb09d7dd\` |
| Final Fantasy VII (USA) (Disc 3), PlayStation | needed | \`eac916b42d5c24f951c8dec2f13a63de\` |
| Final Fantasy VII International (Japan) (Disc 1), PlayStation | adds Japanese | \`d87de4eaed7710a10774854e34c2e277\` |

A build takes about 1.5 GB.

### Your saved games
They are in the game's own folder: \`save\` in it on Windows and Linux, \`Final Fantasy VII Saves\` beside the app on the Mac. Move them with the game. Building again into the same place leaves them alone, and saves from version 1.3 or older are copied over at the first start. Where the game may not write in its folder, they are in the system's: AppData on Windows, ~/.local/share on Linux, Application Support on the Mac.

### Installing on a phone or tablet
- **iPhone and iPad** (iOS 15 or later): where your Mac has Xcode signing, the .ipa is signed with it, ready to install from Xcode (Devices and Simulators) or Apple Configurator. Otherwise it is unsigned, for you to sign and install with a tool such as AltStore or Sideloadly.
- **Android** (8 or later, with Vulkan): choose Android (ARM) for almost every phone and tablet, Android (x86-64) for a device with an Intel or AMD processor. Copy the .apk to the phone or tablet and open it there. It is signed with a key of your own that the Builder makes and keeps; the last page says where. Keep that file: a newer build installs over this one, and your saves stay, only with the same key.

Source: [builder/](${REPO}/tree/$REV/builder), [native/](${REPO}/tree/$REV/native).
EOF
if [ $DRY = 1 ]; then
    cat $NOTES
    ls -l "$D"-*
    exit 0
fi
set -- "$D-macOS.zip" "$D-Windows.zip" "$D-Linux-x86_64.AppImage" "$D-Linux-arm64.AppImage"
if gh release view "$TAG" >/dev/null 2>&1; then
    # the same version again: its tag moves to the source these files are from
    git tag -f "$TAG" "$REV" >/dev/null
    git push -q -f origin "refs/tags/$TAG"
    gh release upload "$TAG" "$@" --clobber
    gh release edit "$TAG" --notes-file $NOTES
else
    gh release create "$TAG" "$@" --target "$REV" --title "Final Fantasy VII Builder $VERSION" --notes-file $NOTES
fi
gh release view "$TAG" --json url -q .url
