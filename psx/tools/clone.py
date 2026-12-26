#!/usr/bin/env python3
"""Carry written C to the routines that have the same shape in other places.

    python3 psx/tools/clone.py                 write every copy that can be made
    python3 psx/tools/clone.py --exact         only from routines that grade.csv calls exact

The magic overlays, the menus and the minigames hold many routines that differ in nothing but the
addresses in them. lots.py lists such a routine once, and one lot writes it. This tool takes that C,
puts in the other place's addresses, and writes one file for each segment and source file:
psx/src/<area>/<segment>/<file>.c. What it writes starts with a line that names the source; a file
without that line is never touched.

psx/config/copies.csv (segment,address,text,here) says where a copy differs from its source: text of the
source's header or C, as it stands in the copy, and what it is here. \n is a line's end.
"""
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codemap  # noqa: E402
import grade  # noqa: E402
import lots  # noqa: E402
import rom  # noqa: E402
import sym  # noqa: E402
import wrap  # noqa: E402

MARK = '/* The same code as %s, with the addresses of %s (tools/clone.py). */\n'
IDENT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|\b[A-Za-z_]\w*', re.S)
HEXA = re.compile(r'\b0x80[0-9A-Fa-f]{6}\b')


def group(text, i):
    """the end of the condition that begins at i"""
    depth = 0
    for m in re.compile(r'^[ \t]*#[ \t]*(if|endif)[^\n]*', re.M).finditer(text, i):
        depth += 1 if m.group(1) == 'if' else -1
        if depth == 0:
            return m.end()
    raise ValueError('a condition without its end')


def split(text):
    """C text -> its top level pieces [(kind, text)]: cpp, comment, decl, func, cond. cond is a whole #ifdef JAPAN with
    declarations in it. One with a routine in both ways under one header is a func; one round headers and routines is
    taken apart, and only what the American release has of it is given"""
    out, a, i, n = [], 0, 0, len(text)
    older = re.compile(r'(?!typedef|extern|struct|union|enum)[\w\s*]+\([\w\s,]+\)\s*(?:\w[\w\s*,]*;\s*)+$')   # parameters declared behind the list

    def quoted(i):
        q, i = text[i], i + 1
        while i < n and text[i] != q:
            i += 2 if text[i] == '\\' else 1
        return i + 1
    while i < n:
        if text[i].isspace():
            i += 1
            continue
        a = i
        if re.match(r'#\s*ifn?def\s+JAPAN\b', text[i:i + 40]):
            b = group(text, i)
            whole_, i = text[i:b], b
            inner = split(grade.told(whole_))
            other = '\n'.join(x for x in whole_.split('\n') if not re.match(r'\s*#', x))
            if grade.ALL_TAG.search(whole_):
                out += inner
            else:
                out.append(('func' if any(k == 'func' for k, _ in split(other)) else 'cond', whole_))
            continue
        if text[i] == '#':
            while i < n and text[i] != '\n':
                i = text.index('*/', i) + 2 if text.startswith('/*', i) else i + (2 if text[i] == '\\' else 1)
            out.append(('cpp', text[a:i]))
            continue
        if text.startswith('/*', i):
            i = text.index('*/', i) + 2
            out.append(('comment', text[a:i]))
            continue
        depth, body, assign = 0, False, False
        while i < n:
            c = text[i]
            if text.startswith('/*', i):
                i = text.index('*/', i) + 2
                continue
            if c in '"\'':
                i = quoted(i)
                continue
            if c in '({[':
                if c == '{' and depth == 0 and (text[a:i].rstrip().endswith(')') or older.match(text[a:i])):
                    body = True
                depth += 1
            elif c in ')}]':
                depth -= 1
                if depth == 0 and c == '}' and body:
                    i += 1
                    break
            elif c == ';' and depth == 0:
                i += 1
                if older.match(text[a:i]):
                    continue
                break
            i += 1
        out.append(('func' if body else 'decl', text[a:i]))
    return out


def words(text):
    return {m.group(0) for m in IDENT.finditer(text) if m.group(0)[0] not in '"\'/'}


def whole(path, seen=None):
    """a file with the headers that stand beside it worked in, as their addresses change too"""
    seen = set() if seen is None else seen
    out = []
    text = open(path, encoding='utf-8').read()
    guard = re.search(r'^#ifndef (\w+)\n#define \1\b.*\n', text, re.M) if path.endswith('.h') else None
    if guard:
        text = text[:guard.start()] + text[guard.end():]
        k = text.rindex('#endif')
        text = text[:k] + text[k:].split('\n', 1)[-1] if '\n' in text[k:] else text[:k]
    for line in text.split('\n'):
        m = re.match(r'\s*#\s*include\s+"([^"]+)"', line)
        h = m and os.path.join(os.path.dirname(path), m.group(1))
        if h and os.path.exists(h):
            if os.path.realpath(h) not in seen:
                seen.add(os.path.realpath(h))
                out.append(whole(h, seen))
            continue
        out.append(line)
    return '\n'.join(out)


class Source:
    """a written file: the routines in it and what each needs"""

    def __init__(self, path, told=False):
        """told: only what this release has, and its addresses (progress.py)"""
        self.path, self.fn, self.top = path, {}, []
        note = []
        for kind, t in split(grade.told(whole(path)) if told else whole(path)):
            if kind == 'comment':
                note.append(t)
                continue
            if kind == 'func':
                tag = [x[1:] for c in note for x in grade.places(c)]
                if tag:
                    s, a, name = tag[-1]
                    self.fn[s, a] = (name, '\n'.join(note[-1:]), t)
                    note = []
                    continue
            self.top.append((kind, t, words(t)))
            note = []

    def need(self, bodies):
        """the declarations that some bodies use, in the file's order"""
        have, take = set().union(*(words(b) for b in bodies)), set()
        while True:
            n = len(take)
            for k, (kind, t, w) in enumerate(self.top):
                if k in take:
                    continue
                if kind == 'cond':
                    if not made(t) & have:
                        continue
                elif kind == 'cpp':
                    m = re.match(r'#\s*define\s+(\w+)', t)
                    if m and m.group(1) not in have:
                        continue
                elif not declared(t) & have:
                    continue
                take.add(k)
                have |= w
            if len(take) == n:
                break
        return [self.top[k][1] for k in sorted(take)]


def made(t):
    """the names the declarations and definitions in a condition make"""
    out = set(re.findall(r'^\s*#\s*define\s+(\w+)', t, re.M))
    for kind, x in split('\n'.join(l for l in t.split('\n') if not re.match(r'\s*#\s*(if|else|endif)', l))):
        out |= declared(x) if kind == 'decl' else set()
    return out


def declared(t):
    """the names a declaration makes"""
    out = set()
    if re.match(r'\s*(typedef|struct|union|enum)\b', t):
        out |= set(re.findall(r'\b(?:struct|union|enum)\s+(\w+)\s*\{', t))
        if t.lstrip().startswith('enum') or 'enum' in t[:t.find('{') + 1]:
            out |= words(t)
        if t.lstrip().startswith('typedef'):
            flat = re.sub(r'\{.*\}', ' ', t, flags=re.S)
            m = re.search(r'\(\s*\*\s*(\w+)\s*\)\s*\(', flat)
            out.add(m.group(1) if m else re.findall(r'\w+', re.sub(r'\[[^\]]*\]', '', flat))[-1])
            return out
    flat = re.sub(r'/\*.*?\*/|=.*', ' ', re.sub(r'\{.*\}|\[[^\]]*\]', ' ', t, flags=re.S), flags=re.S)
    m = re.search(r'\(\s*\*\s*(\w+)', flat)         # a pointer to a routine
    if m:
        return out | {m.group(1)}
    m = re.search(r'(\w+)\s*\(', flat)              # a routine
    if m:
        return out | {m.group(1)}
    return out | {x[-1] for x in (re.findall(r'\w+', d) for d in flat.split(',')) if x}


def moves(f, g):
    """address in f's code -> the address g has there; None when they do not agree"""
    m = {}
    for k, i in enumerate(f.ins):
        j = g.ins[k]
        if i.m == 'jal' or i.m == 'j' and not f.va <= i.target < f.end:
            a, b = i.target, j.target
        elif k in f.refs and k in g.refs:
            a, b = f.refs[k], g.refs[k]
        elif (k in f.refs) != (k in g.refs):
            return None
        else:
            continue
        if m.setdefault(a, b) != b:
            return None
    m[f.va] = g.va
    return m


def quote(b):
    return '"%s"' % ''.join({10: '\\n', 13: '\\r', 9: '\\t', 34: '\\"', 92: '\\\\'}.get(c, chr(c) if 32 <= c < 127 else '\\%03o' % c) for c in b)


def cstring(seg, a):
    s = rom.BY[rom.where(seg, a)].bytes_(a, 400)
    return s[:s.find(b'\0')] if b'\0' in s else None


class Cloner:
    def __init__(self, exact):
        self.t, self.res = sym.table(), {}
        p = grade.RESULT
        if os.path.exists(p):
            self.res = {(r['segment'], int(r['address'], 16)): r['status'] for r in csv.DictReader(open(p))}
        self.exact, self.src, self.files = exact, {}, {}
        p = os.path.join(rom.CONFIG_US, 'jp', 'addresses.csv')
        self.both = {(r['segment'], int(r['us'], 16)) for r in csv.DictReader(open(p, encoding='utf-8'))}
        self.fixes = collections.defaultdict(list)
        p = os.path.join(rom.CONFIG, 'copies.csv')
        for r in csv.DictReader(open(p, encoding='utf-8')) if os.path.exists(p) else ():
            self.fixes[r['segment'], int(r['address'], 16)].append((r['text'].replace('\\n', '\n'), r['here'].replace('\\n', '\n')))
        self.first = {k: (f.seg, f.va) for k, f in lots.first_of_shape().items()}
        for d, _, fs in os.walk(rom.SRC):
            for n in sorted(fs):
                if n.endswith('.c'):
                    q = os.path.join(d, n)
                    head = open(q, encoding='utf-8').read(400)
                    if 'tools/clone.py' in head:
                        self.files[q] = head
                        continue
                    s = Source(q)
                    for k in s.fn:
                        self.src[k] = s

    def address(self, seg, f, m, a):
        """where a source symbol at a lies for the copy: a place the code names, or the base of places it names"""
        if a in m:
            return m[a]
        if rom.where(seg, a) == 'main':
            near = [x for x in m if a <= x < a + 0x4000]
            if not near or all(m[x] == x for x in near):
                return a
        up = sorted(x for x in m if a < x < a + 0x4000)
        down = sorted((x for x in m if a - 0x100 < x < a), reverse=True)
        for x in up[:1] or down[:1]:
            return a + m[x] - x
        return None

    def copy(self, f, g):
        """-> (declarations, note, body, {old name: new}) of g's C made from f's, or a reason"""
        s = self.src[f.seg, f.va]
        name, note, body = s.fn[f.seg, f.va]
        m = moves(f, g)
        if m is None:
            return 'the addresses do not agree'
        for a, b in list(m.items()):                 # tables of addresses the code reads: their entries go in pairs too
            if codemap.get(rom.where(f.seg, a) or '', a) or not a % 4 == b % 4 == 0:
                continue
            for k in range(0, 256, 4):
                x, y = (rom.BY[rom.where(s, v + k)].word(v + k) if rom.where(s, v + k) and rom.BY[rom.where(s, v + k)].holds(v + k) else 0 for s, v in ((f.seg, a), (g.seg, b)))
                if rom.where(f.seg, x) != f.seg or rom.where(g.seg, y) != g.seg or m.get(x, y) != y:
                    break
                m[x] = y
        near = [b[:b.index('{')].strip() + ';' for n, _, b in s.fn.values() if n != name and n in words(body)]
        decl, new = s.need([body] + near) + near, {}      # routines of the same file have no declaration there
        for w in sorted(words(body) | set().union(*(words(d) for d in decl)) if decl else words(body)):
            a = self.t.resolve(f.seg, w)
            if a is None or not sym.TOKEN.match(w) and w not in self.known(f.seg):
                continue
            b = self.address(f.seg, f, m, a)
            if b is None:
                if w in words(body):
                    return 'no place for ' + w
                continue
            code = w.startswith('func_') or codemap.get(rom.where(g.seg, b) or '', b) is not None
            new[w] = self.t.of(g.seg, b, code)
        text = {}
        for a, b in m.items():
            if rom.where(f.seg, a) and rom.where(g.seg, b):
                x, y = cstring(f.seg, a), cstring(g.seg, b)
                if x and y and x != y:
                    text[quote(x)] = quote(y)

        def one(x):
            w = x.group(0)
            return text.get(w, w) if w[0] == '"' else new.get(w, w) if w[0] not in "'/" else w

        def fixed(x):
            a = int(x.group(0), 16)
            return '0x%08X' % m[a] if a in m else x.group(0)
        put = lambda t: HEXA.sub(fixed, IDENT.sub(one, t))
        me = new.get(name, self.t.of(g.seg, g.va, True))
        lines = [x for x in note.split('\n')]
        note = '\n'.join(IDENT.sub(one, x) if not grade.TAG.search(x) else grade.ANY_TAG.sub(lambda y: '@%s %s %08X %s' % (y.group(1), g.seg, g.va, me), x) for x in lines)
        note = '\n'.join(x if grade.TAG.search(x) else re.sub(r'\b[A-Za-z_]\w*\b', lambda y: new.get(y.group(0), y.group(0)), x) for x in note.split('\n'))
        note, body = self.told(f, g, note), put(body)
        decl = [put(d) for d in decl]
        for x, y in self.fixes.pop((g.seg, g.va), ()):
            find = re.compile(r'(?:\n \*)?\s+'.join(re.escape(w) for w in re.split(r'(?:\n \*)?\s+', x)))     # the source's lines may be filled anew
            if not any(find.search(z) for z in [note, body] + decl):
                print('  psx/config/copies.csv: nothing to change for %s %08X: %s' % (g.seg, g.va, x))
            note, body, decl = find.sub(lambda m: y, note), find.sub(lambda m: y, body), [find.sub(lambda m: y, d) for d in decl]
        return decl, note, body

    def what(self, seg, va):
        """the first sentence of what a routine's header says it does, or None"""
        s = rom.where(seg, va)
        for k in ((s, va), self.first.get((s, va))):
            if k in self.src:
                m = re.search(r'WHAT IT DOES:\s*(.*?)(?=\n \* [A-Z][A-Za-z]*:|\*/|\Z)', self.src[k].fn[k][1], re.S)
                t = re.sub(r'\s*\n \*\s*', ' ', m.group(1)).strip() if m else ''
                t = re.split(r'(?<=[.])\s', t)[0]
                return t if t and not re.search(r'\b(?:func|D)_[0-9A-F]{8}\b', t) else None
        return None

    def told(self, f, g, note):
        """A short routine that calls something else than its source does means something else: its header says only what
        the code shows, which is what it calls."""
        def form(a, b):
            s = rom.where(a, b)
            r = codemap.get(s, b) if s else None
            return r and lots.shape(r)
        calls = [(i.target, j.target) for i, j in zip(f.ins, g.ins) if i.m == 'jal']
        if len(f.ins) > 16 or all(a == b or form(f.seg, a) == form(g.seg, b) for a, b in calls):
            return note
        tag = re.search(r'^.*@(?:routine|behaves).*$', note, re.M).group(0)
        says = []
        for _, b in calls:
            w = self.what(g.seg, b)
            says.append(self.t.of(g.seg, b, True) + (', which ' + w[0].lower() + w[1:].rstrip('.') if w else ''))
        text = 'WHAT IT DOES: Calls %s.' % ', then '.join(dict.fromkeys(says))
        out, line = [], ' *'
        for w in text.split():
            if len(line) + len(w) > 139:
                out.append(line)
                line = ' *     '
            line += ' ' + w
        how = ' * HOW: %s' % ('Nothing but the call.' if len(f.ins) <= 8 and len(calls) == 1 else 'The same few steps as %s of %s.' % (self.t.of(f.seg, f.va, True), f.seg))
        return '\n'.join(['/*', tag] + out + [line, how, ' * Entry and exit: those of what it calls.', ' */'])

    def known(self, seg):
        if not hasattr(self, '_known'):
            self._known = collections.defaultdict(set)
            for s, n in self.t.va:
                self._known[s].add(n)
        return set().union(*(self._known[x] for x in rom.BY[seg].sees))

    def run(self):
        out, why, n, z, todo = collections.OrderedDict(), collections.Counter(), 0, 0, 0
        area = lambda s: rom.BY[s].group
        for key, f in lots.first_of_shape().items():
            if (f.seg, f.va) == key:
                continue
            g = codemap.get(*key)
            if key in self.src:                      # somebody wrote it by hand
                continue
            if (f.seg, f.va) not in self.src or self.exact and self.res.get((f.seg, f.va)) != 'EXACT':
                todo += 1
                continue
            r = self.copy(f, g)
            if isinstance(r, str):
                why[r.split(' for ')[0]] += 1
                continue
            s = self.src[f.seg, f.va]
            stem = os.path.splitext(os.path.basename(s.path))[0]
            if f.seg != g.seg:
                stem = '%s_%s' % (f.seg, stem) if not stem.startswith(f.seg) else stem
            else:
                stem += '_again'
            p = os.path.join(rom.SRC, area(g.seg), '' if area(g.seg) == g.seg else g.seg, stem + '.c')
            opt = re.search(r'/\* @build [^*]*\*/', open(s.path, encoding='utf-8').read())
            types = {w: d for d in r[0] if d.lstrip().startswith('extern') for w in re.findall(r'\b(?:D|func)_[0-9A-F]{8}\b', d)}
            k, first = 1, p
            while True:                              # two copies may see one global as different things: a file each
                e = out.setdefault((p, s.path, g.seg), dict(decl=collections.OrderedDict(), types={}, fn=[], opt=opt and opt.group(0)))
                if all(e['types'].get(w, d) == d for w, d in types.items()):
                    break
                k += 1
                p = first[:-2] + '_%d.c' % k
            e['types'].update(types)
            for d in r[0]:
                e['decl'].setdefault(d)
            e['fn'].append((g.va, r[1], r[2]))
            n, z = n + 1, z + g.size
        made = set()
        for (p, src, seg), e in out.items():
            t = MARK % (os.path.relpath(src, rom.SRC), seg) + (e['opt'] + '\n' if e['opt'] else '')
            t += '\n'.join(e['decl']) + '\n'
            for va, note, body in sorted(e['fn']):
                piece = note + '\n' + body + '\n'
                if (seg, va) not in self.both:           # the Japanese release does not have it
                    piece = '#ifndef JAPAN\n' + piece.replace('@routine', '@us-routine', 1) + '#endif\n'
                t += '\n' + piece
            t = wrap.wrapped(t)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            if not os.path.exists(p) or open(p, encoding='utf-8').read() != t:
                if os.path.exists(p) and p not in self.files:
                    raise SystemExit(p + ' was written by hand')
                open(p, 'w', encoding='utf-8').write(t)
            made.add(p)
        for p in set(self.files) - made:             # its source is gone
            os.remove(p)
        for k in self.fixes:
            print('  psx/config/copies.csv: no such copy:', k[0], '%08X' % k[1])
        print('%d copies, %d bytes, in %d files; %d wait for their source' % (n, z, len(made), todo))
        for k, v in why.most_common():
            print('  not made, %s: %d' % (k, v))


if __name__ == '__main__':
    Cloner('--exact' in sys.argv).run()
