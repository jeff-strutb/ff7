# Memory index

Read `docs/IDIOMS-OD.md` before matching any function. Query the sweep for
coverage counts; do not trust a number in prose.

## State (2026-09-06)

- **30 byte-exact functions / 21,950 B / 0.571 % of `.text`**, all in
  `src/battle/battle.cpp`. RunActorScript 0x41FB14 plus 29 leaf/slot functions
  matched 2026-09-06 (setters, predicates, queue/resource helpers, bit-test
  dispatch, effC/effA countdown-slot lifecycle). `config/functions.csv` maps all 30.
- **eff-struct rebase DONE.** g_effA/g_effB/g_effC now based at their true starts
  (0xbe4520 / 0xbecdc8 / 0xbeda50) with leading fm4/fm2 fields; f0 kept at its
  original address so RunActorScript is byte-unchanged. This unlocked the negative-
  offset slot functions (the g_eff*[i]-4/-2 status half-word writes).
- **Remaining battle negoffset (larger, mostly with locals):** 0x425800(1177),
  0x425c99(310), 0x425dcf(224), 0x4260aa(1573), 0x4268b1(229), 0x426996(629),
  0x426d53(373), 0x426ec8(390), 0x42704e(703), 0x42730d(793), 0x42779a(225).
  0x4266cf uses a VC5 bitfield (`or ch,1` on a loaded dword) -- deferred.
- **Other blockers:** (a) fnlist over-splits large functions at internal jump
  targets (0x424abb, 0x41c02b, 0x4279dc continue past their fnlist size -- always
  confirm the exit/jge target is an epilogue; prefer the Ghidra dump for sizes);
  (b) inline `rep stosd` (0x41cc22) cannot come from a plain memset at /Od;
  (c) multi-local functions need c1hash slot-name fitting (tools/c1hash.py
  frame_order; `-=` compound stays 16-bit, `=x-1` promotes -- see IDIOMS-OD).
- Toolchain: symlinked from `../brally` (`tools/wine`, `tools/msvc5sp3`,
  `.venv`). `tools/match_sweep.py` compiles with `/Od /W3 /I include`.
- Reference: 1.00 from the install CD (`orig/ff7.exe`). **1.02 IS on hand** at
  `reference/ff7102zx/ff7.exe` (gitignored) -- used for the twin table below.

## Module attribution (SOLVED for named functions, 2026-09-06)

`tools/twin_attribution.py` -> `config/attribution.csv`: 459 1.00 functions with a
correct source module (354 exact-twin, 341 with a real FFNx name), **zero-error**
on the 30-function battle ground truth. Method: structural 1.00<->1.02 twin table
(masked-fingerprint match: zero abs-address + e8/e9 operands; then delta-guided
densify, 1972 pairs) transfers FFNx's named/moduled 1.02 addresses (vendored in
`config/ffnx_1.02_names.csv` from FFNx src/ff7.h) onto 1.00 functions.
- Coverage is bounded by what FFNx named (the meaty functions per module: battle
  210, world 82, menu 76, field 55, chocobo 20, ...), NOT the anonymous leaf tail.
- **Failed approaches (do not retry):** internal-signal attribution (anchor +
  call-graph + adjacency) reaches 84% coverage but is confidently WRONG -- it
  mislabeled 15/30 battle functions as render.cpp. Only __FILE__ self-refs
  (~1010 anchors) and the twin+FFNx map are trustworthy.
- Auto-transcriber PoC: 5 mechanical /Od pattern classes (stubs,
  const/global/param returns, pure passthrough wrappers) match 467/468 = 99.8%
  generate-and-verify -- but these leaf functions are ~unattributable (11/468
  overlap the map), so bulk-landing them cleanly is blocked on naming, not matching.

## Largest-function campaign (started 2026-09-06)

Target: the 5 largest `/Od` functions after RunActorScript, byte-exact.
Ranking is from an **authoritative Ghidra function dump** (`tools/GhidraDumpFuncs.java`
run against an analysed project; do NOT trust the old capstone heuristics -- they
mis-size big functions because inter-function padding is `0xCC` *or* `0x90` and
switch jump-tables derail linear sweep). Ground-truth top of the `/Od` region
(va < 0x770000), code sizes:

| va | code B | module (attribution) |
|----|--------|----------------------|
| 0x0041fb14 | 19686 | battle -- **done** (RAS) |
| 0x00623c98 | 25416 | field/ad_data.cpp (high conf) -- **#1, in progress** |
| 0x006c7e80 | 21440 | menu region (fuzzy -- firm up before matching) |
| 0x00710c63 | 14064 | menu/English/loadmenu.cpp? (fuzzy) |
| 0x00706fba | 13858 | menu/English/loadmenu.cpp? (fuzzy) |
| 0x006a805c | 11016 | TBD |

0x623c98: no switch (29 while-loops), 11 direct callees + 1 IAT import
(`call [0x7ac204]`), zero stack args (`void f(void)`), 364-byte frame
(`sub esp,0x16c`). The `ebp-0xc0..ebp-0x170` region is one address-taken
struct/buffer passed to FUN_0064996a (Ghidra mis-models it as scalars).
Frame naming solved with `tools/framelayout.py` (calibrated byte-exact to RAS:
order by c1hash bucket asc, later-decl-first, cumulative by sizeof).

## Open leads

- **Function map: RESOLVED.** `tools/GhidraDumpFuncs.java` dumps every function
  (va,size,name) from an analysed Ghidra project; `tools/GhidraOne.java`
  decompiles a VA list. Ghidra size = code only (excludes trailing jump tables,
  as with RAS 19686 vs 20342 full); recover `end` separately for switch functions.
- **Names from the surviving source paths.** `tools/analysis/cpp_paths.txt`
  gives per-file address ranges; FFNx and the Qhimm 1.02 address lists give
  names once a 1.00↔1.02 twin table exists.
- **The 54 callees of 0x41FB14** are already prototyped in
  `include/battle_fns.h` with exact argument widths; they are the natural next
  batch (all in the battle module, 0x424ABB..0x43A000 and a few library
  helpers).
- **Globals map.** `include/ff7_globals.h` records 100+ addresses with
  proven widths; `g_actors` stride 0x1AEC base 0xBD2828 is inferred from
  consistency, not proven.
- **`.data` gate** does not exist yet; needed before any image-level claim.
- **PSX oracle.** `reference/` has disc 1; `Xeeynamo/ff7-decomp` names the
  battle engine — use it for struct fields and argument meaning, never for
  codegen.

## Notes

- [Viability analysis](DECOMP_VIABILITY.md) — why this is an `/Od` binary and what that costs.
- [Learnings](LEARNINGS.md) — lessons carried from Boss Rally, the measurement method, the PoC result.
- [/Od idiom dictionary](IDIOMS-OD.md) — proven construct→bytes mappings; add every new one.
- [PoC write-up 0x41FB14](POC-0x41FB14.md) — how the first function was matched.
