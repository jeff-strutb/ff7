#!/usr/bin/env python3
"""Which function of the PC version is which routine of the PlayStation version.

    python3 psx/tools/pair.py               write psx/config/pc_pairs.csv, print a summary
    python3 psx/tools/pair.py facts SEG VA  the facts read from one PlayStation routine
    python3 psx/tools/pair.py facts VA      the facts read from one PC function

Both sides are read from the original programs: the PC side is ff7.exe with the function map
config/tus.csv, so a change in the PC sources does not matter. The two compilers differ, so what is
compared is facts, not instructions: constants, sizes and offsets of fields, strides, switch sizes,
which routines are called, which data is used.
"""
import bisect
import collections
import csv
import hashlib
import math
import multiprocessing
import os
import pickle
import re
import struct
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codemap  # noqa: E402
import mips  # noqa: E402
import rom  # noqa: E402

OUT = os.path.join(rom.CONFIG, 'pc_pairs.csv')
EXE = os.path.join(rom.ROOT, 'orig', 'ff7.exe')
TUS = os.path.join(rom.ROOT, 'config', 'tus.csv')
GP = 0x80062D44
s32 = lambda n: (n & 0xffffffff) - ((n & 0x80000000) << 1)


class Facts:
    """key, size, calls [(target, arguments)], tok Counter, glob [(address, size, 'r' 'w' or 'a', stride)],
    seq: calls, switches and constants stored, in order; args, loops, blocks"""
    __slots__ = 'key size calls tok glob seq args loops blocks file'.split()

    def __init__(self, key, size):
        self.key, self.size = key, size
        self.calls, self.tok, self.glob, self.seq = [], collections.Counter(), [], []
        self.args = self.loops = self.blocks = 0
        self.file = ''

    def __getstate__(self):
        return [getattr(self, n) for n in self.__slots__]

    def __setstate__(self, v):
        for n, x in zip(self.__slots__, v):
            setattr(self, n, x)

    def const(self, n):
        n = s32(n)
        if n not in (0, 1, -1):
            self.tok['k', n] += 1

    def access(self, a, size, rw, stride=0):
        self.glob.append((a, size, rw, abs(stride)))

    def factors(self, last):
        """last: {value: the factor it was multiplied by in the end}"""
        for n in last.values():
            if odd(abs(n)) > 1:
                self.tok['x', odd(abs(n))] += 1

    def field(self, off, size, rw):
        self.tok['f', off, size, rw] += 1


def odd(n):
    while n and n % 2 == 0:
        n //= 2
    return n


def _magic():
    """multipliers that stand for a division -> the odd part of the divisor"""
    out = {}
    for d in range(3, 4000):
        for p in range(32, 32 + d.bit_length() + 1):
            m = (1 << p) // d + 1
            if m >> 32 == 0 and m * d - (1 << p) <= 1 << (p - 31):
                out.setdefault(m, odd(d))
                break
    return out


MAGIC = _magic()


# ---- the PlayStation side
def psx_facts(f):
    F = Facts((f.seg, f.va), f.size)
    F.file = f.seg
    ins, end = f.ins, f.va + f.size
    lab = {i.target for i in ins if i.target is not None and i.kind != 'call'} | {t for _, _, l in f.tables for t in l}
    F.blocks = len(lab)
    for _, _, l in f.tables:
        F.tok['switch', len(l)] += 1
        F.seq.append(('switch', len(l)))
    val, sym = {}, 0                                  # register -> ('v', symbol, factor) ('k', n) ('a', address, stride)
    written, args, frame, last = set(), 0, 0, {}
    calls_seen = 0
    pend = None
    for k, i in enumerate(ins):
        if i.pc in lab:
            val = {r: v for r, v in val.items() if 16 <= r <= 23 and v[0] != 'v'}
        m = i.m
        op = i.w >> 26
        reads = [i.rs, i.rt] if op == 0 or i.kind == 'store' and m != 'swc2' or m in ('beq', 'bne', 'mtc2', 'ctc2') else [i.rs] if op not in (2, 3, 15, 18) else []
        if not calls_seen:
            for r in reads:
                if 4 <= r <= 7 and r not in written:
                    args = max(args, r - 3)
        if i.kind == 'load' and i.rs == 29 and frame and i.imm >= frame + 0x10:
            args = max(args, (i.imm - frame) // 4 + 1)
        g = f.refs.get(k)
        if g is not None and g >> 20 == 0x1F8:
            g = None
        if i.rs == 28 and (m in mips.WIDTH or m == 'addiu'):
            g = GP + i.imm
        out = None
        base = val.get(i.rs)
        if m == 'lui':
            out = ('k', s32(i.uimm << 16))
            if k not in f.his and i.uimm != 0x1F80:
                nx = [ins[q] for q in range(k + 1, min(k + 4, len(ins)))]
                if not any(n.m in ('ori', 'addiu') and n.rs == i.rt or n.m in mips.WIDTH and n.rs == i.rt for n in nx):
                    F.const(out[1])
            w = i.rt
        elif m in mips.WIDTH and m not in ('lwl', 'lwr', 'swl', 'swr') or m in ('lwl', 'swl'):
            rw = 'w' if i.kind == 'store' else 'r'
            size = mips.WIDTH[m]
            st = base[2] if base and base[0] == 'a' else 0
            if g is not None:
                F.access(g, size, rw, st)
            elif base and base[0] == 'a':
                F.access(base[1] + i.imm & 0xffffffff, size, rw, base[2])
            elif i.rs != 29:
                F.field(i.imm, size, rw)
            if rw == 'w' and val.get(i.rt, (0,))[0] == 'k' and m[-1] != 'c2':
                n = val[i.rt][1]
                if n not in (0, 1, -1):
                    F.seq.append(('k', n))
            sym += 1
            out = ('v', sym, 1)
            w = i.rt if i.kind == 'load' and m != 'lwc2' else None
        elif m in ('addiu', 'ori') and i.rs == 0:
            n = i.imm if m == 'addiu' else i.uimm
            F.const(n)
            out, w = ('k', n), i.rt
        elif m in ('addiu', 'ori'):
            w = i.rt
            if g is not None:
                st = base[2] if base and base[0] == 'a' else 0
                if not st or m == 'addiu':
                    F.glob.append((g, 0, 'a', st))
                out = ('a', g, st)
            elif base and base[0] == 'k':
                n = base[1] + i.imm if m == 'addiu' else base[1] | i.uimm
                out = ('k', s32(n))
                if out[1] & 0xffffffff in MAGIC:
                    F.tok['div', MAGIC[out[1] & 0xffffffff]] += 1
                elif i.uimm:
                    F.const(n)
            elif base and base[0] == 'a':
                out = ('a', base[1] + i.imm & 0xffffffff, base[2])
            elif i.rs != 29:
                F.const(i.imm if m == 'addiu' else i.uimm)
                if base:
                    out = base
            if i.rt == 29:
                frame = max(frame, -i.imm)
        elif m == 'andi':
            if i.uimm not in (0xff, 0xffff):
                F.const(i.uimm)
            out, w = base, i.rt
        elif m in ('slti', 'sltiu'):
            F.tok['lt', i.imm] += 1
            w = i.rt
        elif m == 'xori':
            F.const(i.uimm)
            w = i.rt
        elif m in ('sll', 'sra', 'srl'):
            w, b = i.rd, val.get(i.rt)
            prev = ins[k - 1] if k else None
            if m == 'sll':
                if b and b[0] == 'v':
                    out = ('v', b[1], b[2] << i.sa)
                elif i.sa < 16:
                    sym += 1
                    out = ('v', sym, 1 << i.sa)
                if i.sa in (16, 24):
                    out = b
                elif i.sa > 4:
                    F.tok['shl', i.sa] += 1
            else:
                out = None
                if i.sa in (16, 24) or any(q.m == 'sll' and q.sa >= 16 and q.rd == i.rt for q in ins[max(0, k - 3):k]):
                    out = b
                    if b and i.sa < 16 and b[0] == 'v':
                        out = ('v', b[1], b[2] << 16 - i.sa)
                    elif i.sa not in (16, 24):
                        F.tok['sar', i.sa - 16 if i.sa > 16 else i.sa] += 1
                elif i.sa != 31:
                    F.tok['sar', i.sa] += 1
        elif m in ('addu', 'subu', 'move', 'or') and op == 0:
            w = i.rd
            a, b = val.get(i.rs), val.get(i.rt)
            s = -1 if m == 'subu' else 1
            if i.rt == 0:
                out = a
            elif i.rs == 0:
                out = b if s > 0 else None
            elif i.rs == i.rt:
                out = (a[0], a[1], a[2] * 2) if a and a[0] == 'v' else None
            elif a and b and a[0] == b[0] == 'v' and a[1] == b[1]:
                out = ('v', a[1], a[2] + s * b[2])
            elif a and a[0] == 'a' or b and b[0] == 'a':
                g, o = (a, b) if a and a[0] == 'a' else (b, a)
                out = ('a', g[1], g[2] or (o[2] if o and o[0] == 'v' else 1))
            elif a and a[0] == 'k' and a[1] < -0x7fe00000 or b and b[0] == 'k' and b[1] < -0x7fe00000:
                g, o = (a, b) if a and a[0] == 'k' else (b, a)
                out = ('a', g[1] & 0xffffffff, o[2] if o and o[0] == 'v' else 1)
            elif a and a[0] == 'v' and (not b or abs(a[2]) > 1):
                out = a
            elif b and b[0] == 'v':
                out = b
        elif m in ('mult', 'multu'):
            for r in (i.rs, i.rt):
                v = val.get(r)
                if v and v[0] == 'k' and v[1] & 0xffffffff not in MAGIC:
                    last['m', k] = v[1]
            w = None
        elif m in ('div', 'divu'):
            v = val.get(i.rt)
            F.tok['div', odd(v[1]) if v and v[0] == 'k' else 0] += 1
            w = None
        elif m == 'jal':
            F.calls.append((i.target, 0))
            F.seq.append(('call', i.target))
            pend, w = k + 1, None
            calls_seen = 1 if k + 1 < len(ins) else 0
        elif m == 'jalr':
            F.tok['jalr'] += 1
            pend, w = k + 1, None
        elif m == 'cop2':
            F.tok['cop2', i.w & 0x3f] += 1
            F.seq.append(('call', ('cop2', i.w & 0x3f)))
            w = None
        else:
            w = i.rd if op == 0 else i.rt if m in ('mfc2', 'cfc2', 'mfc0') else None
        if i.kind in ('branch',) or m == 'j':
            if i.target is not None and f.va <= i.target <= i.pc:
                F.loops += 1
        if w is not None:
            written.add(w)
            if out is None:
                val.pop(w, None)
            else:
                val[w] = out
                if out[0] == 'v':
                    last[out[1]] = out[2]
        if pend == k:
            val = {r: v for r, v in val.items() if 16 <= r <= 23 or r in (28, 29, 30)}
            pend = None
    F.args = args
    F.factors(last)
    return F


# ---- the PC side
MEM = re.compile(r'(?:(byte|word|dword|qword) ptr )?(?:\w\w:)?\[(.*)\]$')
WID = {'byte': 1, 'word': 2, 'dword': 4, 'qword': 8, None: 4}
FULL = {}
for _r in 'abcd':
    for _n in ('e%sx', '%sx', '%sl', '%sh'):
        FULL[_n % _r] = 'e%sx' % _r
for _r in ('si', 'di', 'bp', 'sp'):
    FULL['e' + _r] = FULL[_r] = 'e' + _r


def num(t):
    try:
        return int(t, 0)
    except ValueError:
        return None


class Exe:
    def __init__(self):
        d = self.data = open(EXE, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3C)[0]
        n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
        self.sec = []
        for k in range(n):
            o = pe + 24 + opt + 40 * k
            vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
            self.sec.append((d[o:o + 8].rstrip(b'\0').decode(), 0x400000 + va, max(vs, rs), rp, rs))
        self.text = next(s for s in self.sec if s[0] == '.text')

    def read(self, va, n):
        for _, a, _, rp, rs in self.sec:
            if a <= va < a + rs:
                return self.data[rp + va - a:rp + min(rs, va - a + n)]
        return b''

    def isdata(self, a):
        return any(s[1] <= a < s[1] + s[2] for s in self.sec if s[0] not in ('.text', '.rsrc'))

    def istext(self, a):
        return self.text[1] <= a < self.text[1] + self.text[2]


def pc_facts(exe, md, va, size):
    F = Facts(va, size)
    code = exe.read(va, size)
    L, stop = [], va + size
    for a, n, m, o in md.disasm_lite(code, va):
        if a >= stop:
            break
        if m == 'jmp' and '[' in o:
            x = MEM.search(o)
            d = [num(t) for t in re.split(r' \+ ', x.group(2)) if num(t)]
            if d and va < d[0] < va + size:
                stop = min(stop, d[0])
        L.append((a, n, m, o))
    lab = {num(o) for _, _, m, o in L if m[0] == 'j' and num(o) is not None}
    F.blocks = len(lab)
    val, sym, last = {}, 0, {}

    def mem(t):
        """-> (address or offset, size, kind, stride); kind 'g' 'f' 's' for global, field, stack"""
        x = MEM.search(t)
        if not x:
            return None
        size, d, st, stack, ptr, a = WID[x.group(1)], 0, 0, False, False, None
        for p in re.split(r' (?=[+-] )', x.group(2)):
            sg = -1 if p.startswith('- ') else 1
            p = p.lstrip('+- ')
            n = num(p)
            if n is not None:
                d += sg * n
                continue
            r, _, s = p.partition('*')
            s = int(s or 1)
            if r in ('ebp', 'esp'):
                stack = True
                continue
            v = val.get(r)
            if v and v[0] == 'a' and s == 1:
                a, st = v[1], st or v[2]
            elif v and v[0] == 'v':
                st = st or v[2] * s
                ptr = True
            else:
                st = st or s
                ptr = True
        if stack:
            return d, size, 's', st
        if a is not None:
            return a + d, size, 'g', st
        if exe.isdata(d) or exe.istext(d):
            return d, size, 'g', st
        return s32(d), size, 'f', st

    def touch(t, rw, wide=None):
        nonlocal sym
        q = mem(t)
        if not q:
            return None
        a, size, kind, st = q
        size = wide or size
        if kind == 'g':
            F.access(a, size, rw, st)
        elif kind == 'f':
            F.field(a, size, rw)
        elif a >= 8:
            F.args = max(F.args, (a - 8) // 4 + 1)
        sym += 1
        return ('v', sym, 1)

    nx = {}
    for k in range(len(L)):
        nx[k] = L[k + 1] if k + 1 < len(L) else (0, 0, '', '')
    pushes = 0
    for k, (a, n, m, o) in enumerate(L):
        for v in val.values():
            if v and v[0] == 'v':
                last[v[1]] = v[2]
        if a in lab:
            val = {}
        ops = o.split(', ')
        d = ops[0]
        s = ops[1] if len(ops) > 1 else ''
        D = FULL.get(d)
        if m in ('mov', 'movsx', 'movzx'):
            if D:
                if s in FULL:
                    v = val.get(FULL[s])
                elif '[' in s:
                    v = touch(s, 'r')
                else:
                    i = num(s)
                    v = ('k', i)
                    if exe.isdata(i):
                        F.glob.append((i, 0, 'a', 0))
                        v = ('a', i, 0)
                    elif not exe.istext(i):
                        F.const(i)
                if v is None:
                    val.pop(D, None)
                else:
                    val[D] = v
            else:
                i = num(s)
                if i is not None:
                    wid = (mem(d) or (0, 4))[1]
                    if exe.isdata(i) and wid == 4:
                        F.glob.append((i, 0, 'a', 0))
                    elif not exe.istext(i) or wid < 4:
                        i = i - (1 << 8 * wid) if wid < 4 and i >> 8 * wid - 1 else i
                        F.const(i)
                        q = mem(d)
                        if s32(i) not in (0, 1, -1) and q and q[2] != 's':
                            F.seq.append(('k', s32(i)))
                touch(d, 'w')
        elif m == 'lea':
            x = MEM.search(s)
            q = mem(s)
            t = re.split(r' (?=[+-] )', x.group(2))
            rs = [p.lstrip('+- ') for p in t if num(p.lstrip('+- ')) is None]
            v = None
            if 'ebp' in rs or 'esp' in rs:
                pass
            elif q and q[2] == 'g':
                F.glob.append((q[0], 0, 'a', abs(q[3])))
                v = ('a', q[0], q[3])
            elif rs:
                f = [(r.partition('*')[0], int(r.partition('*')[2] or 1)) for r in rs]
                vs = [val.get(r) for r, _ in f]
                if all(z and z[0] == 'v' for z in vs) and len({z[1] for z in vs}) == 1:
                    v = ('v', vs[0][1], sum(z[2] * y for z, (_, y) in zip(vs, f)))
                elif len(f) == 2 and f[0][0] == f[1][0]:
                    sym += 1
                    v = ('v', sym, f[0][1] + f[1][1])
                elif len(f) == 1 and f[0][1] > 1 and not vs[0]:
                    sym += 1
                    v = ('v', sym, f[0][1])
                if q[0]:
                    F.const(q[0])
            if v is None:
                val.pop(D, None)
            else:
                val[D] = v
        elif m == 'push':
            i = num(d)
            if i is not None:
                if exe.isdata(i):
                    F.glob.append((i, 0, 'a', 0))
                elif not exe.istext(i):
                    F.const(i)
            elif '[' in d:
                touch(d, 'r')
        elif m == 'call':
            t = num(d)
            if t is None:
                F.tok['jalr'] += 1
                touch(d, 'r')
            else:
                y = nx[k]
                F.calls.append((t, num(y[3][5:]) // 4 if y[2] == 'add' and y[3].startswith('esp, ') else 0))
                F.seq.append(('call', t))
            for r in ('eax', 'ecx', 'edx'):
                val.pop(r, None)
        elif m in ('add', 'sub', 'and', 'or', 'xor', 'cmp', 'test'):
            i = num(s)
            if '[' in d:
                touch(d, 'r')
                if m not in ('cmp', 'test'):
                    touch(d, 'w')
            elif '[' in s:
                touch(s, 'r')
            if d in ('esp', 'ebp'):
                continue
            if m == 'cmp':
                if i is not None:
                    j = nx[k][2]
                    i = s32(i)
                    if D and d[-1] in 'lh' and i > 127 or 'byte ptr' in d and i > 127:
                        i -= 0 if j in ('je', 'jne') else 256
                    if j in ('jl', 'jge', 'jb', 'jae') or j in ('setl', 'setge'):
                        F.tok['lt', i] += 1
                    elif j in ('jg', 'jle', 'setg', 'setle'):
                        F.tok['lt', i + 1] += 1
                    elif j in ('ja', 'jbe'):
                        z = any(q[2] == 'jmp' and '[' in q[3] for q in L[k + 1:k + 9])
                        F.tok['switch' if z and j == 'ja' else 'lt', i + 1] += 1
                        if z and j == 'ja':
                            F.seq.insert(0, ('switch', i + 1))
                    else:
                        F.const(i)
                continue
            if m == 'test':
                if i is not None:
                    F.const(i)
                continue
            v = val.get(D) if D else None
            out = None
            if m == 'xor' and d == s:
                out = None
            elif i is not None:
                if m in ('add', 'sub') and exe.isdata(i) and D:
                    st = v[2] if v and v[0] == 'v' else 1
                    F.glob.append((i, 0, 'a', abs(st)))
                    out = ('a', i, st)
                elif m in ('add', 'sub'):
                    F.const(-s32(i) if m == 'sub' else i)
                    out = ('a', v[1] + (s32(i) if m == 'add' else -s32(i)), v[2]) if v and v[0] == 'a' else v
                else:
                    if s32(i) not in (0xff, 0xffff):
                        F.const(i)
                    out = v if m == 'and' else None
            elif s in FULL and m in ('add', 'sub'):
                w = val.get(FULL[s])
                if v and w and v[0] == w[0] == 'v' and v[1] == w[1]:
                    out = ('v', v[1], v[2] + (w[2] if m == 'add' else -w[2]))
                elif v and v[0] == 'a':
                    out = ('a', v[1], v[2] or (w[2] if w and w[0] == 'v' else 1))
                elif w and w[0] == 'a':
                    out = ('a', w[1], w[2] or (v[2] if v and v[0] == 'v' else 1))
                elif v and v[0] == 'v':
                    out = v if abs(v[2]) > 1 or not w else w
            elif '[' in s and v and m in ('add', 'sub'):
                out = v
            if D:
                if out is None:
                    val.pop(D, None)
                else:
                    val[D] = out
        elif m in ('shl', 'sar', 'shr'):
            i = num(s) if s else 1
            v = val.get(D) if D else None
            if '[' in d:
                touch(d, 'r')
                touch(d, 'w')
            if i is None:
                val.pop(D, None)
                continue
            if m == 'shl':
                if i > 4:
                    F.tok['shl', i] += 1
                if D:
                    if v and v[0] == 'v':
                        val[D] = ('v', v[1], v[2] << i)
                    else:
                        sym += 1
                        val[D] = ('v', sym, 1 << i)
            else:
                F.tok['sar', i] += 1
                val.pop(D, None)
        elif m == 'imul':
            i = num(ops[-1])
            for t in ops:
                if '[' in t:
                    touch(t, 'r')
            v = val.get(FULL.get(s, D))
            if i is not None:
                if '[' in s or not v or v[0] != 'v':
                    sym += 1
                    v = ('v', sym, 1)
                val[D] = ('v', v[1], v[2] * s32(i))
            elif D:
                val.pop(D, None)
        elif m in ('idiv', 'div'):
            v = val.get(D) if D else None
            F.tok['div', odd(v[1]) if v and v[0] == 'k' and v[1] else 0] += 1
            val.pop('eax', None)
            val.pop('edx', None)
        elif m in ('inc', 'dec', 'neg', 'not'):
            if '[' in d:
                touch(d, 'r')
                touch(d, 'w')
        elif m == 'cdq':
            val.pop('edx', None)
        elif m[0] == 'j':
            t = num(d)
            if t is not None and va <= t <= a:
                F.loops += 1
        elif m[0] == 'f' and '[' in o:
            touch(ops[-1], 'w' if m.startswith(('fst', 'fist')) else 'r')
        elif D:
            val.pop(D, None)
    F.factors(last)
    return F


def pc_all():
    rows = [r for r in csv.DictReader(open(TUS))]
    h = hashlib.sha1(open(os.path.abspath(__file__), 'rb').read().split(b'# ---- the comp' + b'arison')[0] + open(TUS, 'rb').read()).hexdigest()[:12]
    p = os.path.join(rom.BUILD, 'pair-%s.pkl' % h)
    if os.path.exists(p):
        return pickle.load(open(p, 'rb'))
    try:
        import capstone
    except ImportError:
        os.execv('/usr/bin/python3', ['/usr/bin/python3'] + sys.argv)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    exe = Exe()
    pc = {}
    for r in rows:
        va = int(r['va'], 16)
        F = pc_facts(exe, md, va, int(r['size']))
        F.file = r['file'] if r['class'] == 'game' else 'library'
        pc[va] = F
    psx = {}
    sys.modules.setdefault('pair', sys.modules[__name__])
    for f in codemap.load():
        F = psx_facts(f)
        F.file = 'library' if f.lib else f.seg
        psx[f.seg, f.va] = F
    Facts.__module__ = 'pair'
    for q in os.listdir(rom.BUILD):
        if q.startswith('pair-'):
            os.remove(os.path.join(rom.BUILD, q))
    pickle.dump((psx, pc), open(p, 'wb'), 4)
    return psx, pc


# ---- the comparison
RATE = {'k': .7, 'lt': .6, 'f': .55, 'x': .5, 'switch': .85, 'sar': .6, 'shl': .4, 'div': .6, 'jalr': .7,
        'call': .85, 'by': .85, 'g': .75, 'n': .7}   # how often a fact of one side is there on the other: first guess
SKIP = re.compile(r'lib/graphics/(dx|sw|dll|direct)|lib/(movie|thread|input|clock)|movie/|main/registry|cd_ddraw|ch_ddraw|ad_ddraw')


MINI = {'chocobo': 'chocobo/', 'condor': 'condor/', 'highway': 'highway/', 'jet': 'coaster/', 'snobo': 'snobo/', 'snobo2': 'snobo/',
        'submar': 'submarine/'}


def allowed(seg, file):
    """can a routine of this program be in this PC file at all?"""
    g = rom.BY[seg].group
    if g == 'mini':
        return file.startswith(MINI[seg])
    if g in ('battle', 'magic'):
        return file.startswith(('battle/', 'menu/', 'main/', 'lib/'))
    if g == 'menu':
        return file.startswith(('menu/', 'main/', 'lib/', 'battle/'))
    return not file.startswith(tuple(MINI.values()) + (() if g == 'world' else ('wm/',)))


WORK = None


def _part(ps):
    return [(p, WORK.best(p)[:14]) for p in ps]


class Match:
    def __init__(self, psx, pc):
        self.psx, self.pc = psx, {q: F for q, F in pc.items() if F.file != 'library' and not SKIP.match(F.file)}
        self.P, self.Q = [p for p, F in psx.items() if F.file != 'library'], sorted(self.pc)
        self.pi = {}
        for s in rom.SEGS:
            for n, f in enumerate(codemap.of(s.name)):
                self.pi[s.name, f.va] = n
        self.order = {s.name: [(s.name, f.va) for f in codemap.of(s.name)] for s in rom.SEGS}
        self.qi = {q: n for n, q in enumerate(self.Q)}
        import lots
        self.shape = {(f.seg, f.va): hash(lots.shape(f)) for f in codemap.load()}
        self.rate = dict(RATE)
        self.pair, self.back = {}, collections.defaultdict(set)
        self.gmap, self.cmap = {}, {}
        self.mu, self.sd = 0.75, 0.35
        self.calls = {p: [(rom.where(p[0], t), t) for t, _ in F.calls] for p, F in psx.items()}
        n = collections.Counter(self.shape.values())
        self.kin = {p: ('shape', h) if n[h] > 3 and psx[p].size >= 40 else p for p, h in self.shape.items()}
        self.callers, self.pcallers = collections.defaultdict(set), collections.defaultdict(set)
        for p, l in self.calls.items():
            for c in l:
                self.callers[c].add(p)
        for q, F in self.pc.items():
            for t, _ in F.calls:
                self.pcallers[t].add(q)
        self.pg = {p: {(rom.where(p[0], a) or p[0], a) for a, *_ in F.glob} for p, F in psx.items()}
        self.qg = {q: {a for a, *_ in F.glob} for q, F in self.pc.items()}
        self.data_seeds()

    def data_seeds(self):
        """tables with the same contents on both sides"""
        exe = Exe()
        name, va, size, rp, rs = next(s for s in exe.sec if s[0] == '.data')
        blob = exe.data[rp:rp + rs]
        used = set().union(*self.qg.values())
        self.seeds = {}
        last = {s.name: max(f.va + f.size for f in codemap.of(s.name)) for s in rom.SEGS if codemap.of(s.name)}
        for s, a in set().union(*self.pg.values()):
            S = rom.BY[s]
            if s not in last or not S.holds(a):
                continue
            d = S.bytes_(a, 48)
            for k in range(0, len(d) - 3, 4):
                if d[k + 3] == 0x80 and d[k + 2] < 0x20:
                    d = d[:k]
                    break
            z = d.find(b'\0')
            if z >= 6 and all(32 <= c < 127 for c in d[:z]):
                d = d[:z + 1]
            for n in (48, 24, 12):
                e = d[:n].rstrip(b'\0') if n > len(d[:n]) or not d[:n].isascii() else d[:n]
                if len(e) < 8 or len(set(e)) < 6 or n < 48 and len(d) <= n:
                    continue
                x = blob.find(e)
                if x >= 0:
                    if blob.find(e, x + 1) < 0 and va + x in used:
                        self.seeds[s, a] = va + x
                    break
        inv = collections.Counter(self.seeds.values())
        self.seeds = {k: v for k, v in self.seeds.items() if inv[v] == 1 or k[0].startswith('m_')}

    # facts as tokens in the PC's terms
    def ptok(self, p):
        F, out = self.psx[p], set(self.sp[p])
        for c, n in collections.Counter(self.calls[p]).items():
            d = self.pair.get(c) or self.cmap.get(self.kin.get(c, c))
            if d:
                out |= {('call', d, k) for k in range(min(n, 3))}
        for t in F.tok:
            if t[0] == 'cop2' and t in self.cmap:
                out.add(('call', self.cmap[t], 0))
        for c in self.callers[p]:
            if c in self.pair:
                out.add(('by', self.pair[c]))
        for a in self.pg[p]:
            if a in self.gmap:
                out.add(('g', self.gmap[a]))
        return out

    def qtok(self, q):
        """what the other side could know of q now"""
        F, out = self.pc[q], set(self.sq[q])
        for c, n in collections.Counter(t for t, _ in F.calls).items():
            if c in self.back or c in self.cinv:
                out |= {('call', c, k) for k in range(min(n, 3))}
        out |= {('by', c) for c in self.pcallers[q] if c in self.back}
        out |= {('g', a) for a in self.qg[q] if a in self.ginv}
        return out

    def static(self):
        def st(F):
            out = set()
            for t, n in F.tok.items():
                if t[0] == 'cop2':
                    continue
                if t == 'jalr':
                    t = ('jalr',)
                if t[0] == 'f' and not 0 < t[1] < 0x4000:
                    continue
                if t[0] == 'div' and t[1] == 0:
                    t = (t[0], 0)
                out.add(t)
            return out
        self.sp = {p: st(F) for p, F in self.psx.items()}
        self.sq = {q: st(F) for q, F in self.pc.items()}

    def index(self):
        self.ginv, self.cinv = set(self.gmap.values()), set(self.cmap.values())
        self.tp = {p: self.ptok(p) for p in self.P}
        self.tq = {q: self.qtok(q) for q in self.Q}
        post = collections.defaultdict(list)
        for q in self.Q:
            for t in self.tq[q]:
                post[t].append(q)
        cp = collections.Counter(t for p in self.P for t in self.tp[p])
        n, m = len(self.P), len(self.Q)
        self.post, self.gain, self.miss = post, {}, {k: math.log(1 - r) for k, r in self.rate.items()}
        for t in set(cp) | set(post):
            f = max((cp[t] + len(post.get(t, ())) + .5) / (n + m), 1e-4)
            r = self.rate[t[0]]
            # both have it, against one alone having it
            self.gain[t] = max(math.log(r / f), .1), math.log((1 - r) / max(1 - f, .05)) * .6
        def alone(ts):                               # of many callers most have no pair or another copy: few count
            by = [self.gain[t][1] for t in ts if t[0] == 'by']
            return sum(self.gain[t][1] for t in ts if t[0] != 'by') + sum(by[:3])
        self.bp = {p: alone(self.tp[p]) for p in self.P}
        self.bq = {q: alone(self.tq[q]) for q in self.Q}

    def rest(self, p, q):
        """sizes, arguments, loops"""
        F, G = self.psx[p], self.pc[q]
        z = (math.log(G.size / F.size) - self.mu) / self.sd
        s = 1.0 - min(z * z / 2, 8)
        s += .7 if F.args == G.args else -.4 * min(abs(F.args - G.args), 4)
        s += .5 if F.loops == G.loops else -.5 * min(abs(F.loops - G.loops), 4)
        return s

    def files(self):
        """which files a program was made of, from the pairs so far"""
        self.of = collections.defaultdict(collections.Counter)
        for p, q in self.pair.items():
            self.of[p[0]][self.pc[q].file] += 1
        self.home, taken = {}, {}
        for s, c in self.of.items():
            f, n = c.most_common(1)[0]
            if s.startswith('m_') and n > 1 and n >= .7 * sum(c.values()):
                self.home[s] = f
        self.home.update(self.settled)
        self.owner = {f: s for s, f in self.home.items()}

    def settle(self):
        """a magic program with no file yet: the file whose functions fit it best in order, all in all"""
        self.files()
        free = collections.defaultdict(list)
        for q in self.Q:
            f = self.pc[q].file
            if f.startswith('battle/') and f not in self.owner:
                free[f].append(q)
        self.settled = {}
        rows = []
        for s in self.order:
            if not s.startswith('m_') or s in self.home:
                continue
            for f, qs in free.items():
                ps = self.order[s]
                if not .4 < len(ps) / len(qs) < 2:
                    continue
                old = [0] * (len(qs) + 1)
                for p in ps:
                    new = [0]
                    for j, q in enumerate(qs):
                        new.append(max(new[j], old[j + 1], old[j] + max(0, self.score(p, q) + 6)))
                    old = new
                rows.append((old[-1] / max(len(ps), len(qs)), s, f))
        rows.sort(reverse=True)
        name = lambda f: os.path.basename(f)[:-4]
        for v, s, f in rows:                         # many effects are one pattern; there the file's own name decides
            if name(f) == NAMES.get(s, s[2:]) and v > 6 and v > .85 * max(x for x, a, _ in rows if a == s):
                self.settled[s] = f
        while True:
            left = [r for r in rows if r[1] not in self.settled and r[2] not in self.settled.values()]
            for v, s, f in left:
                o = max([x for x, a, b in left if (a == s) != (b == f)] + [0])
                if v > 6 and v > 1.2 * o + 1:
                    self.settled[s] = f
                    break
            else:
                break

    def score(self, p, q):
        g = self.gain
        return self.bp[p] + self.bq[q] + sum(g[t][0] - 2 * g[t][1] for t in self.tp[p] & self.tq[q]) + self.rest(p, q)

    def place(self, p, q):
        """the order of routines: what the neighbours that have a pair say about q"""
        l, n, best = self.order[p[0]], self.pi[p], 0
        x = self.qi[q]
        f, h = self.pc[q].file, self.home.get(p[0])
        tot = 0
        if h:
            tot += 5 if f == h else -4 if f not in self.owner else -10
        elif self.of[p[0]]:
            tot += min(3, math.log(1 + self.of[p[0]][f])) - (1.5 if not self.of[p[0]][f] else 0)
        if self.owner.get(f, p[0]) != p[0]:
            tot -= 8
        for d in (-1, 1):
            for k in range(1, 7):
                if not 0 <= n + d * k < len(l):
                    break
                r = self.pair.get(l[n + d * k])
                if r is None or r not in self.qi:
                    continue
                e = (x - self.qi[r]) * d
                same = self.pc[r].file == self.pc[q].file
                if e == -k and same:
                    tot += 7 - .5 * k
                elif -k - 4 <= e < 0 and same:
                    tot += 5 - .5 * k - .4 * abs(e + k)
                elif 0 < e <= k + 4 and same and h:  # in the effects many a file has its routines the other way round
                    tot += 2.5 - .4 * k
                elif -40 < e < 0 and same:
                    tot += 1.5
                elif same:
                    tot -= 1
                else:
                    tot -= 2.0 / k
                break
        return tot

    def near(self, p):
        l, n, out = self.order[p[0]], self.pi[p], set()
        for d in (-1, 1):
            for k in range(1, 7):
                if not 0 <= n + d * k < len(l):
                    break
                r = self.pair.get(l[n + d * k])
                if r in self.qi:
                    x = self.qi[r]
                    out.update(self.Q[max(0, x - 9):x + 10])
                    break
        if p[0] in self.home:
            out.update(self.byfile[self.home[p[0]]])
        return out

    def best(self, p, most=30):
        """-> [(score, q, facts, place)], best first"""
        acc, tp = collections.defaultdict(float), self.tp[p]
        for t in tp:
            l = self.post.get(t)
            if l and len(l) <= 1500:
                g = self.gain[t][0] - 2 * self.gain[t][1]
                for q in l:
                    acc[q] += g
        c = set(sorted(acc, key=lambda q: -acc[q] - self.bq[q])[:most]) | self.near(p)
        out = []
        for q in c:
            if not allowed(p[0], self.pc[q].file):
                continue
            s = self.score(p, q)
            w = self.place(p, q)
            out.append((s + w, q, s, w))
        out.sort(reverse=True)
        return out

    def round(self, low, margin):
        self.index()
        self.files()
        global WORK
        WORK = self
        cut = [self.P[k::16] for k in range(16)]
        with multiprocessing.get_context('fork').Pool(4) as pool:
            want = {p: b for part in pool.imap_unordered(_part, cut) for p, b in part}
        new, taken = {}, collections.defaultdict(set)
        for turn in range(4):                        # what is settled no longer stands in the way of the rest
            claims = collections.defaultdict(list)
            for p, b in want.items():
                if p not in new:
                    b = want[p] = [c for c in b if not any(self.shape[x] != self.shape[p] for x in taken[c[1]])] if turn else b
                    for s, q, f, w in b[:12]:
                        claims[q].append((s, p))
            got = {}
            for p, b in want.items():
                if p in new or not b:
                    continue
                s, q, f, w = b[0]
                second = b[1][0] if len(b) > 1 else 0
                if s < low or s - second < margin * (1 if w > 2 else 2) or f < 1:
                    continue
                other = max((x for x, r in claims[q] if r != p and (r[0] == p[0] or self.shape[r] != self.shape[p])), default=-99)
                if s - other < margin:
                    continue
                got[p] = (q, s, s - max(second, other), f, w)
            if not got:
                break
            new.update(got)
            for p, v in got.items():
                taken[v[0]].add(p)
        # a routine many programs share either has a counterpart or not: a few odd pairs among them are chance
        n, m = collections.Counter(self.shape.values()), collections.Counter(self.shape[p] for p in new)
        for p in list(new):
            h, F, G = self.shape[p], self.psx[p], self.pc[new[p][0]]
            if n[h] >= 8 and m[h] < n[h] / 4 or G.size <= 12 and F.size >= 48:
                del new[p]
        self.info = new
        self.pair = {p: v[0] for p, v in new.items()}
        self.back = collections.defaultdict(set)
        for p, q in self.pair.items():
            self.back[q].add(p)
        self.learn()

    def learn(self):
        """what the pairs so far say: the same data, the library's counterparts, how reliable each kind of fact is"""
        votes = collections.defaultdict(collections.Counter)
        back = collections.defaultdict(collections.Counter)
        np, nq = collections.Counter(), collections.Counter()
        cv, cn, cm = collections.defaultdict(collections.Counter), collections.Counter(), collections.Counter()
        delta = collections.defaultdict(collections.Counter)
        for p, q in self.pair.items():
            F, G = self.psx[p], self.pc[q]
            A, B = collections.defaultdict(set), collections.defaultdict(set)
            for a, z, rw, st in F.glob:
                A[rom.where(p[0], a) or p[0], a].add((z, rw, st if st > 1 else 0))
            for b, z, rw, st in G.glob:
                B[b].add((z, rw, st if st > 1 else 0))
            for a in A:
                np[a] += 1
            for b in B:
                nq[b] += 1
            if len(A) * len(B) < 4000:
                for a in A:
                    fit = [(b, len(A[a] & B[b])) for b in B if A[a] & B[b]]
                    for b, k in fit:
                        votes[a][b] += k / len(fit)
                        back[b][a] += k / len(fit)
                        delta[a[0]][b - a[1]] += 1
            cs = set(self.calls[p]) | {t for t in F.tok if t[0] == 'cop2'}
            cs = {self.kin.get(c, c) for c in cs if c not in self.pair}
            ds = {t for t, _ in G.calls}
            cn.update(cs)
            cm.update(ds)
            for c in cs:
                cv[c].update(ds)
        g = {}
        for a, v in votes.items():
            for b in v:
                v[b] *= 1 + min(delta[a[0]][b - a[1]], 30) / 6
            t = v.most_common(2)
            b, x = t[0]
            y = t[1][1] if len(t) > 1 else 0
            if x >= .5 and x > 1.8 * y:
                g[a] = (b, x)
        top = collections.defaultdict(float)
        for a, (b, x) in g.items():
            top[a[0], b] = max(top[a[0], b], x)
        self.gmap = {a: b for a, (b, x) in g.items() if x >= top[a[0], b]}
        self.gmap.update(self.seeds)
        self.cmap = {}
        for c, v in cv.items():
            if cn[c] < 4:
                continue
            d, x = max(v.items(), key=lambda i: i[1] * i[1] / (cn[c] * cm[i[0]]))
            if x >= .6 * cn[c] and x * x > .3 * cn[c] * cm[d]:
                self.cmap[c] = d
        # rates
        if len(self.pair) > 300:
            hit, all_ = collections.Counter(), collections.Counter()
            r = []
            for p, q in self.pair.items():
                a, b = self.tp[p], self.tq.get(q, set())
                for t in a & b:
                    hit[t[0]] += 2
                    all_[t[0]] += 2
                for t in a ^ b:
                    all_[t[0]] += 1
                r.append(math.log(self.pc[q].size / self.psx[p].size))
            for k in all_:
                self.rate[k] = min(max((hit[k] + 5) / (all_[k] + 10), .1), .93)
            r.sort()
            self.mu = r[len(r) // 2]
            self.sd = max(.2, (r[int(len(r) * .84)] - r[int(len(r) * .16)]) / 2)

    def fill(self):
        """Between two pairs that stand in order in one file, the routines left over on both sides line up. A pair
        is taken when every way to line them up without it is clearly worse."""
        new = {}
        for s, l in self.order.items():
            at = [(n, self.qi[self.pair[p]]) for n, p in enumerate(l) if p in self.pair]
            if s in self.home:
                qs = self.byfile[self.home[s]]
                at = [(-1, self.qi[qs[0]] - 1)] + [a for a in at if self.pc[self.Q[a[1]]].file == self.home[s]] + [(len(l), self.qi[qs[-1]] + 1)]
            for (n, x), (m, y) in zip(at, at[1:]):
                i, j = m - n - 1, y - x - 1
                if not (0 < i <= 25 and 0 < j <= 25):
                    continue
                if s not in self.home and self.pc[self.Q[x]].file != self.pc[self.Q[y]].file:
                    continue
                ps, qs = l[n + 1:m], self.Q[x + 1:y]
                if any(q in self.back for q in qs):
                    continue
                sc = [[self.score(p, q) for q in qs] for p in ps]

                def line(ban=None):
                    old = [(0, ())] * (j + 1)
                    for a in range(i):
                        now = [(0, ())]
                        for b in range(j):
                            c = max(now[b], old[b + 1], key=lambda v: v[0])
                            v = sc[a][b]
                            if (a, b) != ban and v > -6 and old[b][0] + v + 7 > c[0]:
                                c = (old[b][0] + v + 7, old[b][1] + ((a, b),))
                            now.append(c)
                        old = now
                    return old[-1]
                top, way = line()
                for a, b in way:
                    d = top - line((a, b))[0]
                    if d >= 4 and sc[a][b] > -2:
                        new[ps[a]] = (qs[b], sc[a][b], d, sc[a][b], 9)
        self.info.update(new)
        for p, v in new.items():
            self.pair[p] = v[0]
            self.back[v[0]].add(p)
        self.log('  filled %d' % len(new))
        return new

    def shared(self):
        """helpers that each program has its own copy of, where the PC has one function for all"""
        kin = collections.defaultdict(list)
        for p, h in self.kin.items():
            if h[0] == 'shape' and p[0].startswith('m_'):
                kin[h].append(p)
        common = [q for q in self.Q if re.match(r'battle/battle_\d', self.pc[q].file) and self.pc[q].file not in self.owner]
        want, n, used = [], 0, {}
        for h, ps in kin.items():
            has = collections.Counter(self.pair[p] for p in ps if p in self.pair).most_common(1)
            if len({p[0] for p in ps}) < 5 or not has or has[0][0] not in common or has[0][1] < 3:
                continue
            if has[0][1] >= .9 * sum(p in self.pair for p in ps):    # the same words are the same function
                used[has[0][0]] = h
                for p in ps:
                    if self.pair.get(p) != has[0][0]:
                        self.take(p, has[0][0], *self.info[next(x for x in ps if self.pair.get(x) == has[0][0])][1:3])
                        n += 1
        for h, ps in kin.items():
            if len({p[0] for p in ps}) < 5 or h in used.values() or sum(p in self.pair for p in ps) > len(ps) / 2:
                continue
            by = [self.pc[self.pair[c]] for p in ps for c in self.callers[p] if c in self.pair]
            seen = collections.Counter(d for G in by for d in {t for t, _ in G.calls})
            near = collections.Counter()
            for p in ps:
                l, n = self.order[p[0]], self.pi[p]
                for d in (-1, 1):
                    if 0 <= n + d < len(l) and self.pair.get(l[n + d]) in self.qi:
                        near[self.qi[self.pair[l[n + d]]] - d] += 1
            c = []
            for q in common:
                s = self.score(ps[0], q) + (8 * seen[q] / len(by) if by else 0) + 8 * near[self.qi[q]] / len(ps) + 8 * (self.cmap.get(h) == q)
                c.append((s, q))
            c.sort(reverse=True)
            want.append((c[0][0] - c[1][0], c[0][0], c[0][1], h, ps))
        want.sort(key=lambda w: -w[0])
        for d, s, q, h, ps in want:
            if s < 9 or d < 5 or q in used:
                continue
            used[q] = h
            for p in ps:
                self.take(p, q, s, d)
                n += 1
        self.log('  shared %d' % n)

    def take(self, p, q, s, d, place=0):
        if p in self.pair:
            self.back[self.pair[p]].discard(p)
        self.info[p] = (q, s, d, s, place)
        self.pair[p] = q
        self.back[q].add(p)

    def runs(self):
        """rows of routines of one pattern: as many side by side here as there, and only one such row in the file"""
        def rows(l, F, calls):
            out, a = [], 0
            sig = [tuple(calls(x)) for x in l]
            for k in range(1, len(l) + 1):
                if k == len(l) or sig[k] != sig[a] or not .85 < F[l[k]].size / F[l[a]].size < 1.18:
                    if k - a >= 3:
                        out.append(l[a:k])
                    a = k
            return out
        n = 0
        for s, l in self.order.items():
            files = [f for f, c in self.of[s].items() if c > 1]
            mine = rows(l, self.psx, lambda p: self.calls[p])
            its = [r for f in files for r in rows(self.byfile[f], self.pc, lambda q: [t for t, _ in self.pc[q].calls])]
            for r in mine:
                fit = [x for x in its if len(x) == len(r)]
                if len(fit) != 1 or sum(len(x) == len(r) for x in mine) != 1:
                    continue
                x = fit[0]
                if any(self.pair.get(p, q) != q or self.back.get(q, {p}) - {p} for p, q in zip(r, x)):
                    continue
                v = sum(self.score(p, q) for p, q in zip(r, x)) / len(r)
                if v > -3:
                    for p, q in zip(r, x):
                        n += p not in self.pair
                        self.take(p, q, v, 9, 9)
        self.log('  rows %d' % n)

    def why(self, p, q):
        """the evidence in a few words"""
        out, both = [], sorted(self.tp[p] & self.tq[q], key=lambda t: (-self.gain[t][0], str(t)))
        some = lambda k, n, f: ' '.join(dict.fromkeys(f(t) for t in [t for t in both if t[0] in k][:n]))
        fs = [t for t in both if t[0] == 'call' and t[2] == 0]
        if fs:
            out.append('%d of %d calls alike' % (len(fs), max(len(fs), len({t for t, _ in self.pc[q].calls}))))
        n = sum(t[0] == 'by' for t in both)
        if n:
            out.append('%d caller%s alike' % (n, 's' * (n > 1)))
        n = [t for t in both if t[0] == 'g']
        if n:
            out.append('data %s' % ' '.join('%08X' % t[1] for t in n[:2]) + ' and %d more' % (len(n) - 2) * (len(n) > 2))
        for k, word in (('switch', 'switch of '), ('k', 'constants '), ('lt', 'limits '), ('x', 'factors '), ('div', 'division by '), ('f', 'fields ')):
            s = some(k if k == 'switch' else (k,), 3 if k != 'switch' else 1, lambda t: hex(t[1]) if k == 'f' else str(t[1]))
            if s and s != '0':
                out.append(word + s)
        d = self.info[p][4]
        if d > 5:
            out.append('order in the file')
        return '; '.join(out[:5] + ['order in the file'] * (d > 5 and 'order in the file' not in out[:5]))

    def run(self, log=None):
        self.static()
        self.log = log or (lambda s: None)
        self.settled, self.byfile = {}, collections.defaultdict(list)
        for q in self.Q:
            self.byfile[self.pc[q].file].append(q)
        self.gmap = dict(self.seeds)
        for n, (low, margin) in enumerate(STEPS):
            self.round(low, margin)
            if n in (3, 5):
                self.settle()
            if n >= 5:
                self.index()
                self.files()
                self.fill()
                self.runs()
                self.shared()
                if n + 1 == len(STEPS):
                    self.index()
                    self.fill()
                self.learn()
            if log:
                log('round %d: %d pairs, %d data, %d library, size %.2f +- %.2f' % (n + 1, len(self.pair), len(self.gmap), len(self.cmap), self.mu, self.sd))


# programs of one pattern whose PC file has a slightly other name: the sewer, the tidal wave, the north and south mountain blast
NAMES = {'m_gesui': 'gesui1', 'm_otsunami': 'tunami', 'm_northern': 'nozan', 'm_southern': 'sazan'}
STEPS = [(25, 12), (22, 10), (20, 8), (18, 7), (16, 6), (15, 6), (14, 6), (14, 6)]


def write(M):
    name = {}                                        # what the PC sources call it now
    for d, _, fs in os.walk(os.path.join(rom.ROOT, 'src')):
        for f in fs:
            if f.endswith('.cpp'):
                for x in re.finditer(r'@(?:implements|draft)\s+0x([0-9A-Fa-f]+)\s+ff7\s+(\w+)', open(os.path.join(d, f), errors='replace').read()):
                    name[int(x.group(1), 16)] = x.group(2)
    rows = []
    for f in codemap.load():
        p = f.seg, f.va
        if p in M.pair and not f.lib:
            q = M.pair[p]
            n = name.get(q, 'func_%08X' % q)
            rows.append([f.seg, '%08X' % f.va, n if n.upper().endswith('%08X' % q) else '%s at %08X' % (n, q), M.pc[q].file, M.why(p, q)])
    with open(OUT + '.new', 'w', newline='') as h:
        csv.writer(h, lineterminator='\n').writerows([['segment', 'address', 'pc', 'file', 'evidence']] + rows)
    os.replace(OUT + '.new', OUT)


if __name__ == '__main__':
    psx, pc = pc_all()
    a = sys.argv[1:]
    if a and a[0] == 'facts':
        F = pc[int(a[1], 16)] if len(a) == 2 else psx[a[1], int(a[2], 16)]
        print(F.key, F.size, F.file, 'args', F.args, 'loops', F.loops, 'blocks', F.blocks)
        print('tok', sorted(F.tok.items(), key=str))
        print('glob', [(hex(x[0]),) + x[1:] for x in F.glob])
        print('seq', [(k, hex(v) if k == 'call' and isinstance(v, int) else v) for k, v in F.seq])
        sys.exit()
    import time
    t0 = time.time()
    M = Match(psx, pc)
    print('seeds', len(M.seeds), '%.1f s' % (time.time() - t0))
    M.run(lambda s: print(s, '%.1f s' % (time.time() - t0), flush=True))
    n, k = collections.Counter(), collections.Counter()
    for f in codemap.load():
        g = 'library' if f.lib else rom.BY[f.seg].group if rom.BY[f.seg].group == 'magic' else f.seg
        n[g] += 1
        k[g] += (f.seg, f.va) in M.pair
    for g in n:
        print('%-10s %5d of %5d' % (g, k[g], n[g]))
    write(M)
