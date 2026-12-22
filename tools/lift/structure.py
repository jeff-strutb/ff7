"""From blocks to nested statements. /Od lays code out in source order, so the shape of the
source is read off the order of the blocks and the places their jumps go; nothing is guessed.

Nodes: ('s', stmt) ('if', c, then, else) ('while', c, body) ('for', init, c, inc, body)
('do', body, c) ('switch', selector, size, [(labels, body)]) ('break',) ('continue',)
('return',) ('goto', va) ('label', va). A body is a list of nodes."""
from symex import Func, NeedsGoto, NotATemp, Unsupported

neg = Func.negate


class Shape:
    def __init__(self, f, gotos=()):
        self.f, self.gotos = f, gotos
        self.tv = {}
        self.labels = set()
        self.B = [b for b in f.blocks]
        for b in self.B:
            b.term = tuple(b.term) + (None,) * 0
        self.valued = any(s[0] == 'ret' for b in f.blocks for s in b.stmts)
        self.explicit = {b.va: b.ins[-1].mn == 'jmp' for b in self.B}
        self.stubs()
        for b in self.B:
            if b.term[0] == 'jmp' and (b.end, b.term[1]) in gotos:
                b.term = ('goto', b.term[1])
                self.labels.add(b.term[1])
        self.link()
        self.values()
        self.short_circuit()
        self.index()
        self.used_loops = set()
        self.body = self.parse(0, len(self.B), f.epi, None, None) if self.B else []

    # ---- graph
    def stubs(self):
        """A goto compiles to a jump to a stub behind the function's last statement."""
        B, stub = self.B, {}
        def is_stub(b):
            # reached only by plain jumps, one of them from above the place it goes to; the jump
            # back at the end of a loop is reached from inside the loop, below that place
            to = [x for x in B if x.term[0] in ('jmp', 'goto') and x.term[1] == b.va]
            return to and all(self.explicit[x.va] for x in to) and any(x.va < b.term[1] for x in to) and \
                not any(x.term[0] == 'br' and x.term[2] == b.va for x in B)
        while B and len(B[-1].ins) == 1 and B[-1].ins[0].mn == 'jmp' and B[-1].term[0] == 'jmp' and len(B) > 1 \
                and B[-1].term[1] < B[-1].va and self.explicit[B[-2].va] and self.B[-2].term[0] == 'jmp' and is_stub(B[-1]):
            stub[B[-1].va] = B[-1].term[1]
            B.pop()
        targets = {b.term[1] for b in B if b.term[0] == 'jmp'}
        if not all(v in targets for v in stub):
            raise Unsupported('jump stubs')
        for b in B:
            if b.term[0] == 'jmp' and b.term[1] in stub:
                b.term = ('goto', stub[b.term[1]])
                self.labels.add(b.term[1])
            elif b.term[0] == 'br' and b.term[2] in stub:
                raise Unsupported('conditional jump to a stub')

    def succ(self, b, n):
        t = b.term
        nx = self.B[n + 1].va if n + 1 < len(self.B) else self.f.epi
        if t[0] in ('jmp', 'goto'):
            return [t[1]]
        if t[0] == 'br':
            return [nx, t[2]]
        return sorted(set(t[1]['targets']) | {t[1]['default']})

    def link(self):
        self.at = {b.va: b for b in self.B}
        for b in self.B:
            b.preds = []
        for n, b in enumerate(self.B):
            for s in self.succ(b, n):
                if s in self.at and b not in self.at[s].preds:
                    self.at[s].preds.append(b)

    def index(self):
        self.pos = {b.va: n for n, b in enumerate(self.B)}
        self.pos[self.f.epi] = len(self.B)

    def quiet(self, b):
        """Only calls whose results are part of a later expression."""
        return all(s[0] == 'call' and self.f.calls[s[1]].used for s in b.stmts)

    # ---- conditional values
    def values(self):
        for d, (a, c, r) in sorted(self.f.cond.items(), key=lambda kv: kv[1][2] - kv[1][0]):
            try:
                self.value(d, a, c, r)
            except Unsupported as x:
                raise NotATemp(d, str(x))

    def value(self, d, a, c, r):
        if True:
            hold = lambda va: next((b for b in self.B if b.va <= va < b.end), None)
            A, C, J = hold(a), hold(c), self.at.get(r)
            if not (A and C and J) or not A.stmts or not C.stmts or A.stmts[-1][:2] != ('tmp', d) or C.stmts[-1][:2] != ('tmp', d):
                raise Unsupported('conditional value')
            # the blocks that decide between the two arms
            heads = [b for b in self.B if b.va < A.va and b.term[0] == 'br']
            H, grow = [], True
            goal = {A.va, C.va}
            n = self.B.index(A) - 1
            while n >= 0:
                b = self.B[n]
                if b.term[0] == 'br' and b.term[2] in goal | {x.va for x in H}:
                    H.insert(0, b)
                    if not self.quiet(b) or not any(p for p in b.preds if p.va < b.va and p.term[0] == 'br' and
                                                    p.term[2] in goal | {x.va for x in H}):
                        break
                    n -= 1
                else:
                    break
            if not H:
                raise Unsupported('conditional value without its condition')
            cond = self.decide(H, A.va, C.va)
            va, vc = A.stmts[-1], C.stmts[-1]
            for b in (A, C):
                if not self.quiet_stmts(b.stmts[:-1]):
                    if any(s[0] not in ('=', 'call') for s in b.stmts[:-1]):
                        raise Unsupported('statement inside a conditional value')
                    s = b.stmts[-1]
                    b.stmts = [s[:2] + (('seq', tuple(b.stmts[:-1]), s[2]),) + s[3:]]
            va, vc = A.stmts[-1], C.stmts[-1]
            if va[2] == ('c', 1) and vc[2] == ('c', 0):
                val = ('bool', cond)
            elif va[2] == ('c', 0) and vc[2] == ('c', 1):
                val = ('bool', neg(cond))
            else:
                val = ('cond', cond, va[2], vc[2])
            self.tv[d] = val
            h = H[0]
            h.stmts = h.stmts + [s for b in H[1:] for s in b.stmts] + A.stmts[:-1] + C.stmts[:-1] + J.stmts
            h.term, h.end = J.term, J.end
            self.explicit[h.va] = self.explicit[J.va]
            gone = {id(b) for b in H[1:]} | {id(A), id(C), id(J)}
            self.B = [b for b in self.B if id(b) not in gone]
            self.link()

    def quiet_stmts(self, ss):
        return all(s[0] == 'call' and self.f.calls[s[1]].used for s in ss)

    def decide(self, H, yes, no):
        """Condition under which control starting at H[0] reaches `yes` rather than `no`."""
        at = {b.va: k for k, b in enumerate(H)}

        def go(k):
            b = H[k]
            _, c, t = b.term
            fall = H[k + 1].va if k + 1 < len(H) else yes
            T, F = leaf(t), leaf(fall)
            if F is True:
                return neg(c) if T is False else ('or', c, None)
            if T is True:
                return ('or', c, F)
            if T is False:
                return ('and', neg(c), F)
            raise Unsupported('condition shape')

        def leaf(va):
            return True if va == yes else False if va == no else go(at[va])
        # a chain mixing && and || is reduced pairwise, last first
        terms = [(b.va, b.term[1], b.term[2]) for b in H]
        while len(terms) > 1:
            done = False
            for k in range(len(terms) - 2, -1, -1):
                (va, c, t), (vb, d, u) = terms[k], terms[k + 1]
                fall = terms[k + 2][0] if k + 2 < len(terms) else yes
                if any(x[2] == vb for x in terms):
                    continue
                if t == u:
                    terms[k:k + 2] = [(va, ('or', c, d), u)]
                elif t == fall:
                    terms[k:k + 2] = [(va, ('and', neg(c), d), u)]
                else:
                    continue
                done = True
                break
            if not done:
                raise Unsupported('condition shape')
        va, c, t = terms[0]
        if t == no:
            return neg(c)
        if t == yes:
            return c
        raise Unsupported('condition shape')

    # ---- && and ||
    @staticmethod
    def on_selector(c):
        return c[0] == 'rel' and c[2][0] == 'sel'

    def short_circuit(self):
        again = True
        while again:
            again = False
            for n in range(len(self.B) - 2, -1, -1):
                x, y = self.B[n], self.B[n + 1]
                if x.term[0] != 'br' or y.term[0] != 'br' or y.preds != [x] or x.term[2] == y.va:
                    continue
                if self.on_selector(x.term[1]) or self.on_selector(y.term[1]) or y.va in self.labels:
                    continue
                fall = self.B[n + 2].va if n + 2 < len(self.B) else self.f.epi
                t, u, d = x.term[2], y.term[2], y.term[1]
                quiet = self.quiet(y)
                if not quiet:
                    if any(s[0] not in ('=', 'call') for s in y.stmts):
                        continue
                    before = self.B[self.find(t) - 1] if t in self.at and self.find(t) else None
                    if t == u and not (before is not None and self.explicit[before.va] and before.term[0] == 'jmp' and before.va > y.va):
                        continue
                    if t != u and t != fall:
                        continue
                    d = ('comma', tuple(s for s in y.stmts), d)
                if t == u and u > y.va:
                    c = ('or', x.term[1], d)
                elif t == fall:
                    c = ('and', neg(x.term[1]), d)
                else:
                    continue
                x.term = ('br', c, u)
                if quiet:
                    x.stmts = x.stmts + y.stmts
                x.end = y.end
                self.explicit[x.va] = False
                del self.B[n + 1]
                self.link()
                again = True
                break

    def find(self, va):
        return next(n for n, b in enumerate(self.B) if b.va == va)

    # ---- nesting
    def parse(self, i, j, E, brk, cont, skip=None):
        """Blocks i..j-1; E is where control goes after them."""
        out, n = [], i
        while n < j:
            b = self.B[n]
            if b.va in self.labels and (b.va, 'l') not in self.used_loops:
                self.used_loops.add((b.va, 'l'))
                out.append(('label', b.va))
            r = self.loop(n, j, E, skip)
            if r:
                nodes, n = r
                out += nodes
                continue
            r = self.for_loop(n, j, E)
            if r:
                nodes, n = r
                out += nodes
                continue
            out += [('s', s) for s in b.stmts]
            t = b.term
            if t[0] == 'goto':
                out.append(('goto', t[1]))
                n += 1
            elif t[0] == 'jmp':
                nx = self.B[n + 1].va if n + 1 < len(self.B) else self.f.epi
                if n + 1 == j and t[1] == E:
                    pass
                elif t[1] == nx and not self.explicit[b.va]:
                    pass
                else:
                    out.append(self.leave(t[1], brk, cont, b))
                n += 1
            elif t[0] == 'br':
                if self.on_selector(t[1]):
                    nodes, n = self.switch_chain(n, j, E, brk, cont)
                else:
                    nodes, n = self.branch(n, j, E, brk, cont)
                out += nodes
            else:
                nodes, n = self.switch_table(n, j, E, brk, cont)
                out += nodes
        if j > i and brk is not None and brk != E and j <= len(self.B):
            # the last statement of a loop is a break: its jump, to the next instruction, is not there
            fall = self.B[j].va if j < len(self.B) else self.f.epi
            last = self.B[j - 1]
            if fall == brk and not (last.term[0] in ('jmp', 'goto') and self.explicit[last.va]) and out and out[-1][0] not in ('break', 'return', 'goto', 'continue'):
                out.append(('break',))
        return out

    def leave(self, t, brk, cont, b):
        if t == brk:
            return ('break',)
        if t == cont:
            return ('continue',)
        if t == self.f.epi:
            return ('return',)
        raise NeedsGoto({(b.end, t)}, 'jump %#x -> %#x has no source form' % (b.va, t))

    def branch(self, n, j, E, brk, cont):
        b = self.B[n]
        _, c, t = b.term
        k = j if t == E else self.pos.get(t)
        if k is None or not n < k <= j:
            raise NeedsGoto(set(), 'branch %#x -> %#x' % (b.va, t))
        if k == n + 1:
            return [('if', neg(c), [], None)], k
        last = self.B[k - 1]
        end = self.B[k].va if k < len(self.B) else self.f.epi
        if self.f.new and k == n + 2 and last.term == ('jmp', self.f.epi) and self.explicit[last.va] and not last.stmts:
            return [('if', neg(c), [('return',)], None)], k
        if last.term[0] == 'jmp' and self.explicit[last.va] and k < j or (last.term[0] == 'jmp' and self.explicit[last.va] and t != E):
            M = last.term[1]
            m = j if M == E else self.pos.get(M)
            ends_in_return = last.stmts and last.stmts[-1][0] in (('ret', 'ret?') if self.valued else ('ret',))
            inner = M in (brk, cont, self.f.epi) and M != E
            if m is not None and k <= m <= j and M > t and not inner and not ends_in_return:
                then = self.parse(n + 1, k, M, brk, cont)
                other = self.parse(k, m, M, brk, cont)
                return [('if', neg(c), then, other)], m
        return [('if', neg(c), self.parse(n + 1, k, t, brk, cont), None)], k

    def loop(self, n, j, E, skip):
        """A loop, or the jumps back as gotos when what is between them is no loop body."""
        top = self.B[n].va
        try:
            return self.loop_at(n, j, E, skip)
        except NeedsGoto as x:
            back = {(b.end, top) for b in self.B[n:j] if b.term == ('jmp', top) and self.explicit[b.va]}
            if x.jumps or not back or back <= set(self.gotos):
                raise
            raise NeedsGoto(back, str(x))

    def loop_at(self, n, j, E, skip):
        """while, for (;;) and do ... while: a jump back to block n."""
        b = self.B[n]
        backs = [k for k in range(n, j) if self.B[k].term[0] in ('jmp', 'br') and
                 (self.B[k].term[1] if self.B[k].term[0] == 'jmp' else self.B[k].term[2]) == b.va and (b.va, k) not in self.used_loops]
        if not backs:
            return None
        k = backs[-1]
        for q in backs:
            if q == k or self.B[k].term[0] == 'jmp':
                self.used_loops.add((b.va, q))
        if self.B[k].term[0] == 'jmp':
            k = self.last_of(b, k, j)
        last = self.B[k]
        after = self.B[k + 1].va if k + 1 < len(self.B) else self.f.epi
        if last.term[0] == 'br':
            c = last.term[1]
            last.term = ('jmp', after)
            self.explicit[last.va] = False
            ct = last.va if not last.stmts or self.quiet(last) else None
            if ct is None and any(self.explicit[p.va] and p.term == ('jmp', last.va) for p in last.preds):
                # continue jumps to a condition that holds assignments
                c = ('comma', tuple(last.stmts), c)
                last.stmts = []
                ct = last.va
            if ct is not None and k > n:
                body = self.parse(n, k, last.va, after, ct)
                body += [('s', s) for s in last.stmts]
            else:
                body = self.parse(n, k + 1, after, after, ct)
            return [('do', body, c)], k + 1
        if b.term[0] == 'br' and b.term[2] == after and not self.on_selector(b.term[1]):
            c = neg(b.term[1])
            ss = [s for s in b.stmts if not (s[0] == 'call' and self.f.calls[s[1]].used)]
            if ss:
                c = ('comma', tuple(ss), c)
            return [('while', c, self.parse(n + 1, k + 1, b.va, after, b.va))], k + 1
        return [('while', None, self.parse(n, k + 1, b.va, after, b.va))], k + 1

    def last_of(self, test, k, j):
        """The last block of a loop. A body that ends in a return has no jump back at its end, and
        then the place the test leaves to says where it stops."""
        if test.term[0] == 'br' and not self.on_selector(test.term[1]):
            out = self.pos.get(test.term[2])
            if out is not None and k + 1 < out <= j and (
                    self.B[out - 1].term[0] in ('jmp', 'goto') and self.explicit[self.B[out - 1].va]
                    and (self.B[out - 1].term[1] == self.f.epi or self.B[out - 1].term[0] == 'goto')
                    or self.B[out - 1].term[0] == 'jmp' and self.B[out - 1].term[1] == test.term[2]
                    or self.B[out - 1].term[0] == 'br' and test.term[2] in (self.B[out - 1].term[2],)):
                return out - 1
        return k

    def for_loop(self, n, j, E):
        """init; jmp TEST; STEP: ...; TEST: condition; body; jmp STEP."""
        b = self.B[n]
        if b.term[0] != 'jmp' or not self.explicit[b.va] or n + 2 >= j:
            return None
        t = self.pos.get(b.term[1])
        if t is None or not n + 1 < t < j:
            return None
        step = self.B[n + 1]
        backs = [k for k in range(t, j) if self.B[k].term == ('jmp', step.va) and self.explicit[self.B[k].va]]
        if not backs or any(p.va < step.va for p in step.preds):
            return None
        if t != n + 2:
            raise Unsupported('loop step of several blocks')
        k = self.last_of(self.B[t], backs[-1], j)
        after = self.B[k + 1].va if k + 1 < len(self.B) else self.f.epi
        stmts = list(b.stmts)
        test = self.B[t]
        init, c, first = None, None, t
        if test.term[0] == 'br' and test.term[2] == after and not self.on_selector(test.term[1]):
            c = neg(test.term[1])
            ss = [s for s in test.stmts if not (s[0] == 'call' and self.f.calls[s[1]].used)]
            if ss:
                c = ('comma', tuple(ss), c)
            first = t + 1
        if stmts and stmts[-1][0] == '=':
            init = stmts.pop()
        self.used_loops.add((step.va, k))
        body = self.parse(first, k + 1, step.va, after, step.va)
        inc = tuple(s for s in step.stmts if not (s[0] == 'call' and self.f.calls[s[1]].used))
        return [('s', s) for s in stmts] + [('for', init, c, inc, body)], k + 1

    # ---- switch
    def switch_chain(self, n, j, E, brk, cont):
        d = self.B[n].term[1][2][1]
        chain, k = {}, n
        while k < len(self.B):
            x = self.B[k]
            if x.term[0] == 'br' and self.on_selector(x.term[1]) and x.term[1][2][1] == d:
                chain[x.va] = k
            elif k > n and x.term[0] == 'table' and x.term[1]['slot'] == d and self.B[k - 1].va in chain:
                chain[x.va] = k
            elif k > n and len(x.ins) == 1 and x.ins[0].mn == 'jmp' and x.term[0] == 'jmp' and self.B[k - 1].va in chain \
                    and self.B[k - 1].term[0] == 'br':
                chain[x.va] = k
            else:
                break
            k += 1
        cases, default = {}, None
        for k2 in chain.values():
            x = self.B[k2]
            if x.term[0] == 'jmp':
                default = x.term[1]
            elif x.term[0] == 'table' and default is None:
                default = x.term[1]['default']
        if default is None:
            raise NotATemp(d, 'switch without a default')

        big = []

        def go(va, lo, hi):
            if lo > hi or va == default:
                return
            if va not in chain:
                if hi - lo > 1024:
                    raise Unsupported('switch range')
                for v in range(lo, hi + 1):
                    cases.setdefault(va, []).append(v)
                return
            x = self.B[chain[va]]
            if x.term[0] == 'jmp':
                return go(x.term[1], lo, hi)
            _, op, _, c, uns = x.term[1]
            if uns and self.f.new and op in ('>', '<=', '<', '>='):
                big.append(1)
            behind = self.B[chain[va] + 1] if chain[va] + 1 < len(self.B) else None
            if behind is not None and behind.va in chain and behind.term[0] == 'table':
                t = behind.term[1]
                for q, to in enumerate(t['targets']):
                    if to != default or q in (0, len(t['targets']) - 1):
                        cases.setdefault(to, []).append(q + t['bias'])
                return
            v, t, f = c[1], x.term[2], self.B[chain[va] + 1].va
            if op == '==':
                if lo <= v <= hi:
                    go(t, v, v)
                go(f, lo + (v == lo), hi - (v == hi)) if v in (lo, hi) else go(f, lo, hi)
            elif op == '>':
                go(t, max(lo, v + 1), hi)
                go(f, lo, min(hi, v))
            elif op == '<=':
                go(t, max(lo, 0) if uns else lo, min(hi, v))
                go(f, max(lo, v + 1), hi)
            elif op == '<':
                go(t, lo, min(hi, v - 1))
                go(f, max(lo, v), hi)
            elif op == '>=':
                go(t, max(lo, v), hi)
                go(f, lo, min(hi, v - 1))
            else:
                raise Unsupported('switch test ' + op)

        size = self.f.selx[d][1]
        lo, hi = (0, 255) if size == 1 else (-1 << 31, (1 << 31) - 1)
        go(self.B[n].va, lo, hi)
        if big and size == 4:
            self.f.selx[d] = (('cast', 'u32', self.f.selx[d][0]), size)
        return self.switch(d, cases, default, k, j, E, brk, cont)

    def switch_table(self, n, j, E, brk, cont):
        t = self.B[n].term[1]
        # the bound test `cmp; ja default` ended the block before this one
        cases = {}
        last = len(t['targets']) - 1
        for k, va in enumerate(t['targets']):
            if va != t['default'] or k in (0, last):
                cases.setdefault(va, []).append(k + t['bias'])
        return self.switch(t['slot'], cases, t['default'], n + 1, j, E, brk, cont)

    def switch(self, d, cases, default, s, j, E, brk, cont):
        targets = sorted(set(cases) | {default})
        inside = [t for t in targets if t != E and t != self.f.epi]
        last = targets[-1]
        if last not in self.pos or (last != E and not s <= self.pos[last] <= j):
            raise Unsupported('switch body')
        lk = j if last == E else self.pos[last]
        ends = set()
        for k in range(s, lk):
            x = self.B[k]
            if x.term[0] == 'jmp' and self.explicit[x.va]:
                X = x.term[1]
                if X >= last and (X == E or X not in (brk, cont, self.f.epi)) and (X == E or self.pos.get(X, 1 << 30) <= j):
                    ends.add(X)
        end = min(ends) if ends else (default if default == last else E)
        ek = j if end == E else self.pos[end]
        starts = [t for t in targets if t != end]
        if starts and self.pos[starts[0]] != s:
            raise Unsupported('switch starts with unreached code')
        out = []
        for m, t in enumerate(starts):
            a = self.pos[t]
            z = self.pos[starts[m + 1]] if m + 1 < len(starts) else ek
            nxt = starts[m + 1] if m + 1 < len(starts) else end
            labels = sorted(cases.get(t, []))
            if t == default:
                labels.append('default')
            out.append((labels, self.parse(a, z, nxt, end, cont)))
            if m + 1 == len(starts) and False:
                break
        extra = sorted(cases.get(end, []))
        if extra and end != default:
            out.append((extra, [('break',)]))
        e, size = self.f.selx[d]
        return [('switch', e, size, out)], ek
