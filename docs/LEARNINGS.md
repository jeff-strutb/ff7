# Learnings — FF7 PC viability pass (2026-09-04)

What the Boss Rally decomp taught, applied to `ff7.exe`, and what this pass
added. Companion to `DECOMP_VIABILITY.md` (the full analysis) and `tools/analysis/`
(the scripts). Facts here carry their denominators; re-measure rather than
quote.

## 1. Lessons carried over from Boss Rally (`strutb/brally`)

- **Optimisation level is the cost driver, not size.** Boss Rally's 481 KB
  `/O2` DLL spent most of three weeks on codegen walls: register colouring,
  x87 scheduling residue, commutative-operand canonicalisation, inlined
  helpers. Its own `/Od` matches landed on the first or second compile.
  Screen a new target for optimisation level before anything else.
- **Identify the compiler from the binary, then prove it on a control set.**
  Linker version in the PE header + CRT import style + timestamps give the
  family; a 60-function control set scored under every candidate settles it.
  A wrong compiler produces the *prettiest* region counts (the lost-sync
  trap) — never judge a compiler on a hard function.
- **Reference binary discipline.** Pick one shipped binary as the reference,
  guard it with a refcheck, and key every extracted byte to it. Boss Rally
  made the D3D/Glide mistake twice. Twin tables (`shared.csv`) let other
  builds be read without becoming the reference.
- **Statically linked CRT/MFC is fenced, not decompiled.** Reproduce it by
  linking; record it in a fenced list so the coverage denominator is honest.
- **A sibling implementation is a SOURCE oracle, never a CODEGEN oracle.**
  Top Gear Rally (N64, IDO) resolved widths, arg order and operand order for
  Boss Rally, and did nothing for register walls. Use it for
  structurally-wrong functions only.
- **Generators compound only on homogeneous classes.** Hand-solve one
  representative, verify the class is one repeated shape, then sweep.
  Mixed-cause "classes" swept to ~0.
- **Rank by kind of divergence, not byte-diff count.** Register-blind
  multiset gap separates "wrong code" (take it) from "different colouring"
  (park it). The closest-looking functions are the hardest ones.
- **A match is born in its module with a WHAT-IT-DOES comment**, gated by a
  pre-commit hook and a ratcheting audit. Address-batch files and undescribed
  matches were a 570-function backlog before the gate existed.
- **The image gate is the deliverable.** Per-function matches can still
  collide, overrun or land at the wrong address; assemble the whole image
  and diff it to zero.
- **Every number carries its denominator.** Bytes of `.text`, tagged
  functions, and all known functions are three different counts.

## 2. Method used in this pass (reusable on any Win32 target)

1. Extract binaries from the ISO with `bsdtar` (no mounting needed).
2. `tools/analysis/peinfo.py` — sections, linker version, imports/exports, debug
   directory, prologue and EH counts, string markers (RTTI, `.pdb`, source
   paths, CRT messages).
3. `tools/analysis/codestyle.py` — capstone sweep: frame-pointer share,
   `[ebp]` vs `[esp]` locals, store-then-reload signature, x87 density,
   thiscall/vcall density, size distribution. Run it on a known binary
   (BRGlide.dll) beside the new one for calibration.
4. `tools/analysis/reclass.py` — classify no-frame-pointer fragments by whether
   they still address locals off `ebp` (they are pieces of `/Od` functions)
   or off `esp` (genuinely optimised). This is what turned "80 % frame
   pointers" into "96.4 % `/Od`".
5. `tools/analysis/modmap.py` + `modagg.py` — find every embedded source path,
   find the code that pushes its address, and derive a per-file address
   range. Works whenever a `__FILE__`-tracking allocator or assert survives.
6. `tools/analysis/datamap.py` — composition of `.data` (zeros, strings, image
   pointers) to size the data-reproduction job.
7. Web check for prior art before estimating (PSX decomp, functional
   recreations, community address maps).

Gotchas hit: `awk` on macOS has no `strtonum` (use Python); zsh treats a
leading `=` in `echo ===` as a command lookup; capstone lives only in the
brally `.venv`.

## 3. What this pass established about `ff7.exe`

- Disc `reference/FF7INSTALL.iso` = US retail install CD; `ff7.exe` is
  **1.00** (1998-06-02, 5,820,416 B). The modding world targets **1.02**.
- **VC5 SP3** (linker 5.10) for `ff7.exe`, `FF7Config.exe`, `cdcheck.exe`;
  `ff7dll.dll` is VC 4.2 (installer helper, out of scope).
- **96.4 % of `.text` (3,704,571 / 3,843,584 B) is `/Od` code.** The
  optimised remainder (~63 KB) is the static CRT at both ends of `.text`.
- ~10,500 functions (10,304 prologues; 7,191 direct call targets), median
  176 B, largest 19.7 KB. No RTTI, ~0 C++ EH frames, 7 MMX instructions.
- 100 `.cpp` source paths survive with per-file address ranges
  (`tools/analysis/cpp_paths.txt`). Source is `.cpp` → compile the tree through
  VC5's C++ front end.
- `.data`: 1.96 MB initialised (35 % zeros, ~184 KB strings, ~150 KB image
  pointers) + 5.98 MB BSS. String literals are in `.data` (no `/GF`).
- Oracles available: PSX decomp (`Xeeynamo/ff7-decomp`, ~25 %), FFNx and
  Qhimm address maps (1.02), ergonomy-joe's functional recreations.
- Estimate: 4–8 months at Boss Rally intensity for a complete byte-exact
  `ff7.exe`; cheaper per byte than Boss Rally, larger in total.

## 4. What is genuinely new versus Boss Rally, if this proceeds

- The idiom dictionary must be rebuilt for `/Od` (slot ordering, temporaries,
  short-circuit shape, `C1XX` bool/reference codegen). Expect it to be small
  and regular — generators should sweep whole classes.
- The image gate must grade `.data`, which Boss Rally's does not.
- Reference choice (1.00 vs 1.02) must be made before the first byte is
  extracted; build the twin table either way.
- Inline-asm hybrid (a bare `fistp` or MMX run is never `/Od` output) is
  still an open mechanism in the Boss Rally tree.

## 5. PoC result (2026-09-05): the largest function is byte-exact

`src/battle/battle.cpp` recompiles `ff7.exe` 0x41FB14 (19,686 B, 4,745
instructions, 114-opcode battle script interpreter) plus its jump tables to
identical bytes under VC5 SP3 `/Od`; all 157 external symbols resolve to one
consistent original address. Details and the proven `/Od` idioms are in
`docs/POC-0x41FB14.md`. Two lessons matter beyond this function:

- **`/Od` frame slots are ordered by a hash of the local's NAME**, not by
  declaration order: `h = (h<<2) + (h>>4) + c` per char, bucket
  `(h ^ h>>16) & 15`, walked ascending, later declaration first within a
  bucket. Any tree for this binary needs a name-picking oracle
  (`tools/c1hash.py`) or every function's frame is wrong by construction.
- **Case-body order comes from the jump tables, not from Ghidra**, which sorts
  cases by value. Recover the order before transcribing or the bytes cannot
  line up.

Cost: one Ghidra draft, one transcription pass, 14 compile-and-score rounds
of about five seconds each. No register-allocation or scheduling residue
appeared at any point, as predicted in section 3.
