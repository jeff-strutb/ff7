"""Find C local NAMES that reproduce a required /Od stack-frame layout.

Companion to framelayout.py (the forward model, calibrated to RunActorScript).
Given the target slots -- the source-level locals in ascending ebp-offset with
their sizeof -- emit a declaration list whose VC5 /Od frame layout is exactly
those offsets.

Method: /Od walks locals by (c1hash bucket asc, later-declaration-first) and
assigns slots cumulatively by size (framelayout.predict). If every name shares
ONE bucket, walk order is just reverse declaration order, so declaring the
locals in DESCENDING-offset order places the smallest-offset local nearest ebp.
The bucket is invisible in the emitted bytes -- only the resulting offsets are --
so a single-bucket name set reproduces any gap-free packed frame. Names are
drawn from a generated pool in that bucket; rename later (keeping the bucket)
for readability.

Slots must be contiguous/packed (no gaps): offset[i] == sum(size[0..i]).

usage:
  python3 tools/framefit.py --selftest
  # give ascending (offset:size) pairs; prints the C declaration order + names
  python3 tools/framefit.py 4:4 8:4 c:4 ... 4c:16 ...
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c1hash import bucket
from framelayout import predict


def name_pool(b, count, maxlen=6):
    """Generate `count` distinct identifiers whose c1hash bucket == b."""
    import itertools, string
    alpha = string.ascii_lowercase
    out = []
    # try increasing lengths of a base 'v' + suffix; keep readable-ish
    for L in range(2, maxlen + 1):
        for combo in itertools.product(alpha, repeat=L - 1):
            nm = 'v' + ''.join(combo)
            if bucket(nm) == b:
                out.append(nm)
                if len(out) >= count:
                    return out
    raise SystemExit(f"pool exhausted for bucket {b}")


def fit(slots):
    """slots: list of (offset, size) ascending by offset, packed. Returns
    (decl_order, mapping) where decl_order is the C declaration order (names)
    and mapping is name->(offset,size)."""
    # verify packed
    run = 0
    for off, sz in slots:
        run += sz
        assert run == off, f"slots not packed at -{off:#x} (cumulative {run:#x})"
    b = 7  # any bucket; 7 has a dense pool
    names = name_pool(b, len(slots))
    # ascending-offset slot i gets names[i]; declare in descending offset order
    decl = [(names[i], slots[i][1]) for i in range(len(slots))][::-1]
    got = predict(decl)
    mapping = {names[i]: slots[i] for i in range(len(slots))}
    # validate
    for nm, (off, sz) in mapping.items():
        assert got[nm] == off, f"{nm}: want -{off:#x} got -{got[nm]:#x}"
    return decl, mapping


def selftest():
    # RAS-like: 14 packed 4-byte slots 0x4..0x38
    slots = [(o, 4) for o in range(4, 4 + 14 * 4, 4)]
    decl, mapping = fit(slots)
    inv = {v[0]: k for k, v in mapping.items()}
    print("target offsets:", [f"-{o:#x}" for o, _ in slots])
    print("decl order (nearest-ebp last):", [n for n, _ in decl])
    got = predict(decl)
    ok = all(got[inv[o]] == o for o, _ in slots)
    print("SELFTEST", "OK" if ok else "FAILED")
    return ok


if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] == '--selftest':
        sys.exit(0 if selftest() else 1)
    if len(sys.argv) > 1:
        slots = []
        for a in sys.argv[1:]:
            o, s = a.split(':')
            slots.append((int(o, 16), int(s)))
        slots.sort()
        decl, mapping = fit(slots)
        print("// declare in this order (C source order):")
        for nm, sz in decl:
            off = mapping[nm][0]
            print(f"  /* ebp-{off:#x} */  size {sz}  {nm}")
    else:
        print(__doc__)
