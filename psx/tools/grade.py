#!/usr/bin/env python3
"""Compile the C and compare every routine with the original, word for word.

    python3 psx/tools/grade.py                    every file under psx/src, results to build/psx/grade.csv
    python3 psx/tools/grade.py FILE...            these files; their lines in grade.csv are renewed
    python3 psx/tools/grade.py --check FILE...    compile only: errors, tags, names without an address
    python3 psx/tools/grade.py --local FILE...    print what is not exact, leave grade.csv alone
    python3 psx/tools/grade.py --diff DIR FILE... also write DIR/<file>.diff: original against compiled

The compiler is GCC 2.6.3 where config/build.csv says `early`, else 2.7.2; aspsx.py stands for Sony's assembler and config/build.csv says which setup
a part of the game was built with (docs/COMPILER.md). A routine is EXACT when every word is the
original's with every relocation resolved:

  jal             the callee lies where the original calls
  %hi, %lo, $gp   name + offset is the address the original forms
  literals        strings and jump tables have no name, so the bytes at the original's address must be
                  the same, and a table's entries must be the same places in the code

A file's routines are tagged   @routine <segment> <address> <name>   and all lie in one segment. One that was
assembly has @behaves in its place: behave.py runs it beside the original (docs/STANDARD.md).

FF7_RELEASE=jp grades the same files against the Japanese release, with JAPAN defined and results in build/psx-jp. The
address in a header is the American one, and psx/config/jp/addresses.csv says where the routine lies there. A routine that
only one release has: @us-routine or @jp-routine, with that release's address.
"""
import csv
import difflib
import multiprocessing
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import aspsx  # noqa: E402
import build_options  # noqa: E402
import codemap  # noqa: E402
import mips  # noqa: E402
import rom  # noqa: E402
import sym  # noqa: E402

GCC = os.path.join(rom.ROOT, 'psx', 'tools', 'toolchain', 'gcc272')
GCC_EARLY = os.path.join(rom.ROOT, 'psx', 'tools', 'toolchain', 'gcc263')
MC = next((p for p in ('/opt/homebrew/opt/llvm/bin/llvm-mc', '/usr/local/opt/llvm/bin/llvm-mc', '/usr/bin/llvm-mc') if os.path.exists(p)), 'llvm-mc')
FLAGS = ['-O2', '-mips1', '-mcpu=3000', '-w']
FORCE = {'mem': '-fforce-mem', 'addr': '-fforce-addr', 'unroll': '-funroll-loops', 'inline': '-finline-functions', 'omit': '-fomit-frame-pointer'}
LATE = ['-mel', '-msoft-float']           # 2.7.2 needs both said; they are 2.6.3's own setting here
CPP = (['-DJAPAN'] if rom.RELEASE == 'jp' else []) + ['-undef', '-nostdinc', '-lang-c', '-D__GNUC__=2', '-DPSX', '-I' + os.path.join(rom.PSX, 'include')]
TAG = re.compile(r'@(?:us-)?(?:routine|behaves)\s+(\w+)\s+([0-9A-Fa-f]{8})\s+(\w+)')   # as the American release has it
ANY_TAG = re.compile(r'@(?:us-)?(routine|behaves)\s+(\w+)\s+([0-9A-Fa-f]{8})\s+(\w+)')
ALL_TAG = re.compile(r'@(us-|jp-)?(routine|behaves)\s+(\w+)\s+([0-9A-Fa-f]{8})\s+(\w+)')
RESULT = os.path.join(rom.BUILD, 'grade.csv')
GP = {'us': 0x80062D44, 'jp': 0x80062B94}[rom.RELEASE]
SMALL = (GP, GP + 0x9BC)                  # the kernel's small data, what $gp reaches


class Obj:
    """an object file: sections, symbols, relocations"""

    def __init__(self, d):
        self.d = d
        shoff, = struct.unpack_from('<I', d, 0x20)
        ent, num, strx = struct.unpack_from('<HHH', d, 0x2e)
        self.secs = [dict(zip('name type flags addr off size link info align ent'.split(), struct.unpack_from('<10I', d, shoff + i * ent))) for i in range(num)]
        names = self.secs[strx]
        for s in self.secs:
            s['name'] = self._str(names, s['name'])
        self.index = {s['name']: i for i, s in enumerate(self.secs)}
        self.syms, self.rels = [], {}
        for s in self.secs:
            if s['type'] == 2:
                for k in range(s['size'] // 16):
                    n, v, z, info, _, x = struct.unpack_from('<IIIBBH', d, s['off'] + k * 16)
                    self.syms.append(dict(name=self._str(self.secs[s['link']], n), value=v, type=info & 15, sec=x))
            elif s['type'] == 9:
                self.rels.setdefault(s['info'], []).extend((o, i & 255, i >> 8) for o, i in struct.iter_unpack('<II', d[s['off']:s['off'] + s['size']]))

    def _str(self, s, o):
        b = s['off'] + o
        return self.d[b:self.d.index(b'\0', b)].decode('latin1')

    def section(self, i):
        s = self.secs[i]
        return b'\0' * s['size'] if s['type'] == 8 else self.d[s['off']:s['off'] + s['size']]

    def functions(self):
        """name -> (start, end) in .text"""
        t = self.index['.text']
        f = sorted((s['value'], s['name']) for s in self.syms if s['sec'] == t and s['type'] == 2)
        ends = [v for v, _ in f[1:]] + [self.secs[t]['size']]
        return {n: (v, e) for (v, n), e in zip(f, ends)}


def places(text, kinds=('routine', 'behaves')):
    """-> [(kind, segment, address in this release, name)] of the routines a text has a header for, as far as this release has them"""
    out = []
    for only, kind, s, a, n in ALL_TAG.findall(text):
        va = int(a, 16) if only or rom.RELEASE == 'us' else sym.here(s, int(a, 16))
        if va is not None and only in ('', rom.RELEASE + '-') and kind in kinds:
            out.append((kind, s, va, n))
    return out


def told(text):
    """a text as this release has it: what stands in #ifdef JAPAN, or in its #else, for the other one is left out"""
    out, stack = [], []                       # of each open condition: is it about JAPAN, and does it hold
    for line in text.split('\n'):
        m = re.match(r'\s*#\s*(ifdef|ifndef|if|else|elif|endif)\b\s*(\w*)', line)
        ours = False
        if m and m.group(1) in ('ifdef', 'ifndef', 'if'):
            ours = m.group(2) == 'JAPAN' and m.group(1) != 'if'
            stack.append([ours, not ours or (m.group(1) == 'ifdef') == (rom.RELEASE == 'jp')])
        elif m and stack:
            ours = stack[-1][0]
            if ours and m.group(1) == 'else':
                stack[-1][1] = not stack[-1][1]
            elif m.group(1) == 'endif':
                stack.pop()
        if not ours and all(x[1] for x in stack):
            out.append(line)
    return '\n'.join(out)


def tags(path):
    """-> [(segment, address, name)] in the file's order"""
    return [x[1:] for x in places(open(path, encoding='utf-8').read())]


class Small:
    """names that lie in the kernel's small data"""

    def __init__(self, seg, on):
        self.seg, self.on, self.t = seg, on, sym.table()

    def __contains__(self, name):
        a = self.on and self.t.resolve(self.seg, name)
        return bool(a) and SMALL[0] - 0x100 <= a < SMALL[1]


def compile_c(path, tagged=None, keep=None):
    """-> (Obj, '') or (None, the errors). keep: a place for the assembly"""
    text = open(path, encoding='utf-8').read()
    tg = tagged or tags(path)
    opt = build_options.options(tg[0][0], tg[0][1], text) if tg else ['old', 'early']
    older = 'early' in opt and os.path.exists(os.path.join(GCC_EARLY, 'cc1'))
    gcc = GCC_EARLY if older else GCC
    with tempfile.TemporaryDirectory(prefix='ff7psx') as d:
        i, s, o = (os.path.join(d, 'x.' + e) for e in 'iso')
        p = subprocess.run([os.path.join(gcc, 'cpp')] + CPP + ['-I' + os.path.dirname(path), path, i], capture_output=True, encoding='latin1')
        if p.returncode:
            return None, p.stderr.strip()
        level = [x for x in opt if x.startswith('O')]
        fl = ['-' + level[0] if level and f == '-O2' else f for f in FLAGS]
        p = subprocess.run([os.path.join(gcc, 'cc1'), '-quiet'] + fl + ([] if older else LATE) + [f for k, f in FORCE.items() if k in opt] + ['-G8' if 'G8' in opt else '-G0', i, '-o', s], capture_output=True, encoding='latin1')
        err = '\n'.join(x for x in p.stderr.split('\n') if x.strip() and 'In function' not in x and 'At top level' not in x)
        if p.returncode or err:
            return None, err or 'cc1 failed'
        try:
            t = aspsx.translate(open(s, encoding='latin1').read(), Small(tg[0][0] if tg else 'main', 'G8' in opt), 'old' in opt, 'early' in opt and not older, 'li' in opt)
        except ValueError as e:
            return None, str(e)
        open(s, 'w', encoding='latin1').write(t)
        if keep:
            open(keep, 'w', encoding='latin1').write(t)
        p = subprocess.run([MC, '-triple=mipsel-unknown-elf', '-mcpu=mips1', '-filetype=obj', '-o', o, s], capture_output=True, encoding='latin1')
        if p.returncode:
            return None, 'assembler: ' + p.stderr.strip()[:600]
        return Obj(open(o, 'rb').read()), ''


def trim(ws):
    ws = list(ws)
    if ws[-1:] == [0x03e00008]:                      # a file that stops in front of the last, empty slot
        ws.append(0)
    while len(ws) > 2 and ws[-1] == 0 and ws[-2] != 0x03e00008:
        ws.pop()
    return ws


class Grader:
    def __init__(self, obj, seg, where):
        """where: name -> address, for the routines this file defines"""
        self.o, self.seg, self.s, self.where, self.t = obj, seg, rom.BY[seg], where, sym.table()
        self.ti = obj.index['.text']
        self.text = obj.section(self.ti)
        self.fn = obj.functions()
        self.rel = sorted(obj.rels.get(self.ti, []))
        self.data, self.starts = {}, {}
        his = {}
        for o, t, y in self.rel:                     # where the file's code points into its own data
            w = struct.unpack_from('<I', self.text, o)[0]
            q = obj.syms[y]
            if t == 5:
                his[y, w >> 16 & 31] = w & 0xffff
            elif t == 6 and q['sec'] not in (0, 0xfff2, self.ti) and (y, w >> 21 & 31) in his:
                add = (his[y, w >> 21 & 31] << 16) + rom.s16(w & 0xffff) + (0 if q['type'] == 3 else q['value'])
                self.starts.setdefault(q['sec'], set()).add(add)

    def filled(self, sec):
        """a data section with the addresses in it filled in; code labels stay as they are"""
        if sec not in self.data:
            b = bytearray(self.o.section(sec))
            for o, t, y in self.o.rels.get(sec, []):
                q = self.o.syms[y]
                if t == 2 and q['sec'] != self.ti:
                    v = self.address(q['name']) if q['type'] != 3 else None
                    add = struct.unpack_from('<I', b, o)[0]
                    struct.pack_into('<I', b, o, 0xdeadbeef if v is None else v + add & 0xffffffff)
            self.data[sec] = bytes(b)
        return self.data[sec]

    def place(self, off):
        """an offset in our .text -> the original's address"""
        for n, (s, e) in self.fn.items():
            if s <= off < e and n in self.where:
                return self.where[n] + off - s
        return None

    def address(self, name):
        v = self.where.get(name)
        return self.t.resolve(self.seg, name) if v is None else v

    def literal(self, sec, add, va, width):
        """does the section's data at add read as the original's at va?"""
        w = rom.where(self.seg, va)
        if w is None:
            return False
        s, blob = rom.BY[w], self.filled(sec)
        jt = {o: y for o, t, y in self.o.rels.get(sec, []) if t == 2 and self.o.syms[y]['sec'] == self.ti}
        if add in jt:
            k = add
            while k in jt:
                q = self.o.syms[jt[k]]
                t = self.place(struct.unpack_from('<I', blob, k)[0] + (q['value'] if q['type'] != 3 else 0))
                if not s.holds(va + k - add) or t != s.word(va + k - add):
                    return k > add and k - add >= self.bound
                k += 4
                if k - add >= self.bound:
                    break
            return True
        if width:
            return blob[add:add + width] == s.bytes_(va, width)
        nxt = [a for a in self.adds.get(sec, set()) | self.starts.get(sec, set()) if a > add] + [o for o in jt if o > add]
        e = max(min(nxt) if nxt else len(blob), add + 1)
        x = blob[add:e].rstrip(b'\0')
        return x == s.bytes_(va, e - add)[:len(x)]

    def resolve(self, name, theirs):
        """-> (our words with relocations resolved, notes)"""
        s, e = self.fn[name]
        ws = trim(struct.unpack_from('<%dI' % ((e - s) // 4), self.text, s))
        notes, out = [], list(ws)
        rel = [((o - s) // 4, t, y) for o, t, y in self.rel if s <= o < e and (o - s) // 4 < len(ws)]
        self.adds, self.bound = {}, 1 << 30
        got, mate, last = {}, {}, {}
        his = [(i, y) for i, t, y in rel if t == 5]
        for i, t, y in rel:
            if t == 6:
                hs = [j for j, z in his if z == y and j < i]
                hh = [j for j in hs if (ws[j] >> 16) & 31 == (ws[i] >> 21) & 31] or hs
                if not hh:
                    notes.append('%lo without %hi')
                    continue
                mate[i] = hh[-1]
        value = {i: ((ws[h] & 0xffff) << 16) + rom.s16(ws[i] & 0xffff) & 0xffffffff for i, h in mate.items()}
        for i, t, y in rel:
            q = self.o.syms[y]
            if t == 6 and i in value and (q['type'] == 3 or q['name'].startswith(('.L', '$L')) or q['sec'] not in (0, 0xfff2) and q['name'] not in self.fn):
                self.adds.setdefault(q['sec'], set()).add(value[i] + (0 if q['type'] == 3 else q['value']))
        for i, t, y in rel:
            q = self.o.syms[y]
            local = q['sec'] not in (0, 0xfff2)
            if t == 6 and i in value:
                add = value[i]
                if local and q['sec'] == self.ti:
                    tgt = self.place(add + q['value'])
                elif local:
                    a = theirs[mate[i]] if mate[i] < len(theirs) else 0
                    b = theirs[i] if i < len(theirs) else 0
                    tgt = ((a & 0xffff) << 16) + rom.s16(b & 0xffff) & 0xffffffff
                    j = next((k for k in range(i, max(-1, i - 16), -1) if ws[k] >> 26 == 11), None)
                    self.bound = 4 * (ws[j] & 0xffff) if j is not None else 1 << 30
                    if not self.literal(q['sec'], add + (0 if q['type'] == 3 else q['value']), tgt, mips.WIDTH.get(mips.decode(ws[i]).m)):
                        notes.append('literal %s+0x%X is not at %08X' % (self.o.secs[q['sec']]['name'], add, tgt))
                        continue
                else:
                    v = self.address(q['name'])
                    tgt = None if v is None else v + add & 0xffffffff
                if tgt is None:
                    notes.append('no address for ' + (q['name'] or '.text'))
                    continue
                got[i] = tgt
                out[i] = ws[i] & 0xffff0000 | tgt & 0xffff
                out[mate[i]] = ws[mate[i]] & 0xffff0000 | (tgt + 0x8000 >> 16) & 0xffff
            elif t == 7:
                v = self.address(q['name'])
                if v is None:
                    notes.append('no address for ' + q['name'])
                    continue
                out[i] = ws[i] & 0xffff0000 | v + rom.s16(ws[i] & 0xffff) - GP & 0xffff
            elif t == 4:
                add = (ws[i] & 0x3ffffff) << 2
                v = self.place(add + q['value']) if local else self.address(q['name'])
                if v is None:
                    notes.append('no address for ' + (q['name'] or 'a jump'))
                    continue
                out[i] = ws[i] & 0xfc000000 | (v + (0 if local else add) >> 2) & 0x3ffffff
        return out, notes

    def grade(self, name, va):
        f = codemap.get(self.seg, va)
        theirs = trim(i.w for i in f.ins)
        ours, notes = self.resolve(name, theirs)
        n = max(len(ours), len(theirs))
        if len(ours) == len(theirs):
            d = sum(a != b for a, b in zip(ours, theirs))
        else:
            d = n - sum(b.size for b in difflib.SequenceMatcher(None, ours, theirs, autojunk=False).get_matching_blocks())
            notes.insert(0, '%d words for %d' % (len(ours), len(theirs)))
        st = 'EXACT' if d == 0 and len(ours) == len(theirs) and not notes else 'SIZE' if len(ours) != len(theirs) else 'DIFF'
        return dict(status=st, words=len(theirs), different=d, note='; '.join(dict.fromkeys(notes))[:200], ours=ours, theirs=theirs)


def text(w, pc, t, seg, regs=None):
    i = mips.decode(w, pc)
    if i.m == 'jal':
        return 'jal ' + t.of(seg, i.target, True)
    return re.sub(r'L([0-9A-F]{8})', lambda m: '%+d' % ((int(m.group(1), 16) - pc) // 4), repr(i))


def diff(r, va, t, seg):
    """original against compiled, lined up by operation; runs that agree are one line"""
    A = [text(w, va + 4 * k, t, seg) for k, w in enumerate(r['theirs'])]
    B = [text(w, va + 4 * k, t, seg) for k, w in enumerate(r['ours'])]
    ka, kb = [x.split()[0] for x in A], [x.split()[0] for x in B]
    out, same = [], 0

    def flush():
        nonlocal same
        if same:
            out.append('   = %d' % same)
        same = 0
    for op, a, b, c, d in difflib.SequenceMatcher(None, ka, kb, autojunk=False).get_opcodes():
        if op == 'equal':
            for x, y, z in zip(A[a:b], B[c:d], range(a, b)):
                if x == y:
                    same += 1
                else:
                    flush()
                    out.append(' r %-3d %-36s | %s' % (z, x, y))
        else:
            flush()
            out += [' - %-3d %s' % (z, A[z]) for z in range(a, b)] + [' +     %s' % x for x in B[c:d]]
    flush()
    return out


def run(path):
    rel = os.path.relpath(path, rom.ROOT)
    tg = tags(path)
    size = lambda s, va: len(codemap.get(s, va).ins) if codemap.get(s, va) else 0

    def row(s, va, n, st, w=0, d=0, note='', r=None):
        return dict(segment=s, address='%08X' % va, name=n, file=rel, status=st, words=w, different=d, note=note, r=r)
    if not tg and ALL_TAG.search(open(path, encoding='utf-8').read()):
        return [], ''                                # its routines are all of the other release
    if not tg:
        return [row('', 0, '', 'ERROR', note='no @routine tag')], 'no @routine tag'
    if len({s for s, _, _ in tg}) > 1:
        return [row('', 0, '', 'ERROR', note='routines of two segments')], 'routines of two segments'
    seg = tg[0][0]
    if seg not in rom.BY:
        return [row(seg, 0, '', 'ERROR', note='no such segment')], 'no such segment: ' + seg
    o, err = compile_c(path, tg)
    if o is None:
        return [row(s, va, n, 'ERROR', size(s, va), 0, next((x for x in err.split('\n') if re.match(r'\S+:\d+: (?!In file|warning)', x)), err.split('\n')[0])[:300]) for s, va, n in tg], err
    g, out = Grader(o, seg, {n: va for _, va, n in tg}), []
    for s, va, n in tg:
        if not size(s, va):
            out.append(row(s, va, n, 'NOWHERE', note='no routine starts there'))
        elif n not in g.fn:
            out.append(row(s, va, n, 'MISSING', size(s, va), note='the file defines no such function'))
        else:
            r = g.grade(n, va)
            out.append(row(s, va, n, r['status'], r['words'], r['different'], r['note'], r))
    known = {n for _, _, n in tg}
    out += [row(seg, 0, n, 'UNTAGGED', note='defined without a header') for n in g.fn if n not in known]
    return out, ''


def sources():
    return sorted(os.path.join(d, f) for d, _, fs in os.walk(rom.SRC) for f in fs if f.endswith('.c'))


def grade_all(paths, jobs=4):
    sym.table()
    if len(paths) == 1:
        return [run(paths[0])]
    with multiprocessing.get_context('fork').Pool(min(jobs, len(paths) or 1)) as p:
        return p.map(run, paths, chunksize=2)


def main():
    a = sys.argv[1:]
    check, local = '--check' in a, '--local' in a
    a = [x for x in a if x not in ('--check', '--local')]
    dd = None
    if '--diff' in a:
        k = a.index('--diff')
        dd = a[k + 1]
        del a[k:k + 2]
    paths = [os.path.abspath(x) for x in a] or [p for p in sources() if tags(p) or not ALL_TAG.search(open(p, encoding='utf-8').read())]
    if not check and any(not os.path.abspath(p).startswith(rom.SRC + os.sep) for p in paths):
        local = True                                 # only what lies in the tree goes into grade.csv
    res = grade_all(paths)
    if check:
        bad = 0
        for p, (rows, err) in zip(paths, res):
            msgs = [err] if err else ['%s %s: %s %s' % (r['address'], r['name'], r['status'], r['note']) for r in rows if r['status'] in ('NOWHERE', 'MISSING', 'UNTAGGED')] + \
                sorted({x for r in rows for x in r['note'].split('; ') if x.startswith('no address')})
            bad += bool(msgs)
            if msgs:
                print(os.path.relpath(p, rom.ROOT))
                print('\n'.join('    ' + x for x in msgs))
        print('%d files, %d with something to correct' % (len(paths), bad))
        return bool(bad)
    rows = [r for rs, _ in res for r in rs]
    if dd:
        os.makedirs(dd, exist_ok=True)
        t = sym.table()
        for p, (rs, _) in zip(paths, res):
            lines = []
            for r in rs:
                if r['r'] and r['status'] != 'EXACT':
                    lines += ['', '## %s %s %s %d of %d words %s' % (r['address'], r['name'], r['status'], r['different'], r['words'], r['note'])]
                    lines += diff(r['r'], int(r['address'], 16), t, r['segment'])
            n = os.path.basename(p)[:-2]
            if sum(os.path.basename(q)[:-2] == n for q in paths) > 1:
                n = os.path.basename(os.path.dirname(p)) + '_' + n
            open(os.path.join(dd, n + '.diff'), 'w').write('\n'.join(lines) + '\n')
    if local:
        for r in rows:
            if r['status'] != 'EXACT':
                print(r['address'], r['name'], r['status'], '%s of %s' % (r['different'], r['words']), os.path.basename(r['file']), r['note'])
        print('%d of %d exact, %d of %d bytes' % (sum(r['status'] == 'EXACT' for r in rows), len(rows), sum(4 * r['words'] for r in rows if r['status'] == 'EXACT'), sum(4 * r['words'] for r in rows)))
        return 0
    keep = []
    if a and os.path.exists(RESULT):
        mine = {os.path.relpath(p, rom.ROOT) for p in paths}
        keep = [r for r in csv.DictReader(open(RESULT)) if r['file'] not in mine]
    cols = 'segment address name file status words different note'.split()
    for r in rows:
        r.pop('r', None)
    os.makedirs(rom.BUILD, exist_ok=True)
    tmp = RESULT + '.%d' % os.getpid()
    with open(tmp, 'w', newline='') as fh:
        w = csv.DictWriter(fh, cols, lineterminator='\n')
        w.writeheader()
        w.writerows(sorted(keep + rows, key=lambda r: (r['segment'], r['address'], r['name'])))
    os.replace(tmp, RESULT)
    twice = {}
    for r in keep + rows:
        twice.setdefault((r['segment'], r['address']), set()).add(r['file'])
    for (s, x), f in sorted(twice.items()):
        if len(f) > 1:
            print('written twice: %s %s in %s' % (s, x, ' '.join(sorted(f))))
    tot = {}
    for r in rows:
        n, b = tot.get(r['status'], (0, 0))
        tot[r['status']] = (n + 1, b + 4 * int(r['words']))
    for k in sorted(tot):
        print('%-9s %5d routines %8d bytes' % (k, *tot[k]))
    return 0


if __name__ == '__main__':
    sys.exit(main())
