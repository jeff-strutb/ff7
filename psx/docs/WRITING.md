# Writing a lot

The game is C compiled by GCC 2.7.2 or a near relative with `-O2` ([COMPILER.md](COMPILER.md)). The right C
gives back the original's words. Plain C that says the same thing in the same order mostly comes out exact at once.
A function is written until its source says exactly what the listing does, in the shape a person would have
written it. The standard is [STANDARD.md](STANDARD.md).

## The working rule

**Write the whole lot, then grade it once. Correct all of it together from the diffs, and grade it a second
time.** Never change one thing, compile, look, and change the next.

## What to do

1. Read the lot, `build/psx/lots/<lot>.txt`. See what the part of the game is, which routines are one shape
   repeated, and which records they share. Settle those once.
2. A routine with a line `PC:` has a counterpart in the PC tree at the root (`src/`). Read it there: it has the same
   logic, the same records and often the same argument types. Its addresses and its compiler are others.
3. Write every routine of the lot in address order, in files under `psx/src/<area>/`. None is left out, whatever its
   size. Routines the listing says are copied by a tool are left out.
4. `python3 psx/tools/grade.py --check FILE...` once everything is written. Correct what it says.
5. `python3 psx/tools/grade.py --local --diff build/psx/scratch/<lot>/d FILE...`, once, for the whole lot. Read all the
   diffs, find the reason of each difference, correct all of them in one go, and run it again. At most four
   such rounds; each must correct everything the last one showed.
6. `python3 psx/tools/grade.py FILE...` puts the result in the tree's grade.
7. Write `psx/config/names.d/<lot>.csv`: `segment,token,name,meaning`.

A file belongs to one segment, holds one subject and is named for it (`command_queue.c`), never an address or a
number. In a segment with several lots, keep to your address range. Areas: `main` (kernel, menus' own library, sound,
disc), `battle`, `field`, `world`, `menu`, `mini`, `magic`. In `psx/src/magic` there is one file or more for each program,
in a directory named for it.

## The header, above every routine

    /*
     * @routine battle 800A31A0 func_800A31A0
     * WHAT IT DOES: its purpose in the game's terms, one or two lines.
     * HOW: how it does it: the steps that matter, tables, tricks, bugs.
     * Entry: the parameters. Exit: the result, and globals it sets that others read.
     */

Two short lines are enough for a small routine. Never give a guess as a fact.

## Tokens and names

- `func_XXXXXXXX` and `D_XXXXXXXX` are tokens. Use them in the code as the listing does; a tool renames all at once.
- Everything that is yours alone gets a real name at once: parameters, locals, constants, fields of your records. A
  field whose meaning you cannot tell is `unkXX` with its offset.
- In the names file, functions are CamelCase and start with their subject; globals are lower case with underscores.
  A name that only restates an address, an offset or a number is not a name: leave the row out. Never use one twice.

## The C

- `#include "ff7.h"`, and `"gte.h"` where the listing has `cop2`, `lwc2` or `ctc2`. Then the file's records, `extern` data
  and prototypes. Declare what you use in your own file: the shared headers have one owner. A header for your lot alone may
  stand beside your files.
- The two nops in front of `cop2` belong to the macro. A command `gte.h` lacks: define it in your file the same way.
- In a listing `lw t4,0x1F800004(v1)` gives the whole address; `v1` holds its upper part. `$gp:D_X` is a global of the kernel's
  small data, declared as usual.
- C89. No `static`. A global is `extern`, one to a line. Strings and `switch` tables are written in place.
- A global read again with nothing in between, or read and not used, is `volatile` in the source.
- A table's address in a register, used again later: an array, `T[0]`, where a plain global would be loaded by its own address.
- Fixed memory such as the fast RAM at 1F800000: `#define` a typed pointer, `((Work *)0x1F800000)`.

What follows was learned on two other games built with this compiler. Each line: what the original has, and what the
source says.

- `if (c) return A; ... return B;` can come out with its two ends swapped. The mirrored form, `if (!c) { ...; return B; } return A;`, then gives the original's layout.
- A frame that is 4 or 8 bytes too small, with everything else right, usually means tables of small rows read as `*&T[i].x` or `*&T[i][0]`: each such load leaves 4 empty bytes, above the locals, and the address gets a register of its own. Try that before an unused local.
- `w ? -A : A` becomes `slt`, `and`, `or` only when it goes through a local first.
- Equal addresses given to one call (a file's end and start, an overlay's start as code and as data) need two spellings, or the compiler loads the address once.
- `x << 2` and `x * 4` differ when the result goes into an `s16`: the shift is worked out again each time, the product is shared with a comparison before it. A second `sll` of the same value in the original, and 4 bytes more frame for each, mean `<< 2`.
- A short `return NULL` that stands in the middle of the original, with ours at the very end and one word longer, wants the last test mirrored: `if (fits) { ...; return new; } return NULL;`.
- Other registers for the parameter and the first locals usually mean another order of the first assignments, not of the declarations.
- A global index loaded again between storing the two halves of a small row: the table is a one-dimensional `s16` array, `T[i * 2]` and `T[i * 2 + 1]`, not rows with `.x` and `.z`.
- A table's address in a saved register, used at `0` and later at the size of an entry, with the fields between loaded by their own addresses: one pointer stepped with `file++`.
- A sum shifted and added to a field with only `v0`, `v1` and `a0` changed over: put the sum into a local first, the same local for x and for z.
- Two saved registers changed over through a whole function: a near tie. Changing over two neighbouring assignments can settle it.
- `addu a0,v0,zero` before a comparison with a constant limit: the limit is written as `if (n >= MOST) { count = MOST; } else { count = n; }`, not as an assignment and then a test.
- A value worked out in `v1` that ours works out in `a2`, the register it is passed in: its local is an `s32`, not an `s16`.
- A load that comes too early in a `switch`: two cases share a local. Give each its own. The other way round, a count in the "wrong" register can be the loop's counter used again.
- `beq` to the good arm and then `j` to a failure shared with others: the source tests for the failure first.
- A loop that keeps both a pointer and a counter, with the limit in a register: `sum += *bytes++` and the limit in a local.
- Sums for x, y and z whose loads come in another order: the source sets them in that order, often x, z and then the height.
- A block that stands once, is reached from several branches and still uses values worked out before them: the source has a copy in each branch and the compiler merged them. A flag worked out first (`d ? p : q`) loses those values.
- A loop's counter in a saved register where ours has it on the stack: `while (i < N)` with `i++; continue;` in each branch, not a `for`.
- A parameter saved to the stack a few words early, or a constant built in a late register at the end: a local was set to the "nothing found" value before the loop and returned after it.
- A search loop: `if (found) break; if (++i == count) return 0;` with `return i` after it. Two stack slots changed over: two locals declared in the other order.
- No `sll`/`sra` at the return of a masked `s16`: the call's result goes into the variable first, `turn = f(); turn -= way; turn &= MASK;`.
- A copy the original keeps (`lhu v0; sh v0; move s0,v0`) and ours merges: the local is used in another block or `case` too.
- `move s1,v0; addiu s0,s1,N` where the original works in place after a call: the prototype must return `s16`.
- A constant drawn into a neighbouring sum or a loop's pointer: put the first part in a local, `x = a - 128; p->x = x + left;`.
- `li` in the delay slot of a `beq` to the join: `if (c) { f = A; } else { f = B; }`, not `f = B` before the `if`.
- `move v1,a0` in a branch's delay slot after two loads from tables: load into a second local and assign it in the arm.
- A load or a constant repeated in both arms before they join, or float constants the original keeps in `f20` to `f30` and ours loads again: calls the arms share are written out in both, and the compiler merges the ends.
- `lbu` of the same letter twice, at the loop's top and after: `for (i = 0; text[i] != 0; i++) switch (text[i])`, not a pointer.
- Two saved registers changed over through a whole function: also one local that should be two, set twice for two purposes.
- `blez v0` where ours has `slt` against a register that holds 0, and a frame 8 bytes too small: the local is an `s16`.
- Two values changed over in the argument registers and a frame that seems to need an unused local: a sum that partly cancels, such as `(far - near) - (nearest - near)`.
- A parameter from the stack in too late a saved register, with `sll`/`sra` 24 or 16 only where it is used: it is an `s8` or `s16`, and so in the callers' prototypes.
- A result built in `v1` and then moved to `v0`, one word too long: separate returns and no result local, the failure tested first.
- `addu a1,a0,a1` where ours has `a1,a1,a0`: step the pointer first and read at an offset, `start = file + i; start[2]`; for a table of pointers `looks = T[i]; f(looks[j])`.
- `addu a0` before instead of after the working out of a later argument: that local is an `s16` or `u16`.
- Two locals changed over, one of them set in both arms of `if (a && b) ... else`: nest the ifs and repeat the `else` arm.
- `mult` by a constant that ours turns into shifts: the constant in a local of its own.
- `x / 2` and `x / 4` of one value: a local for the value, not used again for a quotient.
- Texture rectangles with a shift one step early: `s += ...; t += ...;` before the macro.
- A loop's counter kept beside an offset, over two tables that lie back to back: it is one table, `T[i + 9]`.
- `addu a0,idx,p; addiu a0,N`: the field lies inside the array's element, which starts before it.
- `andi` after the loads: the routine called returns a `u8`, its result is kept in a local first, and the mask stands in the sum.
- `srl` by 12 on the letter as loaded, where ours shifts its `andi 0xFFFF` copy: `(letter & 0xF000) >> 12`.
- `andi x,0xFF; sll 4; andi 0xF0`: the product goes through a `u8` local.
- An extra `andi 0xFFFF` on a step added to a position: the position is an `s16`.
- A constant added last where the original adds it to its variable first: `column + (s16)(x - 160)`.
- Copies of parameters in another order: a local for each, set before the first load.
- `lh` then `subu` where ours has `lhu`: `x = v * -1`, not `-v`.
- A byte of a text read again before it is stored: indexed, `text[i]`, not `*text++`.
- `bltz` straight to the store of a clamp: `switch` on the field itself, not on a copy of it.
- `move v1,s7` where ours has `andi 0xFF`: the flag is an `s8`.
- An `addu sN,v0,zero` that ours lacks, loading straight into `sN`: the local is used in several `case` arms and set from the stored field in each.
- A constant local built before the first parameter is saved: the parameter is a `void *`, copied to a typed local.
- A pointer and a loop's constant changed over: two `case` labels that share a body in ours were written out twice.
- The address of a call's argument worked out after the last store, where ours has it before: a macro in `do { } while (0)` stands there.
- `addiu v0,a3,N` where ours changes `a3` itself: a second local for the sum.
- A loop's step copied by a plain `addu` with no `sll`/`sra`: it is an `s16`.
- `sll 8` placed late: `* 0x100`, not `<< 8`.
- Float registers wrong all through a function that gathers its result in a local: a `return` in each arm and no local.
- Two constants added one after the other: one of them is a local set once before the loop.
- `sll 16` worked out afresh in an inner loop where ours moves it out: its operand is an `s32` local set in that loop and used outside it too.
- A counter set up after the constants a loop keeps: it is a sum such as `top + i`, used twice, not a variable with `++`.
- A plain copy before a call stays as a move: put it after the call. `-da` writes a `.loop` file that says what was moved, combined or refused.
- A parameter from the stack in too late a register and all else equal: it is a `u16`, `s16` or `s8`, even where the original loads it with `lw`. The life of an `s32` or a pointer from the stack counts double, so it gets its register later.
- Two values converted or loaded in the wrong order before a call: give the first a local of its own that is set once. A local set several times drifts upwards.
- A few loads in another order with two registers changed over: move the whole group of statements, not single lines.
- A global pointer loaded before a value where ours loads it after: read the pointer into a local first.
- `addiu a0,sp,N` in the slot of a text loop's first `beq`: a pointer beside the count, `for (p = text; *p != 0; p++) { n++; }`.
- `la` between `slti` and `beq`, or a result that stays in `v0` over a join: the call, or the test and its `return`, stand in both arms.
- `li v0,1` before the last stores: the routine called before them returns `s32` in that file.
- Stores to globals before loads from a record, where ours has them after: the globals are one record, a `Vec3i`, not three words.
- `li -1` as a loop's limit and an empty 8 bytes of frame: `while (--n != -1)`.
- After a call, the move of its result and the next argument's move changed over, and a variable of its own for the result swaps two saved registers: a local set once for the first use, then copied into a variable that is used elsewhere too.
- `lui at; addu at; lw %lo(T)(at)` inside a loop where ours moves the table's address out: the table is an array of records with a field, `T[i].run(...)`, not of plain pointers.

## Learned in this game

- Repeat an expression that is used twice, `MOTIONS(m)[pose].frames`. A pointer variable for it changes the registers.
- Give each use its own variable. One pointer used again for a second list or polygon moves registers. So does one local for two products.
- `x = c ? a : b`, also nested, is not the same as an if and else with two stores. A shift by a choice is `v << (c ? 4 : 0)`.
- `v = c ? a : b` loads `b` first. The original's first load shows which way round the test stands.
- `++p->n >= k` and `(t += d) / r` in one expression differ from two statements. `a - 44 - b` is not `a - (b + 44)`.
- `a = b = c = 0` stores c first.
- Parameters are `s32` unless the listing cuts them to 16 bits at the start.
- Write `case` bodies in the listing's order, not by number.
- Several products before the first store: every part is a local of its own, worked out in the order of the `mult`s.
- A frame that is 8 or 16 bytes too large with everything else right: a local record nobody uses.
- A read-only table is `extern const`. Its loads can then move past stores, as in the original.
- A flag polled in a loop is `volatile`.
- A plain global has its own address each time. A record's member or an array's element used twice goes through a register. An array inside a big
  record that is addressed on its own is an `extern` array of its own.
- `entries[i].x` through a base pointer, not a walking pointer. When a pointer must walk: `for (...; i++, p++)`.
- `a[i].x` and a kept `&a[i]` give base + index; `(a + i)->x` gives index + base.
- `(x & MASK) >> n`, not `x >> n & m`. `(expr & 0xFF) < 128` gives `slti`; a `(u8)` cast gives `sltiu`.
- `x = 0; if (c) x = n;` gives the mask without a branch; `cond ? value : 0` gives one shared store.
- The order of the operands of `<` and `>` sets the order of the loads.
- When the original changes an argument's register, change the parameter itself and copy it to a typed local.
- A pointer to the fast RAM declared inside the loop gives stores by absolute address.
- A loop's limit that is loaded once is a local. Locals of an inner block get registers of their own.
- Drawing records are filled through macros, `#define SET_RGB(p, r, g, b) (p)->r0 = (r), ...`, called with `&T[i].half[j]`; so are sizes, vectors
  and corners. Direct members give other addresses and a smaller frame.
- `x++;` on a volatile reads it once more; `x += 1` does not. Loads that stay behind volatile stores: the array is volatile too.
- `la rX; op 0(rX)` and then direct accesses: `*(volatile T *)&BYTES[offset]`.
- Exits of a loop in reverse order that all jump to one end: the source repeats that end in each exit.
- A shift's result placed before an `la`: a `u8` local of the inner block.
- `cc1 -dL` prints why a constant was or was not kept in a register over a loop: `life`, `savings`, `not desirable`. Separate `if (x) break;` lines
  make a life longer; variables of their own instead of members make it shorter.
- `x << 5` stored to 16 bits, or `<< 3` to 8, loads `lhu` or `lbu`; `x * 32` loads `lw`.
- `r = g = b = field += 8` keeps the value in its register; a statement of its own loads it again.
- `100 < ABS(a) + ABS(b)` gives each arm its own compare; with the constant last they share one.
- Macros for the geometry processor: each instruction and each `nop` is an `asm` statement of its own, and every clobber list has `$12` to `$15`
  and `memory`.
- A packet's colour is `*(u32 *)&p->r0 = c`; its tag is a plain field. The address loads of `AddPrim` then stay behind them.
- `li v0,-1` is missing from the last branch's delay slot: the routine returns `s32` but gives no value there.
- `rand() % n - k + y` gives the remainder plus `(y - k)`.
- `rec.x = a ? 24 : b ? 20 : 16` stores in each arm, with the address loaded once before the test. When the arms read memory it stores once after
  they meet; one store in each arm then needs `if` and `else`.
- `q + (T[i] - 1)` becomes `(q - 1) + T[i]`. For the first form write `q - 1 + T[i]`.
- A `volatile` array stored at `[0]` keeps `la` and `sw 0(reg)`.
- A geometry macro's `move $12` as an `asm` of its own can settle which of two saved registers wins.
- `if (f & 4 && f & 8)` becomes one test of both bits; nested `if`s keep two.
- `x + 1 + y` is regrouped. For `(x + 1) + y` put `x + 1` into a local.
- Two saved registers changed over: use the same local in both arms, which raises its count of uses.
- Not every table that is only read is `const`: one that lies in the data, not in `.rdata`, is not. Declared `const`, its load moves past a store.
- A `nop` in a branch's slot where ours puts a load of `v0`: the routine is declared to return a value and returns none.
- `lhu; sll; sra` where ours has `lh`: another statement uses the value first.
- `(x >> 8) + (left + 160)` adds 160 to `x` first. `x * 128 >> 9` is not `x >> 2`.
- `script + place + n` loads the index first; `script[place + n]` or a record's array loads the base first.
- `andi 0x1F` and then `andi 0xFF`: a `u8` masked into an `s16` local. A `u8` local gives one `andi`.
- A clearing loop that stores at `4(v0)` and not `0(v0)`: the record is reached through a local pointer.
- `do { ...; if ((T = x) != 0) break; } while (c)` comes out with the start of its body copied above the loop.
- `x * 2` in a larger expression can leave one more copy of a register; `x << 1` does not. A global multiplied and passed as `s16` is taken from
  its register with `*`, but loaded again with `<<`.
- `r = f(); n = MAX; if (!r) { for (n = 0; ...) }` gives the loop its normal test at the bottom; `else n = MAX` leaves a jump there.
- A script's 16-bit number: `(u16)(((p[n + 1] << 8) & 0xFF00) | p[n])`. The mask becomes a shared -256, and each use can leave 8 empty bytes in
  the frame. So can `if (i < count)` with `i` known to be 0.
- `a[i].b[j].x` adds the part of `j` first; `&a[i].b[j]` adds the part of `i` first.
- A loop's pointer that is stepped in both arms of an `if` stays a pointer of its own.
- Of two stores in a row to one place the first vanishes: `x |= A; x &= ~B;`.
- `a + b` with `a` from memory and `b` in a register comes out with `b` first; a local for `a` turns it.
- 2.6.3: in `x[i].a = x[i].b = 0`, `b` goes through a pointer and `a` by its own address.
- Pairs passed as `T[n * 2], T[n * 2 + 1]` give index + base, then base + index. A record gives two absolute loads.
- `x + 256` can come out as `ori` behind `sll` and `sra`; `x | 256` drops the shifts.
- `and v0,v0,a1` for `(a ^ b) & a`: the xor sits in a `u16` local.
- A caller that does not cut its `s16` arguments saw an old-style declaration.
- An address moved out of a loop: both arms repeat the calls that use it.
- Fast RAM as `*(s16 *)0x1F8003F6`, not as a record's member, lets loads move past the stores. A clock read twice, with `la` and two loads, is
  `volatile`.
- `count * 8 + n * 64` adds `n * 64` first. A value in a late register in two blocks is one local of the whole function.
- Empty bytes in the frame can be spill places that the right code leaves by itself. Unused locals only add to them.
- `x <= MAX ? x : MAX` stored into a record stores twice. When the original stores once after the join, the value's type is not the field's: a `long`
  local for an `int` field, or the reverse.
- `(x << 12) / 4` keeps the division; `x * 0x1000 / 4` becomes `<< 10`.
- A record in fast RAM: its stores plain, most of its reads `volatile`. A plain store can go into a jump's delay slot and lets loads pass it.
- `slti x,0; sll 3`: `h = x & 0x80000000 ? 8 : 0` through a local. `x < 0` gives a branch, or `sra` and `andi`.
- `x--` on a `u16` gives `li 65535; addu`, and stores through an address register that can leave the loop.
- `sh v0; sll v0,16; sra` behind a call: an `s32` local inside that `case`. One of the whole function adds a move.
- An array's address made with `la` and added after the index: the member does not lie at offset 0 of its record.
- Long rows of constant stores follow the source record by record. The first address that repeats makes the later ones relative to a register.
- `(f() << 4) + 1` stored to a byte, with `f` returning `u8`, has no `andi`; `* 16` has one.
- One expression in two arms: its number, pointer and table are locals of the whole function that both arms use.
- `T[i] = p->x = f()` keeps the index; two statements load it again.
- A `switch` on an `s16` whose lowest case is not 0 gives `lhu, addiu, sll, sra`; no cast is needed.
- `x - 2 + w` gives `x + (w - 2)`, with `w` loaded first.
- `i * 12 + 98 + x * 3` joins the constant to `x * 3`; `i * 12 + (x * 3 + 98)` joins it to `i * 12`, so the loop's pointer starts at 98.
- `T[n++] = v` keeps a walking pointer; `T[n] = v; n++;` forms the address each time. `T[row + col * 4]` loads `row` first.
- `f & A || f & B` tests `A | B` once, but the next test loads `f` again.
- A copy set before a run of calls gets a saved register, though its code stands after them.
- `1 << c` with `c` a byte: copy it to an `s16` local first.
- `(a + b) << 2` stored to an `s16` loads with `lhu`; `* 4` loads with `lh`.
- `T[i].array->field` keeps the array's address in a register; `T[i].array[0].field` does not.
- `A + (B + C)` with `C` constant comes out as `(A + C) + B`, `A + C + B` as `A + (B + C)`; `A + B + C` stays.
- `x + (c ? 875 : -875)` loads `x` once, before the branch.
- Loads do not move above a store to a plain global, but stay behind it when it is a record's member.
- **An empty delay slot.** Nothing moves into a slot past a `volatile` read. A `nop` where the next instruction could have moved in, behind a
  global's load: that global is `volatile`. The pause flag `D_80062D98` is one. A `nop` behind a `j` in front of a join, with a constant in the
  earlier branch's slot: that assignment stands behind the join.
- `D & 1 << i` gives `srav; andi 1`, on a `u32` D `li 1; sllv; and`; `1 << i & D` gives `li 1; sllv; and`.
- When a table's address is loaded before the index is shifted, behind a call: the result goes into an `s32` local, then a pointer into the table.
- Two arms that make the same call share its end, and only the argument that differs stays. An empty choice still changes registers.
- `part = x; return part` keeps `part` in its register where `return x` uses the copy.
- `a + 350 + rand() % n` adds the constant to the remainder; `a + (rand() % n + 350)` adds it to `a`.
- A cast pointer to an array of actors keeps its base in a register; a real `extern` array does not.
- `((s32 (*)[32])CONST)[row][col]` keeps the base in a register of its own; a flat index does not.
- Code that repeats in many places can be a routine the original put in line: `extern __inline__`, or `__inline__` if it is also called. Numbers
  written in its body leave a loop from behind a test; constants passed as `s32` parameters do not.
- Stores in `if` and `else` stay beside their value; with `?:` they drift.
- In an `s16` sum `x << 1` uses the raw register; `x * 2` adds `sll` and `sra`.
- A search loop that keeps its test at the top: `while (1)` with the test and a `break` first.
- An index worked out again behind an `if`: the source had a second arm there that is merged now.
- Two programs that are entered at one address need symbols of their own (`func_801B0040_bahamut`), or calls to them merge.
- `number % 10 << 3` on an `s16` avoids the extension that `* 8` gives. A clamp written `if (depth >= 2) {...} else` is not the same as `< 2` first.
- `a * (b * 16)` moves the 16 to `a`; `a * (b << 4)` does not.
- `x--; if (x == -1)` on an `s16` gives `sll` and `sra` for the compare; `x-- == 0` does not.
- An array of records with one field inside a record, `T[n]->list[i].offset`, adds the base first; the same array of plain `s32` the index first.
- `li a0,b; beq; nop; li a0,a; jal`: a call in each arm of `if` and `else`, not `?:`.
- A shared block behind the last `return` that sets a flag and jumps back: one `while (1)` with `continue` and `return`, not nested loops.
- Constants that your build keeps in saved registers and the original does not: the body was a macro there, not a routine put in line.
- `sll 3; addiu 0x18` for an index: a local set to `x * 2 + 6`, used as `T[n]` and `T[n + 1]`. A local that is set twice prevents it.
- An argument of a routine put in line is worked out by itself: `(392 - y) + z` keeps its order when `392 - y` is the argument and `z` is added
  in the body, and `-(x + (u16)-96)` does not fold to `96 - x`. Empty space in a frame often comes from such routines alone.
- A local that is set once moves down to its first use; one that is set twice stays where it is written, and its extra uses give it an earlier
  saved register. So `p++; return p;` is not `return p + 1;`.
- Two halves of a packed word: `x = W; y = W >> 16;` into `s16` gives two 16-bit loads through one address register.
- A `switch` whose bodies end up in delay slots: the body that is left standing came first in the source.
- `T[i].file` gives the direct address of a record's member, `(T + i)->file` keeps the address in a register.
- The note "literal .rodata is not at" can mean a wrong `case`: compare the jump table's targets.
- A store through a plain `s32 *` keeps its place against plain globals; a member of a record at a varying address may pass them.
- What a called routine returns, `s16` or `s32`, changes the caller's saved registers.
- `x << 3` into a variable keeps later `x++` steps; `x * 8` folds them to +1 and +2.
- A pointer declared in an inner block is placed differently from one that the whole routine shares.
- `task = &D[cur]; task->state = -1; task = &D[start()]` loads the table's address elsewhere than `D[cur].state = -1`.
- `cond ? A : B` loads B first. A result that is set in both arms of `if` and `else` lands in `v1`, not `v0`.
- `u8 / 10` and `u8 % 10` are worked out in `u8`, with one more `andi 0xFF`. `y + 6 + row * 16` gives `y + (row * 16 + 6)`.
- `c ? A : A - x` loads A once. Two loads: `if` and `else`.
- 2.7.2: `x + (r - 16)` comes out as `(x - 16) + r`, `r + 60 + y` as `r + (y + 60)`.
- 2.6.3: `x * 128 >> 12` into an `s16` gives `srl 5`, `x >> 5` gives `sra`.
- A `u8` global that is read again behind an `s16` store through a pointer: declare it as an array.
- A routine put in line that returns 0 or 1 gives a shared exit and a stack block of its own.
- A byte store keeps later loads of bytes behind it: read the value first.
- One local for each use, not one that is shared, decides the registers.
- `li -1; bne` at the end of a loop: `while (--n != -1)`.
- A store between a load and its `(s16)` cast keeps `sll` and `sra`; without it the load becomes `lh`.
- `D = p + 1` steps in place only when `p` lives in one block.
- An `s16` from memory that is used both widened and as a halfword adds 8 bytes to the frame.
- Packets are linked with `addPrim`; `0xFFFFFF` is built first then.
- A record in a routine that starts from constants is a local with an initialiser, also when an address is among them:
  `ModelDrawRequest request = {..., D_801B1070};`. The grader compares every byte of it with the original's.
- `x / 2` where `x` is known to be even becomes a plain `sra`, but its extra uses change the saved registers; `>> 1` does not.
- `p->x = D++` stores D first; `p->x = D; D++;` stores it last.
- `sll` before the `la` of the task table, where the original has it after: one pointer serves for the running task and the new one.
- A loop over tables: pointers to the tables set in the `for` start behind `i = 0`, then `from = &table[i]` inside, is not the same as `table[i]`.
- `fade -= x` right behind `fade = 0x80` keeps the constant in a register.
- A place written as `T[i].root.place`, a record in a record, adds base and index first, then the offset; a flat member joins the offset to the base.
- `c ? 128 : (40 - x) << 4` into an `s16` leaves a copy of a register and 8 empty bytes in the frame; `* 16` does not.
- `p = T; p += rand() % n;` loads T behind the call, into `p`'s own register.
- `mfhi v0; subu s0,v0,v1`, a quotient that lands in a saved register at once: its local is also set in another branch.
- `x = a / n; x = f(x, c);` with one local gives `x` an earlier register than two locals do.
- `do` and `while` over `T[n] > *(T + (n - 1))` keeps `T` and `T - 1` in registers.
- A routine can be declared `s32` and return nothing: that alone changes its registers and its callers'.
- `y + (rand() % n - k)` gives `(y - k)` plus the remainder; without the parentheses `(y + remainder) - k`.
- A macro that is an expression and one that is made of statements give different code; try the expression first.
- `a * 20 * b` becomes `a * (b * 20)`, and `a * (b * 20)` becomes `(a * 20) * b`. `(r + K) + G` becomes `r + (K + G)`; a local for `r + K` prevents it.
- `s16 v = c ? 8 : n` can leave 8 unused bytes in the frame.
- `s16 steps[n * 3 + 1]` adds the index to `sp`; `steps[n][1]` and records load the table's address first.
- A pointer that is stepped keeps the register of the constant it was set to; a separate local for the start frees it.
- An `if` whose only assignment is overwritten on the next line leaves no code, but still ends a block, and the store before it stays first.
- An empty `case 2: break;` changes how the cases 0 and 1 are tested.
- An `s16` parameter stored into an `s16` global leaves a copy; an `s32` parameter with `(s16)` at the call does not.
- A last arm that can never be reached is dropped, but changes the branches before it: `else if (frame < 0) { done = (frame << 12) / 0; ... }` in a
  timetable. The PC source has these arms: look there when only the layout of a timetable differs.
- An `s16` field stored with one constant several times in a loop keeps it in a saved register; a `u16` field does not.
- `angle = i * STEP; f(angle); f(angle + STEP)` gives the second angle a stepped register; `(i + 1) << 8` does not.
- Records among the locals that nothing uses still take space on the stack.
- 2.6.3: `x++` and `x += 1` on a record's field are placed differently; `+= 1` keeps the load late. `b = (a = v) + k` is not the same as two statements.
- `*(u32 *)&colour` on a `CVECTOR` lets a loop keep the address in a register; a plain `u32` does not.
- 2.7.2 leaves some unused stack by itself: add no spare arrays before the first diff.
- `x = 1; if (a) x = a;` gives `li` in the delay slot and a `move`; a ternary does not.
- `if (--t->n == 0)` avoids reading a `u16` field again. `u32 >> 16` into a 16-bit field gives `lhu`, `s32` gives `lh`.
- One local for two dividends in turn keeps each quotient out of the dividend's register.
- The constants of a loop are loaded in the order of its statements, so the place of `count--` matters.
- `*p++` drops an earlier store to a global `p`; `v = *p; p++;` keeps it.
- `A + c + B` comes out as `A + (B + c)`, and `A + (B + c)` as `(A + c) + B`. `i - i / 91 * 91` and `i % 91` pick different registers.
- 2.7.2: `y + (c ? 240 : 0)` loads y once and adds behind a branch.
- `li t0` at every use: a loop's constant that got no saved register. Constants that are not moved out of a loop: the shared end stands in each arm.
- Through an `s32 *p`, `p[0]` can be loaded ahead of stores into a record, but `p[1]` cannot. `abs()` branches otherwise than a negation written out.
- `n = first + i; n %= N;` gives other registers than `n = (first + i) % N`.
- The sound command D_8009A000, 04 and 08: some routines need them as three arrays with `[0]`, some as one record, some as plain numbers. The order
  of the stores tells.
- `if (i < count)` before a loop whose `i` is 0 leaves 8 empty bytes in the frame.
- `T[i]` loads the table's address before the index, and the loop keeps a walking pointer; `p = &T[i]; x = *p;` keeps `sll; lhu T(at)`.
- One halfword that is read twice without a call between: reached once as `PAIR[1]` and once by its own symbol.
- 2.6.3: a record's member that a block uses twice goes through a register, used once it gets its own address.
- `a[n].goal = a[n].end = v` keeps the record's address in a register, with the member's offset in the store.
- Parts of a colour in `u16` locals: the shift comes early, its mask late.
- Colours stored through `setColourN` (a cast) stay in front of the next load of a global; stores to a record's member do not.
- `D += (r & mask) + c` adds the constant first. `f(D = x)` as an argument, with two stores before it, moves the argument earlier.
- **Assembly in the original.** `add`, `addi` and `sub`, the forms that trap, are never made by GCC: a routine with one of them was written in
  assembly. So was, most likely, one that takes values in `t0` to `t9` from its caller or has a `jr` slot left empty in 2.7.2's parts. Write it as C
  that does the same, say so in HOW, tag it `@behaves` in place of `@routine`, and spend no rounds on its words. Give it a test in
  `psx/tools/behave/tests.py` and run `python3 psx/tools/behave.py --cover NAME`. What it finds is mostly a store in a branch's slot, which
  happens on both ways: into a packet that is then not drawn, or a word that is copied without its empty half.
- `x << 8 | x >> 8` on a `u16` becomes a rotation with a fixed order; a `u32` local keeps the source's order.
- A table value that is tested and then used is loaded twice, `lh` and `lhu`, when its variable serves for other values too.
- `a ? -500 : 500` and `a == 0 ? 500 : -500` branch the other way round.
- An `s16` parameter is copied to its register behind all the `s32` ones.
- One pointer for every task a routine starts gives `sll v0; addu s1,v0,v1`, several pointers `sll s0`. A union of the tasks' records keeps it readable.
- 2.6.3: an `if` whose two arms are the same ends as one, but its test leaves a `mult` behind: a product nobody reads means such an `if`.
- D_800F5B74 declared as an array, or as a member of the stage colour's record, keeps the next load behind its store.
- `x + (rand() % 200 - 100)` is made as `(x - 100) + remainder`; `x - 100 + rand() % 200` puts the -100 on the remainder.
- A store to a member of a record keeps a later load through a task's pointer behind it, a store to a plain global does not: write the stage's colour through its record.
- `T[i].state = -1` through a pointer that is set only once leaves 8 empty bytes in the frame; use the pointer again for the new task and they are gone.
- `list += 2; f(list);` instead of `f(list + 2)` moves the list to an earlier saved register.
- An `s16` local for `x < 6 ? x : 6` ranks higher for a register than an `s32` one.
- `Call(x, p++)` in a loop bases the packet's stores on a copy of `p`; `Call(x, p); p++` does not.
- A frame count read as `extern u8 D[]` with `[0]` stays behind a store through a pointer; a plain `extern u8 D` is moved in front of it.
- `x * 2 << 12` divided by 750 keeps the 750; `(x << 12) * 2 / 750` is shortened to 375.
- `r + C - x` in one expression becomes `r - (x - C)`; a local for `r + C` keeps the order.
- A table reached through its own global keeps `addiu p,p,3; lbu 0(p)` in a loop; through a local pointer it gives `lbu 3(p)`.
- A copy macro called with `&T[i]` and `&U[i].place` lets a loop keep both tables' addresses in registers; `T[i].vx` written out does not, nor do pointers set in the loop.
- A frame 8 to 32 bytes too large often comes from an "unused" local you added: try without it first.
- `*(u32 *)&packet->x0 = v` on a `POLY_G4` keeps a later load of a plain global behind the store; a store to a `u32` member does not.
- `rem - k + y`, remainder first, loads `y` behind the call and gives `rem + (y - k)`.
- A loop that never runs, `for (i = 0; i < 0; i++)`, emits nothing but changes the order around it. The PC code shows where the original had one.
- `D[0].x` in the arms of a branch gives direct addresses.
- A public `__inline__` routine is both emitted and put in line where it is called.
- `(A + CON) + B` is made as `A + (CON + B)`, and `A + (B + CON)` as `(A + CON) + B`; a local for `B + CON` stops it.
- `x << 3` stored to 8 or 16 bits loads `lbu`/`lhu`, `x * 8` loads `lh`.
- An `s16` count from `x / 8` leaves a plain copy of the count in front of the loop, without `sll`/`sra`.
- `from = first + i; from->vx` gives `addu rd,base,index`; `first[i].vx` has the index first.
- Every call of a routine put in line leaves empty places on the stack.
- `a->x = b.y = i * 256` gives sll 16, srl 8 in one register; two statements do not.
- An empty delay slot in a routine's last loop, where ours fills it with a write to `v0`: the routine is declared to return a value, `s32` without a return.
- `t = x->timer--` gives lhu/sll/sra, two statements lh.
- One asm statement for each GTE instruction makes a loop longer for the compiler, so fewer constants are moved out of it than with one statement for all.
- A table's address loaded before the index's shift, behind a call: `number = f(); tasks = (T *)TABLE; task = &tasks[number];`.
- `((T *)&TABLE[i])->state = x` without a local makes the frame 8 bytes larger, `TABLE[i].state = x` does not.
- `x = (u8)(x + 1)` loads a byte, `x = (x + 1) & 0xFF` the word.
- `T[n].f = x = expr` keeps the value in its register; a second statement reads the global again.
- In a loop over a table `T[i].f--` keeps an address register, `T[i].f -= 1` gives direct addresses.
- `D.r = ...` on a record without a pointer local keeps the record's address in a register over a loop.
- `x -= a; x += b;` on a global stores once, but twice if another global is read between them.
- `u8 near; if (c) near = 1;` leaves a `move` behind the `sltiu`. An `s16` set to 0 inside a loop moves out already shifted.
- `r = c ? a : b` as a call's argument loads `b` first.
- `addr`: a member at an offset other than 0 gets a direct address of its own; globals the original reaches through one register are one record.
- One table walked with `p++` and read at three offsets gives two stepped registers, `p` and `p + 4`; `T[i]` gives one.
- An array in the PC routine that nothing uses (`unused_8l[2]`) stands for an unused local here too, often an `SVECTOR`.
- `*(p->array + i)` adds `i` first, `p->array[i]` adds `p` first.
- A retry written with `goto` instead of a loop gives the doubled inner test and `ori` addresses.
- A parameter that is used again as a variable keeps its `andi 0xFFFF`.
- A flag cleared in the `if` branch, not in front of the `if`, gives another order of loads: try both.
- A texture page's load that lies among the last uv loads: store the page behind the last uv.
- A table's address and `0x1000` kept in registers over a loop: set a local pointer to the table in front of the loop.
- `c ? 128 : 20 - x << 4` stored to a `u8` or `s16` loads `x` again, cut to the field's size; `* 16` does not.
- `continue` in a `for` keeps the loop's test from being copied to its entry.
- A local that is set in two steps keeps its place in the order of the source.
- A sum with a remainder in it that lands in another register: take the random number first, then `x->y = a + b; x->y = r % n + x->y - c;`.
- `addr`: reach the sound command as one record, `#define SOUND (*(SoundCommand *)D_8009A000)`, and its address leaves the loop.
- A loop that takes `&T[0].marks[i]` and `&T[1].marks[i]`: set locals to the two arrays in front and index those; the addresses then leave the loop.
- `a < b ? a : b` is folded to a minimum. A lowest or highest that branches is an inline routine with early returns.
- `do { } while (0)` around a macro changes the code: try the macro in bare braces, and plain statements, wherever a file has one.
- An archive's parts: read all offsets into locals first, then add the archive's address to each.
- The place of `packet->tag = ...` decides which values leave the loop.
- When the PC source uses one variable for two loops, or `n = n < 0 ? -n : n;` on itself, do the same.
- GTE macros with one statement per instruction, the nops too, lengthen lives and settle which of two saved registers a value gets.
- One variable used for two values is not allocated locally. A variable set twice is scheduled early, one set once right before its use.
- A constant in a variable that is also set before the loop stays inside the loop.
- `s16` edges worked out from an `s32` x are loaded in the order x, then y.
- The addresses a loop needs are set up last found first.
- A test whose only assignment is overwritten later leaves no code but ends a block: an `s16 >> n` behind it is widened again.
- `n = count - 1` in a local ranks lower for a register than `count--` on the parameter itself.
- A block that the original has in front of a loop, reached from inside it, is a `goto` to that block.
- Instructions that vanish later still count for a loop's length and so decide whether a constant stays inside it: use the library's own full macros.
- `v = base - 18 + (c ? 8 : 0)` in one expression sets one value first and branches over the other; `c ? -10 : -18` makes two arms and a jump.
- Single uses inside `do { } while (0)` macros count as one loop deeper and so raise a variable's rank for a register.
- A global that is needed on both sides of such a macro goes into a local first, or it is loaded twice.
- A frame 16 bytes too small, with `lwl`/`swl` onto the stack in front of a call: a record of 8 bytes handed over by value.
- Long rows of stored constants: some may be sums of fields just stored (`x + 17`). The numbers are folded, the addresses change.
- Three records of one kind that lie side by side are one array.
- Two pointers a loop steps: the one whose step comes last in the body is set up first. The other way round, an arm steps by itself and says `continue`.
- `do { } while (0);` with nothing in it gives no code, but nothing moves across it: for an address loaded some instructions before its use.
- `RUN_SOUND` in its `do { } while (0)` keeps `li v0,-1` behind the call. `li v0,-1; sb; sh` needs plain statements or bare braces.
- A sprite's code byte that stays inside the loop while its length leaves it: `setSprt(p); setSemiTrans(p, 1);`.
- `x % n` and `x / n` leave the same `mult` when the outcome is not used, but choose other registers: try both.
- `T[G = x]`: the store of the global comes after the index is worked out, and `x` stays in a saved register.
- An 8 byte larger frame, and `li -1` in front of the address: one pointer serves the running task and the one just started.
- Braces count: a `{ }` block makes a loop one step longer, which decides whether a constant or an address leaves it. An `if` without braces is shorter.
- One pointer goes through several loops: a new typed one for each costs a move and changes the registers.
- `n = a / 4 + (a % 4 != 0)` in one expression gives other registers than two statements.
- An address in a packet: the buffer's offset first or last also moves other registers.
- A constant loaded several lines before its store: a local of the field's own type, `do { } while (0);` behind it, and the local at the store.
- A `lui` for every access to a record, where ours keeps one member's address: the members used after a call are globals of their own.
- `x += C; f(x)` is the same code as `f(x + C)`, but `x` counts more uses and gets the earlier saved register.
- A flag cleared before a loop and again at its end: try one clear at the top of the loop.
- Walking by index instead of by pointer changes which constants leave the outer loop and the order of the saves on entry.
- A count that is u16 but read as `*(s16 *)&count` gives `lh`, a copy, and 8 bytes of frame each.
- A condition whose outcome nothing reads (`n = x; if (n > 512) n = 512;`) leaves no code but changes what is around it: a loop starts from the saved
  register instead of the argument's, a mask such as -16 stays in a register.
- Two results of one kind after each other: a local for each.
- A global loaded twice with no store between: the second read has another type, `*(s16 *)&x`.
- Registers changed over in one arm of an `if`: look at the other arm, and set the shared local there too.
- A mask and its complement: OR the parts into a local for each block and write `~taken` out at every use.
- A local set once moves down to its first use; to keep it at the top, step the pointer itself (`track++; f(track);`).
- A store behind an `if`/`else` that comes before the next statement's first instruction stands in both arms.
- A store that is not put into the next call's delay slot: the global is volatile. Read by its own address, neither by gp nor by `la`: this file defines it.
- `la` into a register and then an add, where ours goes through `at`: a pointer local in the loop's body.
- Data in the code right in front of a routine: the routine comes from an assembly file.
- The packed words for control registers: one variable, set again in front of each `ctc2`. For three zeros three variables set to 0.
- A pointer set to 0x1F800000 has bits the compiler knows: plain members give `lhu, sll, sra` and `lbu, andi` without `volatile`.
- `bits >> 1 << 1` keeps the variable's register, `(bits >> 1) * 2` takes a new one.
- Constants that leave a loop stand in the order of their first use in it.
- `i = 0;` set again in front of each use stops a jump from being cut short.
- Several outputs of one asm statement: a store right behind it folds into the asm. One asm for each register.
- An index worked out in a local of its own keeps the table's `la` inside the loop.
- A sum or difference that lands in its first operand's register where the original has a new one: that operand's local is an `s32` that is set
  in another block too.
- 2.6.3: a `u8` member with `x++` keeps its load early, `x += 1` puts the load and the sum next to the store.
- A constant's register changed over with another short-lived one, and its store with a neighbour: move the statement behind the neighbour's.
- `move rN,zero` in the slot of a division's `bgez`, in front of a loop: a plain `for`, and the quotient goes to a place that is not volatile.
- `task = &tasks[number]` with `tasks` set after the call loads the table before the shift. `state = -1` without a cast macro saves 8 bytes of frame.
- Table pointers as locals that both arms of an `if` share keep a parameter in its argument register.
- A test whose outcome nothing reads, between two stores, keeps the first store in front of the rest.
- `-6(a0)` for an array element where ours has `16(fp)`: the array's first element is reached through a pointer local.
- Two locals set in a `do { } while (0)` macro in front of an `if` keep their order and registers.
- `addr`: a global's address set up again later in a routine: one part uses the record, the other the word's own name.
- A constant that wrongly leaves a big loop, or stays in it: write the macros in the loop with and without braces. Each pair adds up to two to the
  constant's life. Each constant that leaves lowers the limit by 3, and one that already left an inner loop doubles the loop's counted size.
- A store or `la` slightly out of place beside a global: declare it as an array or a record's member, not as a plain word or the neighbour's element.
- Values changed over between registers late in a long routine: give each meaning its own local.
- Variables and all their temporaries in `t4` to `t6` while `v0` is free: the source fixed them there. `div`, `nop`, `mflo` without the tests: a
  macro in assembly. Both are written so, with a comment that says what shows it.
- `lhu, sll, sra` through a pointer set to 0x1F800000 is normal; only offset 0 or a constant address gives `lh`.
- A gap behind a load that is filled with other work in front of words read for a GTE macro: the words are C loads into variables bound to `$12` to
  `$15`. The scheduler leaves no such gap in front of an asm statement.
- A result that nothing uses in front of a register copy: an `if` whose two arms became equal. The condition uses the value, the outcome its variable.
- A pointer that is stepped but set at the top: the start has a variable of its own, and each block copies it. A loop over corners has its own counter.
- Right length and the same instructions, but loop counters and pointers in too late a register all through: the source has `if (a || b) { X }` as
  `if (!a) { if (b) { X } } else { X }`. The compiler joins the two copies only after it has given out the registers. The test for it: work out from
  the priorities (log2 of the uses * uses / life) how much longer a variable would have to live; two that lack the same number point at the copy.
- `mask = T[i].state; if (S[g] & mask)` with an `s32` local loads the tile's byte first; both in one expression change the order or the registers.
- A load of a global that stays behind a store through a register, where the original has it in front: the global is a plain word, not an array or a
  record's member. A plain word is known not to overlap a member. The opposite order asks for the opposite declaration.
- Loads in another order and short-lived values in the wrong registers near several results of the GTE: one asm statement for each result.
- Only the second scheduler has the order wrong: look at the registers the values got and at what may overlap, not at the order of the statements.
- The compiler's own `.s` marks the places it leaves empty with `#nop`. Where the original has unrelated work in just these places and all registers are
  the plain loop's, the `.s` may have been edited by hand. That is a sign, not a proof.
- `(u16)x & 0x80000000`, a test that is always false, leaves 8 unused bytes in the frame; `(u16)x >> 31` gives the same code without them. To find such a
  place: a register that `.lreg` lists as used and that has no place in `.greg`'s dispositions costs 8 bytes; its number leads to the statement.
- Several `sh`, and only then all their `sll` and `sra` in a row in front of an `mtc2`: the stores stand in a `do { } while (0)` macro, and the values
  are `s16` locals used again behind it. A member read before such a macro and behind it is loaded again unless it is the first one read on both sides.
- Is only a barrier missing? Put an empty `__asm__ volatile("")` at the place in a trial copy. If order and registers come right, look for the macro
  that ended there.
- A value for a GTE load that comes through an `extern __inline__` routine goes straight into the instruction's own register and is not shared. A
  constant for one that sits in v0 and not in t0 is a local set before the first GTE statement of its group.
- Fields used inside a `do { } while (0)` macro weigh more when the registers are given out: that alone can move three registers round.
- A value for several GTE loads with the tables' addresses in changed-over registers: the value is worked out before the addresses.
- The order of the PC version's statements is a good first try for the setting up of a work area.
- A plain `lh N(reg)` from fast RAM where the compiler's own reads take `lhu, sll, sra`: an instruction in a macro. Loads and sums set between each
  other by hand, so that none is used right after its load, show it.
- An address moved out of all loops though it is used only deep inside: the GTE load is a macro of two statements with `&work->field` written in, not
  a pointer local. Two long-lived registers changed over: one statement for each instruction of the GTE macros, as each use then counts by itself.
- A load at the start of a routine that stands earlier than ours: its variable is set again later. One that is set once is placed right before its use.
- A copy that ours folds away: the source variable is set again between the copy and its use.
- Spill places on the stack follow the order of the declarations. Try that before a local nobody uses.
- `$gp` reaches a global only when the file knows its size: `extern s16 X;`, not `extern s16 X[];`.

## Reading GCC -O2

**Layout**
  branch is taken: it is the first instruction of the place jumped to, copied up, and the branch really goes to the place before it.
- `addu x,y,zero` is a move. `lui at` before a load or store with `%lo(..)(at)` is one access to a global.
- The frame, from the bottom: 0x10 bytes for the callee's arguments (more when a call has over four), then locals that need memory (arrays and
  records, in the order they are declared, going up; a scalar whose address is taken gets its place at the first `&`), then the saved registers,
  `s0` lowest, `ra` highest.
- Parameters past the fourth are at `frame + 0x10` and up. A parameter is moved to an s-register when it lives across a call.
- A `lhu`/`lbu` of a stack parameter at its low bytes (`0x5A(sp)` for the word at 0x58) shows a `u16`/`u8` parameter.
- `andi aN,0xFF` or `sll 16`/`sra 16` of a parameter before its use: a `u8` or `s16` parameter. A caller shows the same on what it passes when it
  had a prototype. The register `v0` alive at `jr ra` is a result.

**Expressions**
- Operand order is the source's: `addu v0,a2,v0` is `a + (b + c)`, not `a + b + c`. Turn a sum round when only that differs.
- `x * 28` is `sll 3, subu, sll 2`; `mult` with a `lui`/`ori` constant and `mfhi` is a division by a constant; `bltzl x / addiu x,x,7 / sra 3` is `x / 8`;
  the same with `sll 3` and `subu` is `x % 8`.
- `mult`, `mflo`, `mfhi`, `srl 12`, `sll 20`, `or`: `((s64)a * b) >> 12`. A call of the 64-bit division routines is `/` on `s64`. Never call them by name.
- A global read again after a store or a call is written as the global again; a value read once and kept is a local.
- `lui at,%hi(T)`, `addu at,at,i`, `lw %lo(T)(at)`: `T[i]`, written so. `lui`/`addiu` into a register that is then used with offsets: a pointer local, or
  the table used several times.
- `sltiu x,1` is `x == 0`; `sltu zero,x` is `x != 0`; a value and `li` in the delay slot of a branch is `x = c ? a : b` or an assignment before the `if`.
- `(u32)(x - 3) < 2` is what `x == 3 || x == 4` compiles to. So is `x >= 3 && x < 5`. Write the first.

**Flow**
- The arm that follows the test is the `if` arm. `if (a && b)` jumps to one place from both tests.
- `for` and `while` have the test copied above the loop and again at the bottom. A counted loop with a constant count that does not use its counter
  runs down to `bgez`. Loops are not unrolled. A pointer that steps beside a counter is made from `a[i]`: write the index, unless the pointer itself is
  the variable compared.
- `switch` of five or more near cases: a table. Fewer: a tree of compares, the middle case first (`beq x,1`, `slti x,2`, `beq x,0`, `beq x,2`). It is a
  `switch` when the compares are not in the order of the bodies. Bodies come in the source's order.
- A `j` to the function's end with the result in its delay slot is an early `return`.

**When the words still differ**
- The same instructions in other registers: a local that is one variable in the source and two in yours, or the reverse; a missing or extra local; a
  value kept where the source reads the field again.
- Two loads or stores changed over: the statements are in the other order in the source.
- `s16` or `u8` locals bring `sll`/`sra` or `andi` with them; an `s32` local does not.
- A prototype with `s16` or `u8` changes the caller; none, or another than the definition's, is common in this game.

## Plain text

Short sentences, plain words, no em dashes. Nothing in any file says who or
what wrote it.
