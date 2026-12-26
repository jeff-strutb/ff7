#!/usr/bin/env python3
"""The listings the C is written from, and how the game is shared out.

    python3 psx/tools/lots.py plan                 write psx/config/lots.csv, print the plan
    python3 psx/tools/lots.py write LOT...         write build/psx/lots/<LOT>.txt
    python3 psx/tools/lots.py show SEGMENT VA...   the listing of single routines on the terminal
    python3 psx/tools/lots.py state [LOT...]       what of each lot is written and exact, from grade.csv

A lot is a run of neighbouring routines of one program, or a few small programs. Nobody else writes
its files. In a listing the code has names, literals and labels worked in, and load delays (the nops
the assembler puts in) are left out. A routine that has the same shape as another one stands once.
"""
import collections
import csv
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build_options  # noqa: E402
import codemap  # noqa: E402
import mips  # noqa: E402
import rom  # noqa: E402
import sym  # noqa: E402

PLAN = os.path.join(rom.CONFIG, 'lots.csv')
OUT = os.path.join(rom.BUILD, 'lots')
PAIRS = os.path.join(rom.CONFIG, 'pc_pairs.csv')
SIZE = 30000


def shape(f):
    """a routine's words without the addresses in them"""
    out = []
    for k, i in enumerate(f.ins):
        w = i.w
        if i.m == 'jal':
            w = 3 << 26
        elif i.m == 'j':
            w = (2 << 26) + (i.target - f.va & 0xffffff)
        elif k in f.his or k in f.refs:
            w &= 0xffff0000
        out.append(w)
    return tuple(out)


def first_of_shape():
    """routine -> the first routine of the game with the same shape (itself when it is that one)"""
    seen = {}
    return {(f.seg, f.va): seen.setdefault(shape(f), f) if f.size >= 24 else f for f in codemap.load() if not f.lib}


def needs(i, r):
    """does an instruction read register r?"""
    if i.m in ('lui', 'nop', 'j', 'jal', 'mfhi', 'mflo', 'lwc2') and i.rs != r:
        return False
    return r in ((i.rs, i.rt) if i.w >> 26 == 0 or i.kind == 'store' or i.m in ('beq', 'bne', 'lwl', 'lwr', 'mtc2', 'ctc2', 'mtc0') else (i.rs,))


def plan():
    first = first_of_shape()
    own = lambda f: 0 if first[f.seg, f.va] is not f else f.size
    rows, magic = [], []
    for s in rom.SEGS:
        fs = [f for f in codemap.of(s.name) if not f.lib]
        if s.group == 'magic':
            if fs:
                magic.append((s.name, sum(own(f) for f in fs)))
            continue
        n = max(1, round(sum(own(f) for f in fs) / SIZE))
        each, cur, k, a = sum(own(f) for f in fs) / n, 0, 1, fs[0].va
        for j, f in enumerate(fs):
            cur += own(f)
            last = j + 1 == len(fs)
            if last or cur >= each and k < n and build_options.options(s.name, f.va) != build_options.options(s.name, fs[j + 1].va) or k < n and cur >= each * 1.0:
                rows.append(['%s%s' % (s.name, '_%d' % k if n > 1 else ''), s.name, '%08X' % a, '%08X' % f.end, cur])
                cur, k = 0, k + 1
                a = None if last else fs[j + 1].va
    small = [r for r in rows if r[4] < 12000]        # small programs of one group share a lot
    for g in ('battle', 'field', 'menu', 'mini'):
        k, cur = 1, 0
        for r in [r for r in small if rom.BY[r[1]].group == g]:
            if cur and cur + r[4] > SIZE:
                k, cur = k + 1, 0
            r[0] = 'small_%s_%d' % (g, k)
            cur += r[4]
    k, cur = 1, 0
    for n, z in magic:
        if cur and cur + z > SIZE * 1.15:
            k, cur = k + 1, 0
        rows.append(['magic_%02d' % k, n, '801B0000', '801FFFFF', z])
        cur += z
    csv.writer(open(PLAN, 'w', newline=''), lineterminator='\n').writerows([['lot', 'segment', 'from', 'to', 'bytes']] + rows)
    tot = collections.OrderedDict()
    for r in rows:
        tot[r[0]] = tot.get(r[0], 0) + r[4]
    print('%d lots' % len(tot), ' '.join('%s:%d' % x for x in tot.items()))


def lots():
    out = collections.OrderedDict()
    for r in csv.DictReader(open(PLAN)):
        out.setdefault(r['lot'], []).append((r['segment'], int(r['from'], 16), int(r['to'], 16)))
    return out


def routines(lot):
    return [f for s, a, b in lots()[lot] for f in codemap.of(s) if a <= f.va < b and not f.lib]


def pc_names():
    """the PC tree's names, settled or proposed: token -> (name, meaning)"""
    out = {}
    m2 = os.path.join(rom.ROOT, 'build', 'm2')
    for p in sorted(glob.glob(os.path.join(m2, 'lots', '*', '*.m2'))) + [os.path.join(m2, 'settled.m2')]:
        if not os.path.exists(p):
            continue
        for line in open(p, encoding='utf-8', errors='replace'):
            m = re.match(r'@g (\w+) (\w+)(?: -- (.*))?$', line.strip()) or re.match(r'@fn 0x([0-9A-Fa-f]{8}) (\w+)()', line)
            if m:
                k = m.group(1)
                out['func_' + k.upper() if len(k) == 8 else k] = m.group(2), m.group(3) or ''
    p = os.path.join(rom.ROOT, 'config', 'names.csv')
    if os.path.exists(p):
        out.update({r['token']: (r['name'], r['meaning']) for r in csv.DictReader(open(p, encoding='utf-8'))})
    return out


class Lister:
    def __init__(self):
        self.pcn = pc_names()
        self.t = sym.table()
        self.first = first_of_shape()
        self.callers = collections.defaultdict(list)
        self.taken = collections.defaultdict(set)
        for f in codemap.load():
            for a in f.calls:
                self.callers[rom.where(f.seg, a), a].append(f)
            for a in f.refs.values():
                self.taken[rom.where(f.seg, a), a].add(f.va)
        self.pc = {(r['segment'], int(r['address'], 16)): r for r in csv.DictReader(open(PAIRS))} if os.path.exists(PAIRS) else {}
        self.dup = collections.defaultdict(list)
        for k, f in self.first.items():
            if (f.seg, f.va) != k:
                self.dup[f.seg, f.va].append(k)

    def string(self, seg, a):
        w = rom.where(seg, a)
        if w is None:
            return ''
        s = rom.BY[w].bytes_(a, 60)
        z = s.find(b'\0')
        if z >= 4 and all(32 <= c < 127 or c in (9, 10, 13) for c in s[:z]):
            return '"%s"' % s[:z].decode().replace('\n', '\\n')
        return ''

    def listing(self, f):
        t, out, seg = self.t, [], f.seg
        opt = ' '.join(build_options.options(seg, f.va))
        c = self.callers[seg, f.va]
        who = ' '.join(dict.fromkeys(('' if x.seg == seg else x.seg + ':') + t.of(x.seg, x.va, True) for x in c[:40]))
        out.append('\n=== %s %08X %s  %d bytes, built %s' % (seg, f.va, t.of(seg, f.va, True), f.size, opt))
        out.append('called by: ' + (who[:300] or 'nothing directly') + ('; its address is taken' if self.taken[seg, f.va] else ''))
        p = self.pc.get((seg, f.va))
        if p:
            n = self.pcn.get('func_' + re.search(r'[0-9A-Fa-f]{8}', p['pc']).group(0).upper())
            out.append('PC: %s in src/%s%s' % (p['pc'], p['file'], ', named %s%s' % (n[0], ': ' + n[1] if n[1] else '') if n else ''))
        d = self.dup.get((seg, f.va))
        if d:
            out.append('same shape: ' + ' '.join('%s:%08X' % x for x in d[:12]) + (' and %d more' % (len(d) - 12) if len(d) > 12 else ''))
        ins = f.ins
        targets = {i.target for i in ins if i.kind == 'branch' or i.m == 'j' and f.va <= i.target < f.end}
        for _, _, l in f.tables:
            targets |= set(l)
        lab = {a: 'L%d' % (n + 1) for n, a in enumerate(sorted(x for x in targets if f.va <= x < f.end))}
        slot = False
        for k, i in enumerate(ins):
            if i.pc in lab:
                out.append(lab[i.pc] + ':')
            if i.w == 0 and not slot and k and k + 1 < len(ins) and ins[k - 1].kind == 'load' and ins[k - 1].m != 'lwc2' and needs(ins[k + 1], ins[k - 1].rt):
                continue                             # a load's delay, the assembler's own
            m, a = i.m, list(i.args)
            note = ''
            if i.m == 'jal':
                a = [t.of(seg, i.target, True)]
            elif i.target is not None:
                a[-1] = lab.get(i.target) or t.of(seg, i.target, True)
            elif k in f.refs:
                v = f.refs[k]
                n = t.of(seg, v, codemap.get(rom.where(seg, v) or '', v) is not None) if v >> 16 != 0x1f80 else '0x%08X' % v
                if m == 'addiu':
                    m, a = 'la', [a[0], n]
                    note = self.string(seg, v)
                else:
                    r = mips.REG[i.rs]
                    a = [a[0], n if r in ('at', a[0]) and not (k and ins[k - 1].m == 'addu' and ins[k - 1].rd == i.rs) else '%s(%s)' % (n, r)]
            elif i.rs == 28 and m in mips.WIDTH or i.rs == 28 and m == 'addiu':
                a = [a[0], '$gp:' + t.of(seg, 0x80062D44 + i.imm)]
            elif m == 'lui':
                if k in f.his:
                    n = next((q for q in range(k + 1, min(k + 3, len(ins))) if f.refs.get(q) == f.his[k]), None)
                    if n is not None and ins[n].rs == i.rt and (ins[n].m == 'addiu' or i.rt in (1, ins[n].rt)):
                        continue                     # the next line has the whole address
                    a[1] = '%%hi(%s)' % (t.of(seg, f.his[k]) if i.uimm != 0x1f80 else '0x1F800000')
            elif m == 'addu' and i.rt == 0:
                m, a = 'move', a[:2]
            elif m in ('ori', 'addiu') and i.rs == 0:
                m, a = 'li', [a[0], str(i.uimm if m == 'ori' else i.imm)]
            for q, ta, l in f.tables:
                if q == k:
                    note = 'table D_%08X: ' % ta + ' '.join(lab.get(x, '?') for x in l)
            out.append((' ' * (3 if slot else 2)) + m + ' ' + ','.join(a) + ('   ; ' + note if note else ''))
            slot = i.kind in ('branch', 'jump', 'call', 'ret')
        return '\n'.join(out)

    def lot(self, name):
        fs, out, users = routines(name), [], collections.Counter()
        out.append('Lot %s: %s' % (name, ', '.join('%s %08X-%08X' % x for x in lots()[name])))
        for f in fs:
            if self.first[f.seg, f.va] is not f:
                g = self.first[f.seg, f.va]
                mine = ' (this lot)' if g in fs else ' (another lot: leave it, a tool copies it)'
                out.append('\n=== %s %08X %s  %d bytes: the same shape as %s:%08X%s' % (f.seg, f.va, self.t.of(f.seg, f.va, True), f.size, g.seg, g.va, mine))
                continue
            for a in f.refs.values():
                users[f.seg, a] += 1
            out.append(self.listing(f))
        return '\n'.join(out) + '\n'


def state(names):
    p = os.path.join(rom.BUILD, 'grade.csv')
    g = {(r['segment'], int(r['address'], 16)): r for r in csv.DictReader(open(p))} if os.path.exists(p) else {}
    for n in names or lots():
        fs = routines(n)
        w = [f for f in fs if (f.seg, f.va) in g]
        e = [f for f in w if g[f.seg, f.va]['status'] == 'EXACT']
        print('%-16s %4d routines %7d bytes, written %4d, exact %4d (%5.1f%% of bytes)' % (n, len(fs), sum(f.size for f in fs), len(w), len(e), 100 * sum(f.size for f in e) / max(1, sum(f.size for f in fs))))


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['plan']:
        plan()
    elif a[:1] == ['write']:
        os.makedirs(OUT, exist_ok=True)
        L = Lister()
        for n in a[1:] or lots():
            open(os.path.join(OUT, n + '.txt'), 'w').write(L.lot(n))
    elif a[:1] == ['show']:
        L = Lister()
        for v in a[2:]:
            print(L.listing(codemap.get(a[1], int(v, 16))))
    elif a[:1] == ['state']:
        state(a[1:])
    else:
        print(__doc__)
