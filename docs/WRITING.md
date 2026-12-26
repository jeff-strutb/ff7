# Writing a lot

The game is C++ compiled by Visual C++ 5.0 SP3 with `/Od`. Nothing is optimised:
every statement stands in the code as it was written, in its own order, with its
own widths. So the source can be read off the listing, and a function is written
until it says exactly what the listing does, in the shape a person would have
written it. The standard is [STANDARD.md](STANDARD.md).

## The working rule

**Write the whole lot, then grade it once. Correct all of it together from the
diffs.** Never change one thing, compile, look, and change the next. A diff that
shows a habit (a compare turned round, a promoted `short`) is corrected in every
function that has it, at one go. Where another page describes work on one
function in a loop, this rule takes its place.

## What to do

1. Read the whole lot: the listing, the callees, the data. See what the part of
   the game is, which functions are one shape repeated, and which records they
   share. Settle those once.
2. Read [IDIOMS-OD.md](IDIOMS-OD.md) from start to end. It is short, every line
   in it was proven against the original, and it is not repeated here.
3. Write every function of the lot in address order, in the files
   `config/tus.csv` gives. No function is left out, whatever its size.
4. `python3 tools/grade.py --check FILE...`: compile errors, tags without a
   function, functions without a tag. Correct all of them.
5. `python3 tools/grade.py --diffs FILE...`, once. Read every diff of the lot in
   `build/match/diff/`, correct them all, and grade the lot again. What is exact
   gets `@implements`, the rest keeps `@draft`. What was assembly in the original
   gets a test in `tools/behave/tests.h`, and `@behaves` when `tools/behave.py`
   finds no difference.
6. Write `config/names.d/<lot>.csv`: the names you can prove.

A finding about the compiler that is not in IDIOMS-OD.md goes in your report,
with the function that shows it.

## The header, above every function

    /* WHAT IT DOES: its purpose in the game's terms, one or two lines.
     * HOW: how it does it: the steps that matter, tables, tricks, bugs.
     * Entry: the parameters. Exit: the result, and globals it sets that others read. */
    /* @implements 0x0041FB14 ff7 func_0041FB14 */

If nothing is known to reach it, WHAT IT DOES ends by saying so. If you cannot
tell what it is for, say what it does; never give a guess as a fact. For a small
function two short lines are enough.

## Tokens and names

- `func_XXXXXXXX` and `D_XXXXXXXX` (eight capital hex digits) are tokens. Use them in
  the code as they are; a tool renames all of them at once. Never invent another
  name for one in the code. A function or global that has a name in
  `config/names.csv` or in its tag already may be written by that name.
- A field of a shared record is a token too: a prefix that belongs to that record
  and the offset, with the offset beside it: `/* 0x34 */ u8 bu34;`. The prefix is
  what lets the tool tell it from another record's field at the same offset.
  `BattleUnit.f34` in the CSV works for a field without one, as long as no other
  record has a field of that name.
- Everything that is yours alone gets a real name at once: parameters, constants,
  macros, enums, the fields of records you declare. A field whose meaning you
  cannot tell is `unk34`, with its offset.
- **Locals get a real name at once too, and it has to be the right one.** The name
  decides the stack slot (below). Nothing renames a local later.
- `config/names.d/<lot>.csv`, first line `token,name,meaning`: one row for every
  function of the lot, and for every global and field whose meaning the code
  shows. Functions say what they do, verb first (`RunActorScript`), and records
  what they are (`EffectTask`); globals, fields, parameters and locals start in
  lower case (`battleTimer`). `meaning`
  is a few words, in quotes when it holds a comma. A name that only restates an
  address, an offset or a number (`Func12`, `field_2C`, `State7`) is not a name:
  leave the row out. Never use a name twice; for many siblings say what tells
  them apart.

## The source

- `#include "game.h"`, which brings the shared records, globals and prototypes of
  `include/`, then the file's own records, `extern` data and prototypes. The shared headers have one owner: if a
  shared type is wrong for your code, say so in your report and cast there.
- Records are packed: `#pragma pack(push, 1)` around them, `pop` after.
- A prototype's types are visible in the code of every caller, because arguments
  are pushed as wide as the parameter is. The caller and the callee must be
  compiled with the same ones. Look for the prototype in `include/` before writing
  your own.
- Strings and `float` constants are written in place, as literals. `1.0f` and `1.0`
  are different data and different instructions.
- A global is `extern`, with `D_XXXXXXXX` as its name or its address in a comment
  behind the declaration: `extern int g_x; /* 0xbe3a68 */`, one to a line.
- Library functions are called by the name in `config/library.csv`.
- An import is declared as the Windows headers do: `extern "C"
  __declspec(dllimport) int __stdcall SetRect(...)`. The headers themselves can be
  included too.
- The path and line that the memory routines take are plain arguments: write the
  original's string and number, not `__FILE__` and `__LINE__`.
- A file compiled with other flags has them on a line of its own:
  `/* @flags /O2 */`. They take the place of `/Od`.
- One simple statement to a line. No `goto` where a loop or `if` says it.

## Where to look when writing

| Question | Where it is answered |
|---|---|
| which local lies at which `[ebp-N]` | IDIOMS-OD.md, "Frame layout"; `python3 tools/c1hash.py name...` gives a name's bucket |
| the sense of an `if`, loops, `switch` | "Control flow" |
| `s8`, `u8`, `s16`, `u16` or `int` | "Data widths and signedness" |
| `x = x - 1` or `x -= 1`, `x = x \| c` or `x \|= c` | "Statements" |
| argument widths, results, side effects in arguments | "Statements" |
| the order of the cases | "Process": the jump table's targets, sorted by address |

Naming the locals, in short: list the slots from `ebp` down, choose for each a
name that says what it holds, look up the buckets, and swap in synonyms until the
buckets do not decrease. Two names in one bucket are declared the other way
round. Every slot needs its local, also one that is never read. Slots behind the
last named local are the compiler's own.

## Reading a diff

`tools/grade.py --diff 0xVA` and the files in `build/match/diff/` show the original
on the left and yours on the right, lined up. Runs that agree are one line.

- **`locals in another place`** at the top pairs the slots: the names are in the
  wrong order for the frame, and nothing else is wrong there. Correct it first.
- **`~`** is the same kind of instruction with another operand: a wrong field, global,
  constant, width, or a string that differs.
- **`-` and `+`** are instructions only one side has: another form of the statement.
  Look at the statement as a whole, not at the instruction.
- A relocation is right only when it leads to the original's address. An offset
  in a record shows up here as another global, a few bytes off.

`grade.csv` gives the first difference of each function and what it is. The bytes
counted as different are by position: one instruction too many moves all that
follow, so a large number may be a small mistake.

## Plain text

Short sentences, plain words, no em dashes. Nothing in any file says who or what
wrote it.
