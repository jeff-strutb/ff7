#!/usr/bin/env python3
"""How good the drafts are: a fixed sample over all areas and sizes, each routine compiled on its own.

    python3 psx/tools/lift/measure.py [AREA...] [--out DIR] [--each N]

--out keeps the drafts and their differences. The classes say how a draft that is not exact differs:
registers (the same instructions), order (the same instructions in another order), size, compile, lift.
"""
import collections
import multiprocessing
import os
import re
import sys
import zlib

sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
import codemap  # noqa: E402
import facts  # noqa: E402
import grade  # noqa: E402
import lift  # noqa: E402
import lots  # noqa: E402
import mips  # noqa: E402
import rom  # noqa: E402

AREAS = ('main', 'battle', 'field', 'world', 'mini', 'menu', 'magic')


def sample(each):
    first = lots.first_of_shape()
    by = collections.defaultdict(list)
    for f in codemap.load():
        if not f.lib and first[f.seg, f.va] is f:
            by[rom.BY[f.seg].group].append(f)
    keep = sorted({f.seg for f in by['magic']}, key=lambda s: zlib.crc32(s.encode()))[:24]
    by['magic'] = [f for f in by['magic'] if f.seg in keep]
    out = []
    for a in AREAS:
        l = sorted(by[a], key=lambda f: (f.size, f.seg, f.va))
        n = min(each, len(l))
        out += [(a, l[(2 * k + 1) * len(l) // (2 * n)]) for k in range(n)]
    return out


def kind(r):
    m = lambda ws: [mips.decode(w).m for w in ws if w]
    a, b = m(r['theirs']), m(r['ours'])
    if a == b:
        return 'registers'
    if collections.Counter(a) == collections.Counter(b):
        return 'order'
    d = sum((collections.Counter(a) - collections.Counter(b)).values()) + sum((collections.Counter(b) - collections.Counter(a)).values())
    return 'few' if d <= 6 else 'many'


def job(x):
    seg, vas, out = x
    rows = []
    file, bad = lift.program(seg)
    bad = {f.va: e for f, e in bad}
    d = os.path.join(out, seg)
    os.makedirs(d, exist_ok=True)
    for va in vas:
        f = codemap.get(seg, va)
        if va in bad:
            rows.append((seg, va, f.size, 'lift', 0, repr(bad[va])))
            continue
        p = os.path.join(d, '%08X.c' % va)
        try:
            t = file.text({va})
        except Exception as e:
            rows.append((seg, va, f.size, 'lift', 0, repr(e)))
            continue
        open(p, 'w').write(t)
        rs, err = grade.run(p)
        r = rs[0]
        if r['status'] in ('EXACT', 'DIFF', 'SIZE'):
            k = 'exact' if r['status'] == 'EXACT' else kind(r['r'])
            if k != 'exact':
                open(p[:-2] + '.diff', 'w').write('\n'.join(grade.diff(r['r'], va, grade.sym.table(), seg)))
            elif os.path.exists(p[:-2] + '.diff'):
                os.remove(p[:-2] + '.diff')
            rows.append((seg, va, f.size, k, file.marks, '%s of %s %s' % (r['different'], r['words'], r['note'][:90])))
        else:
            rows.append((seg, va, f.size, 'compile', file.marks, ' '.join((err or r['note']).split('\n')[:2])[:200].replace(p, '')))
    return rows


def main():
    a = sys.argv[1:]
    out, each = os.path.join(rom.BUILD, 'scratch', 'lift', 'sample'), 43
    if '--out' in a:
        k = a.index('--out')
        out = a[k + 1]
        del a[k:k + 2]
    if '--each' in a:
        k = a.index('--each')
        each = int(a[k + 1])
        del a[k:k + 2]
    got = [(x, f) for x, f in sample(each) if not a or x in a]
    F = facts.Facts()
    F.seg('main'), F.seg('battle')
    by = collections.defaultdict(list)
    for _, f in got:
        by[f.seg].append(f.va)
    area = {f.seg: x for x, f in got}
    jobs = sorted(((s, v, out) for s, v in by.items()), key=lambda x: -len(codemap.of(x[0])))
    with multiprocessing.get_context('fork').Pool(4) as p:
        rows = [r for l in p.imap_unordered(job, jobs) for r in l]
    rows.sort()
    with open(os.path.join(out, 'result.txt'), 'w') as h:
        for r in rows:
            h.write('%-10s %08X %6d %-9s %2d %s\n' % r)
    print('%-8s %8s %8s %8s %8s %7s  %s' % ('area', 'routines', 'exact', 'bytes', 'exact', 'compile', 'classes by bytes'))
    for x in AREAS + ('all',):
        l = [r for r in rows if x == 'all' or area[r[0]] == x]
        if not l:
            continue
        b, c = sum(r[2] for r in l), collections.Counter()
        for r in l:
            c[r[3]] += r[2]
        e = [r for r in l if r[3] == 'exact']
        ok = [r for r in l if r[3] not in ('compile', 'lift')]
        print('%-8s %8d %7.1f%% %8d %7.1f%% %6.1f%%  %s  markers %d' % (x, len(l), 100 * len(e) / len(l), b, 100 * sum(r[2] for r in e) / b, 100 * len(ok) / len(l), ' '.join('%s:%d' % z for z in c.most_common() if z[0] != 'exact'), sum(r[4] for r in l)))


if __name__ == '__main__':
    main()
