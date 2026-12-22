# Which `ff7.exe` we match, and why: 1.00 vs 1.02

**The decomp target is retail 1.00** (`orig/ff7.exe`, MD5
`e1a6875b37540d616d34f14102d9c2fc`, extracted from `reference/FF7INSTALL.iso`).
This file records why, so the question doesn't get reopened every time someone
notices the modding scene runs 1.02.

A bit-exact decomp can only ever match **one** binary: the source must compile
to bytes identical to a specific build, and no two builds are byte-identical.
"99.99 % the same" is not a thing here, a single differing byte makes it a
separate target with its own addresses and its own relocation table.

## The two builds, measured

Both files parsed from their PE headers; `.text` overlap sampled directly.

| | 1.00 (`orig/ff7.exe`) | 1.02 (`reference/ff7102zx/ff7.exe`) |
|---|---|---|
| MD5 | `e1a6875b37540d616d34f14102d9c2fc` | `6878780ef624e65cca0bcc5e6fd68d88` |
| File size | 5,820,416 B | 5,882,880 B |
| Build stamp | 1998-06-02 21:05:52 | 1998-09-15 18:14:07 (**+3.5 months**) |
| Linker | 5.10 (VC5 SP3) | 5.10 (VC5 SP3) |
| Image base | 0x400000 | 0x400000 |
| Entry (RVA) | 0xb6a0 | 0xb6e0 |
| `.text` VSize | 0x3aa535 (3,843,381 B) | 0x3b4635 (3,884,597 B): **+41,216 B, +1.07 %** |
| `.rdata` VA | 0x3ac000 | 0x3b6000 (**+0xA000**) |
| `.data` VA | 0x3b0000 | 0x3ba000 (**+0xA000**) |

## What this means

**1.02 is a full recompile from changed source, not a binary patch.** `.text`
gained 41 KB of code and the build stamp is 3.5 months later. Because `.text`
grew, `.rdata` and `.data` slid down 0xA000 (40,960 B = 10 pages), so **every
global's absolute address changed**, which relocates essentially every
function in the image. That is the dominant source of raw byte difference
between the files; a naive `cmp -l` reports ~91 % of bytes differing, which is
an artifact of the shift, not a measure of how much code changed.

**Same source, recompiled, the instruction streams stay close.** Sampling
non-overlapping windows of 1.00's `.text` and searching for them verbatim
anywhere in 1.02's `.text`:

- **39.5 %** of 24-byte windows survive verbatim,
- **55.4 %** of 12-byte windows survive verbatim,

*despite* every absolute address having moved (a window straddling any global
ref cannot match). The surviving fraction is high enough to confirm 1.02 is the
same source tree recompiled, with real but localized code changes on top.

**1.02 is still `/Od`.** Its prologues carry the same unoptimised idiom
(`sub esp,imm; push esi; xor eax,eax; mov al,[abs]`, no register allocation,
locals spilled to the frame immediately). So 1.02 *would* be a viable `/Od`
target on its own, it is simply a **different** target, not a better one.

Concrete illustration: our one matched function, `RunActorScript`
(1.00 `0x41FB14`), does not appear even **16 bytes** verbatim in 1.02. Its
third instruction is `mov al,[0xDB5424]`, an absolute data reference whose
target moved with the section shift. Nothing is wrong; the function is just
relocated (and possibly edited).

## Why 1.00 is the target

1. **Provenance.** 1.00 is on the pinned retail ISO, MD5-verified by
   `setup.sh`, MAME-standard chain of custody. The 1.02 file here is a
   repacked community patch (`ff7102zx`) with no comparable provenance.
2. **1.02 buys the decomp nothing.** Matching and porting are decoupled,
   `ports/` targets whatever platform you like regardless of which exe the
   source is byte-matched against. 1.02 only matters as *what players run*, and
   that is a distribution concern, not a matching one.
3. **Cross-version remapping is cheap and comes later.** Because the two builds
   are the same source, mapping a function already matched against 1.00 onto its
   1.02 address is a mechanical relocation-diff, not a re-match. You do not need
   to decompile against 1.02 to support the 1.02 modding ecosystem.

## Rule

The 1.02 exe stays in `reference/` **only** as a diff artifact (for eventual
1.00→1.02 address remapping). No bytes and no source ever cross between the two
builds, matching is against 1.00 exclusively ([STANDARD.md](STANDARD.md)). If the
reference build is ever changed deliberately, it is changed *here first* and
everything is re-extracted; the two are never mixed.
