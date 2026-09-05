# Byte-exact PoC: `ff7.exe` 0x0041FB14 (the largest function)

**Result (2026-09-05): byte-exact.** The 19,686-byte function and its eight
jump tables plus one byte table (20,342 bytes of `.text` in total, up to the
next function at 0x424A8A) recompile to identical bytes under Visual C++ 5.0
SP3 `/Od`, with every relocation resolving to one consistent original address.

```
.venv/bin/python tools/match_sweep.py src/battle/battle.cpp
# MATCH  0x0041FB14 RunActorScript  20342/19686 B  diffs=0  relocs-consistent=yes  tables=ok
```

The function is the battle actor animation-script interpreter: a
`while (ctx->active)` loop dispatching 114 opcodes (0x8E..0xFF) over a
per-actor state record of stride 0x1AEC, with 54 distinct callees.

## What "byte-exact" means here

The compiled `.obj` is compared against bytes extracted from the 1.00 disc
executable (`tools/extract_ref.py`). Bytes covered by relocations (absolute
addresses of globals, tables and callees; `call` displacements) are masked as
in every matching decomp; **in addition** `score.py` derives, for each
external symbol, the original address implied by every relocation site
(`orig_dword - addend`, or the call target for REL32) and requires all sites
of a symbol to agree. All 157 symbols do, and all 54 callees derive exactly
to their known entry points, which also proves the argument layout and the
jump-table target order. Only the obj-level check is done; there is no
image-level link yet (the tree has one function).

## What it took

| Step | Effort |
|---|---|
| Ghidra headless decompile (draft) | ~10 min compute, `GhidraOne.java` |
| Transcribing 1,567 lines of Ghidra C into `/Od`-shaped C++ | one pass |
| Case-body order from the jump tables (Ghidra sorts cases by value; bytes follow source order) | scripted |
| Iterating divergences to zero | 14 compile-and-score rounds, each ~5 s |
| Frame layout | required cracking the local-name hash (below) |

## The one non-obvious thing: frame slots are ordered by a hash of the variable name

Under `/Od`, VC5's C++ front end hands locals to the code generator by
walking its symbol hash table, so **stack slot order depends on the names,
not on declaration order**. Proven by probe (`tools/slotorder.py`, `tools/c1hash.py`):

```
h = 0; for each char c: h = (h << 2) + (h >> 4) + c      (32-bit)
bucket = (h ^ (h >> 16)) & 15
```

Buckets are walked 0..15; within a bucket the later declaration comes first
(nearer `ebp`); compiler temporaries (switch selectors, deferred
post-increment values) follow in order of occurrence. `c1hash.py` chooses
names that reproduce a required layout; the 14 named locals here are
`pdat unit pm cnt actx tmp t prio pc pix dv cl who tx` (slot order),
declared in the order the hash requires.

## `/Od` idioms proven on this function (all confirmed by byte diff)

- `if (x) { B } else { A }` emits `test; je ELSE` and lays B first. Ghidra
  prints it as `if (x == 0) { A } else { B }`; the byte order reveals the
  original sense. Same for `if (x >= 4)` (`cmp 4; jl`) versus `x > 3`.
- `if (flag) return;` at the top is `test; je +2; jmp epilogue`.
- Byte/word flags: `x = x | 0x80` gives `xor edx,edx; mov dl; or dl,0x80`;
  `x = x & ~1` gives `and edx, 0xfffffffe`; `x |= c` / `x &= 0xfe` give plain
  8-bit ops without the zero-extend. The original always used the explicit
  forms.
- Compound `+=`/`-=` on a 16-bit field computes the address first (kept in
  `esi` across the call), then does a 16-bit `add cx, ax`; `x = y - expr`
  loads `y` into `esi` first and subtracts in 32 bits.
- `while (script[pc++] != K);` (empty body) is `load; deferred pc++;
  cmp; je exit; jmp loop`; `do {} while` would emit `jne loop`.
- A `switch` on a `char` expression materialises a byte temporary and a
  compare chain; on a wider expression a dword temporary and (for dense
  cases) a jump table. Case bodies appear in source order, recovered here from
  the tables.
- Signedness is visible per site: `movsx` = signed, `xor reg,reg; mov r8` =
  unsigned byte, `xor; mov r16` = unsigned short. Struct fields must be
  declared accordingly, and structs must be packed (`#pragma pack(1)`).
- A value in an argument list with a side effect (`f(0xa4, s[pc++], ...)`)
  goes through a dword temporary and the increment is deferred past the
  pushes.

## Files

- `src/battle/battle.cpp` + `include/*.h` — the source (names are ours; original addresses in comments).
- `tools/match_sweep.py` — compile with the staged Wine + VC5 SP3 and score every tagged function.
- `tools/score.py` — raw masked byte compare + relocation consistency (`--relocs` lists the derived address of every symbol).
- `tools/score2.py` — instruction-aligned diff for finding the first real divergence.
- `tools/c1hash.py`, `tools/slotorder.py`, `tools/dumpobj.py` — the frame-order oracle and probe helpers.
- `tools/GhidraOne.java` — headless decompile of a list of addresses.
- `tools/extract_ref.py` → `build/match/orig/0x0041fb14*.bin` — reference bytes (gitignored, regenerated).
