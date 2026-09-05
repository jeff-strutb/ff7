# Final Fantasy VII (PC, 1998) — byte-exact decompilation viability

Written 2026-09-04 against `reference/FF7INSTALL.iso`, using the method and
the lessons of the Boss Rally matching decomp (`strutb/brally`, 3 weeks in,
1,169 byte-exact functions / 183 KB). Every number below carries its
denominator; the scripts that produced them are in `tools/analysis/`.

## 1. What the disc contains

`FF7INSTALL.iso` is the US retail *install* CD (ISO9660, 509,880,320 B, volume
`FF7INSTALL`, mastered 1998-06-05). The game binaries sit at the root,
uncompressed — no InstallShield archive has to be unpacked to get at them.

| File | Size | Linker | Timestamp | Role |
|---|---:|---|---|---|
| **`ff7.exe`** | 5,820,416 | **5.10** | 1998-06-02 | **The game.** Version 1.00 (build stamp `052198`). |
| `FF7Config.exe` | 439,808 | 5.10 | 1998-06-04 | Graphics/sound/MIDI config; 58 KB `.text` |
| `cdcheck.exe` | 28,672 | 5.10 | 1998-05-13 | Disc check; 11 KB `.text` |
| `ff7dll.dll` | 21,504 | **4.20** | 1998-02-20 | DirectX/ActiveMovie setup helper (exports `SetupDirectX`…) |
| `FF7inst.exe`, `setup.exe`, `_INST32I.EX_`… | | | | InstallShield, not game code |

MD5 `ff7.exe` = `e1a6875b37540d616d34f14102d9c2fc` (1.00). Also on disc:
`data/` (the full `.lgp` archive set, ~430 MB), DirectX 5.1 and DirectMedia
redistributables, Yamaha S-YXG50 and Creative SoundFont installers, vendor
video drivers.

### `ff7.exe` layout

| Section | RVA | Virtual | Raw | Notes |
|---|---|---:|---:|---|
| `.text` | 0x1000 | 3,843,381 | 3,843,584 | code |
| `.rdata` | 0x3AC000 | 13,558 | 13,824 | IAT + import names only — **string literals are in `.data`** (no `/GF`) |
| `.data` | 0x3B0000 | 7,938,588 | 1,959,424 | 1.96 MB initialised, **5.98 MB BSS** |
| `.rsrc` | 0xB43000 | 2,400 | 2,560 | icon |

Imports: KERNEL32 (97), USER32 (25), WINMM (23, MIDI streams + timers),
MSACM32 (6), GDI32 (5), ADVAPI32 (5), ole32 (3, ActiveMovie via COM), DSOUND
(2), DDRAW (2), DINPUT (1). **No `MSVCRT.dll`** — the CRT is statically
linked. No exports, no relocations, no debug directory, no CodeView record,
no Rich header.

## 2. The decisive finding: `ff7.exe` is an unoptimised (`/Od`) build

Boss Rally's whole difficulty budget went to VC5 `/O2` codegen: register
colouring walls, x87 scheduling residue, commutative-operand canonicalisation,
inlined helpers, `esp`-relative locals. **None of that applies here.**

Measured over `.text` with a capstone sweep (`tools/analysis/codestyle.py`,
`tools/analysis/reclass.py`; the function census is crude — it splits at internal
jump targets — so the fragment counts are upper bounds, the byte shares are
what matter):

| Property | ff7.exe | BRGlide.dll (calibration) |
|---|---:|---:|
| `push ebp; mov ebp,esp` prologues | 10,304 | 129 |
| Locals addressed via `[ebp±N]` / via `[esp+N]` | 295,962 / 3,228 | 3,682 / 12,629 |
| Bytes in `/Od`-style code (frame pointer, memory-resident locals) | **3,704,571 = 96.4 %** | ~0 % |
| Bytes in optimised-style code (`esp` locals, callee-saved regs) | 63,076 = 1.6 % (362 fragments) | ~100 % |
| Where the optimised bytes are | 37 KB at 0x401000–0x421000, 22.6 KB at 0x7A1000–end, ~2 KB elsewhere | |
| x87 instructions / all instructions | 2.2 % | 10.1 % |
| C++ EH frames (`push -1 … fs:[0]`) | 0–52 | 80 (20 % of `.text`) |
| RTTI type descriptors (`.?AV`) | 0 | 0 |
| MMX instructions | 7 (`emms` ×3, software renderer) | 0 |

A representative function (0x52D941) reads exactly like the source:

```
mov  word ptr [ebp-0x18], 0        ; for (short i = 0;
jmp  L
loop: mov ax,[ebp-0x18]; add ax,1; mov [ebp-0x18],ax   ;  i++)
L:   movsx ecx,[ebp-0x18]; cmp ecx,0x50; jge done      ;  i < 0x50
     movsx edx,[ebp-0x18]; mov word ptr [edx*2+0xB4FB38],0   ; a[i]=0
```

Every local lives in its own stack slot, every statement reloads from memory,
widths and signedness are spelled out by `movsx`/`movzx`/`mov word`, the
compiler's scratch registers rotate `eax/ecx/edx` in a fixed pattern, floats
are `fld`/`fstp` per statement. **This is the codegen class the Boss Rally
sweep already handles with its `/Od` variant, and it is the class that has no
register-allocation wall.** The 1,415 "no frame pointer" fragments are almost
all mid-function pieces of `/Od` functions; the genuinely optimised code is
the statically linked CRT at both ends of `.text` (about 60 KB — reproduce by
linking, exactly as Boss Rally fences its CRT via `fenced.csv`).

The optimised 1.6 % also carries `ff7dll.dll`'s sibling risk: that DLL is
linker 4.20, so Eidos' tools side used VC 4.2. Nothing in `ff7.exe`'s game
code looks non-VC5, but the CRT/lib tail should be scored against both VC5
SP3 and VC4.2 before it is fenced, using the control-set method from the
`msvc-version` note.

## 3. Compiler

Linker version **5.10** in all three VC5 binaries ⇒ **Visual C++ 5.0 with
Service Pack 3** (RTM links as 5.00; Boss Rally's binaries are 5.00). Boss
Rally already stages both (`tools/msvc5`, `tools/msvc5sp3`) and proved them
byte-identical on 63/64 `/O2` functions; at `/Od` the two code generators
should be indistinguishable, but this must be settled the same way — a
control set, never a hard function.

Source files are `.cpp` (all 100 embedded paths), so the C++ front end
(`C1XX`) was used even though the code is C-style (no RTTI, no vtables in the
C++ sense, 0–52 EH frames in 3.8 MB). Boss Rally found that the front end
matters (`vc42-is-the-real-compiler`, "18 spellings × 3 front ends"). **Plan
the tree as C-style C++ compiled through `C1XX` from day one**, with the port
compiled by `clang++`. Do not start in `.c` and convert later.

## 4. What is free here that Boss Rally had to earn

1. **Module map from `__FILE__` strings.** The game's tracking allocator
   (`MEMORY ERROR: … IN FILE %s LINE %d`) passes `__FILE__` at every
   allocation, so 100 source paths survive, referenced from code. That gives
   the source tree layout and, per path, the address range of its object file
   (`tools/analysis/modagg.py`; full list in `tools/analysis/cpp_paths.txt`):

   | Tree | Files | What |
   |---|---:|---|
   | `C:\FF7\Src\main`, `movie`, `Credits` | 5 | entry, ActiveMovie playback, credits |
   | `C:\FF7\src\Battle\…` (`battle3d`, `yama`, `yasui`, `myoshiok`) | 17 | battle engine, per-programmer effect files |
   | `C:\FF7\field\src\ad_*.cpp` | 12 | field engine (backgrounds, tiles, palettes, objects) |
   | `C:\FF7\src\wm` | 2 | world map |
   | `C:\FF7\src\menu\…` | 2 | menus |
   | `C:\FF7\chocobo`, `condor`, `coaster`, `snobo`, `highway` | 12 | minigames (`psxdata*.cpp` = embedded PSX data) |
   | `C:\lib\src\graphics` (+`sw\`) | 26 | the engine library: DirectX/D3D5 renderer, software renderer, matrices, lights, sprites |
   | `C:\lib\src\{file,polygon,sound,mem,thread,list,stack,token,trans,sort,input,movie}` | 24 | library: LGP/file I/O, TIM/RSD/TMD/LMD/ANM loaders, MIDI/DirectSound/ACM, heap tracking |

   Boss Rally had no source paths at all and named 1,400 functions from
   scratch.

2. **Existing address knowledge.** The Qhimm community has fifteen years of
   named addresses for this executable (1.02), and FFNx carries hundreds of
   named `ff7.exe` functions and globals in its headers. Boss Rally's naming
   started from zero.

3. **A large, active sibling decomp as source oracle.** The PSX decomp
   (`Xeeynamo/ff7-decomp`) is at ~25 %, ~980 KB of code recovered, with named
   functions and structs. The PC port shares its source lineage (PSX data
   formats TIM/RSD/TMD/LMD, `psxdata.cpp`, `psxgraph.cpp`). It plays the role
   Top Gear Rally plays for Boss Rally — SOURCE truth for structure, widths,
   arg order — except it is a public, growing C tree rather than a ROM you
   must disassemble yourself. Same caveat as the `tgr-n64-viability` note:
   it removes source uncertainty, never codegen uncertainty (and at `/Od`
   there is little codegen uncertainty to remove).

4. **Prior partial decomps.** `ergonomy-joe/ff7-coaster`, `ff7-worldmap`,
   `ff7-chocobo` are functional (VS2008, non-matching) recreations; they are
   readable drafts, not matches.

5. **Nothing is packed or encrypted.** Assets are `.lgp` archives (format
   long documented), binaries are plain PE.

## 5. Costs and risks

1. **Scale.** 3.84 MB of `.text` against BRGlide's 481 KB (8×). Function
   count is roughly 10,000–11,000 (10,304 prologues; 7,191 distinct direct
   call targets) against BRGlide's ~2,140 (5×). Median function 176 B, p99
   4.7 KB, largest 19.7 KB (0x41FB14 — a 4,745-instruction dispatcher, 0 x87).
   `/Od` code is ~2–3× more verbose than `/O2` for the same source, so the
   *source* volume is perhaps 3–4× Boss Rally's, not 8×.

2. **Globals.** 1.96 MB of initialised `.data` and 5.98 MB of BSS. The
   initialised part is 35 % zeros, ~184 KB of strings, ~150 KB of image
   pointers (dispatch tables), and the rest is binary tables (PSX-derived
   minigame data, lookup tables). A byte-exact *image* needs all of it
   transcribed (bin2c is fine for blobs, but the globals map is tens of
   thousands of symbols). This is the single largest bookkeeping item and
   Boss Rally's `image_build.py` gate does not yet grade `.data`.

3. **Struct recovery is still the real work.** `/Od` makes every field access
   and width explicit, which is far better than `/O2`, but 6 MB of BSS means
   the state model is huge (field engine, battle, menus, world map each have
   their own). The PSX decomp's structs transfer directly for the shared
   engine; the DirectX/renderer library (`C:\lib`) has no PSX twin.

4. **The `/Od` idiom dictionary is thin.** Boss Rally's 6,000-line
   `VC5-IDIOMS.md` is 95 % `/O2` knowledge. `/Od` has its own, smaller set
   (local slot ordering, temporaries for compound expressions, `&&`/`||`
   short-circuit shape, `switch` lowering, `bool` and reference codegen from
   `C1XX`, struct-by-value copies) — but it is far more regular, so
   generators should sweep whole classes rather than one representative each.

5. **Version.** The disc is **1.00**. The modding ecosystem (7th Heaven,
   FFNx, every Qhimm address list) targets **1.02** (Eidos patch). Same
   compiler, same `/Od`; most functions will be byte-identical at shifted
   addresses. Decide the reference binary before extracting bytes; a
   1.00↔1.02 twin table (Boss Rally's `shared.csv` pattern) is cheap to build
   and lets either be the reference. Recommendation: **1.02 if obtainable**,
   for the free naming; otherwise 1.00 now and re-key later.

6. **Small pockets of hand-written code.** The software renderer (`sw.cpp`,
   `z.cpp`) carries a few MMX sequences (7 instructions, 3 `emms`), and
   `/Od` never emits `fistp` without a call, so any bare `fistp`/`fld` runs
   are inline `__asm` — the asm-hybrid mechanism Boss Rally still lacks
   (`BrDlCmdVtx` note). Expect a handful of functions, not a class.

7. **Dead APIs.** DirectDraw/Direct3D 5 execute buffers, ActiveMovie,
   DirectSound/DirectInput 5. Same situation as Boss Rally: the matching build
   targets Win9x; a modern port needs a new backend behind the renderer seam
   the library already has (`dx_rend.cpp` vs `sw.cpp` are two backends of
   one `render.cpp`/`g_drv.cpp` interface).

## 6. Effort estimate

Boss Rally, three weeks, mixed hand + generator work, `/O2`: 1,169
byte-exact / 183 KB, with the remaining 300 KB dominated by wall classes that
cost 40-minute timeboxes per function and sometimes never close. Its measured
`/O2` rate was 5–10 min per int/call-heavy function once a file's context was
loaded, and float functions were the walls.

At `/Od` the per-function cost collapses to transcription plus type recovery:
Ghidra's output is already source-shaped, the x87 code is per-statement, and
there is no colouring residue to chase. Boss Rally's own `/Od` matches landed
on first or second compile. The budget therefore moves from "matching" to
"reading": naming, structs, globals, and volume.

| Workstream | Size | Estimate (solo, full-time-equivalent, at Boss Rally intensity) |
|---|---|---|
| Toolchain: reuse Boss Rally's staged Wine + VC5 SP3, sweep, image gate, corpus | — | days |
| Reference decision + 1.00↔1.02 twin table + function/global maps | ~10.5 k fns, ~40 k globals | 1–2 weeks |
| `/Od` idiom dictionary + generators (Ghidra→C at `/Od`) | — | 1–2 weeks to first bulk sweep |
| Game code, byte-exact (`C:\FF7`, ~2.9 MB) | ~7,500 fns | 2–4 months |
| Library, byte-exact (`C:\lib`, ~0.8 MB) | ~2,500 fns | 1–2 months |
| `.data` reproduction + image gate for data | 1.96 MB | 2–4 weeks, mostly mechanical |
| Static CRT (~60 KB) | fenced, linked | days (same as Boss Rally) |
| `FF7Config.exe`, `cdcheck.exe` | 69 KB | 1–2 weeks |
| Modern port backend (D3D5 execute buffers → Metal/Vulkan) | new code | separate project |

Roughly **4–8 months** to a complete byte-exact `ff7.exe` at Boss Rally's
working intensity, versus Boss Rally's projected 800–2,000 hours for a binary
one eighth the size. Per byte, this is the cheaper target by a wide margin;
in absolute terms it is 2–3× the total work because of volume.

## 7. Verdict

**Viable, and structurally easier than Boss Rally per function.** The one
fact that dominates is that `ff7.exe` was shipped unoptimised: 96.4 % of
`.text` is `/Od` code, which is the class Boss Rally's method already matches
without walls. Add a surviving module map, a 25 %-done PSX decomp as source
oracle, a documented compiler (VC5 SP3, already staged in `brally/tools/`),
and a modding community that has named much of the binary, and the unknowns
are volume and data, not codegen.

What to do first, in order:

1. Pick the reference (1.02 preferred), extract `.text` bytes and build the
   function map; run Boss Rally's `refcheck`-style guard so nobody keys the
   corpus to the wrong version.
2. Score a 60-function control set under VC5 RTM, VC5 SP3 and VC4.2 at `/Od`
   before believing "SP3". Score the CRT tail separately.
3. Start the tree as `.cpp` through `C1XX`; port arm is `clang++`.
4. Seed names from the `__FILE__` map, FFNx headers and the PSX decomp
   before any hand matching.
5. Extend the image gate to `.data` on day one — the largest thing Boss
   Rally's gate does not check is the largest thing here.

## Sources

- Boss Rally decomp: `../../strutb/brally/` (`README.md`,
  `DECOMP_VIABILITY.md`, `docs/VC5-IDIOMS.md`, its notes `msvc-version`,
  `vc42-is-the-real-compiler`, `cxx-eh-frame-wall`, `tgr-n64-viability`,
  `residue-retriage-2026-08-28`, `generator-compounding-reality`).
- [Xeeynamo/ff7-decomp](https://github.com/Xeeynamo/ff7-decomp) and its
  [decomp.dev progress page](https://decomp.dev/Xeeynamo/ff7-decomp) (PSX, ~25 %).
- [Drahsid/ffvii](https://github.com/Drahsid/ffvii) (PSX, earlier effort).
- [ergonomy-joe/ff7-coaster](https://github.com/ergonomy-joe/ff7-coaster),
  `ff7-worldmap`, `ff7-chocobo` (PC, functional non-matching recreations).
- [FFNx](https://github.com/julianxhokaxhiu/FFNx) (named 1.02/Steam addresses).
- Qhimm forums: [Memory Addresses (FF7 1.02)](https://forums.qhimm.com/index.php?topic=12914.0),
  [FF7 1.02 exe](https://forums.qhimm.com/index.php?topic=7215.0),
  [Full source code reversing project?](https://forums.qhimm.com/index.php?topic=16507.0).
