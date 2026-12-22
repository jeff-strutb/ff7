# Denominator

What counts as "the game" when this repo reports a percentage, what is left
out, and which file every function belongs to.

| File | What it holds | Rebuilt by |
|---|---|---|
| `config/library.csv` | every library function, with its real symbol | `tools/crtfence.py` |
| `config/tus.csv` | one row for each of the 10,619 functions: class and source file | `tools/tumap.py` |

```sh
.venv/bin/python tools/crtfence.py     # first
.venv/bin/python tools/tumap.py        # reads library.csv
```

Both take `--check`, which rebuilds in memory and fails if the committed file is
stale. Both print the counts; trust those over the ones below.

## What is in the count

The denominator is the code bytes of the rows with class `game` in `tus.csv`.

| Class | Functions | Code bytes |
|---|--:|--:|
| game | 10,273 | 3,748,578 |
| library | 346 | 54,914 |
| total | 10,619 | 3,803,492 |

`.text` is 3,843,584 bytes in the file. The bytes that are in no function are
switch tables, fill between objects, and one block of DirectInput data-format
tables (0x7A38A0-0x7A4948). A function is not finished until its switch tables
match too, but they are not part of these sizes.

Optimised game code is game code. No function is called library for how it was
compiled.

## What is fenced, and why

The C runtime was linked in, not written for the game. It is reproduced by
linking it again, so it is neither a goal nor a credit.

The exe was linked with the **Service Pack 3 `LIBCMT.LIB`** (the multithreaded
runtime). `crtfence.py` unpacks it from `reference/msvc/sp3` with `cabextract`
into `build/sp3lib`. The base 5.0 library in `tools/msvc5sp3/lib` is only a
fallback: against it about 30 functions do not match and fewer names are found.

A library function is accepted when the bytes of its section agree with the exe
everywhere outside relocations, and every relocation points where all the other
matched sections say that symbol lives. Rules, as they appear in the evidence column:

- `match`: enough fixed bytes and only one possible place (317 functions).
- `match-by-reference`: a short section, placed by the symbols it uses or that
  use it (15).
- `neighbour`: fits nothing, but sits between two matched library functions (2,
  11 bytes in all).
- `thunk`: an import stub, `jmp [IAT]` (12).

The library sits in two places: 0x40B3C0-0x414E90, between `sm_movie.cpp` and
`smcdfile.cpp`, and 0x7A3880-0x7AB44F. The code after that is not library: the
last few entries are exception clean-up pieces of six game files, which the
linker gathers at the end of `.text`.

## How a function gets its file

The linker lays each object file out whole, starts it on a 16-byte boundary and
fills the gap with `0xCC`. `/Od` code has no such gaps inside an object, so the
gaps are the object boundaries, and one object is one source file. `.data` and
`.bss` are in the same object order. That finds the objects that happen to end
exactly on a boundary: a file splits where everything the first half uses lies
below everything the second half uses, in both sections. The test fires on 2 of
8,790 places that cannot be boundaries.

The file name comes from the best of these:

| Named by | Files | Functions | Code bytes |
|---|--:|--:|--:|
| a surviving `__FILE__` string in the object | 99 | 2,153 | 682,032 |
| the resource a battle effect loads (`MAGIC/FIRE` gives `battle/magic/fire.cpp`) | 280 | 3,566 | 1,468,563 |
| what is evidently in the object: strings, imports, names from the 1.02 list | 103 | 2,488 | 1,087,753 |
| nothing but its place: `<area>/<area>_NN.cpp` | 160 | 2,051 | 510,065 |

(The clean-up pieces make up the rest.) Only the first row is an original file
name. For the others the extent of the file is well supported and the name is ours.

The evidence column of `tus.csv` starts with the rule for that function:
`path-ref`, `between-path-refs`, `attribution` (an exact 1.02 twin whose module
agrees) or `layout` (its place in the object). Rows that say `area only` are the
weak ones.

To rename a file, edit `NAMES` in `tools/tumap.py` and run it again. Do not edit
the CSV.

## Known limits

- **`battle/battle.cpp`.** The path string `C:\FF7\src\Battle\Battle.cpp` is in
  the object at 0x41B270, not in the one that holds the script interpreter
  0x41FB14. This repo already files the interpreter as `battle/battle.cpp`, so
  the object at 0x41B270 is `battle/battle_loop.cpp`.
- **Missed boundaries.** About one object in sixteen leaves no gap, which is some
  40 here. The data test found 26. A dozen or so files may still be two, most
  likely among those whose functions use few globals of their own.
- **Short sizes.** `config/ghidra_functions.csv` cuts four game functions short:
  0x52C215 and 0x52CF80 (98 bytes each missing), 0x59DAD1 (491) and 0x6B1DE4 (4).
  It also leaves out two functions, 0x52C92C and 0x52D697 (378 bytes each), which lie
  behind the jump tables of the first two.
  `config/tus.csv` has the full sizes.
- **Submarine.** No path string survives from 0x7731E0 to 0x79B210. The area name
  rests on its place, on `main.cpp` calling it as a module, and on every other
  minigame being accounted for.
