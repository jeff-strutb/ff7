"""From blocks to if, while, for and switch. Blocks keep the order they have in the code, which is the
source's; each is written once, and what does not nest is a goto, so the meaning can never change."""
import re

import model
from dag import INV, isc, s32


SIMPLE = r'^(\w+) = ((?:\(\w+(?: \*)?\))?-?&?\w+);$'


class N:
    """a block on its way to text: st its statements, kind: fall, br, ret or switch; T, F where it goes"""

    def __init__(self):
        self.st, self.kind, self.cond, self.T, self.F, self.side, self.label, self.cases, self.x, self.late = [], 'fall', None, None, None, False, None, None, None, False


class Ctx:
    def __init__(self, brk=None, cont=None, open_=frozenset()):
        self.brk, self.cont, self.open = brk, cont, open_


def switches(g):
    """a bound test in front of a jump through a table: one switch. Before variables are made"""
    for B in list(g.order):
        t = B.term
        if t[0] != 'switch' or B.st or len(B.preds) != 1:
            continue
        A, v = B.preds[0], B.cond
        c = A.cond
        if A.term[0] != 'br' or c.o != 'cmp' or v.o != 'load' or c.x not in ('geu', 'ltu') or not isc(c.a[1]):
            continue
        out = A.term[2] if c.x == 'geu' else A.term[3]
        if (A.term[3] if c.x == 'geu' else A.term[2]) is not B or out is B:
            continue
        x, low = c.a[0], 0
        if x.o == 'add' and isc(x.a[1]):
            x, low = x.a[0], -s32(x.a[1].imm)
        n = c.a[1].imm
        A.term = ('switch', None, low, t[3][:n], out)
        A.cond = x
        shift = 1 << 20
        for r, l in B.defs.items():
            for p, v in l:
                if v.B is B:
                    v.B, v.p = A, p + shift
                A.defs.setdefault(r, []).append((p + shift, v))
        for s in dict.fromkeys(t[3][:n]):
            s.preds = list(dict.fromkeys(A if p is B else p for p in s.preds))
        g.order.remove(B)
        g.blocks.remove(B)
    g.where = {B: i for i, B in enumerate(g.order)}


TEST = {'eq': lambda a, b: a == b, 'ne': lambda a, b: a != b, 'lt': lambda a, b: a < b, 'ge': lambda a, b: a >= b, 'le': lambda a, b: a <= b, 'gt': lambda a, b: a > b}


def trees(g):
    """a tree of tests of one value against numbers: what the compiler makes of a switch with few cases"""
    phis = {}
    for v in g.phis:
        phis.setdefault(v.B, []).append(v)

    def test(B):
        c = B.cond
        return (c.a[0], c.x, s32(c.a[1].imm)) if B.term[0] == 'br' and c is not None and c.o == 'cmp' and c.x in TEST and isc(c.a[1]) else None
    for A in list(g.order):
        t = test(A) if A in g.where else None
        if t is None:
            continue
        thru = {}                                        # a jump alone between two tests -> where it goes

        def past(B):
            while B.term[0] in ('jmp', 'fall') and not B.st and not any(B.defs.values()) and len(B.preds) == 1 and B.term[1] is not B and not phis.get(B):
                thru[B] = B = B.term[1]
            return B
        x, nodes, work = t[0], [A], [A.term[2], A.term[3]]
        while work:                                      # every test that only this tree reaches
            B = past(work.pop())
            u = test(B)
            if B in nodes or u is None or u[0] is not x or B.st or len(B.preds) != 1 or phis.get(B):
                continue
            nodes.append(B)
            work += [B.term[2], B.term[3]]
        T = {B: test(B) for B in nodes}
        eq = {n for _, o, n in T.values() if o in ('eq', 'ne')}
        if len(eq) < 2 or len(T) == len(eq) and len(T) == sum(o in ('eq', 'ne') for _, o, _ in T.values()):
            continue                                     # equal or not, one after another, is a row of ifs
        made = {v for B in nodes[1:] for l in B.defs.values() for _, v in l} | {v for l in A.defs.values() for _, v in l if v.o == 'const'}
        hop = list(thru)
        out = {past(s) for B in nodes for s in B.succ()} - set(T)
        if any(d in made for s in out for v in phis.get(s, []) for d in v.a) or A in out:
            continue

        twin = {}

        def one(B):
            """a delay slot leaves copies of one small block: they count as the first of them"""
            if B not in twin:
                k = None
                if B.term[0] in ('jmp', 'fall') and not B.st and len(B.preds) == 1 and B.defs and all(v.o == 'const' for l in B.defs.values() for _, v in l) and not phis.get(B):
                    k = next((C for C in twin.values() if C.term[0] in ('jmp', 'fall') and C.term[1] is B.term[1] and len(C.preds) == 1 and not C.st
                              and {r: l[-1][1].imm for r, l in C.defs.items() if l[-1][1].o == 'const'} == {r: l[-1][1].imm for r, l in B.defs.items()}), None)
                twin[B] = k or B
            return twin[B]

        def leaf(n):
            B = A
            while B in T:
                _, o, m = T[B]
                B = past(B.term[2] if TEST[o](n, m) else B.term[3])
            return one(B)
        marks = sorted({n for _, _, n in T.values()})
        spots = sorted({n + d for n in marks for d in (-1, 0, 1)})
        ends = {leaf(marks[0] - 9), leaf(marks[-1] + 9)}
        if len(ends) != 1:
            continue
        D = ends.pop()
        want, bad = {}, False
        for a, b in zip(spots, spots[1:] + [None]):
            if leaf(a) is not D:
                want[a] = leaf(a)
            if b is not None and b - a > 1 and leaf(a + 1) is not D:
                bad = bad or b - a > 12
                want.update({n: leaf(n) for n in range(a + 1, min(b, a + 12))})
        if bad or len(want) < 2 or not eq & set(want):
            continue
        free, work = set(), [g.order[0]] if g.order[0] is not A else []
        while work:                                      # what can be reached without the tree is no body of its own
            B = work.pop()
            if B not in free and B is not A:
                free.add(B)
                work += B.succ()
        if free & set(want.values()):
            continue
        if any(set(s.preds) & set(nodes[1:]) and any(v.o == 'phi' and len({d for p, d in zip(s.preds, v.a) if p in T or p in thru}) > 1 for v in phis.get(s, [])) for s in out):
            continue
        carry = [(r, q, v) for B in nodes[1:] for r, l in B.defs.items() for q, v in l if v.B is B and v.o not in ('const', 'cmp')]
        if any(v.o in ('load', 'ret', 'ret2', 'out', 'phi', 'undef') for _, _, v in carry):
            continue
        carry.sort(key=lambda t: (nodes.index(t[2].B), t[1]))
        for k, (r, _, v) in enumerate(carry):            # what a test's block works out besides is worked out in front of the switch
            v.B, v.p = A, (1 << 20) + k
            A.defs.setdefault(r, []).append((v.p, v))
        keys = sorted(want)
        A.term = ('switch', None, 0, [want[k] for k in keys], D, keys)
        A.cond = x
        for s in out:
            s.preds = list(dict.fromkeys(A if p in T or p in thru else p for p in s.preds))
        nodes += hop
        for B in [B for B in twin if twin[B] is not B]:
            t = B.term[1]
            t.preds = [p for p in t.preds if p is not B]
            nodes.append(B)
        for B in nodes[1:]:
            g.order.remove(B)
            g.blocks.remove(B)
        g.where = {B: i for i, B in enumerate(g.order)}


def build(r):
    m = {}
    for B in r.g.blocks:
        if B in r.g.where:
            m[B] = N()
    for B, n in m.items():
        t = B.term
        n.st = r.stmts(B)
        n.side = getattr(B, 'side', False)
        if t[0] in ('fall', 'jmp'):
            n.T = m[t[1]]
        elif t[0] == 'br':
            n.kind, n.T, n.F = 'br', m[t[2]], m[t[3]]
            n.cond = ('t', B, False)
            n.late = bool(n.st) and B.items[-1].o == 'set' and B.items[-1].p > made(B, B.cond)
        elif t[0] == 'ret':
            n.kind = 'ret'
            r.at = (B, model.END)
            n.x = r.e(B.cond)[0] if B.cond is not None else ''
            if B.cond is not None and B.cond.o == 'undef':
                n.x = ''
        else:
            r.at = (B, model.END)
            n.kind = 'switch'
            if t[1] is None:
                n.x = r.i(r.e(B.cond))[0]
                n.cases = [(m[x], t[5][k] if len(t) > 5 else k + t[2]) for k, x in enumerate(t[3])]
                n.F = m[t[4]]
            else:
                n.x = r.i(r.e(B.cond))[0]
                n.st = n.st + [r.mark('a jump through a table that was not understood')]
                n.cases = [(m[x], k) for k, x in enumerate(t[3])]
                n.F = m[t[3][0]]
    return [m[B] for B in r.g.blocks if B in m and not getattr(B, 'side', False)], list(m.values())


def made(B, v, d=0):
    """the last place of block B that works on the value v before the branch itself"""
    return max([made(B, x, d + 1) for x in v.a if d < 9 and x.o not in ('phi', 'param')] + [v.p if v.B is B and d and v.p is not None else -1])


def negate(c):
    if c[0] == 't':
        return ('t', c[1], not c[2])
    return ('||' if c[0] == '&&' else '&&', [negate(x) for x in c[1]])


def join(op, a, b):
    l = (a[1] if a[0] == op else [a]) + (b[1] if b[0] == op else [b])
    return (op, l)


def show(r, c, top=True):
    if c[0] == 't':
        B, neg = c[1], c[2]
        r.at = (B, model.END)
        v = B.cond
        if v.o == 'cmp' and v.inl is True:
            t = r.cmp(INV[v.x] if neg else v.x, *v.a)
        else:
            t = r.e(v)
            t = (t[0] + (' == 0' if neg else ' != 0'), 9)
        return t[0]
    x = [show(r, y, False) if y[0] == 't' else '(%s)' % show(r, y) for y in c[1]]
    return (' %s ' % c[0]).join(x)


def collapse(L, every):
    """tests in a row that share a way out are one && or ||"""
    go = True
    while go:
        go = False
        cnt = {}
        for n in every:
            for x in [n.T, n.F] + ([c for c, _ in n.cases] if n.cases else []):
                if x is not None:
                    cnt[x] = cnt.get(x, 0) + 1
        for k in range(len(L) - 1):
            A, B = L[k], L[k + 1]
            if A.kind != 'br' or B.kind != 'br' or B.st or A.F is not B or cnt.get(B) != 1 or A.T is B:
                continue
            if A.T is B.T or A.T.side and B.T.side and A.T.kind == B.T.kind and A.T.st == B.T.st and A.T.x == B.T.x and A.T.T is B.T.T:
                A.cond = join('||', A.cond, B.cond)
            elif A.T is B.F:
                A.cond, A.T = join('&&', negate(A.cond), B.cond), B.T
            else:
                continue
            A.F = B.F
            L.remove(B)
            every.remove(B)
            go = True
            break


class Shape:
    def __init__(self, r):
        self.r = r
        self.L, self.every = build(r)
        collapse(self.L, self.every)
        self.pos = {n: k for k, n in enumerate(self.L)}
        self.labels = 0

    def go(self, T, follow, ctx, depth=0):
        """the statements that lead to T from a place that would go on at follow"""
        if T is follow:
            return []
        if T.side and depth < 8:
            if T.kind == 'ret':
                return T.st + ['return %s;' % T.x if T.x else 'return;']
            return T.st + self.go(T.T, follow, ctx, depth + 1)
        if T is ctx.brk:
            return ['break;']
        if T is ctx.cont:
            return ['continue;']
        if T.kind == 'ret' and not T.st and not T.x:
            return ['return;']
        if T.label is None:
            self.labels += 1
            T.label = 'L%d' % self.labels
        return ['goto %s;' % T.label]

    def seq(self, i, j, nxt, ctx):
        L, out, k = self.L, [], i
        while k < j:
            n = L[k]
            follow = L[k + 1] if k + 1 < j else nxt
            if n not in ctx.open:
                b = next((q for q in range(j - 1, k - 1, -1) if self.back(L[q], n)), None)
                if b is not None:
                    out += self.loop(k, b, L[b + 1] if b + 1 < j else nxt, ctx, out)
                    k = b + 1
                    continue
            out.append(('L', n))
            out += n.st
            if n.kind == 'ret':
                out.append('return %s;' % n.x if n.x else 'return;')
                k += 1
                continue
            if n.kind == 'fall':
                out += self.go(n.T, follow, ctx)
                k += 1
                continue
            if n.kind == 'switch':
                k = self.switch(n, k, j, nxt, ctx, out)
                continue
            T = n.T
            t = self.pos.get(T, -1)
            if T.side and T.kind == 'fall' and T.st and n.F is follow and k + 1 < j:       # one arm fits the delay slot
                u = self.pos.get(T.T, -1)
                if T.T is nxt and not k < u < j:
                    u = j
                if k + 1 < u <= j and (u < j or T.T is nxt or j == len(L)) and T.T is not ctx.brk:
                    b = self.seq(k + 1, u, T.T, ctx)
                    out.append(('b', 'if (%s)' % self.text(negate(n.cond)), b, ''))
                    out.append(('b', 'else', T.st, ''))
                    k = u
                    continue
            if t == len(L) - 1 and j == len(L) and t == k + 2 and T.kind == 'ret' and L[k + 1].kind == 'ret' and T.x and L[k + 1].x and self.enters(T) == 1:
                a, b = self.seq(k + 1, t, T, ctx), self.seq(t, j, nxt, ctx)       # the compiler changes over two arms that both return
                out.append(('b', 'if (%s)' % self.text(n.cond), b, ''))
                out += a
                k = j
                continue
            if T is nxt and not (k < t < j):
                t = j
            if T is n.F:
                k += 1
                continue
            if k < t <= j and (t < j or T is nxt or t == j == len(L)):
                last = L[t - 1]
                U = last.T if last.kind == 'fall' and last.T is not T else None
                u = self.pos.get(U, -1) if U is not None else -1
                if U is not None and U is nxt and not t < u < j:
                    u = j
                if U is not None and t < u <= j and (u < j or U is nxt or j == len(L)) and t - 1 > k and not any(self.leads(L[q], T) for q in range(k + 1, t)):
                    a = self.seq(k + 1, t, U, ctx)
                    b = self.seq(t, u, U, ctx)
                    if a and b:
                        out.append(('b', 'if (%s)' % self.text(negate(n.cond)), a, ''))
                        out.append(('b', 'else', b, ''))
                    elif a:
                        out.append(('b', 'if (%s)' % self.text(negate(n.cond)), a, ''))
                    else:
                        out.append(('b', 'if (%s)' % self.text(n.cond), b, ''))
                    k = u
                    continue
                a = self.seq(k + 1, t, T, ctx)
                if n.late and self.either(out, n, a):
                    k = t
                    continue
                self.arm(out, self.text(negate(n.cond)), a)
                k = t
                continue
            if n.F is not follow and n.F is not L[k + 1] if k + 1 < len(L) else n.F is not follow:
                out.append(('b', 'if (%s)' % self.text(n.cond), self.go(T, None, ctx), ''))
                out += self.go(n.F, follow, ctx)
                k += 1
                continue
            out.append(('b', 'if (%s)' % self.text(n.cond), self.go(T, None, ctx), ''))
            if k + 1 >= j:
                out += self.go(n.F, follow, ctx)
            k += 1
        return out

    def either(self, out, n, a):
        """x = b; if (c) x = a; with the test worked out before b: the compiler made it from an if with an else"""
        l = [x for x in a if not (isinstance(x, tuple) and x[0] == 'L' and x[1].label is None)]
        if len(l) != 1 or not isinstance(l[0], str) or not out or out[-1] is not n.st[-1]:
            return False
        x, y = re.match(SIMPLE, out[-1]), re.match(r'^(\w+) = (.*);$', l[0])
        c = self.text(negate(n.cond))
        if not x or not y or x[1] != y[1] or re.search(r'\b%s\b' % x[1], y[2] + ' ' + c):
            return False
        b = out.pop()
        out.append(('b', 'if (%s)' % c, a, ''))
        out.append(('b', 'else', [b], ''))
        return True

    def enters(self, n):
        return sum(x is n for m in self.every for x in [m.T, m.F] + [c for c, _ in m.cases or []])

    def arm(self, out, c, a):
        real = [x for x in a if not (isinstance(x, tuple) and x[0] == 'L' and x[1].label is None)]
        if real and isinstance(real[-1], tuple) and real[-1][0] == 'b':
            q = real[-1]
            if q[1] == 'do' and len(real) == 1 and q[3] == ' while (%s);' % c:
                out.append(('b', 'while (%s)' % c, q[2], ''))
                return
            f = re.match(r'for \((\w+) = (-?\w+); (.*); ', q[1])
            if f and len(real) == 1:
                i, n, t = f.groups()
                x = re.match(r'^%s (<|>|<=|>=|!=) (.*)$' % i, t)
                if x and c in ('%s %s %s' % (n, x.group(1), x.group(2)), '%s %s %s' % (x.group(2), {'<': '>', '>': '<', '<=': '>=', '>=': '<=', '!=': '!='}[x.group(1)], n)):
                    out.append(q)
                    return
        out.append(('b', 'if (%s)' % c, a, ''))

    def text(self, c):
        return show(self.r, c)

    def leads(self, a, n):
        """does one of the ways out of a go to n?"""
        for x in [a.T, a.F] if a.kind == 'br' else [c for c, _ in a.cases] + [a.F] if a.kind == 'switch' else [a.T]:
            while x is not None and x.side:
                x = x.T
            if x is n:
                return True
        return False

    def back(self, a, n):
        if a.kind == 'switch':
            return any(c is n for c, _ in a.cases) or a.F is n
        T = a.T
        while T is not None and T.side:
            T = T.T
        return T is n

    def loop(self, k, b, exit_, ctx, before):
        L, n, z = self.L, self.L[k], self.L[b]
        op = ctx.open | {n}
        if z.kind == 'br' and z.T is n:                  # the test stands at the bottom
            one = Ctx(exit_, None if z.st else z, op)
            body = self.seq(k, b, z, one) if b > k else [('L', n)]
            if b > k:
                body.append(('L', z))
            body += z.st
            return [self.counted(('b', 'do', body, ' while (%s);' % self.text(z.cond)), before)]
        if n.kind == 'br' and not n.st and n.T is exit_ and z.kind == 'fall' and b > k:
            body = self.seq(k + 1, b + 1, n, Ctx(exit_, n, op))
            return [('L', n), ('b', 'while (%s)' % self.text(negate(n.cond)), body, '')]
        body = self.seq(k, b + 1, n, Ctx(exit_, n, op))
        return [('b', 'while (1)', body, '')]

    def counted(self, q, before):
        """do { ...; i++; } while (i < n) behind i = 0 is a for"""
        body = q[2]
        cond = q[3][8:-2]
        if not body or not isinstance(body[-1], str):
            return q
        m = re.match(r'^(\w+)(\+\+|--| [+-]= \w+);$', body[-1])
        c = re.match(r'^(\w+) (<|>|<=|>=|!=) (.+)$', cond)
        if not m or not c or c.group(1) != m.group(1) or self.has(body, 'continue;') or any(isinstance(x, tuple) and x[0] == 'L' and x[1].label for x in body[1:]):
            return q
        i = m.group(1)
        at = None
        for d in range(len(before) - 1, max(-1, len(before) - 7), -1):
            x = before[d]
            if isinstance(x, tuple) and x[0] == 'L' and x[1].label is None:
                continue
            if not isinstance(x, str):
                break
            s = re.match(r'^%s = (-?\w+);$' % i, x)
            if s and re.match(r'^-?(0x[0-9A-F]+|\d+)$', s.group(1)):
                at = (d, s.group(1))
                break
            if re.search(r'\b%s\b' % i, x):
                break
        if at is None:
            return q
        lim = c.group(3)
        if re.match(r'^-?(0x[0-9A-F]+|\d+)$', lim):
            a, z = int(at[1], 0), int(lim, 0)
            if not {'<': a < z, '>': a > z, '<=': a <= z, '>=': a >= z, '!=': a != z}[c.group(2)]:
                return q
        else:
            q = ('g',) + q[1:]                           # a test that may fail at once: only right behind the same test
            return ('b', 'do', body, q[3])
        more = []                                        # constants set after the counter keep their place behind it
        for x in before[at[0] + 1:]:
            if not isinstance(x, str):
                continue
            if not re.match(r'^\w+ = -?(0x[0-9A-F]+|\d+);$', x):
                more = []
                break
            more.append(x[:-1])
        if more:
            before[at[0]:] = [x for x in before[at[0]:] if not isinstance(x, str)]
        else:
            del before[at[0]]
        return ('b', 'for (%s; %s; %s)' % (', '.join(['%s = %s' % (i, at[1])] + more), cond, body[-1][:-1]), body[:-1], '')

    def has(self, body, t):
        return any(x == t or isinstance(x, tuple) and x[0] == 'b' and self.has(x[2], t) for x in body)

    def switch(self, n, k, j, nxt, ctx, out):
        L, pos = self.L, self.pos
        ts = [pos[c] for c, _ in n.cases if k < pos.get(c, -1) < j]
        d = pos.get(n.F, -1)
        if n.F is nxt and not k < d < j:
            d = j
        last = max(ts + ([d] if k < d <= j else []) or [k])
        ex = {}
        for q in range(k + 1, min(last, j)):
            x = L[q]
            for T in ([x.T] if x.kind in ('fall', 'br') else []):
                while T is not None and T.side:
                    T = T.T
                p = pos.get(T, -1)
                if T is nxt and not k < p < j:
                    p = j
                if last <= p <= j and T is not None:
                    ex[p] = ex.get(p, 0) + 1
        E = max(ex, key=lambda p: (ex[p], -p)) if ex else (last if d == last and last <= j or last == j else None)
        if E is None:                                    # the last body runs to the end of what is around it
            E = j
        X = nxt if E == j else L[E]
        one = Ctx(X, ctx.cont, ctx.open)
        first = {}
        for c, v in n.cases:
            first.setdefault(c, []).append(v)
        body = []
        cuts = sorted({pos[c] for c in first if k < pos.get(c, -1) < E} | ({d} if k < d < E else set()))
        if not cuts or cuts[0] > k + 1:
            cuts = [k + 1] + cuts if k + 1 < E else cuts
        away = [(c, v) for c, v in first.items() if not k < pos.get(c, -1) < E and c is not X]
        if n.F is not X and X in first:                  # numbers that do nothing while the others do something
            body += [('C', x) for x in first[X]]
            body.append('break;')
        for c, v in away:
            if c is n.F:
                continue
            body += [('C', x) for x in v]
            body += self.go(c, None, one)
        if n.F is not X and not k < d < E:
            body.append(('C', None))
            body += self.go(n.F, None, one)
        for a, b in zip(cuts, cuts[1:] + [E]):
            for v in first.get(L[a], []):
                if L[a] is not n.F:
                    body.append(('C', v))
            if L[a] is n.F:
                body.append(('C', None))
            body += self.seq(a, b, L[b] if b < E else None, one)
            if b == E and (not body or body[-1] not in ('break;', 'return;') and not str(body[-1]).startswith(('return ', 'goto ', 'continue'))):
                tail = L[b - 1]
                if tail.kind != 'ret' and not (tail.kind == 'fall' and tail.T is not X):
                    body.append('break;')
        out.append(('b', 'switch (%s)' % n.x, body, ''))
        return E

    def render(self, l, depth, out):
        pad = '    ' * depth
        l = [x for x in l if not (isinstance(x, tuple) and x[0] == 'L' and x[1].label is None)]
        for q, x in enumerate(l):
            if isinstance(x, str):
                out.append(pad + x)
            elif x[0] == 'L':
                more = any(not (isinstance(y, tuple) and y[0] in 'LC') for y in l[q + 1:q + 2])
                out.append('    ' * (depth - 1) + x[1].label + (':' if more else ':;'))
            elif x[0] == 'C':
                out.append('    ' * (depth - 1) + ('case %d:' % x[1] if x[1] is not None else 'default:'))
                if q + 1 == len(l):
                    out.append(pad + 'break;')
            else:
                _, head, body, tail = x
                inner = [y for y in body if not (isinstance(y, tuple) and y[0] == 'L' and y[1].label is None)]
                if head == 'else' and inner and isinstance(inner[0], tuple) and inner[0][0] == 'b' and inner[0][1].startswith('if (') and all(isinstance(y, tuple) and y[0] == 'b' and y[1] == 'else' for y in inner[1:]) and len(inner) < 3:
                    sub = []
                    self.render(inner, depth, sub)
                    out[-1] = pad + '} else ' + sub[0].strip()
                    out += sub[1:]
                    continue
                if head == 'else':
                    out[-1] = pad + '} else {'
                else:
                    out.append(pad + head + ' {')
                self.render(body, depth + 1, out)
                out.append(pad + '}' + tail)


def body(r):
    s = Shape(r)
    t = s.seq(0, len(s.L), None, Ctx())
    while t and t[-1] == 'return;':
        t.pop()
    out = []
    s.render(t, 1, out)
    return out
