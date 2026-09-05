# Final Fantasy VII (PC, 1998) — bit-exact decompilation

Jeffrey Wilbur (StrutB)

## Project purpose

A bit-exact decompilation of the 1998 Windows release of **Final Fantasy VII**
(`ff7.exe` 1.00, Eidos/Square), held to the MAME standard: the C++ source is
the single source of truth and must compile to **byte-identical output** under
the original compiler (Visual C++ 5.0 SP3, `/Od`), while the same source is
meant to cross-compile to modern platforms. One tree, two build targets — the
same model as the [Boss Rally decomp](../brally), whose tooling and rules this
repo inherits. Progress is measured only in byte-identical functions;
playability is a consequence, never a reason to reorder work.

## Why this binary is a good target

`ff7.exe` shipped **unoptimised**: 96.4 % of its 3.84 MB `.text` is `/Od`
code (frame pointers, memory-resident locals, one statement at a time). The
register-allocation and scheduling walls that dominate an `/O2` decomp do not
exist here; every divergence so far has been a source-level fact (branch
sense, signedness, compound-assignment form, statement order). The source
tree layout survives in the binary (100 `.cpp` paths through the tracking
allocator's `__FILE__` arguments), the compiler is identified (linker 5.10 =
VC5 SP3) and staged, and the PlayStation decomp of the same game is a public
source oracle. Full analysis: [docs/DECOMP_VIABILITY.md](docs/DECOMP_VIABILITY.md).

## Status

Snapshot 2026-09-05, from `tools/match_sweep.py` (regenerate; never trust a
number in prose):

| | Functions | `.text` bytes | of 3,843,584 B |
|---|--:|--:|--:|
| Byte-exact (`@implements`, body + jump tables + consistent relocations) | **1** | **19,686** | **0.51 %** |
| Mapped in `config/functions.csv` | 1 | 19,686 | |
| Estimated total in `ff7.exe` | ~10,500 | 3,843,584 | |

The one function is the largest in the binary, the battle actor
animation-script interpreter (`src/battle/battle.cpp`, 0x41FB14, 114 opcodes,
54 callees). It was the proof of concept: one decompiler draft, one
transcription pass, fourteen five-second compile-and-score rounds to zero.
Write-up: [docs/POC-0x41FB14.md](docs/POC-0x41FB14.md).

No image-level gate yet (one function cannot be linked into an image), no
`.data` reproduction yet, no port code yet.

## What "byte-exact" means here

`tools/match_sweep.py` compiles each tagged translation unit with the staged
VC5 SP3 (`/Od /W3`, under Wine) and compares each `@implements` function
against bytes extracted from `orig/ff7.exe`:

1. the function body is identical except inside relocations (absolute
   addresses of globals, tables and callees, `call` displacements), and
2. every relocation site of every symbol implies the **same** original
   address (`original dword − addend`, or the call target), so callee entry
   points, global addresses and struct field offsets are checked, not masked
   away, and
3. the jump tables the compiler emits after the function match too.

An `@implements` tag is a hard claim that all three hold. A function is not
done until it also says **what it does** in a `WHAT IT DOES:` comment above
the tag and lives in the module the original source path puts it in.

## Layout

    src/<module>/            byte-matched game code, one directory per original source module
                             (battle, field, wm, menu, minigames, lib/...)
    include/                 shared types (ff7_types.h), globals (ff7_globals.h), prototypes per module
    config/                  functions.csv (va,size,name,end,module), binaries.csv (per-binary build spec)
    tools/                   match_sweep.py, score.py / score2.py, c1hash.py, GhidraOne.java, analysis/
    docs/                    viability analysis, learnings, idiom dictionary, per-function notes, MEMORY.md
    ports/                   derived platform layers, NOT byte-matched (empty)
    reference/, orig/        the retail media and the binaries extracted from it (gitignored, you supply)
    build/                   objects, extracted reference bytes, report.csv (gitignored)

## Building and setup

```bash
sh setup.sh                              # extract orig/ from reference/FF7INSTALL.iso, stage Wine + VC5 SP3, venv
.venv/bin/python tools/match_sweep.py    # compile + diff every tagged function -> build/match/report.csv
```

You supply (none tracked): `reference/FF7INSTALL.iso` (US install CD;
`ff7.exe` 1.00, MD5 `e1a6875b37540d616d34f14102d9c2fc`) and optionally the
PlayStation disc 1 image in `reference/` for the source oracle. The toolchain
(Wine, Visual C++ 5.0 SP3) is staged inside `tools/` by `setup.sh`, by
symlink from the Boss Rally repo when it is checked out beside this one.
Rosetta 2 on Apple Silicon.

Matching one function: extract its bytes (`tools/extract_ref.py` after adding
it to `config/functions.csv`), draft with Ghidra (`tools/GhidraOne.java`),
recover the switch case order from its jump tables, choose local names with
`tools/c1hash.py` so the frame lays out like the original, then iterate on
`tools/score2.py`'s first structural divergence. Read
[docs/IDIOMS-OD.md](docs/IDIOMS-OD.md) first.

## Further reading

[docs/LEARNINGS.md](docs/LEARNINGS.md),
[docs/IDIOMS-OD.md](docs/IDIOMS-OD.md), [docs/MEMORY.md](docs/MEMORY.md),
[ports/README.md](ports/README.md).
