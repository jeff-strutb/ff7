# The compiler

The game was compiled from C by two releases of GCC, `-O2`, for the R3000, and assembled
by two releases of Sony's ASPSX. `psx/tools/grade.py` runs the right `cc1` for each part.
`psx/tools/aspsx.py` turns its output into what ASPSX makes of it, and `llvm-mc` encodes that one
for one.

- **GCC 2.6.3** made nine tenths of the code: the field, the world map, the magic, the battle's
  pictures, the minigames, the sound driver. A product is one instruction there until late, so `mflo` takes the
  first free register. `psx/tools/build_gcc263.sh` builds it from GNU's source.
- **GCC 2.7.2** made the battle's rules and menu windows, the parts of the kernel for the battle and for the menus' windows, and the menus.
  It is run with `-mel` (without it, small values on the stack lie at the wrong end of their word) and
  `-msoft-float` (without it, registers the machine does not have draw constants out of loops).

`psx/config/build.csv` says which part was built how. Each option shows in the code:

| Option | What the code shows |
|---|---|
| `early` | 2.6.3. A routine that saves only `ra` never has its return's delay slot filled |
| `late` | 2.7.2. It can have an instruction between `lw ra` and `jr ra`, and the frame given back in the slot |
| `old` | the older ASPSX: `T[i].x` is `lui at`, `addiu at`, `addu at,at,i`, load at 0 |
| `new` | the newer ASPSX: `lui at`, `addu at,at,i`, load at the low half |
| `li` | constants from 0 to 32767 are `addiu`, not `ori` |
| `mem addr` | `-fforce-mem -fforce-addr`: a global that is used twice goes through a register. The coaster (`jet`) has both, the chocobo race and the submarine `addr` |
| `unroll` | `-funroll-loops`: the body of a short loop stands several times. Files of the chocobo race |
| `G8` | globals whose size the file knows, 8 bytes or less, are read and written through `$gp`. Their address is never made from it |

`old` goes with `early` and `new` with `late`, with exceptions: the snowboard games and five magic programs are `new early`; the menus, the battle's
menu windows, the kernel's window code, the submarine and four magic programs `old late`. A file that needs something else says so in a line of its own, `/* @build new early */`.

The code itself shows which GCC it was. A product that is shifted at once is `mfhi t0; sra a0,t0,9` in 2.7.2 and `mfhi a0; sra a0,a0,9`
in 2.6.3. In every part that is proven to be 2.7.2 the first form is the rule. One program can hold files of both: the chocobo race has the
field's model routines in it.

ASPSX puts one `nop` behind a division when the next instruction reads its result, and one behind a load.
