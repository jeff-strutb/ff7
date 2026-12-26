"""From values to variables: what gets a name, what is written where it is used, and the type of each."""
import dag
import front
from dag import V, const, isc, s32

END = 1 << 30
FREE = ('const', 'sp', 'undef')
SIGNED = {'lw': (4, 's'), 'lh': (2, 's'), 'lhu': (2, 'u'), 'lb': (1, 's'), 'lbu': (1, 'u'), 'ulw': (4, 'x'), 'lwl': (4, 'x'), 'lwr': (4, 'x'),
          'sw': (4, '-'), 'sh': (2, '-'), 'sb': (1, '-'), 'usw': (4, 'x'), 'swl': (4, 'x'), 'swr': (4, 'x')}
EXT = {'sext16': 's16', 'zext16': 'u16', 'sext8': 's8', 'zext8': 'u8'}


class Node:
    """what a pointer points to: seen[(offset, width)] = {sign: times}, at[offset]: what the value there points to"""

    def __init__(self):
        self.up, self.seen, self.at, self.steps, self.rows, self.name, self.used = None, {}, {}, set(), {}, None, 0

    def root(self):
        n = self
        while n.up:
            n = n.up
        return n

    def cell(self, off):
        r = self.root()
        if off not in r.at:
            r.at[off] = Node()
        return r.at[off].root()

    def join(self, o):
        work = [(self, o)]
        while work:
            a, b = work.pop()
            a, b = a.root(), b.root()
            if a is b:
                continue
            b.up = a
            for k, d in b.seen.items():
                for s, n in d.items():
                    q = a.seen.setdefault(k, {})
                    q[s] = q.get(s, 0) + n
            for k, d in b.rows.items():
                for s, n in d.items():
                    q = a.rows.setdefault(k, {})
                    q[s] = q.get(s, 0) + n
            a.steps |= b.steps
            a.used += b.used
            for off, n in b.at.items():
                if off in a.at:
                    work.append((a.at[off], n))
                else:
                    a.at[off] = n


class Var:
    def __init__(self, r, param=None):
        self.r, self.param, self.node, self.type, self.name, self.sets, self.key = r, param, Node(), None, None, [], (1 << 30, 0)


class Model:
    """block.items: the statements in order; every value that has a name has v.var"""

    def __init__(self, g, facts):
        self.ways = {}                                   # block -> the blocks reached only through it
        self.g, self.facts, self.c = g, facts, g.c
        self.vars, self.params = [], {}
        self.vmemo, self.ememo = {}, {}
        self.webs()
        self.plan()

    # ---- which value is in a register at a place
    def value(self, B, p, r):
        d = B.defs.get(r)
        if d:
            for q, v in reversed(d):
                if q < p:
                    return self.g.find(v)
        return self.entry(B, r)

    def entry(self, B, r):
        """the value in a register where a block starts, None when the ways in disagree"""
        if r not in self.ememo:
            order, find = self.g.order, self.g.find
            out, at = {}, {}                             # a block not in out has not been reached yet
            go = True
            while go:
                go = False
                for C in order:
                    if (C, r) in self.phiat:
                        v = self.phiat[C, r]
                    elif C is order[0]:
                        v = self.g.params.get(r)
                    else:
                        ins = [out[P] for P in C.preds if P in out]
                        if not ins:
                            continue
                        v = ins[0] if all(x is ins[0] for x in ins) else None
                    d = C.defs.get(r)
                    o = find(d[-1][1]) if d else v
                    if C not in out or out[C] is not o or at[C] is not v:
                        if C in out and at[C] is None and v is not None:
                            continue                     # once in doubt, always in doubt
                        out[C], at[C], go = o, v, True
            self.ememo[r] = at
        return self.ememo[r].get(B)

    def lastdef(self, P, r):
        """-> what sets register r at the end of block P: ('def', block, place, value) or ('phi', v) or ('in', v)"""
        while True:
            d = P.defs.get(r)
            if d:
                return ('def', P, d[-1][0], self.g.find(d[-1][1]))
            v = self.phiat.get((P, r))
            if v is not None:
                return ('phi', v)
            if P is self.g.order[0]:
                return ('in', self.g.params.get(r))
            P = min(P.preds, key=lambda x: self.g.where[x])

    # ---- the values a loop or a join mixes share a variable
    def webs(self):
        g = self.g
        live, work = set(), []
        self.phiat = {(v.B, v.r): v for v in g.phis}
        self.phidefs = {}
        for B in g.order:
            for s in B.st:
                work += s.a
            if B.cond is not None:
                work.append(B.cond)
        while work:
            v = work.pop()
            if v in live:
                continue
            live.add(v)
            if v.o == 'phi':
                l = self.phidefs[v] = [self.lastdef(P, v.r) for P in v.B.preds]
                for d in l:
                    if d[-1] is not None:
                        work.append(d[-1])
            else:
                work += v.a
        self.live = live
        up = {}

        def root(x):
            while up.get(x, x) is not x:
                x = up[x]
            return x
        for v, l in self.phidefs.items():
            for d in l:
                k = d[1] if d[0] in ('phi', 'in') else (d[1], d[2], v.r)
                a, b = root(v), root(self._key(k))
                if a is not b:
                    up[b] = a
        self._root = root
        self.sets = {}                                   # (block, place) -> [(variable, value)]
        self.webdef = {}                                 # value -> [(variable, block, place)]
        web = {}
        for v in sorted(self.phidefs, key=lambda x: x.n):
            r = root(v)
            if r not in web:
                web[r] = Var(v.r)
                self.vars.append(web[r])
            v.var = web[r]
        for v, l in self.phidefs.items():
            for d in l:
                W = v.var
                if d[0] == 'in' and d[1] is not None and d[1].o == 'param':
                    d[1].var, W.param = W, d[1].x
                    self.params[d[1].x] = W
                elif d[0] == 'def':
                    _, B, p, x = d
                    if x.o == 'undef' or x.o == 'phi' and x.var is W and self.value(B, p, W.r) is x:
                        continue
                    k = (B, p)
                    if not any(w is W for w, _ in self.sets.get(k, [])):
                        self.sets.setdefault(k, []).append((W, x))
                        self.webdef.setdefault(x, []).append((W, B, p))
        for v in live:
            if v.o == 'param' and v.var is None:
                w = v.var = Var(v.r, v.x)
                self.vars.append(w)
                self.params[v.x] = w
        self._keys = None

    _keys = None

    def _key(self, k):
        if isinstance(k, V):
            return k
        if self._keys is None:
            self._keys = {}
        return self._keys.setdefault(k, V('key'))

    fm = {}

    # ---- named or written in place
    def holds(self, x, B, p):
        """is variable x.var still the value x at place p of block B?"""
        return self.value(B, p, x.r) is x

    def plan(self):
        g = self.g
        self.fm = {}
        uses = {}                                        # value -> [('s', B, p, stmt) | ('v', value)]
        order, seen = [], set()

        def walk(r):
            st = [(r, 0)]
            while st:
                v, k = st.pop()
                if k:
                    order.append(v)
                    continue
                if v in seen:
                    continue
                seen.add(v)
                st.append((v, 1))
                if v.o != 'phi':
                    for x in v.a:
                        uses.setdefault(x, []).append(('v', v))
                        st.append((x, 0))
        roots = []
        for B in g.order:
            for s in B.st:
                for x in s.a:
                    uses.setdefault(x, []).append(('s', B, s.p, s))
                    roots.append(x)
            if B.cond is not None:
                uses.setdefault(B.cond, []).append(('s', B, END, None))
                roots.append(B.cond)
        for (B, p), l in self.sets.items():
            for W, x in l:
                uses.setdefault(x, []).append(('w', B, p, W))
                roots.append(x)
        for r in roots:
            walk(r)
        self.uses = uses
        self.site = {}                                   # value -> the place it is written at
        self.copies = {}                                 # variable values that must be put aside: value -> Var
        for v in reversed(order):
            if v.o in FREE:
                continue
            if v.o in ('phi', 'param'):
                bad = False
                for u in uses.get(v, []):
                    for B, p in self.written(u):
                        if B is not None and not self.holds(v, B, p):
                            bad = True
                if bad and v.o == 'param' and not any(w is v.var for l in self.sets.values() for w, _ in l):
                    continue                             # a parameter nothing changes keeps its name, whatever register it is in
                if bad:
                    w = Var(v.r)
                    self.vars.append(w)
                    self.copies[v] = w
                continue
            self.decide(v, uses.get(v, []))
        for v in order:                                  # a name for what is worked out once and used more than once
            if v.var is None and v.inl is False and v.o not in FREE and v.B is not None and v.o not in ('phi', 'param'):
                w = v.var = Var(v.r)
                self.vars.append(w)
                self.sets.setdefault((v.B, v.p), []).insert(0, (w, v))
        for v in order:
            self.stepped(v)
        self.share()
        self.fill()

    def places(self, u):
        if u[0] == 'v':
            return self.site.get(u[1]) or [(u[1].B, u[1].p)]
        return [(u[1], u[2])]

    def written(self, u):
        """as places, and a call inside an expression is written where that stands"""
        s = u[3] if u[0] == 's' else None
        more = self.site.get(s.v) or [] if s is not None and s.o == 'call' and s.v is not None and s.v.inl is True else []
        return self.places(u) + more

    def again(self, v, us):
        """may the source have written v each time it is used? A row's offset in a global table, a narrowed variable"""
        if v.o in EXT:
            return v.a[0].o in ('phi', 'param')
        if v.o not in ('sll', 'add', 'sub', 'mul') or not 1 < dag.factor(v, self.fm)[1] < 0x10000:
            return False
        for u in us:
            w = u[1]
            if u[0] == 'v' and w.inl is True and w.o in ('sll', 'add', 'sub', 'mul') and dag.factor(w, self.fm)[0] is dag.factor(v, self.fm)[0] is not v:
                continue                                 # a step of a longer product, written out itself
            if u[0] != 'v' or w.o != 'add':
                return False
            k = w.a[1] if w.a[0] is v else w.a[0]
            if not (k.o == 'const' and 0x80010000 <= k.imm < 0x80200000):
                return False
        return True

    def decide(self, v, us):
        real = [u for u in us if u[0] != 'w']
        defs = [u for u in us if u[0] == 'w']
        at = list(dict.fromkeys(p for u in real for p in self.places(u)))
        if v.B is None:                                  # made by a rewrite: goes with its user
            v.inl = True
            self.site[v] = at or [(None, 0)]
            return
        if defs:
            if len(defs) == 1:
                _, B, p, W = defs[0]
                if v.B is B and v.p < p and any(C is B and q < p for C, q in at) and self.idle(W, B, v.p):
                    self.sets[B, p] = [(w, x) for w, x in self.sets[B, p] if not (w is W and x is v)]
                    if not self.sets[B, p]:              # used before it is copied: the variable is set at once
                        del self.sets[B, p]
                    p = v.p
                    self.sets.setdefault((B, p), []).append((W, v))
                    self.webdef[v] = [(W, B, p)]
                    self.uses[v] = [u for u in us if u[0] != 'w'] + [('w', B, p, W)]
                if all(C is not None and self.value(C, q, W.r) is v and self.after(C, q, B, p) for C, q in at) and self.can(v, B, p):
                    v.inl, self.site[v] = True, [(B, p)]
                    if real:
                        v.var = W
                        v.inl = 'web'
                    return
            v.inl, self.site[v] = False, [(v.B, v.p)]
            return
        if at and at[0][0] is not None:
            if len(at) == 1 and len(real) == 1 and self.can(v, *at[0]) and not self.across(v, *at[0]) and (v.o not in ('ret', 'out') or self.alone(v, real[0], *at[0])) \
                    or len(at) + len(real) > 2 and self.again(v, real) and all(self.held(v, *q) for q in at):
                if v.o == 'load' and v.x in ('lh', 'lhu') and self.short(v):
                    self.shifts(v, v.x)
                if v.o == 'load' and v.x == 'lh' and self.short(v) and not all(u[0] == 'v' and u[1].o == 'sll' for u in us):
                    v.inl, self.site[v] = False, [(v.B, v.p)]        # a sign no short needs: it was read into an s32
                    return
                v.inl, self.site[v] = True, at
                return
        v.inl, self.site[v] = False, [(v.B, v.p)]

    def short(self, v, d=0):
        """does the source's expression with v in it end in a short, by steps that need no higher bits?"""
        for u in self.uses.get(v, []):
            if u[0] == 's':
                s = u[3]
                if s is None or s.o != 'store' or s.x not in ('sh', 'sb') or s.a[1] is not v or not d:
                    return False
            elif u[0] != 'v' or d > 8 or u[1].inl is not True or u[1].o not in ('add', 'sub', 'mul', 'neg', 'not', 'and', 'or', 'xor') and not (u[1].o == 'sll' and u[1].a[0] is v and isc(u[1].a[1])) or not self.short(u[1], d + 1):
                return False
        return True

    def shifts(self, v, x):
        """a short shifted into a short: the compiler takes << without the sign, and * with it"""
        for u in self.uses.get(v, []):
            if u[0] == 'v' and u[1].o == 'sll':
                u[1].ty = x
            elif u[0] == 'v' and u[1].o in ('neg', 'not', 'add', 'sub') and x == 'lhu' and u[1].inl is True:
                self.shifts(u[1], x)

    def stepped(self, v):
        """v = x + n in x's own register, where x comes from another block: the source changed the variable itself"""
        if v.o not in ('add', 'sub') or v.B is None or not isc(v.a[1]) or v.slot:
            return
        x = v.a[0]
        W = x.var
        if W is None or x.B is v.B and x.o != 'phi' or x.inl is True or v.inl not in (True, False) or W.r != v.r or x.r != v.r or v.var is W or any(w[0] == 'w' for w in self.uses.get(v, [])):
            return
        if v.inl is False and v.var is None:
            return
        seen, work = set(), v.B.succ()
        while work:
            C = work.pop()
            if C not in seen:
                seen.add(C)
                work += C.succ()
        if v.B in seen:
            return
        for z in {q for q in self.live if q.var is W}:   # nothing may read the old value afterwards
            for u in self.uses.get(z, []):
                if u[0] == 'v' and u[1] is v:
                    continue
                for C, q in self.written(u):
                    if C is None or C in seen or C is v.B and q > v.p:
                        return
        for u in self.uses.get(v, []):                   # and v must reach its users unchanged
            for C, q in self.written(u):
                if C is None or C is not v.B and self.value(C, q, v.r) is not v or C is v.B and any(w is W and v.p < k < q for (D, k), l in self.sets.items() if D is C for w, _ in l):
                    return
        if v.inl is False:
            old = v.var
            for k, l in list(self.sets.items()):
                self.sets[k] = [(w, y) for w, y in l if w is not old]
                if not self.sets[k]:
                    del self.sets[k]
            self.vars.remove(old)
        v.inl, v.var, self.site[v] = False, W, [(v.B, v.p)]
        self.sets.setdefault((v.B, v.p), []).insert(0, (W, v))

    def across(self, v, B, p):
        """was v worked out in front of a call and used behind it? Then it had a name"""
        if v.B is not B or v.o in ('load', 'ret', 'out'):
            return False
        return any(s.o == 'call' and v.p < s.p < p for s in B.st)

    def idle(self, W, B, p):
        """is what variable W holds at place p of block B of no use in that block?"""
        o = self.value(B, p, W.r)
        if sum(w is W for (C, _), l in self.sets.items() if C is B for w, _ in l) > 1:
            return False
        return o is None or o.var is not W and not any(w is W for w, _, _ in self.webdef.get(o, [])) or not any(C is B for u in self.uses.get(o, []) for C, _ in self.places(u))

    def after(self, C, q, B, p):
        """does every way to place q of block C pass place p of block B?"""
        if C is B:
            return q >= p
        if C not in self.ways.setdefault(B, set()):
            seen, work = {B}, [self.g.order[0]]
            while work:
                X = work.pop()
                if X not in seen:
                    seen.add(X)
                    work += X.succ()
            self.ways[B] = {X for X in self.g.order if X not in seen}
        return C in self.ways[B]

    def held(self, v, B, p):
        """do the variables in v still have their values at a place?"""
        return all(self.holds(x, B, p) for x in v.a if x.o in ('phi', 'param')) and all(self.held(x, B, p) for x in v.a if x.o in ('sll', 'add', 'sub', 'mul') and x.inl is not False)

    def alone(self, v, u, B, p):
        """may a call's result be written inside the expression that uses it?"""
        if v.o == 'out' or B is not v.B:
            return False
        for s in B.st:
            if v.p < s.p < p:
                return False
        if any(v.p < q < p for (C, q) in self.sets if C is B):
            return False
        while u[0] == 'v':
            w = u[1]
            if w.o in ('round', 'abs'):
                return False
            for x in w.a:
                if x is not v and self.touches(x):
                    return False
            v = w
            us = self.uses.get(v, [])
            if v.inl is not True or len(us) != 1:
                return v.inl is not True
            u = us[0]
        if u[0] == 's' and u[3] is not None:
            return all(x is v or not self.touches(x) for x in u[3].a)
        return True

    def touches(self, v, d=0):
        if d > 12:
            return True
        if v.o in ('load', 'ret', 'out', 'ret2'):
            return v.inl is True or v.var is None
        if v.var is not None or v.o in FREE or v.o in ('phi', 'param'):
            return False
        return any(self.touches(x, d + 1) for x in v.a)

    def can(self, v, B, p):
        """does v mean the same when it is worked out at place p of block B instead of where it stands?"""
        if B is not v.B:
            if not (v.slot and v.o != 'ret' and B.preds == [v.B] and v.B.term[0] == 'br'):
                return False
            if v.o == 'load' and any(s.p < p for s in B.st):
                return False
            if v.o == 'load' and not self.quiet(v, v.B, v.p, END):
                return False
        elif v.o == 'load' and not self.quiet(v, B, v.p, p):
            return False
        for x in v.a:
            if x.o in ('phi', 'param') and not self.holds(x, B, p):
                if self.holds(x, v.B, v.p):
                    return False
        return True

    def quiet(self, v, B, a, b):
        """nothing between two places of a block changes what the load v reads"""
        for s in B.st:
            if a < s.p < b:
                if s.o in ('call', 'odd', 'copy') or s.o == 'gte' and s.x[0] == 'swc2':
                    return False
                if s.o == 'store' and self.clash(v, s):
                    return False
        return True

    def clash(self, l, s):
        x, a = self.base(l.a[0])
        y, b = self.base(s.a[0])
        if l.x == 'ulw' and s.x == 'usw' and s.a[1].o == 'load' and s.a[1].x == 'ulw':
            z, c = self.base(s.a[1].a[0])
            if z is x and 0 < a + l.imm - c - s.a[1].imm < 32:
                return False                             # two words of one record's copy: all are read first
        a, b = a + l.imm, b + s.imm
        if x is y or x is not None and y is not None and x.o == y.o == 'sp':
            return a < b + dag.W[s.x] and b < a + dag.W[l.x]
        if x is None and y is None:
            return dag.M32 & a < (dag.M32 & b) + dag.W[s.x] and dag.M32 & b < (dag.M32 & a) + dag.W[l.x]
        if x is None and y.o == 'sp' or y is None and x.o == 'sp':
            return False
        if y is None and s.a[0].x != 'la' and s.a[1].o == 'ret' and l.x != 'lw':
            return False                                 # a pointer's field and a plain global: the compiler reads the first before the result of a call is put away
        return True

    def base(self, v):
        n = 0
        while v.o == 'add' and isc(v.a[1]):
            n, v = n + s32(v.a[1].imm), v.a[0]
        if v.o == 'const':
            return None, n + v.imm
        if v.o == 'sp':
            return v, n + v.imm
        return v, n

    def share(self):
        """a variable in a saved register that no call needs there got it because the source uses it for something else too"""
        rank = {B: k for k, B in enumerate(self.g.order)}
        calls = [(rank[B], s.p) for B in self.g.order for s in B.st if s.o == 'call']
        span, base = {}, set()
        for v, us in self.uses.items():
            if v.var is None or v.inl is True:
                continue
            l = [(rank[B], p) for u in us for B, p in self.written(u) if B in rank]
            if v.B in rank:
                l.append((rank[v.B], v.p))
            a, b = span.get(v.var, ((1 << 30, 0), (-1, 0)))
            span[v.var] = (min([a] + l), max([b] + l))
            if any(u[0] == 'v' and u[1].o == 'load' or u[0] == 's' and u[3] is not None and u[3].o == 'store' and u[3].a[0] is v for u in us):
                base.add(v.var)
        apart = set()                                    # variables read after their register went on to something else
        for v, us in self.uses.items():
            if v.var is not None and any(B is not None and v.r is not None and self.value(B, p, v.r) is not v for u in us for B, p in self.written(u)):
                apart.add(v.var)
        apart |= set(self.copies.values())
        swap, last = {}, {}
        for w in sorted(span, key=lambda w: span[w]):
            a, b = span[w]
            if w in apart:
                continue
            if w.r in front.SAVED and w.param is None:
                o = last.get(w.r)
                if o is not None and not any(a < c < b for c in calls) and (o in base) == (w in base):
                    swap[w] = o
                    continue
            last[w.r] = w
        for v in list(self.live):
            if v.var in swap:
                v.var = swap[v.var]
        for k, l in self.sets.items():
            self.sets[k] = [(swap.get(W, W), x) for W, x in l]
        self.copies = {v: swap.get(w, w) for v, w in self.copies.items()}
        self.vars = [w for w in self.vars if w not in swap]

    def ordered(self, B, l):
        """the compiler moves stores about more than loads: two stores stand in the order of their first loads"""
        us, k = [], 0                                    # a store, or a value that is named and stored at once
        while k < len(l):
            s, t = l[k], l[k + 1] if k + 1 < len(l) else None
            if s.o == 'store':
                us.append(([s], s, self.starts(s, B)))
            elif s.o == 'set' and t is not None and t.o == 'store' and t.a[1] is s.a[0] and s.a[0].inl is False and s.a[0].B is B:
                us.append(([s, t], t, self.starts(s, B, t.a[0])))
                k += 1
            else:
                us.append(([s], None, None))
            k += 1
        runs, i = set(), 0
        while i < len(us):                               # runs of p->x = p->x + ...
            j, kinds = i, []
            while j < len(us):
                c = self.adds(us[j])
                if c is None or any(us[q][2] is None or us[j][2] is None or self.tied(us[q][1], us[j][2][1], us[j][1]) or self.tied(us[j][1], us[q][2][1], us[q][1])
                                    or any(x.o == 'set' and self.reads(x.a[0], z) for x, z in ((us[q][0][0], us[j][0]), (us[j][0][0], us[q][0]))) for q in range(i, j)):
                    break
                kinds.append(c)
                j += 1
            if j - i > 1 and j - i == len(us) and B.term[0] != 'br':     # with more in the block the table does not hold
                us[i:j] = [us[i + q] for q in self.turned(kinds)]
                runs |= set(range(i, j - 1))
            i = max(j, i + 1)
        go = True
        while go:
            go = False
            for i in range(len(us) - 1):
                if i in runs:
                    continue
                (p, s, a), (q, t, b) = us[i], us[i + 1]
                if a is None or b is None or not b[0] < a[0] or self.tied(s, b[1], t) or self.tied(t, a[1], s):
                    continue
                if any(x.o == 'set' and self.reads(x.a[0], z) for x, z in ((p[0], q), (q[0], p))):
                    continue
                us[i], us[i + 1], go = us[i + 1], us[i], True
        return [s for p, _, _ in us for s in p]

    def adds(self, u):
        """is it p->x = p->x + n ('c') or p->x = p->x + p->y ('f')?"""
        s = u[1]
        if s is None or s.a[1].o not in ('add', 'sub') or len(u[0]) == 1 and s.a[1].inl is not True:
            return None
        x, y = s.a[1].a
        if x.o != 'load' or x.inl is not True or self.base(x.a[0]) != self.base(s.a[0]) or x.imm != s.imm:
            return None
        return 'c' if isc(y) else 'f' if y.o == 'load' and y.inl is True else None

    def turned(self, k):
        """the order the source has for such a run, from the order its stores came out in: tried with every run of 2 to 5"""
        if len(k) == 3 and k[0] == 'c':
            return [0, 2, 1]
        if len(k) == 5 and k[0] == 'c':
            return [0, 2, 1, 3, 4] if k[2] == 'f' and k[3:] == ['c', 'f'] else [0, 2, 1, 4, 3]
        return list(range(len(k)))

    def reads(self, v, l):
        """is value v used in one of the statements?"""
        work, seen = [x for s in l for x in s.a], set()
        while work:
            x = work.pop()
            if x is v or v.var is not None and x.var is v.var:
                return True
            if x in seen or x.o == 'phi':
                continue
            seen.add(x)
            work += x.a
        return False

    def starts(self, s, B, more=None):
        """-> (place of the first load written inside a statement, its loads) or None"""
        ls, work = [], [(x, s.o == 'set') for x in s.a] + ([(more, False)] if more is not None else [])
        while work:
            v, top = work.pop()
            if v.inl is not True and not top:
                continue
            if v.o in ('ret', 'out', 'ret2', 'phi', 'undef'):
                return None
            if v.o == 'load':
                if v.B is not B:
                    return None
                ls.append(v)
            work += [(x, False) for x in v.a]
        return (min(v.p for v in ls), ls) if ls else None

    def tied(self, s, loads, t):
        """does store s change one of the loads, or the place store t writes?"""
        if any(self.clash(v, s) for v in loads):
            return True
        x, a = self.base(s.a[0])
        y, b = self.base(t.a[0])
        a, b = a + s.imm, b + t.imm
        if x is y or x is not None and y is not None and x.o == y.o == 'sp':
            return a < b + dag.W[t.x] and b < a + dag.W[s.x]
        return not (x is None and y.o == 'sp' or y is None and x.o == 'sp')

    def fill(self):
        """the statements of each block, in order"""
        for B in self.g.order:
            l = [(s.p, 1, i, s) for i, s in enumerate(B.st)]
            l += [(p, 0, i, dag.Stmt('set', [x], 0, W, p)) for (C, p), q in self.sets.items() if C is B for i, (W, x) in enumerate(q)]
            for v, w in self.copies.items():
                if v.B is B or v.B is None and B is self.g.order[0]:
                    l.append((-1, 0, v.n, dag.Stmt('set', [v], 0, w, -1)))
            l.sort(key=lambda t: t[:3])
            out = []
            for p, _, _, s in l:
                if s.o == 'set' and s.a[0].o == 'ret' and s.a[0].B is B and s.a[0].p == p:
                    out.append((p + 0.5, s))             # a call and what takes its result
                    continue
                out.append((p, s))
            out.sort(key=lambda t: t[0])
            B.items = self.ordered(B, [s for _, s in out])
