#!/usr/bin/env python3
"""The static code map: every routine of every program on the disc.

    python3 psx/tools/codemap.py             write psx/config/functions.csv, print a summary
    python3 psx/tools/codemap.py --check     rebuild it and compare with the committed file

A program has its literals and jump tables first, then its code, then its data.
Code is what can be followed: a routine starts at a call's target or right
behind the end of the one before, runs until no branch or jump table of its own
reaches further, and holds only instructions the R3000 and the GTE have.

load() gives the map to the other tools, cached under build/ by the hash of
the files it comes from.
"""
import collections
import csv
import functools
import hashlib
import multiprocessing
import os
import pickle
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mips  # noqa: E402
import rom  # noqa: E402

BAD = {'.word', 'ld', 'sd', 'ldl', 'ldr', 'sdl', 'sdr', 'll', 'sc', 'lwu', 'cache', 'sync', 'teq', 'daddi', 'daddiu', 'eret',
       'beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'lwc1', 'swc1', 'ldc1', 'sdc1', 'tlbr', 'tlbwi', 'tlbwr', 'tlbp'}

# Reads as a routine of two instructions, but is an entry of the table by which Sony's movie decoder unpacks: DecDCTvlc
# loads the table's address, and nothing calls the place.
NO_CODE = {('main', {'us': 0x80062518, 'jp': 0x80062368}[rom.RELEASE])}


class Func:
    """seg, va, size (bytes), ins (decoded when first asked for), refs {index: address} for each low half that completes an
    address, his {index: address} for the lui of each, tables [(jr index, table address, [targets])],
    calls [address], lib (Sony's library)."""

    @functools.cached_property
    def ins(self):
        return [mips.decode(w, self.va + 4 * k) for k, w in enumerate(rom.BY[self.seg].words(self.va, self.size // 4))]

    def __getstate__(self):
        return {k: v for k, v in self.__dict__.items() if k != 'ins'}


def bad(i):
    if i.m in BAD or i.m.startswith(('d', 'c.', 'bc1')) and i.m not in ('div', 'divu') or '.' in i.m:
        return True
    if i.m in mips.WIDTH and i.rs == 0:              # no program here reads memory by a bare small address
        return not 0 <= i.imm < 0x400
    return i.m in ('mtc1', 'mfc1', 'cfc1', 'ctc1')


class Prog:
    def __init__(self, s):
        self.s = s
        self.w = s.words(s.va, len(s.data) // 4)
        self._ins = {}

    def at(self, a):
        """the instruction at a, decoded when it is first asked for"""
        i = self._ins.get(a)
        if i is None:
            k = (a - self.s.va) >> 2
            if a & 3 or not 0 <= k < len(self.w):
                return None
            i = self._ins[a] = mips.decode(self.w[k], a)
        return i

    def table(self, a, start):
        """the jump table behind the jr at a -> (address, [targets]) or None"""
        r, low, base = self.at(a).rs, None, None
        n = None
        val = {}
        for x in range(max(start, a - 100), a, 4):   # follow the few registers that matter, in a straight line
            i = self.at(x)
            if i.m == 'sltiu':
                n = i.uimm
            if i.m == 'lui':
                val[i.rt] = i.uimm << 16
            elif i.m == 'addiu' and i.rs in val:
                val[i.rt] = val[i.rs] + i.imm & 0xffffffff
            elif i.m == 'addu' and (i.rs in val) != (i.rt in val):
                val[i.rd] = val.get(i.rs, val.get(i.rt))
            elif i.m == 'lw':
                if i.rt == r and i.rs in val:
                    base = val[i.rs] + i.imm & 0xffffffff
                val.pop(i.rt, None)
        if base is None or not self.s.holds(base):
            return None
        out = []
        while (n is None or len(out) < n) and self.s.holds(base + 4 * len(out)):
            t = self.s.word(base + 4 * len(out))
            if t & 3 or not self.s.holds(t) or abs(t - a) > 0x8000:
                break
            out.append(t)
        return (base, out) if out else None

    def follow(self, a, calls):
        """a routine that starts at a -> (end, tables) or None when it is not code"""
        far, x, tables, first = a, a, [], self.at(a)
        if first is None or first.w == 0:
            return None
        while True:
            i = self.at(x)
            if i is None or bad(i):
                return None
            if x > a and x in calls and x > far:
                return x, tables                     # falls into the next one
            if i.kind == 'branch' or i.m == 'j':
                t = i.target
                if not self.s.holds(t):
                    if i.kind == 'branch' or rom.where(self.s.name, t) is None:
                        return None
                elif t >= a and (i.kind == 'branch' or t not in calls and t - x < 0x8000):
                    far = max(far, t)
            if i.m == 'jr' and i.rs != 31:
                t = self.table(x, a)
                if t:
                    tables.append((x, *t))
                    far = max([far] + t[1])
            if (i.m in ('jr', 'j') or i.m == 'b') and far <= x + 4:
                d = self.at(x + 4)
                if d is None and x + 4 == self.s.end:    # the file stops in front of the last slot, which is empty
                    return x + 4, tables
                if d is None or bad(d):
                    return None
                return x + 8, tables
            if i.m == 'break' and far <= x and i.args and i.args[0] == '0':
                return x + 4, tables
            x += 4

    def functions(self, calls):
        """-> [(start, end, tables)]. Candidates are call targets, words that make a stack frame, a
        return that stands alone, and whatever follows a routine."""
        va = self.s.va
        if self.w[:8] == [0x1000, 0, 0x1000, 0, 0x1000, 0, 0, 0]:
            va += 32                                 # a unit matrix stands in front of the code
        cand = sorted(calls | {self.s.va + 4 * k for k, w in enumerate(self.w) if w & 0xffff8000 == 0x27bd8000 or w == 0x03e00008})
        out, done = [], va
        for c in cand:
            if c < done:
                continue
            ret = self.at(c).w == 0x03e00008
            a = done if out and c - done < 0x400 else c
            if ret and not out:                      # leaf routines in front of the first frame
                a = max(va, c - 0x200)
            elif not out:                            # what the compiler moved in front of the first frame
                k = c
                while k > va and self.at(k - 4).w >> 26 in (9, 13, 15, 32, 33, 35, 36, 37, 40, 41, 43):
                    k -= 4
                a = next((x for x in range(k, c, 4) if self.at(x).m == 'lui'), c)
            while a <= c or out and a == out[-1][1]:
                r = self.follow(a, calls) if a < self.s.end - 4 else None
                # `add` or a shift of register 0 at the start, and `jr zero` at the end are no compiler's: that is data
                if r and r[0] - a >= 8 and self.at(a).m != 'add' and not (self.at(a).m == 'sll' and self.at(a).rt == 0) and self.at(r[0] - 8).w != 8 and (a in calls or out and a == out[-1][1] or self.real(a, r[0])):
                    out.append((a, r[0], r[1]))
                    a = done = r[0]
                elif a > c:
                    break
                else:
                    a += 4
        whole = []
        for a, e, t in out:
            k = [self.at(x) for x in range(a, e, 4)]
            back = any(i.m == 'lw' and i.rs == 29 and i.rt == 31 for i in k[:12])
            if whole and whole[-1][1] == a and a not in calls and back and not any(i.m == 'addiu' and i.rt == i.rs == 29 and i.imm < 0 for i in k):
                a, _, u = whole.pop()                # the end of a routine that never gets there
                t = u + t
            whole.append((a, e, t))
        return whole

    def real(self, a, e):
        """does what nothing calls and nothing stands in front of look like a routine?"""
        k = [self.at(x) for x in range(a, e, 4)]
        if len(k) < 2:
            return False
        if k[0].m == 'addiu' and k[0].rt == k[0].rs == 29 and k[0].imm < 0:
            return True
        odd = sum(i.m in ('add', 'addi', 'sub', 'lwl', 'lwr', 'swl', 'swr', 'syscall', 'break', 'mthi', 'mtlo', 'lb') for i in k)
        return k[-2].m == 'jr' and odd * 4 <= len(k) and len(k) >= 2 and (len(k) > 3 or k[0].m == 'jr')


def _refs(f):
    """Follow lui values along the code, keeping a register's value into the blocks a branch enters, so
    a low half in a delay slot or past a branch pairs with its high half."""
    refs, his = {}, {}
    ins, base = f.ins, f.va
    idx = lambda t: (t - base) // 4 if base <= t < base + 4 * len(ins) else None
    state, cur, pend = {0: {}}, {}, None
    for k, i in enumerate(ins):
        if k in state:
            m = state[k]
            cur = dict(m) if cur is None else {r: v for r, v in cur.items() if m.get(r) == v} | {r: v for r, v in m.items() if r not in cur}
        elif cur is None:
            cur = {}
        w = None
        if i.m == 'lui':
            cur[i.rt] = (i.uimm << 16, k, True)
            w = -1
        elif i.m in mips.WIDTH or i.m == 'addiu':
            h = cur.get(i.rs)
            if h:
                a = (h[0] + i.imm) & 0xffffffff
                if 0x80010000 <= a < 0x80200000 or 0x1F800000 <= a < 0x1F802000:
                    refs[k] = a
                    his[h[1]] = a
            if i.m == 'addiu':
                w = i.rt
            elif i.kind == 'load' and i.m != 'lwc2':
                w = i.rt
        elif i.m == 'addu' and i.rs in cur and i.rs and i.rd == i.rs or i.m == 'addu' and i.rt in cur and i.rt and i.rd == i.rt:
            w = -1                                   # lui at; addu at,at,x; lw lo(at)
        elif i.w and i.kind not in ('branch', 'jump', 'ret', 'store', 'call') and i.m[0] not in 'mc' or i.m in ('mflo', 'mfhi', 'move', 'mfc0', 'mfc2', 'cfc2'):
            w = i.rd if i.w >> 26 == 0 else i.rt
        if w is not None and w >= 0:
            cur.pop(w, None)
        if pend is not None:                         # this was a delay slot
            t, stop, call = pend
            for x in t:
                j = idx(x)
                if j is not None and j > k - 1:
                    old = state.get(j)
                    state[j] = dict(cur) if old is None else {r: v for r, v in old.items() if cur.get(r) == v}
            if call:
                cur = {r: v for r, v in cur.items() if 16 <= r <= 23 or r == 30}
            pend = None
            if stop:
                cur = None
                if k + 1 not in state and k + 1 < len(ins):
                    state.setdefault(k + 1, {})
                continue
        if i.kind in ('branch', 'jump', 'call', 'ret'):
            t = [i.target] if i.kind == 'branch' or i.m == 'j' else []
            for q, _, tt in f.tables:
                if q == k:
                    t = tt
            pend = (t, i.m in ('b', 'j', 'jr'), i.kind == 'call')
    return refs, his


def library():
    p = os.path.join(rom.CONFIG, 'library_ranges.csv')
    return [(int(r['from'], 16), int(r['to'], 16)) for r in csv.DictReader(open(p))] if os.path.exists(p) else []


def one(name):
    s = rom.BY[name]
    p = Prog(s)
    calls = set()                                    # data can look like calls, so only the code's own count
    for _ in range(4):
        got = p.functions(calls)
        new = {i.target for a, e, _ in got for i in (p.at(x) for x in range(a, e, 4)) if i.m == 'jal' and s.holds(i.target)}
        if new == calls:
            break
        calls = new
    out, libs = [], library()
    for a, e, tables in got:
        if (name, a) in NO_CODE:
            continue
        f = Func()
        f.seg, f.va, f.end = name, a, e
        f.size = e - a
        f.tables = [((x - a) // 4, t, l) for x, t, l in tables]
        f.refs, f.his = _refs(f)
        f.calls = [i.target for i in f.ins if i.m == 'jal']
        f.lib = name == 'main' and any(x <= a < y for x, y in libs)
        out.append(f)
    return out


_segs, _all = {}, None


def _dir():
    lr = os.path.join(rom.CONFIG, 'library_ranges.csv')
    h = hashlib.sha1(b''.join(open(n, 'rb').read() for n in (os.path.abspath(__file__), mips.__file__, rom.__file__, lr) if os.path.exists(n))).hexdigest()[:12]
    return os.path.join(rom.BUILD, 'map-' + h)


def _make(name):
    p = os.path.join(_dir(), name + '.pkl')
    if not os.path.exists(p):
        Func.__module__ = 'codemap'
        sys.modules.setdefault('codemap', sys.modules[__name__])
        fs = one(name)
        os.makedirs(_dir(), exist_ok=True)
        with open(p + '.%d' % os.getpid(), 'wb') as h:
            pickle.dump(fs, h)
        os.replace(p + '.%d' % os.getpid(), p)
    return name


def of(name):
    """the routines of one segment, in order"""
    if name not in _segs:
        _make(name)
        sys.modules.setdefault('codemap', sys.modules[__name__])
        _segs[name] = pickle.load(open(os.path.join(_dir(), name + '.pkl'), 'rb'))
    return _segs[name]


def load():
    """the routines of the whole game"""
    global _all
    if _all is None:
        miss = [s.name for s in rom.SEGS if not os.path.exists(os.path.join(_dir(), s.name + '.pkl'))]
        if len(miss) > 4:
            with multiprocessing.get_context('fork').Pool(5) as pool:
                pool.map(_make, miss, chunksize=8)
        _all = [f for s in rom.SEGS for f in of(s.name)]
    return _all


_by = {}


def get(name, va):
    """-> the routine that starts at va in a segment, or None"""
    if name not in _by:
        _by[name] = {f.va: f for f in of(name)} if name in rom.BY else {}
    return _by[name].get(va)


def rows():
    return [[f.seg, '%08X' % f.va, str(f.size), 'library' if f.lib else 'game'] for f in load()]


if __name__ == '__main__':
    p = os.path.join(rom.CONFIG, 'functions.csv')
    r = [['segment', 'address', 'bytes', 'class']] + rows()
    if '--check' in sys.argv:
        ok = list(csv.reader(open(p))) == r
        print('functions.csv', 'agrees' if ok else 'DIFFERS')
        sys.exit(not ok)
    os.makedirs(rom.CONFIG, exist_ok=True)
    csv.writer(open(p, 'w', newline=''), lineterminator='\n').writerows(r)
    c = collections.defaultdict(lambda: [0, 0, 0, 0, 0])
    for f in load():
        for k in (rom.BY[f.seg].group if rom.BY[f.seg].group == 'magic' else f.seg, 'all'):
            v = c[k]
            v[0] += 1
            v[1] += f.size
            v[2] += f.lib and f.size
            v[3] += len(f.tables)
    for k, v in c.items():
        s = rom.BY.get(k)
        fs = [f for f in load() if f.seg == k]
        print('%-10s %5d routines %8d bytes, library %7d, tables %4d  %s' % (k, *v[:4], '%08X-%08X' % (fs[0].va, fs[-1].end) if fs else ''))
