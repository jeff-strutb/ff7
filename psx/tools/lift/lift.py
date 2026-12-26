#!/usr/bin/env python3
"""Turn a routine's code into a C draft that compiles.

    python3 psx/tools/lift/lift.py SEGMENT VA... > file.c      these routines
    python3 psx/tools/lift/lift.py SEGMENT all > file.c        every routine of a program
    python3 psx/tools/lift/lift.py --lot LOT > file.c          a lot of one program
    python3 psx/tools/lift/lift.py --lot LOT --out DIR         one file for each program of the lot

Routines a tool copies from another place are left out of a lot (--all keeps them). See psx/docs/LIFTER.md.
"""
import os
import sys

sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
import codemap  # noqa: E402
import emit  # noqa: E402
import facts  # noqa: E402
import rom  # noqa: E402


def program(seg, F=None):
    """-> (the file object with every routine of the program in it, [(routine, error)]): types are drawn from all of them"""
    F = F or facts.Facts()
    for turn in range(3):
        file, bad = emit.File(seg, F), []
        for f in codemap.of(seg):
            if f.lib:
                continue
            try:
                file.add(emit.Routine(file, f))
            except Exception as e:
                bad.append((f, e))
        t, go = F.seg(seg), False                        # a result somebody uses, from a routine thought to give none
        for r in file.routines:
            for v in r.m.live:
                if v.o == 'ret' and v.x.x in t and not t[v.x.x][2] and rom.where(seg, v.x.x) == seg:
                    t[v.x.x][2] = go = True
        if not go:
            break
    return file, bad


def draft(seg, fs, F=None):
    """-> (the file's text, its markers, [(routine, error)])"""
    file, bad = program(seg, F)
    want = {f.va for f in fs}
    return file.text(want), file.marks, [x for x in bad if x[0].va in want]


def main():
    a = sys.argv[1:]
    out = None
    keep = '--all' in a
    a = [x for x in a if x != '--all']
    if '--out' in a:
        k = a.index('--out')
        out = a[k + 1]
        del a[k:k + 2]
    if a[:1] == ['--lot']:
        import lots
        first = {} if keep else lots.first_of_shape()
        by = {}
        for f in lots.routines(a[1]):
            if keep or first[f.seg, f.va] is f or first[f.seg, f.va].seg == f.seg:
                by.setdefault(f.seg, []).append(f)
        if len(by) > 1 and not out:
            sys.exit('the lot has %d programs: give --out DIR' % len(by))
    elif len(a) > 1:
        by = {a[0]: [f for f in codemap.of(a[0]) if not f.lib] if a[1] == 'all' else [codemap.get(a[0], int(x, 16)) for x in a[1:]]}
        if None in by[a[0]]:
            sys.exit('no routine starts at one of these addresses')
    else:
        sys.exit(__doc__)
    F, fail = facts.Facts(), 0
    for seg, fs in by.items():
        t, marks, bad = draft(seg, fs, F)
        if out:
            os.makedirs(out, exist_ok=True)
            open(os.path.join(out, seg + '.c'), 'w').write(t)
        else:
            sys.stdout.write(t)
        for f, e in bad:
            print('%s %08X: not lifted: %s: %s' % (f.seg, f.va, type(e).__name__, e), file=sys.stderr)
        print('%s: %d routines, %d markers' % (seg, len(fs) - len(bad), marks), file=sys.stderr)
        fail += len(bad)
    return bool(fail)


if __name__ == '__main__':
    sys.exit(main())
