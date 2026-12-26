"""From variables and statements to C: records and globals typed from use, expressions, and the file."""
import bisect
import collections
import re

import codemap
import dag
import flow
import front
import gte
import known
import mips
import model
import rom
import sym
from dag import INV, isc, s32
from model import EXT, SIGNED, Node

KIND = {(4, 's'): 's32', (4, 'u'): 'u32', (2, 's'): 's16', (2, 'u'): 'u16', (1, 's'): 's8', (1, 'u'): 'u8'}
SIZE = {'s32': 4, 'u32': 4, 's16': 2, 'u16': 2, 's8': 1, 'u8': 1}
OPS = {'add': ('+', 12), 'sub': ('-', 12), 'mul': ('*', 13), 'div': ('/', 13), 'rem': ('%', 13), 'and': ('&', 8), 'or': ('|', 6), 'xor': ('^', 7), 'sll': ('<<', 11), 'sra': ('>>', 11)}
UOPS = {'divu': ('/', 13), 'remu': ('%', 13), 'srl': ('>>', 11), 'mulu': ('*', 13)}
REL = {'eq': ('==', 9), 'ne': ('!=', 9), 'lt': ('<', 10), 'gt': ('>', 10), 'le': ('<=', 10), 'ge': ('>=', 10)}


def ram(a):
    return 0x80010000 <= a < 0x80200000


FAST = 0x1F800000
PACKETS = {(4, 0x20): 'PolyF3', (7, 0x24): 'PolyFT3', (6, 0x30): 'PolyG3', (9, 0x34): 'PolyGT3', (5, 0x28): 'PolyF4', (9, 0x2C): 'PolyFT4', (8, 0x38): 'PolyG4',
           (12, 0x3C): 'PolyGT4', (3, 0x74): 'Sprt8', (3, 0x7C): 'Sprt16', (4, 0x64): 'Sprt', (2, 0x68): 'Tile1', (3, 0x60): 'Tile', (3, 0x40): 'LineF2', (4, 0x50): 'LineG2'}


def fixed(a):
    return 0x1F800000 <= a < 0x1F803000


def num(n):
    n = s32(n)
    if -10 < n < 10 or abs(n) < 1000 and n % 16:
        return str(n)
    if n < 0:
        return '-0x%X' % -n if n > -0x10000 else '0x%X' % (n & dag.M32)
    return '0x%X' % n


def par(t, need):
    return '(%s)' % t[0] if t[1] < need else t[0]


def add(m, k, s, n=1):
    d = m.setdefault(k, {})
    d[s] = d.get(s, 0) + n


def sign(d, w):
    """the sign most uses ask for"""
    s, u = d.get('s', 0), d.get('u', 0)
    if w == 1:
        return 's' if s > u else 'u'
    return 'u' if u > s else 's'


class File:
    """the routines that go in one file and everything they share"""

    def __init__(self, seg, facts):
        self.seg, self.facts, self.t = seg, facts, sym.table()
        self.routines = []
        self.g, self.gi, self.gn, self.gobj = {}, {}, {}, {}      # address -> widths; (address, stride) -> widths; address -> what a pointer there means; address -> the object there
        self.near = {}                                   # address -> the blocks that reach it
        self.by, self.passed = {}, {}                    # address -> the routines that reach it; the same for those passed in calls
        self.pairs = set()                               # addresses a routine makes from one another
        self.late, self.plain = set(), set()             # globals read later than a plain one would be; those whose address is made anew each time
        self.asarray = set()                             # plain globals whose address stood in a register
        self.fret, self.calls, self.macros, self.recs = {}, {}, {}, {}
        self.names, self.decl, self._raw = {}, {}, {}
        self.marks = self.count = 0
        self.need = set()

    def add(self, r):
        self.routines.append(r)

    def global_(self, a):
        return self.gn.setdefault(a, Node()).root()

    def object(self, a):
        return self.gobj.setdefault(a, Node()).root()

    def tables(self):
        """indexed globals: neighbours with one stride are the fields of one table"""
        self.byva = {r.f.va: r for r in self.routines}
        for a, n in list(self.gobj.items()):             # one word of memory, seen by its address and through a pointer
            if a in self.gn:
                n.root().cell(0).join(self.gn[a])
        by = {}
        for (a, s), d in self.gi.items():
            by.setdefault(s, set()).add(a)
        self.table = {}                                  # address -> (base, stride)
        self.tnode = {}
        for s in sorted(by, reverse=True):
            base = None
            for a in sorted(by[s]):
                if base is None or a >= base + s:
                    base = a
                    if s > 1 and not any(b <= a < b + z for b, z in self.table.values()):
                        self.table[a] = (a, s)
                        self.tnode[a] = Node()
                    else:
                        base = None
                        continue
                n = self.tnode[base]
                for w, d in self.gi[a, s].items():
                    for g, k in d.items():
                        add(n.seen, (a - base, w), g, k)
        self.joined()
        for a, d in self.g.items():
            b = self.intable(a)
            if b is not None:
                for w, q in d.items():
                    for g, k in q.items():
                        add(self.tnode[b].seen, (a - b, w), g, k)
        for a, n in list(self.gn.items()):
            b = self.intable(a)
            if b is not None:
                self.tnode[b].cell(a - b).join(n)
        for a, n in self.gobj.items():                   # what a pointer to the table sees
            b = self.intable(a)
            if b == a and max([o + w for o, w in n.root().seen], default=0) <= self.table[b][1]:
                self.tnode[b].join(n.root())

    def joined(self):
        """globals whose addresses are made from one another are the fields of one record"""
        up = {}

        def root(a):
            while up.setdefault(a, a) != a:
                a = up[a]
            return a
        for a, b in self.pairs:
            up[root(a)] = root(b)
        by = {}
        for a in up:
            by.setdefault(root(a), []).append(a)
        for a in self.passed:
            if a not in up:
                by[a] = [a]
        order = sorted(self.g)
        for l in sorted(by.values(), key=min):
            a, z = min(l), max(l)
            e = max(max([x + max(self.g[x]) for x in order if a <= x <= z], default=a), z + 1 if len(l) > 1 else a)
            who = set().union(*[self.by.get(x, set()) for x in l]) | self.passed.get(a, set())
            for x in order[bisect.bisect_left(order, e):]:     # what the same routines set right behind it belongs to it
                if x > e + 4 or x - a >= self.REACH or x in self.passed or x in up or not self.by[x] <= who or self.near[x] & self.near.get(a, set()):
                    break
                e = x + max(self.g[x])
            if e - a > 0x100 or len(l) < 2 and not any(a < x < e for x in order) or any(b < e and a < b + s for b, s in self.table.values()):
                continue
            self.table[a] = (a, e - a + 3 & ~3)
            self.tnode[a] = Node()

    REACH = 0x20

    def intable(self, a):
        for b, (x, s) in self.table.items():
            if b <= a < b + s:
                return b
        return None

    def scalar(self, a):
        """the width and sign of a plain global"""
        d = self.g[a]
        w = max(d, key=lambda w: (sum(d[w].values()), w))
        return w, sign(d[w], w)

    def where(self, a):
        """what lies at an address -> (name, stride or 0, its type, how far into it a lies, width)"""
        b = self.intable(a)
        if b is not None:
            z = self.table[b][1]
            l = self.layout(self.tnode[b], z)
            k = l[1]
            self.decl[b] = 'extern %s%s[];' % (k if k.endswith('*') else k + ' ', self.sym(b))
            return self.sym(b), z, l, a - b, z
        if a in self.g and a not in self.gobj:
            w, s = self.scalar(a)
            k = KIND[w, s]
            if w == 4 and a in self.gn:
                n = self.gn[a].root()
                if n.seen or n.rows:
                    k = self.pointer(n)
            if a in self.asarray or a in self.late and a not in self.plain:
                self.decl[a] = 'extern %s%s[];' % (k if k.endswith('*') else k + ' ', self.sym(a))
                return self.sym(a), w, ('scalar', k), 0, w
            self.decl[a] = 'extern %s%s;' % (k if k.endswith('*') else k + ' ', self.sym(a))
            return self.sym(a), 0, k, 0, w
        n = self.object(a)
        if a in self.g:
            for w, d in self.g[a].items():
                for s, c in d.items():
                    if (0, w) not in n.seen:
                        add(n.seen, (0, w), s, c)
        if n.seen or n.rows:
            l = self.layout(n)
            z = SIZE.get(l[1], 4) if l[0] == 'scalar' else l[2]
            self.decl[a] = 'extern %s%s[];' % (l[1] if l[1].endswith('*') else l[1] + ' ', self.sym(a))
            return self.sym(a), z, l, 0, z
        self.decl[a] = 'extern u8 %s[];' % self.sym(a)
        return self.sym(a), 1, ('scalar', 'u8'), 0, 1

    def raw(self, a):
        """does a caller use the whole word a routine returns? Then no narrow type was known there"""
        if a not in self._raw:
            self._raw[a] = False
            for r in self.routines:
                for v in r.m.live:
                    if v.o == 'ret' and v.x.x == a and not (v.var is not None and v.inl is not True and v.var.type):
                        if any(r.width(u, v) > 16 for u in r.m.uses.get(v, [])):
                            self._raw[a] = True
        return self._raw[a]

    def loose(self, r):
        """does a caller pass a narrow parameter as it is? Then it saw no prototype, and the definition has the old form"""
        if getattr(r, '_loose', None) is None:
            r._loose = False
            narrow = {q: w.type for q, w in enumerate(r.plist) if w.type}
            for c in self.calls.get(r.f.va, []) if narrow else []:
                for q, t in narrow.items():
                    v = c.a[q] if q < c.nargs else None
                    if v is not None and v.o == 'const':
                        lo, hi = {'s16': (-0x8000, 0x7fff), 'u16': (0, 0xffff), 's8': (-128, 127), 'u8': (0, 255)}[t]
                        r._loose |= not lo <= s32(v.imm) <= hi
                        continue
                    if v is None or v.o in EXT and EXT[v.o] == t or v.var is not None and v.var.type == t:
                        continue
                    if v.o == 'load' and v.x in {'s16': ('lh', 'lb', 'lbu'), 'u16': ('lhu', 'lbu'), 's8': ('lb',), 'u8': ('lbu',)}[t]:
                        continue
                    r._loose = True
        return r._loose

    def fname(self, a):
        w = rom.where(self.seg, a)
        self.need.add(('f', a))
        return self.t.of(self.seg, a, True)

    def rkind(self, a):
        """a narrow result, when every caller treats it as one"""
        for r in self.routines:
            if r.f.va == a:
                k = r.rtype().strip()
                return k if k in SIZE and SIZE[k] < 4 else None
        if a not in self._rk:
            ks = set()
            for r in self.routines:
                for v in r.m.live:
                    if v.o == 'ret' and v.x.x == a:
                        if v.var is not None and v.inl is not True and v.var.type:
                            ks.add(v.var.type)
                            continue
                        for u in r.m.uses.get(v, []):
                            ks.add(EXT.get(u[1].o) if u[0] == 'v' else None)
            self._rk[a] = ks.pop() if len(ks) == 1 else None
        return self._rk[a]

    _rk = None

    def text(self, only=None):
        """the C of the routines whose addresses are in only, or of all"""
        self._rk = {}
        if not hasattr(self, 'table'):
            self.tables()
        seg = self.seg
        self.decl, self.need, self.macros, self.used = {}, set(), {}, []
        wanted = [r for r in self.routines if only is None or r.f.va in only]
        for r in self.routines:
            r.name()
        for r in wanted:
            r.marks = 0
        bodies = [(r, r.text()) for r in wanted]
        mine = {r.f.va for r in wanted}
        out = ['/* A draft made from the code. */', '#include "ff7.h"', '#include "gte.h"', '']
        if any('Unaligned' in t for _, t in bodies):
            out += ['typedef struct { u32 w __attribute__((packed)); } Unaligned;', '']
        protos = [r.proto() for r, _ in bodies]
        tail = [self.decl[a] for a in sorted(self.decl)]
        ext = []
        for a in sorted(x for k, x in self.need if k == 'f' and x not in mine):
            k = self.pointed(a) or self.rkind(a) or 's32'
            ext.append('extern %s%s();' % (k if k.endswith('*') else k + ' ', self.t.of(seg, a, True)))
        order, work = set(), re.findall(r'\bRec\d+\b', '\n'.join([t for _, t in bodies] + tail + ext + protos))
        while work:                                      # only the records something here uses
            k = work.pop()
            if k not in order and k in self.recs:
                order.add(k)
                work += re.findall(r'\bRec\d+\b', self.recs[k][0])
        order = [k for k in self.recs if k in order]
        out += ['typedef struct %s %s;' % (k, k) for k in order] + ([''] if order else [])
        for k in order:
            out += ['struct %s {' % k] + ['    ' + x + ';' for x in self.recs[k][0].rstrip(';').split('; ')] + ['};'] + ['']
        out += list(self.macros.values()) + ([''] if self.macros else [])
        out += [known.beside(seg, x) for x in tail] + [''] + [known.beside(seg, x) for x in ext + protos] + ['']
        self.marks = sum(r.marks for r in wanted)
        return '\n'.join(out) + '\n' + '\n\n'.join(t for _, t in bodies) + '\n'

    # ---- records
    def layout(self, n, size=None):
        """-> ('scalar', kind) or ('rec', name, size, {offset: (kind, count)})"""
        n = n.root()
        if n.name is not None and (size is None or n.name[0] != 'rec' or n.name[2] == size):
            return n.name
        seen = {k: d for k, d in n.seen.items() if k[0] >= 0}
        rows = {k: d for k, d in n.rows.items() if k[0] >= 0}
        ws = {w for _, w in seen} | {w for _, _, w in rows}
        w = min(ws) if ws else 1
        flat = len(ws) == 1 and all(s == w for _, s, _ in rows) and all(o % w == 0 for o, _ in seen) and n.steps <= {w}
        if size is None and flat and (rows or n.steps or all(o == 0 for o, _ in seen)) or size is not None and size == w and len(ws) == 1:
            d = {}
            for q in list(seen.values()) + list(rows.values()):
                for g, k in q.items():
                    d[g] = d.get(g, 0) + k
            n.name = ('scalar', self.ptrkind(n, 0) if w == 4 and 0 in n.at and all(o == 0 for o, _ in seen) else KIND[w, sign(d, w)])
            return n.name
        given, f = size, {}
        for (o, w), d in sorted(seen.items(), key=lambda t: (-sum(t[1].values()), t[0])):
            if o % w == 0 and not any(o < p + v and p < o + w for p, (v, _) in f.items()):
                f[o] = (w, sign(d, w))
        arr = {}
        for (o, s, w), d in sorted(rows.items(), key=lambda t: t[0]):
            if s == w and o % w == 0 and (o not in f or f[o][0] == w):
                for p in [p for p, (v, _) in f.items() if p != o and o < p + v and p < o + w]:
                    del f[p]                             # single bytes of a stream, read at any place, go before a wider field
                    arr.pop(p, None)
                f[o] = (w, sign(d, w))
                arr[o] = w
        end = max([o + w for o, (w, _) in f.items()], default=1)
        big = max([w for w, _ in f.values()], default=1)
        if size is None:
            z = sorted(s for s in n.steps | {s for _, s, _ in rows if s not in arr.values()} if s >= end and s % big == 0)
            size = z[0] if z else (end + big - 1) // big * big
        if size < end or size % big:
            big = 1
            f = {o: x for o, x in f.items() if o + x[0] <= size and size % x[0] == 0}
        std = None if given in (6, 12) else self.standard(f, size, arr, n.steps)      # a table's step says it is no such record
        if std:
            n.name = ('rec', std[0], std[1], {o: (KIND[x], 1) for o, x in f.items()}, std[2])
            return n.name
        self.count += 1
        n.name = ('rec', 'Rec%d' % self.count, size, {}, None)      # a record may point to its own kind
        body, at = [], 0
        out = {}
        for o in sorted(f):
            w, s = f[o]
            if o > at:
                body.append('u8 pad%02X[0x%X];' % (at, o - at))
            nxt = min([q for q in f if q > o], default=size)
            c = (nxt - o) // w if o in arr else 1
            k = self.ptrkind(n, o) if w == 4 and o in n.at else KIND[w, s]
            body.append('%s unk%02X%s;' % (k, o, '[%d]' % c if o in arr else '') if not k.endswith('*') else '%sunk%02X;' % (k, o))
            out[o] = (k, c if o in arr else 0)
            at = o + w * c
        if at < size:
            body.append('u8 pad%02X[0x%X];' % (at, size - at))
        t = ' '.join(body)
        if t in self.names:
            old = self.names[t]
            n.name = ('rec', old, size, out, None)
        else:
            self.names[t] = n.name[1]
            self.recs[n.name[1]] = (t, size)
            n.name = n.name[:3] + (out, None)
        return n.name

    def standard(self, f, size, arr, steps):
        """Sony's own small records"""
        if arr or len(f) < 2:
            return None
        k = {x for x in f.values()}
        if {w for w, _ in k} == {2} and set(f) <= {0, 2, 4} and all(s == 's' for _, s in k) and (not steps or steps <= {8}) and 4 in f and size <= 8:
            return 'SVECTOR', 8, {0: 'vx', 2: 'vy', 4: 'vz', 6: 'pad'}
        if {w for w, _ in k} == {4} and set(f) <= {0, 4, 8} and 8 in f and (not steps or steps <= {16}) and size <= 16 and all(s == 's' for _, s in k):
            return 'VECTOR', 16, {0: 'vx', 4: 'vy', 8: 'vz', 12: 'pad'}
        return None

    def ptrkind(self, n, off):
        """the type of the word at an offset, a pointer when it is used as one"""
        m = n.at.get(off)
        m = m.root() if m else None
        if m is None or not (m.seen or m.rows):
            return 's32'
        return self.pointer(m)

    def pointer(self, m):
        l = self.layout(m)
        return l[1] + (' *' if not l[1].endswith('*') else '*')

    def sym(self, a):
        """a global's name; a table may be reached from in front of its start, where a routine lies"""
        w = rom.where(self.seg, a)
        if w is not None and codemap.get(w, a) is not None:
            return 'D_%08X' % a
        return self.t.of(self.seg, a)

    def pointed(self, a):
        """the pointer a routine returns, or None"""
        n = self.fret.get(a)
        if n is None or not (n.root().seen or n.root().rows) or a in self.byva and self.byva[a].rtype().strip()[-1:] != '*':
            return None
        return self.pointer(n)


class Routine:
    """one routine: what it does to the file's shared types, then its text"""

    def __init__(self, file, f):
        self.F, self.f = file, f
        facts = file.facts
        self.ret = facts.returns(f)
        c = self.c = front.Code(f, lambda o: facts.count(f.seg, o), self.ret)
        if self.ret:
            c.returns()
        c.join()
        c.prune()
        g = self.g = dag.Graph(c, facts)
        self.memo = dag.simplify(g)
        file.pairs |= g.pairs
        flow.switches(g)
        flow.trees(g)
        dag.rows(g)
        self.m = model.Model(g, facts)
        self.marks = 0
        self.tmp = {}
        self.objects()
        self.demand = {}
        self.fast, self.fastarg, self.packs = Node(), False, None
        self.once = set()
        self.types()
        self.collect()

    # ---- the frame's own objects
    def objects(self):
        c = self.c
        out = 16
        for B in self.g.order:
            for s in B.st:
                if s.o == 'call':
                    out = max(out, 4 * s.nargs)
        vec = set()                                      # words of a vector the geometry processor takes or gives
        for B in self.g.order:
            for s in B.st:
                if s.o == 'gte' and s.x[0] in ('lwc2', 'swc2') and s.a[0].o == 'sp':
                    vec.add((s.a[0].imm + s.imm, {1: 4, 3: 4, 5: 4, 10: 4, 11: 8, 26: 4, 27: 8}.get(s.x[1], 0)))
        vec = {x for x, o in vec if o and any(x - o == y for y, _ in vec)}
        calls = any(s.o == 'call' for B in self.g.order for s in B.st)
        self.low = out if calls else 0
        at = set()

        def walk(v, d=0):
            if v.o == 'sp':
                at.add(v.imm)
            elif v.o != 'phi':
                for x in v.a:
                    walk(x, d + 1)
        self.spuse = {}
        for v in self.m.live:
            for x in v.a:
                if x.o == 'sp':
                    self.spuse.setdefault(x.imm + (v.imm if v.o == 'load' else 0), []).append(v)
                    if v.o != 'load':
                        at.add(x.imm)
        direct = {}
        for B in self.g.order:
            for s in B.st:
                for q, x in enumerate(s.a):
                    if x.o == 'sp':
                        if s.o == 'store' and q == 0:
                            direct.setdefault(x.imm + s.imm, set()).add(dag.W[s.x])
                        else:
                            at.add(x.imm + (s.imm if s.o == 'gte' or s.o == 'copy' and q == 0 else s.x[0] if s.o == 'copy' else 0))
        for v in self.m.live:
            if v.o == 'load' and v.a[0].o == 'sp':
                direct.setdefault(v.a[0].imm + v.imm, set()).add(dag.W[v.x])
        for v, l in self.m.phidefs.items():
            for d in l:
                if d[-1] is not None and d[-1].o == 'sp':
                    at.add(d[-1].imm)
        top = c.top if hasattr(c, 'top') else c.frame
        for v, l in self.m.phidefs.items():              # a pointer that steps down starts at the last element
            if any(d[-1] is not None and d[-1].o == 'add' and d[-1].a[0] is v and isc(d[-1].a[1]) and s32(d[-1].a[1].imm) < 0 for d in l):
                for d in l:
                    if d[-1] is not None and d[-1].o == 'sp' and any(x < d[-1].imm for x in list(at) + list(direct)):
                        vec.add(d[-1].imm)
        inside = sorted(x for x in at if x < top and x not in vec)
        starts = []
        for x in inside:                                 # an address 4 bytes into an object of 8 is a field of it
            if starts and (x - starts[-1]) % 8 and x - starts[-1] < 8 and not (x in direct and direct[x] == {4}):
                continue
            starts.append(x)
        home = [x for x in list(at) + list(direct) if x >= c.frame and x >= top]
        for x in sorted(direct):
            if home and x >= min(home):
                continue
            if x >= top and x >= c.frame:
                if not any(y >= c.frame and y <= x for y in starts):
                    starts.append(x)
            elif not any(y <= x for y in starts if y < top):
                if not starts or x % 8 == 0 or not any(y <= x < y + 8 for y in starts):
                    starts.append(x)
            starts.sort()
        self.obj, self.hits = {}, at | set(direct)
        for k, x in enumerate(starts):
            e = starts[k + 1] if k + 1 < len(starts) else (top if x < top else x + 4)
            self.obj[x] = (max(e - x, 1), Node())
        first = min([x for x in starts if x < top], default=top)
        small = sum(v.o == 'load' and dag.W[v.x] < 4 and v.a[0].o == 'add' and not isc(v.a[0].a[1]) for v in self.m.live)       # each may leave 4 empty bytes
        small += sum(2 for v in self.m.live if v.o == 'sext16' and any(u[0] == 'v' and (u[1].o == 'sll' or u[1].o == 'cmp' and not any(isc(x) for x in u[1].a)) for u in self.m.uses.get(v, [])))
        if calls and c.saves and not c.words and first - self.low > (4 * small + 7 & ~7) and top <= c.frame and first - self.low >= 8 and not any(self.low <= x < first for x in list(at) + list(direct)):
            self.obj[self.low] = (first - self.low, Node())          # room for a local that nothing touches
        if home:                                         # the parameters' own places above the frame
            self.obj[min(home)] = (max(16, max(home) + 4 - min(home)), Node())
            if any(x in at for x in home):
                c.odd.append('a pointer walks over the parameters: the source has "arg0, ..." and &arg0, not a local for them')

    def spobj(self, n):
        b = max([x for x in self.obj if x <= n], default=None)
        if b is None:
            self.obj[n] = (4, Node())
            b = n
        return b, n - b, self.obj[b][1]

    # ---- how a value is reached
    def leaf(self, v):
        """is the value written as a name (or a whole expression of its own), not opened up?"""
        return v.inl is not True and v.o not in ('const', 'sp')

    def split(self, v, off):
        """an address -> (kind, base, [(index value, stride)], constant)"""
        terms, n = [], off
        st = [v]
        first = True
        while st:
            x = st.pop()
            if x.o == 'const':
                n += x.imm
            elif x.o == 'sp':
                terms.append(x)
            elif x.o == 'add' and (x.inl is True or first and x.inl is True):
                st += [x.a[1], x.a[0]]
            else:
                terms.append(x)
            first = False
        n &= dag.M32
        sp = [x for x in terms if x.o == 'sp']
        if sp:
            terms.remove(sp[0])
            return 'sp', None, [self.scale(x) for x in terms], s32(n) + sp[0].imm
        if ram(n) or fixed(n):
            return 'abs', None, [self.scale(x) for x in terms], n
        n = s32(n)
        if not terms:
            return 'num', None, [], n
        if len(terms) == 1:
            x, s = self.scale(terms[0])
            if s == 1:
                return 'ptr', terms[0], [], n
            return 'ptr', terms[0], [], n
        best = max(range(len(terms)), key=lambda q: (self.likely(terms[q]), q))
        b = terms.pop(best)
        return 'ptr', b, [self.scale(x) for x in terms], n

    def likely(self, x):
        """how much a term of an address looks like the pointer in it"""
        if self.scale(x)[1] != 1 or x.o in EXT:
            return 0
        n = self.node(x)
        if n is not None and (n.seen or n.rows):
            return 3
        if x.o == 'load' and x.x != 'lw':
            return 0
        return 2 if x.o in ('param', 'phi', 'load', 'ret') else 1

    def scale(self, x):
        """x = index * stride"""
        if self.leaf(x):
            return x, 1
        if x.o == 'mul' and isc(x.a[1]) and 0 < s32(x.a[1].imm) < 0x10000:
            y, s = self.scale(x.a[0])
            return y, s * x.a[1].imm
        if x.o == 'sll' and isc(x.a[1]) and x.a[1].imm < 16:
            y, s = self.scale(x.a[0])
            return y, s << x.a[1].imm
        if x.o in ('add', 'sub'):
            b, n, k = dag.factor(x, self.fm)
            if k and 0 < n < 0x10000 and b is not x:
                return b, n
        return x, 1

    fm = {}

    def node(self, v, raw=False):
        """what the pointer v points to; raw: go by where it came from, not by the variable that keeps it"""
        if raw and v.o in ('load', 'ret'):
            pass
        elif v.o in ('phi', 'param') or self.leaf(v) and v.var is not None:
            return v.var.node.root() if v.var else None
        if v.o == 'load' and v.x == 'lw':
            k, b, i, n = self.split(v.a[0], v.imm)
            if i:
                return None
            if k == 'abs':
                return self.F.global_(n)
            if k == 'ptr':
                m = self.node(b)
                return m.cell(n) if m is not None else None
            if k == 'sp':
                _, o, m = self.spobj(n)
                return m.root().cell(o)
        if v.o == 'ret' and v.x.x is not None:
            return self.F.fret.setdefault(v.x.x, Node()).root()
        return None

    # ---- types
    def types(self):
        """the width each variable needs, seen from how it is read"""
        m = self.m
        reads = {}
        for v, us in m.uses.items():
            if v.var is not None and not (v.inl is True):
                for u in us:
                    if not (u[0] == 'w' and u[3] is v.var):
                        reads.setdefault(v.var, []).append((v, u))
        for v, w in m.copies.items():
            reads.setdefault(w, []).extend(reads.get(v.var, []))
        out = {W for l in m.sets.values() for W, x in l if x.o == 'out'}
        for w, l in reads.items():
            if w in out:                                 # filled by an instruction that knows no narrow types
                continue
            votes, wide = {}, False
            for v, u in l:
                if u[0] == 'v' and u[1].o in EXT:
                    votes[u[1].o] = votes.get(u[1].o, 0) + 1
                elif u[0] == 'w':
                    wide = wide or w.param is None and False
                elif self.bits(w, u, v) > 16:
                    wide = True
            vs = [x for l2 in m.sets.values() for W, x in l2 if W is w]
            if not votes and not wide and vs and all(x.o == 'load' and x.x == 'lhu' for x in vs):
                w.type = 's16'                           # read without its sign: a short that only shorts are made from
            if len(votes) == 1 and not wide:
                k = next(iter(votes))
                if k[-1] == '8' and any(self.width(u, v) > 8 for v, u in l if not (u[0] == 'v' and u[1].o in EXT)):
                    continue
                w.type = EXT[k]
        for p, x in self.c.narrow.items():
            for q, w in m.params.items():
                if q == p:
                    w.type = {'lh': 's16', 'lhu': 'u16', 'lb': 's8', 'lbu': 'u8'}[x]
                    if x == 'lhu' and all(self.width(u, v) <= 16 for v, u in reads.get(w, [])):
                        w.type = 's16'

    of = None

    def bits(self, w, u, v):
        """how many bits of variable w its use u can feel, its own next value left out"""
        self.of, keep, self.demand = w, self.demand, {}
        n = self.width(u, v)
        self.of, self.demand = None, keep
        return n

    def width(self, u, v, d=0):
        """how many of v's low bits its use u can feel"""
        if u[0] == 's':
            s = u[3]
            if s is not None and s.o == 'store' and s.a[1] is v and s.a[0] is not v:
                return 8 * dag.W[s.x]
            return 32
        if u[0] == 'w':
            if u[3] is self.of:                          # a step of the variable itself
                return 0
            return {'s16': 16, 'u16': 16, 's8': 8, 'u8': 8}.get(u[3].type, 32)
        x = u[1]
        if x.o in EXT:
            return int(x.o[4:])
        if d > 20:
            return 32
        if x.o in ('add', 'sub', 'mul', 'or', 'xor', 'not', 'neg', 'and') or x.o == 'sll' and x.a[0] is v and isc(x.a[1]):
            if x not in self.demand:
                self.demand[x] = 32
                self.demand[x] = max([self.width(q, x, d + 1) for q in self.m.uses.get(x, [])], default=32)
            n = self.demand[x]
            if x.o == 'and' and isc(x.a[1]):
                n = min(n, x.a[1].imm.bit_length())
            if x.o == 'sll':
                n = max(n - x.a[1].imm, 1)
            return n
        return 32

    def collect(self):
        """tell the file's shared types about every access"""
        F, m = self.F, self.m
        Routine.fm = {}
        for turn in (0, 1):
            for v in m.live:
                if v.o == 'load':
                    w, s = SIGNED[v.x]
                    if s == 'x':
                        continue
                    if s == 'u' and w == 2 and max([self.width(u, v) for u in m.uses.get(v, [])], default=32) <= 16:
                        s = '-'
                    self.block = v.B
                    self.touch(v.a[0], v.imm, w, s, turn)
                    if turn == 0:
                        self.waits(v)
            for B in self.g.order:
                if turn == 0 and B.term[0] == 'ret' and B.cond is not None:
                    self.link(F.fret.setdefault(self.f.va, Node()), B.cond)
                self.block = B
                for s in B.items:
                    if s.o == 'store' and SIGNED[s.x][1] != 'x':
                        self.touch(s.a[0], s.imm, SIGNED[s.x][0], '-', turn)
                        if s.x == 'sw' and turn == 0:
                            self.link(self.loc(s.a[0], s.imm), s.a[1])
                    elif s.o == 'set' and turn == 0:
                        self.link(s.x.node, s.a[0])
                        self.steps(s)
                    elif s.o == 'call' and turn == 0:
                        self.fastarg |= any(x.o == 'const' and fixed(x.imm) for x in s.a[:s.nargs])
                        for x in s.a[:s.nargs]:
                            if x.o == 'const' and ram(x.imm) and x.x == 'la':
                                F.passed.setdefault(x.imm, set()).add(self.f.va)
                                F.near.setdefault(x.imm, set()).add((self.f.va, B))
                        if s.x is not None:
                            F.calls.setdefault(s.x, []).append(s)

    def waits(self, v):
        """a global read only after a store through a pointer: the compiler lets a plain variable go first, not a table's place"""
        k, b, i, n = self.split(v.a[0], v.imm)
        c = v.B.cond
        if k != 'abs' or i or not ram(n) or c is None or c.o not in ('cmp', 'slt', 'sltu') or not any(x is v for x in c.a):
            return
        for s in v.B.st:
            if s.o == 'store' and s.p < v.p and self.split(s.a[0], s.imm)[0] == 'ptr' and not any(t.o == 'call' and s.p < t.p < v.p for t in v.B.st):
                self.F.late.add(n)
                return

    def steps(self, s):
        v, W = s.a[0], s.x
        if v.o == 'add' and isc(v.a[1]) and v.a[0].var is W:
            n = abs(s32(v.a[1].imm))
            if n:
                W.node.root().steps.add(n)

    def loc(self, a, off):
        k, b, i, n = self.split(a, off)
        if i:
            return None
        if k == 'abs':
            return self.F.global_(n)
        if k == 'ptr':
            m = self.node(b)
            return m.cell(n) if m is not None else None
        return None

    def link(self, n, v):
        """the pointer v is kept where n is the node"""
        if n is None:
            return
        if v.o == 'const' and ram(v.imm) and v.x == 'la':
            n.root().join(self.F.object(v.imm))
            return
        if v.o in ('sp', 'const'):
            return
        for raw in (False, True):
            m = self.node(v, raw) if v.o in ('phi', 'param', 'load', 'ret') else None
            if m is not None:
                n.root().join(m)

    def touch(self, a, off, w, s, turn):
        k, b, i, n = self.split(a, off)
        if a.o == 'const' and a.x == 'la' and off == 0 and ram(n):
            self.F.asarray.add(n)
        if turn == 0:
            if k == 'abs' and fixed(n):
                if not i:
                    add(self.fast.root().seen, (n - FAST, w), s)
            elif k == 'abs' and i and len(i) == 1 or k == 'abs' and not i:
                if i:
                    add(self.F.gi.setdefault((n, i[0][1]), {}), w, s)
                else:
                    add(self.F.g.setdefault(n, {}), w, s)
                    self.F.by.setdefault(n, set()).add(self.f.va)
                    if a.o == 'const' and a.x != 'la':
                        if n in self.once:
                            self.F.plain.add(n)
                        self.once.add(n)
                    self.F.near.setdefault(n, set()).add((self.f.va, self.block))
            elif k == 'sp' and not i:
                _, o, m = self.spobj(n)
                add(m.root().seen, (o, w), s)
            elif k == 'sp' and len(i) == 1:
                _, o, m = self.spobj(n)
                add(m.root().rows, (o, i[0][1], w), s)
        if k == 'ptr':
            if turn == 0 and i:
                return
            if turn == 1 and not i:
                return
            m = self.node(b)
            if m is None:
                m = self.tmp.setdefault(b, Node()).root()
            if not i:
                add(m.seen, (n, w), s)
            elif len(i) == 1:
                add(m.rows, (n, i[0][1], w), s)

    # ---- text
    def text(self):
        F, f = self.F, self.f
        body, gone = self.useful(self.sink(flow.body(self)))
        head = []
        for w in self.locals:
            if w.name not in gone:
                head.append('%s;' % self.decl(w))
        for x in sorted(self.obj):
            head.append(self.spdecl(x) + ';')
        name = F.t.of(f.seg, f.va, True)
        old = F.loose(self)
        ps = ', '.join(w.name if old else self.decl(w) for w in self.plist) or 'void'
        head = [h for h in head if h]
        odd = ['/* LIFT: %s */' % x for x in dict.fromkeys(self.c.odd)]
        self.marks += len(odd)
        pc = known.pair(f.seg, f.va)
        out = ['/*', ' * @routine %s %08X %s' % (f.seg, f.va, name), ' * WHAT IT DOES: not described yet.'] + ([' * PC: ' + pc] if pc else []) + [' */',
               '%s%s(%s)' % (self.rtype(), name, ps)]
        out += ['    %s;' % self.decl(w) for w in self.plist] if old else []
        out.append('{')
        out += ['    ' + h for h in head + odd]
        if head or odd:
            out.append('')
        out += body
        if out[-1] == '':
            out.pop()
        out.append('}')
        return '\n'.join(out)

    def sink(self, body):
        """a local that only carries a constant out of the arms of an if to one statement: the source has that in each arm"""
        names = {W.name for (B, _), l in self.m.sets.items() for W, _ in l if (B, W.r) in self.c.over}
        go = True
        while go:
            go = False
            count = collections.Counter(re.findall(r'\w+', '\n'.join(body)))
            for i in range(3, len(body) - 1):
                x = body[i]
                if x.strip() != '}':
                    continue
                pad = x[:-1]
                nxt = body[i + 1]
                m = re.match(r'^ +(\w+) = (.*);$', body[i - 1])
                if not m or m[1] not in names or not nxt.startswith(pad) or not re.match(r'^[\w*(].*;$', nxt[len(pad):]) or nxt[len(pad):].startswith(('return', 'goto', 'break', 'continue')):
                    continue
                t, ends, j, other = m[1], [i - 1], i - 1, False
                while j >= 0 and not (body[j].startswith(pad) and body[j][len(pad):].startswith('if (')):
                    if body[j].startswith(pad + '} else'):
                        ends.append(j - 1)
                        other |= body[j] == pad + '} else {'
                    elif not body[j].startswith(pad + ' '):
                        break
                    j -= 1
                else:
                    if j < 0 or not other or count[t] != len(ends) + 1 or len(re.findall(r'\b%s\b' % t, nxt)) != 1 or re.match(r'^\s*%s =' % t, nxt):
                        continue
                    got = [re.match(r'^ +%s = (-?(?:0x)?[0-9A-F]+);$' % t, body[e]) for e in ends]
                    if not all(got):
                        continue
                    for e, g in zip(ends, got):
                        q = re.sub(r'\b%s\b' % t, '(%s)' % g[1] if g[1][0] == '-' and '= %s;' % t not in nxt else g[1], nxt[len(pad):])
                        z = re.match(r'^(\w+) = (0x[0-9A-F]+) \| (0x[0-9A-F]+);$', q)
                        if z:
                            q = '%s = 0x%X;' % (z[1], int(z[2], 16) | int(z[3], 16))
                        body[e] = pad + '    ' + q
                    del body[i + 1]
                    go = True
                    break
        return body

    def useful(self, body):
        """leave out what is worked out for a local that nothing reads"""
        gone, names = set(), {w.name for w in self.locals}
        while True:
            n = collections.Counter(re.findall(r'\w+', '\n'.join(body)))
            l = []
            for x in body:
                m = re.match(r'^ *(\w+) = (.*);$', x)
                if m and m[1] in names and n[m[1]] == 1 and not re.search(r'\w\(|\)\(|\+\+|--|LIFT', m[2]):
                    gone.add(m[1])
                    continue
                l.append(x)
            if len(l) == len(body):
                return body, gone
            body = l

    def proto(self):
        ps = '' if self.F.loose(self) else ', '.join(self.decl(w) for w in self.plist) or 'void'
        return '%s%s(%s);' % (self.rtype(), self.F.t.of(self.f.seg, self.f.va, True), ps)

    def rtype(self):
        if not self.ret:
            return 'void '
        if getattr(self, '_rt', None) is None:
            kinds = set()
            for B in self.g.order:
                v = B.cond if B.term[0] == 'ret' else None
                if v is not None and v.o != 'undef':
                    kinds.add(EXT[v.o] if v.o in EXT else 'c' if v.o == 'const' else 's32')
                    if v.o == 'const' and s32(v.imm) < 0:
                        kinds.add('s32')
            kinds.discard('c')
            if len(kinds) == 1 and kinds != {'s32'} and self.F.raw(self.f.va):
                kinds = {'s32'}
            self._rt = (kinds.pop() if len(kinds) == 1 else 's32') + ' '
            n = self.F.fret.get(self.f.va)
            if self._rt == 's32 ' and n is not None and (n.root().seen or n.root().rows):
                self._rt = self.F.pointer(n)
        return self._rt

    def decl(self, w):
        t = self.vtype(w)
        return t + w.name if t.endswith('*') else '%s %s' % (t, w.name)

    def isptr(self, w):
        n = w.node.root()
        return w.type is None and bool(n.seen or n.rows)

    def vtype(self, w):
        if w.type:
            return w.type
        return self.F.pointer(w.node.root()) if self.isptr(w) else 's32'

    def name(self):
        """names for parameters and locals"""
        if hasattr(self, 'plist'):
            return
        m = self.m
        n, k = self.F.facts.seg(self.f.seg)[self.f.va][:2]
        self.plist = []
        for q in range(n + k):
            r = 4 + q if q < 4 else 'p%d' % (4 * q)
            w = m.params.get(r)
            if w is None:
                w = model.Var(r, r)
            w.name = 'arg%d' % q
            self.plist.append(w)
        for r, w in m.params.items():
            if w.name is None and w.r != r or w.name is None:
                w.name = 'in_%s' % (r if isinstance(r, str) else mips.REG[r])
                w.lost = True
        used = []
        for B in self.g.order:
            for s in B.items:
                if s.o == 'set' and s.x.name is None and s.x not in used:
                    used.append(s.x)
        for w in m.vars:
            if w.name is None and w not in used and any(v.var is w for v in m.live):
                used.append(w)
        self.locals = used + [w for w in m.params.values() if w not in self.plist]
        np = ni = nt = 0
        for w in used:
            if self.isptr(w):
                np += 1
                w.name = 'p%d' % np
            elif self.counter(w):
                w.name = 'ijkmn'[ni] if ni < 5 else 'n%d' % ni
                ni += 1
            else:
                nt += 1
                w.name = 't%d' % nt

    def counter(self, w):
        c = s = False
        for l in self.m.sets.values():
            for W, x in l:
                if W is w:
                    c |= x.o == 'const'
                    s |= x.o == 'add' and isc(x.a[1]) and x.a[0].var is w
        return c and s

    def spdecl(self, x):
        size, n = self.obj[x]
        n = n.root()
        l = self.splayout(x)
        if l is None:
            return 'u8 sp%X[0x%X]' % (x, size)
        if l[0] == 'scalar':
            k = SIZE.get(l[1], 4)
            c = self.count(x, size, k) if n.rows or size > 8 else 1
            return ('%s sp%X' % (l[1], x) if not l[1].endswith('*') else '%ssp%X' % (l[1], x)) + ('[%d]' % c if c > 1 else '')
        c = self.count(x, size, l[2])
        return '%s sp%X' % (l[1], x) + ('[%d]' % c if c > 1 else '')

    def count(self, x, size, k):
        """how many of k bytes are in an object: one more when the last few bytes of it are used"""
        return size // k + any(x + size // k * k <= y < x + size for y in self.hits)

    def splayout(self, x):
        size, n = self.obj[x]
        n = n.root()
        if n.name is None:
            if not (n.seen or n.rows):
                n.name = ('rec', 'SVECTOR', 8, {}, {0: 'vx', 2: 'vy', 4: 'vz', 6: 'pad'}) if size == 8 else ('rec', 'MATRIX', 32, {}, {}) if size == 32 else ('none',)
            else:
                scalar = {w for _, w in n.seen} | {w for _, _, w in n.rows}
                steps = {s for _, s, _ in n.rows}
                end = max([o + w for o, w in n.seen] + [o + w for o, _, w in n.rows])
                if len(scalar) == 1 and (steps == scalar or not steps and end <= min(scalar)):
                    self.F.layout(n)
                elif steps and max(steps) >= end and size >= max(steps):
                    self.F.layout(n, max(steps))
                else:
                    big = max(w for w in scalar)
                    l = self.F.layout(n)
                    if l[0] != 'rec' or l[1] not in ('SVECTOR', 'VECTOR') or l[2] > size:
                        n.name = None
                        z = size // big * big
                        if size - end < 8 or size > 64 or True:
                            self.F.layout(n, z if z >= end else size)
        return None if n.name[0] == 'none' else n.name

    # -- expressions: every one gives (text, how tightly it binds, 'i' or 'p')
    def mark(self, t):
        self.marks += 1
        return '/* LIFT: %s */' % t.replace('*/', '')

    def var(self, v):
        w = v.var
        if v in self.m.copies and not self.m.holds(v, *self.at):
            w = self.m.copies[v]
        if getattr(w, 'lost', False):
            return (w.name + ' ' + self.mark('a register that was never set'), 15, 'i')
        return (w.name, 15, 'p' if self.isptr(w) else 'i', w.type)

    def e(self, v, top=False):
        """a value as text; top: the expression itself, not the name it is kept under"""
        o, a = v.o, v.a
        if o == 'const':
            if ram(v.imm) and v.x == 'la':
                return self.address('abs', None, [], v.imm)
            t = num(v.imm)
            return t, 14 if t[0] == '-' else 15, 'u' if v.imm >> 31 and t[0] != '-' else 'i'
        if o in ('phi', 'param') or not top and v.inl is not True and v.var is not None:
            return self.var(v)
        if o == 'sp':
            return self.address('sp', None, [], v.imm)
        if o == 'undef':
            return '0 ' + self.mark('%s holds nothing known here' % (mips.REG[v.r] if isinstance(v.r, int) and v.r < 32 else v.r)), 0, 'i'
        if o == 'copy':
            return self.e(a[0])
        if o == 'load':
            return self.load(v)
        if o == 'ret':
            return self.callee(v.x)
        if o == 'ret2':
            return '0 ' + self.mark('the upper half of a 64 bit result'), 0, 'i'
        if o == 'out':
            return '0 ' + self.mark('a result out of its place'), 0, 'i'
        if o in EXT:
            x = self.e(a[0])
            if self.kind(a[0], x) == EXT[o]:
                return x[:3]
            return '(%s)%s' % (EXT[o], par(self.i(x), 14)), 14, 'i'
        if o == 'cmp':
            return self.cmp(v.x, *a)
        if o == 'neg':
            x = self.i(self.e(a[0]))
            return '-' + par(x, 15), 14, x[2]
        if o == 'not':
            x = self.i(self.e(a[0]))
            return '~' + par(x, 14), 14, x[2]
        if o == 'nor':
            return '~(%s | %s)' % (par(self.i(self.e(a[0])), 7), par(self.i(self.e(a[1])), 7)), 14, 'i'
        if o == 'abs':
            x = par(self.signed(self.e(a[0])), 11)
            return '%s >= 0 ? %s : -%s' % (x, x, par(self.i(self.e(a[0])), 14)), 3, 'i'
        if o == 'round':
            x = self.signed(self.e(a[0]))
            return '%s < 0 ? %s + %d : %s' % (par(x, 11), par(x, 12), v.imm, par(x, 4)), 3, 'i'
        if o in ('mulh', 'mulhu'):
            t = 's64' if o == 'mulh' else 'u64'
            return '(%s)((%s)%s * %s >> 32)' % ('s32', t, par(self.wide(a[0], t), 14), par(self.wide(a[1], t), 14)), 14, 'i'
        if o == 'mul64':
            return '(s32)((s64)%s * %s >> %d)' % (par(self.signed(self.e(a[0])), 14), par(self.signed(self.e(a[1])), 14), v.imm), 14, 'i'
        if o in UOPS:
            t, p = UOPS[o]
            y = self.i(self.e(a[1]))
            u = '(u32)' if o in ('divu', 'remu') and not isc(a[1]) else ''
            return '(u32)%s %s %s%s' % (par(self.i(self.e(a[0])), 14), t, u, par(y, 14 if u else p + 1)), p, 'u'
        if o in ('add', 'sub', 'sll', 'mul'):
            if o == 'add':
                q = self.sum(v)
                if q:
                    return q
            b, n, k = dag.factor(v, self.fm)
            if o == 'sll' and v.ty == 'lh' and isc(a[1]):
                x = self.i(self.e(a[0]))
                return '%s * %s' % (par(x, 13), num(1 << a[1].imm)), 13, x[2]
            if k and b is not v and not (o == 'sll' and v.ty == 'lhu' and b is a[0]) and (k > 1 or v.o != 'sll' or a[1].imm < 8) and self.open(v, b):
                x = self.i(self.e(b))
                return '%s * %s' % (par(x, 13), num(n)), 13, x[2]
        if o in OPS:
            t, p = OPS[o]
            x, y = self.i(self.e(a[0])), self.i(self.e(a[1]))
            if o in ('sra', 'div', 'rem'):
                x, y = self.signed(x), self.signed(y)
            g = 'u' if 'u' in (x[2:3] + y[2:3]) and o not in ('sra', 'div', 'rem') else 'i'
            if any(isc(z) and z.imm >> 31 and num(z.imm)[0] != '-' for z in a) and o in ('and', 'or', 'xor', 'mul'):
                g = 'u'                                  # a number of 32 bits written in hex has no sign
            if o == 'add' and isc(a[1]) and s32(a[1].imm) < 0:
                g = x[2] if len(x) > 2 else 'i'
                return '%s - %s' % (par(x, p), num(-s32(a[1].imm)) if s32(a[1].imm) != -1 << 31 else '0x80000000'), p, g
            if o in ('and', 'or', 'xor') and isc(a[1]) and a[1].imm > 9:
                y = ('0x%X' % a[1].imm, 15)
            low = 13 if o in ('and', 'or', 'xor') and p < 9 else p
            return '%s %s %s' % (par(x, max(p, 9 if p < 9 else p)) if p >= 9 else par(x, 10 if x[1] != p else p), t, par(y, p + 1 if p >= 9 else 10)), p, g
        return '0 ' + self.mark('operation ' + o), 0, 'i'

    def open(self, v, b, d=0):
        """are all the values between a product and its factor written in place?"""
        if v is b:
            return True
        if d and v.inl is not True or v.o == 'const':
            return v.o == 'const'
        return all(self.open(x, b, d + 1) for x in v.a)

    def wide(self, v, t):
        x = self.signed(self.e(v))
        return x if t == 's64' else ('(u32)' + par(x, 14), 14)

    def signed(self, t):
        """as a signed number: a cast to u32 deeper down would make the whole expression unsigned"""
        t = self.i(t)
        return ('(s32)' + par(t, 14), 14, 'i') if t[2:3] == ('u',) else t

    def i(self, t):
        """as a number"""
        if t[2:3] == ('p',):
            return '(s32)' + par(t, 14), 14, 'i'
        return t

    def kind(self, v, t):
        """the C type of a value's text, when it is narrower than a word"""
        if len(t) > 3 and t[3]:
            return t[3]
        return None

    def cmp(self, x, l, r):
        u = x.endswith('u')
        k = x[:-1] if u else x
        if k == 'gt' or k == 'le' or k == 'lt' or k == 'ge':
            pass
        t, p = REL[k]
        a, b = self.e(l), self.e(r)
        if u:
            if a[2] != 'p' or b[2] != 'p':
                a = ('(u32)' + par(self.i(a), 14), 14, 'i') if not isc(l) else a
                b = ('(u32)' + par(self.i(b), 14), 14, 'i') if not isc(r) else b
        elif k not in ('eq', 'ne') or (a[2] != b[2] and not isc(r, 0)):
            a, b = self.signed(a), self.signed(b)
        if isc(l) and not isc(r):
            a, b, (t, p) = b, a, REL[dag.SWAP[k]]
        return '%s %s %s' % (par(a, 11), t, par(b, 11)), p, 'i'

    def sum(self, v):
        """an addition with a pointer or a global in it is an address"""
        k, b, i, n = self.split(v, 0) if v.inl is True or True else None
        if v.inl is not True:                            # the top of a statement: open the sum itself
            k, b, i, n = self.splittop(v)
        if k in ('abs', 'sp'):
            return self.address(k, b, i, n)
        if k == 'ptr' and b is not None:
            x = self.e(b) if b is not v else None
            if x is not None and x[2] == 'p':
                return self.address(k, b, i, n)
        return None

    def splittop(self, v):
        keep, v.inl = v.inl, True
        r = self.split(v, 0)
        v.inl = keep
        return r

    def index(self, i, s):
        """x * s in bytes"""
        x, k = i
        t = self.i(self.e(x))
        if k == s:
            return t
        return '%s * %s' % (par(t, 13), num(k // s)), 13

    def address(self, k, b, i, n):
        """the address itself: &object, pointer + n"""
        F = self.F
        if k == 'abs':
            if fixed(n):
                t = ('(u8 *)0x%08X' % n, 14, 'p')
            else:
                w = rom.where(F.seg, n)
                if w is not None and codemap.get(w, n) is not None and not i:
                    return F.fname(n), 15, 'p'
                g = F.where(n)
                if g[1] and i and i[0][1] == g[1] and len(i) == 1 and g[3] == 0:
                    return '&%s[%s]' % (g[0], self.index(i[0], g[1])[0]), 14, 'p'
                if not i:
                    return (g[0] if g[1] else '&' + g[0], 15 if g[1] else 14, 'p') if g[3] == 0 else ('(u8 *)%s + 0x%X' % (g[0] if g[1] else '&' + g[0], g[3]), 12, 'p')
                t = ('(u8 *)' + (g[0] if g[1] else '&' + g[0]), 14, 'p')
                if g[3]:
                    t = ('%s + 0x%X' % (t[0], g[3]), 12, 'p')
        elif k == 'sp':
            x, o, m = self.spobj(n)
            l = self.splayout(x)
            arr = self.spdecl(x).endswith(']')
            if not i:
                if o == 0:
                    return ('sp%X' % x if arr else '&sp%X' % x), 15 if arr else 14, 'p'
                return '(u8 *)%s + %s' % ('sp%X' % x if arr else '&sp%X' % x, num(o)), 12, 'p'
            t = ('(u8 *)' + ('sp%X' % x if arr else '&sp%X' % x), 14, 'p')
            if o:
                t = ('%s + %s' % (t[0], num(o)), 12, 'p')
        else:
            x = self.e(b)
            z = self.size(b)
            if x[2] == 'p' and z and n % z == 0 and all(s % z == 0 for _, s in i):
                t = par(x, 12)
                for q in i:
                    t += ' + ' + par(self.index(q, z), 13)
                if n:
                    t += ' + %s' % num(n // z) if n > 0 else ' - %s' % num(-n // z)
                return t, 12, 'p'
            t = ('(u8 *)' + par(x, 14), 14, 'p')
            if n:
                t = ('%s %s %s' % (t[0], '+' if n > 0 else '-', num(abs(n))), 12, 'p')
        for q in i:
            t = ('%s + %s' % (par(t, 12), par(self.index(q, 1), 13)), 12, 'p')
        return t

    def size(self, b):
        """how far a step of the pointer goes"""
        w = b.var if b.var is not None and (self.leaf(b) or b.o in ('phi', 'param')) else None
        if w is not None and not self.isptr(w):
            return 0
        n = self.node(b)
        if n is None or not (n.seen or n.rows):
            return 0
        l = self.F.layout(n)
        return (SIZE.get(l[1], 4) if l[0] == 'scalar' else l[2])

    def load(self, v):
        w, s = SIGNED[v.x]
        if s == 'x':
            return '((Unaligned *)(%s))->w' % self.addr(v.a[0], v.imm)[0] if v.x == 'ulw' else '0 ' + self.mark(v.x), 15 if v.x == 'ulw' else 0, 'i'
        k, b, i, n = self.split(v.a[0], v.imm)
        t, have = self.lvalue(k, b, i, n, w, s)
        want = KIND[w, s]
        if have.endswith('*'):
            return t, 15 if t[0] != '*' else 14, 'p'
        if w < 4 and have != want and max([self.width(u, v) for u in self.m.uses.get(v, [])], default=32) > 8 * w:
            return '(%s)%s' % (want, t), 14, 'i', want
        return t, 15 if t[0] not in '*' else 14, 'i', have if w < 4 else None

    def addr(self, a, off):
        return self.address(*self.split(a, off))

    def lvalue(self, k, b, i, n, w, s):
        """a place in memory as C -> (text, its type)"""
        want = KIND[w, s if s in 'su' else 's' if w > 1 else 'u']
        F = self.F
        l = None
        if k == 'abs' and not fixed(n):
            g = F.where(n)
            if g[1]:
                l, z, o, P = g[2], g[1], g[3], g[0]
                if not i:
                    r = self.field(l, o, w, want)
                    if r:
                        return '%s[%s]%s' % (P, 0, r[0]) if True else '', r[1]
                elif len(i) == 1 and i[0][1] == z:
                    r = self.field(l, o, w, want)
                    if r:
                        return '%s[%s]%s' % (P, self.index(i[0], z)[0], r[0]), r[1]
            elif not i and g[3] == 0 and g[4] == w:
                return g[0], g[2]
        elif k == 'sp':
            x, o, m = self.spobj(n)
            l = self.splayout(x)
            if l is not None:
                arr = self.spdecl(x).endswith(']')
                P, z = 'sp%X' % x, SIZE.get(l[1], 4) if l[0] == 'scalar' else l[2]
                r = self.field(l, o % z, w, want)
                if r and not i and (arr or o < z):
                    return P + ('[%d]' % (o // z) if arr else '') + r[0], r[1]
                if r and len(i) == 1 and i[0][1] == z and arr:
                    return '%s[%s%s]%s' % (P, par(self.index(i[0], z), 12 if o // z else 0), ' + %d' % (o // z) if o // z else '', r[0]), r[1]
        elif k == 'ptr':
            p = self.e(b)
            m = self.node(b)
            if p[2] == 'p' and m is not None and (m.seen or m.rows):
                l = F.layout(m)
                z = SIZE.get(l[1], 4) if l[0] == 'scalar' else l[2]
                P = par(p, 15)
                if not i:
                    if l[0] == 'scalar':
                        if z == w and n % z == 0:
                            return ('*' + par(p, 14) if n == 0 else '%s[%s]' % (P, num(n // z))), l[1]
                    else:
                        r = self.field(l, n, w, want)
                        if r:
                            return P + '->' + r[0][1:], r[1]
                        r = self.field(l, n % z, w, want)
                        if r:
                            return '%s[%d]%s' % (P, n // z, r[0]), r[1]
                elif len(i) == 1:
                    q = i[0]
                    if l[0] == 'scalar':
                        if q[1] == z == w and n % z == 0:
                            return '%s[%s%s]' % (P, par(self.index(q, z), 12 if n else 0), '' if not n else ' %s %d' % ('+' if n > 0 else '-', abs(n) // z)), l[1]
                    elif q[1] == z:
                        r = self.field(l, n % z, w, want)
                        if r:
                            return '%s[%s%s]%s' % (P, par(self.index(q, z), 12 if n // z else 0), '' if not n // z else ' + %d' % (n // z), r[0]), r[1]
                    elif q[1] == w and l[3].get(n, ('', 0))[1] and SIZE.get(l[3][n][0], 4) == w:
                        return '%s->unk%02X[%s]' % (P, n, self.index(q, w)[0]), l[3][n][0]
        elif k == 'num':
            return '*(%s *)%s' % (want, num(n)), want
        elif k == 'abs' and not i and self.packed():     # a record in the fast RAM
            l = F.layout(self.fast)
            r = self.field(l, n - FAST, w, want) if l[0] == 'rec' else None
            if r:
                return '((%s *)0x%X)->%s' % (l[1], FAST, r[0][1:]), r[1]
        a = self.address(k, b, i, n)
        return '*(%s *)%s' % (want, par(a, 14)), want

    def packed(self):
        """is the fast RAM used as one record here?"""
        n = self.fast.root()
        return len(n.seen) > 1 and max(o for o, _ in n.seen) < 0x400

    def field(self, l, o, w, want):
        """-> ('.name', type) of the field of width w at offset o"""
        if l is None or l[0] == 'none':
            return None
        if l[0] == 'scalar':
            return ('', l[1]) if o == 0 and SIZE.get(l[1], 4) == w else None
        if l[4]:
            z = {'SVECTOR': 2, 'VECTOR': 4}.get(l[1])
            return ('.' + l[4][o], {2: 's16', 4: 's32'}[z]) if o in l[4] and z == w else None
        x = l[3].get(o)
        if x and SIZE.get(x[0], 4) == w:
            return '.unk%02X' % o + ('[0]' if x[1] else ''), x[0]
        return None

    # -- statements
    def callee(self, s):
        a = [self.arg(x) for x in s.a[:s.nargs]]
        if s.fn is not None:
            f = self.e(s.a[-1])
            return '((s32 (*)())%s)(%s)' % (par(f, 14), ', '.join(a)), 15, 'i'
        p = self.F.pointed(s.x)
        return '%s(%s)' % (self.F.fname(s.x), ', '.join(a)), 15, 'p' if p else 'i', self.F.rkind(s.x)

    def arg(self, v):
        return self.e(v)[0]

    def stmts(self, B):
        out, k = [], 0
        items = B.items
        while k < len(items):
            s = items[k]
            self.at = (B, s.p)
            if s.o == 'gte':
                r = gte.match(items, k)
                if r:
                    name, args, n = r
                    t = []
                    for x in args:
                        t.append(self.address(*self.split(*x))[0] if isinstance(x, tuple) else self.word(x)[0])
                    out.append('%s(%s);' % (name, ', '.join(t)))
                    k += n
                    continue
                out.append(self.gte(s))
                k += 1
                continue
            if s.o == 'store' and s.x == 'usw':
                n = self.copy(items, k)
                if n:
                    out.append(n[0])
                    k += n[1]
                    continue
            n = self.packet(items, k, B)
            if n:
                out += n[0]
                k += n[1]
                continue
            t = self.stmt(s)
            if t:
                out.append(t)
            k += 1
        return out

    def kindof(self, items, k, B):
        """the length and the kind of a packet"""
        if self.packs is None:
            self.packs = {self.owner(t[0]) for C in self.g.order for s in C.st for t in [self.tag(s, C)] if t and t[1] == 0}
        got = []
        for s in items[k:k + 2]:
            if s.o != 'store' or s.x != 'sb' or s.a[1].o != 'const':
                break
            b, n = self.spot(s.a[0], s.imm)
            if b is None or self.owner(b) not in self.packs or n not in (3, 7) or got and (b is not got[0][0] or n == got[0][1]):
                break
            got.append((b, n, s.a[1].imm & 255, s))
        if not got:
            return None
        self.at = (B, got[0][3].p)
        p = self.e(got[0][0])[0]
        if len(got) == 2 and got[0][1] == 3 and (got[0][2], got[1][2]) in PACKETS:
            return ['set%s(%s);' % (PACKETS[got[0][2], got[1][2]], p)], 2
        _, n, v, _ = got[0]
        return ['setlen(%s, %d);' % (p, v) if n == 3 else 'setcode(%s, 0x%X);' % (p, v)], 1

    def owner(self, b):
        return b.var or b if b is not None else None

    # -- a drawing packet's first word: 8 bits of length above the address of the next one
    def tag(self, s, B):
        """a store that changes only the 24 bits of a link -> (address, offset, the value) or None"""
        if s.o != 'store' or s.x != 'sw' or s.a[1].o != 'or' or s.a[1].inl is not True:
            return None
        for l, x in (s.a[1].a, s.a[1].a[::-1]):
            if l.o == x.o == 'and' and l.inl is True and x.inl is True and isc(l.a[1], 0xFF000000) and isc(x.a[1], 0xFFFFFF):
                l, x = l.a[0], x.a[0]
                if l.o == 'load' and l.x == 'lw' and self.spot(l.a[0], l.imm) == self.spot(s.a[0], s.imm) and self.fresh(l, s, B):
                    return s.a[0], s.imm, x, l
        return None

    def spot(self, a, off):
        b, n = self.m.base(a)
        return b, n + off

    def fresh(self, l, s, B):
        """would a load at the place of statement s still give what l read?"""
        if l.B is not B:
            return False
        at = self.spot(l.a[0], l.imm)
        for t in B.st:
            if l.p < t.p < s.p:
                if t.o not in ('store', 'gte') or t.o == 'gte' and t.x[0] == 'swc2':
                    return False
                b, n = self.spot(t.a[0], t.imm) if t.o == 'store' else (0, 0)
                if t.o == 'store' and b is at[0] and n < at[1] + 4 and at[1] < n + dag.W[t.x]:
                    return False
        return True

    def packet(self, items, k, B):
        """-> (the macros for the statements from k on, how many they are) or None"""
        s = items[k]
        t = self.tag(s, B)
        if t is None:
            return self.kindof(items, k, B)
        a, off, x, _ = t
        self.at = (B, s.p)
        p = self.addr(a, off)[0]
        got = x if x.o == 'load' and x.x == 'lw' and self.fresh(x, s, B) else None
        if got is not None:
            for j in range(k + 1, min(k + 4, len(items))):
                u = self.tag(items[j], B)
                if u and self.spot(*u[:2]) == self.spot(got.a[0], got.imm) and self.m.base(u[2])[0] is self.m.base(a)[0] and self.spot(u[2], 0) == self.spot(a, off):
                    more = [self.stmt(z) for z in items[k + 1:j] if z.o == 'store']
                    return ['addPrim(%s, %s);' % (self.addr(got.a[0], got.imm)[0], p)] + more, j - k + 1
                if items[j].o == 'set' and items[j].a[0].o == 'load' and self.spot(items[j].a[0].a[0], items[j].a[0].imm) == self.spot(got.a[0], got.imm) and len(self.m.uses.get(items[j].a[0], [])) == 1:
                    continue                             # the link of the list, read for the next statement alone
                if items[j].o != 'store' or self.split(items[j].a[0], items[j].imm)[0] != 'abs':
                    break
            return ['setaddr(%s, getaddr(%s));' % (p, self.addr(got.a[0], got.imm)[0])], 1
        return ['setaddr(%s, %s);' % (p, self.e(x)[0])], 1

    def word(self, v):
        """a value handed to a macro, which takes the register as it is: a narrow one is made a full word first"""
        t = self.i(self.e(v))
        if v.o in EXT or v.inl is not True and v.var is not None and v.var.type:
            return '(s32)' + par(t, 14), 14
        return t

    def gte(self, s):
        m, n = s.x
        F = self.F
        if m in ('lwc2', 'swc2'):
            name = 'gte_%s_%d' % (m, n)
            F.macros[name] = '#define %s(r) __asm__ volatile("%s $%d,0(%%0)" : : "r"(r)%s)' % (name, m, n, ' : "memory"' if m == 'swc2' else '')
            return '%s(%s);' % (name, self.addr(s.a[0], s.imm)[0])
        if m == 'cop2':
            name = 'gte_command_%07X' % n
            F.macros[name] = '#define %s() __asm__ volatile("nop;nop;cop2 0x%07X")' % (name, n)
            return name + '();'
        name = 'gte_%s_%d' % (m, n)
        if m in ('mtc2', 'ctc2'):
            F.macros[name] = '#define %s(v) __asm__ volatile("%s %%0,$%d" : : "r"(v))' % (name, m, n)
            return '%s(%s);' % (name, self.word(s.a[0])[0])
        F.macros[name] = '#define %s(v) __asm__ volatile("%s %%0,$%d" : "=r"(v))' % (name, m, n)
        w = s.v.var
        return '%s(%s);' % (name, w.name) if w is not None else self.mark('%s $%d, never read' % (m, n))

    def copy(self, items, k):
        """a run of unaligned words from one place to another is a record's copy"""
        n, first = 0, None
        for s in items[k:]:
            v = s.a[1] if s.o == 'store' and s.x == 'usw' else None
            if v is None or v.o != 'load' or v.x != 'ulw' or v.inl is not True:
                break
            d, f = gte.place(s.a[0], s.imm - 4 * n)[0], gte.place(v.a[0], v.imm - 4 * n)[0]
            if first is None:
                first = (d, f, s, v)
            elif first[:2] != (d, f):
                break
            n += 1
            if n == 2:                                   # a record of 8 bytes is by far the commonest
                break
        if not n:
            return None
        _, _, s, v = first
        t = {1: 'DVECTOR', 2: 'SVECTOR'}[n]
        d, f = self.addr(s.a[0], s.imm), self.addr(v.a[0], v.imm)
        return '*(%s *)%s = *(%s *)%s;' % (t, par(d, 14), t, par(f, 14)), n

    def stmt(self, s):
        if s.o == 'set':
            v, W = s.a[0], s.x
            if W in self.m.copies.values() and v.var is not W and v in self.m.copies:
                return '%s = %s;' % (W.name, v.var.name)
            if v.o == 'out' and v.x.o == 'gte' and v.inl in ('web', False) and v.x.v is v and v.var is W:
                return ''                                # the macro sets it
            if v.o == 'out' and v.inl is True:
                v.var = W
                return ''
            top = v.inl in ('web', True) or v.var is W
            x = self.e(v, top) if v.o not in ('phi', 'param') else self.var(v)
            if x[0] == W.name:
                return ''
            if v.o == 'undef':
                return ''
            if v.o in ('add', 'sub') and v.a[0].var is W and v.a[0].inl is not True and isc(v.a[1]) and self.e(v.a[0])[0] == W.name:
                n = s32(v.a[1].imm) * (1 if v.o == 'add' else -1)
                z = self.size(v.a[0]) if self.isptr(W) else 1
                if z and n % z == 0:
                    n = n // z
                    return '%s++;' % W.name if n == 1 else '%s--;' % W.name if n == -1 else '%s += %s;' % (W.name, num(n)) if n > 0 else '%s -= %s;' % (W.name, num(-n))
            return '%s = %s;' % (W.name, self.cast(self.vtype(W), v, x))
        if s.o == 'store':
            w, g = SIGNED[s.x]
            v = s.a[1]
            if g == 'x':
                if s.x == 'usw':
                    return '((Unaligned *)(%s))->w = %s;' % (self.addr(s.a[0], s.imm)[0], self.i(self.e(v))[0])
                return self.mark(s.x + ' of ' + self.e(v)[0])
            t, have = self.lvalue(*self.split(s.a[0], s.imm), w, '-')
            return '%s = %s;' % (t, self.cast(have, v, self.e(v)))
        if s.o == 'call':
            v = s.v
            if v in self.m.live:
                if v.inl is True:
                    return ''
                if v.var is not None:
                    return ''                            # its set statement holds the call
            return self.callee(s)[0] + ';'
        if s.o == 'copy':
            n = s.x[1]
            t = {16: 'VECTOR', 32: 'MATRIX'}.get(n) or 'Words%d' % (n // 4)
            if t.startswith('Words'):
                self.F.macros[t] = 'typedef struct { s32 w[%d]; } %s;' % (n // 4, t)
            d, f = self.addr(s.a[0], s.imm), self.addr(s.a[1], s.x[0])
            return '*(%s *)%s = *(%s *)%s;' % (t, par(d, 14), t, par(f, 14))
        if s.o == 'odd':
            return self.mark(str(s.x))
        return self.mark('statement ' + s.o)

    def cast(self, have, v, x):
        """a value on its way into a place of a known type"""
        if have.endswith('*') and x[2] != 'p' and not isc(v, 0):
            return '(%s)%s' % (have, par(x, 14))
        if have.endswith('*') and x[2] == 'p' and (v.o in ('const', 'sp', 'add') or True):
            t = self.ptype(v)
            if t != have:
                return '(%s)%s' % (have, par(x, 14))
        if not have.endswith('*') and x[2] == 'p':
            return self.i(x)[0]
        return x[0]

    def ptype(self, v):
        if v.o in ('const', 'sp', 'add'):
            return None
        n = self.node(v)
        return self.F.pointer(n) if n is not None and (n.seen or n.rows) else None

    def test(self, B):
        """the text of a block's own test"""
        self.at = (B, model.END)
        return self.e(B.cond)
