#!/usr/bin/env python3
"""Lift every /Od function of ff7.exe to C++ and write the source tree.

    python3 tools/lift/lift.py --write    # everything not in a source yet, and the headers anew
    python3 tools/lift/lift.py --show VA  # one function on the terminal, nothing written

Needs capstone. Writes src/<file of config/tus.csv>, include/types.h, include/globals.h,
include/functions.h and build/lift/report.csv (what could not be lifted, and why). A function
already tagged in a source file is left alone, and so is the file it is in."""
import csv, glob, multiprocessing, os, re, sys, collections, time
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.setrecursionlimit(20000)
from image import Image, ROOT, functions, import_argbytes
from symex import Func, NeedsGoto, NotATemp, Unsupported, walk, decode
from structure import Shape
import program, emit

IMG = ENV = None


class Lifted:
    """What the later passes need of a function."""

    def __init__(self, f, s):
        self.va, self.size, self.calls, self.tv, self.temps = f.va, f.size, f.calls, s.tv, f.temps
        self.frame, self.body, self.intrinsics, self.retn = f.frame, s.body, f.intrinsics, f.retn
        self.this, self.low, self.new = f.this, f.low, f.new
        half = {}
        for va, (A, B) in f.moves.items():
            for x, k in ((A, 0), (B, 1)):
                if x[0] == 'fp':
                    half[va, k], half[va, k + 2] = x[1], x[1]
        I = [i for b in f.blocks for i in b.ins]
        skip = {}
        for n, i in enumerate(I):
            if i.va in f.moves:
                for q in range(4):
                    skip[I[n + q].va] = 'first' if q < 2 else 'second'
        self.derefs = []
        self.frame_ops = []
        for b in f.blocks:
            for i in b.ins:
                for o in i.ops:
                    if o.kind == 'm' and o.base == 'ebp':
                        d = o.disp - (1 << 32) if o.disp >> 31 else o.disp
                        if i.va in skip:
                            if skip[i.va] == 'first':
                                self.frame_ops.append((d, 8, 'x'))
                            continue
                        self.frame_ops.append((d, 0 if i.mn == 'lea' else o.size, 'a' if i.mn == 'lea' or o.index else 'x'))
        self.params = {('L', self.va, d) for d, _, _ in self.frame_ops if d >= 8}

    def stmts(self):
        if not hasattr(self, '_s'):
            self._s, self._c = [], []
            self.gather(self.body)
            for v in self.tv.values():
                for x in walk(v):
                    if x[0] == 'seq':
                        self._s += list(x[1])
        return self._s

    def conds(self, c):
        if c is None:
            return
        self._c.append(c)
        for x in walk(c):
            if x[0] == 'comma':
                self._s += [s for s in x[1]]

    def gather(self, nodes):
        for n in nodes:
            k = n[0]
            if k == 's':
                self._s.append(n[1])
            elif k == 'if':
                self.conds(n[1]), self.gather(n[2]), self.gather(n[3] or [])
            elif k == 'while':
                self.conds(n[1]), self.gather(n[2])
            elif k == 'do':
                self.gather(n[1]), self.conds(n[2])
            elif k == 'for':
                if n[1]:
                    self._s.append(n[1])
                self.conds(n[2])
                self._s += list(n[3])
                self.gather(n[4])
            elif k == 'switch':
                self._c.append(n[1])
                for _, b in n[3]:
                    self.gather(b)

    def exprs(self):
        for s in self.stmts():
            for x in s[1:]:
                if isinstance(x, tuple):
                    yield x
        yield from self._c
        yield from self.tv.values()
        for c in self.calls:
            yield c.target if c.target[0] != 'g' else ('c', 0)
            if c.this is not None:
                yield c.this
            for a, _ in c.args:
                yield a


def setup(env):
    global IMG, ENV
    IMG, ENV = Image(), env


def one(job):
    va, size = job
    named, gotos, first = set(), set(), None
    try:
        while True:
            try:
                f = Func(IMG, va, size, ENV, named)
                return va, Lifted(f, Shape(f, gotos)), None
            except NeedsGoto as x:
                first = first or str(x)
                if not x.jumps or x.jumps <= gotos or len(gotos) > 60:
                    return va, None, first
                gotos |= x.jumps
            except NotATemp as x:
                if x.slot in named:
                    raise
                named.add(x.slot)
    except Unsupported as x:
        return va, None, str(x)
    except (IndexError, KeyError, AttributeError, TypeError, ValueError, StopIteration) as x:
        return va, None, 'internal: %s %s' % (type(x).__name__, x)


def by_hand():
    out, files = {}, set()
    for p in glob.glob(os.path.join(ROOT, 'src', '**', '*.cpp'), recursive=True):
        t = open(p).read()
        if '@lifted' in t[:400]:
            continue
        files.add(os.path.relpath(p, os.path.join(ROOT, 'src')))
        for m in re.finditer(r'@(?:implements|behaves|draft)\s+(0x[0-9A-Fa-f]+)\s+ff7\s+(\w+)', t):
            out[int(m.group(1), 16)] = m.group(2)
    return out, files


def cname(sym):
    """C name of a library symbol, or None when C cannot say it."""
    if sym.startswith('?') or sym.startswith('FUN_'):
        return None
    n = re.sub(r'@\d+$', '', sym)
    return n[1:] if n.startswith('_') else n


class Whole(program.Program):
    record_size = None

    def __init__(self, funcs, img, library, fns, hand):
        self.all, self.names, self.ptexts = fns, dict(hand), {}
        self.imports_seen = {}
        self.prepare()
        super().__init__(funcs, img, library)
        self.record_size = {}
        self.text_params = {(va, k) for va, sites in self.sites.items() if va in funcs for _, c in sites
                            for k, (a, w) in enumerate(c.args) if a[0] == 'g' and self.string(a[1]) and k < len(self.protos[va][1])}
        self.rec = {}
        for r in list(self.fields):
            q = self.pointee(r)
            if q and q[0] == 'record':
                self.record_size[q[1]] = q[3]
                self.rec[q[1]] = (self.find(r), q)

    def field_pointer(self, name, k):
        r = self.rec.get(name)
        if not r:
            return None
        n = ('F', r[0], k)
        c = self.fields.get(r[0], {}).get(k)
        if not c or any(s != 4 or g is not None for (s, g), v in c.items() if v > 0):
            return None
        return self.pointee(n)

    def lib_result(self, name, va):
        return 'double' if any(c.floats for _, c in self.sites.get(va, [])) else 'char *' if name in ('strcpy', 'strcat', 'memcpy', 'memset') and False else 'int'

    def string(self, va):
        """A literal, for an address only ever passed on that holds text."""
        if ('G', va) in self.ev or va in self.groups or self.img.section(va) != '.data':
            return None
        s = self.img.cstr(va)
        if not s or len(s) < 2 or self.img.read(va - 1, 1) not in (b'\0', None):
            return None
        if not all(c in (9, 10, 13) or 32 <= c < 127 for c in s) or sum(chr(c).isalnum() for c in s) * 2 < len(s):
            return None
        t = s.decode('latin1').replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\r', '\\r').replace('\t', '\\t')
        return '"%s"' % t.replace('??', '?\\?')


def headers(p, need):
    inc = os.path.join(ROOT, 'include')
    recs, seen = [], set()

    def rtype(name, k, t):
        q = p.field_pointer(name, k) if t in ('int', 'u32') else None
        if not q:
            return t
        return (q[1] + ' *')
    lines = ['/* Records of ff7.exe as its code uses them: a field stands where an access was seen, fNN is its offset. */',
             '#ifndef TYPES_H', '#define TYPES_H', '',
             'typedef unsigned char u8;', 'typedef signed char s8;', 'typedef unsigned short u16;', 'typedef short s16;',
             'typedef unsigned int u32;', '', '#pragma pack(push, 1)']
    for n in sorted(x[1] for x in need if isinstance(x, tuple) and x[0] == 'block'):
        lines.append('struct Block%d { %s; };' % (n, 'int w[%d]' % (n // 4) if n % 4 == 0 else 's16 h[%d]' % (n // 2) if n % 2 == 0 else 'char c[%d]' % n))
    for name in sorted(p.rec):
        lines.append('struct %s;' % name)

    def struct(name, fields, size, conv):
        out, at = ['struct %s {' % name], 0
        for k in sorted(fields):
            if k > at:
                out.append('    char _%02X[%d];' % (at, k - at))
            t = conv(k, fields[k])
            out.append('    %s;' % emit.decl(t, 'f%02X' % k))
            at = k + program.SIZEOF[fields[k]]
        if size > at:
            out.append('    char _%02X[%d];' % (at, size - at))
        return out + ['};']
    for name in sorted(p.rec):
        q = p.rec[name][1]
        lines += struct(name, q[2], q[3], lambda k, t: rtype(name, k, t))
    for base, (t, s) in sorted(p.elem.items()):
        if t.startswith('T_'):
            lines += struct(t, p.array_fields[(base, s)], s, lambda k, t: t)
    lines += ['#pragma pack(pop)', '', '#pragma pack(push, 2)', '/* A rotation in 4.12 fixed point and a translation behind it, 30 bytes. */',
              'struct Matrix {', '    s16 m[9];', '    int t[3];', '};', '#pragma pack(pop)', '', '#endif', '']
    open(os.path.join(inc, 'types.h'), 'w').write('\n'.join(lines))

    em = emit.Emitter.__new__(emit.Emitter)
    em.p, em.need = p, set()
    lines = ['/* Global data of ff7.exe 1.00 by address. */', '#ifndef GLOBALS_H', '#define GLOBALS_H', '#include "types.h"', '']
    for n in sorted(x for x in need if isinstance(x, str) and re.match(r'D_[0-9A-F]{8}$', x)):
        sym, t, off, stride = em.gtype(int(n[2:], 16))
        if sym != n:
            continue
        arr = stride is not None or (t == 'char' and not p.scalar(('G', int(n[2:], 16))))
        lines.append('extern %s%s;' % (emit.decl(t, n), '[]' if arr else ''))
    ent = sorted(x[1] for x in need if isinstance(x, tuple) and x[0] == 'entry')
    if ent:
        lines += ['', '/* One word of a table reached through a pointer; written in place where it is used. */']
    for va in ent:
        lines.append('inline int Entry_%08X(int i) { return ((int *)D_%08X)[i]; }' % (va, va))
    lines += ['', '#endif', '']
    open(os.path.join(inc, 'globals.h'), 'w').write('\n'.join(lines))

    lines = ['/* Functions of ff7.exe 1.00, of its C library, and the imports it calls. */', '#ifndef FUNCTIONS_H', '#define FUNCTIONS_H',
             '#include "types.h"', '', 'extern "C" {',
             'unsigned int strlen(const char *);', 'char *strcpy(char *, const char *);', 'char *strcat(char *, const char *);',
             'int strcmp(const char *, const char *);', 'int memcmp(const void *, const void *, unsigned int);', 'int abs(int);', 'void *memcpy(void *, const void *, unsigned int);', 'void *memset(void *, int, unsigned int);']
    for va, n in sorted(p.library.items()):
        if n in emit.STRING_FUNCS or n in emit.MATH or n not in need:
            continue
        if n == 'atexit':
            lines.append('int __cdecl atexit(void (__cdecl *)());')
            continue
        lines.append('%s %s(...);' % (p.lib_result(n, va), n))
    imports = {}
    for x in need:
        if isinstance(x, tuple) and x[0] == 'import':
            imports.setdefault(x[1], set()).add(x[2])
    for n, cs in sorted(imports.items()):
        lines.append('__declspec(dllimport) int __stdcall %s(%s);' % (n, ', '.join(['int'] * max(cs)) or 'void'))
    for f, k in sorted(emit.MATH.items()):
        lines.append('double %s(%s);' % (f, ', '.join(['double'] * k)))
    lines += ['}', '', '/* Objects reached through their own method table (DirectX): slot and argument count. */']
    for _, slot, k in sorted(x for x in need if isinstance(x, tuple) and x[0] == 'com'):
        lines.append('struct Com%d_%d { %svirtual int __stdcall m%d(%s); };' % (
            slot, k, ''.join('virtual int __stdcall m%d(); ' % q for q in range(slot)), slot, ', '.join(['int'] * k)))
    lines.append('')
    methods = []
    for va in sorted(p.protos):
        if va in p.library or (va not in p.funcs and 'func_%08X' % va not in need and p.names.get(va) not in need):
            continue
        ps, vararg = p.protos[va][1], p.protos[va][2]
        a = [em.ptype(va, k) for k in range(len(ps))] + (['...'] if vararg else [])
        f = p.funcs.get(va)
        kind = '__stdcall ' if f and f.retn and f.this is None else ''
        text = '%s(%s);' % (emit.decl(em.rtype(va), kind + p.names.get(va, 'func_%08X' % va)), ', '.join(a) or 'void')
        if f and f.this is not None or va in p.methods:
            methods.append('    ' + text)
        else:
            lines.append(text)
    for n in sorted(x for x in need if isinstance(x, str) and x.startswith('func_') and int(x[5:], 16) not in p.protos):
        lines.append('int %s(...);' % n)
    lines += ['', '/* The methods; which class each belongs to is not worked out yet. */', 'struct Object {'] + methods + ['};']
    lines += ['', '#endif', '']
    open(os.path.join(inc, 'functions.h'), 'w').write('\n'.join(lines))


def main():
    start = time.time()
    if '--show' not in sys.argv and '--write' not in sys.argv:
        sys.exit('The sources are kept by hand now. --show VA prints one function; --write starts the tree and the headers over.')
    show = int(sys.argv[sys.argv.index('--show') + 1], 16) if '--show' in sys.argv else None
    img, fns = Image(), functions()
    library, special, tus = {}, {}, {}
    for r in csv.DictReader(open(os.path.join(ROOT, 'config', 'library.csv'))):
        special[r['name']] = int(r['va'], 16)
        n = cname(r['name'])
        library[int(r['va'], 16)] = n or 'func_%08X' % int(r['va'], 16)
    for r in csv.DictReader(open(os.path.join(ROOT, 'config', 'tus.csv'))):
        if r['class'] == 'game':
            tus[int(r['va'], 16)] = r['file']
    hand, hand_files = by_hand()
    retn = {}
    for va, (size, _) in fns.items():
        b = img.read(va, size)
        retn[va] = b[-2] if len(b) > 3 and b[-3] == 0xC2 and b[-1] == 0 and b[-2] % 4 == 0 else 0
    this = set()
    for va, (size, _) in fns.items():
        I = decode(img.read(va, min(size, 48)), va)
        k = 2
        while k < len(I) and (I[k].text.startswith('sub esp') or I[k].text.startswith('push e')):
            k += 1
        if len(I) > k and I[0].text == 'push ebp' and I[k].mn == 'mov' and I[k].ops[0].kind == 'm' and I[k].ops[1].kind == 'r' \
                and I[k].ops[1].reg == 'ecx' and I[k].ops[0].base == 'ebp':
            this.add(va)
    ci = {va: n.lstrip('_')[2:] for n, va in special.items() if n.lstrip('_').startswith('CI')}
    exact = os.path.join(ROOT, 'build', 'lift', 'exact.txt')
    exact = {int(x, 16) for x in open(exact).read().split()} if os.path.exists(exact) else set()
    env = dict(exact=exact, ci=ci, this=this, fret=set(), ftol=special.get('__ftol'), chkstk=special.get('__chkstk') or special.get('__alloca_probe'), retn=retn,
               argbytes=import_argbytes())
    jobs = [(va, fns[va][0]) for va in sorted(tus)]
    funcs, bad = {}, {}
    funcs, bad, todo = {}, {}, jobs
    while todo:                                  # again for the callers of what proves to return a float
        with multiprocessing.Pool(initializer=setup, initargs=(env,)) as pool:
            for va, f, why in pool.imap_unordered(one, todo, 32):
                bad.pop(va, None)
                if f:
                    funcs[va] = f
                else:
                    bad[va] = why
        fret = {va for va, f in funcs.items() if any(s[0] == 'ret' and s[2] == 'f' for s in f.stmts())}
        new = fret - env['fret']
        env['fret'] |= new
        todo = [j for j in jobs if j[0] in funcs and j[0] not in env['fret'] and any(c.target[0] == 'g' and c.target[1] in new for c in funcs[j[0]].calls)]
    print('lifted in %.1f s, %d functions return a float' % (time.time() - start, len(env['fret'])), file=sys.stderr)
    p = Whole(funcs, img, library, fns, hand)
    p.methods = this
    need, texts, inline = set(), {}, set()
    for va in sorted(funcs):
        want = set()
        try:
            texts[va] = emit.Emitter(p, funcs[va], want).body()
            need |= want
            if any(isinstance(x, tuple) and x[0] == 'entry' for x in want):
                inline.add(va)
        except (ValueError, TypeError, KeyError, IndexError, AttributeError) as x:
            bad[va] = 'printing: %s %s' % (type(x).__name__, x)
    if show:
        print(texts.get(show) or bad.get(show))
        return
    os.makedirs(os.path.join(ROOT, 'build', 'lift'), exist_ok=True)
    files = collections.defaultdict(list)
    for va in sorted(tus):
        if va not in hand:
            files[tus[va]].append(va)
    for name, vas in files.items():
        if name in hand_files:
            name = name[:-4] + '_rest.cpp'
        path = os.path.join(ROOT, 'src', name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        out = ['/* @lifted */'] + (['/* @flags /Od /Ob1 */'] if inline & set(vas) else []) + ['#include "game.h"', '']
        for va in vas:
            n = ('Object::' if va in p.methods else '') + 'func_%08X' % va
            if va in texts:
                out += ['/* @draft 0x%08X ff7 %s */' % (va, n), texts[va], '']
            else:
                out += ['/* @todo 0x%08X ff7 %s: %s */' % (va, n, bad.get(va, '').replace('*/', '')), '']
        open(path, 'w').write('\n'.join(out))
    headers(p, need)
    open(os.path.join(ROOT, 'include', 'game.h'), 'w').write('/* Everything the game\'s sources share. */\n#ifndef GAME_H\n#define GAME_H\n#include "types.h"\n#include "globals.h"\n#include "functions.h"\n#endif\n')
    with open(os.path.join(ROOT, 'build', 'lift', 'report.csv'), 'w', newline='') as fh:
        w = csv.writer(fh)
        w.writerow(['va', 'size', 'file', 'reason'])
        for va in sorted(bad):
            w.writerow(['0x%08X' % va, fns[va][0], tus[va], bad[va]])
    size = lambda s: sum(fns[v][0] for v in s)
    print('%d functions, %d B written; %d functions, %d B not lifted' % (len(texts), size(texts), len(bad), size(bad)))
    c, z = collections.Counter(), collections.Counter()
    for va, why in bad.items():
        k = re.sub(r'0x[0-9a-f]+|\d+', 'N', why)
        c[k] += 1
        z[k] += fns[va][0]
    for k, n in c.most_common(45):
        print('%6d %9d B  %s' % (n, z[k], k))


if __name__ == '__main__':
    main()
