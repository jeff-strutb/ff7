# Final Fantasy VII Builder

A native app for macOS, Windows and Linux that builds the native game (`native/`) from the player's own discs. It is
for people who want to play, not to compile: nothing else has to be installed. Nothing in it is game data.

1. What to build for:

   | The Builder on | builds for |
   |---|---|
   | macOS | the Mac (`.app`), the iPhone and iPad (`.ipa`), Android on ARM or x86-64 (`.apk`) |
   | Windows | Windows (a folder with the game in it), Android on ARM or x86-64 (`.apk`) |
   | Linux, x86-64 or ARM | Linux on either processor (a folder with the game in it), Android on ARM or x86-64 (`.apk`) |

2. The images of the player's discs, and the folder to build into. The images can be chosen one by one or all at once:
   the Builder tells which is which. It shows the MD5 it expects of each and the file's own, and builds only from what
   matches. Another disc of the game, a `.cue`, an archive and a compressed image are named as what they are.
3. The build: the code ships inside the Builder, the data comes from the discs. It takes about 1.5 GB, for an `.ipa` twice
   that while it is made.
4. The result, with what to do with it, or the reason the build stopped. A build that failed or was cancelled leaves
   nothing in the folder, and the earlier build as it was. An earlier build is replaced after a question, and only one
   this Builder made: anything else of that name is left alone.

| Disc | What it is for | MD5 |
|---|---|---|
| Final Fantasy VII for the PC (1998), install disc (`.iso`) | needed: the game | `a38f7d7db1579126b6de2a6596a92bbc` |
| Final Fantasy VII (USA) (Disc 1), PlayStation (`.bin`) | needed: music, sound, the uncensored script, films | `cce4e76d020b47847fe8e2f81ff613db` |
| Final Fantasy VII (USA) (Disc 2), PlayStation | needed: films | `ccf63cd314d3e79878323199eb09d7dd` |
| Final Fantasy VII (USA) (Disc 3), PlayStation | needed: films | `eac916b42d5c24f951c8dec2f13a63de` |
| Final Fantasy VII International (Japan) (Disc 1), PlayStation | adds Japanese, which the pause menu switches to while playing | `d87de4eaed7710a10774854e34c2e277` |

The PC's disc is also taken from another image of it, when everything the game has from it is the same; its line then says so.
The finished game needs none of the discs, nor the Builder. What it has of which release: [PORT.md](../native/PORT.md).

## Saved games

They are in the game's own folder, so they go where the game goes. Building again into the
same place leaves them alone: the Builder takes the folder `save` over into the new build.

| The game on | keeps them, and its settings, in |
|---|---|
| macOS | `Final Fantasy VII Saves` beside the app: in it they would break its signature, and go when a newer app takes its place |
| Windows, Linux | `save` beside the program |
| a phone or tablet | the app's own storage |

Where the game may not write there (a disk image, `Program Files`), they are in the system's folder instead:
`~/Library/Application Support/Final Fantasy VII`, `%APPDATA%\Final Fantasy VII`, or `~/.local/share/Final Fantasy VII` (that
folder of `$XDG_DATA_HOME`). Versions up to 1.3 always kept them there: a newer one copies them to the game's folder when it
makes that, and leaves the old ones as they are.

The pause menu's quick save is there too, but only the version of the game that made it can load it.

## What each needs

| | |
|---|---|
| The Builder, and the game it builds for the computer it runs on | macOS 12 or later, Apple silicon or Intel; 64-bit Windows 10 or later; Linux on x86-64 with glibc 2.31 or later, or on 64-bit ARM with glibc 2.35 or later, a Vulkan driver, and GTK 3 for the Builder |
| iPhone and iPad | iOS and iPadOS 15 or later |
| Android | 8 or later, a 64-bit ARM or x86-64 processor, and Vulkan |

### iPhone and iPad: signing

Where the Mac has a code-signing certificate and an unexpired provisioning profile made for it, either for any app or for
this one, the `.ipa` is signed with them, ready to install from Xcode's Devices and Simulators or with Apple Configurator
(`src/mac/ios_sign.sh`). Where it has not, the Builder says so in red, and the `.ipa` is unsigned, for a tool such as
AltStore or Sideloadly to sign.

### Android: signing

Android installs only what is signed, and a newer build over an older one only when both have the same key. So the first
Android build makes a key of the player's own and every later one uses it:

| | |
|---|---|
| macOS | `~/Library/Application Support/Final Fantasy VII Builder/android-signing.key` |
| Windows | `%APPDATA%\Final Fantasy VII Builder\android-signing.key` |
| Linux | `~/.local/share/Final Fantasy VII Builder/android-signing.key` |

The result page names the file and asks the player to keep it: with another key the game has to be removed from the phone
before a newer build goes on, and its saves go with it. A key that cannot be read is an error, never replaced.
`RB_ANDROID_KEY=FILE` names another place for it.

No Android tools are needed. The Builder ships the game's package without a signature, puts the data into it and signs it
itself (`src/core/apk.c`: APK Signature Scheme v2, ECDSA over P-256 with SHA-256, `src/core/crypto.c`).

## How the data gets in

`src/convert` is the converter, in C and part of the Builder, so nothing is run. It writes what the Python programs in
`native/tools` write for a build from the source tree, byte for byte: `tools/compare.sh` compares the two. Its lists come
from the same sources, `native/config` and `native/tools` (`tools/tables.py`). The files go straight where the game reads
them, the folder `data`: in a Mac or iPhone app, beside the program on Windows and Linux, in an Android package's assets.

The game is compiled without the data of `ff7.exe` (`BARE=1`, [build.sh](../native/build.sh)) and reads that from
`data/program.bin` when it starts.

The same discs always give the same files. `build.sh` converts them itself and gives the Builder the MD5 of the whole, with
the Japanese disc and without: the Builder puts nothing in place that differs.

## Layout

| Path | What |
|---|---|
| `src/core/` | portable C: the checks and the build (`build.c`), zip files (`zip.c`), the Android package's signature (`apk.c`, `crypto.c`), MD5, files on each system (`util.c`), the build without a window (`cli.c`), what the pages say (`text.c`) |
| `src/convert/` | the converter: `fc.h` is what the core sees of it |
| `src/mac/` | the AppKit front end, its Info.plist, and `ios_sign.sh` |
| `src/win/` | the Win32 front end, its manifest and resources |
| `src/linux/` | the GTK 3 front end |
| `linux/` | the game's menu entry on Linux, and its installer |
| `README.game.txt` | the README in the Windows and the Linux game's folder |
| `tools/` | the converter alone (`fc_build.sh`, `fc_main.c`), its comparison with the Python programs, and its lists |
| `build.sh` | builds the three Builders into `build/builder/dist/` |
| `release.sh` | builds and publishes them as a GitHub release |
| `check_payload.py` | proves that what is shipped has none of the discs' data |
| `VERSION` | the version, MAJOR.MINOR: the game's too. It never goes down, or Android refuses the newer build |

The icon is the game's, `../native/icon`.

## Building it

```sh
builder/build.sh                 # FinalFantasyVIIBuilder-VERSION-{macOS,Windows}.zip and -Linux-{x86_64,arm64}.AppImage
builder/build.sh linux           # one of them (macos, windows, linux)
HERE=1 builder/build.sh          # from the files as they are, not from the last commit
builder/release.sh --dry-run     # the files and the release's notes, nothing published
builder/release.sh               # tag vVERSION at HEAD, which is pushed already, and publish
```

It runs on a Mac and builds the rest from there; `build.sh` lists what it needs, all five disc images among it. Everything is
built from the last commit, laid out in `build/builder`: changes that are not committed are not in it. `REV=` names another.

## Without a window

```sh
"Final Fantasy VII Builder.app/Contents/MacOS/FinalFantasyVIIBuilder" --cli --target android --disc FILE [--disc FILE...] --dest DIR
```

The same on every system. `--disc` names each of the disc images, in any order. `--target` is one of `mac`, `ios`, `windows`,
`linux`, `linux-x86_64`, `linux-arm64`, `android`, `android-arm64` and `android-x86_64` that the system builds for, itself
when none is named; `linux` is Linux on the processor the Builder runs on, and `android` is Android on ARM. Without `--cli`
the same arguments fill in the pages, and on Windows and Linux `--build` starts the build. `RB_SNAPSHOT=DIR` walks through the
pages and writes a picture of each to DIR: on the Mac and Linux nothing is shown on the screen.
