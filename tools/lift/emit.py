"""C++ text of one lifted function. The tree is printed as it is: every operator, operand order
and width is the original's, and a cast stands wherever the declared type says something else."""
import collections, os, sys
from program import split, SIZEOF, SCALAR
from symex import Func, walk
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from c1hash import bucket

PREC = {'*': 13, '/': 13, '%': 13, '+': 12, '-': 12, '<<': 11, '>>': 11, '<': 10, '>': 10, '<=': 10, '>=': 10,
        '==': 9, '!=': 9, '&': 8, '^': 7, '|': 6}
STRING_FUNCS = {'strlen', 'strcpy', 'strcat', 'strcmp', 'memcmp', 'memcpy', 'memset', 'abs'}
neg = Func.negate
MATH = {'pow': 2, 'atan2': 2, 'fmod': 2, 'sqrt': 1, 'sin': 1, 'cos': 1, 'tan': 1, 'atan': 1, 'exp': 1, 'log': 1, 'log10': 1,
        'fabs': 1, 'asin': 1, 'acos': 1, 'sinh': 1, 'cosh': 1, 'tanh': 1}


def num(n):
    return str(n) if -10 < n < 10 or -1000 <= n <= 1000 else ('0x%x' % n if n > 0 else '-0x%x' % -n)


def mask(n):
    return '~0x%x' % (~n & 0xFFFFFFFF) if n < 0 else ('0x%x' % n if n > 9 else str(n))


def isptr(t):
    return t.endswith('*')


class Emitter:
    def __init__(self, prog, f, need):
        self.p, self.f, self.need = prog, f, need     # need: names this function wants declared
        self.intrinsics = f.intrinsics
        self.frame()

    # ---- the frame
    def frame(self):
        f = self.f
        ops = [(d, s, k) for d, s, k in f.frame_ops if d < 0 and d not in f.temps and d != f.this]
        self.matrices = self.matrix_nodes() if f.new else {}
        for m in self.matrices:
            ops = [(m, 32, 'x') if m <= d < m + 32 else (d, s, k) for d, s, k in ops]
        named = max([-d - 3 & ~3 for d, _, _ in ops] + [-f.this if f.this is not None else 0, -f.low])
        below = [d for d in f.temps if d < f.low]
        if below:
            named = max(named, -max(below) - 4)
        elif not f.temps:
            named = f.frame
        starts = {}
        for d, s, k in ops:
            a = d & ~3
            starts.setdefault(a, []).append((d - a, s, k))
        if f.this is not None:
            starts[f.this] = [(0, 4, 'this')]
        cover = sorted(starts)
        out = []
        for n, a in enumerate(cover):
            nxt = cover[n + 1] if n + 1 < len(cover) else 0
            acc = starts[a]
            # bytes of a wider value reached on their own belong to the value below them
            if out and out[-1][0] + out[-1][3] > a:
                out[-1][2].extend((d + a - out[-1][0], s, k) for d, s, k in acc)
                continue
            agg = any(k == 'a' for _, _, k in acc)
            end = max(d + s for d, s, k in acc if s) if any(s for _, s, _ in acc) else 4
            size = nxt - a if agg else max(4, (end + 3) & ~3)
            out.append([a, nxt, acc, size])
        self.vars = {}
        spans = []
        low = -named
        for a, nxt, acc, size in out:
            if a > low:
                spans.append((low, a - low, None))
            spans.append((a, size, acc))
            low = a + size
        if low < 0:
            spans.append((low, -low, None))
        spans.sort(reverse=True)
        self.spans, self.inner = [], set()
        # `this` lies behind the locals of the function and before those of its blocks
        parts = [spans]
        if f.this is not None:
            parts = [[s for s in spans if s[0] > f.this], [s for s in spans if s[0] < f.this]]
            self.vars[f.this] = ('this', ('Object *', None), 4)
            self.inner = {s[0] for s in parts[1]}
        for k, total, (a, size, acc) in [(k, len(q), s) for q in parts for k, s in enumerate(q)]:
            t = ('Matrix', None) if a in self.matrices else self.var_type(a, size, acc)
            b = k * 16 // total
            name = self.name_in(b, 'local_%X' % -a if acc else 'unused_%X' % -a)
            self.vars[a] = (name, t, size)
            self.spans.append(a)
        if f.this is not None:
            self.spans = sorted(self.spans + [f.this], reverse=True)

    def matrix_nodes(self):
        """Matrix m = {nine words};  the words are stored one by one and the rest is cleared."""
        out, nodes = {}, self.f.body
        for n in range(len(nodes) - 9):
            if any(x[0] != 's' for x in nodes[n:n + 10]):
                continue
            ss = [x[1] for x in nodes[n:n + 10]]
            a = ss[0][1] if ss[0][0] == '=' else None
            if not a or a[0] != 'fp' or a[1] >= 0 or ss[9][:4] != ('fill', ('fp', a[1] + 18), ('c', 0), 12):
                continue
            if all(s[0] == '=' and s[1] == ('fp', a[1] + 2 * k) and s[2] == 2 and s[4][0] == 'c' for k, s in enumerate(ss[:9])):
                out[a[1]] = [s[4][1] for s in ss[:9]]
        return out

    @staticmethod
    def name_in(b, stem):
        for s in [''] + list('abcdefghijklmnopqrstuvwxyz'):
            for u in [''] + list('abcdefghijklmnopqrstuvwxyz'):
                if bucket(stem + s + u) == b:
                    return stem + s + u
        raise ValueError('no name in bucket')

    def var_type(self, a, size, acc):
        """(element type, count or None)"""
        if acc is None:
            return ('int', None) if size == 4 else ('int', size // 4)
        plain = all(k != 'a' for _, _, k in acc)
        n = ('L', self.f.va, a)
        if size == 4 and all(d == 0 for d, _, _ in acc):
            q = self.p.pointee(n) if self.is4(n) else None
            if q:
                return (self.pointer(q), None)
            return (self.p.scalar(n) or 'int', None)
        if size == 8 and all(d == 0 and s in (8, 0) for d, s, _ in acc) and self.p.scalar(n) == 'double':
            return ('double', None)
        c = collections.Counter()
        for d, s, k in acc:
            t = self.p.scalar(('L', self.f.va, a + d))
            if t and d % SIZEOF[t] == 0:
                c[t] += 1
        t = c.most_common(1)[0][0] if c else 'int'
        if size % SIZEOF[t]:
            t = 'char'
        return (t, size // max(SIZEOF.get(t, 1), 1))

    def is4(self, n):
        c = self.p.ev.get(n)
        return bool(c) and all(s == 4 and g is None for (s, g), v in c.items() if v > 0)

    def pointer(self, q):
        if q[0] == 'record':
            self.need.add(q[1])
            return q[1] + ' *'
        return q[1] + ' *'

    def params(self):
        ret, ps, va = self.p.protos[self.f.va]
        return [(self.pname(k), self.ptype(self.f.va, k)) for k in range(len(ps))], va

    @staticmethod
    def pname(k):
        return 'arg%d' % k

    def ptype(self, va, k):
        t = self.p.protos[va][1][k]
        if (va, k) in self.p.text_params:
            return 'char *'
        if t in ('int', 'u32'):
            n = ('L', va, 8 + 4 * k)
            if va in self.p.funcs and self.is4(n):
                q = self.p.pointee(n)
                if q:
                    return self.pointer(q)
        return t

    def rtype(self, va):
        t = self.p.protos[va][0]
        if t in ('int', 'u32') and va in self.p.funcs:
            q = self.p.pointee(('R', va))
            if q:
                return self.pointer(q)
        return t

    def gtype(self, va):
        """(symbol, type, offset of va in it, is array) of a global."""
        g = self.p.groups.get(va)
        if g and g[0] in self.p.elem:
            t, s = self.p.elem[g[0]]
            self.need.add('D_%08X' % g[0])
            return 'D_%08X' % g[0], t, va - g[0], s
        n = ('G', va)
        self.need.add('D_%08X' % va)
        q = self.p.pointee(n) if self.is4(n) else None
        t = self.pointer(q) if q else self.p.scalar(n) or 'char'
        return 'D_%08X' % va, t, 0, None

    # ---- places
    def cell(self, addr, size):
        """The declared thing at an address: (text, type, precedence), or None when nothing declared fits."""
        base, k, terms = split(addr)
        if base == ('g',):
            va = k & 0xFFFFFFFF
            sym, t, off, stride = self.gtype(va)
            if stride is None:
                return (sym, t, 15) if not terms else None
            if len(terms) > 1 or (terms and terms[0][1] != stride):
                return None
            i = self.x(terms[0][0]) if terms else '0'
            if not t.startswith('T_'):
                return ('%s[%s]' % (sym, i), t, 15) if off == 0 else None
            ft = self.p.array_fields[(g_base(sym), stride)].get(off)
            return ('%s[%s].f%02X' % (sym, i, off), ft, 15) if ft else None
        if base == ('fp',):
            if k >= 8:
                n, r = (k - 8) // 4, (k - 8) % 4
                if terms or r or n >= len(self.p.protos[self.f.va][1]):
                    return None
                return self.pname(n), self.ptype(self.f.va, n), 15
            a, (name, (t, cnt), sz) = self.var_at(k)
            if cnt is None:
                return (name, t, 15) if not terms and a == k else None
            es = SIZEOF.get(t, 1)
            if (k - a) % es or len(terms) > 1 or (terms and terms[0][1] != es):
                return None
            c = (k - a) // es
            if terms:
                return '%s[%s%s]' % (name, self.x(terms[0][0], 12), ' + %d' % c if c > 0 else ' - %d' % -c if c < 0 else ''), t, 15
            return '%s[%d]' % (name, c), t, 15
        if base is None or isinstance(base, tuple) and base[0] in ('g', 'fp'):
            return None
        n = self.p.node(self.f, base)
        q = self.p.pointee(n) if n else None
        text, pr, bt = self.e(base)
        if q and bt == 'Object *':
            if q[0] == 'record':
                self.need.add(q[1])
            bt = self.pointer(q)
            text, pr = '(%s)%s' % (bt, text), 14
        if not q or bt != self.pointer(q):
            return None
        bare = text if pr >= 14 else '(%s)' % text
        if pr < 15:
            text = '(%s)' % text
        if q[0] == 'scalar':
            es = SIZEOF[q[1]]
            if k == 0 and not terms:
                return '*' + bare, q[1], 14
            if k % es or len(terms) > 1 or (terms and terms[0][1] != es):
                return None
            c = k // es
            if terms:
                return '%s[%s%s]' % (text, self.x(terms[0][0], 12), ' + %d' % c if c > 0 else ' - %d' % -c if c < 0 else ''), q[1], 15
            if c:
                return '%s[%d]' % (text, c), q[1], 15
            return '*' + text, q[1], 14
        rec, fields, rs = q[1], q[2], q[3]
        if k not in fields or len(terms) > 1 or (terms and terms[0][1] != rs):
            return None
        ft = fields[k]
        if ft in ('int', 'u32'):
            fq = self.p.field_pointer(q[1], k)
            if fq:
                ft = self.pointer(fq)
        if terms:
            return '%s[%s].f%02X' % (text, self.x(terms[0][0]), k), ft, 15
        return '%s->f%02X' % (text, k), ft, 15

    def var_at(self, k):
        for a in self.spans:
            if a <= k:
                return a, self.vars[a]
        a = self.spans[-1]
        return a, self.vars[a]

    def where(self, addr, t):
        """An address as an expression of type `t *`, spelt from bytes."""
        base, k, terms = split(addr)
        parts = []
        if base == ('g',):
            va = k & 0xFFFFFFFF
            f = self.fname(va)
            if f:
                head, k = f, 0
            else:
                sym, gt, off, stride = self.gtype(va)
                head, k = ('%s' if stride is not None or gt == 'char' and not self.p.scalar(('G', va)) else '&%s') % sym, off
        elif base == ('fp',):
            if k >= 8:
                n, r = (k - 8) // 4, (k - 8) % 4
                head, k = '&' + self.pname(n), r
            else:
                a, (name, (vt, cnt), sz) = self.var_at(k)
                head, k = ('' if cnt is not None else '&') + name, k - a
        elif base is None:
            text, pr, _ = self.e(addr)
            return '(%s *)%s' % (t, text if pr >= 14 else '(%s)' % text)
        else:
            text, pr, _ = self.e(base)
            head = text if pr >= 14 else '(%s)' % text
        if not terms and k == 0:
            return '(%s *)%s' % (t, head)
        s = '(char *)%s' % head
        for x, m in terms:
            s += ' + ' + (self.x(x, 13) + (' * %d' % m) if m != 1 else self.i(x, 13))
        if k:
            s += ' + %s' % num(k) if k > 0 else ' - %s' % num(-k)
        return '(%s *)(%s)' % (t, s)

    def want(self, size, sg):
        return SCALAR[(size, sg or ('s' if size != 1 else 'u'))]

    def place(self, addr, size, sg):
        """An lvalue of exactly this width and sign: (text, type, precedence)."""
        c = self.cell(addr, size)
        if c:
            t = c[1]
            sz = 4 if isptr(t) else SIZEOF.get(t, 1)
            fl = t in ('float', 'double')
            if sz == size and t != 'char' and ((sg == 'f') == fl or (sg is None and size == 4)):
                if size == 4 or sg in (None, 'f') or t[0] == sg:
                    return c
        t = self.want(size, sg)
        return '*' + self.where(addr, t), t, 14

    # ---- names
    def fname(self, va):
        if va in self.p.funcs or va in self.p.all:
            lib = self.p.library.get(va)
            n = lib if lib else self.p.names.get(va, 'func_%08X' % va)
            self.need.add(n)
            return n
        return None

    # ---- expressions
    def x(self, e, prec=0):
        t, p, ty = self.e(e)
        if isptr(ty):
            t, p = '(int)' + (t if p >= 14 else '(%s)' % t), 14
        return t if p > prec or prec == 0 else '(%s)' % t

    def i(self, e, prec=0):
        """As an integer: pointers and floats held as bits are cast."""
        t, p, ty = self.e(e)
        if isptr(ty):
            t, p = '(int)' + (t if p >= 14 else '(%s)' % t), 14
        elif ty in ('float', 'double') and e[0] == 'ld':
            t, p = '*' + self.where(e[3], 'int'), 14
        return t if p >= prec else '(%s)' % t

    def to(self, e, want, narrow=False):
        """As a value of a declared type."""
        if e[0] == 'c':
            if want == 'float':
                from symex import ftext
                import struct
                try:
                    return ftext(struct.pack('<i', e[1]))
                except Exception:
                    return None
            if isptr(want):
                return '0' if e[1] == 0 else '(%s)%s' % (want, num(e[1]))
            if want == 'u8' and e[1] < 0:
                return num(e[1] & 0xFF)
            if want == 'u16' and e[1] < 0:
                return num(e[1] & 0xFFFF)
            return num(e[1])
        t, p, ty = self.e(e, narrow, want == 'float')
        if ty == want:
            return t
        if isptr(want) or isptr(ty):
            return '(%s)%s' % (want if isptr(want) else 'int', t if p >= 14 else '(%s)' % t) if ty not in ('float', 'double') else None
        if (want in ('float', 'double')) != (ty in ('float', 'double')):
            if ty == 'float' and e[0] == 'ld' and e[2] is None:
                return '*' + self.where(e[3], 'int')
            if want == 'float' and e[0] == 'ld':
                return '*' + self.where(e[3], 'float')
            return None
        return t

    def e(self, e, narrow=False, raw=False):
        """(text, precedence, type); raw leaves a float that is moved as an integer a float"""
        k = e[0]
        if k == 'c':
            return num(e[1]), 15 if e[1] >= 0 else 14, 'int'
        if k == 'fc':
            return e[1], 15 if e[1][0] != '-' else 14, 'float' if e[2] == 4 else 'double'
        if k == 'g':
            f = self.fname(e[1])
            if f:
                return '(int)' + f, 14, 'int'
            s = self.p.string(e[1])
            if s is not None:
                return s, 15, 'char *'
            c = self.cell(e, 4)
            if c and c[1] != 'char':
                return '&' + c[0], 14, c[1] + (' *' if not isptr(c[1]) else '*')
            return self.where(e, 'char')[len('(char *)'):] if not c or c[1] != 'char' else c[0], 14, 'char *'
        if k == 'fp':
            return '(int)' + self.where(e, 'int')[len('(int *)'):] if not self.where(e, 'int').startswith('(int *)(') else '(int)' + self.where(e, 'char'), 14, 'int'
        if k == 'ld':
            _, size, sg, addr = e
            if self.f.new and size == 4 and sg is None and addr[0] == 'b' and addr[1] == '+':
                for q, x in ((addr[2], addr[3]), (addr[3], addr[2])):
                    if q[:3] == ('ld', 4, None) and q[3][0] == 'g' and x[0] == 'b' and x[1] == '*' and x[2][0] == 'c' and x[3] == ('c', 4):
                        self.need.add(('entry', q[3][1]))
                        self.need.add('D_%08X' % q[3][1])
                        return 'Entry_%08X(%d)' % (q[3][1], x[2][1]), 15, 'int'
            if sg is None and size < 4 and narrow:
                c = self.cell(addr, size)
                if c and not isptr(c[1]) and c[1] in SIZEOF and c[1] not in ('float', 'double') and SIZEOF[c[1]] >= size:
                    return c[0], c[2], c[1]
            t, ty, p = self.place(addr, size, sg)
            if ty == 'float' and sg != 'f' and not raw:       # its bits, moved or used as an integer
                return '*' + self.where(addr, 'int'), 14, 'int'
            return t, p, ty
        if k == 'zvar':
            for n, (t, cnt), _ in self.vars.values():
                if t == 'int' and cnt is None and n.startswith('local'):
                    return n, 15, 'int'
            return 'D_00BE3A68', 15, 'int'
        if k == 'cast':
            return '(%s)%s' % (e[1], self.i(e[2], 14)), 14, e[1]
        if k == 'mask':
            _, size, addr = e
            c = self.cell(addr, size)
            if c and c[1] == self.want(size, 'u'):
                return c[0], c[2], c[1]
            return '%s & %s' % (self.i(('ld', 4, None, addr), 9), '0xff' if size == 1 else '0xffff'), 8, 'int'
        if k == 'dly':
            return self.e(e[2], narrow)
        if k == 'tv':
            return self.e(self.f.tv[e[1]], narrow)
        if k == 'post':
            t, ty, p = self.place(e[1], e[2], e[3])
            if ty == 'float' and e[3] != 'f':
                t, ty, p = '*' + self.where(e[1], 'int'), 'int', 14
            step = self.step(ty, e[4])
            if p < 15:
                t = '(%s)' % t
            if step in (1, -1):
                return t + ('++' if step > 0 else '--'), 15, ty
            u = {1: 'char *', 2: 's16 *', 4: 'int *', 8: 'double *'}.get(abs(e[4]))
            if u is None:
                self.need.add(('block', abs(e[4])))
                u = 'Block%d *' % abs(e[4])
            return '(*%s)%s' % (self.where(e[1], u), '++' if e[4] > 0 else '--'), 15, u
        if k == 'set':
            return self.assign(('=',) + e[1:]), 2, self.place(e[1], e[2], e[3])[1]
        if k == 'call':
            return self.call(e[1], narrow)
        if k == 'hi':
            raise ValueError('64-bit result')
        if k == 'ext':
            t = self.want(e[1], e[2])
            return '(%s)%s' % (t, self.i(e[3], 14)), 14, t
        if k == 'u':
            return e[1] + self.arith(e[2], 14) if not self.arith(e[2], 14).startswith('-') else e[1] + '(%s)' % self.arith(e[2]), 14, self.promote(e[2])
        if k == 'i2f':
            if len(e) > 2 and e[2] and self.e(e[1])[2] != 'u32':
                return '(float)(u32)' + self.i(e[1], 14), 14, 'float'
            return '(float)' + self.i(e[1], 14), 14, 'float'
        if k == 'f2i':
            t, p, ty = self.e(e[1])
            return '(int)' + (t if p >= 14 else '(%s)' % t), 14, 'int'
        if k in ('strlen',):
            self.need.add('strlen')
            self.intrinsics = True
            return 'strlen(%s)' % self.to(e[1], 'char *'), 15, 'u32'
        if k == 'f32':
            return '(float)' + self.arith(e[1], 14), 14, 'float'
        if k == 'math':
            self.intrinsics = True
            self.need.add(e[1])
            return '%s(%s)' % (e[1], ', '.join(self.e(a)[0] for a in e[2:])), 15, 'double'
        if k == 'scan~':
            self.need.add('strlen')
            self.intrinsics = True
            return 'strlen(%s) + 1' % self.to(e[1], 'char *'), 12, 'u32'
        if k == 'abs2':
            self.intrinsics = True
            return 'abs(%s)' % self.i(e[1]), 15, 'int'
        if k == 'strcmp':
            y = self.to(e[2], 'char *')
            if self.f.new and e[2][0] == 'g' and not y.startswith('"'):
                s = self.p.img.cstr(e[2][1])
                if s and all(32 <= c < 127 and c not in (34, 92) for c in s):
                    y = '"%s"' % s.decode('latin1')
            return 'strcmp(%s, %s)' % (self.to(e[1], 'char *'), y), 15, 'int'
        if k == 'memcmp':
            return 'memcmp(%s, %s, %s)' % (self.to(e[1], 'char *'), self.to(e[2], 'char *'), self.i(e[3])), 15, 'int'
        if k == 'seq':
            v = self.e(e[2])
            ss = [s for s in e[1] if not (s[0] == 'call' and self.f.calls[s[1]].used)]
            return '(%s, %s)' % (', '.join(self.simple(s) for s in ss), v[0]), 15, v[2]
        if k == 'bool':
            return self.boolean(e[1])
        if k == 'mask-1':
            return self.ternary(e[1], ('c', -1), ('c', 0))
        if k == 'mask-0':
            return self.ternary(neg(e[1]), ('c', -1), ('c', 0)) if e[2] == 'dec' else self.ternary(e[1], ('c', 0), ('c', -1))
        if k == 'cond':
            return self.ternary(e[1], e[2], e[3], narrow)
        if k == 'b':
            return self.binary(e)
        raise ValueError('expression ' + k)

    def step(self, ty, d):
        if not isptr(ty):
            return d
        sz = self.sizeof(ty[:-1].strip())
        return d // sz if sz and d % sz == 0 else None

    def sizeof(self, t):
        if isptr(t):
            return 4
        return SIZEOF.get(t) or self.p.record_size.get(t)

    def promote(self, e):
        t = self.e(e)[2]
        return 'int' if isptr(t) or t in ('s8', 'u8', 's16', 'u16') else t

    def arith(self, e, prec=0):
        t, p, ty = self.e(e)
        if isptr(ty):
            t, p = '(int)' + (t if p >= 14 else '(%s)' % t), 14
        return t if p >= prec else '(%s)' % t

    def binary(self, e):
        _, op, a, b = e
        uns = op[0] == 'u' and len(op) > 1
        o = op[1:] if uns else op
        pr = PREC[o]
        ta, tb = self.promote(a), self.promote(b)
        l = self.arith(a, pr)
        if o in '&|^' and b[0] == 'c':
            r = mask(b[1])
        else:
            r = self.arith(b, pr + 1)
            if b[0] == 'c' and b[1] < 0:
                r = '(%s)' % r if o in '+-' else r
        fl = {ta, tb} & {'float', 'double'}
        if fl:
            if self.f.new and 'double' in fl:
                l, r = (x.replace('(float)(u32)', '(double)(u32)', 1) if q[0] == 'i2f' and x.startswith('(float)(u32)') else x for q, x in ((a, l), (b, r)))
            return '%s %s %s' % (l, o, r), pr, 'double' if 'double' in fl else 'float'
        if uns and 'u32' not in ((ta,) if o == '>>' else (ta, tb)):
            l, ta = '(u32)' + self.arith(a, 14), 'u32'
        elif not uns and o in ('/', '%', '>>') and 'u32' in ((ta,) if o == '>>' else (ta, tb)):
            if ta == 'u32':
                l = '(int)' + self.arith(a, 14)
            if tb == 'u32' and o != '>>':
                r = '(int)' + self.arith(b, 14)
            ta = tb = 'int'
        t = ta if o in ('<<', '>>') else 'u32' if 'u32' in (ta, tb) else 'int'
        return '%s %s %s' % (l, o, r), pr, t

    def cond(self, c, prec=0):
        t, p = self.c(c)
        return t if p >= prec else '(%s)' % t

    def c(self, c):
        """A condition: (text, precedence)"""
        k = c[0]
        if k == 'rel':
            _, op, a, b, uns = c
            if b == ('c', 0) and op in ('==', '!='):
                t, p, ty = self.e(a)
                if op == '!=':
                    return t, p
                return '!' + (t if p >= 14 else '(%s)' % t), 14
            return self.compare(op, a, b, uns)
        if k == 'frel':
            return '%s %s %s' % (self.arith(c[2], PREC[c[1]]), c[1], self.arith(c[3], PREC[c[1]] + 1)), PREC[c[1]]
        if k in ('and', 'or'):
            p, w = (5, '&&') if k == 'and' else (4, '||')
            return '%s %s %s' % (self.cond(c[1], p if k == 'and' or c[1][0] != 'and' else 9), w,
                                 self.cond(c[2], p + 1 if k == 'and' or c[2][0] != 'and' else 9)), p
        if k == 'not':
            return '!(%s)' % self.cond(c[1]), 14
        if k == 'comma':
            return self.comma(c)
        raise ValueError('condition ' + k)

    def comma(self, c):
        ss = [s for s in c[1] if not (s[0] == 'call' and self.f.calls[s[1]].used)]
        d = c[2]
        # x = f(); test x   is written   (x = f()) op ...
        if ss and ss[-1][0] == '=' and d[0] == 'rel':
            s = ss[-1]
            for sg in (s[3], None, 's', 'u'):
                hit = ('ld', s[2], sg, s[1])
                if d[2] == hit:
                    c0 = self.assign(s)
                    if c0[-2:] in ('++', '--'):    # it is the new value that is looked at
                        c0 = c0[-2:] + c0[:-2]
                    c0 = '(%s)' % c0
                    ty = self.place(s[1], s[2], sg)[1]
                    if d[3] == ('c', 0) and d[1] in ('==', '!='):
                        t, p = ('%s != 0' if d[1] == '!=' else '%s == 0') % c0, 9
                    else:
                        t, p = '%s %s %s' % (c0, d[1], self.arith(d[3], PREC[d[1]] + 1)), PREC[d[1]]
                    if (ty == 'u32' or isptr(ty)) == bool(d[4]) or d[1] in ('==', '!='):
                        rest = ss[:-1]
                        if rest:
                            return ', '.join([self.simple(x) for x in rest] + [t]), 1
                        return t, p
                    break
        return ', '.join([self.simple(x) for x in ss] + [self.cond(d)]), 1

    def compare(self, op, a, b, uns):
        p = PREC[op]
        (_, _, ta), (_, _, tb) = self.e(a), self.e(b)
        l, r = self.arith(a, p), self.arith(b, p + 1)
        ua, ub = ta == 'u32', tb == 'u32'
        if op in ('==', '!='):
            return '%s %s %s' % (l, op, r), p
        if uns and not (ua or ub):
            l = '(u32)' + self.arith(a, 14)
        elif not uns:
            if ua:
                l = '(int)' + self.arith(a, 14)
            if ub:
                r = '(int)' + self.arith(b, 14)
        return '%s %s %s' % (l, op, r), p

    def boolean(self, c):
        if c[0] == 'rel' and c[3] == ('c', 0) and c[1] == '!=':
            return '%s != 0' % self.arith(c[2], 10), 9, 'int'
        t, p = self.c(c)
        return t, p, 'int'

    def ternary(self, c, a, b, narrow=False):
        ta, tb = self.e(a, narrow)[2], self.e(b, narrow)[2]
        t = ta if a[0] != 'c' else tb
        if a[0] == 'c' and b[0] == 'c':
            t = 'int'
        x, y = self.to(a, t, narrow), self.to(b, t, narrow)
        if x is None or y is None:
            raise ValueError('conditional of two kinds')
        return '%s ? %s : %s' % (self.cond(c, 4), x, y), 3, t

    # ---- calls
    def argtype(self, a, w):
        if a[0] == 'flt':
            return 'float'
        if a[0] == 'dbl':
            return 'double'
        if w in (8, 16):
            t = self.e(a, True)[2]
            return t if t in SIZEOF and SIZEOF[t] * 8 == w and t not in ('float', 'double') else {8: 'u8', 16: 's16'}[w]
        return 'int'

    def call(self, k, narrow=False):
        c = self.f.calls[k]
        args = [((a[0][1], a[1], a[0][0]) if a[0][0] in ('flt', 'dbl') else (a[0], a[1], None)) for a in c.args]
        own = [self.argtype(a, w) for a, w in c.args]
        texts, name = [], None
        std = c.conv == 'stdcall'
        ret = None
        if c.target[0] == 'g':
            va = c.target[1]
            lib = self.p.library.get(va)
            name = self.fname(va)
            if name is None:
                raise ValueError('call to %#x' % va)
            if lib:
                ret = self.p.lib_result(lib, va)
                want = own
                if lib in STRING_FUNCS:
                    want = {'strlen': ['char *'], 'strcpy': ['char *'] * 2, 'strcat': ['char *'] * 2, 'strcmp': ['char *'] * 2,
                            'memcpy': ['char *', 'char *', 'int'], 'memset': ['char *', 'int', 'int']}[lib]
            else:
                ret, ps, va_args = self.p.protos[va]
                ret = self.rtype(va)
                want = [self.ptype(va, n) for n in range(len(ps))]
                ok = len(args) == len(want) or (va_args and len(args) > len(want))
                for (a, w, fl), t, o in zip(args, want, own):
                    sz = 4 if isptr(t) else SIZEOF[t]
                    if fl == 'dbl' and t != 'double' or t == 'double' and fl != 'dbl':
                        ok = False
                    elif fl == 'flt' and t != 'float':
                        ok = False
                    elif t == 'float' and fl is None and not (a[0] == 'c' or self.e(a)[2] == 'float'):
                        ok = False
                    elif w in (8, 16) and sz * 8 != w:
                        ok = False
                    elif w == 32 and sz < 4 and a[0] in ('ld', 'mask'):
                        ok = False
                if c.ext is None and SIZEOF.get(ret, 4) < 4 and not narrow:
                    ok = False
                if ret == 'void' and c.used:
                    ok = False
                want = want + own[len(want):]
                if not ok and c.this is None:
                    r = SCALAR[c.ext] if c.ext else 'float' if c.floats else 'int'
                    name = '((%s (*)(%s))%s)' % (r, ', '.join(own), name)
                    ret, want = r, own
        else:
            want = own
            e = c.target
            imp = self.p.img.imports.get(e[3][1]) if e[0] == 'ld' and e[3][0] == 'g' else None
            ret = SCALAR[c.ext] if c.ext else 'float' if c.floats else 'int'
            if c.com is not None:
                # through the object's own table, as the DirectX headers declare it to C++
                m = 'Com%d_%d' % (c.com, len(args) - 1)
                self.need.add(('com', c.com, len(args) - 1))
                o, pr, _ = self.e(args[0][0])
                name = '((%s *)%s)->m%d' % (m, o if pr >= 14 else '(%s)' % o, c.com)
                args, want = args[1:], ['int'] * (len(args) - 1)
                ret = 'int'
            elif imp:
                name = imp
                self.need.add(('import', imp, len(args)))
                ret = 'int'
            else:
                t = self.i(e, 14)
                name = '((%s (%s*)(%s))%s)' % (ret, '__stdcall ' if std else '', ', '.join(own), t)
        for (a, w, fl), t in zip(args, want):
            if fl:
                texts.append(self.e(a)[0])
                continue
            x = self.to(a, t, w < 32)
            if name == 'atexit':
                x = '(void (__cdecl *)())' + self.i(a, 14)
            if x is None:
                x = self.i(a)
            texts.append(x if not (' ' in x and ', ' in x and x.count('(') == 0) else '(%s)' % x)
        if c.this is not None:
            o, pr, ot = self.e(c.this)
            if ot != 'Object *':
                o = '((Object *)%s)' % (o if pr >= 14 else '(%s)' % o)
            name = '%s->%s' % (o, name)
        t = '%s(%s)' % (name, ', '.join(texts))
        p = 15
        if c.ext and SCALAR[c.ext] != ret:
            if getattr(c, 'masked', False) and SIZEOF.get(ret, 4) == 4 and not isptr(ret) and ret not in ('float', 'double'):
                return '%s & %s' % (t, '0xff' if c.ext[0] == 1 else '0xffff'), 8, 'int'
            t, p, ret = '(%s)%s' % (SCALAR[c.ext], t), 14, SCALAR[c.ext]
        return t, p, ret or 'int'

    # ---- statements
    def assign(self, s):
        _, addr, size, sg, v = s
        c = self.cell(addr, size)
        if v[0] == 'b' and v[2][0] == 'ld' and v[2][3] == addr and v[2][1] == size and v[2][2] in ((None,) if size < 4 else (None, 'f')) \
                and not (size == 4 and v[2][2] is None and sg == 'f'):
            op, d = v[1], v[3]
            u = op[0] == 'u' and len(op) > 1
            o = op[1:] if u else op
            t, ty, p = self.place(addr, size, ('u' if u else 's') if (o == '>>' or u and o == '&') and size < 4 else 'f' if v[2][2] == 'f' else None)
            if ty == 'float' and v[2][2] != 'f':
                t, ty, p = '*' + self.where(addr, 'int'), 'int', 14
            fits = not (o in ('/', '%', '>>') and size == 4 and (ty == 'u32') != u and ty not in ('float', 'double'))
            if fits:
                if o in '+-' and d[0] == 'c' and v[2][2] != 'f':
                    n = self.step(ty, d[1])
                    if n is None:
                        t, ty, p = '*' + self.where(addr, 'int'), 'int', 14
                        n = d[1]
                    if n == 1:
                        return (t if p == 15 else '(%s)' % t) + (o * 2)
                    return '%s %s= %s' % (t, o, num(n))
                if isptr(ty):
                    t, ty = '*' + self.where(addr, 'int'), 'int'
                if o in '&|^' and d[0] == 'c':
                    return '%s %s= %s' % (t, o, mask(d[1]) if size == 4 else mask(~d[1] & (0xFF if size == 1 else 0xFFFF) ^ (0xFF if size == 1 else 0xFFFF)))
                return '%s %s= %s' % (t, o, self.arith(d) if size == 4 else self.i(d) if self.e(d, True)[0] is None else self.narrow(d))
        t, ty, p = self.place(addr, size, sg)
        if size == 4 and sg is None and ty == 'float' and v[0] not in ('c',) and self.e(v, False, True)[2] != 'float':
            t, ty = '*' + self.where(addr, 'int'), 'int'
        x = self.to(v, ty, size < 4)
        if x is None:
            t, ty = '*' + self.where(addr, 'int'), 'int'
            x = self.i(v)
        return '%s = %s' % (t, x)

    def narrow(self, d):
        t, p, ty = self.e(d, True)
        return t

    def simple(self, s):
        """A statement without its semicolon."""
        k = s[0]
        if k == '=':
            return self.assign(s)
        if k == 'call':
            return self.call(s[1], True)[0]
        if k == 'copy':
            n = s[3]
            self.need.add(('block', n))
            if self.f.new and n == 8:
                return '%s = %s' % (self.eight(s[1]), self.eight(s[2]))
            return '*%s = *%s' % (self.where(s[1], 'Block%d' % n), self.where(s[2], 'Block%d' % n))
        if k == 'drop':
            return 'switch (%s) {\n    default:\n        break;\n    }' % (self.i(s[1]) if s[2] == 4 else self.narrow(s[1]))
        if k in ('strcpy', 'strcat', 'memcpy', 'memset', 'fill'):
            self.intrinsics = True
        if k in ('strcpy', 'strcat'):
            self.need.add(k)
            return '%s(%s, %s)' % (k, self.to(s[1], 'char *'), self.to(s[2], 'char *'))
        if k == 'memcpy':
            self.need.add(k)
            return 'memcpy(%s, %s, %s)' % (self.to(s[1], 'char *'), self.to(s[2], 'char *'), self.i(s[3]))
        if k in ('memset', 'fill'):
            self.need.add('memset')
            return 'memset(%s, %s, %s)' % (self.to(s[1], 'char *'), self.i(s[2]), self.i(s[3]) if k == 'memset' else num(s[3]))
        raise ValueError('statement ' + k)

    def eight(self, addr):
        """Eight bytes at an address, as an element of an array where it is one."""
        base, k, terms = split(addr)
        if base is not None and base[0] not in ('g', 'fp') and len(terms) == 1 and terms[0][1] == 8 and k % 8 == 0:
            t, p, _ = self.e(base)
            return '((Block8 *)%s)[%s%s]' % (t if p >= 14 else '(%s)' % t, self.x(terms[0][0], 12), ' + %d' % (k // 8) if k else '')
        return '*' + self.where(addr, 'Block8')

    def body(self):
        f = self.f
        self.inline = {}
        self.ret = self.rtype(f.va)
        lines = self.block(f.body, 1, True)
        while lines and lines[-1].strip() == 'return;':
            lines.pop()
        ps, va = self.params()
        self.p.ptexts[f.va] = ps
        head = '%s%s%s%s(%s)' % (self.ret, '' if self.ret.endswith('*') else ' ', '__stdcall ' if f.retn and f.this is None else 'Object::' if f.this is not None else '',
                              self.p.names.get(f.va, 'func_%08X' % f.va),
                              ', '.join(decl(t, n) for n, t in ps) + ((', ...' if ps else '...') if va else '') or 'void')
        decls, inner = [], []
        for a in reversed(self.spans):
            if a in self.inline or a == f.this:
                continue
            n, (t, cnt), _ = self.vars[a]
            (inner if a in self.inner else decls).append('    %s;' % (decl(t, n) + ('' if cnt is None else '[%d]' % cnt)))
        if inner:
            lines = ['    {'] + ['    ' + x for x in inner] + [''] + ['    ' + x if not x.startswith('L_') else x for x in lines] + ['    }']
        out = [head, '{'] + decls + ([''] if decls and lines else []) + lines + ['}']
        if self.intrinsics:
            names = ', '.join(sorted(STRING_FUNCS | set(MATH)))
            out = ['#pragma intrinsic(%s)' % names] + out + ['#pragma function(%s)' % names]
        return '\n'.join(out)

    def block(self, nodes, d, top=False):
        out, pad = [], '    ' * d
        n = 0
        while n < len(nodes):
            x = nodes[n]
            k = x[0]
            if k == 's':
                s = x[1]
                if s[0] == 'call' and f_used(self.f, s):
                    n += 1
                    continue
                init = self.initialiser(nodes, n) if top else None
                if init:
                    out.append(pad + init[0] + ';')
                    n += init[1]
                    continue
                if s[0] in ('ret', 'ret?'):
                    if s[0] == 'ret?' and (self.ret == 'void' or n == 0 or nodes[n - 1] != ('s', ('call', s[1][1]))):
                        pass                       # the call is already written; its result goes nowhere
                    elif self.ret == 'void':
                        raise ValueError('value returned from a void function')
                    else:
                        v = self.to(s[1], self.ret, self.ret in ('s16', 'u16', 's8', 'u8'))
                        if v is None:
                            v = self.i(s[1])
                        out.append(pad + 'return %s;' % v)
                    if n + 1 < len(nodes) and nodes[n + 1][0] in ('return',):
                        n += 1
                        if s[0] == 'ret?' and (self.ret == 'void' or not out or not out[-1].lstrip().startswith('return')):
                            out.append(pad + 'return;')
                elif s[0] == 'call' and self.ret != 'void' and n + 1 < len(nodes) and nodes[n + 1][0] == 's' and nodes[n + 1][1][0] == 'ret?' and \
                        nodes[n + 1][1][1][1] == s[1]:
                    pass
                else:
                    out.append(pad + self.simple(s) + ';')
            elif k == 'if':
                _, c, a, b = x
                out.append(pad + 'if (%s) {' % self.cond(c))
                out += self.block(a, d + 1)
                while b is not None and len(b) == 1 and b[0][0] == 'if':
                    _, c, a, b2 = b[0]
                    out.append(pad + '} else if (%s) {' % self.cond(c))
                    out += self.block(a, d + 1)
                    b = b2
                if b is not None:
                    out.append(pad + '} else {')
                    out += self.block(b, d + 1)
                out.append(pad + '}')
            elif k == 'while':
                out.append(pad + ('for (;;) {' if x[1] is None else 'while (%s) {' % self.cond(x[1])))
                out += self.block(x[2], d + 1) + [pad + '}']
            elif k == 'do':
                out.append(pad + 'do {')
                out += self.block(x[1], d + 1) + [pad + '} while (%s);' % self.cond(x[2])]
            elif k == 'for':
                _, init, c, inc, b = x
                out.append(pad + 'for (%s;%s;%s) {' % (self.assign(init) if init else '', ' ' + self.cond(c) if c else '',
                                                      ' ' + ', '.join(self.simple(s) for s in inc) if inc else ''))
                out += self.block(b, d + 1) + [pad + '}']
            elif k == 'switch':
                _, e, size, cases = x
                t = self.e(e, size == 1)[0] if size == 4 else self.narrow(e)
                if size == 4:
                    t = self.i(e)
                out.append(pad + 'switch (%s) {' % t)
                for m, (labels, b) in enumerate(cases):
                    for l in labels:
                        out.append(pad + ('default:' if l == 'default' else 'case %s:' % num(l)))
                    inner = self.block(b, d + 1)
                    out += inner
                    if not inner and m + 1 == len(cases):
                        out.append(pad + '    break;')
                out.append(pad + '}')
            elif k == 'label':
                out.append('L_%08X:' % x[1])
                if n + 1 == len(nodes):
                    out.append(pad + ';')
            elif k == 'goto':
                out.append(pad + 'goto L_%08X;' % x[1])
            else:
                out.append(pad + k + ';')
            n += 1
        return out

    def initialiser(self, nodes, n):
        """int a[n] = {0};  char s[n] = "";   the first element is stored, the rest is filled."""
        if nodes[n][1][0] == '=' and nodes[n][1][1][0] == 'fp' and nodes[n][1][1][1] in self.matrices and nodes is self.f.body \
                and nodes[n + 9:n + 10] and nodes[n + 9][0] == 's' and nodes[n + 9][1][0] == 'fill':
            a = nodes[n][1][1][1]
            self.inline[a] = 1
            v = [num(x) for x in self.matrices[a]]
            return 'Matrix %s = {%s}' % (self.vars[a][0], ',  '.join(', '.join(v[k:k + 3]) for k in (0, 3, 6))), 10
        if n + 1 >= len(nodes) or nodes[n + 1][0] != 's' or nodes[n + 1][1][0] != 'fill' or nodes[n][1][0] != '=':
            return None
        s, g = nodes[n][1], nodes[n + 1][1]
        if s[1][0] != 'fp' or g[1] != ('fp', s[1][1] + s[2]) or g[2] != ('c', 0) or s[1][1] not in self.vars:
            return None
        name, (t, cnt), size = self.vars[s[1][1]]
        total = s[2] + g[3]
        if (total + 3) & ~3 != size:
            return None
        self.inline[s[1][1]] = 1
        if s[4] == ('c', 0):
            return '%s %s[%d] = {0}' % (SCALAR[(s[2], 's')], name, total // s[2]), 2
        if s[2] == 1 and s[4][0] == 'ld':
            return 'char %s[%d] = ""' % (name, total), 2
        del self.inline[s[1][1]]
        return None


def f_used(f, s):
    return f.calls[s[1]].used


def decl(t, n):
    return t + n if isptr(t) else '%s %s' % (t, n)


def g_base(sym):
    return int(sym[2:], 16)
