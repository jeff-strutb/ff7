# Final Fantasy VII: bit-exact decompilation

## Bring your classic game to a new generation

**Jeffrey Wilbur, Strut B, LLC** ·
[retro@strutb.com](mailto:retro@strutb.com)

If you hold the rights to a classic game, I would love to help it live
again. This repository shows the ground such a return is built on: I take
a shipped game back to readable, commented source that, fed to the compiler
the game was made with, gives back the original's own machine code. From
there that source can run natively on today's hardware, with no emulation of
any processor, as my Aladdin, Stunt Race FX and Top Gear Rally remasters do,
all without losing the game your players remember.

- **Preserve** it: source you own and can read, maintain and build on,
  recovered from the code that shipped, checked against the original at
  every step.
- **Remaster** it: modern frame rates, screens and controls, on the
  platforms your audience plays on today, with the feel of the original
  intact.
- **Reach new players**, and give your longtime fans the version they
  always pictured.

If you have a game you would like to see again, write to me at
[retro@strutb.com](mailto:retro@strutb.com).

## Final Fantasy VII

**Started September 5, 2026; under way.** The 1998 Windows release of *Final
Fantasy VII* (`ff7.exe` 1.00) is decompiled to C++, one file for each source
file of the original as far as those are known. All the code the compiler made is
byte exact. The routines the original had in hand-written assembly are C++ that
does the same, tested against the original's own code. Every function is named and
documented ([Current Status](#current-status)). What is left:

- **The whole program.** The functions are graded one by one. They are not linked
  back into one image yet, and the program's data is not reproduced yet.

Every function, global, record, parameter and local, and every field the code
uses, has a name that says what it is for, and every function has a header that
says what it does and how. [config/names.csv](config/names.csv) lists the names
with their addresses. Where the code does not show what something is for, its
text says so.

Every function of the game's own code has to be certified, named and documented,
code nothing reaches included ([the standard](docs/STANDARD.md)).

## License, and no claim to the game

**I claim no ownership whatsoever of the decompiled source code.**
*Final Fantasy VII*, its code and its assets belong to their rights holders.
The C++ in this repository is a reconstruction of their work, recovered so
that it compiles back to the original bytes. It is not mine to own, license or
give away, and nothing here says otherwise. No game data ships in this
repository: every build starts from your own copy of the game.

This project exists for preservation and for love of this game, so that the
*Final Fantasy VII* Square made, in the form it reached the PC in 1998, can
still be read, studied, built and played long after the discs and the systems
it shipped for are gone.

The work that is my own (the tools) is dedicated to the public domain under
[CC0 1.0 Universal](LICENSE). Anyone may use it for any purpose, with no
permission or credit needed.

**Why CC0.** A preservation project should claim as little as possible. CC0
asserts nothing over the reconstructed game, and it gives everything that is
mine to the public domain, with a fallback licence for countries where
copyright cannot be waived outright. That fallback is why CC0 was chosen over
the Unlicense, which has the same intent but no fallback.

## Final Fantasy VII Remastered

`native/` is the whole game as a native 64-bit program for Mac, Windows, Linux,
Steam Deck, iPhone, iPad and Android: the field, the battles, the world map, the
menus, the minigames, the films and the ending. It is the decompiled code itself,
compiled for each system. Nothing is emulated: no processor, no operating system,
no graphics card. The rules, the balance and the scripts are the PC release's. The
music, the sound effects and the films are the PlayStation's, decoded from the
discs' own data and never re-encoded. The design is in
[native/PORT.md](native/PORT.md).

![The Highwind over the snowfields of the north, in a very wide window](docs/native/shots/ultrawide.png)

| ![Cloud and Tifa in the bar, with Avalanche at the table](docs/native/shots/seventh-heaven.png)<br>The 7th Heaven | ![Red bridges and a tiled roof over blue water](docs/native/shots/wutai.png)<br>Wutai |
|---|---|
| ![Cloud strikes the Guard Scorpion as the scene goes dark](docs/native/shots/omnislash.png)<br>Omnislash, with the darkness that the PC release had lost | ![Bahamut ZERO spreads its wings in space](docs/native/shots/bahamut-zero.png)<br>Bahamut ZERO, at 60 steps a second |
| ![The pause menu over a street in Midgar, with its settings](docs/native/shots/pause.png)<br>The pause menu | ![Every control with its button on a PlayStation controller](docs/native/shots/controls.png)<br>The controls, named for the controller in use |

Cinematics and Backdrops each have a switch in the pause menu, **Original** or
**Restored**. These are close up, as on a large screen:

| Original | Restored |
|---|---|
| ![Sephiroth's eyes in the fire, soft and blurred](docs/native/shots/cinematic-original.png)<br>Cinematics: as on the disc | ![The same picture with clear eyes and strands of hair](docs/native/shots/cinematic-restored.png)<br>Cinematics: drawn anew as the film plays |
| ![A roof in Wutai in large squares](docs/native/shots/backdrop-original.png)<br>Backdrops: as in the original | ![The same roof with clean edges and tiles](docs/native/shots/backdrop-restored.png)<br>Backdrops: drawn anew |

The language changes in the middle of a line:

| ![Aeris and Cloud in the church, with an English message](docs/native/shots/church-english.png)<br>English | ![The same moment with the message in Japanese](docs/native/shots/church-japanese.png)<br>Japanese |
|---|---|

On phones and tablets there are controls for what can be done just then:

| ![A battle on a phone, with the list of summons and a few buttons at the sides](docs/native/shots/touch-battle.png)<br>A summon and its target | ![Cloud on the snowboard, with a stick and three buttons](docs/native/shots/touch-snowboard.png)<br>The snowboard |
|---|---|

*Pictures the native game drew on Metal, run without a window on January 1, 2027:
16:9 at 1280 x 720, the first at 2560 x 1080 and the two with touch controls at a
phone's 2532 x 1170, these three scaled down. The close-ups are cut from pictures
2,160 and 1,792 pixels high, at their full size. Each was started at its scene by a
test entry to the same code.*

### Features

**The original, restored**

- **Fully native.** The whole game, compiled from the decompiled source, with no
  emulation.
- **The best of three releases.** The PC game, the PlayStation's music, sound and
  films, and the Japanese of *Final Fantasy VII International*.
- **The PlayStation's music and sound effects,** played live from the discs' own
  notes and samples by a native version of its sound driver and sound chip.
- **More than 120 original bugs fixed.** Magic defence counts, W-Item no longer
  makes items, and no materia vanishes with a change of armour
  ([every fix](native/ORIGINAL_BUGS.md)).
- **What the PC release lost is back:** shadows and darkness in battle, true fades,
  the full light of the world map, the looks on faces, the glow of the swirl before a
  battle, and the stars after the ending.
- **Uncensored.** The words that the PC release had replaced with signs are back.
  Its script of 1998 is there as well, and both have their slips of spelling
  corrected.
- **English and Japanese in one game,** changed in the pause menu at any time, in a
  message, a menu or a battle too ([how](native/LANGUAGE.md)).

**Picture**

- **60 steps a second in every part of the game.** The original stepped its fields
  30 times a second and its battles 15. The pace is still the original's.
- **Drawn at the display's own rate,** 120 Hz and more included, with no limit.
- **As sharp as the window.** Everything in 3D is drawn at the window's own
  resolution, whatever its size.
- **True widescreen, ultrawide too.** A wider window shows more of the world, the
  battlefield and the towns. Nothing is stretched, mirrored or repeated to fill it.
- **Nothing pops in.** The world map's land shows up to the horizon, and the
  snowboard's slope, the chocobo course and the motorcycle's road lie far ahead.
- **Cinematics, Restored or Original.** A trained neural network draws each picture
  of a film at four times its size while it plays, or the film is shown as it is on
  the disc.
- **Backdrops, Restored or Original.** The same network draws the painted
  backgrounds of every town and dungeon anew, lights and moving parts included.
- **From film to play without a break.** The field keeps moving while black bars
  close in for a film, and they open again when it ends.

**Play**

- **Quick save anywhere,** in a battle or the middle of a scene too, and go on from
  that very moment. Each save is shown with its party, place, time and gil before it
  is loaded or written over.
- **Run-ahead.** With keys or a controller, menus, the title and battle commands
  answer a sixtieth of a second sooner than the game's own steps allow.
- **A pause menu over everything,** films included, made of the game's own windows
  ([what it has](native/PAUSE.md)).

**Controls**

- **Keyboard and controllers** (Xbox, PlayStation, Nintendo), with every button
  changeable. The other stick turns the camera on the world map.
- **Touch controls made for phones and tablets.** Touch a person to talk, an enemy to
  strike, an entry of a menu to choose it. What has no picture of its own gets a
  button named for what it does, only while it does something
  ([screen by screen](native/TOUCH.md)).
- **Controls for each minigame:** the motorcycle, the chocobo race, the snowboard,
  Fort Condor, the submarine and the shooting coaster.
- **Names typed on a keyboard,** the phone's own too. In Japanese, kana are typed as
  they sound.

**Platforms**

- **Mac, Windows, Linux, Steam Deck, iPhone, iPad and Android,** on Metal,
  Direct3D 12 or 11, and Vulkan.
- **Finished downloads** for each of them. They ask for images of your own discs
  once, on the first launch ([below](#playing-it)).

### Playing it

The [Releases page](https://github.com/jeff-strutb/ff7/releases) has the finished
game for the Mac, Windows, Linux (x86-64 and ARM), Android (ARM and x86-64) and
the iPhone and iPad. None of the downloads holds data of the game. On its first
launch it asks for images of your own discs, checks them by their MD5s and makes
its data from them, once. After that it needs none of them. Another copy of a disc
can be tried anyway: the setup says that it does not match and asks.

| Your disc, as an image | | MD5 |
|---|---|---|
| PC (1998), install disc, `.iso` | needed | `a38f7d7db1579126b6de2a6596a92bbc` |
| PlayStation (USA) Disc 1, `.bin` | needed | `cce4e76d020b47847fe8e2f81ff613db` |
| PlayStation (USA) Disc 2, `.bin` | needed | `ccf63cd314d3e79878323199eb09d7dd` |
| PlayStation (USA) Disc 3, `.bin` | needed | `eac916b42d5c24f951c8dec2f13a63de` |
| PlayStation, International (Japan) Disc 1, `.bin` | adds Japanese | `d87de4eaed7710a10774854e34c2e277` |

Where the saves are, what each system needs and how the downloads are built:
[release/README.md](release/README.md).

### Building it from source

The build takes `orig/ff7.exe`, which [`setup.sh`](#building--setup) stages, and
images of your PlayStation discs in `reference/psx/`. With a disc of *Final Fantasy
VII International* among them the game has Japanese too. `DATA` is the `data` folder
of your PC game, as a full path. Nothing made from any of it is ever committed.

```bash
FF7_DATA=DATA native/build.sh              # the program; the first time also the game's data, from your copies
FF7_DATA=DATA native/package_app.sh        # build/native/macos-metal/Final Fantasy VII.app
FF7_DATA=DATA native/package_ios.sh        # build/native/ios-metal/Final Fantasy VII.app, for the Simulator
FF7_DATA=DATA native/package_android.sh    # build/native/android-vulkan/FinalFantasyVII.apk
```

It needs `clang` and Python 3; iOS needs Xcode, and Android the SDK and the NDK.
`native/build.sh` builds the program for Windows and Linux too
([PORT.md](native/PORT.md#building)). [`release/build.sh`](release/README.md) makes
all the downloads on a Mac.

### Checks

The game can play a script without a window or sound, write pictures of it, and
repeat a run exactly. The pictures above come from such runs:

```bash
HOST=null RENDER=metal native/build.sh
FF7_DATA=DATA FF7_CHECK=script.txt build/native/null-metal/ff7
```

[PORT.md](native/PORT.md#checks) has the script's commands and the other checks.

## The Decompilation Standard

The purpose of a decompilation, as opposed to a recompilation, is
preservation: recovering the game itself, as written, in a form that outlives
the original hardware and media. Playability and portability are welcome side
effects, not the direct goal. With a bit-exact decompilation, every function,
built with the original compiler, must reproduce the original machine code
byte for byte. A bit-exact match is 100% reliability that the source is
accurate to the original, ensuring preservation for future generations.

This game was compiled from C++, and its compiler is known: Visual C++ 5.0
with Service Pack 3, the game's own code with `/Od`, which optimises nothing.
So byte exact is what everything the compiler made is held to. The one exception
is what a person wrote in assembly: no C++ gives those bytes back, so it is C++
that behaves exactly like the original, run against it. That counts in M1 and
never in M2.

## Project Purpose

A bit-exact decompilation of **Final Fantasy VII** (PC, 1998), held to the MAME
standard: the C++ source is the single source of truth and must compile to
**byte-identical output** under the original compiler, while the same source is
meant to cross-compile to modern platforms. Progress is measured in
certified code only; playability is a consequence, never a reason to reorder
the work.

## Game background

Square made *Final Fantasy VII* for the PlayStation in 1997. The Windows
version, published by Eidos, followed in 1998. It is the same game on another
engine library: the field, the battles, the world map, the menus and the
minigames, over a layer for DirectX and a software renderer.

Three things make this program a good one to decompile:

- **It shipped unoptimised.** 96.4% of its code section is `/Od` code: every
  local in memory, one statement at a time. Where the source is right, the
  bytes are right.
- **Its source tree is still visible.** The memory routines were given the
  file and line of every caller, so about a hundred of the original's paths
  survive in the program (`C:\FF7\Src\Battle\Battle.cpp`).
- **It is not packed or encrypted.**

The full analysis is in [docs/DECOMP_VIABILITY.md](docs/DECOMP_VIABILITY.md).

### Memory map

| Where it runs | Size | What |
|---|--:|---|
| `00401000` | 3,843,584 B | Code: the game, its engine library, and the C runtime |
| `007AC000` | 13,824 B | Import tables |
| `007B0000` | 1,959,424 B | Data with a value: tables, strings, constants |
| after it | 5,979,164 B | Data without one, cleared at the start |
| `00F43000` | 2,560 B | The icon |

The C runtime (Service Pack 3's `LIBCMT.LIB`) lies in two places of the code
section and is reproduced by linking it, not decompiled
([docs/DENOMINATOR.md](docs/DENOMINATOR.md)).

## Two decompilations, one game

My cartridge games are decompiled twice, as assembly and as C. This game was
compiled from C++, so the right C++ fed to the original compiler gives back the
original bytes, and one source carries both proofs:

- **C++, byte exact.** This tree. It says what the game does, and it compiles
  to the game's own code.
- **Assembly.** There is no assembly tree here. Where the two could disagree,
  the program itself is right, and `tools/grade.py` compares against it
  directly. A few routines of the original were written in assembly by hand
  (parts of the software renderer, the matrix code and the memory fills).
  Those are written as C++ that does the same, tagged `@behaves`, and are tested
  against the original's own code (`tools/behave.py`). One of them, which reads
  the processor's clock counter, keeps its few lines of assembly, because C++ has
  no word for that instruction.

The PlayStation game is a sister, not a source of bytes: its public
decompilation helps with names and structure, never with code. This repository
holds its own decompilation of it in [psx/](psx/README.md), the American and the
Japanese International release from one source, with its own count, by the same
meaning of M1 and M2.

## Timing: behaviour exact

**Byte exact settles timing too.** Where a function is byte exact the compiler
gives back the very same instructions, so it takes the time the original took
on the same machine. The behaviour-exact routines make no such claim: they give
the original's results, but with other instructions, so not in the same time.

## Current Status

**M1** is the code in functions that are certified: byte exact, or behaviour exact
where the original is hand-written assembly. **M2** is the code in
functions that are byte exact, fully named and documented. Both are measured in
bytes, never in functions, over every code byte of the game; the C runtime is
not in the count. The numbers and pictures below are a snapshot of December 26,
2026; regenerate them in one step with `python3 tools/progress.py`: do not
hand-edit them.

<!-- progress:start -->
**M1 100.0%, M2 99.2%** of 3,748,578 B of the game's code, code nothing reaches included.

```
M1  certified: byte exact, or behaviour exact where the original is assembly
    ████████████████████████████████████████  100.0%   3,748,578 / 3,748,578 B, 10,273 of 10,273 functions
M2  byte exact, every name in place, every function documented
    ███████████████████████████████████████░   99.2%   3,720,214 / 3,748,578 B, 10,139 of 10,273 functions
```

![Progress of the whole game and by area](docs/progress.svg)

![Every function by area, coloured by status](docs/progress-map.svg)

Every box is one function, sized by its code bytes and grouped by area: blue M2, light blue byte exact with names or its header missing, green behaviour exact, amber written but not certified, grey to do.

| | |
|---|---|
| Functions byte exact | 10,139 of 10,273 |
| Functions behaviour exact, assembly in the original | 134, 28,364 B |
| Written, not certified yet | 0 functions, 0 B |
| Outside the count: library | 54,914 B |

Percentages are rounded down. What is written counts in neither M1 nor M2 until it is certified. Generated by `tools/progress.py`.
<!-- progress:end -->

The program is not linked back into a whole image yet, and its data section is
not reproduced yet.

Query the tree; do not trust a number in this file.

## More

- [docs/STANDARD.md](docs/STANDARD.md): the standard: what a function must do,
  and how it is certified.
- [docs/WRITING.md](docs/WRITING.md): how functions are written, named, filed
  and checked, a lot at a time.
- [docs/IDIOMS-OD.md](docs/IDIOMS-OD.md): what the compiler makes of each form
  of the source.
- [docs/DENOMINATOR.md](docs/DENOMINATOR.md): what is in the count, what is
  library code, and how each function got its file.
- [docs/DECOMP_VIABILITY.md](docs/DECOMP_VIABILITY.md) and
  [docs/VERSIONS.md](docs/VERSIONS.md): the program, its compiler, and why 1.00
  and not 1.02.
- [docs/LEARNINGS.md](docs/LEARNINGS.md) and
  [docs/POC-0x41FB14.md](docs/POC-0x41FB14.md): the lessons of the first
  functions.

## Final Fantasy VII decompilation

**What the bars measure.** Bytes of code, not functions. The denominator is
every code byte of the game's own functions in `config/tus.csv`, with the code
nothing is known to reach. The areas are the directories under `src`.

<!-- progress-detail:start -->
| Area | Functions | Code | Behaviour exact | M1 | M2 |
|---|--:|--:|--:|---|---|
| battle | 4,742 | 1,871,871 B | 0.0%: 0 B | `████████████` 100.0%: 1,871,871 B | `████████████` 100.0%: 1,871,871 B |
| lib | 1,695 | 413,547 B | 6.7%: 27,779 B | `████████████` 100.0%: 413,547 B | `███████████░` 93.2%: 385,768 B |
| menu | 666 | 403,585 B | 0.0%: 0 B | `████████████` 100.0%: 403,585 B | `████████████` 100.0%: 403,585 B |
| field | 712 | 279,574 B | 0.0%: 56 B | `████████████` 100.0%: 279,574 B | `███████████░` 99.9%: 279,518 B |
| submarine | 80 | 163,644 B | 0.0%: 0 B | `████████████` 100.0%: 163,644 B | `████████████` 100.0%: 163,644 B |
| wm | 496 | 128,505 B | 0.0%: 29 B | `████████████` 100.0%: 128,505 B | `███████████░` 99.9%: 128,476 B |
| snobo | 843 | 126,669 B | 0.2%: 304 B | `████████████` 100.0%: 126,669 B | `███████████░` 99.7%: 126,365 B |
| condor | 333 | 99,160 B | 0.0%: 0 B | `████████████` 100.0%: 99,160 B | `████████████` 100.0%: 99,160 B |
| chocobo | 153 | 71,161 B | 0.0%: 0 B | `████████████` 100.0%: 71,161 B | `████████████` 100.0%: 71,161 B |
| highway | 189 | 59,483 B | 0.3%: 196 B | `████████████` 100.0%: 59,483 B | `███████████░` 99.6%: 59,287 B |
| main | 167 | 54,182 B | 0.0%: 0 B | `████████████` 100.0%: 54,182 B | `████████████` 100.0%: 54,182 B |
| coaster | 124 | 41,057 B | 0.0%: 0 B | `████████████` 100.0%: 41,057 B | `████████████` 100.0%: 41,057 B |
| credits | 64 | 34,244 B | 0.0%: 0 B | `████████████` 100.0%: 34,244 B | `████████████` 100.0%: 34,244 B |
| movie | 9 | 1,896 B | 0.0%: 0 B | `████████████` 100.0%: 1,896 B | `████████████` 100.0%: 1,896 B |
| **All** | 10,273 | 3,748,578 B | 0.7%: 28,364 B | `████████████` 100.0%: 3,748,578 B | `███████████░` 99.2%: 3,720,214 B |
<!-- progress-detail:end -->

### Commands

```bash
python3 tools/grade.py              # every function compiled and compared with the original
python3 tools/grade.py --diffs      # the same, and a diff of each function that is not exact
python3 tools/grade.py --check      # compile only, and print the errors
python3 tools/behave.py             # after a grade: what was assembly, run against the original
python3 tools/names.py left         # what still has no name
python3 tools/progress.py           # the blocks and pictures here, from what the grade measured
```

`grade.py` takes file names to work on a part of the tree, `behave.py` the names of
functions.

### How the C++ is verified

`tools/grade.py` compiles each source file with Visual C++ 5.0 SP3 (`/Od`,
under Wine) and compares every tagged function with `orig/ff7.exe`:

- **every byte** of its body outside relocations;
- **every relocation**: a call must go where the original calls, and a global,
  a field or a table must lie at the original's address;
- **what it refers to**: strings and constants must hold what the original's
  hold;
- **the jump tables** of its `switch` statements, entry by entry.

`@implements` above a function is the claim that all of that holds. `@draft`
makes no claim, and `@made` marks the exception clean-up the compiler makes for
another function.

`@behaves` marks what was assembly in the original. `tools/behave.py` runs the
original's code and ours side by side on the same random input, 3,000 cases for
each function, and compares memory, result, stack, registers and the floating
point unit. [The standard](docs/STANDARD.md) says what it lets pass. M1 counts what
these two tools find, never the tag alone.

### Keeping it that way

A function is not done until it says what it does and how, and lives in the
file it was compiled from. The hooks in `.githooks/`
(`python3 tools/common/install_hooks.py` turns them on) refuse an `@implements`
without its full header, a file named for an address, a raw address in the
source and any game data. A changed file is graded again before it counts.

### Architecture

    src/<area>/              the game's C++, one file for each original source file:
                             battle, field, menu, wm (the world map), main, movie, credits,
                             the minigames (chocobo, coaster, condor, highway, snobo, submarine)
                             and lib (the engine library)
    include/                 types.h, globals.h and functions.h, shared by every file through game.h
    config/                  tus.csv (every function, its size and its file), library.csv (the C
                             runtime), and what is known of names and modules
    tools/                   grade.py, behave.py, progress.py, names.py, tumap.py, crtfence.py, c1hash.py
    tools/behave/            the program that runs the original's assembly beside our C++
    tools/lift/              wrote the first draft of the tree from the program's code
    tools/common/            the commit checks; .githooks/ has the hooks that run them
    docs/                    the standard, how to write, the compiler, the pictures
    native/                  the native port for Windows, macOS, Linux, iOS and Android, built from
                             src/ and include/ (native/PORT.md)
    release/                 builds, checks and publishes the downloads of that game (release/README.md)
    ports/                   room for platform layers; nothing yet
    reference/, orig/        your discs and installers, and the programs taken from them (not tracked)
    build/                   everything generated (not tracked)

### Building & Setup

- **`sh setup.sh`** stages everything inside the repo and installs nothing on
  the host. It takes `orig/` from `reference/FF7INSTALL.iso`, downloads a
  pinned and checksummed Wine into `tools/wine`, takes the compiler out of
  `reference/msvc/VCPP-5.00.iso` into `tools/msvc5sp3`, and creates `.venv`
  with capstone, which the diffs need. It can be run again at any time.
- **`python3 tools/grade.py --diffs`** compiles and grades the tree. The
  results go to `build/match/grade.csv` and `build/match/diff/`.
- It needs Python 3 and git, and Rosetta 2 on Apple Silicon, because this Wine
  is an x86-64 program.

The compiler passes of the base 5.0 disc and of Service Pack 3 are the same, so
the base disc is enough to grade. The Service Pack's linker matters only once
the whole image is linked; `setup.sh` stages it from `reference/msvc/sp3/` when
`cabextract` or `7z` is there.

### Reference discs (you supply; not tracked in git)

```
reference/FF7INSTALL.iso              the US install disc for Windows
    MD5  a38f7d7db1579126b6de2a6596a92bbc     509,880,320 bytes
reference/msvc/VCPP-5.00.iso          Visual C++ 5.0
reference/msvc/sp3/                   Visual Studio 97 Service Pack 3
                                      (vssp3_1.exe and vssp3_2.cab to vssp3_9.cab)
```

`setup.sh` takes four programs from the install disc and warns when `ff7.exe`
is not this one:

| Program | MD5 | What |
|---|---|---|
| `orig/ff7.exe` | `e1a6875b37540d616d34f14102d9c2fc` | **version 1.00, the game** |
| `orig/FF7Config.exe` | `aaece5345aa1cf66449e36e0cbc3c480` | the settings program |
| `orig/cdcheck.exe` | `8568e018a88f71b9c650f12e9630f78f` | the disc check |
| `orig/ff7dll.dll` | `ef6a2779991df6aa11f4672e633feab6` | the DirectX setup helper |

Version 1.02, which most mods are made for, is a full recompile with every
address moved, so it is another target and not a better one
([docs/VERSIONS.md](docs/VERSIONS.md)). It serves only to carry over names.
