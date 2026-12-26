# The lifter

`psx/tools/lift/lift.py` turns a routine's code into C that compiles. It gives a writer a complete draft to correct, not a finished routine.

    python3 psx/tools/lift/lift.py SEGMENT VA... > file.c      these routines
    python3 psx/tools/lift/lift.py SEGMENT all > file.c        every routine of a program
    python3 psx/tools/lift/lift.py --lot LOT > file.c          a lot of one program
    python3 psx/tools/lift/lift.py --lot LOT --out DIR         one file for each program of the lot

Grade the file as usual with `python3 psx/tools/grade.py file.c`. Routines that a tool copies from another place are left out of a lot. `--all` keeps them.

## What a draft is

- One block per routine with its `@routine` header. `WHAT IT DOES` is still to be written.
- Names say nothing: `t1` is a number, `p1` a pointer, `i` a counter, `sp10` an object in the frame at 0x10, `unk1C` the field at 0x1C.
- Records are drawn from every use in the whole program, so give the same routines the same record names if you merge files. `Rec12` in one file is not `Rec12` in another.
- A name that is known stands as a comment beside the declaration of its token: `extern s16 D_8015169C; /* current_effect_task: ... */`. It comes from `psx/config/names.csv` and `psx/config/names.d`: the same program first, then `main`, then `battle` where battle is loaded too. `(PC)` means that the name is that of the PC routine paired with this one. The header has the PC routine as well. The code itself keeps the tokens.
- Prototypes with empty brackets are on purpose where a caller passes a value that a full prototype would convert.

## Markers

`/* LIFT: ... */` stands where the code was not understood. The text in front of it is a stand-in, often `0`. Every one needs a person. Most are in routines written in assembly by hand (custom registers, jumps through `at`) and in code that uses a carry.

`grep -c LIFT: file.c` counts them.

## What to correct first

1. Any `goto` and the arms of an `if`. A `goto` into another arm is often a `switch` that was not recognized: several tests of one value against numbers, split by `<`.
2. A pointer that steps through a loop beside a counter, where the draft did not make `table[i]` of it.
3. `*(s32 *)((u8 *)D_... + n)`: the record of that table is not understood. Give it one.
4. Stores of runs such as `p->x += a`, and the order of statements and declarations.
5. The place of a number that two statements share.

## Is the meaning right?

`same.py` runs the original and the compiled C from the same made-up registers and memory. It compares the calls with their arguments, what is stored outside the frame, and the result.

    python3 psx/tools/lift/same.py --file FILE.c...            written files as they stand, 40 states a routine
    python3 psx/tools/lift/same.py [--seeds N] SEGMENT...      the drafts of whole programs, 12 states a routine

`--file` is for the routines that `grade.py` does not call exact. It writes `build/psx/same.csv` (`segment,address,file,result`) and renews only the lines of the files given. Routines that jump through a table are run too. The results:

- `exact`: `grade.py` says so. Not run.
- `agrees`: no difference in any state. The share of the code that ran stands beside it. This is evidence, not proof. A low share says little.
- `agrees: as written; the optimised code reorders accesses that overlap`: the C is right, two made-up pointers met.
- `differs`: the first difference, ours before the original's. Look at it.
- `not run`: the reason stands beside it. Mostly the original uses a register that it never set.

In a trial, 148 of 190 faults planted in the original's code were reported. So an error can pass.

A `differs` is no error of the C in these cases:

- The original was written by hand and uses the GTE in another way. The GTE is not worked out: a command mixes all its registers into made-up results.
- The original was written by hand and jumps into another routine, or takes values in registers of its own.
- The original has the called routine built in, and the C calls it.

`grade.py --local FILE.c` shows which words differ. One wrong offset or address there and `differs` here is a real error.

## How good it is

`python3 psx/tools/lift/measure.py` grades drafts of a fixed sample: 43 routines from each area, all sizes. It sorts what is not exact into classes: registers only, order only, few (up to 6 instructions), many. Results are in `build/psx/scratch/lift/sample`.

Last sample (301 routines): all compile, 42.5% of the routines and 11.5% of the bytes are exact, 34 markers.

Last run of `same.py` over all programs: 4330 agree, 3536 exact, 122 marked, 19 not run, none differ.

The rule for work on the lifter: correct a class, never one routine by its address. After a change, `same.py` without arguments must show no `differs`.

## What it can not do

- Large routines. Exact drafts are mostly small.
- Code written by hand: registers of its own, jumps through `at`, a carry. These get a marker.
- Parameter lists that a pointer walks over (`...`). Marker.
- Records of a table that is used only through sums of its address, and unions.
- Loops with two ways out into different places, and arms the compiler merged: `goto` is left.
- Register choice, and the order of two loads or two numbers in one statement.
- Names and comments beyond those already known.

## Another release of the game

Nothing here is bound to an address of one release. It takes the programs from `rom.py`, the routines from `codemap.py`, the start of the small data from `GP` in `grade.py`, the options from `psx/config/build.csv` and the names from `psx/config`. With those right for the new release, run `same.py` and `measure.py` first.

## The modules

- `front.py`: instructions to blocks. Undoes delay slots, finds divisions, unaligned words, copies of records, the frame.
- `facts.py`: arguments and results of every routine, from the routine and its callers.
- `dag.py`: values, and the sums the compiler rewrote (products, divisions by a constant, narrow types, stepped pointers).
- `model.py`: which values are variables, what is written in place, and the order of statements.
- `flow.py`: `if`, loops, `switch` from tables and from trees of tests, and `goto` where nothing else fits.
- `gte.py`: finds the macros of `gte.h`.
- `emit.py`: types, records, tables, the macros for GPU packets, and the text.
- `known.py`: names that are known already.
- `same.py`, `measure.py`: the checks.
