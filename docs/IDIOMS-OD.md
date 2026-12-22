# VC5 SP3 `/Od` codegen idioms: read before matching any function

Every entry was proven by a byte diff against `ff7.exe`. Add to this file
whenever a new construct→bytes mapping is proven; each idiom is solved once.

## The method

Infer the source from the bytes; never permute spellings by trial and error.
`tools/score2.py` aligns instruction streams and prints the first structural
divergence; fix it, recompile (~1 s), repeat. Under `/Od` every divergence
seen so far was a source fact, not compiler residue.

## Frame layout

- **Locals are laid out by a hash of their names, not by declaration order.**
  The C++ front end walks its symbol table: per character
  `h = (h << 2) + (h >> 4) + c` (32-bit), bucket `(h ^ (h >> 16)) & 15`;
  buckets 0..15 ascending get slots `-4, -8, …`; within one bucket the LATER
  declaration is nearer `ebp`. `tools/c1hash.py` computes buckets and
  `frame_order()`; pick names whose buckets are non-decreasing in the required
  slot order and declare ties in reverse. Proven on 40+ probe layouts and the
  14-local frame of 0x41FB14.
- Compiler temporaries (switch selectors, deferred post-increment values,
  argument temporaries) are allocated after all named locals, in order of
  first occurrence. Function-scope locals only were tested; block-scoped
  locals are expected to follow the named ones (Boss Rally observation).
- A local that Ghidra constant-folds (`who = 4`) still owns a slot.

## Control flow

- `if (x) { B } else { A }` → `test; je ELSE; B; jmp END; ELSE: A`. Ghidra
  prints `if (x == 0) { A } else { B }`; the byte order (`je` after the test,
  then-branch first) reveals the original sense. `if (x == 0) {A} else {B}`
  gives `jne`.
- Comparisons keep their spelling: `if (x >= 4)` is `cmp 4; jl`, `if (x > 3)`
  is `cmp 3; jle`.
- `if (flag) return;` → `test; je +2; jmp EPILOGUE`. Any `return` inside the
  body is a `jmp` to the epilogue.
- `while (c) { body }` → `TOP: test c; je END; body; jmp TOP`. Empty body:
  `TOP: eval; je END; jmp TOP`, used for the script skip loops
  `while (script[pc++] != K);`. `do {} while (c)` emits `jne TOP` instead.
- `for (i = 0; i < n; i++)` → `mov [i],0; jmp TEST; INC: …; TEST: cmp; jge END`.
- `switch` on a byte/char expression materialises a **byte** temporary and a
  compare chain (`cmp byte [ebp-N], k; je`); on int/short a **dword** temporary,
  `sub` by the smallest case, `cmp` count, `ja DEFAULT`, `jmp [reg*4+TABLE]`
  (dense) or a byte table into a smaller pointer table (sparse). Case bodies
  are laid out in **source order**; the compare chain is sorted by value; the
  default body sits wherever the source put it.
- `switch` selector on `u8` is zero-extended (`xor edx,edx; mov dl`); on `s8`
  `movsx`.

## Data widths and signedness (read per site)

- `movsx` load = signed (`s8`/`s16`); `xor r32,r32; mov r8` = `u8`;
  `xor r32,r32; mov r16` = `u16`; `movzx r16, byte` = `u8` assigned to a
  16-bit field.
- Structs must be `#pragma pack(1)`; natural alignment silently moved a `u32`
  field from +0xE to +0x10.
- Array-of-struct access `g[i].f` with `short i` → `movsx; imul reg, reg,
  stride; op [reg + base+off]`; the base+offset lands in one relocated
  displacement, so **offsets are only verified by the relocation consistency
  check** (`score.py --relocs`), never by the masked byte diff.
- `&g[i].sub[j]` with two strides → `lea r, [r1 + r2 + base+off]`.

## Statements

- Byte/word flag updates: `x = x | 0x80` → `xor edx,edx; mov dl,[x]; or dl,0x80;
  mov [x],dl`; `x = x & ~1` → `… and edx, 0xfffffffe …`. The compound forms
  `x |= c` / `x &= 0xfe` emit plain 8-bit ops with **no** zero-extend and
  were not what the original used.
- `pc++` on a `u8` field → `mov dl,[pc]; add dl,1; mov [pc],dl`.
- `s16 += f()` → address computed first into `esi` (survives the call), then
  `add cx, ax` (16-bit), store. `x = y - expr` → `y` loaded (`movsx esi`)
  before the call, 32-bit `sub esi, eax`, store `si`.
- `a = b; b = c;` sequences store in source order; statement order is
  visible, keep Ghidra's.
- A call argument containing a side effect (`f(0xA4, s[pc++], 0,…)`) is
  evaluated into a dword temporary, pushed, and the increment is emitted
  **after** all pushes, before the `call`.
- Post-increment inside an expression (`s[pc++]`) keeps the loaded value in a
  register across the deferred increment; no stack slot.
- Function pointer arguments push the address immediately (`push imm32`).
- Argument widths follow the callee prototype exactly: `short` params are
  pushed as `mov ax,[..]; push eax` (no extension), `int` params from short
  sources as `movsx`; `char` params as `mov al/cl; push`.
- Return values: `short` results are consumed via `movsx ecx, ax`; storing a
  `short` return into a `char` field uses `al` directly; an `int` result
  added to a constant has no extension (`add eax, 0x800`).
- `int / int` → `cdq; idiv`; `>> 12` on int → `sar`.
- **Short arithmetic: compound vs plain.** `x -= 1` / `x += y` on a `short`
  lvalue stays 16-bit: `mov cx,[x]; sub cx,1; mov [x],cx` (no extension). The
  algebraically-equal `x = x - 1` int-promotes the read (`movsx ecx,[x]; sub
  ecx,1`) and does **not** match. Both forms recompute an array index twice
  (once for the read address, once for the write), e.g. `a[g].f -= 1` loads
  `g` in two separate `mov`s. `unsigned short -= 1` uses `xor ecx,ecx; mov cx`
  (zero-extend) instead of the plain `mov cx`. Proven via probe 2026-09-06.

## Process

- Get the jump tables first (`jmp [reg*4 + T]` sites, the preceding `sub`/`cmp`
  give min and count; read the table from the image) and transcribe cases in
  table-address order.
- The reference bytes for a function stop at its epilogue; the tables follow
  in `.text` and are compared by the `end` column of `config/functions.csv`.

## Shapes found by lifting the whole program

Each was compiled and compared before it was used.

- **Constants are tested at run time.** `if (0)` is `xor r,r; test r,r; je`, `if (1)` is `mov r,1; test r,r; je`.
  A conditional expression on a constant is folded instead. The effects do
  `if (0) r = hi; else r = rand() % (hi - lo) + lo;` with one local for `r`.
- **Inlined accessors.** `mov eax,32; shl eax,2; mov ecx,[T]; mov edx,[ecx+eax]` is an inline function that got a
  constant: `Entry_XXXXXXXX(32)` in `include/globals.h`, with `/* @flags /Od /Ob1 */` on the file.
- **`++x >= n` and `x++ >= n`.** The first stores and reads `x` again. The second keeps the old value in a register,
  loads `n` first, and stores last.
- **`if (!(a->x = *p++))`** stores, reads `a->x` back, moves `p` on, and tests last.
- **`fst T` with the value used again** is `*p = x = value`. `fst T; fstp x` is a `double` rounded: `x = (float)sin(y)`.
- **A function that returns a `double` expression with no `fst dword` before its end** returns `double`.
- **A `double` copied with two `mov` pairs** is `a = b` between doubles, or a conditional value of type `double`.
- **`mov r,[p+i*8]; mov q,[p+i*8+4]`, then both stored** is one assignment of an 8 byte record.
- **`rep movsd` with `edi` loaded first** is `memcpy` as an intrinsic. With `esi` first it is a record assignment.
  When the source needs one more load than the target both load `esi` first, and the order proves nothing.
- **`repe cmpsb` with a constant count** is the intrinsic `strcmp` against a literal (count = length + 1).
  A loop with `add [ebp-N],2` in it is the intrinsic `strcmp` between two strings that are not literals.
- **`or ax,0xffff`** is `return -1` from a function that returns `s16`.
- **`and cx,0xfffe`** masks a `u16`; for an `s16` the compiler writes `and cl,0xfe`.
- **`and eax,0xff`** is `x & 0xff`; `(u8)x` going to 16 bits is `xor cx,cx; mov cl,al`, or `movzx` from memory.
  Two `and r,0xffff` in a row are `(u16)((x >> 16) & 0xffff)`, the `HIWORD` macro.
- **Zero divided or shifted** (`xor eax,eax; cdq; idiv`) is `0 * x / n`; the product is folded, the division is not.
- **`lea r,[a+a+c]`** is `x * 2 + c`. **`lea r,[a+b*2]`** loads the scaled term first in `x * 2 + y`.
- **Order of a sum.** `A + B + leaf` puts the leaf in a register of its own; `A + (B + leaf)` adds it to B from memory.
  In `A + B + C + leaf` the leaf is added to B from memory before A and C are.
- **`mov word [T],n` in both arms of a conditional value**: both arms are cast, `c ? (s16)0 : (s16)x`.
- **`return;` in an empty arm** jumps to the end; an empty `{}` with an `else` jumps to the end of the `else`.
- **`ja` in the tests of a `switch`**: the value is unsigned.
- **`Matrix m = {...}`** stores nine words one by one, then clears twelve bytes from a zeroed register.

## Registers with no code

Values take `eax`, `ecx`, `edx` in turn. Where the original skips one or two of them with nothing between, the
source had a test that left no code: `if (0) { }` takes one register, two of them take two. What the test asked cannot
be read back, so the source says `if (0) { }` with the comment `left out by the compiler`, never a condition that was
made up, and HOW says so. Code after a `return` also takes its registers and leaves nothing.

Where only the registers differ from some point on, look there for the gap before turning any statement round.

## More shapes, by subject

Addresses in brackets are functions that show it.

**Copies and stores**
- A record of 4 or 8 bytes loads the value first, then the target. An `int`, `float` or pointer loads the target first.
  (5D5F9A, 66641C, 692E04)
- `a = b = x` on indexed `short` or byte elements reads `b` back, with its index terms the other way round. (4AA87D, 61B12C)
- `a[i][j] |= x` works out the address again for the store. `|= 0x8000` is `or ah,0x80` on a `u16`, `or ax,0x8000` on an `s16`.
- `s16 v[4] = {a, b, c}`: the member left out is cleared through a zeroed register; a zero that is written is stored as
  an immediate. A long tail left out is one `rep stosd`. (46F19D, 77571D)
- `float = (double)float` is `fld; fstp`, not two moves. (6797BB)
- A `double` read through a pointer and pushed loads the pointer once; two `int` arguments load it twice. (774122)

**Addresses and sums**
- `base + const + i * n` puts the base first in the `lea`, `i * n + const + base` puts it second. (4503E6)
- `rec[i].sub[j].name[k]` and `p->v[i][j]` keep the member's offset in the last operand; the same written with casts folds
  it into the `lea`. (63D022, 5D7E86, 7907CE)
- `D[ch + off]` on a pointer adds the indexes first; `D + off + ch` does not. (6EB662)
- Constants in a long sum fold only when they are neighbours once the products are moved. (6F82EA)
- `G * x / n` loads the global into a register, `x * G / n` multiplies from memory. (73F38B, 4B92A5)
- `leaf + (a * b + c * d)` works out both products and adds the leaf from memory. (680787)

**Conditions**
- `c ? K1 : K2` with `int` constants is `neg; sbb; and; add`. With `float` constants each arm goes to a temporary. (6B6F4D)
- `x > n ? 1 : 0` is `setg`. The form with jumps is an `if` and `else` into a named local. (676FEA)
- `if (0 && x)` drops the test of `x`; `if (0) { if (x) ... }` keeps it. (79DBE3, 697580)
- A `switch` on a byte keeps it in a byte slot. With cases that only `break` nothing else is left of it. (406770, 739574)
- Cases 0 to 3 give a jump table and 1 to 3 give compares, so an empty `case 0` shows. (6D12AE)
- `return -1` from a byte function is `or al,0xff`, which looks like `x | 0xff`. (609303)

**Floating point**
- `(float)a / ((float)b)` is `fild; fild; fdivp`; without the extra brackets it is `fidiv`. (66009C)
- `call __CIsin; fst T; fstp x` is the library's inline `sinf`, under `/Ob1 /Oi`. (721722)
- An unused compare `fld; fcomp` stays only when one side is `volatile`. (5E84C0)

**Blocks, inline functions and C++**
- Each `{ }` has its own run of slots after the function's locals, in order; blocks side by side do not share. (77571D)
- An inline function called with a constant condition tests it at run time and keeps its result in a temporary. (50473A)
- `new T[n]` keeps the count in a temporary. `delete p` makes two temporaries with a destructor, one without. (72669B, 6505A5)
- A function with `fs:[0]` in it has a `new` of a class with a constructor, or a local with a destructor, under `/GX`. The
  11 byte functions at the end of `.text` are the clean-up of those `new`. They are tagged `@made`.
- If `eax` is not loaded with `this` at the end, it is a plain method and not a constructor. (72669B)
