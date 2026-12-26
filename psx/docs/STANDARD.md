# The PlayStation game: the standard

Target: *Final Fantasy VII* (USA), disc 1, SCUS-94163: the executable and every
program the game loads over it. The rules are those of the PC tree
([docs/STANDARD.md](../../docs/STANDARD.md)); this file says what differs.

| | Exact when |
|---|---|
| **Byte exact** | every word the compiler makes of the routine is the original's, with every relocation resolved (`psx/tools/grade.py`) |
| **ASM: byte exact** | the symbolic assembly puts every program back together with 0 differing bytes (`psx/tools/build.py`) |

- **M1** is the code in routines whose C is byte exact.
- **M2** is the code in M1 routines that are fully named and documented, with
  their assembly in the build.

M1 is stricter here than in the PC tree: there it also counts what was assembly in the
original when a test finds that the new code behaves the same. Here such a routine counts
in neither, as no such test decides anything yet.

Both are bytes of code over all the code bytes of the game: class `game` in
`psx/config/functions.csv`. Sony's library is outside the count. Code nothing
reaches is in it. A routine that several programs hold counts in each of them.
Written is not exact: it is counted apart.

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
source used too. Routines the original wrote in assembly are written as C that does
the same, say so in HOW, and stay inexact.

A certificate is for the source as it stands. The check is never loosened to let a
routine through.
