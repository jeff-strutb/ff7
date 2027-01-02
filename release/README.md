# The downloads

The [Releases page](https://github.com/jeff-strutb/ff7/releases) has the finished game for the Mac, Windows, Linux, Android, the iPhone
and iPad. None of them holds data of the game: on its first launch it asks for images of the player's own discs, checks each by MD5,
makes its data of them and plays. Later launches go straight to the game.

| The player's disc | | MD5 |
|---|---|---|
| Final Fantasy VII for the PC (1998), install disc, `.iso` | needed: the game | `a38f7d7db1579126b6de2a6596a92bbc` |
| Final Fantasy VII (USA) (Disc 1), PlayStation, `.bin` | needed: music, sound, the uncensored script, films | `cce4e76d020b47847fe8e2f81ff613db` |
| Final Fantasy VII (USA) (Disc 2), PlayStation, `.bin` | needed: films | `ccf63cd314d3e79878323199eb09d7dd` |
| Final Fantasy VII (USA) (Disc 3), PlayStation, `.bin` | needed: films | `eac916b42d5c24f951c8dec2f13a63de` |
| Final Fantasy VII International (Japan) (Disc 1), PlayStation, `.bin` | adds Japanese, and the snowboard's stamp | `d87de4eaed7710a10774854e34c2e277` |

They can be chosen all at once: the game tells which is which. Another image of the PC's disc is taken too, when everything the game has from
it is the same. An image of the right kind that does not match can be tried anyway: the setup asks first. Then it may stop, or the game may
have faults; Add files in the pause menu asks for all the images again in that case. After the setup none of them is needed any more. The Japanese one can be added later, by itself, with Add files in
the pause menu. The data takes 1.5 GB, and while it is made again twice that.

| The game on | needs |
|---|---|
| macOS | 12 or later, Apple silicon or Intel |
| Windows | 10 or later, 64-bit, Direct3D 12 or 11 |
| Linux | x86-64 with glibc 2.31 or later, or 64-bit ARM with glibc 2.35 or later; Vulkan; GTK 3 for the first launch |
| iPhone and iPad | iOS and iPadOS 15 or later; the player signs the `.ipa`, with a tool such as AltStore or Sideloadly |
| Android | 8 or later, a 64-bit ARM or x86-64 processor, Vulkan |

## Where the saves and the data are

| The game on | keeps them in |
|---|---|
| Windows, Linux | `saves` and `data`, beside the program |
| macOS | the same two in `Final Fantasy VII Data`, beside the app; not in it, for that would break its signature |
| Android, iPhone, iPad | the app's own storage; the data is left out of backups, the saves are in them |

**Deleting the game's folder, or the app on a phone, deletes both.**

Saves of the games that Final Fantasy VII Builder made, in the system's folder or beside the game, are copied over on the first start and also
left where they were. A new version that is unpacked somewhere else copies the saves and the data of the copy played last; the system's folder
keeps a note of where that is, and nothing else. Where the game's folder cannot be written (an app opened straight from Downloads, a locked
folder) the system's folder is used until it can be, and then all is copied over: `~/Library/Application Support/Final Fantasy VII`,
`%APPDATA%\Final Fantasy VII` or `~/.local/share/Final Fantasy VII`.

To update on Windows and Linux, unpack the new version over the old folder, or start the new one once before deleting the old one.

## How it works

`native/setup` is the first launch, inside the game's own program: `setup.c` checks the files and makes the data, `places.c` finds the folders
and brings saves over, `convert/` turns the discs' data into the game's, and `setup_<system>` has the screens (AppKit, Win32, GTK 3, UIKit;
Android's are in `android/java`). The program is never changed or built on the player's machine, and it starts no other program.
[setup.h](../native/setup/setup.h) explains the rest.

The game is compiled without the data of `ff7.exe` (`BARE=1`, [build.sh](../native/build.sh)) and reads that from `data/program.bin`.
`convert/` writes in C what the Python programs in `native/tools` write for a build from the source tree, byte for byte:
`native/setup/tools/compare.sh` compares the two. Its lists come from the same sources (`native/setup/tools/tables.py`). The same discs always
give the same files, and their MD5s are in [sums.h](../native/setup/sums.h): data that comes out differently is put in place only if the
player chooses to continue with it, and has an `unverified.txt` then, which says what its MD5 was.
After a change to what is made, `native/setup/tools/fc_main.c` prints the new ones.

The setup also goes without a window, for a test: `ff7 --setup --file FILE` with a `--file` for each disc, and `--anyway` for
images that do not match. `FF7_SNAPSHOT=DIR` writes a picture
of each of its pages to DIR; on the Mac and Linux nothing is shown on the screen.

## Building them

On a Mac, from a commit and never from the files being worked on:

```bash
release/build.sh
```

`release/build.sh windows linux` builds only those, and `REV=work` takes the files as they are, to try them. The downloads are put in
`build/release/dist`. What it needs is said at its top.

| | |
|---|---|
| `build.sh` | builds, packages, signs and looks through all of it, and compares what the setup makes of the discs with `sums.h` |
| `check_payload.py` | fails the build if a download holds data of the discs |
| `check_starts.py` | fails the build if a download has a script in it, or a program that can start another one |
| `test_setup.py` | tries a finished download without a window: first start, old saves, an update in place, a copy in a new folder, a locked folder, a setup that was cut off |
| `android_key.sh` | once: makes the key that signs every Android release |
| `publish.sh` | publishes `dist` on the Releases page. It refuses what is not signed, not notarized or not built from the commit being released |

The Mac's app is signed with the Developer ID certificate and notarized with `NOTARIZE=1` through the account Xcode is signed in to. The
Windows program and the `.ipa` are not signed; players sign the `.ipa` themselves.
