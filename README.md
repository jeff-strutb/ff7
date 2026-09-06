# Final Fantasy VII (PC, 1998) — bit-exact decompilation

Jeffrey Wilbur (StrutB)

## Project purpose

A bit-exact decompilation of the 1998 Windows release of **Final Fantasy VII**
(`ff7.exe` 1.00, Eidos/Square), held to the MAME standard: the C++ source is
the single source of truth and must compile to **byte-identical output** under
the original compiler (Visual C++ 5.0 SP3, `/Od`), while the same source is
meant to cross-compile to modern platforms. One tree, two build targets.
Progress is measured only in byte-identical functions; playability is a
consequence, never a reason to reorder work.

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

Snapshot 2026-09-06, from `tools/match_sweep.py` and `config/attribution.csv`
(regenerate; never trust a number in prose). Two distinct measures — **rebuilt**
(source compiles to identical bytes) and **sorted** (which module a function
belongs to, a prerequisite for rebuilding it, not the rebuild itself):

### Rebuilt — byte-exact

| | Functions | `.text` bytes | of 3,843,584 B |
|---|--:|--:|--:|
| Byte-exact (`@implements`: body + jump tables + consistent relocations) | **31** | **22,096** | **0.575 %** |
| Tagged in `config/functions.csv` | 32 | | (1 in progress) |
| Total in `ff7.exe` (Ghidra map) | 10,617 | 3,843,584 | |

All 31 are in `src/battle/battle.cpp`: the 0x41FB14 animation-script interpreter
(the proof of concept, and the largest function in the binary — 114 opcodes,
54 callees) plus 30 of its neighbourhood — state setters, predicates,
queue/resource helpers, effect-slot lifecycle, a script operand reader. PoC
write-up: [docs/POC-0x41FB14.md](docs/POC-0x41FB14.md).

### Sorted — module attribution

`tools/twin_attribution.py` builds a 1.00↔1.02 structural twin table, transfers
FFNx's named 1.02 addresses onto 1.00 functions, then categorises the rest by
the module-owned globals they touch. Output `config/attribution.csv`:

| Confidence tier | Functions | Gives |
|---|--:|---|
| `twin-exact-name` | 341 | real name + module |
| `twin-module` | 118 | module (exact 1.02 twin) |
| `datacat-strict` | 1,060 | module (unanimous data-ownership) |
| `datacat-majority` | 3,160 | module (≥80 % data-ownership) |
| **total sorted** | **4,679 (44 %)** | validated zero-error on the 31 hand-verified functions |

By module: battle 2,934 · field 491 · menu 469 · world 413 · snobo 190 ·
chocobo 104 · highway 46 · coaster 18 · movie 14.

Sorting is a **queue, not finished work** — it says where each function goes
once rebuilt. The trivial tail (stubs, thin wrappers) rebuilds automatically at
99.8 % but carries no data signal to sort; the sorted functions carry behaviour
but need per-function rebuilding. The two rarely coincide, so rebuild throughput
is per-function (dozens/session), not bulk.

Progress picture: [docs/status.svg](docs/status.svg). No image-level gate yet,
no `.data` reproduction yet, no port code yet.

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
    reference/, orig/        the retail media and toolchain installers, and the binaries extracted from them
                             (both gitignored, you supply — see below)
    build/                   objects, extracted reference bytes, report.csv (gitignored)

## The `reference/` folder — media you supply

Everything under `reference/` and `orig/` is copyrighted Square/Microsoft
material and is **gitignored**; each developer supplies it from their own
retail copies and installer media. `setup.sh` reads it and populates `orig/`.
MD5s below are the images and binaries this repo's match counts were made
against — verify yours match before trusting a sweep.

### PC retail image (`reference/FF7INSTALL.iso`) — the decomp target

US retail install CD image.

| File | MD5 |
|---|---|
| `reference/FF7INSTALL.iso` (the CD image) | `a38f7d7db1579126b6de2a6596a92bbc` |

`setup.sh` extracts four binaries from it into `orig/` (gitignored):

| Extracted binary | MD5 | Role |
|---|---|---|
| `orig/ff7.exe` | `e1a6875b37540d616d34f14102d9c2fc` | **1.00 — the decomp target** |
| `orig/FF7Config.exe` | `aaece5345aa1cf66449e36e0cbc3c480` | launcher/config |
| `orig/cdcheck.exe` | `8568e018a88f71b9c650f12e9630f78f` | CD check stub |
| `orig/ff7dll.dll` | `ef6a2779991df6aa11f4672e633feab6` | support DLL |

`setup.sh` verifies `orig/ff7.exe` against `e1a6875b…` and warns on any other
image. The modding ecosystem targets 1.02, but the decomp stays on **1.00**:
1.02 is a full recompile (`.text` +41 KB, three months later) with every global
relocated, so it is a *different* byte-exact target, not a better one — and
matching against 1.00 loses nothing, since a matched function remaps onto 1.02
mechanically. The 1.02 exe in `reference/ff7102zx/` is a reference artifact only
(never a byte source): `tools/twin_attribution.py` aligns it to 1.00 to borrow
the modding community's function names and modules (see Status → Sorted). Full
rationale and measurements: [docs/VERSIONS.md](docs/VERSIONS.md).

### PlayStation disc — the source oracle

The public PlayStation decomp of the same game is used as a source oracle
(names, structure, algorithms) — never as a byte source. Disc 1 lives in
`reference/`:

| File | MD5 |
|---|---|
| `reference/Final Fantasy VII (USA) (Disc 1)/…(Disc 1).bin` | `cce4e76d020b47847fe8e2f81ff613db` |
| `…(Disc 1).cue` | (MODE2/2352, single track) |

### Toolchain installers (`reference/msvc/`)

The compiler that produced `ff7.exe` is **Visual C++ 5.0 SP3** (linker 5.10);
matching happens only against that build. The installer media staged here:

| Path in `reference/msvc/` | What it is |
|---|---|
| `VCPP-5.00.iso` | **Visual C++ 5.0 base — the matching compiler** |
| `sp3/` (`vssp3_1.exe` + `vssp3_2..9.cab`), `vs97sp3.zip` | **Visual Studio 97 / VC++ 5.0 Service Pack 3** — applied on top of 5.0 to get the SP3 compiler used for matching |
| `Microsoft Visual C++ 4.0 (4.00.5001) (alt).7z` | VC++ 4.0 — kept as a candidate compiler |
| `Microsoft Visual C++ 4.1.7z` | VC++ 4.1 |
| `Microsoft Visual CPP 4.1 Professional (ISO).7z` | VC++ 4.1 Professional |
| `Microsoft Visual C++ 4.2 Enterprise Edition (ISO).7z` | VC++ 4.2 Enterprise |
| `vs6.iso` | Visual Studio 6 |

The 4.x and VS6 media are kept for compiler triage: if a divergence ever
turns out to be a code-generation difference rather than a source fact, the
neighbouring toolchains let us confirm which compiler and service pack the
retail build actually used. The working toolchain (Wine + the VC5 SP3
compiler) is staged under `tools/` by `setup.sh` — see below.

## Building and setup

```bash
sh setup.sh                              # extract orig/ from reference/FF7INSTALL.iso, stage Wine + VC5 SP3, venv
.venv/bin/python tools/match_sweep.py    # compile + diff every tagged function -> build/match/report.csv
```

`setup.sh` is idempotent and stages everything from this repo's own
`reference/` — no dependency on any other repo. It extracts `orig/` from
`reference/FF7INSTALL.iso`, downloads a pinned, checksummed Wine into
`tools/wine`, extracts the Visual C++ 5.0 compiler out of
`reference/msvc/VCPP-5.00.iso` into `tools/msvc5sp3` (bin/include/lib), and
creates the `.venv` (capstone; the scorers disassemble). Rosetta 2 on Apple
Silicon. Compile only through `tools/wine.sh`.

The compile-and-diff sweep only compiles, and the SP3 compiler passes are
byte-identical to base 5.0, so the base ISO is all the sweep needs. The SP3
**linker** (5.10, the one that stamped `ff7.exe`) matters only once
whole-image linking is gated — not yet. When a `.cab` extractor (`cabextract`
or `7z`) is installed, `setup.sh` also stages that linker from
`reference/msvc/sp3/` into `tools/msvc5sp3/bin-sp3`; without one it prints a
note and skips it.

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
