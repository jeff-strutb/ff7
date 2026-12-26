"""From blocks of operations to values: who sets what, who uses it, and which macro it was."""
import front
from front import HI, LO, Op
from grade import GP                                     # the kernel's small data

M32 = 0xffffffff
CLOB = set(front.CLOBBER)
COMM = {'add', 'and', 'or', 'xor', 'mul', 'mulu', 'mulh', 'mulhu'}
PURE = {'const', 'sp', 'param', 'undef', 'phi', 'add', 'sub', 'mul', 'mulu', 'mulh', 'mulhu', 'div', 'divu', 'rem', 'remu', 'and', 'or', 'xor',
        'nor', 'sll', 'srl', 'sra', 'slt', 'sltu', 'round', 'abs', 'cmp', 'sext16', 'zext16', 'sext8', 'zext8', 'load', 'mul64', 'shr64', 'neg', 'not', 'read'}
W = {'lw': 4, 'sw': 4, 'lh': 2, 'lhu': 2, 'sh': 2, 'lb': 1, 'lbu': 1, 'sb': 1, 'ulw': 4, 'usw': 4, 'lwl': 4, 'lwr': 4, 'swl': 4, 'swr': 4}
INV = {'eq': 'ne', 'ne': 'eq', 'lt': 'ge', 'ge': 'lt', 'le': 'gt', 'gt': 'le', 'ltu': 'geu', 'geu': 'ltu', 'leu': 'gtu', 'gtu': 'leu'}
SWAP = {'eq': 'eq', 'ne': 'ne', 'lt': 'gt', 'gt': 'lt', 'le': 'ge', 'ge': 'le', 'ltu': 'gtu', 'gtu': 'ltu', 'leu': 'geu', 'geu': 'leu'}


def s32(x):
    x &= M32
    return x - (1 << 32) if x >> 31 else x


class V:
    """a value. o: its operation; a: the values it is made of; imm; x: more; B, p: the block and place of
    its definition; r: the register it was put in; at: the address stood in the assembler's register"""
    __slots__ = ('o', 'a', 'imm', 'x', 'B', 'p', 'r', 'at', 'uses', 'n', 'var', 'live', 'slot', 'inl', 'k', 'ty', 'pos')
    count = 0

    def __init__(self, o, a=(), imm=0, x=None, B=None, p=-1, r=None):
        self.o, self.a, self.imm, self.x, self.B, self.p, self.r = o, list(a), imm, x, B, p, r
        self.at = self.slot = self.live = self.inl = False
        self.uses, self.var, self.k, self.ty, self.pos = [], None, -1, None, None
        V.count += 1
        self.n = V.count

    def __repr__(self):
        return '%s#%d' % (self.o, self.n)


class Stmt:
    """something that must happen, in order: store, call, gte, odd, set (a variable), copy (a record)"""

    def __init__(self, o, a=(), imm=0, x=None, p=0, k=-1):
        self.o, self.a, self.imm, self.x, self.p, self.k, self.v, self.nargs = o, list(a), imm, x, p, k, None, 0


def const(n):
    return V('const', (), n & M32)


class Graph:
    """the values of a routine. After it: block.st the statements, block.cond the value of its test"""

    def __init__(self, code, facts):
        self.c, self.facts = code, facts
        self.blocks = code.blocks
        self.phis = []
        self.cur = {B: {} for B in self.blocks}
        self.sealed, self.open = set(), {}
        self.done = set()
        self.params = {}
        self.run()

    # ---- which value a register holds
    def entry(self, r):
        if r == 0:
            return const(0)
        if r == 29:
            return V('sp', (), 0)
        if r == 28:
            return const(GP)
        if r in self.params:
            return self.params[r]
        v = V('param' if r in (4, 5, 6, 7) or isinstance(r, str) and r[0] == 'p' else 'undef', (), 0, r, self.blocks[0], -1, r)
        self.params[r] = v
        return v

    def read(self, B, r):
        if r == 0:
            return const(0)
        if r == 29 and not self.c.weird:
            return V('sp', (), 0)
        c = self.cur[B]
        if r in c:
            return self.find(c[r])
        if B is self.blocks[0]:
            v = self.entry(r)
        elif B not in self.sealed:
            v = V('phi', (), 0, None, B, -1, r)
            self.open.setdefault(B, {})[r] = v
        elif len(B.preds) == 1:
            v = self.read(B.preds[0], r)
        else:
            v = V('phi', (), 0, None, B, -1, r)
            c[r] = v
            self.fill(v, B, r)
            v = self.find(v)
        c[r] = v
        return v

    def fill(self, v, B, r):
        v.a = [self.read(p, r) for p in B.preds]
        self.phis.append(v)
        self.trivial(v)

    def trivial(self, v):
        s = {self.find(x) for x in v.a} - {v}
        if len(s) == 1:
            self.fwd[v] = s.pop()
            return True
        return False

    def find(self, v):
        while v in self.fwd:
            v = self.fwd[v]
        return v

    def run(self):
        import sys
        sys.setrecursionlimit(20000)
        self.fwd = {}
        order, seen = [], set()
        stack = [(self.blocks[0], iter(self.blocks[0].succ()))]
        seen.add(self.blocks[0])
        while stack:
            B, it = stack[-1]
            for s in it:
                if s not in seen:
                    seen.add(s)
                    stack.append((s, iter(s.succ())))
                    break
            else:
                order.append(B)
                stack.pop()
        order.reverse()
        self.order = order
        self.where = {B: i for i, B in enumerate(order)}
        for B in order:
            if all(p in self.done for p in B.preds):
                self.sealed.add(B)
            self.block(B)
            self.done.add(B)
            for s in order:
                if s not in self.sealed and all(p in self.done for p in s.preds):
                    self.sealed.add(s)
                    for r, v in list(self.open.pop(s, {}).items()):
                        self.fill(v, s, r)
        go = True
        while go:
            go = False
            for v in self.phis:
                if v not in self.fwd and self.trivial(v):
                    go = True
        self.phis = [v for v in self.phis if v not in self.fwd]
        f = self.find
        memo = set()

        def fix(v):
            st = [v]
            while st:
                v = st.pop()
                if v in memo:
                    continue
                memo.add(v)
                v.a = [f(x) for x in v.a]
                st += v.a
        for v in self.phis:
            fix(v)
        for B in order:
            for s in B.st:
                s.a = [f(x) for x in s.a]
                for x in s.a:
                    fix(x)
                if s.v is not None:
                    fix(s.v)
            if B.cond is not None:
                B.cond = f(B.cond)
                fix(B.cond)

    def block(self, B):
        c, st = self.cur[B], []
        B.st, B.cond, B.defs = st, None, {}
        for p, o in enumerate(B.ops):
            a = [self.read(B, r) for r in o.a]
            v = None
            if o.o == 'const':
                v = const(o.imm)
            elif o.o == 'addi' and a[0].o == 'const' and a[0].x is None and o.a[0] != 0:
                v = const(a[0].imm + o.imm)              # the whole of an address in a register
                v.x = 'la'
            elif o.o == 'ori' and a[0].o == 'const':
                v = const(a[0].imm | o.imm)
                v.x = 'num'
            elif o.o == 'move':
                v = a[0]
                if o.x == 'slot' and o.d not in range(34):
                    v = V('copy', a)
            elif o.o in ('addi', 'andi', 'ori', 'xori', 'slli', 'srli', 'srai', 'slti', 'sltiu'):
                v = V({'slti': 'slt', 'sltiu': 'sltu'}.get(o.o, o.o[:-1]), [a[0], const(o.imm)])
            elif o.o == 'cond':
                v = V('cmp', a if len(a) == 2 else a + [const(0)], 0, o.x)
            elif o.o == 'load':
                v = V('load', a, o.imm, o.x)
                v.at = o.a[0] == 1
            elif o.o == 'store':
                s = Stmt('store', a, o.imm, o.x, p, o.k)
                s.at = o.a[0] == 1
                st.append(s)
            elif o.o == 'copy':
                st.append(Stmt('copy', a, o.imm, o.x, p, o.k))
            elif o.o in ('call', 'callr'):
                self.call(B, o, a, p)
            elif o.o == 'gte':
                s = Stmt('gte', a, o.imm, o.x, p, o.k)
                st.append(s)
                if o.d is not None:
                    v = V('out', (), 0, s)
                    s.v = v
            elif o.o == 'odd':
                s = Stmt('odd', a, 0, o.x, p, o.k)
                st.append(s)
                if o.d is not None:
                    v = V('out', (), 0, s)
                    s.v = v
            else:
                v = V(o.o, a, o.imm, o.x)
            if o.d is not None and v is not None:
                if v.B is None:
                    v.B, v.p, v.r, v.slot, v.k = B, p, o.d, o.slot, o.k
                c[o.d] = v
                B.defs.setdefault(o.d, []).append((p, v))
        t = B.term
        if t[0] in ('br', 'switch'):
            B.cond = self.read(B, t[1])
        elif t[0] == 'ret' and self.facts.returns(self.c.f):
            B.cond = self.read(B, 2)

    def call(self, B, o, a, p):
        n, k = self.facts.args(self.c.f, o)
        s = Stmt('call', [], 0, o.x if o.o == 'call' else None, p, o.k)
        if n is None:                                    # nothing known: what was set up since the last call
            n = 0
            last = max([q for q, x in enumerate(B.ops[:p]) if x.o in ('call', 'callr')], default=-1)
            got = {x.d for x in B.ops[last + 1:p]}
            while n < 4 and 4 + n in got:
                n += 1
            k = 0
            if n == 4:
                off = 16
                while any(x.o == 'store' and x.a[0] == 29 and x.imm == off for x in B.ops[last + 1:p]):
                    off += 4
                    k += 1
        elif n == 4 and o.o == 'call':
            k = max(k, self.c.outgoing(B, max([q for q, x in enumerate(B.ops[:p]) if x.o in ('call', 'callr')], default=-1), p))
        regs = [self.read(B, 4 + q) for q in range(min(n, 4))]
        import rom
        while regs and not k and regs[-1].o == 'undef' and o.o == 'call' and rom.where(self.c.f.seg, o.x) != self.c.f.seg:
            regs.pop()
        extra = []
        for q in range(k):
            off = 16 + 4 * q
            m = next((x for x in reversed(B.st) if x.o == 'store' and x.a[0].o == 'sp' and x.a[0].imm + x.imm == off), None)
            if m is None:
                m2 = self.cur[B].get('s%d' % off)
                extra.append(m2 if m2 is not None else V('undef', (), 0, 'stack'))
                if m2 is None:
                    self.c.odd.append('an argument on the stack was not found')
                continue
            B.st.remove(m)
            extra.append(m.a[1])
        s.fn = a[0] if o.o == 'callr' else None
        s.a = regs + extra + ([a[0]] if s.fn is not None else [])
        s.nargs = len(regs) + len(extra)
        v = V('ret', (), 0, s, B, p, 2)
        s.v = v
        B.st.append(s)
        for r in CLOB:
            self.cur[B][r] = V('undef', (), 0, 'call', B, p, r)
        self.cur[B][2] = v
        self.cur[B][3] = V('ret2', [v], 0, s, B, p, 3)
        for r in CLOB:
            B.defs.setdefault(r, []).append((p, self.cur[B][r]))


# ---- what the compiler made of an expression, turned back

def isc(v, n=None):
    return v.o == 'const' and (n is None or v.imm == n & M32)


def factor(v, memo):
    """v = x * n for the sll/addu/subu chains -> (x, n, how many steps)"""
    if v in memo:
        return memo[v]
    r = (v, 1, 0)
    if v.o == 'sll' and isc(v.a[1]):
        x, n, k = factor(v.a[0], memo)
        r = (x, n << v.a[1].imm, k + 1)
    elif v.o in ('add', 'sub') and v.a[0].o != 'const' and v.a[1].o != 'const':
        x, n, k = factor(v.a[0], memo)
        y, m, j = factor(v.a[1], memo)
        if x is y and (k or j):
            r = (x, n + m if v.o == 'add' else n - m, k + j + 1)
        elif v.o == 'sub' and isc(v.a[0], 0):
            r = (y, -m, j + 1)
    elif v.o == 'neg' and v.a[0].o != 'const':
        y, m, j = factor(v.a[0], memo)
        if j:
            r = (y, -m, j + 1)
    if not 0 < abs(r[1]) < 1 << 31:
        r = (v, 1, 0)
    memo[v] = r
    return r


def magic(m, sh, signed, bits=32):
    """the divisor a multiplier and a shift stand for, or None"""
    top = 1 << (bits + sh)
    for d in {(top + m - 1) // m, top // m}:
        if d > 1 and not d & d - 1 == 0:
            q = top // d + 1
            if q == m or not signed and q == m:
                return d
            # the compiler takes the smallest shift that is exact
    return None


def simplify(g):
    """one pass over every value, inner ones first"""
    memo, done, far = {}, set(), {}

    def new(v, o, a, imm=0, x=None):
        v.o, v.a, v.imm, v.x = o, list(a), imm, x

    def one(v):
        o, a = v.o, v.a
        if o in ('add', 'sub') and isc(a[1]) and a[0].o == 'add' and isc(a[0].a[1]) and o == 'add':
            pass
        if o == 'add':
            if isc(a[0]) and isc(a[1]):
                la = next((x.imm for x in a if x.x == 'la'), None)
                new(v, 'const', (), a[0].imm + a[1].imm & M32)
                if la is not None:
                    far[v] = la
            elif isc(a[1], 0):
                pass
            elif a[0].o == 'sp' and isc(a[1]):
                new(v, 'sp', (), a[0].imm + s32(a[1].imm))
        elif o == 'or' and isc(a[0]) and isc(a[1]):
            new(v, 'const', (), a[0].imm | a[1].imm)
        elif o == 'or' and {a[0].o, a[1].o} == {'srl', 'sll'}:
            l, h = (a[0], a[1]) if a[0].o == 'srl' else (a[1], a[0])
            if l.a[0].o == 'mul' and h.a[0].o == 'mulh' and isc(l.a[1]) and isc(h.a[1], 32 - l.a[1].imm) and l.a[0].k == h.a[0].k:
                new(v, 'mul64', l.a[0].a, l.a[1].imm)
        elif o == 'sll' and isc(a[0]) and isc(a[1]):
            new(v, 'const', (), a[0].imm << a[1].imm & M32)
        elif o == 'sub' and isc(a[0], 0):
            new(v, 'neg', [a[1]])
        elif o == 'nor':
            if isc(a[1], 0):
                new(v, 'not', [a[0]])
            elif isc(a[0], 0):
                new(v, 'not', [a[1]])
        elif o == 'sra' and isc(a[1]):
            n, x = a[1].imm, a[0]
            if x.o == 'sll' and isc(x.a[1]):
                m = x.a[1].imm
                for w in (16, 24):
                    if m == w and n >= w or w == 16 and m == 16 and n >= 8 or w == 24 and m == 24 and n >= 16:
                        e = V('sext%d' % (32 - w), [x.a[0]], 0, None, v.B, v.p, v.r)
                        e.k = v.k
                        if n == w:
                            new(v, e.o, e.a)
                        elif n > w:
                            new(v, 'sra', [e, const(n - w)])
                        else:
                            new(v, 'sll', [e, const(w - n)])
                        break
                    elif m > w and n == w and w == 16:
                        e = V('sll', [x.a[0], const(m - w)], 0, None, v.B, v.p, v.r)
                        new(v, 'sext16', [e])
                        break
            elif x.o == 'round' and x.imm == (1 << n) - 1:
                new(v, 'div', [x.a[0], const(1 << n)], 0, 'pow2')
            if v.o == 'sra' and n == 1 and x.o == 'add':
                p, q = x.a if x.a[1].o == 'srl' else x.a[::-1]
                if q.o == 'srl' and isc(q.a[1], 31) and (same(q.a[0], p) or q.a[0].o == 'sll' and isc(q.a[0].a[1], 16) and wide(q.a[0].a[0], p)):
                    new(v, 'div', [p, const(2)], 0, 'pow2')
        elif o == 'srl' and isc(a[1]):
            n, x = a[1].imm, a[0]
            if x.o == 'mulhu' and isc(x.a[1]) or x.o == 'mulhu' and isc(x.a[0]):
                y, m = (x.a[0], x.a[1].imm) if isc(x.a[1]) else (x.a[1], x.a[0].imm)
                d = magic(m, n, False)
                if d:
                    new(v, 'divu', [y, const(d)])
            elif x.o == 'sll' and isc(x.a[1], 16) and n == 16:
                new(v, 'zext16', [x.a[0]])
            elif x.o == 'sll' and isc(x.a[1], 24) and n == 24:
                new(v, 'zext8', [x.a[0]])
        elif o == 'and' and isc(a[1], 0xffff):
            new(v, 'zext16', [a[0]])
        elif o == 'and' and isc(a[1], 0xff):
            new(v, 'zext8', [a[0]])
        elif o == 'mul' and isc(a[0]) and not isc(a[1]):
            v.a = [a[1], a[0]]
        elif o == 'sltu':
            if isc(a[1], 1):
                x = a[0]
                if x.o == 'xor':
                    new(v, 'cmp', x.a, 0, 'eq')
                else:
                    new(v, 'cmp', [x, const(0)], 0, 'eq')
            elif isc(a[0], 0):
                x = a[1]
                if x.o == 'xor':
                    new(v, 'cmp', x.a, 0, 'ne')
                else:
                    new(v, 'cmp', [x, const(0)], 0, 'ne')
            else:
                new(v, 'cmp', a, 0, 'ltu')
        elif o == 'slt':
            new(v, 'cmp', a, 0, 'lt')
        elif o == 'xor' and isc(a[1], 1) and a[0].o == 'cmp':
            new(v, 'cmp', a[0].a, 0, INV[a[0].x])
        elif o == 'cmp':
            l, r = a
            if v.x in ('lt', 'le', 'gt', 'ge', 'eq', 'ne') and isc(r, 0) and l.o == 'sll' and isc(l.a[1]) and l.a[1].imm in (16, 24):
                l = V('sext%d' % (32 - l.a[1].imm), [l.a[0]], 0, None, l.B, l.p, l.r)       # only the sign and zero count
                l.k = a[0].k
                v.a = a = [l, r]
            if v.x in ('eq', 'ne') and isc(r, 0) and l.o == 'cmp':
                new(v, 'cmp', l.a, 0, INV[l.x] if v.x == 'eq' else l.x)
            elif v.x in ('eq', 'ne') and isc(l, 0) and not isc(r):
                v.a = [r, l]
        if v.o == 'sub':
            divide(v)
            if v.o == 'sub':
                modulo(v)

    def divide(v):
        """mfhi, added, shifted, less the sign: a division by a constant"""
        if v.o != 'sub':
            return
        q, s = v.a
        if not (s.o == 'sra' and isc(s.a[1])):
            return
        flip = False
        if q.o == 'sra' and isc(q.a[1], 31) and not isc(s.a[1], 31):
            q, s, flip = s, q, True
        x = s.a[0]
        sx = s.a[1].imm
        if sx == 15 and x.o == 'sext16' or sx == 31 or sx == 7 and x.o == 'sext8':
            pass
        else:
            return
        n = 0
        if q.o == 'sra' and isc(q.a[1]):
            n, q = q.a[1].imm, q.a[0]
        neg = 0
        if q.o == 'add' and (q.a[0].o == 'mulh' and same(q.a[1], x) or q.a[1].o == 'mulh' and same(q.a[0], x)):
            q = q.a[0] if q.a[0].o == 'mulh' else q.a[1]
            neg = 1
        if q.o != 'mulh':
            return
        y, m = (q.a[0], q.a[1]) if isc(q.a[1]) else (q.a[1], q.a[0])
        if not isc(m) or not same(y, x):
            return
        mm = m.imm
        if (mm >> 31) != neg:
            return
        d = magic(mm, n, True)
        if d:
            new(v, 'div', [x, const(-d if flip else d)], 0, 'magic')

    def modulo(v):
        """x - x / n * n"""
        x, y = v.a
        b, n, k = factor(y, memo)
        if y.o in ('mul',) and isc(y.a[1]):
            b, n = y.a[0], y.a[1].imm
        if b.o in ('div', 'divu') and isc(b.a[1], n) and same(b.a[0], x):
            new(v, 'rem' if b.o == 'div' else 'remu', [x, const(n)], 0, 'const')
        elif b.o in ('div', 'divu') and b.x is None and y.o == 'mul':
            pass

    def visit(r):
        st = [(r, 0)]
        while st:
            v, k = st.pop()
            if k == 0:
                if v in done:
                    continue
                done.add(v)
                st.append((v, 1))
                if v.o != 'phi':
                    st += [(x, 0) for x in v.a]
            else:
                one(v)
    for v in g.phis:
        visit(v)
    for v in g.phis:
        for x in v.a:
            visit(x)
    for B in g.order:
        for s in B.st:
            for x in s.a:
                visit(x)
        if B.cond is not None:
            visit(B.cond)
    g.pairs = set()                                      # addresses made from one another: they lie in one object
    for v, la in far.items():
        us = [x for x in done if x.o not in ('cmp', 'slt', 'sltu', 'phi') and any(y is v for y in x.a)] + [s for B in g.order for s in B.st if any(y is v for y in s.a)]
        if us and abs(v.imm - la) < 0x80:
            v.x = 'la'
            g.pairs.add((la, v.imm))
    return memo


def rows(g):
    """a pointer that steps through a table beside the loop's counter is table[i] in the source: the compiler makes the pointer"""
    by = {}
    for v in g.phis:
        by.setdefault(v.B, []).append(v)
    uses = {}
    seen, work = set(), [x for B in g.order for s in B.st for x in s.a] + [B.cond for B in g.order if B.cond is not None]
    while work:
        v = work.pop()
        if v in seen:
            continue
        seen.add(v)
        work += v.a
    for v in seen:
        for x in v.a:
            uses.setdefault(x, []).append(v)
    at = {}
    for B in g.order:
        for s in B.st:
            for x in s.a:
                at.setdefault(x, []).append((B, s.p, s))
        if B.cond is not None:
            at.setdefault(B.cond, []).append((B, 1 << 29, None))
    for H, l in by.items():
        step = {}
        for v in l:
            if v not in seen or len(v.a) != len(H.preds):
                continue
            new = {x for x in v.a if x.o == 'add' and x.a[0] is v and isc(x.a[1])}
            old = {x for x in v.a if x not in new}
            if len(new) == 1 and len(old) == 1:
                step[v] = (old.pop(), new.pop())
        count = [v for v, (i, n) in step.items() if isc(i, 0) and i.x != 'la' and isc(n.a[1], 1)]
        if len(count) != 1:
            continue
        w = count[0]
        N = step[w][1]
        far, work = set(), [s for s in N.B.succ() if s is not H]
        while work:
            C = work.pop()
            if C not in far:
                far.add(C)
                work += [s for s in C.succ() if s is not H]
        for v, (i, n) in step.items():
            k = s32(n.a[1].imm)
            if v is w or k <= 1 or i.o not in ('const', 'param', 'load', 'sp', 'phi', 'add', 'ret'):
                continue
            if [v.a.index(i)] != [w.a.index(step[w][0])] or any((x is n) != (y is N) for x, y in zip(v.a, w.a)):
                continue
            us = [u for u in uses.get(v, []) if u is not n]
            if uses.get(n, []) != [v] or at.get(n) or not us and not at.get(v) or any(u.o == 'phi' for u in us):
                continue
            places, bad = list(at.get(v, [])), False
            work, was = list(us), set()
            while work and not bad:
                u = work.pop()
                if u in was:
                    continue
                was.add(u)
                bad = u.o == 'phi'
                places += at.get(u, [])
                if u.o in ('load', 'ret'):
                    places.append((u.B, u.p, None))
                    continue
                work += uses.get(u, [])
            if bad or any(B is None or B in far or B is N.B and p > N.p for B, p, _ in places):
                continue
            q = V('sll', [w, const(k.bit_length() - 1)]) if k & k - 1 == 0 else V('mul', [w, const(k)])
            e = V('add', [q, i]) if i.x == 'la' else q if isc(i, 0) else V('add', [q, i] if i.o == 'const' else [i, q])
            for u in us:
                u.a = [e if x is v else x for x in u.a]
                if u.o == 'add' and u.a[0] is e and e.o == 'add' and i.o == 'const' and isc(u.a[1]):       # table + i * k + n
                    u.a = [q, const(i.imm + u.a[1].imm & M32)]
            for B, p, s in at.get(v, []):
                if s is None:
                    B.cond = e
                else:
                    s.a = [e if x is v else x for x in s.a]


def wide(h, p):
    """is p the short h with its sign?"""
    if p.o == 'sext16':
        return same(p.a[0], h)
    return p is h and (h.o == 'load' and h.x == 'lh' or h.o == 'sext16')


def same(a, b, d=0):
    """are two values one, or worked out alike from the same things?"""
    if a is b:
        return True
    if d > 6 or a.o != b.o or a.imm != b.imm or len(a.a) != len(b.a) or a.o in ('phi', 'load', 'ret', 'ret2', 'out', 'undef', 'param', 'copy') or a.x != b.x:
        return False
    return all(same(x, y, d + 1) for x, y in zip(a.a, b.a))
