#!/usr/bin/env python3
"""The game's shared headers for the native core, and the two lists nativize works from.

    headers.py OUT WORK

OUT   gets types.h, globals.h, functions.h and game.h, made from include/ at the root:
      a pointer that lies in memory (a field, a global) is a ref<T>; a parameter stays a pointer;
      a function that is called through a pointer takes its narrow parameters as int.
WORK  gets left_out.txt (functions the platform defines, native/config/replaced.d), game.txt (all of the
      game's functions), files.txt (the source files the core is made of) and by_address.txt (functions whose address is taken, in the
      source or in the game's data) and passes.txt (void functions that hand on an answer, see passing())
      and texts.txt (literals that stand for the game's own text, see texts())."""
import ast, csv, glob, os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
NARROW = {'s8', 'u8', 's16', 'u16', 'char', 'short', 'signed char', 'unsigned char', 'unsigned short'}
FIELD = re.compile(r'^(\s+)((?:const |volatile )*[A-Za-z_]\w*) (\*+)(\w+)((?:\[\d*\])*);(.*)$')
GLOBAL = re.compile(r'^extern ((?:const |volatile )*[A-Za-z_]\w*) (\*+)(\w+)((?:\[\d*\])*);(.*)$')


# They are declared with a narrow parameter and read its whole four bytes, so their callers have to give an int, as for a
# function called by address: a place on the road of the motorcycle chase, whose upper bytes are the piece.
WHOLE = {'HighwayPointAt', 'HighwayUprightPlaceAt'}


def read(p):
    with open(os.path.join(ROOT, p), errors='replace') as f:
        return f.read()


def stored(t, stars):
    for _ in stars:
        t = 'ref<%s>' % t
    return t


def replaced():
    """(functions, files) named in replaced.d"""
    funcs, files = set(), set()
    for p in glob.glob(os.path.join(ROOT, 'native/config/replaced.d/*.txt')):
        for l in open(p):
            l = l.split('#')[0].strip()
            if l:
                (files if '/' in l else funcs).add(l)
    return funcs, files


def in_data(starts):
    """Functions whose address stands in the program's data."""
    p = os.path.join(ROOT, 'orig/ff7.exe')
    if not os.path.exists(p):
        return set()
    d = open(p, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
    out = set()
    for i in range(n):
        name, _, _, size, off = struct.unpack_from('<8sIIII', d, pe + 24 + opt + i * 40)
        if name.rstrip(b'\0') in (b'.data', b'.rdata'):
            sec = d[off:off + size]
            for k in range(4):
                for (v,) in struct.iter_unpack('<I', sec[k:k + (len(sec) - k) // 4 * 4]):
                    if v in starts:
                        out.add(starts[v])
    return out


def texts(src, starts):
    """The menus' texts are in the game's letters, where a space is 0 and 255 ends the text, and some are the
    first of a table. As literals of the decompilation they end at the first space. So each is taken from the
    data, where the original's code says: its literals stand in the code in the order of the source.
    Lines of FILE:OFFSET ADDRESS, the offset being the literal's in the source file."""
    p = os.path.join(ROOT, 'orig/ff7.exe')
    if not os.path.exists(p):
        return []
    d = open(p, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    n, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
    sec = {}
    for i in range(n):
        name, _, at, size, off = struct.unpack_from('<8sIIII', d, pe + 24 + opt + i * 40)
        sec[name.rstrip(b'\0')] = (at + 0x400000, d[off:off + size])
    (code_at, code), (data_at, data) = sec[b'.text'], sec[b'.data']
    vas, out = sorted(starts), []
    after = dict(zip(vas, vas[1:]))
    for f in src:
        rel = os.path.relpath(f, ROOT)
        if not rel.startswith('src/menu/'):
            continue
        s = open(f, encoding='latin1', newline='').read()
        for m in re.finditer(r'/\* @\w+ 0x([0-9A-F]{8}) ff7 (\w+) \*/\r?\n(?:#pragma[^\n]*\n)*[^\n]*\n\{\r?\n(.*?)^\}', s, re.M | re.S):
            va, found = int(m[1], 16), {}
            for q in re.finditer(r'/\*.*?\*/|"((?:[^"\\\n]|\\.)*)"', m[3], re.S):
                if q[1] and not re.search('[a-z%]', re.sub(r'\\.', '', q[1])):
                    found.setdefault(q[1], []).append(m.start(3) + q.start())
            body = code[va - code_at:after.get(va, va) - code_at]
            for text, places in found.items():
                b = ast.literal_eval('b"' + text + '"') + b'\0'
                at = [w for w in (struct.unpack_from('<I', body, i)[0] for i in range(len(body) - 3))
                      if data_at <= w < data_at + len(data) and data[w - data_at:w - data_at + len(b)] == b]
                if len(at) != len(places):
                    sys.exit('headers: %s: %s has "%s" %d times, its code %d times' % (rel, m[2], text, len(places), len(at)))
                out += ['%s:%d %d' % (rel, o, w) for o, w in zip(places, at)]
    return out


def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == ',' and not depth:
            out.append(cur.strip())
            cur = ''
            continue
        depth += (ch in '(<') - (ch in ')>')
        cur += ch
    return out + ([cur.strip()] if cur.strip() else [])


def types(s):
    out = []
    for l in s.split('\n'):
        m = FIELD.match(l)
        out.append('%s%s %s%s;%s' % (m[1], stored(m[2], m[3]), m[4], m[5], m[6]) if m else l)
    return '\n'.join(out).replace('#ifndef TYPES_H\n#define TYPES_H\n', '#ifndef TYPES_H\n#define TYPES_H\n#include "ref.h"\n', 1)


def globals_(s):
    out = []
    for l in s.split('\n'):
        m = GLOBAL.match(l)
        if m:
            l = 'extern %s %s%s;%s' % (stored(m[1], m[2]), m[3], m[4], m[5])
        # the game's data promises no alignment a 64-bit compiler would assume of an array
        if l.startswith('extern ') and l.rstrip().endswith(';'):
            l = 'GDATA ' + l[7:]
        out.append(l)
    return '\n'.join(out).replace('#include "types.h"\n', '#include "types.h"\n#define GDATA extern __attribute__((aligned(1)))\n', 1)


def by_address_arg(a):
    """A parameter of a function that is called through a pointer: 32 bits that go the way an int does."""
    if a in NARROW:
        return 'int'
    if a == 'float':
        return 'f32arg'
    m = re.match(r'^(.*?) ?\*$', a.strip())
    if m and '(' not in a:
        return 'refarg<%s>' % re.sub(r'^(.*?) ?\*$', r'ref<\1>', m[1])
    return a


def tails(lines):
    """The statements a function's body may end with, its last if and else followed inwards."""
    while lines and not lines[-1].strip():
        lines = lines[:-1]
    if not lines:
        return []
    last = lines[-1]
    pad = last[:len(last) - len(last.lstrip())]
    if last.strip() != '}':
        return [last.strip()]
    i = len(lines) - 2
    while i >= 0 and not (lines[i].startswith(pad) and lines[i][len(pad):len(pad) + 1] not in ('', ' ')):
        i -= 1
    if i < 0 or not re.match(r'(\} else |if )', lines[i][len(pad):]):
        return []
    out = tails(lines[i + 1:-1])
    if lines[i][len(pad):].startswith('} else'):
        out += tails(lines[:i] + [pad + '}'])
    return out


def passing(sources, by_address, answers):
    """Functions the decompilation has as void, called through a pointer, that end in the call of a function
    with an answer: on the original's machine that answer stayed in the register an answer goes in, and
    callers use it (MatchFileEntries, half of the field's opcodes)."""
    ends = {}
    for s in sources:
        for m in re.finditer(r'^void (?:__\w+ )?(\w+)\([^;{]*\)\n\{\n(.*?)^\}', s, re.M | re.S):
            if m[1] in by_address:
                calls = {n[1] for n in (re.match(r'(\w+)\(.*\);$', t) for t in tails(m[2].split('\n'))) if n}
                if calls:
                    ends[m[1]] = calls
    out, more = set(), True
    while more:
        new = {n for n, calls in ends.items() if n not in out and any(c in out or answers.get(c, 'void') not in ('void', 'float', 'double') for c in calls)}
        out |= new
        more = bool(new)
    return out


def functions(s, by_address, game, passes):
    out, inside, dropped = [], False, []
    for l in s.split('\n'):
        if l.startswith('extern "C" {'):
            inside = True
            continue
        if inside and l == '}':
            inside = False
            continue
        m = re.match(r'^(.*?\b)(\w+)\((.*)\);(.*)$', l)
        if m and m[2] not in game and m[2] not in WHOLE:
            m = None
        if m and m[2] in by_address:
            if m[2] in passes and m[1] == 'void ':
                m = re.match(r'^(.*?\b)(\w+)\((.*)\);(.*)$', 'int ' + l[5:])
            args = [by_address_arg(a) for a in split_args(m[3])]
            l = '%s%s(%s);%s' % (m[1], m[2], ', '.join(args), m[4])
        if inside:
            if m:                                # a game function declared as C
                out.append('extern "C" ' + l)
            elif l.strip():
                dropped.append(l.strip())        # the C library and Windows: crt.h has them
            continue
        out.append(re.sub(r'\b([A-Za-z_]\w*) \*\*', r'ref<\1> *', l))
    s = '\n'.join(out)
    # its callers push a double; the original copies the two words off the stack (native/patch, psx.cpp)
    s = s.replace('void PsxSetViewSize(int, ...);', 'void PsxSetViewSize(double);')
    return s.replace('#include "types.h"\n', '#include "types.h"\n#include "crt.h"\n', 1), dropped


def put(path, s):
    """Leaves an unchanged file alone, so that nothing is compiled again for it."""
    if os.path.exists(path) and open(path).read() == s:
        return
    with open(path, 'w') as f:
        f.write(s)


def main():
    out, work = sys.argv[1:3]
    os.makedirs(out, exist_ok=True)
    os.makedirs(work, exist_ok=True)
    names, where = {}, {}
    src = sorted(glob.glob(os.path.join(ROOT, 'src/**/*.cpp'), recursive=True))
    words = set()
    for p in src:
        rel, s = os.path.relpath(p, ROOT), open(p, errors='replace').read()
        for m in re.finditer(r'/\* @\w+ 0x([0-9A-F]{8}) ff7 (\w+) \*/', s):
            names[int(m[1], 16)] = m[2]
            where[m[2]] = rel
        s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)       # the tags name every function
        words.update(re.findall(r'(?<![\w.>])([A-Za-z_]\w*)\b(?!\s*\()', s))
    by_address = (words | in_data(names)) & set(where) | WHOLE

    funcs, files = replaced()
    unknown = [f for f in files if not os.path.exists(os.path.join(ROOT, f))] + [f for f in funcs if f not in where]
    for u in unknown:
        print('headers: replaced.d names something that is not there: ' + u, file=sys.stderr)
    left = funcs | {n for n, f in where.items() if f in files}

    put(os.path.join(out, 'types.h'), types(read('include/types.h')))
    put(os.path.join(out, 'globals.h'), globals_(read('include/globals.h')))
    answers = {m[2]: m[1].strip() for m in re.finditer(r'^([A-Za-z_][\w ]*?[ *]+)(\w+)\([^;]*\);', read('include/functions.h'), re.M)}
    passes = passing((read(os.path.relpath(p, ROOT)) for p in src), by_address - left, answers)
    f, dropped = functions(read('include/functions.h'), by_address, set(where), passes)
    put(os.path.join(out, 'functions.h'), f)
    put(os.path.join(out, 'game.h'), '''/* Everything the core's sources share. */
#ifndef GAME_H
#define GAME_H
#include "types.h"
#include "globals.h"
#include "functions.h"

/* A function's variables, in the original's order: four-byte places, no gaps (tools/nativize). */
#define FRAME struct __attribute__((packed))
#define SLOT __attribute__((aligned(4)))
#define ff7_copy __builtin_memcpy
extern "C" void *ff7_data_at(unsigned int address);     /* platform/os/data.cpp: the original's address */
#endif
''')
    put(os.path.join(work, 'left_out.txt'), '\n'.join(sorted(left)) + '\n')
    put(os.path.join(work, 'by_address.txt'), '\n'.join(sorted(by_address)) + '\n')
    put(os.path.join(work, 'passes.txt'), '\n'.join(sorted(passes)) + '\n')
    put(os.path.join(work, 'texts.txt'), '\n'.join(sorted(texts(src, names))) + '\n')
    put(os.path.join(work, 'game.txt'), '\n'.join(sorted(where)) + '\n')
    put(os.path.join(work, 'files.txt'), '\n'.join(os.path.relpath(p, ROOT) for p in src if os.path.relpath(p, ROOT) not in files) + '\n')
    put(os.path.join(work, 'library.txt'), '\n'.join(dropped) + '\n')
    print('headers: %d files, %d functions left out, %d called by address (%d of them void with an answer), %d library declarations dropped'
          % (len(src) - len(files), len(left), len(by_address), len(passes), len(dropped)))


if __name__ == '__main__':
    main()
