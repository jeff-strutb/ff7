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

`native/` is the whole game as a native program for Mac, Windows, Linux, Steam
Deck, iPhone, iPad and Android: the decompiled code, compiled for each of them,
with nothing emulated, and with the PlayStation's music, sound and films
([how it works](native/PORT.md)).

- **60 steps a second in every part of the game,** drawn at the display's own
  rate, and pictures as sharp as the window is large.
- **Wide screens filled,** and **nothing pops in:** the world map's land shows up
  to the horizon.
- **The PlayStation's music, sound effects and films,** played by the game itself
  from what is on the discs. A trained neural network draws the films with new
  detail as they play, or they are shown as they were.
- **Backdrops drawn anew** in the same way, in every town and dungeon, or as they
  were.
- **Uncensored,** with what the PC release had lost back in place, and
  [the original's bugs fixed](native/ORIGINAL_BUGS.md).
- **English and Japanese in one game,** changed in the pause menu at any time.
- **A pause menu** with a quick save that can be made anywhere, and with every key
  and button to be changed. **Touch controls** on phones and tablets.

### Playing it

The [Releases page](https://github.com/jeff-strutb/ff7/releases) has the finished
game for the Mac, Windows, Linux (x86-64 and ARM), Android (ARM and x86-64) and
the iPhone and iPad. None of the downloads holds data of the game. On its first
launch it asks for images of your own discs, checks them by their MD5s and makes
its data from them, once. After that it needs none of them.

| Your disc, as an image | | MD5 |
|---|---|---|
| PC (1998), install disc, `.iso` | needed | `a38f7d7db1579126b6de2a6596a92bbc` |
| PlayStation (USA) Disc 1, `.bin` | needed | `cce4e76d020b47847fe8e2f81ff613db` |
| PlayStation (USA) Disc 2, `.bin` | needed | `ccf63cd314d3e79878323199eb09d7dd` |
| PlayStation (USA) Disc 3, `.bin` | needed | `eac916b42d5c24f951c8dec2f13a63de` |
| PlayStation, International (Japan) Disc 1, `.bin` | adds Japanese | `d87de4eaed7710a10774854e34c2e277` |

Where the saves are, what each system needs and how the downloads are built:
[release/README.md](release/README.md).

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
