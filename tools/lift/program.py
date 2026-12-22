"""What the whole program says about its data: the type of every global, parameter, local and
result, the records pointers point to, and the arrays behind indexed accesses."""
import collections
from symex import walk

SCALAR = {(1, 's'): 's8', (1, 'u'): 'u8', (2, 's'): 's16', (2, 'u'): 'u16', (4, 's'): 'int', (4, 'u'): 'u32',
          (4, 'f'): 'float', (8, 'f'): 'double'}
SIZEOF = {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 'int': 4, 'u32': 4, 'float': 4, 'double': 8}


def split(a):
    """An address as (base, constant, [(index, stride)]); base is ('g',) ('fp',) a pointer or None."""
    base, k, terms, todo = None, 0, [], [a]
    while todo:
        e = todo.pop()
        if e[0] == 'b' and e[1] == '+':
            todo += [e[3], e[2]]
        elif e[0] == 'c':
            k += e[1]
        elif e[0] == 'g':
            if base is None:
                base, k = ('g',), k + e[1]
            else:
                terms.append((e, 1))
        elif e[0] == 'fp' and base is None:
            base, k = ('fp',), k + e[1]
        elif e[0] == 'b' and e[1] == '*' and e[3][0] == 'c':
            terms.append((e[2], e[3][1]))
        else:
            terms.append((e, 1))
    if base is None:
        for n, (t, s) in enumerate(terms):
            if s == 1 and (t[0] in ('ld', 'call', 'post', 'set', 'tv', 'cond') and (t[0] != 'ld' or t[1] == 4 and t[2] is None)):
                base = t
                del terms[n]
                break
    return base, k, terms


class Program:
    def __init__(self, funcs, img, library):
        self.funcs, self.img, self.library = funcs, img, library
        self.up, self.fields = {}, {}            # union-find over storage; fields of what it points to
        self.strides = collections.defaultdict(collections.Counter)
        self.ev = collections.defaultdict(collections.Counter)   # storage -> (size, sign) seen
        self.uns = collections.Counter()
        self.indexed = {}                        # global address -> Counter of leading strides
        self.sites = collections.defaultdict(list)
        self.taken = set()
        for f in funcs.values():
            self.collect(f)
        self.prototypes()
        self.count_numbers()
        for f in funcs.values():
            self.flow(f)
        self.between()
        self.arrays()

    # ---- storage
    def find(self, n):
        r = n
        while self.up.get(r, r) != r:
            r = self.up[r]
        while self.up.get(n, n) != r:
            self.up[n], n = r, self.up[n]
        return r

    def clash(self, a, b):
        """Do two sets of fields read the same bytes at different widths?"""
        fa, fb = self.fields.get(a), self.fields.get(b)
        if not fa or not fb:
            return False
        if len(fa) < len(fb):
            fa, fb = fb, fa
        width = lambda c: max(c, key=c.get)[0]
        for off, c in fb.items():
            w = width(c)
            if off in fa and width(fa[off]) != w:
                return True
            if any(off + d in fa for d in range(1, w)) or any(off - d in fa and width(fa[off - d]) > d for d in range(1, 4) if off not in fa):
                return True
        return False

    def union(self, a, b):
        todo = [(a, b)]
        while todo:
            a, b = todo.pop()
            a, b = self.find(a), self.find(b)
            if a == b or self.clash(a, b):
                continue
            fa, fb = self.fields.get(a, {}), self.fields.get(b, {})
            if len(fa) < len(fb):
                a, b, fa, fb = b, a, fb, fa
            self.up[b] = a
            self.strides[a] += self.strides.pop(b, collections.Counter())
            for off, c in fb.items():
                if off in fa:
                    fa[off] += c
                else:
                    fa[off] = c
                    self.up.setdefault(('F', a, off), ('F', a, off))
                todo.append((('F', a, off), ('F', b, off)))
            if fa:
                self.fields[a] = fa
            self.fields.pop(b, None)

    def slot(self, f, addr):
        """The storage a 4-byte value at this address lives in."""
        base, k, terms = split(addr)
        if base is None:
            return None
        if base == ('g',):
            return ('G', k & 0xFFFFFFFF)
        if base == ('fp',):
            return ('L', f.va, k)
        n = self.node(f, base)
        return ('F', self.find(n), k) if n else None

    def node(self, f, e):
        if e[0] == 'ld' and e[1] == 4 and e[2] is None:
            return self.slot(f, e[3])
        if e[0] in ('post', 'set') and e[2] == 4:
            return self.slot(f, e[1])
        if e[0] == 'call':
            t = f.calls[e[1]].target
            return ('R', t[1]) if t[0] == 'g' else None
        if e[0] == 'dly':
            return self.node(f, e[2])
        if e[0] == 'tv':
            v = f.tv.get(e[1])
            return self.node(f, v[2]) or self.node(f, v[3]) if v and v[0] == 'cond' else None
        return None

    # ---- evidence
    def collect(self, f):
        for e in f.exprs():
            for x in walk(e):
                if x[0] == 'ld':
                    self.touch(f, x[3], x[1], x[2])
                elif x[0] in ('post', 'set'):
                    self.touch(f, x[1], x[2], x[3])
                elif x[0] == 'mask':
                    self.ev[('L', f.va, x[2][1])][(x[1], 'u')] += 1
                    self.ev[('L', f.va, x[2][1])][(4, 'm')] -= 1
                elif x[0] == 'rel' and x[4]:
                    self.unsigned(f, x[2]), self.unsigned(f, x[3])
                elif x[0] == 'rel' and x[1] in ('<', '>', '<=', '>='):
                    self.unsigned(f, x[2], -1), self.unsigned(f, x[3], -1)
                elif x[0] == 'b' and x[1] in ('u/', 'u%', 'u>>'):
                    self.unsigned(f, x[2], 1)
                elif x[0] == 'b' and x[1] in ('/', '%', '>>'):
                    self.unsigned(f, x[2], -1)
                elif x[0] == 'g':
                    self.taken.add(x[1])
        for s in f.stmts():
            if s[0] == '=':
                self.touch(f, s[1], s[2], s[3])
                e = s[4]
                if e[0] == 'b' and e[1] in ('>>', 'u>>') and e[2][0] == 'ld' and e[2][1] < 4 and e[2][2] is None:
                    self.touch(f, s[1], s[2], 's' if e[1] == '>>' else 'u')
        for c in f.calls:
            if c.target[0] == 'g':
                self.sites[c.target[1]].append((f, c))

    def unsigned(self, f, e, d=1):
        n = self.node(f, e)
        if n:
            self.uns[n] += d

    def touch(self, f, addr, size, sg):
        base, k, terms = split(addr)
        if base == ('g',):
            va = k & 0xFFFFFFFF
            self.ev[('G', va)][(size, sg)] += 1
            if terms:
                self.indexed.setdefault(va, collections.Counter())[max(s for _, s in terms)] += 1
        elif base == ('fp',):
            self.ev[('L', f.va, k)][(size, sg)] += 1
        elif base is not None:
            n = self.node(f, base)
            if n:
                f.derefs.append((n, k, size, sg, tuple(s for _, s in terms)))

    def prototypes(self):
        """Parameters and result of every function, from its body and its call sites."""
        self.protos = {}
        for va in set(self.funcs) | set(self.sites):
            f = self.funcs.get(va)
            calls = [c for _, c in self.sites.get(va, [])]
            counts = collections.Counter(len(c.args) for c in calls)
            seen = max([(k - 8) // 4 + 1 for (t, fv, k) in f.params] + [0]) if f else 0
            n = counts.most_common(1)[0][0] if counts else seen
            vararg = len(counts) > 1
            if vararg:
                n = min(counts)
            n = max(n, seen) if not vararg else n
            if f and f.retn:
                n, vararg = f.retn // 4, False
            params = []
            for k in range(n):
                own = self.scalar(('L', va, 8 + 4 * k)) if f else None
                wide = collections.Counter()
                for c in calls:
                    if k < len(c.args):
                        a, w = c.args[k]
                        wide['f' if a[0] == 'flt' else 'd' if a[0] == 'dbl' else w if a[0] != 'c' else 0] += 1
                t = own
                w = max((x for x in wide if x != 0), key=lambda x: wide[x], default=0)
                if w in (8, 16):
                    if t is None or SIZEOF[t] * 8 != w:
                        t = {8: 'u8', 16: 's16'}[w]
                elif 'f' in wide and t in (None, 'int', 'u32'):
                    t = 'float'
                elif w == 32 and t is not None and SIZEOF[t] < 4 and not self.narrowable(calls, k):
                    t = 'int'
                params.append(t or 'int')
            self.protos[va] = [self.result(f, calls), params, vararg]
        again = True
        while again:                             # what is returned on must itself return something
            again = False
            for f in self.funcs.values():
                if self.protos[f.va][0] == 'void':
                    continue
                for s in f.stmts():
                    if s[0] == 'ret?':
                        t = f.calls[s[1][1]].target
                        if t[0] == 'g' and t[1] in self.protos and self.protos[t[1]][0] == 'void' and t[1] in self.funcs \
                                and any(x[0] == 'ret?' for x in self.funcs[t[1]].stmts()):
                            self.protos[t[1]][0], again = 'int', True

    @staticmethod
    def narrowable(calls, k):
        """No site widens a plain variable, which a narrow parameter would not do."""
        for c in calls:
            if k < len(c.args):
                a, w = c.args[k]
                if w == 32 and a[0] in ('ld', 'mask'):
                    return False
        return True

    def result(self, f, calls):
        own = [s for s in f.stmts() if s[0] == 'ret'] if f else []
        if f and f.new and any(s[2] == 'f' for s in own) and all(self.kind(f, s[1]) == 'double' for s in own if s[2] == 'f'):
            return 'double'
        if any(c.floats for c in calls):
            return 'float'
        if any(s[2] == 'f' for s in own):
            return 'float'
        ext = collections.Counter(c.ext for c in calls if c.used)
        named = {k: v for k, v in ext.items() if k}
        if own:
            w = collections.Counter(s[2] for s in own).most_common(1)[0][0]
            if w in (8, 16):
                for k in named:
                    if k[0] * 8 == w:
                        return SCALAR[k]
                for s in own:
                    if s[1][0] == 'ld' and s[2] == w:
                        t = self.scalar(self.slot(f, s[1][3]) or ())
                        if t and SIZEOF[t] * 8 == w:
                            return t
                return 's16' if w == 16 else 'u8'
            if named and sum(named.values()) * 2 > sum(ext.values()):
                return SCALAR[max(named, key=named.get)]
            return 'int'
        if any(c.used for c in calls) and (not f or any(s[0] == 'ret?' for s in f.stmts())):
            return SCALAR[max(named, key=named.get)] if named and sum(named.values()) * 2 > sum(ext.values()) else 'int'
        return 'void'

    def kind(self, f, e):
        """float or double, from how an expression on the float stack is made"""
        k = e[0]
        if k == 'fc':
            return 'double' if e[2] == 8 else 'float'
        if k == 'math':
            return 'double'
        if k in ('ld', 'set', 'post'):
            return 'double' if (e[1] if k == 'ld' else e[2]) == 8 else 'float'
        if k == 'tv':
            return self.kind(f, f.tv[e[1]])
        if k == 'u':
            return self.kind(f, e[2])
        if k in ('b', 'cond'):
            return 'double' if 'double' in (self.kind(f, e[2]), self.kind(f, e[3])) else 'float'
        return 'float'

    def flow(self, f):
        """Join storage that values are copied between, and record what is read through it."""
        for n, k, size, sg, terms in f.derefs:
            r = self.find(n)
            self.fields.setdefault(r, {}).setdefault(k, collections.Counter())[(size, sg)] += 1
            for s in terms:
                self.strides[r][s] += 1

        def join(dst, e):
            n = self.node(f, e)
            if n is not None and dst is not None and dst not in self.numbers and n not in self.numbers:
                self.union(dst, n)
        for s in f.stmts():
            if s[0] == '=' and s[2] == 4:
                join(self.slot(f, s[1]), s[4])
            elif s[0] in ('ret', 'ret?') and s[2] == 32:
                join(('R', f.va), s[1])

    def count_numbers(self):
        """Storage that is given small constants or multiplied, divided and shifted is a number."""
        self.numbers = set()

        def note(n):
            if n is not None and n[0] != 'F':
                self.numbers.add(n)
        small = lambda e: e[0] == 'c' and e[1] != 0
        for f in self.funcs.values():
            for s in f.stmts():
                if s[0] == '=' and s[2] == 4 and small(s[4]):
                    note(self.slot(f, s[1]))
                elif s[0] == 'ret' and small(s[1]):
                    note(('R', f.va))
            for c in f.calls:
                if c.target[0] == 'g':
                    for k, (a, w) in enumerate(c.args):
                        if small(a):
                            note(('L', c.target[1], 8 + 4 * k))
            for e in f.exprs():
                for x in walk(e):
                    if x[0] == 'b' and x[1] in ('*', '/', '%', '<<', '>>', 'u>>', 'u/', 'u%', '&'):
                        note(self.node(f, x[2]))
                        note(self.node(f, x[3]))
                    elif x[0] == 'i2f':
                        note(self.node(f, x[1]))

    def between(self):
        """Join parameters with what callers pass. A parameter the callee only hands on, given
        different things at different calls, is a plain address and joins nothing."""
        given = collections.defaultdict(list)
        for f in self.funcs.values():
            for c in f.calls:
                if c.target[0] == 'g' and c.target[1] in self.funcs:
                    for k, (a, w) in enumerate(c.args):
                        n = self.node(f, a) if w == 32 else None
                        p = ('L', c.target[1], 8 + 4 * k)
                        if n is not None and n not in self.numbers and p not in self.numbers:
                            given[p].append(n)
        for turn in range(3):
            for p, ns in given.items():
                own = self.fields.get(self.find(p))
                roots = {self.find(n) for n in ns}
                told = {r for r in roots if self.fields.get(r)}
                if own or len(told) == 1 and turn == 2:
                    for r in roots:
                        self.union(p, r)

    # ---- choices
    def scalar(self, n):
        """The scalar type the accesses to a piece of storage agree on, or None."""
        c = self.ev.get(n)
        if not c:
            return None
        return self.pick(c, self.uns.get(n, 0))

    @staticmethod
    def pick(c, uns=0):
        size = collections.Counter()
        for (s, g), v in c.items():
            size[s] += v
        if any(g == 'f' and v > 0 for (s, g), v in c.items()):
            f = max(((s, v) for (s, g), v in c.items() if g == 'f'), key=lambda x: x[1])[0]
            if f == 8 or size[4] >= max(size[1], size[2]):
                return SCALAR[(f, 'f')]
        size = +size
        if not size:
            return None
        s = max(size, key=lambda x: (size[x], x))
        if s == 8:
            return 'double'
        if s not in (1, 2, 4):
            return None
        if s == 4:
            return 'u32' if uns > 0 else 'int'
        u, p = c.get((s, 'u'), 0), c.get((s, 's'), 0)
        return SCALAR[(s, 'u' if u > p or (u == p == 0 and s == 1) else 's')]

    def arrays(self):
        """Global arrays: indexed accesses with one stride, close enough to be one element."""
        by = collections.defaultdict(list)
        for va, c in self.indexed.items():
            by[max(c, key=c.get)].append(va)
        self.groups = {}                         # address -> (base, stride)
        for s, vas in by.items():
            if s <= 0:
                continue
            base = None
            for va in sorted(vas):
                if base is None or va >= base + s:
                    base = va
                self.groups[va] = (base, s)
        self.array_fields = collections.defaultdict(dict)
        for va, (base, s) in self.groups.items():
            t = self.scalar(('G', va))
            if t:
                self.array_fields[(base, s)][va - base] = t
        # plain accesses inside the first element belong to it too
        import bisect
        bases = sorted(self.array_fields)
        starts = [b for b, _ in bases]
        for n, va in [(n, n[1]) for n in self.ev if n[0] == 'G']:
            if va in self.groups:
                continue
            k = bisect.bisect_right(starts, va) - 1
            if k >= 0 and va < bases[k][0] + bases[k][1] and bases[k][1] > 4:
                self.groups[va] = bases[k]
                t = self.scalar(n)
                if t:
                    self.array_fields[bases[k]].setdefault(va - bases[k][0], t)
        self.elem = {}
        for (base, s), fs in self.array_fields.items():
            fs = self.layout(fs, s)
            self.array_fields[(base, s)] = fs
            only = list(fs.items())
            old = self.elem.get(base)
            if old and old[1] >= s:
                continue
            self.elem[base] = (only[0][1], s) if len(only) == 1 and only[0][0] == 0 and SIZEOF[only[0][1]] == s else ('T_%08X' % base, s)

    @staticmethod
    def layout(fs, limit=None):
        """Fields that do not overlap, lowest first."""
        out, end = {}, 0
        for off in sorted(fs):
            t = fs[off]
            if off < end or off < 0 or (limit and off + SIZEOF[t] > limit):
                continue
            out[off], end = t, off + SIZEOF[t]
        return out

    def pointee(self, n):
        """('scalar', type) or ('record', name, fields, size) for what a piece of storage points to."""
        r = self.find(n)
        if r in self.cache_p:
            return self.cache_p[r]
        fs = self.fields.get(r)
        out = None
        if fs:
            t = {k: self.pick(c, self.uns.get(('F', r, k), 0)) for k, c in fs.items()}
            t = {k: v for k, v in t.items() if v}
            st = self.strides.get(r) or {}
            if t:
                kinds = set(t.values())
                one = len(kinds) == 1 and next(iter(kinds))
                if one and all(k % SIZEOF[one] == 0 for k in t) and (list(t) == [0] or set(st) <= {SIZEOF[one]} and st):
                    out = ('scalar', one)
                else:
                    lay = self.layout(t)
                    if lay:
                        end = max(k + SIZEOF[v] for k, v in lay.items())
                        big = [s for s in st if s >= end]
                        size = max(big, key=lambda s: st[s]) if big else (end + 3) & ~3
                        out = ('record', None, lay, size)
        if out and out[0] == 'record':
            self.records.append(r)
            out = ('record', self.record_name(r), out[2], out[3])
        self.cache_p[r] = out
        return out

    cache_p, records = None, None

    def record_name(self, r):
        n = r
        while n[0] == 'F':
            n = n[1]
        base = {'G': 'P_%08X', 'R': 'R_%08X', 'L': 'S_%08X'}[n[0]] % n[1]
        name = base if n[0] != 'L' else base + ('_%X' % n[2] if n[2] >= 0 else '_m%X' % -n[2])
        if r[0] == 'F':
            name += '_%X' % (r[2] & 0xFFFF)
        k, x = 0, name
        while x in self.names_used:
            k += 1
            x = '%s_%d' % (name, k)
        self.names_used.add(x)
        return x

    names_used = None

    def prepare(self):
        self.cache_p, self.records, self.names_used = {}, [], set()
