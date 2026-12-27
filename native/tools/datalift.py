#!/usr/bin/env python3
"""The game's data for the native build, from the player's own orig/ff7.exe.

    datalift.py [--format any|macho|elf|coff] [--out native/gen]  what the build runs
    datalift.py --learn reference/ff7102zx/ff7.exe                makes config/data/pointers.csv again

OUT gets
    data.bin        the initialised data, byte for byte
    data.S          two objects with a label for every name the sources use: the data and, after it, the
                    cleared data. Names keep the original's distances and alignment.
    pointers.cpp    the words of the data that hold an address: where each is and what it points at
    pointers.csv    the same as text, as symbol and addend, with the evidence
    left.csv        the words that look like an address of something known and are numbers

The image has no relocations. What says that a word is an address is the game's other version, 1.02: the
linker put everything at other places there, so an address changed by exactly as much as what it points
at moved, and a number did not change. --learn compares the two and keeps the answer in
config/data/pointers.csv, so a build needs only 1.00. Hand decisions are in config/data/hand.csv
and the parts of the data that only the C runtime uses in config/data/runtime.csv.
"""
import argparse, bisect, collections, csv, glob, os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CONF = os.path.join(ROOT, 'native/config/data')
TEXT, FIRST, END = 0x401000, 0x7AC000, 0xF43000
PAGE = 4096
STILL = ((0x401000, 0x406AB0), (0x410220, 0x4104D0))   # the code that 1.02 left in its place
SEAMS = ['native/platform/**/*.' + x for x in ('c', 'cpp', 'm', 'mm')]


def die(s):
    sys.exit('datalift: ' + s)


def word(b, o):
    return struct.unpack_from('<I', b, o)[0]


class Image:
    """The sections of a program: text as it is, .rdata and .data as one run of bytes."""
    def __init__(self, path):
        try:
            d = open(path, 'rb').read()
        except OSError:
            die('no %s: it is the program from the player\'s own install disc' % path)
        pe = word(d, 0x3c) if d[:2] == b'MZ' else 0
        if d[pe:pe + 4] != b'PE\0\0':
            die('%s is not a Windows program' % path)
        count, opt = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
        sec = {}
        for i in range(count):
            name, size, at, raw, off = struct.unpack_from('<8sIIII', d, pe + 24 + opt + 40 * i)
            sec[name.rstrip(b'\0').decode()] = (at + 0x400000, size, d[off:off + raw])
        self.text_at, _, self.text = sec['.text']
        r, w = sec['.rdata'], sec['.data']
        self.at = r[0]
        self.data = r[2].ljust(w[0] - r[0], b'\0') + w[2]
        self.end = w[0] + w[1]


def rows(name):
    p = os.path.join(CONF, name)
    if not os.path.exists(p):
        return []
    with open(p, newline='') as f:
        return list(csv.DictReader(l for l in f if not l.startswith('#')))


def table(p):
    with open(os.path.join(ROOT, p), newline='') as f:
        return list(csv.DictReader(f))


def read(p):
    with open(os.path.join(ROOT, p), errors='replace') as f:
        return f.read()


def text_of(*patterns):
    for g in patterns:
        for p in glob.glob(os.path.join(ROOT, g), recursive=True):
            yield os.path.relpath(p, ROOT), read(p)


def put(path, s):
    """Leaves an unchanged file alone, so that nothing is built again for it."""
    s = s if isinstance(s, bytes) else s.encode()
    if not os.path.exists(path) or open(path, 'rb').read() != s:
        with open(path, 'wb') as f:
            f.write(s)


def addresses():
    """{name: address} of all the data the decompilation has a name for"""
    return {r['name']: int(r['token'][2:], 16) for r in table('config/names.csv') if r['token'].startswith('D_')}


# ---- what the two versions say

def shifts(a, a_at, b, b_at, size, step, least):
    """Where the pieces of a went in b: [first, last, how far], from runs of bytes that stand once in both."""
    def once(x):
        seen = {}
        for i in range(0, len(x) - size, step):
            k = x[i:i + size]
            seen[k] = -1 if k in seen else i
        return seen
    there, out = once(b), []
    for k, i in sorted(once(a).items(), key=lambda e: e[1]):
        j = there.get(k, -1)
        if i < 0 or j < 0:
            continue
        d = j + b_at - i - a_at
        if out and out[-1][2] == d:
            out[-1][1], out[-1][3] = i + a_at, out[-1][3] + 1
        else:
            out.append([i + a_at, i + a_at, d, 1])
    pieces = []
    for s in out:                             # a piece seen too seldom is chance; one piece may be seen twice
        if s[3] >= least and pieces and pieces[-1][2] == s[2]:
            pieces[-1][1] = s[1]
        elif s[3] >= least:
            pieces.append(s)
    return pieces


class Twin:
    def __init__(self, one, two):
        self.one, self.two = one, two
        self.data = [s for s in shifts(one.data, one.at, two.data, two.at, 16, 4, 2) if s[2] > 0x9000]
        self.text = shifts(one.text, one.text_at, two.text, two.text_at, 14, 1, 4)
        self.first = [s[0] for s in self.data]

    def moved(self, a):
        """How far the data at a may have moved: one answer inside a piece, more between two."""
        i = bisect.bisect_right(self.first, a) - 1
        if i >= 0 and a <= self.data[i][1] + 16:
            return [self.data[i][2]]
        return sorted({self.data[j][2] for j in range(i - 1, i + 3) if 0 <= j < len(self.data)})

    def went(self, v, d):
        """Did what stands at v move by d?"""
        if v < FIRST:
            return any(s[2] == d and s[0] - 64 <= v <= s[1] + 64 for s in self.text)
        if v < self.one.at + len(self.one.data):
            return d in self.moved(v)
        return 0xE900 <= d <= 0xEB00          # cleared data

    def verdict(self, a):
        """'address', 'number' or 'changed' for the word of the data at a."""
        v, seen = word(self.one.data, a - self.one.at), 'changed'
        for m in self.moved(a):
            o = a + m - self.two.at
            if 0 <= o <= len(self.two.data) - 4:
                d = word(self.two.data, o) - v
                if d and self.went(v, d):
                    return 'address'
                if not d:
                    seen = 'number'
        return seen

    def operand(self, o):
        """The word that stands in 1.02's code where 1.00 has one at offset o of the text."""
        a, best = self.one.text, (0, 0)
        for d in {s[2] for s in self.text if s[0] - 0x3000 <= o + TEXT <= s[1] + 0x3000}:
            if 32 <= o + d < len(self.two.text) - 36:
                x, y = a[max(0, o - 32):o + 36], self.two.text[o + d - min(o, 32):o + d + 36]
                best = max(best, (sum(p == q for p, q in zip(x, y)), d))
        return word(self.two.text, o + best[1]) if best[0] >= 30 else None


def learn(one, path):
    twin = Twin(one, Image(path))
    found, odd = [], []
    for o in range(len(one.data) - 3):
        v = word(one.data, o)
        if TEXT <= v < one.end:
            if found and found[-1] > o + one.at - 4:
                continue                      # inside the word before
            k = twin.verdict(o + one.at)
            if k == 'address':
                found.append(o + one.at)
            elif k == 'changed' and not o % 4:
                odd.append((o + one.at, v))
    runs, i = [], 0
    while i < len(found):                     # words at even steps, as one line
        n, step = 1, 4
        if i + 1 < len(found) and found[i + 1] - found[i] <= 256:
            step = found[i + 1] - found[i]
            while i + n < len(found) and found[i + n] - found[i + n - 1] == step:
                n += 1
        if n < 3:
            n, step = 1, 4
        runs.append((found[i], n, step))
        i += n
    with open(os.path.join(CONF, 'pointers.csv'), 'w') as f:
        f.write('# Made by datalift.py --learn: words of the data that moved in 1.02 with what they point at.\n')
        f.write('first,count,step\n' + ''.join('%08X,%d,%d\n' % r for r in runs))
    print('%d words in %d runs are addresses' % (len(found), len(runs)))
    hand = {int(r['word'], 16) for r in rows('hand.csv')}
    skip = [(int(r['first'], 16), int(r['end'], 16)) for r in rows('runtime.csv')]
    for a, v in odd:
        if a not in hand and not any(x <= a < y for x, y in skip):
            print('not decided: %08X holds %08X and changed in another way' % (a, v))


# ---- the build's own run

def replaced():
    funcs, files = set(), set()
    for _, s in text_of('native/config/replaced.d/*.txt'):
        for l in s.split('\n'):
            l = l.split('#')[0].strip()
            if l:
                (files if '/' in l else funcs).add(l)
    return funcs, files


def functions():
    """{address: (name, None or why it is missing)}, and the prototypes the shared header lacks."""
    names, where, heads = {int(r['va'], 16): None for r in table('config/tus.csv')}, {}, {}
    at = {}
    for p, s in text_of('src/**/*.cpp'):
        for m in re.finditer(r'/\* @\w+ 0x([0-9A-F]{8}) ff7 (\w+) \*/\s*([^{};]*)\{', s):
            names[int(m[1], 16)], where[m[2]], heads[m[2]] = m[2], p, m[3]
            at.setdefault(m[2], []).append((int(m[1], 16), m[3]))
    gone, files = replaced()
    seams = set()
    for _, s in text_of(*SEAMS):
        s = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', s, flags=re.S)
        seams.update(re.findall(r'\b([A-Za-z_]\w*)\s*'
                                r'\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)\s*\{', s))
    out = {}
    for va, n in names.items():
        if n is None:
            out[va] = (None, 'the C runtime\'s or the compiler\'s own')
        elif (n in gone or where[n] in files) and n not in seams:
            out[va] = (n, 'left out of the core, and no part defines it')
        else:
            out[va] = (n, None)
    # two functions of one name: which of them, by what it takes
    for n, both in at.items():
        for va, head in both if len(both) > 1 else ():
            if out[va][1] is None:
                takes = [re.sub(r'\w+$', '', x.strip()) for x in head[head.index('(') + 1:head.rindex(')')].split(',')]
                out[va] = ('(%s(*)(%s))%s' % (head[:head.index(n)], ', '.join(takes) or 'void', n), None)
    known = set(re.findall(r'\b(\w+)\s*\(', read('include/functions.h')))
    return out, {n: h.strip() for n, h in heads.items() if n not in known}


def names_used():
    """Every name of data the sources use: {name: address}."""
    known, words = addresses(), set()
    for _, s in text_of('src/**/*.cpp', 'include/globals.h', 'native/patch/**/*.patch', *SEAMS):
        words.update(re.findall(r'\b[A-Za-z_]\w*', s))
    return {n: v for n, v in known.items() if n in words}


def declared():
    """{name: (stars, array)} from the shared header: which data the sources hold to be pointers."""
    return {m[2]: (len(m[1]), bool(m[3]))
            for m in re.finditer(r'^extern \w+(?: \w+)* (\**)(\w+)(\[[^;]*)?;', read('include/globals.h'), re.M)}


def string_at(b, o):
    """Is there text at offset o, after the end of whatever is before it?"""
    if not 0 < o < len(b) or b[o - 1]:
        return False
    e = b.find(b'\0', o, o + 400)
    return e - o >= 2 and all(32 <= c < 127 or c in b'\t\n\r' for c in b[o:e])


# (BARE=1 in build.sh: the program has the room alone, and reads the bytes when it starts)
BYTES = '''
#ifdef FF7_BARE
\t.zero %d
#else
\t.incbin "data.bin"
#endif'''


def assembly(fmt, syms, split):
    """Two objects with labels. The cleared one starts at the page its first name is in."""
    kinds = {'macho': ('__APPLE__', '_', '__DATA,__data', '__DATA,__bss,zerofill'),
             'coff': ('_WIN32', '', '.data$ff7,"dw"', '.bss$ff7,"bw"'),
             'elf': ('__ELF__', '', '.data.ff7,"aw",@progbits', '.bss.ff7,"aw",@nobits')}
    page = split & -PAGE
    out = ['/* The game\'s data at the original\'s distances (tools/datalift.py). */']
    for n, k in enumerate(kinds if fmt == 'any' else [fmt]):
        on, pre, data, cleared = kinds[k]
        if fmt == 'any':
            out.append('%s defined(%s)' % ('#elif' if n else '#if', on))
        for macro, section in ('data', data), ('cleared', cleared):
            out += ['.macro in_%s' % macro, '\t.section ' + section, '\t.p2align 12', '.endm']
        out += ['.macro name n, object, at', '\t.globl %s\\n' % pre, '\t.set %s\\n, %s\\object+\\at' % (pre, pre), '.endm',
                '.macro object n', '\t.globl %s\\n' % pre, '%s\\n:' % pre, '.endm']
        if k == 'elf':
            out.append('\t.section .note.GNU-stack,"",@progbits')
    if fmt == 'any':
        out.append('#endif')
    for n, base, first, end, fill in (('data', FIRST, FIRST, split, BYTES % (split - FIRST)),
                                      ('cleared', page, split, END, '.zero 0x%X' % (END - page))):
        out += ['', '\tin_' + n, '\tobject ff7_' + n, '\t' + fill]
        out += ['\tname %s, ff7_%s, 0x%X' % (s, n, v - base) for s, v in syms if first <= v < end]
    return '\n'.join(out) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--exe', default=os.path.join(ROOT, 'orig/ff7.exe'))
    ap.add_argument('--format', choices=('any', 'macho', 'elf', 'coff'), default='any',
                    help='what data.S is for: any lets the preprocessor choose')
    ap.add_argument('--out', default=os.path.join(ROOT, 'native/gen'))
    ap.add_argument('--learn', metavar='1.02')
    ap.add_argument('-v', action='store_true', help='lists the null function words too')
    a = ap.parse_args()
    img = Image(a.exe)
    if (img.at, len(img.data), img.end) != (FIRST, 0x1E2600, 0xF4221C):
        die('%s is not version 1.00 of the game (US)' % a.exe)
    if a.learn:
        return learn(img, a.learn)
    os.makedirs(a.out, exist_ok=True)

    # names
    odd, named = {r['name'] for r in rows('elsewhere.csv')}, names_used()
    syms = sorted(((n, v) for n, v in named.items() if n not in odd), key=lambda s: (s[1], s[0]))
    lost = [n for n, v in syms if not FIRST <= v < END]
    if lost:
        die('names outside the data, to be decided in config/data/elsewhere.csv: ' + ' '.join(lost))
    # cleared data starts at the first name after the last byte that is not zero: the file's own end
    # lies inside an array
    last = len(img.data.rstrip(b'\0')) + FIRST
    split = min(v for _, v in syms if v >= last)
    data, vals = img.data[:split - FIRST], [v for _, v in syms]

    # words
    runtime = [(int(r['first'], 16), int(r['end'], 16)) for r in rows('runtime.csv')]
    words, by_hand = {}, {}
    for r in rows('pointers.csv'):
        for i in range(int(r['count'])):
            words[int(r['first'], 16) + i * int(r['step'])] = 'it moved'
    for r in rows('hand.csv'):
        w = int(r['word'], 16)
        by_hand[w] = r['reason']
        if r['kind'] == 'address':
            words[w] = 'by hand'
        else:
            words.pop(w, None)
    of_runtime = [w for w in words if any(x <= w < y for x, y in runtime)]
    for w in of_runtime:
        del words[w]
    funcs, heads = functions()
    types = declared()
    held = {}                                  # words the shared header declares to be pointers
    for i, (n, v) in enumerate(syms):
        stars, many = types.get(n, (0, False))
        if stars and v < split:
            stop = next((x for x in vals[i + 1:i + 4] if x > v), split) if many else v + 4
            held.update((w, n) for w in range(v, min(stop, split) - 3, 4))

    ordered = sorted(words)
    kinds, rec, frec, null, proto, info = collections.Counter(), [], [], [], {}, {}
    for i, w in enumerate(ordered):
        v = word(data, w - FIRST)
        if not TEXT <= v < END:
            die('%08X holds %08X, which is no address: config/data does not fit this program' % (w, v))
        if v < FIRST:
            if v not in funcs:
                die('%08X points at %08X, where no function starts' % (w, v))
            name, why = funcs[v]
            if why:
                null.append((w, v, why))
            elif name in heads:
                proto[name] = heads[name]
            frec.append((w, v, None if why else name))
            sym, kind = name or 'func_%08X' % v, 'a function starts there'
        else:
            k = bisect.bisect_right(vals, v) - 1
            near, from_ = syms[k] if k >= 0 else ('ff7_data', FIRST)
            sym = near + ('+0x%X' % (v - from_) if v != from_ else '')
            rec.append((w, v, sym))
            before, after = ordered[i - 1] if i else 0, ordered[i + 1] if i + 1 < len(ordered) else 0
            kind = 'a name of the sources' if v == from_ else \
                   'the start of a text' if v < split and string_at(data, v - FIRST) else \
                   'declared a pointer' if w in held else \
                   'one of a run of pointers' if w - before <= 64 or 0 < after - w <= 64 else 'its move alone'
        kinds[kind] += 1
        info[w] = (v, sym, words[w], kind)

    # what else looks like an address
    left, why_left = [], collections.Counter()
    starts, inside = set(vals), {x for w in ordered for x in range(w - 3, w + 4)}
    for o in range(0, len(data) - 3, 4):
        v, w = word(data, o), o + FIRST
        if not TEXT <= v < END or w in inside:
            continue
        if any(x <= w < y for x, y in runtime):
            why_left['only the C runtime reads it'] += 1
            continue
        look = 'function' if v < FIRST and v in funcs else 'name' if v in starts else \
               'text' if string_at(data, v - FIRST) else None
        if w in by_hand:
            left.append((w, v, look, by_hand[w]))
        elif w in held or look == 'function' and any(x <= v < y for x, y in STILL):
            left.append((w, v, 'declared a pointer (%s)' % held[w] if w in held else 'a function 1.02 did not move', 'NOT DECIDED'))
        elif look:
            left.append((w, v, look, 'the same number in 1.02, where every %s has moved' % look))
        why_left['a number that is only in the range' if not look else 'a number that is also where a %s starts' % look] += 1

    # the files
    put(os.path.join(a.out, 'data.bin'), data)
    put(os.path.join(a.out, 'data.S'), assembly(a.format, syms, split))
    c = ['/* Words of the game\'s data that hold an address, as original addresses (tools/datalift.py). */',
         '#include "game.h"', '#include "data.h"', '']
    known = set(re.findall(r'^(?:struct|union) (\w+)', read('include/types.h'), re.M))
    # as the converted core has them: what is called by address takes its pointers as 32 bits
    core = [t for _, t in text_of('native/src/**/*.cpp')] if proto else []
    for n in sorted(proto):
        m = next(filter(None, (re.search(r'^[A-Za-z][^;{}()]*\b%s\([^;{}]*\)(?=\s*\{)' % n, t, re.M) for t in core)), None)
        proto[n] = m[0].strip() if m else proto[n]
        c += ['struct %s;' % t for t in sorted(set(re.findall(r'\b([A-Z]\w*)\b(?= \*|>)', proto[n])) - known)]
        c.append(proto[n] + ';')
    c += ['', 'extern const unsigned ff7_data_split = 0x%08X;     /* cleared data starts here */' % split,
          '', 'extern const ff7_word ff7_words[] = {'] + ['    {0x%08X, 0x%08X},    /* %s */' % r for r in rec] + ['};']
    c += ['extern const int ff7_words_n = %d;' % len(rec), '', '#define F(f) ((void (*)(void))(f))',
          'extern const ff7_func_word ff7_func_words[] = {']
    c += ['    {0x%08X, %s},' % (w, 'F(%s)' % n if n else '0 /* func_%08X */' % v) for w, v, n in frec]
    c += ['};', 'extern const int ff7_func_words_n = %d;' % len(frec), '']
    put(os.path.join(a.out, 'pointers.cpp'), '\n'.join(c))
    put(os.path.join(a.out, 'pointers.csv'), 'word,value,target,why,and\n' +
        ''.join('%08X,%08X,%s,%s,%s\n' % ((w,) + info[w]) for w in ordered))
    put(os.path.join(a.out, 'left.csv'), 'word,value,looks like,why it is left\n' + ''.join('%08X,%08X,%s,"%s"\n' % l for l in left))

    # the report
    n = sum(1 for v in vals if v < split)
    print('data: %d names, %d in %d bytes of data and %d in %d bytes of cleared data' % (len(syms), n, len(data), len(syms) - n, END - split))
    print('%d words hold an address: %d moved in 1.02 with what they point at, %d by hand. What else says so:'
          % (len(ordered), sum(x == 'it moved' for x in words.values()), sum(x == 'by hand' for x in words.values())))
    for k, m in kinds.most_common():
        print('  %6d  %s' % (m, k))
    print('%d words are in the range of addresses and left alone (left.csv has the likely ones):' % sum(why_left.values()))
    for k, m in why_left.most_common():
        print('  %6d  %s' % (m, k))
    print('%d words hold an address that only the C runtime reads, and are left alone' % len(of_runtime))
    if null:
        print('%d of %d function words are null, for %d functions:' % (len(null), len(frec), len({v for _, v, _ in null})))
        for why, m in collections.Counter(x[2] for x in null).most_common():
            print('  %6d  %s' % (m, why))
        if a.v:
            print('\n'.join('          %08X -> func_%08X' % x[:2] for x in null))
    print('%d names have no place here: %s' % (len(odd & set(named)), ' '.join(sorted(odd & set(named)))))
    for l in left:
        if l[3] == 'NOT DECIDED':
            print('not decided: %08X holds %08X, %s' % l[:3])


if __name__ == '__main__':
    main()
