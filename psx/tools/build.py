#!/usr/bin/env python3
"""Rebuild every program from the C and the assembly, and compare it with the original.

    python3 psx/tools/build.py                build all, compare, print the result
    python3 psx/tools/build.py SEGMENT...     these programs only
    python3 psx/tools/build.py --asm          leave the C out: all from the assembly
    python3 psx/tools/build.py --plant        change one operand of each kind of source in a copy; the
                                              comparison must notice each

A routine that build/psx/grade.csv calls EXACT is compiled again and put in from its C. All other
routines, the jump tables and the data come from psx/asm (asmgen.py). Each file goes through
llvm-mc; every piece is put at the address its header line gives, and every relocation is worked out
here: against the labels of the program first, then the programs it is loaded beside, then the names
of psx/config. A string or a table the C has without a name is taken to lie where the original has it,
and must hold the same.

The programs go to build/psx/image/ and the result to build/psx/image.json, which progress.py reads.
Exit 0 only when every program is whole and no byte differs. The programs are compared as they are in
memory, unpacked; the executable without its 2048 bytes of header.

FF7_RELEASE=jp does the same with the Japanese release: psx/asm-jp and build/psx-jp.
"""
import collections
import csv
import json
import multiprocessing
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asmgen  # noqa: E402
import codemap  # noqa: E402
import grade  # noqa: E402
import rom  # noqa: E402
import sym  # noqa: E402

JOBS = 4
HEAD = re.compile(r'^# @(routine|behaves|library|unfiled|table|data) (\w+) ([0-9A-F]{8}) (\w+)', re.M)
LABEL = re.compile(r'^L_([0-9A-F]{8})$')
R_32, R_26, R_HI16, R_LO16, R_GPREL16, R_PC16 = 2, 4, 5, 6, 7, 10
OUT = os.path.join(rom.BUILD, 'image')


class Failed(Exception):
    pass


def assemble(path, text=None):
    with tempfile.TemporaryDirectory(prefix='ff7psx') as d:
        o = os.path.join(d, 'x.o')
        if text is not None:
            path = os.path.join(d, 'x.s')
            open(path, 'w', encoding='utf-8').write(text)
        p = subprocess.run(asmgen.MC + ['-I', rom.ROOT, '-o', o, path], capture_output=True, text=True, cwd=rom.ROOT)
        if p.returncode or p.stderr:
            raise Failed((p.stderr or 'llvm-mc failed on ' + path)[:800])
        return grade.Obj(open(o, 'rb').read())


class Asm:
    """the assembly of one program"""

    def __init__(self, seg, change=None):
        self.seg, self.t = seg, sym.table()
        self.objs, self.heads, self.kind = [], {}, {}
        d = os.path.join(rom.ASM, seg)
        for n in sorted(os.listdir(d)) if os.path.isdir(d) else []:
            if not n.endswith('.s'):
                continue
            text = open(os.path.join(d, n), encoding='utf-8').read()
            if change:
                text = change(text)
            for kind, s, va, name in HEAD.findall(text):
                if s != seg or name in self.heads:
                    raise Failed('%s/%s: %s stands twice, or is of another program' % (seg, n, name))
                self.heads[name], self.kind[name] = int(va, 16), kind
            self.objs.append((seg + '/' + n, assemble(os.path.join(d, n), text)))
        self.place, self.where = {}, {}
        for n, (file, o) in enumerate(self.objs):
            for k, s in enumerate(o.secs):
                m = re.match(r'\.(?:text|rodata|data)\.(\w+)$', s['name'])
                if m and s['type'] == 1:
                    if m.group(1) not in self.heads:
                        raise Failed('%s: %s has no header line with its address' % (file, m.group(1)))
                    self.place[n, k] = self.heads[m.group(1)]
            for s in o.syms:
                if s['name'] and s['type'] != 3 and (n, s['sec']) in self.place:
                    if s['name'] in self.where:
                        raise Failed('%s: %s is defined twice' % (file, s['name']))
                    self.where[s['name']] = self.place[n, s['sec']] + s['value']

    def address(self, n, s):
        if s['sec']:
            return self.place[n, s['sec']] + s['value']
        v = self.where.get(s['name'])
        m = sym.TOKEN.match(s['name'])
        if v is None and m:
            v = int(m.group(1), 16)                  # asmgen.py's tokens say the address in this release
        if v is None:
            v = self.t.resolve(self.seg, s['name'])
        if v is None:
            m = LABEL.match(s['name'])
            v = m and int(m.group(1), 16)
        if v is None:
            raise Failed('%s: no address for %s; run psx/tools/asmgen.py' % (self.objs[n][0], s['name']))
        return v

    def pieces(self, skip=()):
        """-> [(address, bytes, name, file)], relocated; skip: addresses of routines the C gives"""
        out = []
        for (n, k), base in self.place.items():
            file, o = self.objs[n]
            s = o.secs[k]
            if base in skip and s['name'].startswith('.text.'):
                continue
            b = bytearray(o.d[s['off']:s['off'] + s['size']])
            rel = o.rels.get(k, [])
            for j, (off, kind, y) in enumerate(rel):
                w, = struct.unpack_from('<I', b, off)
                to = self.address(n, o.syms[y])
                if kind == R_32:
                    w = (w + to) & 0xffffffff
                elif kind == R_26:
                    w = w & 0xfc000000 | (((w & 0x3ffffff) << 2) + to >> 2) & 0x3ffffff
                elif kind in (R_LO16, R_GPREL16):
                    w = w & 0xffff0000 | (w + to - (grade.GP if kind == R_GPREL16 else 0)) & 0xffff
                elif kind == R_HI16:                 # asmgen.py gives names without offsets, so there is nothing to add
                    if w & 0xffff:
                        raise Failed('%s: %%hi(%s) with an offset' % (file, o.syms[y]['name']))
                    w |= (to + 0x8000 >> 16) & 0xffff
                elif kind == R_PC16:
                    w = w & 0xffff0000 | (rom.s16(w & 0xffff) + (to - base - off >> 2)) & 0xffff
                else:
                    raise Failed('%s: relocation type %d' % (file, kind))
                struct.pack_into('<I', b, off, w)
            out.append((base, bytes(b), s['name'].split('.', 2)[2], file))
        return out


def from_c(job):
    """(C file, addresses that are exact) -> (segment, [(address, bytes, name, file)], notes)"""
    rel, want, planted = job
    path = os.path.join(rom.ROOT, rel)
    try:
        tg = grade.tags(path)
        seg = tg[0][0]
        o, err = grade.compile_c(path, tg)
        if o is None:
            return None, [], ['%s: %s' % (rel, err.split('\n')[0])]
        g, out, notes = grade.Grader(o, seg, {n: a for _, a, n in tg}), [], []
        for _, a, n in tg:
            f = codemap.get(seg, a)
            if a not in want or f is None:
                continue
            if n not in g.fn:
                notes.append('%s: %s is not in the file any more' % (rel, n))
                continue
            ws, said = g.resolve(n, grade.trim(i.w for i in f.ins))
            notes += ['%s: %s: %s' % (rel, n, x) for x in said]
            if planted:
                ws[0] ^= 8
                planted = False
            if len(ws) * 4 == f.size + 4 and ws[-2:] == [0x03e00008, 0] and f.end == rom.BY[seg].va + len(rom.BY[seg].data):
                ws = ws[:-1]                          # the original's file ends in front of its last, empty slot (batres)
            out.append((a, struct.pack('<%dI' % len(ws), *ws).ljust(f.size, b'\0'), n, rel))
        return seg, out, notes
    except (OSError, IndexError, KeyError, struct.error) as e:
        return None, [], ['%s: %s %s' % (rel, type(e).__name__, e)]


def link(job):
    """-> what came of one program"""
    seg, c, change = job
    s = rom.BY[seg]
    r = dict(segment=seg, size=len(s.data), diff=len(s.data), c=0, c_routines=0, asm=0, data=0, words=0, error='', bad=[])
    try:
        a = Asm(seg, change)
        got = a.pieces({x[0] for x in c})
    except Failed as e:
        r['error'] = str(e)
        return r
    image, at = bytearray(), s.va
    for va, b, name, file in sorted(got + c, key=lambda x: x[0]):
        if va != at:
            r['error'] = r['error'] or '%s at %08X, but the one before ends at %08X' % (name, va, at)
            if va < at:
                break
            image += b'\0' * (va - at)
        image += b
        at = va + len(b)
        if file.endswith('.c'):
            r['c'], r['c_routines'] = r['c'] + len(b), r['c_routines'] + 1
        else:
            r['data' if a.kind[name] == 'data' else 'asm'] += len(b)
        d = s.data[va - s.va:va - s.va + len(b)]
        if b != d:
            r['bad'].append((name, file, sum(x != y for x, y in zip(b, d)) + abs(len(b) - len(d))))
    if bytes(image) == s.data:
        r['diff'] = 0
    else:
        r['diff'] = sum(x != y for x, y in zip(image, s.data)) + abs(len(image) - len(s.data))
        if len(image) != len(s.data) and not r['error']:
            r['error'] = 'it is %d bytes long, not %d' % (len(image), len(s.data))
    if not change:
        with open(os.path.join(OUT, seg + '.bin'), 'wb') as f:
            f.write(image)
    return r


def exact():
    """{C file: addresses the grade calls exact}"""
    out = collections.OrderedDict()
    if os.path.exists(grade.RESULT):
        for r in csv.DictReader(open(grade.RESULT, encoding='utf-8')):
            if r['status'] == 'EXACT':
                out.setdefault(r['file'], set()).add(int(r['address'], 16))
    return out


def plant_asm(text):
    """one operand of the first routine changed"""
    m = re.search(r'^( +addiu \$sp, \$sp, -0x)([0-9A-F]+)$', text, re.M)
    return text[:m.start(2)] + '%X' % (int(m.group(2), 16) + 8) + text[m.end(2):] if m else text


def plant(pool, files):
    ok = True
    for seg in ('batres', 'main'):
        r = pool.apply(link, ((seg, [], plant_asm),))
        ok &= r['diff'] > 0
        print('a changed operand in the assembly of %s: %d bytes differ, %s' % (seg, r['diff'], 'noticed' if r['diff'] else 'NOT NOTICED'))
    for rel, want in list(files.items())[:1]:
        seg, got, notes = pool.apply(from_c, ((rel, want, True),))
        r = pool.apply(link, ((seg, got, None),))
        ok &= r['diff'] > 0
        print('a changed bit in %s: %d bytes differ, %s' % (rel, r['diff'], 'noticed' if r['diff'] else 'NOT NOTICED'))
    return not ok


def main():
    a = sys.argv[1:]
    segs = [x for x in a if x in rom.BY]
    odd = [x for x in a if x not in rom.BY and x not in ('--asm', '--plant')]
    if odd:
        raise SystemExit('build: no such program: ' + ' '.join(odd))
    if not os.path.isdir(rom.ASM):
        raise SystemExit('build: no assembly; run psx/tools/asmgen.py')
    os.makedirs(OUT, exist_ok=True)
    codemap.load()
    sym.table()
    files = {} if '--asm' in a else exact()
    c, notes = collections.defaultdict(list), []
    with multiprocessing.get_context('fork').Pool(JOBS) as pool:
        if '--plant' in a:
            return plant(pool, files)
        for seg, got, n in pool.imap(from_c, [(f, w, False) for f, w in files.items()], chunksize=2):
            c[seg] += got
            notes += n
        res = pool.map(link, [(s.name, c[s.name], None) for s in rom.SEGS if not segs or s.name in segs], chunksize=4)
    for x in notes[:20]:
        print('from the C:', x)
    bad = [r for r in res if r['diff'] or r['error']]
    print('%-10s %11s %11s %11s %11s %9s' % ('program', 'bytes', 'from C', 'assembly', 'data as is', 'differing'))
    rows, rest = [r for r in res if rom.BY[r['segment']].group != 'magic'], [r for r in res if rom.BY[r['segment']].group == 'magic']
    line = lambda n, l: print('%-10s %11s %11s %11s %11s %9s' % ((n,) + tuple(format(sum(r[k] for r in l), ',') for k in ('size', 'c', 'asm', 'data', 'diff'))))
    for r in rows + [r for r in rest if r in bad]:
        line(r['segment'], [r])
    if rest:
        line('magic %d' % len(rest), rest)
    line('all', res)
    for r in bad:
        for x in ([r['error']] if r['error'] else []) + ['%s in %s: %d bytes' % x for x in r['bad'][:5]]:
            print('%s: %s' % (r['segment'], x))
    print('%d programs, %d identical; %d routines from the C; differing bytes: %s' % (
        len(res), len(res) - len(bad), sum(r['c_routines'] for r in res), format(sum(r['diff'] for r in res), ',')))
    if not segs:
        json.dump({'segments': {r['segment']: dict(diff=r['diff'], error=r['error'], c=r['c'], asm=r['asm'], data=r['data']) for r in res}},
                  open(os.path.join(rom.BUILD, 'image.json'), 'w'), indent=0)
    return bool(bad or notes)


if __name__ == '__main__':
    sys.exit(main())
