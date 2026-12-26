#!/usr/bin/env python3
"""Does a source file, or a draft, do what the original does? Runs both on made-up registers and memory.

    python3 psx/tools/lift/same.py --file FILE.c...          written files, compiled as they stand
    python3 psx/tools/lift/same.py [--seeds N] SEGMENT...    the drafts of whole programs

The original's words and the compiled ones run in a small simulator from the same state. Calls are not
entered: each gives a made-up result. The calls with their arguments, everything stored outside the frame,
and the result must agree. What the original never set (an unset register, an unwritten place in the frame)
is followed through and not compared. Agreement is evidence, not proof: the share of the routine's
instructions that ran stands beside it. --file keeps each result in build/psx/same.csv.

The GTE is not worked out: a command mixes all its registers into made-up results. C that uses it in another
way than a routine written by hand therefore differs without being wrong. docs/LIFTER.md has the other cases.
"""
import collections
import csv
import multiprocessing
import os
import struct
import sys

sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
import build_options  # noqa: E402
import codemap  # noqa: E402
import facts  # noqa: E402
import grade  # noqa: E402
import mips  # noqa: E402
import rom  # noqa: E402

M = 0xffffffff
TOP = 0x801FF000
LIMIT = 6000
FAR = 0x88000000                                         # where made-up pointers point: nothing else lies there
OWN = 0x90000000                                         # where a compiled file's own literals and helpers lie
RESULT = os.path.join(rom.BUILD, 'same.csv')


def mix(*a):
    h = 0x9E3779B9
    for x in a:
        h = (h ^ x & M) * 0x01000193 & M
        h ^= h >> 15
    return h


sg = lambda x: x - (1 << 32) if x >> 31 else x


JUNK = 0x0BAD0BAD                                        # what a call leaves in the registers it may spoil


class Own:
    """a compiled file, put in its place: the tagged routines at their addresses, the rest at OWN"""

    def __init__(self, obj, seg, where):
        self.g = grade.Grader(obj, seg, where)
        self.o, self.base, self.data, at = obj, {}, {}, OWN
        self.text = self.g.text
        self.at = {}                                     # function -> address
        for n, (s, e) in self.g.fn.items():
            a = where.get(n)
            if a is None:
                a = self.g.t.resolve(seg, n)
            if a is None:
                a, at = at, at + e - s + 16
            self.at[n] = a
        for k, s in enumerate(obj.secs):
            if s['name'].startswith(('.rodata', '.rdata', '.data', '.sdata', '.bss', '.sbss')) and s['size']:
                at = at + 15 & ~15
                self.base[k] = at
                blob = bytearray(obj.section(k)) if 'bss' not in s['name'] else bytearray(s['size'])
                for o, t, y in obj.rels.get(k, []):
                    if t == 2:
                        v = self.symbol(obj.syms[y], struct.unpack_from('<I', blob, o)[0])
                        struct.pack_into('<I', blob, o, (v or 0) & M)
                self.data[at] = bytes(blob)
                at += len(blob) + 16
        self.notes = []

    def symbol(self, q, add):
        """a symbol and an offset -> an address"""
        if q['sec'] in (0, 0xfff2):
            v = self.g.address(q['name'])
            return None if v is None else v + add & M
        off = add + (q['value'] if q['type'] != 3 else 0)
        if q['sec'] == self.g.ti:
            for n, (s, e) in self.g.fn.items():
                if s <= off < e:
                    return self.at[n] + off - s
            return None
        return self.base.get(q['sec'], 0) + off & M if q['sec'] in self.base else None

    def byte(self, a):
        for b, d in self.data.items():
            if b <= a < b + len(d):
                return d[a - b]
        return None

    def literal(self, a, rd):
        """do the bytes from a, one of ours, read as the original's there? rd gives the original's bytes"""
        b = next((b for b, d in self.data.items() if b <= a < b + len(d)), None)
        if b is None:
            return False
        d = self.data[b][a - b:]
        n = d.find(b'\0') + 1 or len(d)
        n = n if n > 1 else 4
        return all(rd(k) == x for k, x in enumerate(d[:n]))

    def words(self, name):
        """a function's words with every address filled in"""
        s, e = self.g.fn[name]
        ws = list(struct.unpack_from('<%dI' % ((e - s) // 4), self.text, s))
        his = {}
        for o, t, y in self.g.rel:
            if not s <= o < e:
                continue
            i, q = (o - s) // 4, self.o.syms[y]
            v = None
            if t == 5:
                his.setdefault(y, []).append(i)
                continue
            if t == 6:
                hs = [h for h in his.get(y, []) if h < i]
                hh = [h for h in hs if ws[h] >> 16 & 31 == ws[i] >> 21 & 31] or hs
                if not hh:
                    self.notes.append('an address that was not understood')
                    continue
                h = hh[-1]
                add = self.keep(name, h, ws)
                v = self.symbol(q, (add << 16) + rom.s16(self.keep(name, i, ws)) & M)
                if v is not None:
                    ws[i] = ws[i] & 0xffff0000 | v & 0xffff
                    ws[h] = ws[h] & 0xffff0000 | v + 0x8000 >> 16 & 0xffff
            elif t == 7:
                v = self.symbol(q, rom.s16(ws[i] & 0xffff) & M)
                if v is not None:
                    ws[i] = ws[i] & 0xffff0000 | v - grade.GP & 0xffff
            elif t == 4:
                v = self.symbol(q, (ws[i] & 0x3ffffff) << 2)
                if v is not None:
                    ws[i] = ws[i] & 0xfc000000 | v >> 2 & 0x3ffffff
            if v is None:
                self.notes.append('no address for ' + (q['name'] or 'a place in the file'))
        return ws

    def keep(self, name, i, ws):
        """the 16 bits a word had before it was filled in"""
        return struct.unpack_from('<I', self.text, self.g.fn[name][0] + 4 * i)[0] & 0xffff


class Run:
    def __init__(self, va, seg, seed, nargs, code, pool, own=None, limit=LIMIT):
        self.va, self.seg, self.seed, self.nargs, self.code, self.pool, self.own = va, seg, seed, nargs, code, pool, own
        self.mem, self.log, self.cop = {}, [], {}
        self.limit = limit
        self.odd = False                                 # a state the game is never in: an address that is not aligned,
                                                         # a store over the system or past the end of the frame
        self.loose = {}                                  # bytes of the frame a call gave: address -> where its object starts
        self.ran = set()
        self.r = [self.made(mix(seed, 77, k)) for k in range(34)]
        self.r[0], self.r[29], self.r[28] = 0, TOP, grade.GP
        self.u = [k not in (0, 4, 5, 6, 7, 28, 29, 31) for k in range(34)]       # registers never set
        self.of = [k == 29 for k in range(34)]           # registers with an address made from the frame's
        self.bad = set()                                 # bytes stored from such a register
        for k in range(8):                               # parameters from the stack
            self.put(TOP + 16 + 4 * k, 4, self.made(mix(seed, 99, k)))
        for k in range(16):
            self.mem.setdefault(TOP + k, 0)
        self.end = 'limit'
        self.lost = ''                                   # why the original's own way can not be compared
        w = rom.BY[seg]
        fs = codemap.of(seg)
        self.fixed = w.va, fs[0].va if fs else w.va      # literals and jump tables

    def made(self, h):
        """a made-up word: a small number, a pointer, a number the routine itself speaks of, or anything"""
        k, p = h >> 28, self.pool
        if k < 4:
            return h & 7
        if k < 6:
            return -(h & 15) & M
        if k < 10:
            return FAR + (h & 0xFFFFC)
        if k < 12:
            return p[h % len(p)] & M
        if k == 12:
            return p[h % len(p)] & 0xffff | p[(h >> 8) % len(p)] << 16 & M
        if k < 15:
            return sum((p[(h >> 6 * q) % len(p)] & 255) << 8 * q for q in range(4))
        return h

    def stack(self, a):
        return TOP - 0x8000 <= a < TOP + 0x100

    def byte(self, b):
        x = self.mem.get(b)
        if x is not None:
            return x
        if self.stack(b):
            return 0
        if b >= OWN and self.own:
            x = self.own.byte(b)
            if x is not None:
                return x
        w = rom.where(self.seg, b & ~3)
        if w and (self.seed & 1 or self.fixed[0] <= b < self.fixed[1]):
            return rom.BY[w].data[b - rom.BY[w].va]
        return self.made(mix(self.seed, b & ~3)) >> 8 * (b & 3) & 255

    def get(self, a, n):
        return sum(self.byte(a + k & M) << 8 * k for k in range(n))

    def unset(self, a, n):
        """was some byte there never set?"""
        return any((a + k & M) in self.bad or self.stack(a + k & M) and (a + k & M) not in self.mem for k in range(n))

    def put(self, a, n, v, u=False):
        for k in range(n):
            self.mem[a + k & M] = v >> 8 * k & 255
            (self.bad.add if u else self.bad.discard)(a + k & M)
            self.loose.pop(a + k & M, None)

    def norm(self, v):
        return 'frame' if self.stack(v) else v

    def step(self, i):
        r, m, u = self.r, i.m, self.u
        a, b = r[i.rs], r[i.rt]
        ua, ub = u[i.rs], u[i.rt]
        d, v, z = None, 0, False
        if m == 'nop':
            return
        if m == 'lui':
            d, v = i.rt, i.uimm << 16
        elif m in ('addiu', 'addi'):
            d, v, z = i.rt, a + i.imm, ua
        elif m in ('andi', 'ori', 'xori'):
            d, v, z = i.rt, {'andi': a & i.uimm, 'ori': a | i.uimm, 'xori': a ^ i.uimm}[m], ua
        elif m == 'slti':
            d, v, z = i.rt, sg(a) < i.imm, ua
        elif m == 'sltiu':
            d, v, z = i.rt, a < (i.imm & M), ua
        elif m in ('sll', 'srl', 'sra'):
            d, v, z = i.rd, {'sll': b << i.sa, 'srl': b >> i.sa, 'sra': sg(b) >> i.sa}[m], ub
        elif m in ('sllv', 'srlv', 'srav'):
            s = a & 31
            d, v, z = i.rd, {'sllv': b << s, 'srlv': b >> s, 'srav': sg(b) >> s}[m], ua or ub
        elif m == 'move':
            d, v, z = i.rd, a, ua
        elif m in ('addu', 'add', 'subu', 'sub', 'and', 'or', 'xor', 'nor', 'slt', 'sltu'):
            d, z = i.rd, ua or ub
            v = a + b if m[:3] == 'add' else a - b if m[:3] == 'sub' else a & b if m == 'and' else a | b if m == 'or' else a ^ b if m == 'xor' else ~(a | b) if m == 'nor' else sg(a) < sg(b) if m == 'slt' else a < b
        elif m in ('mult', 'multu'):
            p = sg(a) * sg(b) if m == 'mult' else a * b
            r[33], r[32] = p & M, p >> 32 & M
            u[33] = u[32] = ua or ub
        elif m in ('div', 'divu'):
            x, y = (sg(a), sg(b)) if m == 'div' else (a, b)
            q = 0 if y == 0 else abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
            r[33], r[32] = q & M, x - q * y & M
            u[33] = u[32] = ua or ub
        elif m in ('mflo', 'mfhi'):
            d, v, z = i.rd, r[33 if m == 'mflo' else 32], u[33 if m == 'mflo' else 32]
        elif m in ('mtlo', 'mthi'):
            r[33 if m == 'mtlo' else 32] = a
            u[33 if m == 'mtlo' else 32] = ua
        elif m in ('lw', 'lh', 'lhu', 'lb', 'lbu'):
            self.base(ua)
            n = mips.WIDTH[m]
            x = a + i.imm & M
            self.odd |= x % n > 0
            v, z = self.get(x, n), self.unset(x, n)
            if m in ('lh', 'lb') and v >> 8 * n - 1:
                v -= 1 << 8 * n
            d = i.rt
        elif m in ('sw', 'sh', 'sb'):
            self.base(ua)
            n = mips.WIDTH[m]
            self.odd |= (a + i.imm) % n > 0 or (a + i.imm & M) < 0x10000 or self.of[i.rs] and not self.stack(a + i.imm & M)
            self.put(a + i.imm & M, n, b, ub)
        elif m in ('lwl', 'lwr', 'swl', 'swr'):
            self.base(ua)
            x = a + i.imm & M
            k, base = x & 3, x & ~3
            if m == 'lwl':
                d, v, z = i.rt, self.get(base, k + 1) << 8 * (3 - k) | b & (1 << 8 * (3 - k)) - 1, self.unset(base, k + 1)
            elif m == 'lwr':
                d, v, z = i.rt, self.get(x, 4 - k) | (b >> 8 * (4 - k) << 8 * (4 - k) if k else 0), self.unset(x, 4 - k) or k and ub
            elif m == 'swl':
                self.put(base, k + 1, b >> 8 * (3 - k), ub)
            else:
                self.put(x, 4 - k, b, ub)
        elif m == 'lwc2':
            self.odd |= (a + i.imm) % 4 > 0
            self.cop[i.rt] = self.get(a + i.imm & M & ~3, 4)
        elif m == 'swc2':
            self.odd |= (a + i.imm) % 4 > 0
            self.put(a + i.imm & M & ~3, 4, self.cop.get(i.rt, 0))
        elif m in ('mtc2', 'ctc2'):
            self.cop[i.rd + (32 if m == 'ctc2' else 0)] = b
        elif m in ('mfc2', 'cfc2'):
            d, v = i.rt, self.cop.get(i.rd + (32 if m == 'cfc2' else 0), 0)
        elif m == 'cop2':
            h = mix(i.w, *[x for k in sorted(self.cop) for x in (k, self.cop[k])])
            for k in range(32):
                self.cop[k] = mix(h, k)
        elif m == 'break':
            pass
        else:
            raise ValueError(m)
        if d:
            r[d], u[d] = v & M, bool(z)
            self.of[d] = m in ('addu', 'addiu', 'move') and (self.of[i.rs] or m == 'addu' and self.of[i.rt])

    def base(self, u):
        if u:
            self.lost = self.lost or 'reads through a register that was never set'

    def call(self, t, known):
        """-> the call as a tuple; what the original never set is None in it"""
        r, u = self.r, self.u
        k, j = self.nargs(t) if known else (0, 0)
        out = [t if not self.stack(t) else 'frame']
        for q in range(k):
            out.append(None if u[4 + q] else self.norm(r[4 + q]))
        for q in range(j):
            a = r[29] + 16 + 4 * q
            out.append(None if self.unset(a, 4) else self.norm(self.get(a, 4)))
        shown = []
        for q in range(k if known else 4):               # an object of the frame: its first word goes in, the rest comes out
            p = r[4 + q]
            if u[4 + q] or not self.stack(p) or p < r[29]:
                continue
            if known and not p & 3 and not self.unset(p, 4) and all(self.loose.get(p + x, p) == p for x in range(4)):
                shown.append((q, self.norm(self.get(p, 4))))
            ends = [x for x in self.loose.values() if x > p]
            for x in range(min(ends + [p + 0x200, TOP]) - p):
                if p + x not in self.mem or p + x in self.loose:
                    self.mem[p + x] = mix(self.seed, len(self.log), q, x >> 2) >> 8 * (x & 3) & 255
                    self.loose[p + x] = p
        return tuple(out), dict(shown)

    def go(self):
        r, pc, n = self.r, self.va, 0
        r[31] = 0xDEAD0000
        w = self.code
        while n < self.limit and not self.lost:
            n += 1
            i = w.get(pc)
            if i is None:
                self.end = 'out'
                return self
            self.ran.add(pc)
            if i.m == 'break' and i.args[0] != '0':
                self.end = 'break'
                return self
            if i.kind in ('branch', 'jump', 'ret', 'call'):
                a, b, t = r[i.rs], r[i.rt], None
                m = i.m
                if i.kind == 'branch':
                    if self.u[i.rs] or m in ('beq', 'bne') and self.u[i.rt]:
                        self.lost = 'tests a register that was never set'
                    x = sg(a)
                    if m == 'b' or m == 'beq' and a == b or m == 'bne' and a != b or m == 'blez' and x <= 0 or m == 'bgtz' and x > 0 or m == 'bltz' and x < 0 or m == 'bgez' and x >= 0:
                        t = i.target
                elif m == 'j':
                    t = i.target
                elif m == 'jr':
                    t = a
                else:
                    t = i.target if m == 'jal' else a
                s = w.get(pc + 4)
                if s is not None:
                    self.ran.add(pc + 4)
                    self.step(s)
                if i.kind == 'call':
                    if t >= OWN and t in w:              # a helper of the file, which is no routine of the game
                        r[31], pc = pc + 8, t
                        continue
                    self.log.append(self.call(t, m == 'jal'))
                    v = self.made(mix(self.seed, len(self.log), t))
                    for q in list(range(1, 16)) + [24, 25, 32, 33]:
                        r[q], self.u[q] = JUNK, True
                    r[2], self.u[2] = v, False
                    pc += 8
                    continue
                if i.kind == 'ret':
                    if r[31] != 0xDEAD0000 and r[31] in w:
                        pc = r[31]
                        continue
                    self.end = 'ret'
                    return self
                pc = pc + 8 if t is None else t
                continue
            self.step(i)
            pc += 4
        return self


def numbers(ins):
    """the numbers a routine speaks of, and their neighbours"""
    out = {0, 1, 255}
    for i in ins:
        if i.m in ('slti', 'sltiu') or i.m in ('addiu', 'ori') and i.rs == 0:
            v = i.imm if i.m != 'ori' else i.uimm
            out |= {v, v - 1, v + 1}
        elif i.m == 'andi':
            out |= {i.uimm, 0}
    return sorted(out)


def unlike_runs(x, y, own, result):
    """what differs first between the original's run x and ours y: (what, how), '' for nothing, None if x says nothing"""
    def equal(p, q):
        if p is None or p == q or p == JUNK:
            return True
        return isinstance(q, int) and q >= OWN and isinstance(p, int) and own is not None and own.literal(q, lambda k: x.byte(p + k & M))

    def unlike(p, q):
        (p, ps), (q, qs) = p, q
        return len(p) != len(q) or not all(equal(c, d) for c, d in zip(p, q)) or any(k in qs and not equal(ps[k], qs[k]) for k in ps)
    z = next(((p, q) for p, q in zip(x.log, y.log) if unlike(p, q)), None)
    if z:
        return 'calls', ', %s for %s' % (line(z[1]), line(z[0]))
    if x.end == 'limit':
        return None
    if x.end != y.end:
        return 'end', ': %s for %s' % (y.end, x.end)
    if x.end == 'break':
        return None
    if len(x.log) != len(y.log):
        return 'calls', ': %d for %d' % (len(y.log), len(x.log))
    p, q = x.mem, y.mem
    for k in sorted(set(p) | set(q)):
        if x.stack(k) or k >= OWN and k not in p or k in x.bad or p.get(k) == q.get(k):
            continue
        c, d = x.get(k & ~3, 4), y.get(k & ~3, 4)
        if x.norm(c) == y.norm(d) or equal(c, d):
            continue
        return 'memory', ': %08X is %s for %s' % (k, q.get(k, 'not stored'), p.get(k, 'not stored'))
    if result and not x.u[2] and not equal(x.norm(x.r[2]), y.norm(y.r[2])):
        return 'result', ': %X for %X' % (y.r[2], x.r[2])
    return ''


def compare(f, F, seeds, code, own=None, show=None):
    """-> (what differs first or '', states that ran to the end, share of the original that ran, why states were left out)"""
    def nargs(t):
        if t >= OWN:
            return 0, 0
        g = F.of(f.seg, t)
        return (g[0], g[1]) if g and g[3] else (0, 0)
    a = {i.pc if hasattr(i, 'pc') else f.va + 4 * k: mips.decode(i.w, f.va + 4 * k) for k, i in enumerate(f.ins)}
    pool = numbers(a.values())
    full, ran, why = 0, set(), collections.Counter()
    for s in range(1, seeds + 1):
        x = Run(f.va, f.seg, s, nargs, a, pool).go()
        if x.lost:
            why[x.lost] += 1
            continue
        y = Run(f.va, f.seg, s, nargs, code, pool, own, 6 * LIMIT).go()
        ran |= x.ran

        if show:
            show(s, x, y)
        e = unlike_runs(x, y, own, F.returns(f))
        if e is None or e and x.odd:
            continue
        if e:
            return e[0] + ', state %d' % s + e[1], full, ran, why
        full += 1
    return '', full, ran, why


def line(c):
    c, s = c
    x = ['%X' % v if isinstance(v, int) else 'unset' if v is None else v for v in c]
    return '%s(%s)%s' % (x[0], ', '.join(x[1:]), ' with ' + ', '.join('%X' % v if isinstance(v, int) else v for v in s.values()) if s else '')


def plain(path, tg):
    """the file compiled without the optimiser: what the C says, whatever the compiler assumes"""
    keep = grade.FLAGS
    grade.FLAGS = ['-O0' if x == '-O2' else x for x in keep]
    try:
        return grade.compile_c(path, tg)[0]
    finally:
        grade.FLAGS = keep


def check(path, F, seeds):
    """-> [(segment, address, name, result, detail)] for the routines of a file, compiled as it stands"""
    tg = grade.tags(path)
    rows, err = grade.run(path)
    out = []
    todo = []
    for r in rows:
        if r['status'] in ('DIFF', 'SIZE'):
            todo.append(r)
        elif r['address'] and r['status'] != 'UNTAGGED':
            out.append((r['segment'], r['address'], r['name'], 'exact' if r['status'] == 'EXACT' else 'not run', '' if r['status'] == 'EXACT' else (r['status'] + ' ' + r['note'])[:200]))
    if not todo:
        return out
    o, err = grade.compile_c(path, tg)
    seg = tg[0][0]
    where = {n: va for _, va, n in tg}

    def placed(o):
        own, helpers = Own(o, seg, where), {}
        for n, a in own.at.items():
            if a >= OWN:
                helpers.update({a + 4 * k: mips.decode(w, a + 4 * k) for k, w in enumerate(own.words(n))})
        return own, helpers

    def code_of(own, helpers, r):
        va, own.notes = int(r['address'], 16), []
        code = dict(helpers)
        code.update({va + 4 * k: mips.decode(w, va + 4 * k) for k, w in enumerate(own.words(r['name']))})
        return code
    own, helpers = placed(o)
    second = None
    for r in todo:
        va = int(r['address'], 16)
        f = codemap.get(seg, va)
        code = code_of(own, helpers, r)
        if own.notes:
            out.append((seg, r['address'], r['name'], 'not run', '; '.join(dict.fromkeys(own.notes))))
            continue
        try:
            e, full, ran, why = compare(f, F, seeds, code, own)
            if e:                                        # is it the C, or a step the optimiser may take?
                second = second or placed(plain(path, tg))
                c2 = code_of(*second, r)
                e2, full2, ran2, _ = compare(f, F, seeds, c2, second[0])
                if not e2:
                    out.append((seg, r['address'], r['name'], 'agrees', 'as written; the optimised code reorders accesses that overlap (%s)' % e))
                    continue
        except ValueError as x:
            out.append((seg, r['address'], r['name'], 'not run', 'an instruction the simulator lacks: %s' % x))
            continue
        share = 100 * len(ran) // max(len(f.ins), 1)
        if e:
            out.append((seg, r['address'], r['name'], 'differs', e))
        elif not ran:
            out.append((seg, r['address'], r['name'], 'not run', '; '.join(why)))
        else:
            out.append((seg, r['address'], r['name'], 'agrees', '%d%% of the code ran, %d states to the end' % (share, full)))
    return out


def one(x):
    path, seeds = x
    return path, check(path, facts.Facts(), seeds)


def job(x):
    """the drafts of a program"""
    import lift
    seg, seeds = x
    F = facts.Facts()
    file, bad = lift.program(seg, F)
    by, out = {}, []
    for r in file.routines:
        by.setdefault(tuple(build_options.options(seg, r.f.va)), []).append(r.f)
    d = os.path.join(rom.BUILD, 'scratch', 'lift', 'same')
    os.makedirs(d, exist_ok=True)
    for k, fs in by.items():
        p = os.path.join(d, '%s_%s.c' % (seg, '_'.join(k)))
        t = file.text({f.va for f in fs})
        open(p, 'w').write(t)
        text = {x[:8]: x for x in t.split('@routine %s ' % seg)[1:]}
        for r in check(p, F, seeds):
            out.append(r[:3] + ('marked', '') if 'LIFT:' in text[r[1]] and r[3] != 'exact' else r)
    return out


def save(rows, paths):
    """rows of (segment, address, file, result) in build/psx/same.csv; the files given are replaced"""
    mine, keep = set(paths), []
    if os.path.exists(RESULT):
        keep = [r for r in csv.DictReader(open(RESULT, newline='')) if r['file'] not in mine]
    tmp = RESULT + '.%d' % os.getpid()
    with open(tmp, 'w', newline='') as fh:
        w = csv.DictWriter(fh, ['segment', 'address', 'file', 'result'], lineterminator='\n')
        w.writeheader()
        w.writerows(sorted(keep + rows, key=lambda r: (r['segment'], r['address'], r['file'])))
    os.replace(tmp, RESULT)


def main():
    a, seeds = sys.argv[1:], None
    if '--seeds' in a:
        k = a.index('--seeds')
        seeds = int(a[k + 1])
        del a[k:k + 2]
    F = facts.Facts()
    F.seg('main'), F.seg('battle')
    count = collections.Counter()
    if a[:1] == ['--file']:
        paths = [os.path.abspath(x) for x in a[1:]]
        for s in {grade.tags(p)[0][0] for p in paths if grade.tags(p)}:
            F.seg(s)
        w = [(p, seeds or 40) for p in paths]
        if len(w) > 1:
            with multiprocessing.get_context('fork').Pool(4) as p:
                res = p.map(one, w, chunksize=1)
        else:
            res = [one(x) for x in w]
        rows = []
        for p, l in res:
            rel = os.path.relpath(p, rom.ROOT)
            for s, va, n, r, d in l:
                count[r] += 1
                rows.append(dict(segment=s, address=va, file=rel, result=r + (': ' + d if d else '')))
                if r != 'exact':
                    print(va, n, r, d)
        save(rows, [os.path.relpath(p, rom.ROOT) for p in paths])
    else:
        a = a or [s.name for s in rom.SEGS]
        with multiprocessing.get_context('fork').Pool(4) as p:
            rows = [r for l in p.imap_unordered(job, [(s, seeds or 12) for s in a]) for r in l]
        for r in sorted(rows):
            count[r[3]] += 1
            if r[3] in ('differs', 'not run'):
                print(r[0], r[1], r[3], r[4])
    print(' '.join('%s %d' % z for z in count.most_common()))
    return bool(count['differs'])


if __name__ == '__main__':
    sys.exit(main())
