# tools/analysis — the viability measurements

One-off scripts behind `docs/DECOMP_VIABILITY.md`. Run from the repo root
with `.venv/bin/python` (capstone) after `sh setup.sh` has produced `orig/ff7.exe`.

- `peinfo.py <pe...>` — sections, linker version, imports, debug dir, prologue/EH counts, string markers.
- `codestyle.py <pe> <label>` — capstone sweep: frame-pointer share, `[ebp]` vs `[esp]` locals, x87 density, size distribution.
- `modmap.py` — function census + per-source-path address ranges (writes `fnlist.json`); `modagg.py` aggregates its output.
- `reclass.py` — classifies no-frame-pointer fragments as `/Od` pieces vs genuinely optimised code (needs `fnlist.json`).
- `datamap.py` — composition of `.data`.
- `cpp_paths.txt` — the 100 surviving source paths (module map input).

`modagg.py` and `reclass.py` were written against a scratch layout and read
`modmap.py`'s printed output / `fnlist.json`; they are kept for the record,
not as a pipeline.
