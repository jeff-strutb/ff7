#!/usr/bin/env python3
"""Find where everything of the American release lies in the Japanese one.

    python3 psx/tools/carry.py            write psx/config/jp/addresses.csv and library_ranges.csv
    python3 psx/tools/carry.py --list     also print the routines that differ, and the names without a place

Both releases are made from one source, and most routines differ in nothing but the addresses in them. So:

  1. The routines of each program are lined up in order: first those that are the same with the addresses masked out,
     then, between them, the ones most alike, then those that the same place of a caller or of a table names.
  2. Where the code of a pair agrees, the address that one side forms is the address the other side forms.
  3. A name that no code reaches directly moves as far as its neighbours, when those before and behind it agree.

psx/config/jp/own.d/*.csv (segment,us,jp,why) say what that cannot find; they go before everything else.
"""
import bisect
import collections
import csv
import difflib
import glob
import multiprocessing
import os
import pickle
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codemap  # noqa: E402
import mips  # noqa: E402
import rom  # noqa: E402

GP = {'us': 0x80062D44, 'jp': 0x80062B94}
JP = os.path.join(rom.CONFIG_US, 'jp')
TOKEN = re.compile(r'^(?:func|D)_([0-9A-F]{8})$')


def dump(path):
    """the routines and the bytes of the release that FF7_RELEASE names"""
    out = {}
    for s in rom.SEGS:
        fs = []
        for f in codemap.of(s.name):
            words, masked, refs = [i.w for i in f.ins], [], dict(f.refs)
            for k, i in enumerate(f.ins):
                w = i.w
                if i.m in ('jal', 'j'):
                    w &= 0xfc000000
                    if i.m == 'jal':
                        refs[k] = i.target
                elif k in f.refs or k in f.his:
                    w &= 0xffff0000
                elif i.rs == 28 and (i.m in mips.WIDTH or i.m == 'addiu'):
                    w &= 0xffff0000
                    refs[k] = GP[rom.RELEASE] + i.imm
                masked.append(w)
            fs.append((f.va, words, masked, refs, f.lib, [(t, len(x)) for _, t, x in f.tables]))
        out[s.name] = fs, s.va, s.data
    pickle.dump(out, open(path, 'wb'))


def both():
    out = []
    for r in ('us', 'jp'):
        p = os.path.join(rom.ROOT, 'build', 'psx-jp', 'carry-%s-%d.pkl' % (r, os.getpid()))
        out.append((p, subprocess.Popen([sys.executable, os.path.abspath(__file__), '--dump', p], env=dict(os.environ, FF7_RELEASE=r))))
    if any(q.wait() for _, q in out):
        raise SystemExit('carry: the code map failed')
    got = [pickle.load(open(p, 'rb')) for p, _ in out]
    for p, _ in out:
        os.remove(p)
    return got


def line_up(x):
    """the routines of one program -> [(ours, theirs)] by index, and which are the same"""
    A, B, sure = x
    m = difflib.SequenceMatcher(None, [tuple(f[2]) for f in A], [tuple(f[2]) for f in B], autojunk=False)
    same = [(a + k, b + k) for a, b, n in m.get_matching_blocks() for k in range(n)]
    where = {f[0]: k for k, f in enumerate(A)}, {f[0]: k for k, f in enumerate(B)}
    fixed = {where[0][a]: where[1][b] for a, b in sure if a in where[0] and b in where[1]}
    pairs = [(a, b) for a, b in same if fixed.get(a, b) == b]
    pairs = sorted(set(pairs) | {(a, b) for a, b in fixed.items() if all((a < c) == (b < d) and a != c and b != d for c, d in pairs)})
    out = list(pairs)
    for (a, b), (c, d) in zip([(-1, -1)] + pairs, pairs + [(len(A), len(B))]):
        left, right = range(a + 1, c), range(b + 1, d)
        if not left or not right:
            continue
        like = {}
        for p in left:
            for q in right:
                s = difflib.SequenceMatcher(None, A[p][2], B[q][2], autojunk=False)
                like[p, q] = s.ratio() if s.real_quick_ratio() > .3 else 0
        n, k = len(left), len(right)
        best = [[0] * (k + 1) for _ in range(n + 1)]
        value = lambda i, j: like[left[i], right[j]] if like[left[i], right[j]] > .4 else -9
        for i in range(n - 1, -1, -1):
            for j in range(k - 1, -1, -1):
                best[i][j] = max(best[i + 1][j], best[i][j + 1], value(i, j) + best[i + 1][j + 1])
        i = j = 0
        got = [(a, b)]
        while i < n and j < k:
            if value(i, j) > 0 and abs(best[i][j] - value(i, j) - best[i + 1][j + 1]) < 1e-9:
                got.append((left[i], right[j]))
                i, j = i + 1, j + 1
            elif best[i][j] == best[i + 1][j]:
                i += 1
            else:
                j += 1
        for (p, q), (r, s) in zip(got, got[1:] + [(c, d)]):     # as many on each side: one for one
            if r - p == s - q:
                got += [(p + z, q + z) for z in range(1, r - p)]
        out += got[1:]
    return sorted(set(out)), {(a, b) for a, b in same}


def agree(a, b):
    """the places of two routines that say the same -> [(index, index)]"""
    if a[2] == b[2]:
        return [(k, k) for k in range(len(a[2]))]
    m = difflib.SequenceMatcher(None, a[2], b[2], autojunk=False)
    return [(x + k, y + k) for x, y, n in m.get_matching_blocks() if n > 2 for k in range(n)]


def own():
    return [(r['segment'], int(r['us'], 16), int(r['jp'], 16)) for p in sorted(glob.glob(os.path.join(JP, 'own.d', '*.csv'))) for r in csv.DictReader(open(p, encoding='utf-8'))]


def known():
    """-> {(segment, address): name} of the American release"""
    out = {}
    for r in csv.DictReader(open(os.path.join(rom.CONFIG_US, 'library.csv'), encoding='utf-8')):
        out['main', int(r['address'], 16)] = r['name']
    for r in csv.DictReader(open(os.path.join(rom.CONFIG_US, 'names.csv'), encoding='utf-8')):
        m = TOKEN.match(r['token'])
        if m:
            out[r['segment'], int(m.group(1), 16)] = r['name']
    return out


def main():
    if sys.argv[1:2] == ['--dump']:
        return dump(sys.argv[2])
    if rom.RELEASE != 'us':
        raise SystemExit('carry: run it without FF7_RELEASE; it starts from the American release')
    U, J = both()
    names, fixed = known(), own()
    sees = {s.name: s.sees for s in rom.SEGS}

    def owner(seg, a):
        """the program an address of the American release belongs to when seg uses it"""
        for n in sees[seg]:
            if (n, a) in names:
                return n
        for n in sees[seg]:
            if U[n][1] <= a < U[n][1] + len(U[n][2]):
                return n
        return sees[seg][0] if a >= 0x800A0000 else 'main'
    sure = collections.defaultdict(set)
    for s, a, b in fixed:
        sure[s].add((a, b))
    for turn in range(3):
        with multiprocessing.get_context('fork').Pool(6) as pool:
            lined = dict(zip(U, pool.map(line_up, [(U[s][0], J[s][0], sorted(sure[s])) for s in U], chunksize=4)))
        votes = collections.defaultdict(collections.Counter)
        weak = collections.defaultdict(collections.Counter)
        for s, (pairs, _) in lined.items():
            for a, b in pairs:
                f, g = U[s][0][a], J[s][0][b]
                into = votes if f[2] == g[2] else weak   # a routine that differs has a say only where no equal one has
                for p, q in agree(f, g):
                    if p in f[3] and q in g[3]:
                        into[owner(s, f[3][p]), f[3][p]][g[3][q]] += 1
        for k, c in weak.items():
            if k not in votes:
                votes[k] = c
        starts = {s: ({f[0] for f in U[s][0]}, {f[0] for f in J[s][0]}) for s in U}
        new = 0
        for (s, a), c in votes.items():
            (b, n), = c.most_common(1)
            have = {(U[s][0][x][0], J[s][0][y][0]) for x, y in lined[s][0]} if turn < 2 and a in starts[s][0] else ()
            if have and a in starts[s][0] and b in starts[s][1] and (a, b) not in have and n * 2 > sum(c.values()) and (a, b) not in sure[s]:
                sure[s].add((a, b))
                new += 1
        if not new:
            break
    place, clash = {}, []
    for s, (pairs, _) in lined.items():
        for a, b in pairs:
            place[s, U[s][0][a][0]] = J[s][0][b][0]
    for (s, a), c in votes.items():
        (b, n), = c.most_common(1)
        if len(c) > 1:
            clash.append((s, a, c))
        place.setdefault((s, a), b)
    for s, a, b in fixed:
        place[s, a] = b
    by = collections.defaultdict(list)
    for (s, a), b in place.items():
        by[s].append((a, b))
    lost, moved = [], 0
    for s in by:
        by[s].sort()
    for (s, a), n in sorted(names.items()):
        if (s, a) in place:
            continue
        l = by.get(s, [])
        k = bisect.bisect(l, (a, 0))
        d = {b - x for x, b in l[max(0, k - 1):k + 1]}
        if len(d) == 1 and 0 < k < len(l):
            place[s, a] = a + d.pop()
            moved += 1
        else:
            lost.append((s, a, n))
    os.makedirs(JP, exist_ok=True)
    code = {(s, f[0]) for s in U for f in U[s][0]}
    said = set()                                         # what the C still calls by its address
    for d, _, fs in os.walk(rom.SRC):
        for f in fs:
            if f.endswith(('.c', '.h')):
                said |= {int(x, 16) for x in re.findall(r'\b(?:func|D)_(80[0-9A-F]{6})', open(os.path.join(d, f), encoding='utf-8').read())}
    new = os.path.join(JP, 'addresses.csv')
    with open(new + '.%d' % os.getpid(), 'w', newline='') as h:
        w = csv.writer(h, lineterminator='\n')
        w.writerow(['segment', 'us', 'jp'])
        w.writerows([s, '%08X' % a, '%08X' % b] for (s, a), b in sorted(place.items(), key=lambda x: ([q.name for q in rom.SEGS].index(x[0][0]), x[0][1])) if (s, a) in names or (s, a) in code or a in said)
    os.replace(new + '.%d' % os.getpid(), new)
    lib = max(k for k, f in enumerate(U['main'][0]) if f[4])
    first = min(k for k, f in enumerate(U['main'][0]) if f[4])
    there = dict(lined['main'][0])
    a, b = J['main'][0][there[first]], J['main'][0][there[lib]]
    with open(os.path.join(JP, 'library_ranges.csv'), 'w') as h:
        h.write('from,to,what\n%08X,%08X,"Sony\'s libraries, as in the American release"\n' % (a[0], b[0] + 4 * len(b[1])))
    n = sum(len(v[0]) for v in J.values())
    paired = sum(len(p) for p, _ in lined.values())
    alike = sum(len(q & set(p)) for p, q in lined.values())
    size = sum(4 * len(J[s][0][b][1]) for s, (p, q) in lined.items() for a, b in p if (a, b) in q)
    print('%d routines there, %d here: %d paired, %d of them the same but for addresses (%s bytes)' % (sum(len(v[0]) for v in U.values()), n, paired, alike, format(size, ',')))
    print('%d names: %d placed by code, %d by their neighbours, %d without a place; %d addresses with more than one answer' % (
        len(names), len(names) - moved - len(lost), moved, len(lost), len(clash)))
    if '--list' in sys.argv:
        for s, (p, q) in lined.items():
            x, y = {a for a, _ in p}, {b for _, b in p}
            for a, b in p:
                if (a, b) not in q:
                    print('differs  %-9s %08X %08X %4d %4d  %s' % (s, U[s][0][a][0], J[s][0][b][0], len(U[s][0][a][1]), len(J[s][0][b][1]), names.get((s, U[s][0][a][0]), '')))
            for k, f in enumerate(U[s][0]):
                if k not in x:
                    print('only us  %-9s %08X %4d  %s' % (s, f[0], len(f[1]), names.get((s, f[0]), '')))
            for k, f in enumerate(J[s][0]):
                if k not in y:
                    print('only jp  %-9s %08X %4d' % (s, f[0], len(f[1])))
        for s, a, n in lost:
            print('no place %-9s %08X %s' % (s, a, n))
        for s, a, c in clash:
            print('clash    %-9s %08X %s %s' % (s, a, names.get((s, a), ''), ' '.join('%08X:%d' % x for x in c.most_common(4))))


if __name__ == '__main__':
    main()
