#!/usr/bin/env python3
"""Certify the C written for the original's hand-written assembly: run both on the same input and compare.

    python3 psx/tools/behave.py [NAME...]    all routines tagged @behaves, or these
        --cases N      random cases for each routine (3000)
        --seed N       other random cases
        --cover        also list the branches, of the original and of ours, that no case takes both ways

psx/tools/behave/tests.py makes the cases, psx/tools/behave/run.c runs the words of both sides as the console does, with
the geometry processor worked out in full. Our routines are compiled as grade.py compiles them and lie beside the
original's program, which both sides share; a routine that is written in C calls the ones of the same program that are too.
What a case compares: every byte of the memory but the stack the routine has given back, the fast RAM, the result, the
saved registers, the stack, and the matrices and settings of the geometry processor. A case in which the original itself
does not come to an end is left out and counted.

FF7_RELEASE=jp does the same with the Japanese release.

Results go to build/psx/behave.csv (build/psx-jp), with the digest of each source, so that progress.py knows when one is old."""
import collections
import csv
import ctypes
import hashlib
import multiprocessing
import os
import random
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, 'behave'), os.path.join(HERE, 'lift')]
import grade  # noqa: E402
import mips  # noqa: E402
import rom  # noqa: E402
import same  # noqa: E402
import sym  # noqa: E402

RESULT = os.path.join(rom.BUILD, 'behave.csv')
WORK = os.path.join(rom.BUILD, 'behave')
RAM, FAST, FAST_SIZE = 0x80000000, 0x1F800000, 0x400
REAL = 0x200000                                          # the console's own memory; ours lies behind it
OURS, LITERALS = 0x80400000, 0x80600000
WORDS = 0x200000                                         # of the runner's memory
DATA, DATA_END = 0x80110000, 0x801E0000                  # what no program under test uses: the cases' own room
STACK = 0x801FE000
BACK = 0x90000000                                        # where a routine returns to
STEPS = 4000000
ENDS = 'returned', 'ran on', 'trap', 'no memory', 'not aligned', 'unknown instruction'
SHOWN = 6


class Cpu(ctypes.Structure):
    _fields_ = [('r', ctypes.c_uint32 * 32), ('hi', ctypes.c_uint32), ('lo', ctypes.c_uint32), ('cop', ctypes.c_uint32 * 64)] + [
        (n, ctypes.c_uint32) for n in ('pc', 'end', 'at', 'bad', 'steps', 'calls')] + [('call', ctypes.c_uint32 * 6 * 256)]


def runner():
    """run.c, compiled for this computer"""
    src, out = os.path.join(HERE, 'behave', 'run.c'), os.path.join(WORK, 'run.dylib')
    os.makedirs(WORK, exist_ok=True)
    if not os.path.exists(out) or os.path.getmtime(out) < os.path.getmtime(src):
        subprocess.run(['cc', '-O2', '-shared', '-fPIC', '-o', out + '.new', src], check=True)
        os.replace(out + '.new', out)
    return out


def digest(path):
    return hashlib.sha256(open(path, 'rb').read()).hexdigest()[:16]


def tagged():
    """-> {segment: {path: {name: address}}} of what is tagged @behaves"""
    out = {}
    for p in grade.sources():
        for _, s, a, n in grade.places(open(p, encoding='utf-8').read(), ('behaves',)):
            out.setdefault(s, {}).setdefault(p, {})[n] = a
    return out


class Program:
    """a program in the runner's memory, and our routines beside it"""

    def __init__(self, seg, files, lib):
        self.seg, self.lib, self.table = seg, lib, sym.table()
        self.theirs = {n: a for f in files.values() for n, a in f.items()}
        self.ram = bytearray(4 * WORDS)
        for s in reversed(rom.BY[seg].sees):
            b = rom.BY[s]
            self.ram[b.va - RAM:b.va - RAM + len(b.data)] = b.data
        random.seed(seg)
        self.ram[DATA - RAM:DATA_END - RAM] = random.randbytes(DATA_END - DATA)
        self.ours, self.size, self.errors = {}, {}, []
        objs, at, lit = [], OURS, LITERALS
        for p, f in files.items():
            obj, err = grade.compile_c(p, grade.tags(p))
            if err:
                self.errors.append('%s: %s' % (os.path.relpath(p, rom.ROOT), err))
                continue
            objs.append((p, obj))
            for n, (s, e) in obj.functions().items():
                if n in f:
                    self.ours[n], self.size[n] = at, e - s
                    at += e - s + 31 & ~15
        for p, obj in objs:
            where = {n: a for _, a, n in grade.tags(p)}
            where.update(self.ours)
            same.OWN = lit
            own = same.Own(obj, seg, where)
            for n in files[p]:
                ws = own.words(n)
                self.ram[self.ours[n] - RAM:self.ours[n] - RAM + 4 * len(ws)] = struct.pack('<%dI' % len(ws), *ws)
            for a, d in own.data.items():
                self.ram[a - RAM:a - RAM + len(d)] = d
                lit = max(lit, a + len(d) + 31 & ~15)
            self.errors += ['%s: %s' % (os.path.relpath(p, rom.ROOT), x) for x in dict.fromkeys(own.notes)]
        self.base = bytes(self.ram)
        self.a, self.b = (ctypes.create_string_buffer(self.base, 4 * WORDS) for _ in 'ab')
        self.seen = (ctypes.c_uint8 * WORDS)()

    def address(self, name):
        a = self.table.resolve(self.seg, name)
        if a is None:
            raise SystemExit('behave: %s has no address in %s' % (name, self.seg))
        return a

    def length(self, name):
        return grade.codemap.get(self.seg, self.theirs[name]).size


class Case:
    """the state a routine starts from. A test fills it in."""

    def __init__(self, prog, rng):
        self.prog, self.rng, self.at = prog, rng, DATA + 16 * rng.randrange(64)
        self.pokes, self.fast = [], bytearray(rng.randbytes(FAST_SIZE))
        self.cop = [rng.getrandbits(32) for _ in range(64)]
        self.args, self.stack = [], []
        self.regs, self.regs_a, self.regs_b = {}, {}, {}  # registers of both sides, of the original, of ours
        self.result = False                              # the mask of the result that counts
        self.skip = []                                   # (from, to): memory that may differ, with the reason in the test
        self.noted = {}                                  # routines that are not run -> how many of their arguments are compared
        self.more = 0                                    # how often the routine is called again
        self.again = None                                # what the caller does in between, given the memory of one side
        self.loose = ()                                  # registers that are not compared
        self.halts = False                               # it ends with a break and not with a return

    def room(self, n, align=4):
        self.at = self.at + align - 1 & -align
        a, self.at = self.at, self.at + n + 4 * self.rng.randrange(4)
        if self.at > DATA_END:
            raise SystemExit('behave: a case is too large')
        return a

    def poke(self, a, data):
        if FAST <= a < FAST + FAST_SIZE:
            self.fast[a - FAST:a - FAST + len(data)] = data
        else:
            self.pokes.append((a - RAM, bytes(data)))
        return a

    def put(self, data, align=4):
        return self.poke(self.room(len(data), align), data)

    def word(self, a, v):
        return self.poke(a, struct.pack('<I', v & 0xFFFFFFFF))

    def var(self, name, data):
        return self.poke(self.prog.address(name), data if isinstance(data, bytes) else struct.pack('<I', data & 0xFFFFFFFF))


def call(prog, case, ours, name, mem):
    """runs one side -> (the processor afterwards, its fast RAM)"""
    c, rng = Cpu(), random.Random(case.junk)
    fast = ctypes.create_string_buffer(bytes(case.fast), FAST_SIZE)
    for k in range(32):
        c.r[k] = rng.getrandbits(32)
    c.r[0], c.r[28], c.r[29], c.r[31] = 0, grade.GP, STACK, BACK
    for k, v in enumerate(case.args[:4]):
        c.r[4 + k] = v & 0xFFFFFFFF
    for k, v in {**case.regs, **(case.regs_b if ours else case.regs_a)}.items():
        c.r[k] = v & 0xFFFFFFFF
    c.cop[:] = case.cop
    c.hi, c.lo = rng.getrandbits(32), rng.getrandbits(32)
    ctypes.memmove(mem, prog.base, REAL)
    base = ctypes.addressof(mem)
    for a, d in case.pokes + [(STACK - RAM + 16 + 4 * k, struct.pack('<I', v & 0xFFFFFFFF)) for k, v in enumerate(case.args[4:])]:
        ctypes.memmove(base + a, d, len(d))
    start = prog.ours[name] if ours else prog.theirs[name]
    noted = (ctypes.c_uint32 * max(len(case.noted), 1))(*(case.noted or [0]))
    keep, out = [c.r[k] for k in range(32)], []
    for turn in range(case.more + 1):
        if turn:
            if not case.again(base, turn, c.r[2]):
                break
            for k in (4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31):
                c.r[k] = keep[k]
        c.pc = start
        prog.lib.run(ctypes.byref(c), mem, fast, ctypes.c_uint32(BACK), ctypes.c_uint32(STEPS), noted, ctypes.c_uint32(len(case.noted)),
                     ctypes.c_uint32(RAM), ctypes.c_uint32(WORDS), prog.seen)
        out.append((c.end, c.r[2], [tuple(c.call[k][:1 + case.noted[c.call[k][0]]]) for k in range(min(c.calls, 256))]))
        if c.end:
            break
    return c, fast, out


def compare(prog, case, name):
    """-> None when the case says nothing, '' when both sides agree, or what differs"""
    x, fx, ox = call(prog, case, False, name, prog.a)
    if x.end and not (case.halts and x.end == 2):
        return None
    y, fy, oy = call(prog, case, True, name, prog.b)
    if x.end != y.end:
        return 'ours: %s at %08X (%08X), the original: %s' % (ENDS[y.end], y.at, y.bad, ENDS[x.end])
    if len(ox) != len(oy):
        return 'called %d times for %d' % (len(oy), len(ox))
    if case.result:
        for k, (p, q) in enumerate(zip(ox, oy)):
            if (p[1] ^ q[1]) & case.result:
                return 'the result is %X for %X%s' % (q[1], p[1], ' in call %d' % k if k else '')
    for p, q in zip(ox, oy):
        if p[2] != q[2]:
            return 'its calls are %s for %s' % tuple(['; '.join('%X(%s)' % (c[0], ', '.join('%X' % v for v in c[1:])) for c in z[2]) for z in (q, p)])
    for k in (16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30):
        if x.r[k] != y.r[k] and k not in case.loose:
            return '$%d is %X for %X' % (k, y.r[k], x.r[k])
    for k in range(32, 63):
        if x.cop[k] != y.cop[k]:
            return 'setting %d of the geometry processor is %X for %X' % (k - 32, y.cop[k], x.cop[k])
    u = ctypes.c_uint32
    k = prog.lib.differs(fx, fy, u(0), u(FAST_SIZE))
    if k < FAST_SIZE:
        k &= ~3
        return 'the fast RAM at %03X is %s for %s' % (k, fy.raw[k:k + 4][::-1].hex(), fx.raw[k:k + 4][::-1].hex())
    at = 0x100
    for lo, hi in sorted(case.skip + [(STACK - 0x4000, STACK + 16), (RAM + REAL, 0)]):
        k = prog.lib.differs(prog.a, prog.b, u(at), u(lo - RAM))
        if k < lo - RAM:
            k &= ~3
            return 'memory at %08X is %s for %s' % (RAM + k, bytes(prog.b[k:k + 4])[::-1].hex(), bytes(prog.a[k:k + 4])[::-1].hex())
        at = hi - RAM
    return ''


def job(x):
    try:
        return cases_of(x)
    except (Exception, SystemExit) as e:                 # a worker that ends would leave the pool waiting
        return x[0], x[2], x[3], 0, ['the test itself fails: %s: %s' % (type(e).__name__, e)], {}


def cases_of(x):
    """all cases of the routines of one program that one test covers"""
    seg, files, name, cases, seed = x
    import tests
    lib = ctypes.CDLL(runner())
    lib.differs.restype = ctypes.c_uint32
    prog = Program(seg, files, lib)
    if prog.errors:
        return seg, name, cases, 0, ['it does not link: ' + '; '.join(prog.errors[:3])], {}
    wrong, left, full = [], 0, 0
    for k in range(cases):
        case = Case(prog, random.Random('%s %d %d' % (name, seed, k)))
        case.junk = '%s %d %d' % (name, seed, k)
        tests.TESTS[name](case, case.rng)
        e = compare(prog, case, name)
        if e is None:
            left += 1
        elif e:
            wrong.append('case %d: %s' % (k, e))
            if len(wrong) >= SHOWN:
                break
    return seg, name, cases, left, wrong, {'theirs': cover(prog, prog.theirs, False), 'ours': cover(prog, prog.ours, True)}


def cover(prog, where, ours):
    """{routine: (words that ran, words, [branches taken one way only])}"""
    out = {}
    for n, a in where.items():
        size = prog.size[n] if ours else prog.length(n)
        k = (a - RAM) // 4
        ws = struct.unpack_from('<%dI' % (size // 4), prog.base, a - RAM)
        s = prog.seen[k:k + size // 4]
        if not any(s):
            continue
        ins = [mips.decode(w, a + 4 * q) for q, w in enumerate(ws)]
        half = [(4 * q, 'taken' if s[q] & 2 else 'not taken' if s[q] & 4 else 'reached') for q, i in enumerate(ins)
                if i.kind == 'branch' and i.m != 'b' and s[q] & 6 != 6 and i.w not in (0x04010000, 0x10000000)]
        out[n] = sum(1 for z in s if z), len(ws), half
    return out


def main():
    a, cases, seed = sys.argv[1:], 3000, 1
    show = '--cover' in a
    a = [x for x in a if x != '--cover']
    for f in ('--cases', '--seed'):
        if f in a:
            k = a.index(f)
            v = int(a[k + 1])
            del a[k:k + 2]
            cases, seed = (v, seed) if f == '--cases' else (cases, v)
    import tests
    runner()
    todo, covers, all_ = [], {}, tagged()
    for seg, files in all_.items():
        for p, f in files.items():
            for n in f:
                t = n if n in tests.TESTS else tests.THROUGH.get(n)
                if t is None:
                    raise SystemExit('behave: %s has no test' % n)
                covers[seg, n] = t
        names = {covers[seg, n] for f in files.values() for n in f if not a or n in a}
        todo += [(seg, files, n, cases, seed) for n in sorted(names)]
    todo.sort(key=lambda x: -tests.SLOW.get(x[2], 1))
    done, seen = {}, collections.defaultdict(dict)
    with multiprocessing.get_context('fork').Pool(min(6, os.cpu_count() or 1)) as pool:
        for seg, n, c, left, wrong, cov in pool.imap_unordered(job, todo):
            done[seg, n] = c, left, wrong
            for side, d in cov.items():
                for r, (ran, size, half) in d.items():
                    k = seen[seg, r].setdefault(side, [0, size, None])
                    k[0] = max(k[0], ran)
                    k[2] = half if k[2] is None else [h for h in k[2] if h[0] in {x[0] for x in half}]
    rows, bad = [], 0
    for seg, files in sorted(all_.items()):
        for p, f in sorted(files.items()):
            for n, va in f.items():
                if (seg, covers[seg, n]) not in done:
                    continue
                c, left, wrong = done[seg, covers[seg, n]]
                share = seen.get((seg, n), {}).get('theirs', [0, 1])
                status = 'DIFF' if wrong else 'NOT RUN' if not share[0] or left * 2 > c else 'SAME'
                bad += status != 'SAME'
                rows.append(dict(segment=seg, address='%08X' % va, name=n, file=os.path.relpath(p, rom.ROOT), status=status, cases=c - left,
                                 ran='%d%%' % (100 * share[0] // share[1]), sha=digest(p)))
                print('%-8s %08X %-30s %-7s %d cases, %d left out, %d%% of the original ran' % (seg, va, n, status, c, left, 100 * share[0] // share[1]))
                for e in wrong if covers[seg, n] == n else []:
                    print('    ' + e)
                for side in ('theirs', 'ours') if show else ():
                    q = seen.get((seg, n), {}).get(side)
                    if q and q[2]:
                        print('    %s: branches with one way only: %s' % (side, ', '.join('+%X %s' % h for h in q[2])))
    keep = []
    if a and os.path.exists(RESULT):
        new = {(r['segment'], r['address']) for r in rows}
        keep = [r for r in csv.DictReader(open(RESULT, newline='')) if (r['segment'], r['address']) not in new]
    with open(RESULT, 'w', newline='') as fh:
        w = csv.DictWriter(fh, ['segment', 'address', 'name', 'file', 'status', 'cases', 'ran', 'sha'], lineterminator='\n')
        w.writeheader()
        w.writerows(sorted(keep + rows, key=lambda r: (r['segment'], r['address'])))
    print('%d routines behave as the original, %d do not' % (len(rows) - bad, bad))
    return int(bad > 0)


if __name__ == '__main__':
    sys.exit(main())
