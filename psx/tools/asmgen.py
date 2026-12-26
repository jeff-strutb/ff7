#!/usr/bin/env python3
"""Write the assembly decompilation: every program as symbolic MIPS assembly.

    python3 psx/tools/asmgen.py            write the tree, print a summary
    python3 psx/tools/asmgen.py --check    write nothing; exit 1 if a file is stale

  psx/asm/<segment>/<file>.s     one for each C file: the original code of the routines the C file
                                 holds, in its order, each under the header the C has
  psx/asm/main/library.s         Sony's library
  psx/asm/<segment>/unfiled.s    routines no C file has yet (not tracked)
  psx/asm/<segment>/data.s       everything that is no routine and no jump table

A routine is a section of its own, .text.NAME, and a jump table stands behind its routine. build.py
puts each at the address its header line gives: @routine, @behaves, @library, @unfiled, @table, @data. Branches
go to labels, calls and data go by name: the name in psx/config, or the token.

Data is its labels, its pointers to routines and to other labels, and between them .incbin of the
program under orig/psx. So no file here holds data of the game: the tree can be tracked, orig cannot.

Every instruction is put through llvm-mc and compared with the original's word. One it cannot
encode for the R3000 (the GTE's commands and control registers) is written as .word, with the
instruction beside it.

FF7_RELEASE=jp writes psx/asm-jp from the Japanese release's programs, with its addresses.
"""
import bisect
import collections
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codemap  # noqa: E402
import grade  # noqa: E402
import mips  # noqa: E402
import names  # noqa: E402
import rom  # noqa: E402

MC = [grade.MC, '-triple=mipsel-unknown-elf', '-mcpu=mips1', '-filetype=obj']
TOP = '.set noreorder\n.set noat\n.set nomacro\n'
MADE = '# Written by psx/tools/asmgen.py from the original program: do not edit.\n'
IGNORE = '# routines no C file has yet change with every lot\nunfiled.s\n'
COMMENT = re.compile(r'/\*.*?\*/', re.S)


# ---------------------------------------------------------------- instructions

def reg(r):
    return '$' + r


def moves(i):
    return i.kind == 'branch' or i.m in ('j', 'jal', 'bltzal', 'bgezal')


def plain(i, imm=None):
    """an instruction as llvm-mc reads it. imm: what stands for the immediate or the target"""
    a = []
    for x in i.args:
        m = re.match(r'(-?0x[0-9A-F]+)\((\w+)\)$', x)
        if m:
            a.append('%s(%s)' % (imm or m.group(1), reg(m.group(2))))
        else:
            a.append(reg(x) if x in mips.REG else x)
    if imm and '(' not in a[-1]:
        a[-1] = imm
    return (i.m + ' ' + ', '.join(a)).strip()


def refused(texts):
    """{text: word} -> the texts llvm-mc does not turn into their word"""
    todo, bad = sorted(texts), set()
    with tempfile.TemporaryDirectory(prefix='ff7psx') as d:
        s, o = os.path.join(d, 'a.s'), os.path.join(d, 'a.o')
        while todo:
            open(s, 'w').write(TOP + '\n'.join(todo) + '\n')
            p = subprocess.run(MC + ['-o', o, s], capture_output=True, text=True)
            err = {int(n) - 4 for n in re.findall(r'a\.s:(\d+):\d+: (?:error|warning)', p.stderr)}
            if not err:
                break
            bad |= {todo[k] for k in err}
            todo = [t for k, t in enumerate(todo) if k not in err]
        if not todo:
            return bad
        if p.returncode:
            raise SystemExit('asmgen: llvm-mc: ' + p.stderr[:400])
        t = grade.Obj(open(o, 'rb').read())
    got = struct.unpack_from('<%dI' % len(todo), t.section(t.index['.text']))
    return bad | {t for t, w in zip(todo, got) if texts[t] != w}


# ---------------------------------------------------------------- the writer

class Writer:
    def __init__(self):
        self.t = names.Table() if rom.RELEASE == 'us' else names.Here()
        self.fs = codemap.load()
        self.filed, self.files, self.head = {}, collections.OrderedDict(), {}
        for p in grade.sources():
            text = open(p, encoding='utf-8').read()
            for c in COMMENT.findall(text):
                for kind, s, a, n in grade.places(c):
                    k = s, a
                    if codemap.get(*k) is None:
                        print('no routine starts at %s %08X (%s)' % (s, a, os.path.relpath(p, rom.ROOT)))
                    elif k in self.filed:
                        print('%s %08X is in two C files: %s is left out' % (s, a, os.path.relpath(p, rom.ROOT)))
                    else:
                        self.filed[k] = n
                        lines = [re.sub(r'^\s*\*? ?', '', x).rstrip() for x in c[2:-2].strip().split('\n')]
                        self.head[k] = ['@%s %s %08X %s' % (kind, s, a, n)] + [x for x in lines if not grade.ALL_TAG.search(x)]
                        self.files.setdefault((s, os.path.splitext(os.path.basename(p))[0]), []).append(k)
        self.labels, self.cross = collections.defaultdict(set), collections.defaultdict(set)
        texts = {}
        for f in self.fs:
            for a in f.refs.values():
                self.labels[rom.where(f.seg, a)].add(a)
            for k, i in enumerate(f.ins):
                if i.rs == 28 and k not in f.refs and (i.m in mips.WIDTH or i.m == 'addiu'):
                    self.labels['main'].add(grade.GP + i.imm)
                if i.m == '.word':
                    continue
                if not moves(i):
                    texts[plain(i)] = i.w
                elif i.target and i.m != 'jal' and not f.va <= i.target < f.end:
                    self.cross[f.seg].add(i.target)
        for f in self.fs:
            for _, _, ts in f.tables:
                self.cross[f.seg] |= {x for x in ts if not f.va <= x < f.end}
        bad = refused(texts)
        self.kept = {t for t in texts if t not in bad}
        self.words = self.pointers = 0
        self.tables = {}                            # segment -> {address: (routine, [targets])}
        for f in self.fs:
            for _, a, ts in f.tables:
                self.tables.setdefault(f.seg, {}).setdefault(a, (f, ts))
        for s, d in self.tables.items():
            at = sorted(d)
            for a, b in zip(at, at[1:]):
                if a + 4 * len(d[a][1]) > b:
                    d[a] = d[a][0], d[a][1][:(b - a) // 4]

    def name(self, seg, a):
        s = rom.where(seg, a)
        if (s, a) in self.filed:
            return self.filed[s, a]
        return self.t.of(seg, a)

    def routine(self, f, kind):
        """-> the lines of one routine, with its jump tables"""
        name, out = self.name(f.seg, f.va), ['']
        head = self.head.get((f.seg, f.va)) or ['@%s %s %08X %s' % (kind, f.seg, f.va, name)]
        out += ['# ' + x if x else '#' for x in head]
        out += ['.section .text.%s, "ax", @progbits' % name, '.globl ' + name, name + ':']
        mine = {a: ts for a, (g, ts) in self.tables.get(f.seg, {}).items() if g is f}
        to = {i.target for i in f.ins if moves(i) and i.m != 'jal' and f.va <= i.target < f.end}
        to |= {x for ts in mine.values() for x in ts if f.va <= x < f.end}
        slot = False
        for k, i in enumerate(f.ins):
            if i.pc in self.cross[f.seg]:
                out += ['.globl L_%08X' % i.pc, 'L_%08X:' % i.pc]
            if i.pc in to:
                out.append('.L%08X:' % i.pc)
            if i.m == '.word':
                t = '.word 0x%08X' % i.w
                self.words += 1
            elif moves(i):
                t = plain(i, '.L%08X' % i.target if i.target in to and i.m != 'jal' else
                          self.name(f.seg, i.target) if codemap.get(rom.where(f.seg, i.target) or '', i.target) else
                          'func_%08X' % i.target if i.m == 'jal' else 'L_%08X' % i.target)
            elif plain(i) not in self.kept:
                t = '%-24s # %s' % ('.word 0x%08X' % i.w, plain(i))
                self.words += 1
            elif k in f.his:
                t = plain(i, '%%hi(%s)' % self.name(f.seg, f.his[k]))
            elif k in f.refs:
                t = plain(i, '%%lo(%s)' % self.name(f.seg, f.refs[k]))
            elif i.rs == 28 and (i.m in mips.WIDTH or i.m == 'addiu'):
                t = plain(i, '%%gp_rel(%s)' % self.name(f.seg, grade.GP + i.imm))
            else:
                t = plain(i)
            out.append('    ' + (' ' if slot else '') + t)
            slot = moves(i) or i.kind in ('jump', 'call', 'ret')
        for a in sorted(mine):
            n = self.name(f.seg, a)
            out += ['', '# @table %s %08X %s' % (f.seg, a, n), '.section .rodata.%s, "a", @progbits' % n, '.globl ' + n, n + ':']
            out += ['    .word ' + ('.L%08X' if x in to else 'L_%08X') % x for x in mine[a]]
        return out

    def data(self, s):
        """-> the lines of what no routine and no table of a segment claims"""
        file, skip = (os.path.relpath(rom.ORIG, rom.ROOT) + '/' + s.file, 2048 if s.name == 'main' else 0)
        if skip == 0 and os.path.getsize(os.path.join(rom.ORIG, s.file)) != len(s.data):
            file = os.path.relpath(rom.ORIG, rom.ROOT) + '/img/' + os.path.basename(s.file)
        held = sorted([(f.va, f.end) for f in codemap.of(s.name)] + [(a, a + 4 * len(ts)) for a, (_, ts) in self.tables.get(s.name, {}).items()])
        gaps, at = [], s.va
        for a, b in held + [(s.end, s.end)]:
            if a < at:
                raise SystemExit('asmgen: %s: a routine or table at %08X overlaps the one before' % (s.name, a))
            if a > at:
                gaps.append((at, a))
            at = b
        labels, out = sorted(self.labels[s.name]), []
        known = set(labels)

        def bytes_(a, b):
            if a < b:
                out.append('    .incbin "%s", 0x%X, 0x%X' % (file, a - s.va + skip, b - a))
        for a, b in gaps:
            n = self.name(s.name, a)
            out += ['', '# @data %s %08X %s' % (s.name, a, n), '.section .data.%s, "aw", @progbits' % n]
            mark = {x: None for x in labels[bisect.bisect_left(labels, a):bisect.bisect_left(labels, b)]}
            mark[a] = None
            for x, w in zip(range(a, b - 3, 4), s.words(a, (b - a) // 4)):
                if w >> 24 == 0x80 and not any(y in known for y in (x + 1, x + 2, x + 3)):
                    q = rom.where(s.name, w)
                    if q and (codemap.get(q, w) or q == s.name and w in known):
                        mark[x] = w
            last = a
            for x in sorted(mark):
                bytes_(last, x)
                if x in known or x == a:
                    n = self.name(s.name, x)
                    out += ['.globl ' + n, n + ':']
                last = x
                if mark[x]:
                    out.append('    .word ' + self.name(s.name, mark[x]))
                    self.pointers += 1
                    last = x + 4
            bytes_(last, b)
        return out

    def tree(self):
        """-> {path below psx/asm: text}"""
        out = {'.gitignore': IGNORE}

        def put(seg, stem, lines):
            if lines:
                out['%s/%s.s' % (seg, stem)] = MADE + TOP + '\n'.join(lines) + '\n'
        for (seg, stem), ks in self.files.items():
            if stem in ('data', 'library', 'unfiled'):
                raise SystemExit('asmgen: %s: a C file cannot be called %s.c' % (seg, stem))
            put(seg, stem, [x for k in ks for x in self.routine(codemap.get(*k), 'routine')])
        for s in rom.SEGS:
            rest = [f for f in codemap.of(s.name) if (f.seg, f.va) not in self.filed]
            put(s.name, 'library', [x for f in rest if f.lib for x in self.routine(f, 'library')])
            put(s.name, 'unfiled', [x for f in rest if not f.lib for x in self.routine(f, 'unfiled')])
            put(s.name, 'data', self.data(s))
        return out


def on_disk():
    return sorted(os.path.relpath(os.path.join(d, f), rom.ASM) for d, _, fs in os.walk(rom.ASM) for f in fs if f.endswith('.s') or f == '.gitignore')


def main():
    w = Writer()
    want = w.tree()
    have = on_disk()
    now = lambda p: open(os.path.join(rom.ASM, p), encoding='utf-8').read() if p in have else None
    stale = [p for p, t in want.items() if now(p) != t]
    gone = [p for p in have if p not in want]
    if '--check' in sys.argv:
        for p in (stale + gone)[:20]:
            print('stale: %s/%s' % (os.path.relpath(rom.ASM, rom.ROOT), p))
        print('%d files, %d stale' % (len(want), len(stale) + len(gone)))
        return bool(stale or gone)
    for p in stale:
        q = os.path.join(rom.ASM, p)
        os.makedirs(os.path.dirname(q), exist_ok=True)
        with open(q, 'w', encoding='utf-8') as f:
            f.write(want[p])
    for p in gone:
        os.remove(os.path.join(rom.ASM, p))
    n = sum(1 for k in w.filed)
    print('%d routines of %d programs: %d under a C file, %d library, %d unfiled' % (
        len(w.fs), len(rom.SEGS), n, sum(f.lib for f in w.fs), len(w.fs) - n - sum(f.lib and (f.seg, f.va) not in w.filed for f in w.fs)))
    print('%d instructions kept as .word; %d pointers in data by name' % (w.words, w.pointers))
    print('%d files, %.1f MB, %d written, %d removed' % (len(want), sum(map(len, want.values())) / 1e6, len(stale), len(gone)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
