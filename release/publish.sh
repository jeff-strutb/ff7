#!/bin/sh
# release/publish.sh: build the downloads (build.sh) and publish them on the repository's Releases page as vVERSION
# (release/VERSION).
#
# The release is tagged at REV, or HEAD as it is when this starts, which must already be on GitHub. Running it again at the
# same version replaces that release's files.
#
# Usage: release/publish.sh [--dry-run] [--no-build] [--leave-uncommitted]
#   --dry-run   the notes and the files, nothing published
#   --no-build  publish what is in build/release/dist, which must have been built from that commit (build.sh writes the commit to
#               dist/REV): for files checked before the release
#   --leave-uncommitted  go on when release/ or native/ has changes that are not committed, as when another branch of the
#               work is under way there. The release is built from the commit, so they are not in it: they are named
#   env: REV    the commit to release (default: HEAD): for files that were built and checked before others landed
# It needs the Android key (android_key.sh, once), and Xcode signed in to the team's account, which notarizes the Mac's app.
set -eu
cd "$(dirname "$0")/.."
DRY=0 BUILD=1 LEAVE=0
for a in "$@"; do
    case $a in
        --dry-run) DRY=1 ;;
        --no-build) BUILD=0 ;;
        --leave-uncommitted) LEAVE=1 ;;
        *) echo "publish: unknown argument $a" >&2; exit 2 ;;
    esac
done
die() { echo "publish: $*" >&2; exit 1; }
REV=$(git rev-parse --verify "${REV:-HEAD}^{commit}")   # the commit checked here is the one tagged, whatever lands meanwhile
VERSION=$(git show "$REV:release/VERSION")
TAG=v$VERSION
DIST=build/release/dist
NAME=FinalFantasyVII-$VERSION
REPO=https://github.com/jeff-strutb/ff7
set -- "$DIST/$NAME-macOS.zip" "$DIST/$NAME-Windows.zip" "$DIST/$NAME-Linux-x86_64.tar.gz" "$DIST/$NAME-Linux-arm64.tar.gz" \
    "$DIST/$NAME-iOS.ipa" "$DIST/$NAME-Android-arm64.apk" "$DIST/$NAME-Android-x86_64.apk"

if [ $DRY = 0 ]; then
    OPEN=$(git status --porcelain -- release native)
    if [ -n "$OPEN" ]; then
        [ $LEAVE = 1 ] || die "release/ or native/ has uncommitted changes; commit them first"
        printf 'publish: not committed, so not in this release:\n%s\n' "$OPEN" >&2
    fi
    git fetch -q origin
    git merge-base --is-ancestor "$REV" origin/main || die "$REV is not on origin/main; push it first"
fi
[ $BUILD = 0 ] || CLEAN=1 NOTARIZE=1 REV=$REV VERSION=$VERSION release/build.sh
if [ $DRY = 0 ]; then
    BUILT=$(cat $DIST/REV 2>/dev/null || true)
    [ "$BUILT" = "$REV" ] || die "the files in $DIST are not built from $REV; build them first"
    [ ! -f $DIST/NOT-READY ] || { echo "publish: not to be published:" >&2; cat $DIST/NOT-READY >&2; exit 1; }
    for f in "$@"; do [ -f "$f" ] || die "no $f"; done
    # what is given away is looked at itself, not only what build.sh said of it
    W=$(mktemp -d)
    ditto -x -k "$1" "$W"
    codesign --verify --deep --strict "$W/Final Fantasy VII.app" && xcrun stapler validate -q "$W/Final Fantasy VII.app" ||
        { rm -rf "$W"; die "the Mac's app is not signed and notarized"; }
    rm -rf "$W"
    SIGNER=${ANDROID_HOME:-$(brew --prefix)/share/android-commandlinetools}/build-tools/35.0.0/apksigner
    for f in "$6" "$7"; do
        "$SIGNER" verify --print-certs "$f" | grep -q 'certificate DN: CN="*Strut B' || die "$f is not signed with the release's key"
    done
fi

NOTES=$(mktemp)
cat > "$NOTES" <<EOF
A native build of **Final Fantasy VII** (PC, 1998; PlayStation, 1997): the PC game's own code, decompiled and compiled for your device, with the PlayStation's music, sound and films. Nothing is emulated.

**The download is the finished game.** The first time you start it, it asks for images of your own discs, checks them by MD5 and makes its data from them, usually in under a minute. After that you can archive or remove them. They are asked for once: new versions do not ask again. The game's data is copyrighted, so it is not included.

### New in the next release
- **More copies of the PC disc are accepted:** an image without the disc's long file names passed the check, but the setup then ended with "The data came out wrong".
- **Files that do not match can be tried anyway:** the setup says which do not and asks whether to continue. With such a copy it may stop, or the game may have faults; Add files in the pause menu's settings then lets you choose other images.
- **A slip in the script corrected:** at the first boss, Barret's "Let's see what it does when it's tail's up…" now says "its tail's up". He says it only if Cloud is knocked out when the tail first goes up.

### New in 1.11
- **Cinematics no longer stutter** when another program uses the graphics card. On a computer, up to ten seconds of pictures are drawn ahead and kept in memory: at most a 64th of what the machine has, and never more than about 700 MB. Phones and tablets keep eight pictures ready, as before.
- **A film's sound no longer waits for its pictures.** If the pictures ever run out, late ones are passed over and the sound goes on.

The films look and sound the same as before.

### New in 1.1
- **Backdrops:** the painted backgrounds of towns, buildings and dungeons are drawn anew with more detail as you play, in every scene of the game, by the same trained neural network that draws the films. Backdrops in the pause menu's settings chooses Restored or Original, apart from Cinematics. A device whose graphics are too slow for it shows the original ones.
- **Scenes keep moving** while the picture goes black before a film: characters, fans and lights no longer stand still.

If you have 1.0 or 1.1, this one does not ask for your discs again (see Updating below). A quick save made in an older version does not load in this one, so save in the game itself first.

### Download
- **macOS** (12 or later, Apple silicon and Intel): \`$NAME-macOS.zip\`. Unzip it, move Final Fantasy VII to Applications or a folder of your own, and open it. It is signed and notarized.
- **Windows** (10 or later, 64-bit, Direct3D 12 or 11): \`$NAME-Windows.zip\`. Unzip all of it and open \`ff7.exe\`. It is not signed: if SmartScreen stops it, choose More info, then Run anyway.
- **Linux** (Vulkan; GTK 3 for the first launch): \`$NAME-Linux-x86_64.tar.gz\` for PCs and the Steam Deck (glibc 2.31 or later), \`$NAME-Linux-arm64.tar.gz\` for 64-bit ARM (glibc 2.35 or later). Unpack it and open \`ff7\`. Add to Applications, at the end of the setup, puts it in your desktop's menu, where Steam's Add a Non-Steam Game finds it.
- **Android** (8 or later, with Vulkan): \`$NAME-Android-arm64.apk\` for nearly every phone and tablet, \`$NAME-Android-x86_64.apk\` for a 64-bit Intel or AMD processor. Copy it and your disc images to the device and open it there.
- **iPhone and iPad** (iOS 15 or later): \`$NAME-iOS.ipa\`. It is unsigned: sign and install it with a tool such as AltStore or Sideloadly and your own Apple ID, and put your disc images in Files. With a free Apple ID it has to be signed again every 7 days; the game's data and your saves stay as long as you use the same Apple ID and do not delete the app.

### What it needs
| Your disc, as an image | | MD5 |
|---|---|---|
| Final Fantasy VII for the PC (1998), install disc, \`.iso\` | needed | \`a38f7d7db1579126b6de2a6596a92bbc\` |
| Final Fantasy VII (USA) (Disc 1), PlayStation, \`.bin\` | needed | \`cce4e76d020b47847fe8e2f81ff613db\` |
| Final Fantasy VII (USA) (Disc 2), PlayStation, \`.bin\` | needed | \`ccf63cd314d3e79878323199eb09d7dd\` |
| Final Fantasy VII (USA) (Disc 3), PlayStation, \`.bin\` | needed | \`eac916b42d5c24f951c8dec2f13a63de\` |
| Final Fantasy VII International (Japan) (Disc 1), PlayStation, \`.bin\` | adds Japanese | \`d87de4eaed7710a10774854e34c2e277\` |

You can choose them all at once: the game tells which is which. Another copy, with another MD5, can be tried anyway. The Japanese disc can also be added later: Add files in the pause menu's settings asks for it at the next start. The game's data takes 1.5 GB.

### Your saves
- **Windows and Linux:** \`saves\` beside the game, and the game's data in \`data\`. **Mac:** the same two in \`Final Fantasy VII Data\`, beside the app. **Phones and tablets:** inside the app.
- **Deleting the game's folder, or the app on a phone, deletes them.**
- **Updating on a Mac:** put the new app where the old one is, beside \`Final Fantasy VII Data\`.
- **Updating on Windows and Linux:** unpack the new version over the folder you have, or start the new one once before you delete the old folder, so that it can copy your saves and data.

### If you have a game made by the Builder
- **Mac, Windows and Linux:** saves that are in the system's folder for the game are copied on the first start, and so are those in \`save\` (on the Mac \`Final Fantasy VII Saves\`) where you put the new game beside them. The old ones stay where they were. A quick save made by the old version does not load, so save in the game itself first.
- **Android:** that game was signed with a key of your own, so this one cannot be installed over it. Uninstall the old one first. **That deletes its saves.** From this version on, updates install over it and keep them.
- **iPhone and iPad:** signed with the same Apple ID and bundle identifier it installs over the old one and keeps the saves.

### The game
- **60 steps a second in every part of the game**, drawn at your display's own rate, and pictures as sharp as the window is large.
- **Wide screens filled**, on computers, phones and tablets.
- **Nothing pops in:** the world map's land shows up to the horizon, and the races, the snowboard, the submarine and the motorcycle chase show their ways far ahead.
- **The PlayStation's music, sound effects and films**, played by the game itself from what is on the discs.
- **Films with new detail:** a trained neural network draws them at four times their size as they play. Cinematics in the pause menu chooses Restored or Original.
- **Backdrops with new detail**, drawn in the same way, or as they were.
- **Uncensored:** what the PC release changed in the script is put back, and its spelling is right.
- **What the PC release had lost is back**, eyes and mouths among it, and [bugs of the original are fixed]($REPO/blob/$REV/native/ORIGINAL_BUGS.md).
- **English and Japanese in one game**, with the Japanese disc: the pause menu switches between them at any time.
- **A pause menu** with a quick save that can be made anywhere, and with every key and button to be changed. Names can be typed.
- **Quick to answer:** buttons are read as late as they can be, and a step that the original waited is gone.
- **Touch controls** on phones and tablets, which are held on their side.

Source: [native/]($REPO/tree/$REV/native), [release/]($REPO/tree/$REV/release).
EOF

if [ $DRY = 1 ]; then
    cat "$NOTES"
    ls -la "$@" || true
    [ ! -f $DIST/NOT-READY ] || { echo "not to be published yet:"; cat $DIST/NOT-READY; }
    rm -f "$NOTES"
    exit 0
fi
if gh release view "$TAG" >/dev/null 2>&1; then
    # the same version again: its tag moves to the source these files are from
    git tag -f "$TAG" "$REV" >/dev/null
    git push -q -f origin "refs/tags/$TAG"
    gh release upload "$TAG" "$@" --clobber
    gh release edit "$TAG" --notes-file "$NOTES"
else
    gh release create "$TAG" "$@" --target "$REV" --title "Final Fantasy VII $VERSION" --notes-file "$NOTES"
fi
rm -f "$NOTES"
gh release view "$TAG" --json url -q .url
