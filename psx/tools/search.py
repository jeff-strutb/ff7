#!/usr/bin/env python3
"""Look for the wording of a routine that compiles to the original's code.

    python3 psx/tools/search.py FILE ADDRESS [--minutes 5] [--jobs 4] [--loose] [--from TEXTFILE]

For a routine whose C is right and complete but some words off: registers changed over, two loads the
other way round. What decides those is how the C is worded: the order of the declarations and of the
operands, a value kept in a local or not, the type of a local. This tries such changes at random, one
on top of the other, keeps what comes closer, and stops when nothing differs.

FILE is not changed. What was found is put in build/psx/scratch/search/<segment>_<address>/: best.c,
the routine as it came out closest with every change taken back that was not needed, and best.txt, the score and the lines that changed. A score of 0
is an exact routine. The new locals are called tryN and have their type as __typeof__: before the text
goes into the file give them the names and types a person would have chosen, take out the changes that
were not needed, and grade it.

Points: 1 for a word with other registers or another number, 5 for a word too many or too few.
--loose also tries casts and do { } while (0), which are seldom what the original had.
"""
import collections
import difflib
import hashlib
import multiprocessing
import os
import random
import re
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import aspsx  # noqa: E402
import build_options  # noqa: E402
import clone  # noqa: E402
import codemap  # noqa: E402
import grade  # noqa: E402
import rom  # noqa: E402
import sym  # noqa: E402

OUT = os.path.join(rom.ROOT, 'build', 'psx', 'scratch', 'search')
TOK = re.compile(r'/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+[uUlL]*|\d+[uUlL]*|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\S', re.S)
BIN = {'*': 10, '/': 10, '%': 10, '+': 9, '-': 9, '<<': 8, '>>': 8, '<': 7, '>': 7, '<=': 7, '>=': 7, '==': 6, '!=': 6, '&': 5, '^': 4, '|': 3, '&&': 2, '||': 1}
SET = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}
TYPES = set('s8 u8 s16 u16 s32 u32 void int char short long unsigned signed struct union const volatile'.split())
WHOLE = ['s16', 's32', 'u16', 'u8', 'u32', 's8']
FLIP = {'<': '>', '>': '<', '<=': '>=', '>=': '<=', '==': '==', '!=': '!='}


class No(Exception):
    pass


class Node:
    __slots__ = 'kind', 'a', 'b', 'kids', 'op'

    def __init__(self, kind, a, b, kids=(), op=''):
        self.kind, self.a, self.b, self.kids, self.op = kind, a, b, list(kids), op

    def walk(self):
        yield self
        for k in self.kids:
            yield from k.walk()


class Body:
    """one function's text: its declarations, its statements by block, and the tree of every expression"""

    def __init__(self, text, types):
        self.text, self.types = text, types
        self.t = [(m.group(0), m.start(), m.end()) for m in TOK.finditer(text) if not m.group(0).startswith('/*')]
        self.i = next(k for k, x in enumerate(self.t) if x[0] == '{')
        self.decls, self.blocks, self.ifs = [], [], []
        self.block(True)

    def at(self, k=0):
        return self.t[self.i + k][0] if self.i + k < len(self.t) else ''

    def take(self, w=None):
        x = self.t[self.i]
        if w and x[0] != w:
            raise No('%s for %s' % (x[0], w))
        self.i += 1
        return x

    def is_type(self, k=0):
        w = self.at(k)
        return w in TYPES or w in self.types and re.match(r'[A-Za-z_*]', self.at(k + 1) or ';') and self.at(k + 1) != '.'

    def block(self, top=False):
        a = self.take('{')
        out = []
        while self.at() != '}':
            s = self.i
            if self.is_type() or self.at() in ('static', 'extern', 'register'):
                while self.take()[0] != ';':
                    pass
                if top:
                    self.decls.append((self.t[s][1], self.t[self.i - 1][2]))
                continue
            out.append(self.statement())
        z = self.take('}')
        self.blocks.append(out)
        return a[1], z[2]

    def skip(self):
        """to the ; of a statement the parser does not know"""
        d = 0
        while True:
            w = self.take()[0]
            d += (w in '([{') - (w in ')]}')
            if w == ';' and d <= 0:
                return

    def statement(self):
        s, w = self.i, self.at()
        a = self.t[s][1]
        kind, tree = w, []
        if w == '{':
            self.block()
        elif w in ('if', 'while', 'switch'):
            self.take()
            self.take('(')
            tree.append(self.expr())
            self.take(')')
            x = self.i
            self.statement()
            y = self.i
            if w == 'if' and self.at() == 'else':
                self.take()
                z = self.i
                self.statement()
                if self.t[x][0] == '{' and self.t[z][0] == '{':
                    self.ifs.append((tree[0], (self.t[x][1], self.t[y - 1][2]), (self.t[z][1], self.t[self.i - 1][2])))
        elif w == 'do':
            self.take()
            self.statement()
            self.take('while')
            self.take('(')
            tree.append(self.expr())
            self.take(')')
            self.take(';')
        elif w == 'for':
            self.take()
            self.take('(')
            for e in ';;)':
                if self.at() != e:
                    tree.append(self.expr(True))
                self.take(e)
            self.statement()
        elif w in ('case', 'default'):
            while self.take()[0] != ':':
                pass
        elif w in ('break', 'continue', 'goto', ';'):
            self.skip()
        elif w == 'return':
            self.take()
            if self.at() != ';':
                tree.append(self.expr())
            self.take(';')
        elif re.match(r'\w+$', w) and self.at(1) == ':':
            self.take()
            self.take()
            kind = 'case'
        else:
            kind = 'expr'
            try:
                tree.append(self.expr(True))
                self.take(';')
            except No:
                self.i, tree, kind = s, [], 'odd'
                self.skip()
        return kind, a, self.t[self.i - 1][2], tree

    def expr(self, comma=False):
        x = self.assign()
        while comma and self.at() == ',':
            self.take()
            y = self.assign()
            x = Node('comma', x.a, y.b, (x, y))
        return x

    def assign(self):
        x = self.choice()
        if self.at() in SET:
            o = self.take()[0]
            y = self.assign()
            return Node('set', x.a, y.b, (x, y), o)
        return x

    def choice(self):
        x = self.binary(1)
        if self.at() == '?':
            self.take()
            y = self.expr()
            self.take(':')
            z = self.choice()
            return Node('choice', x.a, z.b, (x, y, z))
        return x

    def binary(self, low):
        x = self.unary()
        while BIN.get(self.at(), 0) >= low:
            o = self.take()[0]
            y = self.binary(BIN[o] + 1)
            x = Node('bin', x.a, y.b, (x, y), o)
        return x

    def unary(self):
        w, a = self.at(), self.t[self.i][1]
        if w == '(' and self.is_type(1):
            k = 1
            while self.at(k) != ')' and (re.match(r'\w+$|\*$', self.at(k))):
                k += 1
            if self.at(k) != ')':
                raise No('cast')
            self.i += k + 1
            x = self.unary()
            return Node('cast', a, x.b, (x,))
        if w in ('++', '--', '&', '*', '-', '+', '!', '~'):
            self.take()
            x = self.unary()
            return Node('pre', a, x.b, (x,), w)
        if w == 'sizeof':
            self.take()
            self.take('(')
            while self.take()[0] != ')':
                pass
            return Node('const', a, self.t[self.i - 1][2])
        return self.postfix()

    def postfix(self):
        w, a, b = self.take()
        if w == '(':
            x = self.expr(True)
            x = Node('paren', a, self.take(')')[2], (x,))
        elif re.match(r'[A-Za-z_]', w):
            x = Node('name', a, b, (), w)
        elif re.match(r'\d|"|\'', w):
            x = Node('const', a, b, (), w)
        else:
            raise No(w)
        while True:
            w = self.at()
            if w == '(':
                self.take()
                kids = [x]
                while self.at() != ')':
                    if self.is_type():
                        raise No('a type as argument')
                    kids.append(self.assign())
                    if self.at() == ',':
                        self.take()
                x = Node('call', a, self.take(')')[2], kids)
            elif w == '[':
                self.take()
                y = self.expr()
                x = Node('index', a, self.take(']')[2], (x, y))
            elif w in ('.', '->'):
                self.take()
                x = Node('member', a, self.take()[2], (x,), w)
            elif w in ('++', '--'):
                x = Node('post', a, self.take()[2], (x,), w)
            else:
                return x


def put(text, *changes):
    """the text with [(from, to, new)] put in"""
    for a, b, n in sorted(changes, reverse=True):
        text = text[:a] + n + text[b:]
    return text


def paren(s):
    return s if re.fullmatch(r'\w+|\(.*\)', s) and s.count('(') < 2 else '(%s)' % s


class Changer:
    def __init__(self, types, loose):
        self.types, self.loose = types, loose
        self.ways = [(self.commute, 5), (self.regroup, 4), (self.keep, 7), (self.undo, 3), (self.type, 4), (self.order, 5), (self.swap, 5), (self.power, 2),
                     (self.compound, 2), (self.step, 1), (self.pointer, 2), (self.turn, 2), (self.part, 4), (self.join, 2), (self.chain, 1), (self.again, 2),
                     (self.distribute, 1), (self.negate, 1), (self.reuse, 2)]
        if loose:
            self.ways += [(self.cast, 2), (self.once, 1)]

    def __call__(self, text, r):
        for _ in range(40):
            f = r.choices([w for w, _ in self.ways], [n for _, n in self.ways])[0]
            b = Body(text, self.types)
            x = f(b, r)
            if x and x != text:
                return x
        return text

    # ---- pieces
    def trees(self, b):
        return [n for bl in b.blocks for s in bl for t in s[3] for n in t.walk()]

    def pick(self, b, r, ok):
        l = [n for n in self.trees(b) if ok(n)]
        return r.choice(l) if l else None

    def locals(self, b):
        """[(from, to, type, stars, name)] of the plain declarations"""
        out = []
        for x, y in b.decls:
            m = re.fullmatch(r'(.*?)(\**)\s*(\w+);', b.text[x:y], re.S)
            if m and '(' not in m.group(1) and ',' not in m.group(1) and '=' not in m.group(1):
                out.append((x, y, m.group(1).strip(), m.group(2), m.group(3)))
        return out

    def new(self, b):
        n = [int(x) for x in re.findall(r'\btry(\d+)\b', b.text)]
        return 'try%d' % (max(n) + 1 if n else 1)

    def declare(self, b, line, r):
        """where a new declaration goes: behind the last one, or at the head when it needs none of the others"""
        if not b.decls:
            i = b.text.index('{') + 1
            return i, i, '\n    ' + line
        i = b.decls[-1][1]
        if not line.startswith('__typeof__') and r.random() < .5:
            i = r.choice(b.decls)[0]
            return i, i, line + '\n    '
        return i, i, '\n    ' + line

    def holder(self, b, n):
        """the statement of a block that holds a tree, when a line can go in front of it"""
        for bl in b.blocks:
            for s in bl:
                if s[1] <= n.a and n.b <= s[2] and any(n in t.walk() for t in s[3]):
                    return s if s[0] in ('expr', 'if', 'switch', 'return') else None
        return None

    # ---- changes
    def commute(self, b, r):
        n = self.pick(b, r, lambda n: n.kind == 'bin' and (n.op in '+*&|^' or n.op in FLIP))
        if n:
            x, y = n.kids
            s, t = b.text[x.a:x.b], b.text[y.a:y.b]
            if y.kind == 'bin' or n.op != '+' or x.kind == 'bin':
                s = paren(s) if x.kind == 'bin' and BIN[x.op] <= BIN[n.op] else s
            return put(b.text, (n.a, n.b, '%s %s %s' % (t, FLIP.get(n.op, n.op), s)))

    def regroup(self, b, r):
        n = self.pick(b, r, lambda n: n.kind == 'bin' and n.op in '+-*' and (n.kids[0].kind == 'bin' and n.kids[0].op in '+-*' and BIN[n.kids[0].op] == BIN[n.op]
                      or n.kids[1].kind == 'paren' and n.kids[1].kids[0].kind == 'bin' and n.kids[1].kids[0].op in '+-' and n.op in '+-'))
        if not n:
            return None
        g = lambda k: b.text[k.a:k.b]
        x, z = n.kids
        if z.kind == 'paren' and (x.kind != 'bin' or r.random() < .5) and n.op in '+-':
            p, q = z.kids[0].kids
            o = z.kids[0].op
            if n.op == '-':
                o = '+' if o == '-' else '-'
            return put(b.text, (n.a, n.b, r.choice(['%s %s %s %s %s' % (g(x), n.op, g(p), o, g(q)), '%s %s %s %s %s' % (g(x), o, g(q), n.op, g(p))])))
        if x.kind != 'bin' or BIN[x.op] != BIN[n.op]:
            return None
        p, q = x.kids
        if n.op == '*':
            return put(b.text, (n.a, n.b, r.choice(['%s * (%s * %s)' % (g(p), g(q), g(z)), '%s * %s * %s' % (g(p), g(z), g(q))])))
        inner = n.op if x.op == '+' else '+' if n.op == '-' else '-'
        return put(b.text, (n.a, n.b, r.choice(['%s %s (%s %s %s)' % (g(p), x.op, g(q), inner, g(z)), '%s %s %s %s %s' % (g(p), n.op, g(z), x.op, g(q))])))

    def keep(self, b, r):
        """a value goes through a local of its own"""
        n = self.pick(b, r, lambda n: n.kind in ('bin', 'call', 'member', 'index', 'paren', 'choice', 'pre', 'cast') and n.op not in ('++', '--') or n.kind == 'const' and n.op[:1].isdigit())
        s = n and self.holder(b, n)
        if not s or any(n is k.kids[0] and (k.kind in ('set', 'post') or k.kind == 'pre' and k.op in ('++', '--', '&') or k.kind == 'call') for t in s[3] for k in t.walk() if k.kids):
            return None
        v, e = self.new(b), b.text[n.a:n.b]
        if n.kind == 'paren':
            e = e[1:-1]
        arith = n.kind in ('bin', 'const', 'choice', 'paren') or n.kind == 'pre' and n.op in '-~!'
        ty = r.choice(['s32', 's32', 's16', 'u16', '__typeof__(%s)' % e]) if arith else r.choice(['__typeof__(%s)' % e] * 3 + ['s32', 's16'])
        ch = [self.declare(b, '%s %s;' % (ty, v), r), (s[1], s[1], '%s = %s;\n        ' % (v, e)), (n.a, n.b, v)]
        if n.a == s[1]:
            return None
        if r.random() < .3:                          # every like piece of the statement
            ch += [(m.a, m.b, v) for t in s[3] for m in t.walk() if m is not n and m.kind == n.kind and b.text[m.a:m.b] == b.text[n.a:n.b]]
        return put(b.text, *ch)

    def undo(self, b, r):
        """a local that is set once and used once goes away"""
        l = []
        for bl in b.blocks:
            for s, t in zip(bl, bl[1:]):
                if s[0] == 'expr' and s[3][0].kind == 'set' and s[3][0].op == '=' and s[3][0].kids[0].kind == 'name':
                    v = s[3][0].kids[0].op
                    use = [n for x in t[3] for n in x.walk() if n.kind == 'name' and n.op == v]
                    if len(re.findall(r'\b%s\b' % v, b.text)) == 3 and len(use) == 1 or v.startswith('try') and use:
                        l.append((s, v, use))
        if not l:
            return None
        s, v, use = r.choice(l)
        e = b.text[s[3][0].kids[1].a:s[3][0].kids[1].b]
        ch = [(s[1], s[2], '')] + [(u.a, u.b, paren(e)) for u in use]
        ch += [(x, y, '') for x, y, _, _, n in self.locals(b) if n == v]
        return put(b.text, *ch)

    def type(self, b, r):
        l = [x for x in self.locals(b) if x[2] in WHOLE and not x[3]]
        if l:
            x, y, t, _, n = r.choice(l)
            return put(b.text, (x, y, '%s %s;' % (r.choice([w for w in WHOLE[:4 if r.random() < .9 else 6] if w != t]), n)))

    def order(self, b, r):
        """the declarations in another order"""
        if len(b.decls) > 1:
            i, j = r.sample(range(len(b.decls)), 2)
            t = [b.text[x:y] for x, y in b.decls]
            if r.random() < .5:
                t[i], t[j] = t[j], t[i]
            else:
                t.insert(j, t.pop(i))
            return put(b.text, *[(x, y, n) for (x, y), n in zip(b.decls, t)])

    def swap(self, b, r):
        """two statements change places"""
        l = [(s, t) for bl in b.blocks for k, s in enumerate(bl) for t in bl[k + 1:k + 4] if s[0] in ('expr', 'odd') and t[0] in ('expr', 'odd')
             and all(u[0] in ('expr', 'odd') for u in bl[k + 1:bl.index(t)])]
        if l:
            s, t = r.choice(l)
            x, y = b.text[s[1]:s[2]], b.text[t[1]:t[2]]
            if r.random() < .5:
                return put(b.text, (s[1], s[2], y), (t[1], t[2], x))
            return put(b.text, (s[1], s[2], ''), (t[2], t[2], '\n        ' + x))

    def power(self, b, r):
        n = self.pick(b, r, lambda n: n.kind == 'bin' and n.op in ('*', '<<') and n.kids[1].kind == 'const')
        try:
            k = n and int(b.text[n.kids[1].a:n.kids[1].b].rstrip('uUlL'), 0)
        except ValueError:
            return None
        if n:
            x = paren(b.text[n.kids[0].a:n.kids[0].b])
            if n.op == '<<' and k < 16:
                return put(b.text, (n.a, n.b, r.choice(['(%s * %d)', '%s * %d'][:1]) % (x, 1 << k)))
            if n.op == '*' and k > 1 and not k & k - 1:
                return put(b.text, (n.a, n.b, r.choice(['(%s << %d)' % (x, k.bit_length() - 1)] + (['(%s + %s)' % (x, x)] if k == 2 else []))))

    def compound(self, b, r):
        n = self.pick(b, r, lambda n: n.kind == 'set' and (n.op != '=' or n.kids[1].kind == 'bin'))
        if n:
            x, y = (b.text[k.a:k.b] for k in n.kids)
            if n.op != '=':
                y = paren(y) if n.kids[1].kind not in ('name', 'const', 'member', 'call') else y
                l = ['%s = %s %s %s' % (x, x, n.op[:-1], y)] + (['%s = %s %s %s' % (x, y, n.op[:-1], x)] if n.op[0] in '+*&|^' else [])
                return put(b.text, (n.a, n.b, r.choice(l)))
            p, q = (b.text[k.a:k.b] for k in n.kids[1].kids)
            if p == x and n.kids[1].op + '=' in SET:
                return put(b.text, (n.a, n.b, '%s %s= %s' % (x, n.kids[1].op, q)))
            if q == x and n.kids[1].op in '+*&|^':
                return put(b.text, (n.a, n.b, '%s %s= %s' % (x, n.kids[1].op, p)))

    def step(self, b, r):
        n = self.pick(b, r, lambda n: n.kind in ('post', 'pre') and n.op in ('++', '--') or n.kind == 'set' and n.op in ('+=', '-='))
        if n:
            x = b.text[n.kids[0].a:n.kids[0].b]
            if n.kind == 'set':
                return put(b.text, (n.a, n.b, x + n.op[0] * 2)) if b.text[n.kids[1].a:n.kids[1].b] == '1' else None
            if any(s[0] == 'expr' and s[3] and s[3][0] is n for bl in b.blocks for s in bl) or r.random() < .1:
                return put(b.text, (n.a, n.b, r.choice([n.op + x, x + n.op, '%s %s= 1' % (x, n.op[0]), '%s = %s %s 1' % (x, x, n.op[0])])))

    def pointer(self, b, r):
        """T[i].x and (T + i)->x, &T[i] and T + i"""
        n = self.pick(b, r, lambda n: n.kind == 'member' and n.op == '.' and n.kids[0].kind == 'index' or n.kind == 'pre' and n.op == '&' and n.kids[0].kind == 'index'
                      or n.kind == 'index')
        if n:
            i = n.kids[0] if n.kind != 'index' else n
            x, y = (b.text[k.a:k.b] for k in i.kids)
            s = r.choice(['(%s + %s)' % (x, paren(y)), '(%s + %s)' % (paren(y), x)])
            if n.kind == 'member':
                return put(b.text, (n.a, n.b, r.choice([s, '(&%s[%s])' % (x, y)]) + '->' + b.text[i.b:n.b].lstrip('. ')))
            return put(b.text, (n.a, n.b, s if n.kind == 'pre' else '*' + s if r.random() < .3 else '(&%s[0])[%s]' % (x, y)))

    def turn(self, b, r):
        """if (a) x else y the other way round"""
        if b.ifs:
            c, x, y = r.choice(b.ifs)
            e = b.text[c.a:c.b]
            if c.kind == 'pre' and c.op == '!':
                e = b.text[c.kids[0].a:c.kids[0].b]
            elif c.kind == 'bin' and c.op in FLIP:
                e = '%s %s %s' % (b.text[c.kids[0].a:c.kids[0].b], {'<': '>=', '>': '<=', '<=': '>', '>=': '<', '==': '!=', '!=': '=='}[c.op], b.text[c.kids[1].a:c.kids[1].b])
            else:
                e = '!' + paren(e)
            return put(b.text, (c.a, c.b, e), (x[0], x[1], b.text[y[0]:y[1]]), (y[0], y[1], b.text[x[0]:x[1]]))

    def part(self, b, r):
        """a local that is set several times becomes two"""
        l = []
        for x, y, t, s, n in self.locals(b):
            sets = [e for bl in b.blocks for e in bl if e[0] == 'expr' and e[3] and e[3][0].kind == 'set' and e[3][0].op == '=' and b.text[e[3][0].kids[0].a:e[3][0].kids[0].b] == n]
            if len(sets) > 1:
                l.append((x, y, t, s, n, sorted(sets, key=lambda e: e[1])))
        if l:
            x, y, t, s, n, sets = r.choice(l)
            k = r.randrange(1, len(sets))
            a = sets[k][1]
            z = sets[k + 1][1] if k + 1 < len(sets) and r.random() < .5 else len(b.text)
            v = self.new(b)
            return put(b.text[:a] + re.sub(r'(?<![.>\w])%s\b' % n, v, b.text[a:z]) + b.text[z:], self.declare(b, '%s %s%s;' % (t, s, v), r))

    def join(self, b, r):
        """two locals of one type become one"""
        by = collections.defaultdict(list)
        for d in self.locals(b):
            by[d[2], d[3]].append(d)
        l = [v for v in by.values() if len(v) > 1]
        if l:
            p, q = r.sample(r.choice(l), 2)
            return re.sub(r'(?<![.>\w])%s\b' % q[4], p[4], put(b.text, (q[0], q[1], '')))

    def reuse(self, b, r):
        """one use of a local reads another local of the same type that was set from it, or the other way round"""
        l = [(s[3][0].kids[0].op, s[3][0].kids[1], s) for bl in b.blocks for s in bl if s[0] == 'expr' and s[3] and s[3][0].kind == 'set' and s[3][0].op == '=' and s[3][0].kids[0].kind == 'name']
        if l:
            v, e, s = r.choice(l)
            x = b.text[e.a:e.b]
            u = [n for n in self.trees(b) if n.a > s[2] and (n.kind == 'name' and n.op == v or n.kind == e.kind and b.text[n.a:n.b] == x)]
            if u and len(x) > 1:
                n = r.choice(u)
                return put(b.text, (n.a, n.b, paren(x) if n.kind == 'name' and n.op == v else v))

    def chain(self, b, r):
        """a = 0; b = 0; and a = b = 0;"""
        l = []
        for bl in b.blocks:
            for s, t in zip(bl, bl[1:]):
                if s[0] == t[0] == 'expr' and all(q[3][0].kind == 'set' and q[3][0].op == '=' for q in (s, t)) and b.text[s[3][0].kids[1].a:s[3][0].kids[1].b] == b.text[t[3][0].kids[1].a:t[3][0].kids[1].b]:
                    l.append((s, t))
            for s in bl:
                if s[0] == 'expr' and s[3][0].kind == 'set' and s[3][0].op == '=' and s[3][0].kids[1].kind == 'set':
                    l.append((s, None))
        if l:
            s, t = r.choice(l)
            g = lambda k: b.text[k.a:k.b]
            if t:
                x, y = s[3][0], t[3][0]
                p, q = r.sample([g(x.kids[0]), g(y.kids[0])], 2)
                return put(b.text, (s[1], s[2], ''), (t[1], t[2], '%s = %s = %s;' % (p, q, g(x.kids[1]))))
            x = s[3][0]
            y = x.kids[1]
            p, q = r.sample([g(x.kids[0]), g(y.kids[0])], 2)
            return put(b.text, (s[1], s[2], '%s = %s;\n        %s = %s;' % (p, g(y.kids[1]), q, g(y.kids[1]))))

    def again(self, b, r):
        """x = e; becomes x = part; x = x + rest;"""
        l = [s for bl in b.blocks for s in bl if s[0] == 'expr' and s[3][0].kind == 'set' and s[3][0].op == '=' and s[3][0].kids[1].kind == 'bin' and s[3][0].kids[0].kind in ('name', 'member')]
        if l:
            s = r.choice(l)
            x, y = s[3][0].kids
            v = b.text[x.a:x.b]
            p, q = y.kids
            if r.random() < .5 and y.op in '+*&|^':
                p, q = q, p
            e = b.text[q.a:q.b]
            return put(b.text, (s[1], s[2], '%s = %s;\n        %s %s= %s;' % (v, b.text[p.a:p.b], v, y.op, e))) if y.op + '=' in SET else None

    def distribute(self, b, r):
        """(a + b) * c and a * c + b * c"""
        n = self.pick(b, r, lambda n: n.kind == 'bin' and n.op == '*' and n.kids[0].kind == 'paren' and n.kids[0].kids[0].kind == 'bin' and n.kids[0].kids[0].op in '+-' and n.kids[1].kind == 'const')
        if n:
            q = n.kids[0].kids[0]
            p, s, c = (b.text[k.a:k.b] for k in (*q.kids, n.kids[1]))
            return put(b.text, (n.a, n.b, '(%s * %s %s %s * %s)' % (paren(p), c, q.op, paren(s), c)))

    def negate(self, b, r):
        """a - 5 and a + -5"""
        n = self.pick(b, r, lambda n: n.kind == 'bin' and n.op in '+-' and n.kids[1].kind in ('const', 'pre') and (n.kids[1].kind == 'const' or n.kids[1].op == '-'))
        if n:
            x, y = (b.text[k.a:k.b] for k in n.kids)
            o = '-' if n.op == '+' else '+'
            return put(b.text, (n.a, n.b, '%s %s %s' % (x, o, y[1:] if y[0] == '-' else '-' + y)))

    def cast(self, b, r):
        n = self.pick(b, r, lambda n: n.kind in ('bin', 'member', 'name', 'index', 'call', 'paren'))
        s = n and self.holder(b, n)
        if s and not (s[3] and s[3][0].kind == 'set' and s[3][0].kids[0].a <= n.a < s[3][0].kids[0].b):
            return put(b.text, (n.a, n.b, '(%s)%s' % (r.choice(WHOLE[:5]), paren(b.text[n.a:n.b]))))

    def once(self, b, r):
        l = [s for bl in b.blocks for s in bl if s[0] == 'expr']
        if l:
            s = r.choice(l)
            return put(b.text, (s[1], s[2], 'do {\n            %s\n        } while (0);' % b.text[s[1]:s[2]]))


# ---------------------------------------------------------------- trying

class Trial:
    def __init__(self, path, va):
        self.path = os.path.abspath(path)
        full = open(self.path, encoding='utf-8').read()
        tg = {a: (s, n) for s, a, n in grade.tags(self.path)}
        if va not in tg:
            raise SystemExit('search: %s has no routine %08X' % (path, va))
        self.va, (self.seg, self.name) = va, tg[va]
        self.where = {n: a for a, (s, n) in tg.items()}
        head, self.body, tail = [], None, []
        for kind, t in clone.split(full):
            if kind == 'comment' and '@build' not in t:
                continue
            if kind == 'func' and not re.search(r'\b(?:inline|__inline__)\b', t[:t.index('{')]):
                if re.search(r'\b%s\s*\(' % self.name, t[:t.index('{')]):
                    self.body = t
                    continue
                t = t[:t.index('{')].strip()
                t = t[:t.index('(')] + '();' if ';' in t else t + ';'      # parameters declared behind the list
                if self.body is not None:
                    continue
            (head if self.body is None else tail).append(t)
        if self.body is None:
            raise SystemExit('search: the function %s was not found' % self.name)
        self.head = '\n'.join(head) + '\n'
        opt = self.opt = build_options.options(self.seg, va, full)
        self.old = 'early' in opt and os.path.exists(os.path.join(grade.GCC_EARLY, 'cc1'))
        self.gcc = grade.GCC_EARLY if self.old else grade.GCC
        self.f = codemap.get(self.seg, va)
        self.theirs = grade.trim(i.w for i in self.f.ins)
        self.small = grade.Small(self.seg, 'G8' in opt)
        self.seen, self.room = {}, tempfile.TemporaryDirectory(prefix='ff7search')
        self.dir = self.room.name
        self.kt = [self.shape(w) for w in self.theirs]
        self.why = ''

    def types(self):
        p = subprocess.run([os.path.join(self.gcc, 'cpp')] + grade.CPP + ['-I' + os.path.dirname(self.path), self.path], capture_output=True, encoding='latin1').stdout
        return set(re.findall(r'\}\s*(\w+)\s*;', p)) | set(re.findall(r'\btypedef\b[^;{]*?(\w+)\s*;', p))

    @staticmethod
    def shape(w):
        """a word without its registers and numbers"""
        o = w >> 26
        return w & 0xfc00003f if o == 0 else w & 0xfc1f0000 if o == 1 else o << 26

    def score(self, body):
        d = self.dir
        c, i, s, o = (os.path.join(d, 'x.' + e) for e in ('c', 'i', 's', 'o'))
        open(c, 'w', encoding='utf-8').write(self.head + body)
        p = subprocess.run([os.path.join(self.gcc, 'cpp')] + grade.CPP + ['-I' + os.path.dirname(self.path), c, i], capture_output=True, encoding='latin1')
        if p.returncode:
            self.why = p.stderr
            return None
        level = [x for x in self.opt if x.startswith('O')]
        fl = ['-' + level[0] if level and f == '-O2' else f for f in grade.FLAGS]
        p = subprocess.run([os.path.join(self.gcc, 'cc1'), '-quiet'] + fl + ([] if self.old else grade.LATE) + [f for k, f in grade.FORCE.items() if k in self.opt]
                           + ['-G8' if 'G8' in self.opt else '-G0', i, '-o', s], capture_output=True, encoding='latin1')
        err = [x for x in p.stderr.split('\n') if x.strip() and 'In function' not in x and 'At top level' not in x]
        if p.returncode or err:
            self.why = p.stderr
            return None
        t = open(s, encoding='latin1').read()
        h = hashlib.md5(t.encode('latin1')).digest()
        if h in self.seen:
            return self.seen[h]
        self.seen[h] = None
        try:
            t = aspsx.translate(t, self.small, 'old' in self.opt, 'early' in self.opt and not self.old, 'li' in self.opt)
        except ValueError as e:
            self.why = str(e)
            return None
        p = subprocess.run([grade.MC, '-triple=mipsel-unknown-elf', '-mcpu=mips1', '-filetype=obj', '-o', o, '-'], input=t, capture_output=True, encoding='latin1')
        if p.returncode:
            self.why = p.stderr
            return None
        g = grade.Grader(grade.Obj(open(o, 'rb').read()), self.seg, dict(self.where))
        if self.name not in g.fn:
            return None
        ours, notes = g.resolve(self.name, self.theirs)
        if ours == self.theirs:
            n = len([x for x in notes if 'jump' not in x])
        else:
            n, a, b = 0, self.kt, [self.shape(w) for w in ours]
            if a == b:
                n = sum(x != y for x, y in zip(ours, self.theirs))
            else:
                for op, p1, p2, q1, q2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
                    n += sum(x != y for x, y in zip(self.theirs[p1:p2], ours[q1:q2])) if op == 'equal' else 5 * (p2 - p1 + q2 - q1)
        self.seen[h] = n
        if len(self.seen) > 200000:
            self.seen.clear()
        return n


def work(k, path, va, start, until, loose, best, text, lock, tried):
    r = random.Random(va * 977 + k + int(time.time()))
    T = Trial(path, va)
    ch = Changer(T.types(), loose)
    here, at = start, T.score(start)
    idle, n = 0, 0
    while time.time() < until and best.value > 0:
        n += 1
        x = here
        try:
            for _ in range(r.choice((1, 1, 1, 2, 2, 3))):
                x = ch(x, r)
        except (No, IndexError, ValueError, StopIteration):
            continue
        v = T.score(x)
        idle += 1
        if v is None:
            continue
        if v < at or v == at and r.random() < .3 or v <= at + 3 and r.random() < .003:
            if v < at:
                idle = 0
            here, at = x, v
        if v < best.value:
            with lock:
                if v < best.value:
                    best.value = v
                    text[:] = [x]
        if idle > 1500:                              # stuck: from the best, or from the start again
            here = text[0] if r.random() < .6 else start
            at, idle = T.score(here), 0
            if at is None:
                here, at = start, T.score(start)
    with lock:
        tried.value += n
    T.room.cleanup()


def tidy(text):
    """one statement a line, indented by its depth, no empty lines but the one behind the declarations"""
    out, depth = [], 0
    for l in text.split('\n'):
        l = l.strip()
        if l:
            d = depth - l.startswith('}') - bool(re.match(r'(case\b.*|default|\w+):', l))
            out.append(('    ' * max(d, 0) if l[0] != '#' else '') + l)
            depth += l.count('{') - l.count('}')
    k = next((i for i, l in enumerate(out) if i > 1 and l.startswith('    ') and not re.match(r'\s+(?:__typeof__\(.*\)|(?:static |extern |const |volatile |struct |unsigned )*\w+) \**\w+(?:\[[^\]]*\])*(?: = .*)?;|\s+return', l)), 0)
    return '\n'.join(out[:k] + ([''] if k > 2 else []) + out[k:])


def shrink(T, start, x, limit, until):
    """take back every change that was not needed"""
    ch, r = Changer(T.types(), False), random.Random(1)
    words = lambda s: [m.group(0) for m in re.finditer(r'\s+|' + TOK.pattern, s, re.S)]
    good = lambda s: (lambda v: v is not None and v <= limit)(T.score(s))
    size = lambda s: sum(p2 - p1 + q2 - q1 for op, p1, p2, q1, q2 in difflib.SequenceMatcher(None, base, TOK.findall(s), autojunk=False).get_opcodes() if op != 'equal')
    start = tidy(start)
    base = TOK.findall(start)
    y = tidy(x)
    x = y if good(y) else x
    A, moved = words(start), True
    while moved and time.time() < until:
        moved = False
        B = words(x)
        ops = [o for o in difflib.SequenceMatcher(None, A, B, autojunk=False).get_opcodes() if o[0] != 'equal']
        near = lambda k: ops[k:k + 2] if k + 1 < len(ops) else None
        tries = [[o] for o in ops] + [z for z in map(near, range(len(ops))) if z] + [r.sample(ops, 2) for _ in range(3 * len(ops)) if len(ops) > 2] + [r.sample(ops, 3) for _ in range(3 * len(ops)) if len(ops) > 3]
        for hs in tries:
            C = list(B)
            for _, p1, p2, q1, q2 in sorted(hs, key=lambda o: -o[3]):
                C[q1:q2] = A[p1:p2]
            c = ''.join(C)
            if c != x and good(c):
                x, moved = c, True
                break
            if time.time() > until:
                break
        for v in set(re.findall(r'\btry\d+\b', x)) if not moved else ():
            c = re.sub(r'[^\n;{}]*\b%s;' % v, '', re.sub(r'(?<=[\n;{}])\s*%s = [^;]*;' % v, '', x), count=1)
            if v not in c and good(c):               # set and never read
                x, moved = c, True
                break
        if not moved:                                # smaller by some change of its own
            n = size(x)
            for _ in range(400):
                try:
                    c = ch(x, r)
                    if r.random() < .4:
                        c = ch(c, r)
                except (No, IndexError, ValueError, StopIteration):
                    continue
                if size(c) < n and good(c):
                    x, moved = c, True
                    break
                if time.time() > until:
                    break
    y = tidy(x)
    return y if good(y) else x


def main():
    a = sys.argv[1:]
    opt = {}
    for k, d in (('--minutes', '5'), ('--jobs', '4'), ('--from', '')):
        opt[k] = d
        if k in a:
            i = a.index(k)
            opt[k] = a[i + 1]
            del a[i:i + 2]
    loose = '--loose' in a
    a = [x for x in a if x != '--loose']
    if len(a) != 2:
        raise SystemExit(__doc__)
    va = int(a[1], 16)
    sym.table()
    T = Trial(a[0], va)
    start = T.body
    if opt['--from']:
        start = open(opt['--from'], encoding='utf-8').read()
    s0 = T.score(start)
    if s0 is None:
        raise SystemExit('search: the routine by itself does not compile: ' + T.why[:600])
    try:
        Body(start, T.types())
    except (No, IndexError, StopIteration) as e:
        raise SystemExit('search: this C cannot be read: %r' % e)
    m = multiprocessing.get_context('fork')
    best, tried, lock, text = m.Value('i', s0), m.Value('i', 0), m.Lock(), m.Manager().list([start])
    until = time.time() + 60 * float(opt['--minutes'])
    ps = [m.Process(target=work, args=(k, a[0], va, start, until, loose, best, text, lock, tried)) for k in range(int(opt['--jobs']))]
    t0 = time.time()
    if s0:
        for p in ps:
            p.start()
        for p in ps:
            p.join()
    out = os.path.join(OUT, '%s_%08X' % (T.seg, va))
    os.makedirs(out, exist_ok=True)
    was = re.match(r'score (\d+)', open(os.path.join(out, 'best.txt')).read()) if os.path.exists(os.path.join(out, 'best.txt')) else None
    if best.value < s0:
        text[0] = shrink(T, T.body, text[0], best.value, time.time() + 60)
    line = '%s %08X: score %d, was %d; %d tries in %d s' % (T.seg, va, best.value, s0, tried.value, time.time() - t0)
    if not was or best.value < int(was.group(1)) or '--from' in sys.argv:
        open(os.path.join(out, 'best.c'), 'w', encoding='utf-8').write(text[0] + '\n')
        d = '\n'.join(difflib.unified_diff(tidy(T.body).split('\n'), text[0].split('\n'), 'in the file', 'found', lineterm='', n=1))
        open(os.path.join(out, 'best.txt'), 'w', encoding='utf-8').write('score %d\n%s\n\n%s\n' % (best.value, line, d))
    print(line)
    return int(best.value > 0)


if __name__ == '__main__':
    sys.exit(main())
