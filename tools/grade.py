#!/usr/bin/env python3
"""Compile the source and compare every function with ff7.exe, byte for byte.

    python3 tools/grade.py                    every .cpp under src
    python3 tools/grade.py FILE...            these files; the others keep their last verdict
    python3 tools/grade.py --check [FILE...]  compile only: errors, tags with no function,
                                              functions with no tag
    python3 tools/grade.py --diffs [FILE...]  also write DIR/diff/<file>.diff: each function that
                                              is not exact, original against compiled
    python3 tools/grade.py --diff 0xVA...     print that for one function, from the object
                                              already built; compiles nothing
      -j N       that many compilers at once (default: one for each core)
      --out DIR  where objects and results go (default: build/match)
      --fresh    compile again even what has not changed

The compiler is VC++ 5.0 SP3: /nologo /Od /W3 /I include /c. A file may name other code
generation flags on a line of its own, and they take the place of /Od:

    /* @flags /Od /Oi */

A function is tagged above its definition: @implements 0x0041FB14 ff7 RunActorScript, or
@draft for one still being written. It is EXACT when every byte outside relocations is the
original's and every relocation leads where the original's does:

  calls, globals       by address: from the name itself (func_0041FB14, D_00BE3A68), from its tag,
                       from config/names.csv, from the comment beside its declaration in
                       include/ or src/ (extern int g_x; /* 0xbe3a68 */), from config/library.csv
  imports              the slot of that name in the import table
  strings, constants,  by content: the original's bytes at the address it uses
  unnamed data
  jump and byte tables part of the function's own code, compared with it

A name with no known address is accepted when all its uses in the tree lead to one address.
DIR/implied.csv lists those.

Where a function does not compile, it alone is set aside and the rest of the file is graded.

DIR/grade.csv: va,name,file,tag,size,status,diff_bytes,first_diff,reason, where status is EXACT, DIFF,
COMPILE-ERROR or MISSING (tagged, not defined).
"""
import bisect
import collections
import csv
import difflib
import fcntl
import glob
import hashlib
import json
import multiprocessing
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'src')
INCLUDE = os.path.join(ROOT, 'include')
CONFIG = os.path.join(ROOT, 'config')
OUT = os.path.join(ROOT, 'build', 'match')
EXE = os.path.join(ROOT, 'orig', 'ff7.exe')
WINE = os.path.join(ROOT, 'tools', 'wine.sh')
MSVC = os.path.join(ROOT, 'tools', 'msvc5sp3')
COLUMNS = 'va name file tag size status diff_bytes first_diff reason'.split()
STATUSES = 'EXACT', 'DIFF', 'COMPILE-ERROR', 'MISSING'
DIR32, REL32 = 0x06, 0x14

TAG = re.compile(r'@(implements|behaves|draft)\s+0x([0-9A-Fa-f]{1,8})\s+ff7\s+([A-Za-z_~][\w:~]*)')
# code the compiler makes for a function: the clean-up of a new when the constructor throws
MADE = re.compile(r'@made\s+0x([0-9A-Fa-f]{1,8})\s+ff7\s+by\s+([A-Za-z_~][\w:~]*)')
FLAGS = re.compile(r'@flags\s+([^*\n]+)')
SKIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'', re.S)
DIRECTIVE = re.compile(r'^[ \t]*#(?:[^\n]*\\\n)*[^\n]*', re.M)
TOKEN = re.compile(r'(?:(?:func|FUN|D|DAT)_([0-9A-Fa-f]{8})|g_(?=[a-f]*\d)([0-9a-f]{6}))$')


# ---------------------------------------------------------------- the source

def read(path):
    with open(path, encoding='latin-1', newline='') as f:
        return f.read().replace('\r\n', '\n')


def sources():
    return sorted(glob.glob(os.path.join(SRC, '**', '*.cpp'), recursive=True))


def headers():
    return sorted(p for d in (INCLUDE, SRC) for p in glob.glob(os.path.join(d, '**', '*.h'), recursive=True))


def spaces(m):
    return re.sub(r'[^\n]', ' ', m.group(0))


def blank(text, directives=False):
    """the text with comments and strings (and preprocessor lines) made spaces, every offset kept"""
    text = SKIP.sub(spaces, text)
    return DIRECTIVE.sub(spaces, text) if directives else text


def closing(code, i, pair='{}'):
    """the offset of the bracket that closes the one at i, or None"""
    rx, depth = re.compile('[%s]' % re.escape(pair)), 0
    for m in rx.finditer(code, i):
        depth += 1 if m.group(0) == pair[0] else -1
        if not depth:
            return m.start()
    return None


class Fn:
    """A tagged function of a source: tag, va, name; start (its header), after (where the tag's
    comment ends) and end (the next one's header); at, open and close: its name and its braces."""
    __slots__ = 'tag va name start after end at open close header'.split()


def functions(text, code=None):
    """the tagged functions of a source, in its order"""
    code = blank(text, True) if code is None else code
    comments = [m.span() for m in SKIP.finditer(text) if m.group(0)[0] == '/']
    starts, out = [a for a, _ in comments], []
    for m in TAG.finditer(text):
        k = bisect.bisect_right(starts, m.start()) - 1
        if k < 0 or m.start() >= comments[k][1]:
            continue
        f = Fn()
        f.tag, f.va, f.name, f.after = m.group(1), int(m.group(2), 16), m.group(3), comments[k][1]
        f.start = comments[k][0]
        while k and not text[comments[k - 1][1]:f.start].strip() and not TAG.search(text, *comments[k - 1]):
            k -= 1
            f.start = comments[k][0]
        f.header = text[f.start:f.after]
        out.append(f)
    for f, nxt in zip(out, out[1:] + [None]):
        f.end = max(nxt.start, f.after) if nxt else len(text)
        f.at = f.open = f.close = None
        for m in re.finditer(r'(?<![\w~])%s\s*\(' % re.escape(f.name.split('::')[-1]), code[f.after:f.end]):
            p = closing(code, f.after + m.end() - 1, '()')
            r = p and re.compile(r'\)\s*(?:const\b\s*)?(?::[^;{}]*)?\{').match(code, p)
            if r:
                f.at, f.open, f.close = f.after + m.start(), r.end() - 1, closing(code[:f.end], r.end() - 1)
                break
    return out


def flags(text):
    m = FLAGS.search(text)
    return m.group(1).split() if m else ['/Od']


# ---------------------------------------------------------------- the original

class Image:
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        pe, = struct.unpack_from('<I', d, 0x3c)
        n, = struct.unpack_from('<H', d, pe + 6)
        opt = pe + 24
        sec = opt + struct.unpack_from('<H', d, pe + 20)[0]
        self.base, = struct.unpack_from('<I', d, opt + 28)
        self.secs = []
        for i in range(n):
            size, rva, raw, off = struct.unpack_from('<4I', d, sec + 40 * i + 8)
            self.secs.append((self.base + rva, max(size, raw), raw, off, d[sec + 40 * i:sec + 40 * i + 8].rstrip(b'\0').decode()))
        self.text = next(s for s in self.secs if s[4] == '.text')
        self.imports, self.thunks = collections.defaultdict(set), collections.defaultdict(set)
        at = self.base + struct.unpack_from('<I', d, opt + 104)[0]
        while True:
            names, _, _, dll, iat = struct.unpack('<5I', self.read(at, 20))
            if not dll:
                break
            k = 0
            while True:
                v = self.word(self.base + (names or iat) + 4 * k)
                if not v:
                    break
                if not v >> 31:
                    self.imports[self.string(self.base + v + 2)].add(self.base + iat + 4 * k)
                k += 1
            at += 20
        slot = {va: n for n, vas in self.imports.items() for va in vas}
        va, _, raw, off, _ = self.text
        for m in re.finditer(rb'\xff\x25(....)', d[off:off + raw], re.S):       # jmp [slot]
            n = slot.get(struct.unpack('<I', m.group(1))[0])
            if n:
                self.thunks[n].add(va + m.start())

    def holds(self, va):
        return any(a <= va < a + n for a, n, *_ in self.secs)

    def read(self, va, n):
        """n bytes at va; what the file does not hold is zero"""
        for a, size, raw, off, _ in self.secs:
            if a <= va < a + size:
                k = va - a
                b = self.d[off + k:off + min(k + n, raw)] if k < raw else b''
                return b + bytes(n - len(b))
        return bytes(n)

    def word(self, va):
        return struct.unpack('<I', self.read(va, 4))[0]

    def string(self, va):
        out = b''
        while b'\0' not in out:
            out += self.read(va + len(out), 64)
        return out[:out.index(b'\0')].decode('latin-1')


def table(name):
    p = os.path.join(CONFIG, name)
    if not os.path.exists(p):
        return []
    with open(p, encoding='utf-8-sig', newline='') as f:
        return [{k: (v or '').strip() for k, v in r.items() if k} for r in csv.DictReader(f)]


def number(s):
    return int(s, 0) if s[:2].lower() == '0x' else int(s, 16)


class Sizes:
    """va -> (size of the code, end of the tables after it or None)"""

    def __init__(self):
        self.of = {}
        for t in ('ghidra_functions.csv', 'functions.csv', 'library.csv', 'tus.csv'):
            for r in table(t):
                try:
                    va = number(r['va'])
                    self.of[va] = int(r['size'], 0), number(r['end']) if r.get('end') else self.of.get(va, (0, None))[1]
                except (KeyError, ValueError):
                    continue
        self.starts = sorted(self.of)

    def next(self, va):
        i = bisect.bisect_right(self.starts, va)
        return self.starts[i] if i < len(self.starts) else 1 << 32


def token_address(name):
    m = TOKEN.match(name)
    return int(m.group(1) or m.group(2), 16) if m else None


def plain(sym):
    """a symbol of an object file -> the name its source uses"""
    if sym[:1] == '?':
        m = re.match(r'\?\?([01]|_7)((?:\w+@)+)@', sym)
        if m:
            path = m.group(2).split('@')[-2::-1]
            return '::'.join(path + [{'0': path[-1], '1': '~' + path[-1], '_7': 'vftable'}[m.group(1)]])
        m = re.match(r'\?(\w+)@((?:\w+@)*)@', sym)
        if m:
            return '::'.join(m.group(2).split('@')[-2::-1] + [m.group(1)])
        m = re.match(r'\?(\w+)@', sym)                  # a static inside a function
        return m.group(1) if m else sym
    if sym[:6] == '__imp_':
        return plain(sym[6:])
    if sym[:1] in '_@':
        return re.sub(r'@\d+$', '', sym[1:])
    return sym


class Known:
    """name -> the addresses it may stand for"""
    EXTERN = re.compile(r'^[ \t]*extern\s+(?!")([^;=\n]*?);[ \t]*/\*\s*(?:base\s+)?0x([0-9A-Fa-f]{5,8})\b(?!\.\.)', re.M)
    PROTO = re.compile(r'^[^\n;#/]*?\b(\w+)\s*\([^;\n]*\)[ \t]*;[ \t]*/\*\s*0x([0-9A-Fa-f]{5,8})\b', re.M)

    def __init__(self, image):
        self.image = image
        first, declared, lib = (collections.defaultdict(set) for _ in range(3))
        for p in sources():
            for _, va, name in TAG.findall(read(p)):
                first[name].add(int(va, 16))
        for r in table('names.csv'):
            va = token_address(r.get('token', ''))
            if va is not None and r.get('name'):
                first[r['name']].add(va)
        for p in headers() + sources():
            s = read(p)
            for decl, va in self.EXTERN.findall(s):
                m = re.search(r'\(\s*\*\s*(\w+)', decl) or (None if ',' in decl or '(' in decl else re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$', decl))
                if m:
                    declared[m.group(1)].add(int(va, 16))
            for name, va in self.PROTO.findall(s):
                declared[name].add(int(va, 16))
        for t in ('library.csv', 'ghidra_functions.csv'):
            for r in table(t):
                n = r.get('name', '')
                if n and not n.startswith('FUN_'):
                    for x in {n, plain(n)}:
                        lib[x].add(number(r['va']))
        self.tables = first, declared, lib
        # operator new and delete, which the compiler calls by these names in new, delete and their clean-up
        self.special = {'__except_list': {0}, '??2@YAPAXI@Z': {0x65E6F0}, '??3@YAXPAX@Z': {0x65E70A}}
        self.cache = {}

    def of(self, sym):
        """the addresses of a symbol, empty when nobody has said"""
        if sym not in self.cache:
            self.cache[sym] = self._of(sym)
        return self.cache[sym]

    def _of(self, sym):
        if sym in self.special:
            return self.special[sym]
        if sym.startswith('__imp_'):
            return self.image.imports.get(plain(sym[6:]), set())
        name = plain(sym)
        va = token_address(name.split('::')[-1])
        if va is not None:
            return {va}
        for t in self.tables:
            hit = t.get(name, set()) | t.get(sym, set())
            if hit:
                return hit
        return self.image.thunks.get(name, set())

    def names(self):
        """address -> name"""
        out = {}
        for t in reversed(self.tables):
            for n, vas in t.items():
                for va in vas:
                    out[va] = n
        for n, vas in self.image.imports.items():
            for va in vas:
                out[va] = n
        return out


# ---------------------------------------------------------------- the object

class Obj:
    """A COFF object file: sections, symbols, relocations."""

    def __init__(self, d):
        nsec, = struct.unpack_from('<H', d, 2)
        symp, nsym = struct.unpack_from('<II', d, 8)
        strings = symp + 18 * nsym

        def name(raw):
            if raw[:4] == b'\0\0\0\0':
                o = strings + struct.unpack_from('<I', raw, 4)[0]
                return d[o:d.index(b'\0', o)].decode('latin-1')
            return raw.rstrip(b'\0').decode('latin-1')
        self.secs = []                                  # name, bytes, {offset: (symbol, type)}
        for i in range(nsec):
            raw, _, _, size, off, roff, _, nrel, _, ch = struct.unpack_from('<8sIIIIIIHHI', d, 20 + 40 * i)
            blob = d[off:off + size] if off and not ch & 0x80 else bytes(size)
            self.secs.append((raw.rstrip(b'\0').decode('latin-1'), blob,
                              {o: (s, t) for o, s, t in struct.iter_unpack('<IIH', d[roff:roff + 10 * nrel])}))
        self.syms, aux = [], 0                          # name, value, section (from 1), type, class
        for raw, value, sec, typ, cls, n in struct.iter_unpack('<8sIhHBB', d[symp:strings]):
            if aux:
                aux -= 1
                self.syms.append(None)
                continue
            self.syms.append((name(raw), value, sec, typ, cls))
            aux = n
        marks, fns = collections.defaultdict(set), collections.defaultdict(list)
        for s in self.syms:
            if s and s[2] > 0:
                if s[4] in (2, 3):
                    marks[s[2]].add(s[1])
                if s[3] == 0x20 and self.code(s[2]):
                    fns[s[2]].append((s[1], s[0]))
        self.marks = {k: sorted(v) for k, v in marks.items()}
        self.fns = []                                   # section, start, end, symbol, in order
        for sec, l in sorted(fns.items()):
            l.sort()
            for (a, n), b in zip(l, [v for v, _ in l[1:]] + [len(self.secs[sec - 1][1])]):
                self.fns.append((sec, a, b, n))

    def code(self, sec):
        return self.secs[sec - 1][0].startswith('.text')

    def extent(self, sec, off):
        """the end of the data object at off"""
        m = self.marks.get(sec, [])
        i = bisect.bisect_right(m, off)
        return m[i] if i < len(m) else len(self.secs[sec - 1][1])


class Grader:
    def __init__(self, obj, tagged):
        """tagged: the Fn of the source that ought to be in the object"""
        self.o, self.where = obj, {}
        self.open = set()                               # the data same() is comparing right now
        self.also = []                                  # code outside the function that same() found alike
        self.spans = {}                                 # section -> [(start, end, va)]
        by = collections.defaultdict(list)
        for f in obj.fns:
            by[plain(f[3])].append(f)
        for f in tagged:
            l = by.get(f.name)
            if l:
                s = self.where[f] = l.pop(0) if len(l) > 1 else l[0]
                self.spans.setdefault(s[0], []).append((s[1], s[2], f.va))
        for l in self.spans.values():
            l.sort()

    def place(self, sec, off):
        """an offset in our code -> the original's address, for a tagged function"""
        l = self.spans.get(sec, [])
        i = bisect.bisect_right(l, (off, 1 << 40, 0)) - 1
        return l[i][2] + off - l[i][0] if i >= 0 and off < l[i][1] else None

    def width(self, sec, off):
        """bytes a floating point instruction reads at the absolute address in its field at off"""
        b = self.o.secs[sec - 1][1]
        if off >= 2 and b[off - 1] & 0xC7 == 5:
            return {0xD8: 4, 0xD9: 4, 0xDA: 4, 0xDB: 4, 0xDC: 8, 0xDD: 8, 0xDE: 2, 0xDF: 2}.get(b[off - 2], 0)
        return 0

    def same(self, sec, off, va, width=0, depth=0):
        """does our unnamed data at off read as the original's at va?"""
        name, blob, rel = self.o.secs[sec - 1]
        end = self.o.extent(sec, off)
        n = min(width, end - off) if width else end - off
        ours = blob[off:off + n]
        if not width:                                   # what aligns the next object is not data
            cut = max([len(ours.rstrip(b'\0')) + 1, n - 7] + [o + 4 - off for o in rel if off <= o < off + n])
            ours = ours[:cut]
        if not ours or depth > 8 or not IMAGE.holds(va):
            return False
        theirs = IMAGE.read(va, len(ours))
        rels = [o for o in rel if off <= o < off + len(ours)]
        if not rels:
            return ours == theirs
        if (sec, off, va) in self.open:                 # handler, tables and clean-up code lead back to each other;
            return True                                 # the comparison further out has the last word
        self.open.add((sec, off, va))
        try:
            mask = bytearray(ours)
            for o in rels:
                k = o - off
                if k + 4 > len(ours) or self.check(sec, o, struct.unpack_from('<I', theirs, k)[0], va + k, depth + 1)[0] != 'ok':
                    return False
                mask[k:k + 4] = theirs[k:k + 4]
            if bytes(mask) != theirs:
                return False
            if self.o.code(sec):
                self.also.append((va, va + len(ours)))
            return True
        finally:
            self.open.discard((sec, off, va))

    def check(self, sec, off, field, site, depth=0):
        """Does the relocation at off lead where the original's does, whose field at the address
        site holds this? -> ('ok', ''), ('bad', why), or ('implied', (symbol, address))"""
        _, blob, rel = self.o.secs[sec - 1]
        k, typ = rel[off]
        name, value, home, _, cls = self.o.syms[k]
        add, = struct.unpack_from('<i', blob, off)
        goes = (site + 4 + field if typ == REL32 else field) & 0xffffffff
        base = (goes - add) & 0xffffffff
        if home == -1:
            return ('ok', '') if base == value else ('bad', '%s is 0x%X, not 0x%X' % (name, value, base))
        if home > 0 and self.o.code(home):
            va = self.place(home, value + add)
            if va is not None:
                if va == goes:
                    return 'ok', ''
                what = 'a jump or table label' if cls == 6 else plain(name)
                return 'bad', '%s is at 0x%08X, the original uses 0x%08X' % (what, va, goes)
        vas = KNOWN.of(name) if cls != 6 and name[:1] != '$' else ()
        if vas:
            if base in vas:
                return 'ok', ''
            return 'bad', '%s is 0x%08X, the original uses 0x%08X' % (plain(name), min(vas), base)
        if home > 0 and self.o.secs[home - 1][0] != '.bss':
            at, va = (value, base) if cls != 3 or name[:1] != '.' else (value + add, goes)
            w = self.width(sec, off) if self.o.code(sec) else 0
            if self.same(home, at, va, w, depth):
                return 'ok', ''
            return 'bad', '%s is not what the original has at 0x%08X' % (self.literal(home, at, w), va)
        if name.startswith('__imp_'):
            return 'bad', 'no import is named %s' % plain(name[6:])
        return 'implied', (plain(name), base)

    def literal(self, sec, off, width=0):
        """our unnamed data at off, to read"""
        blob = self.o.secs[sec - 1][1]
        b = blob[off:self.o.extent(sec, off)]
        if width in (4, 8) and len(b) >= width:
            return '%.9g%s' % (struct.unpack_from('<f' if width == 4 else '<d', b)[0], 'f' if width == 4 else '')
        s = b.split(b'\0')[0]
        if s and all(9 <= c < 127 for c in s):
            return '"%s"' % s.decode('latin-1').encode('unicode_escape').decode()[:60]
        return 'data %s' % b[:8].hex(' ')

    def tables(self, sec, a, b):
        """where a function's code ends and its jump tables begin"""
        rel, end = self.o.secs[sec - 1][2], b
        for o in rel:
            if a <= o < b and rel[o][1] == DIR32:
                s = self.o.syms[rel[o][0]]
                if s[2] == sec and s[4] == 6:
                    t = s[1] + struct.unpack_from('<i', self.o.secs[sec - 1][1], o)[0]
                    if o < t < end:                     # code points on to a table, a table back to code
                        end = t
        return end

    def grade(self, f):
        """-> dict(size, status, diff_bytes, first_diff, reason, implied)"""
        sec, a, b, _ = self.where[f]
        _, blob, rel = self.o.secs[sec - 1]
        size, end = SIZES.of.get(f.va, (0, None))
        ours, code = blob[a:b], self.tables(sec, a, b) - a
        while len(ours) > max(size, 1) and ours[-1] in (0x90, 0xCC):    # what aligns the next function
            ours = ours[:-1]
        n = len(ours)
        code = min(code, n)
        room = end - f.va if end else max(size, min(size + n - code, SIZES.next(f.va) - f.va)) if size else n
        theirs = IMAGE.read(f.va, max(n, room))
        fields = sorted(o - a for o in rel if a <= o < a + n)
        x, y = bytearray(ours), bytearray(theirs[:n])
        wrong, implied = {}, []
        for o in fields:
            x[o:o + 4] = y[o:o + 4] = b'\0\0\0\0'
            what, why = self.check(sec, a + o, struct.unpack_from('<I', theirs + b'\0\0\0\0', o)[0], f.va + o)
            if what == 'bad':
                wrong[o] = why
            elif what == 'implied':
                implied.append((why[0], why[1], o))
        first, bad = None, 0
        if x != y:
            at = [i for i, (p, q) in enumerate(zip(x, y)) if p != q]
            first, bad = at[0], len(at)
        note = []
        fits = n == room if end else n >= size
        if not fits or (first is not None and code != size and size):
            note.append('%d bytes of code for %d' % (code, size) if code != size else '%d bytes with its tables for %d' % (n, room))
            bad += abs(n - room)
            first = min(n, room) if first is None else first
        if wrong and (first is None or min(wrong) < first):
            first = min(wrong)
            note.append(wrong[first])
        elif first is not None and first < n:
            note.append('the code differs' if first < code else 'a table differs')
        bad += 4 * len(wrong)
        if not size:
            note.append('no table in config/ has a function at this address')
        elif first is None and f.va + n > SIZES.next(f.va):
            note.append('covers 0x%08X, listed as a function of its own' % SIZES.next(f.va))
        return dict(size=size or n, status='EXACT' if first is None else 'DIFF', diff_bytes=bad,
                    first_diff='' if first is None else '+0x%X' % first, reason='; '.join(note), implied=implied if first is None else [])


# ---------------------------------------------------------------- compiling

SYNTAX = {'C2059', 'C2061', 'C2062', 'C2143', 'C2144', 'C2146', 'C2334', 'C2447', 'C2448', 'C2601', 'C2630', 'C1004', 'C1903'}
ERROR = re.compile(r'^(?:(.*?)\((\d+)\) : )?(?:fatal |Command line )?error ([CD]\d+)\s*: (.*)$')


def dos(path):
    return 'Z:' + os.path.abspath(path).replace('/', '\\')


def wine(args, **kw):
    return subprocess.run(['sh', WINE] + args, capture_output=True, text=True, errors='replace', stdin=subprocess.DEVNULL, **kw)


class Prefix:
    """Wine kept up while the compilers run, so that they share one server and none has to boot it."""

    def __enter__(self):
        self.p = subprocess.Popen(['sh', WINE, 'cmd', '/q', '/d', '/c', 'echo up& set /p x='], stdin=subprocess.PIPE,
                                  stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        if b'up' not in self.p.stdout.readline():
            raise SystemExit('grade: Wine does not start (tools/wine.sh); run setup.sh')
        return self

    def __exit__(self, *_):
        try:
            self.p.communicate(b'\r\n', timeout=20)
        except (subprocess.TimeoutExpired, BrokenPipeError, ValueError):
            self.p.kill()


def run_cl(text, src, opts):
    """compile this text as the file src -> (object or None, [(line or 0, code, message, ours?)])"""
    base = os.path.basename(src)
    os.makedirs(os.path.join(OUT, 'work'), exist_ok=True)
    work = tempfile.mkdtemp(dir=os.path.join(OUT, 'work'))
    try:
        with open(os.path.join(work, base), 'w', encoding='latin-1', newline='') as f:
            f.write(text)
        with open(os.path.join(work, 'cl.rsp'), 'w', newline='') as f:
            f.write('/nologo %s /W3 /I"%s" /I"%s" /c "%s" /Foout.obj /Fdout.pdb\r\n' % (
                ' '.join(opts), dos(INCLUDE), dos(os.path.dirname(src)), base))
        with open(os.path.join(work, 'job.bat'), 'w', newline='') as f:
            f.write('\r\n'.join(['@echo off', 'set TMP=' + dos(work), 'set TEMP=' + dos(work),
                                 'set INCLUDE=' + dos(os.path.join(MSVC, 'include')),
                                 dos(os.path.join(MSVC, 'bin', 'CL.EXE')) + ' @cl.rsp', '']))
        out = os.path.join(work, 'out.obj')
        for _ in range(2):
            try:
                p = wine(['cmd', '/d', '/c', 'job.bat'], cwd=work, timeout=900)
                said = p.stdout + p.stderr
            except subprocess.TimeoutExpired:
                said = 'error C0000: the compiler ran for 15 minutes'
            errs = []
            for l in said.splitlines():
                m = ERROR.match(l.strip())
                if m:
                    mine = bool(m.group(1)) and re.split(r'[\\/]', m.group(1))[-1].lower() == base.lower()
                    errs.append((int(m.group(2) or 0), m.group(3), m.group(4) if mine or not m.group(1) else
                                 '%s(%s): %s' % (re.split(r'[\\/]', m.group(1))[-1], m.group(2), m.group(4)), mine))
            if errs or os.path.exists(out):
                break
        if errs or not os.path.exists(out):
            return None, errs or [(0, 'C0000', 'no object: ' + (said.strip()[-300:] or 'the compiler said nothing'), False)]
        return open(out, 'rb').read(), []
    finally:
        shutil.rmtree(work, ignore_errors=True)


def precompile(text, opts):
    """Sources that begin with #include "game.h" share one precompiled copy of it -> its options"""
    if blank(text, False).split(None, 1)[:1] != ['#include'] or '#include "game.h"' not in text[:400]:
        return []
    key = hashlib.sha1((HEADERS + ' '.join(opts)).encode('latin-1')).hexdigest()[:16]
    pch = os.path.join(OUT, 'pch', key + '.pch')
    if not os.path.exists(pch):
        os.makedirs(os.path.dirname(pch), exist_ok=True)
        tmp = '%s.%d' % (pch, os.getpid())
        blob, _ = run_cl('#include "game.h"\n', os.path.join(SRC, 'game.cpp'), opts + ['/Ycgame.h', '/Fp"%s"' % dos(tmp)])
        if blob is None:
            return []
        os.replace(tmp, pch)
    return ['/Yugame.h', '/Fp"%s"' % dos(pch)]


def cached(src, text, opts):
    out, notes = objects(src)
    key = hashlib.sha1('\0'.join([HEADERS, ' '.join(opts), os.path.dirname(src), text]).encode('latin-1')).hexdigest()
    if not FRESH and os.path.exists(notes) and os.path.getsize(notes):
        n = json.load(open(notes))
        if n['key'] == key and (n['whole'] or os.path.exists(out)):
            return key, n
    return key, None


def together(srcs):
    """Compile several sources in one start of the compiler. A clean one is done; one with errors is
    left to build(), which sets aside the functions that have them."""
    texts = [read(s) for s in srcs]
    opts = flags(texts[0])
    os.makedirs(os.path.join(OUT, 'work'), exist_ok=True)
    work = tempfile.mkdtemp(dir=os.path.join(OUT, 'work'))
    try:
        for k, t in enumerate(texts):
            with open(os.path.join(work, 's%d.cpp' % k), 'w', encoding='latin-1', newline='') as f:
                f.write(t)
        with open(os.path.join(work, 'cl.rsp'), 'w', newline='') as f:
            f.write('/nologo %s /W3 /I"%s" /c %s\r\n' % (' '.join(opts + precompile(texts[0], opts)), dos(INCLUDE),
                                                       ' '.join('s%d.cpp' % k for k in range(len(texts)))))
        with open(os.path.join(work, 'job.bat'), 'w', newline='') as f:
            f.write('\r\n'.join(['@echo off', 'set TMP=' + dos(work), 'set TEMP=' + dos(work), 'set INCLUDE=' + dos(os.path.join(MSVC, 'include')),
                                 dos(os.path.join(MSVC, 'bin', 'CL.EXE')) + ' @cl.rsp', '']))
        try:
            said = wine(['cmd', '/d', '/c', 'job.bat'], cwd=work, timeout=900).stdout
        except subprocess.TimeoutExpired:
            return
        bad = {m.group(1).lower() for m in re.finditer(r'^(s\d+)\.cpp\(\d+\) : (?:fatal )?error', said, re.M)}
        for k, (s, t) in enumerate(zip(srcs, texts)):
            obj = os.path.join(work, 's%d.obj' % k)
            if 's%d' % k in bad or not os.path.exists(obj):
                continue
            out, notes = objects(s)
            os.makedirs(os.path.dirname(out), exist_ok=True)
            os.replace(obj, out)
            key = cached(s, t, opts)[0]
            with open(notes + '.new', 'w') as f:
                json.dump(dict(key=key, whole='', failed={}, errors=[]), f)
            os.replace(notes + '.new', notes)
    finally:
        shutil.rmtree(work, ignore_errors=True)


def batches(paths, jobs):
    """the sources not compiled yet that only need game.h, in groups of like size"""
    todo = collections.defaultdict(list)
    for q in paths:
        t = read(q)
        if t.count('#include "') == 1 and '#include "game.h"' in t and not cached(q, t, flags(t))[1] \
                and all(f.close is not None for f in functions(t)):
            todo[' '.join(flags(t))].append((os.path.getsize(q), q))
    out = []
    for l in todo.values():
        n = max(1, min(len(l), 3 * jobs))
        bins = [[0, []] for _ in range(n)]
        for size, q in sorted(l, reverse=True):
            b = min(bins, key=lambda b: b[0])
            b[0] += size + 4000
            b[1].append(q)
        out += bins
    return [b[1] for b in sorted(out, reverse=True)]


def without(text, code, fns, stub, gone):
    """the source with the bodies of some functions emptied and others left out; lines stay in place"""
    edits = []
    for f in fns:
        if f in gone or f in stub and f.close is None:
            z = f.end if f.close is None else f.close + 1
            edits.append((f.after, z, re.sub(r'[^\n]', '', text[f.after:z])))
        elif f in stub:
            body = text[f.open + 1:f.close]
            keep = re.sub(r'[^\n]', '', body)
            if DIRECTIVE.search(body):
                kept, k = [], 0
                for m in DIRECTIVE.finditer(body):
                    kept += [re.sub(r'[^\n]', '', body[k:m.start()]), m.group(0)]
                    k = m.end()
                keep = ''.join(kept) + re.sub(r'[^\n]', '', body[k:])
            edits.append((f.open + 1, f.close, ' __asm nop ' + keep))
    for a, b, new in reversed(edits):
        text = text[:a] + new + text[b:]
    return text


def objects(src):
    """where the object of a source goes, and the notes beside it"""
    p = os.path.join(OUT, 'obj', os.path.splitext(os.path.relpath(src, SRC if src.startswith(SRC + os.sep) else ROOT).replace('..', '_'))[0] + '.obj')
    return p, p + '.json'


def build(src, text, fns, code):
    """compile a source, setting aside the functions that do not -> notes: failed {index: why}, errors"""
    out, notes = objects(src)
    opts = flags(text)
    key = hashlib.sha1('\0'.join([HEADERS, ' '.join(opts), os.path.dirname(src), text]).encode('latin-1')).hexdigest()
    if not FRESH and os.path.exists(notes) and os.path.getsize(notes):
        n = json.load(open(notes))
        if n['key'] == key and (n['whole'] or os.path.exists(out)):
            return n
    lines = [0]
    for m in re.finditer('\n', text):
        lines.append(m.end())

    def owner(line):
        at = lines[min(line, len(lines)) - 1] if line else -1
        return next((f for f in fns if f.start <= at < f.end), None)
    stub, gone, why, errors, whole, blob = set(), set(), {}, [], '', None
    opts = opts + precompile(text, opts)
    for turn in range(80):
        blob, errs = run_cl(without(text, code, fns, stub, gone) if stub or gone else text, src, opts)
        if blob is not None:
            break
        errors += [e for e in errs if e not in errors]
        if not turn:                                    # one open brace spoils all that follows it
            for f in fns:
                if f.open is not None and f.close is None:
                    stub.add(f)
                    why[f] = 'its braces do not balance'
            if stub:
                continue
        hit = []
        for line, c, msg, mine in errs:
            f = owner(line) if mine else None
            if f:
                hit.append((f, c, 'line %d: %s: %s' % (line, c, msg)))
                if c in SYNTAX:                         # what follows may come from this alone
                    break
        new = 0
        for f, c, msg in hit:
            why.setdefault(f, msg)
            if f not in stub:
                stub.add(f)
                new += 1
        if not new:
            for f, c, msg in hit:
                if f not in gone:
                    gone.add(f)
                    new += 1
        if not new:
            line, c, msg, _ = errs[0]
            whole = '%s%s: %s' % ('line %d: ' % line if line else '', c, msg)
            break
    else:
        whole = 'too many errors'
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if blob is not None:
        with open(out + '.%d' % os.getpid(), 'wb') as f:
            f.write(blob)
        os.replace(out + '.%d' % os.getpid(), out)
    elif os.path.exists(out):
        os.unlink(out)
    n = dict(key=key, whole=whole, failed={str(i): why[f] for i, f in enumerate(fns) if f in stub or f in gone},
             errors=[('line %d: ' % l if l else '') + '%s: %s' % (c, m) for l, c, m, _ in errors])
    with open(notes + '.%d' % os.getpid(), 'w') as f:
        json.dump(n, f)
    os.replace(notes + '.%d' % os.getpid(), notes)
    return n


# ---------------------------------------------------------------- one file, one run

IMAGE = KNOWN = SIZES = None
HEADERS, FRESH, DIFFS, CHECK = '', False, False, False


def prepare():
    """what every worker shares; read once, before they start"""
    global IMAGE, KNOWN, SIZES, HEADERS
    if not os.path.exists(EXE):
        raise SystemExit('grade: orig/ff7.exe is not there; run setup.sh')
    IMAGE = Image(EXE)
    KNOWN, SIZES = Known(IMAGE), Sizes()
    HEADERS = hashlib.sha1('\0'.join(os.path.relpath(p, ROOT) + '\0' + read(p) for p in headers()).encode('latin-1')).hexdigest()


def digest(text):
    return hashlib.sha1(text.encode('latin-1')).hexdigest()


def relative(p):
    return os.path.relpath(p, ROOT)


def run(src):
    """-> dict(file, sha, rows, errors, notes)"""
    text = read(src)
    code = blank(text, True)
    fns = functions(text, code)
    n = build(src, text, fns, code)
    res = dict(file=relative(src), sha=digest(text), errors=n['errors'], notes=[], rows=[])
    failed = {fns[int(i)]: w for i, w in n['failed'].items()}
    g = None
    if not n['whole']:
        g = Grader(Obj(open(objects(src)[0], 'rb').read()), [f for f in fns if f not in failed])
        named = {f.name for f in fns}
        res['notes'] += ['%s is defined without a tag' % plain(f[3]) for f in g.o.fns if plain(f[3]) not in named and f[3][:2] != '??' and f[3][:1] != '$']
    also = {}
    for f in fns:
        want = token_address(f.name)
        if want is not None and want != f.va:
            res['notes'].append('%s is tagged 0x%08X' % (f.name, f.va))
        row = dict(va='0x%08X' % f.va, name=f.name, file=res['file'], tag=f.tag, size=SIZES.of.get(f.va, (0,))[0], status='', diff_bytes='',
                   first_diff='', reason='', implied=[])
        if n['whole'] or f in failed:
            row.update(status='COMPILE-ERROR', reason=failed.get(f) or n['whole'])
        elif f not in g.where:
            row.update(status='MISSING', reason='the file does not define it')
        elif not CHECK:
            g.also = []
            row.update(g.grade(f))
            if row['status'] == 'EXACT':
                also[f.name] = g.also
        if row['status'] == 'MISSING':
            res['notes'].append('%s: tagged, but the file does not define it' % f.name)
        res['rows'].append(row)
    for va, by in MADE.findall(text):
        va = int(va, 16)
        size = SIZES.of.get(va, (0,))[0]
        ok = size and any(a <= va and va + size <= b for a, b in also.get(by, ()))
        res['rows'].append(dict(dict.fromkeys(COLUMNS, ''), va='0x%08X' % va, name='by ' + by, file=res['file'], tag='made', size=size,
                                status='EXACT' if ok else 'DIFF', diff_bytes=0 if ok else size,
                                reason='' if ok else '%s is not exact or does not lead to it' % by, implied=[]))
    if DIFFS and g:
        p = os.path.join(OUT, 'diff', os.path.relpath(objects(src)[0], os.path.join(OUT, 'obj'))[:-4] + '.diff')
        os.makedirs(os.path.dirname(p), exist_ok=True)
        said = [l for f, r in zip(fns, res['rows']) if r['status'] == 'DIFF' for l in diff(g, f, r) + ['']]
        if said:
            open(p, 'w', encoding='utf-8').write('\n'.join(said))
        elif os.path.exists(p):
            os.unlink(p)
    return res


def run_all(paths, jobs):
    paths = sorted(paths, key=lambda p: (-os.path.getsize(p), p))       # the longest first, so none is last alone
    texts = {' '.join(flags(read(q))): q for q in paths if '#include "game.h"' in read(q)}
    for q in texts.values():                    # before the workers start, or each would make its own
        precompile(read(q), flags(read(q)))
    with multiprocessing.get_context('fork').Pool(max(1, min(jobs, len(paths)))) as pool:
        for _ in pool.imap_unordered(together, batches(paths, jobs), chunksize=1):
            pass
        return list(pool.imap_unordered(run, paths, chunksize=1))


def settle(results):
    """accept a name with no address when all its uses agree on one -> (rows, implied)"""
    seen = collections.defaultdict(lambda: collections.defaultdict(list))
    for r in results.values():
        for row in r['rows']:
            for name, va, off in row['implied']:
                seen[name][va].append((r['file'], row['va']))
    rows = []
    for r in results.values():
        for row in r['rows']:
            row = dict(row)
            bad = [(off, n) for n, _, off in row.pop('implied') if len(seen[n]) > 1]
            if bad:
                off, n = min(bad)
                row.update(status='DIFF', diff_bytes=4 * len(bad), first_diff='+0x%X' % off,
                           reason='%s has no known address, and its uses lead to %s' % (n, ', '.join('0x%08X' % v for v in sorted(seen[n])[:4])))
            rows.append(row)
    implied = [dict(name=n, address=' '.join('0x%08X' % v for v in sorted(vas)), agree='yes' if len(vas) == 1 else 'NO',
                    uses=sum(map(len, vas.values())), files=' '.join(sorted({f for l in vas.values() for f, _ in l})))
               for n, vas in sorted(seen.items())]
    return sorted(rows, key=lambda r: (r['va'], r['file'])), implied


def write_csv(path, cols, rows):
    tmp = path + '.%d' % os.getpid()
    with open(tmp, 'w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, cols, lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
    os.replace(tmp, path)


def record(done):
    """fold a run into the results kept in DIR -> every row"""
    os.makedirs(OUT, exist_ok=True)
    keep = os.path.join(OUT, 'results.json')
    with open(os.path.join(OUT, '.lock'), 'w') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        old = json.load(open(keep)) if os.path.exists(keep) else {}
        res = {f: r for f, r in old.items() if os.path.exists(os.path.join(ROOT, f))}
        res.update({r['file']: dict(file=r['file'], sha=r['sha'], rows=r['rows']) for r in done})
        rows, implied = settle(res)
        with open(keep + '.%d' % os.getpid(), 'w') as f:
            json.dump(res, f)
        os.replace(keep + '.%d' % os.getpid(), keep)
        write_csv(os.path.join(OUT, 'grade.csv'), COLUMNS, rows)
        write_csv(os.path.join(OUT, 'implied.csv'), 'name address agree uses files'.split(), implied)
    return rows, implied


def stale():
    """the sources whose verdict in DIR is for another text than they have now, or that have none"""
    p = os.path.join(OUT, 'results.json')
    res = json.load(open(p)) if os.path.exists(p) else {}
    return [relative(s) for s in sources() if res.get(relative(s), {}).get('sha') != digest(read(s))]


# ---------------------------------------------------------------- original against compiled

def capstone():
    try:
        import capstone as c
        return c
    except ImportError:
        for p in (os.path.join(ROOT, '.venv', 'bin', 'python'), os.path.join(ROOT, '..', 'brally', '.venv', 'bin', 'python')):
            if os.path.exists(p) and not os.environ.get('GRADE_REEXEC'):
                os.environ['GRADE_REEXEC'] = '1'
                os.execv(p, [p] + sys.argv)
        raise SystemExit('grade: a diff needs capstone, which setup.sh puts in .venv')


NUM = re.compile(r'0x[0-9a-f]+|\b\d+\b')
Ins = collections.namedtuple('Ins', 'off size mnem ops key to')
_names = None


def listing(blob, base):
    md = capstone().Cs(3, 4)                            # CS_ARCH_X86, CS_MODE_32
    md.skipdata = True
    out = []
    for at, size, mnem, ops in md.disasm_lite(blob, base):
        jump = mnem[0] == 'j' and ops[:2] == '0x'
        out.append(Ins(at - base, size, mnem, ops, mnem if jump else mnem + ' ' + NUM.sub('#', ops), int(ops, 16) - base if jump else None))
    return out


def line_up(x, y):
    """[(i or None, j or None)]: the instructions of two listings that go together"""
    a, b, out = [i.key for i in x], [i.key for i in y], []
    if len(a) + len(b) < 3000:
        for op, i, i2, j, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
            if op == 'equal':
                out += zip(range(i, i2), range(j, j2))
            else:
                out += [(k, None) for k in range(i, i2)] + [(None, k) for k in range(j, j2)]
        return out
    i = j = 0
    while i < len(a) and j < len(b):
        if a[i] == b[j]:
            out.append((i, j))
            i, j = i + 1, j + 1
            continue
        for s in range(1, 1200):                        # the nearest place where five in a row agree again
            hit = next(((p, s - p) for p in sorted(range(s + 1), key=lambda p: abs(2 * p - s))
                        if a[i + p:i + p + 5] == b[j + s - p:j + s - p + 5] and a[i + p:i + p + 5]), None)
            if hit:
                break
        else:
            break
        out += [(k, None) for k in range(i, i + hit[0])] + [(None, k) for k in range(j, j + hit[1])]
        i, j = i + hit[0], j + hit[1]
    return out + [(k, None) for k in range(i, len(a))] + [(None, k) for k in range(j, len(b))]


def diff(g, f, row):
    """the lines of a function's diff"""
    global _names
    if _names is None:
        _names = KNOWN.names()
    sec, a, b, _ = g.where[f]
    _, blob, rel = g.o.secs[sec - 1]
    size, end = SIZES.of.get(f.va, (0, None))
    stop = g.tables(sec, a, b)
    ours, theirs = bytearray(blob[a:stop]), IMAGE.read(f.va, size or stop - a)
    while len(ours) > len(theirs) and ours[-1] in (0x90, 0xCC):
        ours.pop()
    fields = {o - a: s for o, s in rel.items() if a <= o < a + len(ours) - 3}
    marks = {}
    for n, (o, (k, typ)) in enumerate(sorted(fields.items())):
        m = 0x70000000 + 16 * n
        add, = struct.unpack_from('<i', blob, a + o)
        s = g.o.syms[k]
        if s[2] > 0 and not KNOWN.of(s[0]) and (s[0][:1] in '$.'):
            marks[m] = 'table' if g.o.code(s[2]) else g.literal(s[2], s[1], g.width(sec, a + o))
        else:
            marks[m] = plain(s[0]) + ('%+#x' % add if add else '')
        struct.pack_into('<I', ours, o, (m - (o + 4) if typ == REL32 else m) & 0xffffffff)
    x, y = listing(theirs, f.va), listing(bytes(ours), 0)

    def theirs_name(m):
        v = int(m.group(0), 0)
        if not 0x401000 <= v < 0xB44000:
            return m.group(0)
        if v in _names:
            return _names[v]
        t = IMAGE.string(v) if IMAGE.word(v) else ''    # a literal, shown as ours are
        if len(t) > 3 and all(31 < ord(c) < 127 for c in t):
            return '"%s"' % t.encode('unicode_escape').decode()[:60]
        x = m.string[:m.start()]
        if 0x7AC000 <= v < 0x7B0000 and re.search('(d|q)?word ptr \\[$', x):
            return '%.9g' % struct.unpack('<d', IMAGE.read(v, 8)) if 'qword' in x else '%.9gf' % struct.unpack('<f', IMAGE.read(v, 4))
        return ('func_%08X' if v < IMAGE.text[0] + IMAGE.text[1] else 'D_%08X') % v
    tx = lambda i: '%-6s %s' % (i.mnem, '+0x%x' % i.to if i.to is not None else re.sub(r'0x[0-9a-f]{6,8}', theirs_name, i.ops))
    ty = lambda i: '%-6s %s' % (i.mnem, '+0x%x' % i.to if i.to is not None else
                                re.sub(r'0x7[0-9a-f]{7}', lambda m: marks.get(int(m.group(0), 16), m.group(0)), i.ops))
    pairs = line_up(x, y)
    atx, aty = {i.off: k for k, i in enumerate(x)}, {i.off: k for k, i in enumerate(y)}
    mate = {i: j for i, j in pairs if i is not None and j is not None}
    sorted_fields = sorted(fields)

    def equal(p, q):
        if p.to is not None:
            i, j = atx.get(p.to), aty.get(q.to)
            return i is not None and mate.get(i) == j or p.to == len(theirs) and q.to == len(ours)
        if p.size != q.size:
            return False
        l, r = bytearray(theirs[p.off:p.off + p.size]), bytearray(ours[q.off:q.off + q.size])
        k = bisect.bisect_left(sorted_fields, q.off)
        while k < len(sorted_fields) and sorted_fields[k] < q.off + q.size:
            o = sorted_fields[k] - q.off
            if g.check(sec, a + sorted_fields[k], struct.unpack_from('<I', l, o)[0], f.va + p.off + o)[0] == 'bad':
                return False
            l[o:o + 4] = r[o:o + 4]
            k += 1
        return l == r
    slot, moved = re.compile(r'(\[ebp(?:[^\]]*?)) ([-+]) (0x[0-9a-f]+|\d+)\]'), collections.Counter()
    out = ['## 0x%08X %s  %s  %s' % (f.va, f.name, row.get('file', ''), row.get('reason', '')),
           '   original %d bytes of code, compiled %d' % (len(theirs), len(ours))]
    body, same, frame = [], 0, 0

    def flush():
        nonlocal same, frame
        if same or frame:
            body.append('      = %d the same%s' % (same + frame, ', %d of them but for the place of a local' % frame if frame else ''))
        same = frame = 0
    for i, j in pairs:
        if i is not None and j is not None:
            p, q = x[i], y[j]
            if equal(p, q):
                same += 1
                continue
            s, t = slot.search(p.ops), slot.search(q.ops)
            if s and t and slot.sub(r'\1]', tx(p)) == slot.sub(r'\1]', ty(q)):
                moved['ebp%s%s is at ebp%s%s' % (s.group(2), s.group(3), t.group(2), t.group(3))] += 1
                frame += 1
                continue
            flush()
            body.append(' ~ +%05x %-52s | +%05x %s' % (p.off, tx(p), q.off, ty(q)))
        elif j is None:
            flush()
            body.append(' - +%05x %-52s |' % (x[i].off, tx(x[i])))
        else:
            flush()
            body.append(' +        %-52s | +%05x %s' % ('', y[j].off, ty(y[j])))
    flush()
    if moved:
        out.append('   locals in another place: ' + '; '.join('%s (%d)' % m for m in moved.most_common(24)))
    out += body
    if len(ours) == len(theirs) and b > stop:           # the tables, once the code before them lines up
        t = IMAGE.read(f.va + len(theirs), b - stop)
        o = 0
        while o < b - stop:
            if stop + o in rel and o + 4 <= b - stop:
                if g.check(sec, stop + o, struct.unpack_from('<I', t, o)[0], f.va + len(theirs) + o)[0] == 'bad':
                    s = g.o.syms[rel[stop + o][0]]
                    out.append(' ~ table +%05x to +0x%x, compiled to +0x%x' % (len(theirs) + o, struct.unpack_from('<I', t, o)[0] - f.va, s[1] - a))
                o += 4
            else:
                if t[o] != blob[stop + o]:
                    out.append(' ~ table +%05x %d, compiled %d' % (len(theirs) + o, t[o], blob[stop + o]))
                o += 1
    return out


def show(vas):
    capstone()
    prepare()
    want, bad = set(vas), 0
    for src in sources():
        text = read(src)
        if not want & {int(v, 16) for _, v, _ in TAG.findall(text)}:
            continue
        fns = functions(text)
        obj, notes = objects(src)
        n = json.load(open(notes)) if os.path.exists(notes) else None
        if n is None:
            print('%s has not been compiled: run tools/grade.py %s' % (relative(src), relative(src)))
            bad = 1
            want -= {f.va for f in fns}
            continue
        if relative(src) in stale():
            print('note: %s has changed since it was graded' % relative(src))
        failed = {fns[int(i)]: w for i, w in n['failed'].items() if int(i) < len(fns)}
        g = None if n['whole'] else Grader(Obj(open(obj, 'rb').read()), [f for f in fns if f not in failed])
        for f in fns:
            if f.va in want:
                want.discard(f.va)
                if g is None or f in failed:
                    print('0x%08X %s does not compile: %s' % (f.va, f.name, failed.get(f) or n['whole']))
                elif f not in g.where:
                    print('0x%08X %s is not defined in the object' % (f.va, f.name))
                else:
                    r = g.grade(f)
                    r['file'] = relative(src)
                    print('0x%08X %s is exact' % (f.va, f.name) if r['status'] == 'EXACT' else '\n'.join(diff(g, f, r)))
    for va in sorted(want):
        print('0x%08X: no source has a tag for it' % va)
    return int(bool(want) or bad)


# ---------------------------------------------------------------- the command

def main(a):
    global OUT, FRESH, DIFFS, CHECK
    if '-h' in a or '--help' in a:
        print(__doc__)
        return 0
    jobs, t0 = os.cpu_count() or 4, time.time()
    for opt in ('-j', '--out'):
        if opt in a:
            k = a.index(opt)
            if opt == '-j':
                jobs = int(a[k + 1])
            else:
                OUT = os.path.abspath(a[k + 1])
            del a[k:k + 2]
    if '--diff' in a:
        a.remove('--diff')
        return show([int(x, 16) for x in a])
    CHECK, FRESH, DIFFS = ('--check' in a), ('--fresh' in a), ('--diffs' in a)
    if DIFFS:
        capstone()
    a = [x for x in a if x not in ('--check', '--fresh', '--diffs')]
    if any(x.startswith('-') for x in a):
        raise SystemExit(__doc__)
    paths = [os.path.abspath(x) for x in a] or sources()
    if not paths:
        print('no source under src/')
        return 0
    prepare()
    with Prefix():
        done = run_all(paths, jobs)
    done.sort(key=lambda r: r['file'])
    if CHECK:
        bad = 0
        for r in done:
            lines = r['errors'] + r['notes']
            bad += bool(lines)
            print('%s: %s, %d tagged functions' % (r['file'], 'does not compile' if r['errors'] else 'compiles', len(r['rows'])))
            for l in lines:
                print('    ' + l)
        print('%d of %d files are clean, %.0f s' % (len(done) - bad, len(done), time.time() - t0))
        return int(bool(bad))
    rows, implied = record(done)
    mine = {r['file'] for r in done}
    here = [r for r in rows if r['file'] in mine]
    miss = [r for r in here if r['status'] != 'EXACT']
    for r in miss[:60]:
        print('%s %-13s %s of %s bytes %s %s (%s): %s' % (r['va'], r['status'], r['diff_bytes'] or '?', r['size'], r['first_diff'], r['name'], r['file'], r['reason']))
    if len(miss) > 60:
        print('... and %d more: %s' % (len(miss) - 60, relative(os.path.join(OUT, 'grade.csv'))))
    for r in done:
        for l in r['notes']:
            if 'tagged' not in l or 'does not define' not in l:
                print('%s: %s' % (r['file'], l))
    for va, n in collections.Counter(r['va'] for r in rows).items():
        if n > 1:
            print('%s is tagged %d times: %s' % (va, n, ', '.join(r['file'] for r in rows if r['va'] == va)))
    claims = [r for r in here if r['tag'] == 'implements' and r['status'] != 'EXACT']
    ready = [r for r in here if r['tag'] == 'draft' and r['status'] == 'EXACT']
    if claims:
        print('%d tagged @implements and not exact' % len(claims))
    if ready:
        print('%d tagged @draft and exact' % len(ready))
    for title, rs in (('these files', here), ('all files', rows)):
        if title == 'all files' and len(rs) == len(here):
            break
        print(title + ':')
        for st in STATUSES:
            l = [r for r in rs if r['status'] == st]
            if l:
                print('  %-13s %6d functions %9d bytes' % (st, len(l), sum(int(r['size']) for r in l)))
    n = sum(1 for i in implied if i['agree'] == 'yes')
    print('%d names have their address from their uses, %d disagree (%s); %.0f s' % (
        n, len(implied) - n, relative(os.path.join(OUT, 'implied.csv')), time.time() - t0))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
