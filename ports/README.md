# ports/ — derived platform layers (NOT byte-matched)

The repo root is the decomp: the master source, verified byte-exact against
the shipped 1998 `ff7.exe` with the original compiler (`src/`, `include/`,
`config/`, `tools/`). A **port** takes that master and supplies a new platform
layer (a modern renderer in place of DirectDraw/Direct3D 5, modern audio in
place of DirectSound/MIDI streams, a modern OS in place of Win9x). Port code
is written fresh, is **not** byte-matched, carries no `@implements` tag, and
is invisible to the match tooling.

Nothing lives here yet. The seam the original already has — the engine
library's renderer interface (`render.cpp` / `g_drv.cpp` over `dx_*.cpp` and
the software renderer `sw/`, per the surviving source paths) — is where a
port backend attaches.
