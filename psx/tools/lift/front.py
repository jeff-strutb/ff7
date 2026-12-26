"""From decoded instructions to blocks of simple operations.

The assembler's macros become one operation each (division with its checks, unaligned words), load
delays vanish, and every delay slot is undone: the instruction goes back before its branch, into the
arm that needs it, or away when it is a copy of the one in front of the place jumped to.

Registers are 0 to 31, 32 is hi, 33 is lo. A word of the frame that only holds a value (a register the
compiler had to put away, or a parameter from the stack) is a register too: 's' or 'p' and its offset.
"""
import rom
import struct

HI, LO = 32, 33
BARRIER = ('call', 'callr', 'gte', 'odd')
SAVED = {16, 17, 18, 19, 20, 21, 22, 23, 30, 31}
CLOBBER = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31, HI, LO]
BR = {'beq': 'eq', 'bne': 'ne', 'blez': 'le', 'bgtz': 'gt', 'bltz': 'lt', 'bgez': 'ge', 'b': 'always'}
GTE = {'lwc2', 'swc2', 'cop2', 'mtc2', 'mfc2', 'ctc2', 'cfc2'}


class Op:
    """k: the instruction's index; o: what it does; d: the register it sets; a: those it reads; imm; x: more"""
    __slots__ = ('k', 'o', 'd', 'a', 'imm', 'x', 'slot')

    def __init__(self, k, o, d=None, a=(), imm=0, x=None):
        self.k, self.o, self.d, self.a, self.imm, self.x, self.slot = k, o, d, list(a), imm, x, False

    def __repr__(self):
        return '%d:%s %s<-%s %X %s' % (self.k, self.o, self.d, self.a, self.imm, self.x or '')


class Block:
    """n: its place in the code; ops; term: how it ends:
    ('fall', to) ('jmp', to) ('br', condition register, taken, not taken) ('ret',) ('switch', register, table, [to], default)"""

    def __init__(self, n):
        self.n, self.ops, self.term, self.preds = n, [], None, []

    def succ(self):
        t = self.term
        if t[0] in ('fall', 'jmp'):
            return [t[1]]
        if t[0] == 'br':
            return [t[2], t[3]]
        if t[0] == 'switch':
            return list(dict.fromkeys(list(t[3]) + [x for x in t[4:5] if x is not None]))
        return []


def translate(k, i):
    """one instruction -> its operations"""
    m = i.m
    if m == 'nop':
        return []
    if m == 'lui':
        return [Op(k, 'const', i.rt, (), i.uimm << 16)]
    if m in ('addiu', 'addi'):
        return [Op(k, 'const', i.rt, (), i.imm & 0xffffffff)] if i.rs == 0 else [Op(k, 'addi', i.rt, [i.rs], i.imm)]
    if m in ('ori', 'andi', 'xori'):
        return [Op(k, 'const', i.rt, (), i.uimm if m != 'andi' else 0)] if i.rs == 0 else [Op(k, m, i.rt, [i.rs], i.uimm)]
    if m in ('slti', 'sltiu'):
        return [Op(k, m, i.rt, [i.rs], i.imm)]
    if m in ('sll', 'srl', 'sra'):
        return [Op(k, m + 'i', i.rd, [i.rt], i.sa)]
    if m in ('sllv', 'srlv', 'srav'):
        return [Op(k, m[:3], i.rd, [i.rt, i.rs])]
    if m == 'move' or m in ('addu', 'or', 'subu', 'add') and i.rt == 0:
        return [Op(k, 'move', i.rd, [i.rs])]
    if m in ('addu', 'or', 'add') and i.rs == 0:
        return [Op(k, 'move', i.rd, [i.rt])]
    if m in ('addu', 'subu', 'and', 'or', 'xor', 'nor', 'slt', 'sltu', 'add', 'sub'):
        return [Op(k, {'addu': 'add', 'subu': 'sub'}.get(m, m), i.rd, [i.rs, i.rt])]
    if m in ('mult', 'multu'):
        return [Op(k, 'mul' if m == 'mult' else 'mulu', LO, [i.rs, i.rt]), Op(k, 'mulh' if m == 'mult' else 'mulhu', HI, [i.rs, i.rt])]
    if m in ('div', 'divu'):
        u = 'u' if m == 'divu' else ''
        return [Op(k, 'div' + u, LO, [i.rs, i.rt]), Op(k, 'rem' + u, HI, [i.rs, i.rt])]
    if m in ('mflo', 'mfhi'):
        return [Op(k, 'move', i.rd, [LO if m == 'mflo' else HI])]
    if m in ('mtlo', 'mthi'):
        return [Op(k, 'move', LO if m == 'mtlo' else HI, [i.rs])]
    if m in GTE:
        return [Op(k, 'gte', i.rt if m in ('mfc2', 'cfc2') else None, [i.rs] if m in ('lwc2', 'swc2') else [i.rt] if m in ('mtc2', 'ctc2') else [], i.imm, (m, i.rt if m in ('lwc2', 'swc2') else i.rd if m != 'cop2' else i.w & 0x1ffffff))]
    if i.kind == 'load':
        return [Op(k, 'load', i.rt, [i.rs], i.imm, m)]
    if i.kind == 'store':
        return [Op(k, 'store', None, [i.rs, i.rt], i.imm, m)]
    if m == 'jal':
        return [Op(k, 'call', None, (), 0, i.target)]
    if m == 'jalr':
        return [Op(k, 'callr', None, [i.rs])]
    d = i.rt if m == 'mfc0' else None
    return [Op(k, 'odd', d, [i.rt] if m == 'mtc0' else [], 0, repr(i))]


def pair(ops):
    """lwl and lwr of one word, swl and swr, become one operation"""
    out = []
    for o in ops:
        if o.x in ('lwr', 'swr', 'lwl', 'swl') and o.o in ('load', 'store'):
            left = o.x[-1] == 'l'
            mate = o.x[:2] + ('r' if left else 'l')
            for p in reversed(out[-6:]):
                same = p.d == o.d if o.o == 'load' else p.a == o.a
                if p.o == o.o and p.x == mate and p.a[0] == o.a[0] and same and (o.imm - p.imm) == (3 if left else -3):
                    p.x, p.imm = 'u' + o.x[:2], min(o.imm, p.imm)
                    break
                if p.d is not None and p.d == o.a[0]:
                    out.append(o)
                    break
            else:
                out.append(o)
            continue
        out.append(o)
    return out


def division(ins, k):
    """how many instructions the assembler's division takes from k on"""
    m = lambda n, *w: k + n < len(ins) and ins[k + n].m in w
    n = 1
    if m(1, 'bne') and m(2, 'nop') and m(3, 'break') and ins[k + 1].imm == 2:
        n = 4
        if ins[k].m == 'div' and m(4, 'addiu') and m(5, 'bne') and m(6, 'lui') and m(7, 'bne') and m(8, 'nop') and m(9, 'break'):
            n = 10
    return n


class Code:
    """a routine as blocks, in the order of the addresses"""

    def __init__(self, f, sig, ret=True):
        """sig(op) -> how many registers a call's arguments take, or None; ret: does the routine return a value?"""
        self.f, self.sig, self.ret = f, sig, ret
        self.odd = []
        self.frame = 0
        self.build()
        self.idioms()
        self.records()
        self.stack()
        self.prune()

    def build(self):
        f, ins = self.f, self.f.ins
        n = len(ins)
        idx = lambda t: (t - f.va) // 4 if f.va <= t < f.va + 4 * n else None
        gone, k = set(), 0
        while k < n:
            if ins[k].m in ('div', 'divu'):
                gone |= set(range(k + 1, k + division(ins, k)))
            k += 1
        table = {k: (a, [idx(x) for x in l]) for k, a, l in f.tables}
        ctl = [k for k in range(n) if k not in gone and (ins[k].kind in ('branch', 'jump', 'ret') or ins[k].kind == 'call')]
        slots = {k + 1 for k in ctl}
        lead, back = {0}, {}
        for k in ctl:
            i = ins[k]
            if i.kind == 'call':
                continue
            if k + 2 < n:
                lead.add(k + 2)
            if k in table:
                lead |= set(table[k][1])
            elif i.target is not None:
                t = idx(i.target)
                if t is None:
                    continue
                lead.add(t)
                if k + 1 < n and ins[k + 1].w and t >= 1 and t - 1 not in slots and t - 1 not in gone and ins[t - 1].w == ins[k + 1].w and t - 1 != k + 1:
                    back[k] = t - 1
                    lead.add(t - 1)
        lead = sorted(x for x in lead if x is not None and x < n)
        blocks, of = [], {}
        for a, b in zip(lead, lead[1:] + [n]):
            B = Block(a)
            of[a] = B
            blocks.append(B)
            B.end = b
        for q, B in enumerate(blocks):
            nxt = blocks[q + 1] if q + 1 < len(blocks) else None
            k, hold = B.n, None
            while k < B.end:
                if k in gone:
                    k += 1
                    continue
                i = ins[k]
                slot = translate(k + 1, ins[k + 1]) if k + 1 < n and i.kind in ('branch', 'jump', 'ret', 'call') else []
                for s in slot:
                    s.slot = True
                if i.kind == 'call':
                    if i.m == 'jalr' and any(s.d == i.rs for s in slot):
                        B.ops += [Op(k, 'move', 'fp%d' % k, [i.rs])]
                        i_ops = [Op(k, 'callr', None, ['fp%d' % k])]
                    else:
                        i_ops = translate(k, i)
                    B.ops += slot + i_ops
                    k += 2
                    continue
                if i.kind in ('branch', 'jump', 'ret'):
                    hold = (k, i, slot)
                    k += 2
                    continue
                B.ops += translate(k, i)
                k += 1
            if hold is None:
                B.term = ('fall', nxt) if nxt else ('ret',)
                if nxt is None:
                    self.odd.append('the code runs past its end')
                continue
            k, i, slot = hold
            if i.kind == 'ret':
                B.ops += slot
                B.term = ('ret',)
            elif i.m == 'jr':
                if k in table:
                    c = 'c%d' % k
                    B.ops += [Op(k, 'move', c, [i.rs])] + slot
                    B.term = ('switch', c, table[k][0], [of[x] for x in table[k][1]], None)
                else:
                    B.ops += slot + [Op(k, 'odd', None, [i.rs], 0, 'jr ' + i.args[0])]
                    B.term = ('ret',)
            elif i.kind == 'jump' or i.m == 'b':
                t = idx(i.target)
                if t is None:
                    B.ops += slot + [Op(k, 'call', None, (), 0, i.target)]
                    B.term = ('ret',)
                elif k in back:
                    B.term = ('jmp', of[back[k]])
                else:
                    B.ops += slot
                    B.term = ('jmp', of[t])
            else:
                t = idx(i.target)
                c = 'c%d' % k
                B.ops += [Op(k, 'cond', c, [i.rs, i.rt] if i.m in ('beq', 'bne') else [i.rs], 0, BR[i.m])]
                if t is None:
                    self.odd.append('a branch leaves the routine')
                    t = B.n
                B.term = ('br', c, of[t], nxt)
                B.slotops, B.back = slot, of[back[k]] if k in back else None
        self.blocks = blocks
        self.over = set()                                # (block, register): set by a branch's delay slot over what the branch tests
        self.edges = 0
        self.preds()
        live = self.liveness(self.ret)
        for B in blocks:                                 # copies of what stands in front of the place jumped to
            s = getattr(B, 'slotops', None)
            if s and B.back and len(s) == 1 and s[0].d is not None and s[0].o not in ('gte', 'odd') and s[0].d not in live[B.term[3]]:
                B.term, B.slotops = B.term[:2] + (B.back,) + B.term[3:], None
        self.preds()
        live = self.liveness(self.ret)
        for B in list(blocks):                           # the delay slots of branches
            s = getattr(B, 'slotops', None)
            if not s:
                continue
            _, c, t, e = B.term
            B.slotops = None
            d = s[0].d
            only = len(s) == 1 and d is not None and s[0].o not in ('gte', 'odd')
            if t.n <= B.n:                             # the last step of a loop stays in the loop
                B.ops += s
            elif only and any(self.onlyfor(B, r, s[0]) and (r == d or r not in live[t] | live[e]) for r in s[0].a):
                B.ops += s                               # it goes on with something made in front of the branch for it alone
            else:
                X = B
                if only and (d in live[t]) != (d in live[e]):
                    X = self.put(B, 3 if d in live[e] else 2, s)
                else:
                    B.ops += s
                if only and any(o.o == 'cond' and d in o.a for o in B.ops[-2:]):
                    self.over.add((X, d))
        for B in self.blocks:
            B.ops = pair(B.ops)
        self.preds()
        if any(o.k == 0 for B in blocks[1:] for o in B.ops) or blocks[0].preds:       # the first block must have no way back to it
            E = Block(-1)
            E.term, E.end = ('fall', blocks[0]), 0
            blocks.insert(0, E)
            self.preds()

    def onlyfor(self, B, r, s):
        """is register r set in block B and read by nothing else there afterwards?"""
        for o in reversed(B.ops):
            if o.d == r:
                return True
            if r in o.a:
                return False
            if o.o in ('call', 'callr'):
                return False
        return False

    def put(self, B, w, s):
        """give the operations of a slot to one side of a branch"""
        t = B.term[w]
        if len(t.preds) == 1 and t is not B:
            t.ops = s + t.ops
            return t
        E = Block(B.n + 0.5 if w == 3 else B.n + 0.25)
        E.ops, E.term, E.preds, E.end = s, ('fall' if w == 3 else 'jmp', t), [B], B.end
        E.side = w == 2                                  # stands on the branch, not in the row of blocks
        t.preds = [E if p is B else p for p in t.preds] if B.term[5 - w] is not t else t.preds + [E]
        B.term = B.term[:w] + (E,) + B.term[w + 1:]
        k = self.blocks.index(B)
        if E.side:
            self.blocks.append(E)
        else:
            self.blocks.insert(k + 1, E)
        return E

    def preds(self):
        seen, work = set(), [self.blocks[0]]
        while work:
            B = work.pop()
            if B in seen:
                continue
            seen.add(B)
            work += B.succ()
        self.lost = [B for B in self.blocks if B not in seen]
        for B in self.blocks:
            B.preds = []
        for B in self.blocks:
            for s in dict.fromkeys(B.succ()):
                s.preds.append(B)

    def uses(self, o):
        if o.o in ('call', 'callr'):
            n = self.sig(o)
            return o.a + [4 + q for q in range(4 if n is None else min(n, 4))]
        return o.a

    def liveness(self, ret):
        """-> block -> the registers alive where it begins"""
        use, de = {}, {}
        for B in self.blocks:
            u, d = set(), set()
            for o in B.ops + (getattr(B, 'slotops', None) or []):
                u |= {x for x in self.uses(o) if x not in d}
                if o.d is not None:
                    d.add(o.d)
                if o.o in ('call', 'callr'):
                    d |= set(CLOBBER)
            t = B.term
            if t[0] in ('br', 'switch') and t[1] not in d:
                u.add(t[1])
            if t[0] == 'ret' and ret and 2 not in d:
                u |= {2}
            use[B], de[B] = u, d
        live = {B: set(use[B]) for B in self.blocks}
        go = True
        while go:
            go = False
            for B in reversed(self.blocks):
                n = set().union(*[live[s] for s in B.succ()]) if B.succ() else set()
                n = use[B] | (n - de[B])
                if n - live[B]:
                    live[B] |= n
                    go = True
        return live

    def merge(self, B, T):
        B.ops += T.ops
        B.term = T.term
        self.blocks.remove(T)

    def idioms(self):
        """x / 2^n rounds through a branch, and so does abs: both become plain operations"""
        go = True
        while go:
            go = False
            for B in self.blocks:
                t = B.term
                if t[0] != 'br':
                    continue
                F, T, E = t[3], t[2], None
                if getattr(T, 'side', False) and T.preds == [B] and len(T.ops) == 1 and T.ops[0].o == 'move' and T.term[0] == 'jmp' and T.term[1] is not T:
                    E, T = T, T.term[1]                  # the copy stands in the delay slot, on the way of the branch alone
                if len(F.ops) != 1 or F.preds != [B] or F.term[0] not in ('fall', 'jmp') or F.term[1] is not T or F is T:
                    continue
                c = next((o for o in reversed(B.ops) if o.d == t[1]), None)
                o = F.ops[0]
                if c is None or c.x != 'ge':
                    continue
                X, at = c.a[0], B.ops.index(c)
                if any(p.d == X and p.d != o.d for p in B.ops[at:]):
                    continue
                mv = X == o.d and not any(p.d == X for p in B.ops[at:])
                if E is not None:
                    mv = E.ops[0].d == o.d and E.ops[0].a[0] == X
                    if not mv:
                        continue
                for q in range(len(B.ops) - 1, -1, -1):  # x was copied from this register, and neither has changed since
                    p = B.ops[q]
                    if p.d in (X, o.d) or p.o in ('call', 'callr'):
                        mv = mv or p.o == 'move' and p.d == X and p.a[0] == o.d
                        break
                if not mv:
                    for q in range(len(B.ops) - 1, -1, -1):
                        p = B.ops[q]
                        if p.d == o.d:
                            mv = p.o == 'move' and p.a[0] == X and not any(z.d == X for z in B.ops[q:])
                            break
                        if p.o in ('call', 'callr'):
                            break
                if not mv:
                    continue
                new = None
                if o.o == 'addi' and o.a[0] in (X, o.d) and o.imm > 0 and o.imm & o.imm + 1 == 0:
                    new = Op(o.k, 'round', o.d, [o.a[0]], o.imm)
                elif o.o == 'sub' and 0 not in (o.a[1],) and o.a[0] == 0 and o.a[1] in (X, o.d):
                    new = Op(o.k, 'abs', o.d, [o.a[1]])
                if new is None:
                    continue
                B.ops.remove(c)
                B.ops.append(new)
                B.term = ('fall', T)
                self.blocks.remove(F)
                if E is not None:
                    self.blocks.remove(E)
                self.preds()
                if T.preds == [B] and T is not B:
                    self.merge(B, T)
                    self.preds()
                go = True
                break

    def records(self):
        """a record's copy goes through registers four words at a time, and in a loop when it is long: one operation"""
        go = True
        while go:                                        # the loops first
            go = False
            for B in self.blocks:
                t = B.term
                if t[0] != 'br' or t[2] is not B or len(B.ops) != 11 or len(B.preds) != 2:
                    continue
                g = self.group(B, 0)
                P, F = next(p for p in B.preds if p is not B), t[3]
                if g is None or g[4] != 16 or g[1] or g[3] or P.term[0] not in ('fall', 'jmp') or F is B:
                    continue
                D, _, S, _, _, _ = g
                c = next((o for o in B.ops if o.d == t[1]), None)
                step = {o.d: o.imm for o in B.ops if o.o == 'addi' and o.a == [o.d]}
                if step != {S: 16, D: 16} or c is None or c.x != 'ne' or S not in c.a:
                    continue
                E = c.a[1 - c.a.index(S)]
                a, b = self.root(P, S), self.root(P, E)
                n = b[1] - a[1] if a[0] == b[0] else 0
                if n <= 0 or n % 16:
                    continue
                k = B.ops[0].k
                P.ops += [Op(k, 'copy', None, [D, S], 0, (0, n)), Op(k, 'addi', S, [S], n), Op(k, 'addi', D, [D], n)]
                P.term = ('fall', F)
                self.blocks.remove(B)
                self.preds()
                g = self.group(F, 0, 1)                  # the words left over, and the pointers are not needed any more
                if F.preds == [P]:
                    self.merge(P, F)
                    self.preds()
                    if g and g[0] == D and g[2] == S and g[1] == g[3] == 0:
                        q = len(P.ops) - len(F.ops)
                        P.ops = P.ops[:q] + [o for o in P.ops[q:] if id(o) not in g[5]]
                        P.ops[q - 3].x = (0, n + g[4])
                go = True
                break
        for B in self.blocks:
            k = 0
            while k < len(B.ops):
                g = self.group(B, k) if B.ops[k].o == 'load' else None
                if g is None:
                    k += 1
                    continue
                D, d, S, s, n, gone = g
                while n % 16 == 0:                       # four words more
                    j = next((j for j in range(k, len(B.ops)) if id(B.ops[j]) not in gone and B.ops[j].o == 'load'), None)
                    h = self.group(B, j, 1) if j is not None else None
                    if h is None or h[:4] != (D, d + n, S, s + n) or any(o.d in (D, S) or o.o in BARRIER for o in B.ops[k:j] if id(o) not in gone):
                        break
                    n, gone = n + h[4], gone | h[5]
                last = max(j for j, o in enumerate(B.ops) if id(o) in gone)
                o = Op(B.ops[k].k, 'copy', None, [D, S], d, (s, n))
                B.ops = B.ops[:k] + [x for x in B.ops[k:last + 1] if id(x) not in gone] + [o] + B.ops[last + 1:]
                k += 1

    def group(self, B, k, least=2):
        """loads of words in a row from k on, then their stores in a row -> (to, offset, from, offset, bytes, the operations)"""
        ops, ls, ss = B.ops, [], []
        while k < len(ops) and ops[k].o != 'load' and ops[k].o not in BARRIER:
            k += 1
        for j in range(k, len(ops)):
            o = ops[j]
            if o.o == 'load' and not ss:
                if o.x != 'lw' or len(ls) == 4 or o.a[0] in (1, 29) and o.a[0] == 1 or ls and (o.a != ls[0].a or o.imm != ls[-1].imm + 4 or o.d in [l.d for l in ls]) or o.d == o.a[0]:
                    return None
                ls.append(o)
            elif o.o == 'store' and ls:
                if o.x != 'sw' or o.a[0] == 1 or o.a[1] != ls[len(ss)].d or ss and (o.a[0] != ss[0].a[0] or o.imm != ss[-1].imm + 4) or o.a[0] in [l.d for l in ls]:
                    return None
                ss.append(o)
                if len(ss) == len(ls):
                    break
            elif o.o in BARRIER or o.o in ('load', 'store', 'copy') or o.d is not None and ls and (o.d in [l.d for l in ls] or o.d == ls[0].a[0] or ss and o.d == ss[0].a[0]) or ls and any(l.d in o.a for l in ls):
                return None
        if len(ls) < least or len(ss) != len(ls):
            return None
        S, D = ls[0].a[0], ss[0].a[0]
        between = ops[ops.index(ls[0]):ops.index(ss[-1])]
        if any(o.d in (S, D) for o in between):
            return None
        regs = {l.d for l in ls}
        for o in ops[ops.index(ss[-1]) + 1:]:            # the registers between must be of no use later
            if regs & set(self.uses(o)):
                return None
            regs -= {o.d} | (set(CLOBBER) if o.o in ('call', 'callr') else set())
        if B.term[0] in ('br', 'switch') and B.term[1] in regs or B.term[0] == 'ret' and self.ret and 2 in regs:
            return None
        if regs:
            live = self.liveness(self.ret)
            if any(regs & live[s] for s in B.succ()):
                return None
        return D, ss[0].imm, S, ls[0].imm, 4 * len(ls), {id(o) for o in ls + ss}

    def root(self, B, r):
        """where a register's value at the end of a block comes from, and how much was added to it since"""
        n = 0
        for j in range(len(B.ops) - 1, -1, -1):
            o = B.ops[j]
            if o.d == r or o.o in ('call', 'callr') and r in CLOBBER:
                if o.o == 'addi':
                    r, n = o.a[0], n + o.imm
                elif o.o == 'move':
                    r = o.a[0]
                elif o.o == 'const':
                    return 'const', n + o.imm
                else:
                    return (j, id(o)), n
        return r, n

    def stack(self):
        """the frame: what is saved, what is a parameter, what only holds a value"""
        b0 = next((B for B in self.blocks if B.ops), self.blocks[0])
        self.saves, self.taken, self.words = set(), set(), {}
        self.weird, self.narrow, self.top = False, {}, 0
        F = 0
        for o in b0.ops:
            if o.o == 'addi' and o.d == 29 and o.a == [29] and o.imm < 0:
                F = -o.imm
                for p in b0.ops[:b0.ops.index(o)]:       # stored before the frame was made
                    if p.o in ('load', 'store') and p.a[0] == 29:
                        p.imm += F
                b0.ops.remove(o)
                break
            if o.d == 29:
                break
        self.frame = F
        for B in self.blocks:
            for o in list(B.ops):
                if o.d == 29:
                    if o.o == 'addi' and o.a == [29] and o.imm == F and B.term[0] == 'ret':
                        B.ops.remove(o)
                    else:
                        self.weird = True
                elif o.o == 'copy':
                    self.taken |= {n for r, n in zip(o.a, (o.imm, o.x[0])) if r == 29}
                elif o.o == 'addi' and o.a == [29]:
                    self.taken.add(o.imm)
                elif 29 in o.a and not (o.o in ('load', 'store', 'gte') and o.a[0] == 29 and o.a[1:] != [29]):
                    self.taken.add(0)
                    self.weird |= o.o != 'move' and not (o.o == 'add' and 0 not in o.a)      # an array's index is added to it
        if self.weird:
            self.odd.append('the stack pointer is moved in an unusual way')
            return
        seen, saves = set(), {}
        for o in b0.ops:
            if o.o == 'store' and o.a[0] == 29 and o.a[1] in SAVED and o.a[1] not in seen and o.x == 'sw' and o.imm < F:
                saves.setdefault(o.imm, o)
            if o.d is not None:
                seen.add(o.d)
        loads = {}
        for B in self.blocks:
            for o in B.ops:
                if o.o == 'load' and o.a == [29]:
                    loads.setdefault(o.imm, set()).add(o.d)
        for n, o in saves.items():
            if o.a[1] == 31 or loads.get(n) == {o.a[1]}:
                b0.ops.remove(o)
                self.saves.add(n)
                for B in self.blocks:
                    B.ops = [p for p in B.ops if not (p.o == 'load' and p.a == [29] and p.imm == n)]
        top = min(self.saves) if self.saves else F
        self.top = top
        acc = {}
        for B in self.blocks:
            for o in B.ops:
                if o.o in ('load', 'store') and o.a[0] == 29:
                    acc.setdefault(o.imm, []).append(o)
                if o.o == 'gte' and o.a == [29]:
                    self.taken.add(o.imm)
        W = {'lw': 4, 'sw': 4, 'lh': 2, 'lhu': 2, 'sh': 2, 'lb': 1, 'lbu': 1, 'sb': 1}
        lowest = min([t for t in self.taken if t >= 0], default=1 << 30)
        for n, l in acc.items():
            ws = {W.get(o.x, 0) for o in l}
            if len(ws) != 1 or 0 in ws:
                continue
            w = ws.pop()
            if any(n < m < n + w or m < n < m + max(W.get(o.x, 4) for o in q) for m, q in acc.items() if m != n):
                continue
            if n >= F:
                name, ok = 'p%d' % (n - F), not any(n >= t >= F for t in self.taken)
                if w < 4:
                    self.narrow[name] = l[0].x
            else:
                name = 's%d' % n
                st = any(o.o == 'store' for o in l)
                ok = n < lowest and st and any(o.o == 'load' for o in l)
                if w < 4 and ok:
                    ok = len({o.x for o in l if o.o == 'load'}) == 1
                    self.narrow[name] = next(o.x for o in l if o.o == 'load')
            if not ok:
                self.narrow.pop(name, None)
                continue
            for o in l:
                if o.o == 'load':
                    o.o, o.a, o.x, o.imm = 'move', [name], 'slot', 0
                else:
                    o.o, o.d, o.a, o.x, o.imm = 'move', name, [o.a[1]], 'slot', 0
                    if name in self.narrow:
                        z = {'lh': 'sext16', 'lhu': 'zext16', 'lb': 'sext8', 'lbu': 'zext8'}[self.narrow[name]]
                        o.o = z

    def outgoing(self, B, last, j):
        """how many words the calls' own place, sp+16 on, is given between two calls: stores that nothing reads"""
        k = 0
        if self.weird:
            return 0
        while k < 12:
            off = 16 + 4 * k
            if not any(o.o == 'store' and o.a[0] == 29 and o.imm == off and o.x == 'sw' for o in B.ops[last + 1:j]):
                break
            if any(16 <= t <= off for t in self.taken) or any(o.o in ('load', 'store', 'gte') and o.a[:1] == [29] and off <= o.imm < off + 4 and (o.o, o.x) != ('store', 'sw') for X in self.blocks for o in X.ops):
                break
            k += 1
        return k

    def prune(self):
        """throw away operations whose result nobody uses, before any argument is guessed from them"""
        self.preds()
        for B in self.lost:
            if B in self.blocks:
                self.blocks.remove(B)
        self.preds()

    def returns(self):
        """an early return jumps to the routine's end: give each such jump the end itself"""
        for R in [B for B in self.blocks if B.term[0] == 'ret' and len(B.ops) <= 1 and all(o.o in ('move', 'const') for o in B.ops)]:
            for P in list(R.preds):
                if P.term == ('jmp', R):
                    P.ops += R.ops
                    P.term = ('ret',)
                elif P.term[0] == 'br' and P.term[2] is R and P.term[3] is not R:
                    E = Block(P.n + 0.25)
                    E.ops, E.term, E.end, E.side = list(R.ops), ('ret',), P.end, True
                    P.term = P.term[:2] + (E,) + P.term[3:]
                    self.blocks.append(E)
        self.prune()

    def join(self):
        """blocks that only follow each other are one"""
        k = 0
        while k + 1 < len(self.blocks):
            B, T = self.blocks[k], self.blocks[k + 1]
            if B.term[0] in ('fall', 'jmp') and B.term[1] is T and T.preds == [B] and not getattr(T, 'side', False) and not getattr(B, 'side', False):
                self.merge(B, T)
                self.preds()
            else:
                k += 1
