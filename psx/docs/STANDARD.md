# The PlayStation game: the standard

Target: *Final Fantasy VII* (USA), disc 1, SCUS-94163: the executable and every
program the game loads over it. The rules are those of the PC tree
([docs/STANDARD.md](../../docs/STANDARD.md)); this file says what differs.

| | Exact when |
|---|---|
| **Byte exact** | every word the compiler makes of the routine is the original's, with every relocation resolved (`psx/tools/grade.py`) |
| **Behaviour exact** | for what a person wrote in assembly: thousands of made-up cases give the same memory, result and saved registers from the original and from the C (`psx/tools/behave.py`) |
| **ASM: byte exact** | the symbolic assembly puts every program back together with 0 differing bytes (`psx/tools/build.py`) |

- **M1** is the code in routines whose C is certified: byte exact, or behaviour
  exact where the original is hand-written assembly.
- **M2** is the code in routines that are byte exact, fully named and documented,
  with their assembly in the build.

Both mean what they mean in the PC tree. Behaviour exact is never a way out for
what the compiler made: a routine carries `@behaves` only when its own code shows
that no compiler wrote it, and its header names that. The signs are the
instructions that trap on overflow, values handed over in registers that a call
may destroy, a jump into another routine's middle, and variables that lie in the code.
One routine is counted on weaker grounds: `ModelPartLimitTint` (field, `800B2F40`).
Three of its loops look like the compiler's output edited by hand, which is likely but
not proven. Its header says so. That was decided for this routine alone.

Both are bytes of code over all the code bytes of the game: class `game` in
`psx/config/functions.csv`. Sony's library is outside the count. Code nothing
reaches is in it. A routine that several programs hold counts in each of them.
Written is not certified: it is counted apart.

## Two releases, one source

The Japanese International release (SLPS-01057, disc 1) is made from the same C. `FF7_RELEASE=jp` in front of a tool
makes it work on that one: its originals are in `orig/psx-jp`, its results in `build/psx-jp`, its assembly in `psx/asm-jp`
and its tables in `psx/config/jp`. A change counts as done only when the routine is exact in both.

- `JAPAN` is defined for the Japanese release. What differs stands in `#ifdef JAPAN` or `#ifndef JAPAN`; a number that
  differs is a `#define` with a name.
- The address in a header is the American one. `psx/config/jp/addresses.csv` says where each thing lies in the Japanese
  release. `psx/tools/carry.py` works it out by lining up the code of both; `psx/config/jp/own.d` holds what it cannot see.
- A routine that only one release has carries `@us-routine` or `@jp-routine`, with that release's address. Names that only
  the Japanese release has are in `psx/config/jp/names.d`.
- Where the two were compiled with other options, `psx/config/jp/build.csv` says so.

## Programs and addresses

The executable stays in memory at `80010000`. The others are loaded when a part
of the game starts, many of them to the same place. A routine is therefore known
by its program (its *segment*) and its real address. `psx/tools/rom.py` lists them.
Code of a segment sees itself, then what it is loaded beside, then the executable.

## The header, above every routine

    /*
     * @routine battle 800A31A0 func_800A31A0
     * WHAT IT DOES: Puts a command in the battle's queue.
     * HOW: Takes the next free entry and fills it; the two targets start as none.
     * Entry: unit, command, target group, parameter. Exit: nothing.
     */

If nothing is known to reach it, WHAT IT DOES ends by saying so.

## The C

Readable, typed C89 as a person would have written it. No raw words, no register
variables, and no assembly but the GTE macros of `gte.h`, which the original's
source used too. The one exception is where the original's own code shows that its
source fixed a variable to a register or had an instruction in a macro: a comment
at the place says what shows it. Routines the original wrote in assembly are written as C that does
the same, say so in HOW, and carry `@behaves` in place of `@routine`. They count in M1
when `psx/tools/behave.py` finds no difference. The rebuilt programs take them from the
assembly. One of them, `ProgramStart`, keeps four lines of assembly: C has no word for
setting the stack, the frame and the small data's register.

A certificate is for the source as it stands. The check is never loosened to let a
routine through.
