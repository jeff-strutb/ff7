# VC5 SP3 `/Od` codegen idioms — read before matching any function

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
  `TOP: eval; je END; jmp TOP` — used for the script skip loops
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
  (once for the read address, once for the write) — e.g. `a[g].f -= 1` loads
  `g` in two separate `mov`s. `unsigned short -= 1` uses `xor ecx,ecx; mov cx`
  (zero-extend) instead of the plain `mov cx`. Proven via probe 2026-09-06.

## Process

- Get the jump tables first (`jmp [reg*4 + T]` sites, the preceding `sub`/`cmp`
  give min and count; read the table from the image) and transcribe cases in
  table-address order.
- The reference bytes for a function stop at its epilogue; the tables follow
  in `.text` and are compared by the `end` column of `config/functions.csv`.
