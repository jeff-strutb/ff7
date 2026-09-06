"""Predict the VC5 SP3 /Od stack-frame layout for a set of named C locals, and
search for names that reproduce a required layout.

Under /Od, VC5's C1XX front end hands function-scope locals to the code
generator by walking its symbol hash table, so a local's stack slot depends on
its NAME, not its declaration order (see docs/IDIOMS-OD.md and tools/c1hash.py).

Model (calibrated byte-exact against 0x0041FB14 RunActorScript):
  - order locals by (bucket asc, later-declaration-first) -- c1hash.frame_order;
  - assign slots in that order, cumulative by size, nearest ebp first, so the
    i-th walked local of running size S sits at ebp-S.
Sizes are the C sizeof of each local (4 for int/ptr, 2 for short, N for arrays
and structs). Alignment inside the /Od frame is by declared size for scalars up
to 4; the running offset is the plain cumulative sum, which reproduces RAS.

Compiler temporaries (switch selectors, deferred post-increments, CONCAT
spills) are appended by the code generator after the named locals in order of
occurrence; they are not modelled here -- name only the source-level locals.

usage:
  python3 tools/framelayout.py --selftest
  python3 tools/framelayout.py predict  name:size ...        # show offsets
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c1hash import bucket, frame_order


def predict(decl):
    """decl: list of (name, size). Returns {name: offset} with offset the
    positive distance below ebp (ebp-offset)."""
    order = frame_order([n for n, _ in decl])
    size = {n: s for n, s in decl}
    off = 0
    out = {}
    for n in order:
        off += size[n]
        out[n] = off
    return out


def selftest():
    # RunActorScript 0x0041FB14, proven byte-exact 2026-09-05.
    ras = [('pdat', 4), ('unit', 4), ('t', 4), ('tmp', 4), ('actx', 4),
           ('cnt', 4), ('pm', 4), ('prio', 4), ('pc', 4), ('pix', 4),
           ('dv', 4), ('cl', 4), ('tx', 4), ('who', 4)]
    want = {'pdat': 0x4, 'unit': 0x8, 'pm': 0xc, 'cnt': 0x10, 'actx': 0x14,
            'tmp': 0x18, 't': 0x1c, 'prio': 0x20, 'pc': 0x24, 'pix': 0x28,
            'dv': 0x2c, 'cl': 0x30, 'who': 0x34, 'tx': 0x38}
    got = predict(ras)
    ok = got == want
    for n, _ in ras:
        flag = '' if got[n] == want[n] else '  <-- MISMATCH'
        print(f"  {n:6s} bucket={bucket(n):2d} want=-{want[n]:#x} got=-{got[n]:#x}{flag}")
    print("SELFTEST", "OK" if ok else "FAILED")
    return ok


if __name__ == '__main__':
    if '--selftest' in sys.argv or (len(sys.argv) > 1 and sys.argv[1] == 'selftest'):
        sys.exit(0 if selftest() else 1)
    if len(sys.argv) > 2 and sys.argv[1] == 'predict':
        decl = []
        for a in sys.argv[2:]:
            n, s = a.split(':')
            decl.append((n, int(s)))
        for n, o in sorted(predict(decl).items(), key=lambda kv: kv[1]):
            print(f"  {n:16s} bucket={bucket(n):2d}  ebp-{o:#x}")
    else:
        print(__doc__)
