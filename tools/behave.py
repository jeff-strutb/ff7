#!/usr/bin/env python3
"""Certify the C++ written for the original's hand-written assembly: run both on the same input and compare.

    python3 tools/behave.py [NAME...]      all functions of tools/behave/tests.h, or these
        --cases N      random cases for each function (3000)
        --seed N       other random cases
        --cover        also list the branches of our code that no case takes, and the comparisons (< for <= and so on)
                       that could be off by one without a case showing it

The compiled functions come from tools/grade.py's objects. They are linked against the original's own addresses and
loaded beside the original's image by tools/behave/run.cpp, which calls both. What a case compares: every byte of
the memory the function was given, the result, the saved registers, the stack and the floating point stack. Half of
the cases run with the floating point unit set to 53 bits, half with 24, the two settings the game runs with.
Results go to build/match/behave.csv, with the digest of each source, so that progress.py knows when one is old."""
import csv
import os
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import grade

HERE = os.path.join(grade.ROOT, 'tools', 'behave')
WORK = os.path.join(grade.OUT, 'behave')
RESULT = os.path.join(grade.OUT, 'behave.csv')
OURS = 0x20000000
COPIES = 0x24000000
BASE = 0x01800000                                       # of the runner, behind the original's image
LIMIT = 25
HELPERS = {}                                            # 64 bit arithmetic of the C runtime the game has no copy of: the runner's


def link(src, want, at):
    """lay out one object at an address -> (bytes, {va: (address, bytes of code)})"""
    text = grade.read(src)
    fns = grade.functions(text)
    g = grade.Grader(grade.Obj(open(grade.objects(src)[0], 'rb').read()), fns)
    o, home, blob = g.o, {}, bytearray()
    for i, (name, data, _) in enumerate(o.secs):
        if name.startswith(('.text', '.data', '.rdata', '.bss')):
            blob += bytes(-len(blob) % 16)
            home[i + 1] = at + len(blob)
            blob += data
    out = {}
    for f in fns:
        if f.va not in want or f not in g.where:
            continue
        sec, a, b, _ = g.where[f]
        out[f.va] = home[sec] + a, g.tables(sec, a, b) - a
        todo, seen = [(sec, a, b)], set()
        while todo:
            s, x, y = todo.pop()
            for off, (k, typ) in o.secs[s - 1][2].items():
                if not x <= off < y or (s, off) in seen:
                    continue
                seen.add((s, off))
                name, value, sect, _, cls = o.syms[k]
                here = home[s] + off
                add, = struct.unpack_from('<i', o.secs[s - 1][1], off)
                tagged = sect > 0 and o.code(sect) and cls != 6 and name[:1] not in '$.' and g.place(sect, value)
                known = grade.KNOWN.of(name) if cls != 6 and name[:1] not in '$.' else ()
                if tagged:
                    goes = tagged
                elif known:
                    goes = min(known)
                elif sect > 0:
                    goes = home[sect] + value
                    if not o.code(sect):
                        todo.append((sect, value, o.extent(sect, value)))
                    else:                               # a helper of the file, which has no tag
                        todo += [(sect, u, v) for q, u, v, _ in o.fns if q == sect and u == value and cls != 6]
                elif sect == -1:
                    goes = value
                elif name in HELPERS:
                    goes = HELPERS[name]
                else:
                    raise SystemExit('behave: %s in %s has no address' % (name, f.name))
                v = goes + add - (here + 4 if typ == grade.REL32 else 0)
                struct.pack_into('<I', blob, here - at, v & 0xffffffff)
    return bytes(blob), out


def build(tests, cover):
    """the image, our code and the runner -> path of the job file"""
    files = {}
    for p in grade.sources():
        for _, va, name in grade.TAG.findall(grade.read(p)):
            if name.split('::')[-1] in tests:
                files.setdefault(p, set()).add(int(va, 16))
    srcs = sorted(files)
    with ThreadPoolExecutor(6) as pool:
        for r in pool.map(grade.run, srcs):
            for e in r['errors']:
                print('%s: %s' % (r['file'], e))
    im, pieces, pairs, laid, at = grade.IMAGE, [], [], [], OURS
    top = max(a + n for a, n, *_ in im.secs)
    whole = bytearray(top - im.base)
    for a, n, raw, *_ in im.secs:
        whole[a - im.base:a - im.base + raw] = im.read(a, raw)
    pieces.append((im.base, len(whole), bytes(whole)))
    for p in srcs:
        blob, where = link(p, files[p], at)
        pieces.append((at, len(blob) + 16, blob))
        pairs += sorted((va, ours) for va, (ours, _) in where.items())
        laid.append((blob, at, where))
        at += (len(blob) + 0x1ffff) & ~0xffff
    marks, copies = [], bytearray()
    if cover:
        cs = grade.capstone().Cs(3, 4)
        spans = {va: (blob, at0, ours, n) for blob, at0, where in laid for va, (ours, n) in where.items()}
        for va, (blob, at0, ours, n) in spans.items():
            lines, spots = list(cs.disasm(blob[ours - at0:ours - at0 + n], ours)), set()
            for i, x in enumerate(lines[:-1]):
                if x.mnemonic[0] == 'j' and x.op_str.startswith('0x'):
                    spots.add(int(x.op_str, 16))
                    if x.mnemonic != 'jmp':
                        spots.add(lines[i + 1].address)
            edits = [(0, s - ours, b'\xff\xe7') for s in sorted(spots & {x.address for x in lines})]           # jmp edi
            for x in lines:                             # every comparison with its edge moved by one
                k = x.address - ours
                if x.mnemonic in ('jl', 'jle', 'jg', 'jge', 'jb', 'jbe', 'ja', 'jae'):
                    k += x.bytes[0] == 0x0F
                    edits.append((1, k, bytes([blob[ours - at0 + k] ^ (2 if x.mnemonic[1] in 'lg' else 4)])))
                elif x.bytes[:2] == b'\xf6\xc4':        # test ah, what a floating point comparison left
                    edits.append((1, k + 2, bytes([x.bytes[2] ^ 0x40])))
            for sort, k, new in edits:
                here = COPIES + len(copies)
                code = bytearray(blob[ours - at0:ours - at0 + n])
                for x in lines:
                    if x.bytes[0] in (0xE8, 0xE9) and not ours <= int(x.op_str, 16) < ours + n:
                        struct.pack_into('<i', code, x.address - ours + 1, int(x.op_str, 16) - (here + x.address - ours + 5))
                code[k:k + len(new)] = new
                copies += code + bytes(-len(code) % 16 + 16)
                marks.append((va, k, here, sort))
        pieces.append((COPIES, len(copies) + 16, bytes(copies)))
    data = [s for s in im.secs if s[4] in ('.data', '.bss')]
    lo, hi = min(s[0] for s in data), max(s[0] + s[1] for s in data)
    with open(os.path.join(WORK, 'job.bin'), 'wb') as f:
        f.write(struct.pack('<4I', len(pieces), len(pairs), lo, (hi - lo) & ~3))
        for a, room, b in pieces:
            f.write(struct.pack('<3I', a, room, len(b)) + b)
        for va, ours in pairs:
            f.write(struct.pack('<2I', va, ours))
        f.write(struct.pack('<I', len(marks)))
        for m in marks:
            f.write(struct.pack('<4I', *m))
    return [sum(m[3] == k for m in marks) for k in (0, 1)]


def runner():
    os.makedirs(WORK, exist_ok=True)
    names = {}
    run = open(os.path.join(HERE, 'run.cpp')).read() + open(os.path.join(HERE, 'tests.h')).read()
    want = set(re.findall(r'\bA_(\w+)', run)) | set(re.findall(r'^T\((\w+)', run, re.M))
    for n in want - {'name'}:
        vas = grade.KNOWN.of('Object::' + n) if n == 'DivideByDepth' else grade.KNOWN.of(n)
        if len(vas) != 1:
            raise SystemExit('behave: %s has %d addresses' % (n, len(vas)))
        names[n] = min(vas)
    body = ''.join('#define A_%s 0x%08X\n' % x for x in sorted(names.items()))
    out = os.path.join(WORK, 'run.exe')
    stamp = body + run
    if os.path.exists(out) and os.path.exists(out + '.txt') and open(out + '.txt').read() == stamp:
        return out
    open(os.path.join(WORK, 'names.h'), 'w').write(body)
    for f in ('run.cpp', 'tests.h'):
        open(os.path.join(WORK, f), 'w').write(open(os.path.join(HERE, f)).read())
    d = grade.dos
    open(os.path.join(WORK, 'job.bat'), 'w', newline='').write('\r\n'.join([
        '@echo off', 'set TMP=' + d(WORK), 'set TEMP=' + d(WORK), 'set INCLUDE=' + d(os.path.join(grade.MSVC, 'include')),
        'set LIB=' + d(os.path.join(grade.MSVC, 'lib')), 'set PATH=%s;%%PATH%%' % d(os.path.join(grade.MSVC, 'bin')),
        'cl.exe /nologo /O2 /Oy- /W3 /c run.cpp',
        'link.exe /nologo /BASE:0x%X /FIXED /SUBSYSTEM:CONSOLE /MAP:run.map /OUT:run.exe run.obj kernel32.lib' % BASE, '']))
    if os.path.exists(out):
        os.unlink(out)
    p = grade.wine(['cmd', '/d', '/c', 'job.bat'], cwd=WORK, timeout=300)
    if not os.path.exists(out):
        raise SystemExit('behave: the runner does not build\n' + p.stdout + p.stderr)
    reserve(out)
    open(out + '.txt', 'w').write(stamp)
    return out


def reserve(path):
    """Give the runner the original's base and an empty first section over the original's addresses, so that
    nothing else can lie there: every offset from the base grows by the difference."""
    d = bytearray(open(path, 'rb').read())
    low = grade.IMAGE.base
    by = BASE - low
    pe, = struct.unpack_from('<I', d, 0x3c)
    n, = struct.unpack_from('<H', d, pe + 6)
    opt = pe + 24
    sec = opt + struct.unpack_from('<H', d, pe + 20)[0]
    secs = [struct.unpack_from('<4I', d, sec + 40 * i + 8) for i in range(n)]

    def add(at):
        v, = struct.unpack_from('<I', d, at)
        if v:
            struct.pack_into('<I', d, at, v + by)
        return v

    def offset(rva):
        return next(rva - a + off for size, a, raw, off in secs if a <= rva < a + raw)
    imports, = struct.unpack_from('<I', d, opt + 104)
    at = offset(imports)
    while struct.unpack_from('<I', d, at + 12)[0]:
        for list_at in {struct.unpack_from('<I', d, at + k)[0] for k in (0, 16)} - {0}:
            k = offset(list_at)
            while struct.unpack_from('<I', d, k)[0]:
                if not struct.unpack_from('<I', d, k)[0] >> 31:
                    add(k)
                k += 4
        for k in (0, 12, 16):
            add(at + k)
        at += 20
    for k in range(16):
        add(opt + 96 + 8 * k)
    for k in (16, 20, 24, 56):                          # entry, code, data, size of the image
        add(opt + k)
    struct.pack_into('<I', d, opt + 28, low)
    for i in range(n):
        add(sec + 40 * i + 12)
    if sec + 40 * (n + 1) > struct.unpack_from('<I', d, opt + 60)[0]:
        raise SystemExit('behave: no room for one more section')
    d[sec + 40:sec + 40 * (n + 1)] = d[sec:sec + 40 * n]
    d[sec:sec + 40] = struct.pack('<8s6I2HI', b'.game', by - 0x1000, 0x1000, 0, 0, 0, 0, 0, 0, 0xE0000080)
    struct.pack_into('<H', d, pe + 6, n + 1)
    open(path, 'wb').write(d)


def play(exe, args):
    """one runner -> (its lines, what went wrong). One that hangs is ended after LIMIT seconds; its last line names the function."""
    out = os.path.join(WORK, 'said%s.txt' % args[1])
    with open(out, 'w') as f:
        p = subprocess.Popen(['sh', grade.WINE, grade.dos(exe), 'job.bin'] + args, cwd=WORK, stdout=f, stderr=subprocess.DEVNULL, stdin=subprocess.DEVNULL)
        try:
            code = p.wait(LIMIT)
        except subprocess.TimeoutExpired:
            p.kill()
            code = None
    lines = open(out, errors='replace').read().splitlines()
    bad = '' if code in (0, 1) else 'a runner %s in %s' % ('hung' if code is None else 'stopped with %d' % code, lines[-1] if lines else 'its start')
    return lines, bad


def main(a):
    cases, seed = '3000', '1'
    for k in ('--cases', '--seed'):
        if k in a:
            i = a.index(k)
            cases, seed = (a[i + 1], seed) if k == '--cases' else (cases, a[i + 1])
            del a[i:i + 2]
    cover = '--cover' in a
    a = [x for x in a if x != '--cover']
    if cover:
        grade.capstone()                                # starts again with a Python that has it
    grade.prepare()
    tests = re.findall(r'^T\((\w+)', open(os.path.join(HERE, 'tests.h')).read(), re.M)
    parts = 8
    with grade.Prefix():
        exe = runner()
        for n, va in re.findall(r'^ [0-9a-f]{4}:[0-9a-f]{8}\s+(__all\w+|__aull\w+)\s+([0-9a-f]{8})', open(exe[:-4] + '.map').read(), re.M):
            HELPERS[n] = int(va, 16)
        places = build(set(tests), cover)
        with ThreadPoolExecutor(parts) as pool:
            said = list(pool.map(lambda k: play(exe, [cases, str(k), str(parts), seed]), range(parts)))
    good, lines = {}, []
    for said_lines, wrong in said:
        hold = []
        for l in said_lines:
            if re.match(r'\w+: $', l):
                continue
            if l.startswith(('NOT REACHED', 'NOT NOTICED')):
                lines.append(l)
                continue
            hold.append(l)
            m = re.match(r'(\w+)\s+(SAME|DIFFERS|no compiled)', l)
            if m:
                good[m.group(1)] = m.group(2) == 'SAME'
                if not a or m.group(1) in a:
                    lines += hold
                hold = []
        lines += hold + [wrong] * bool(wrong)
    print('\n'.join(l for l in lines if a or 'SAME' not in l))
    rows = []
    for p in grade.sources():
        t = grade.read(p)
        for _, va, name in grade.TAG.findall(t):
            n = name.split('::')[-1]
            if n in good:
                rows.append(dict(va='0x%08X' % int(va, 16), name=name, file=grade.relative(p), sha=grade.digest(t),
                                 status='SAME' if good[n] else 'DIFFERS', cases=cases))
    grade.write_csv(RESULT, ['va', 'name', 'file', 'sha', 'status', 'cases'], rows)
    n = sum(good.values())
    if cover:
        for k, said_so, what in ((0, 'NOT REACHED', 'branches of our code were taken'), (1, 'NOT NOTICED', 'comparisons would be noticed if they were off by one')):
            print('%d of %d %s' % (places[k] - sum(l.startswith(said_so) for l in lines), places[k], what))
    print('%d of %d functions behave like the original in %s random cases each' % (n, len(tests), cases))
    return n != len(tests)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
