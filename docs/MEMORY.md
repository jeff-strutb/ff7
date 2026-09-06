# Memory index

Read `docs/IDIOMS-OD.md` before matching any function. Query the sweep for
coverage counts; do not trust a number in prose.

## State (2026-09-06)

- **21 byte-exact functions / 20,913 B / 0.544 % of `.text`**, all in
  `src/battle/battle.cpp`. RunActorScript 0x41FB14 plus 20 leaf functions matched
  2026-09-06 (setters, predicates, queue/resource helpers, bit-test dispatch).
  `config/functions.csv` maps all 21.
- **Leaf-harvest limits reached** in the battle module. Remaining classes need
  bigger investments: (a) large functions fnlist over-splits at internal jump
  targets (0x424abb, 0x41c02b, 0x4279dc all continue past their fnlist size --
  always confirm the exit/jge target is an epilogue); (b) ~21 functions access
  g_effA/g_effB/g_effC at a negative offset before the pinned base (0xbe4520 /
  0xbecdc8 / 0xbeda50) -- needs a struct rebase that also touches RunActorScript;
  (c) inline `rep stosd` (0x41cc22) cannot come from a plain memset at /Od;
  (d) multi-local functions need c1hash slot-name fitting (tools/c1hash.py
  frame_order, but /Od may drop unreferenced locals -- verify sub esp size).
- Toolchain: symlinked from `../brally` (`tools/wine`, `tools/msvc5sp3`,
  `.venv`). `tools/match_sweep.py` compiles with `/Od /W3 /I include`.
- Reference: 1.00 from the install CD. 1.02 not on hand.

## Open leads

- **Function map.** ~10,500 functions; `tools/analysis/codestyle.py`'s
  call-target census (7,191 direct targets) plus prologue scan (10,304) is the
  seed. Build `config/functions.csv` from a Ghidra export (size + next-function
  boundary) rather than by hand.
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
