#!/usr/bin/env python3
"""The README's progress blocks and pictures, from what tools/grade.py measured.

    python3 tools/progress.py            rewrite the blocks between README.md's markers,
                                         docs/progress.svg and docs/progress-map.svg, and print
                                         the summary
    python3 tools/progress.py --check    change nothing; exit 1 if any of them is stale
    python3 tools/progress.py --print    print the blocks only

The markers are <!-- progress:start --> <!-- progress:end --> and
<!-- progress-detail:start --> <!-- progress-detail:end -->. A block whose markers are not in
README.md is printed instead.

Progress is code bytes over all the code bytes of the game: the functions of class game in
config/tus.csv, code nothing reaches included, libraries left out. Until that table is there,
every function of config/ghidra_functions.csv counts. A function's bytes count

  written     when its source is there and is not certified yet;
  M1          when grade.py found it EXACT, or, for what was assembly in the original (tagged
              @behaves), when behave.py found that it does the same as the original;
  M2          when it is EXACT, no placeholder is left in its name or its body, and its header
              says WHAT IT DOES and HOW.

What is written counts in neither. The input is build/match/grade.csv and
build/match/behave.csv. A function belongs to the
area it is filed in, the first directory under src/; one not filed yet to the area of its file in
config/tus.csv, where that names one under src/.
"""
import collections
import csv
import html
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import grade  # noqa: E402
import names  # noqa: E402

README = os.path.join(grade.ROOT, 'README.md')
PICTURES = 'docs/progress.svg', 'docs/progress-map.svg'
TITLE = 'Final Fantasy VII'
UNFILED = 'not filed yet'
BAR_W, CELL_W = 40, 12

M2, EXACT, BEHAVES, WRITTEN, TODO = 'M2', 'byte exact', 'behaviour exact', 'written', 'to do'
ORDER = (M2, EXACT, BEHAVES, WRITTEN, TODO)
CERTIFIED = (M2, EXACT, BEHAVES)
COLOUR = {M2: '#1f6feb', EXACT: '#8cb4f5', BEHAVES: '#2da44e', WRITTEN: '#e3b341', TODO: '#d0d7de'}
LEGEND = {M2: 'M2: byte exact, named and documented', EXACT: 'M1: byte exact, names or header missing',
          BEHAVES: 'M1: behaviour exact', WRITTEN: 'written, not certified yet', TODO: 'to do'}
INK, SUB, TRACK = '#24292f', '#57606a', '#e6e9ed'


# ---------------------------------------------------------------- what is measured

class Function:
    def __init__(self, va, size, area):
        self.va, self.size, self.name, self.file, self.area, self.status = va, size, 'func_%08X' % va, None, area, TODO
        self.tokens = []


def area_of(path):
    """the first directory under src/ of a path like src/battle/battle.cpp, or None"""
    parts = [x for x in path.replace('\\', '/').split('/') if x not in ('', '.')]
    if parts[:1] == ['src']:
        parts = parts[1:]
    return parts[0] if len(parts) > 1 and ':' not in parts[0] else None


class Measured:
    def __init__(self):
        self.all, self.classes = {}, collections.Counter()
        tus = grade.table('tus.csv')
        self.mapped = bool(tus)
        for r in tus or [dict(r, **{'class': 'game'}) for r in grade.table('ghidra_functions.csv')]:
            self.classes[r['class']] += int(r['size'], 0)
            if r['class'] == 'game':
                va = grade.number(r['va'])
                self.all[va] = Function(va, int(r['size'], 0), area_of(r.get('file', '')) or UNFILED)
        p = os.path.join(grade.OUT, 'grade.csv')
        self.graded = os.path.exists(p)
        exact = {(int(r['va'], 16), r['file']) for r in csv.DictReader(open(p, encoding='utf-8')) if r['status'] == 'EXACT'} if self.graded else set()
        p = os.path.join(grade.OUT, 'behave.csv')
        behaves = {(int(r['va'], 16), r['file']): r['sha'] for r in csv.DictReader(open(p, encoding='utf-8')) if r['status'] == 'SAME'} if os.path.exists(p) else {}
        self.elsewhere = 0                              # tagged, and not of class game
        for path in grade.sources():
            text = grade.read(path)
            code, rel = grade.blank(text, True), os.path.relpath(path, grade.ROOT)
            for f in grade.functions(text, code):
                r = self.all.get(f.va)
                if r is None:
                    self.elsewhere += 1
                    continue
                ok = (f.va, rel) in exact
                if r.file and (r.status in CERTIFIED or not ok):
                    continue
                r.name, r.file, r.area = f.name, rel, area_of(rel) or 'src'
                if f.close is None:
                    r.status = WRITTEN
                    continue
                r.tokens = names.placeholders(f.name + ' ' + text[f.after:f.close])
                said = 'WHAT IT DOES:' in f.header and re.search(r'\bHOW:', f.header)
                alike = f.tag == 'behaves' and behaves.get((f.va, rel)) == grade.digest(text)
                r.status = (M2 if said and not r.tokens else EXACT) if ok else BEHAVES if alike and said and not r.tokens else WRITTEN
        by = {r.name: r for r in self.all.values() if r.file}
        for path in grade.sources():                    # what the compiler makes for a function shares its status
            rel = os.path.relpath(path, grade.ROOT)
            for va, name in grade.MADE.findall(grade.read(path)):
                r, parent = self.all.get(int(va, 16)), by.get(name)
                if r and parent and parent.file == rel:
                    r.name, r.file, r.area, r.tokens = 'by ' + name, rel, parent.area, parent.tokens
                    r.status = parent.status if (r.va, rel) in exact and parent.status in CERTIFIED else WRITTEN
        self.old = grade.stale() if self.graded else []
        self.code = sum(r.size for r in self.all.values())
        self.sums = collections.defaultdict(lambda: [0, 0])
        for r in self.all.values():
            for area in (None, r.area):
                s = self.sums[area, r.status]
                s[0] += r.size
                s[1] += 1

    def of(self, *status, area=None):
        """(bytes, functions) with one of these statuses"""
        l = [self.sums.get((area, s), (0, 0)) for s in status]
        return sum(b for b, _ in l), sum(n for _, n in l)

    def areas(self):
        """(name, bytes), largest first, what is not filed last"""
        l = [(a, self.of(*ORDER, area=a)[0]) for a in {r.area for r in self.all.values()}]
        return sorted(l, key=lambda x: (x[0] == UNFILED, -x[1], x[0]))


# ---------------------------------------------------------------- the blocks

def pct(a, b):
    """One decimal, rounded down: 100.0% is said of nothing unfinished."""
    return '%d.%d%%' % divmod(1000 * a // b, 10) if b else '0.0%'


def num(n):
    return format(n, ',')


def bar(a, b, width):
    n = width * a // b if b else 0
    return '█' * n + '░' * (width - n)


def headline(m):
    return 'M1 %s, M2 %s' % (pct(m.of(*CERTIFIED)[0], m.code), pct(m.of(M2)[0], m.code))


def status_block(m):
    m1, m2, wr = m.of(*CERTIFIED), m.of(M2), m.of(WRITTEN)
    out = ['**%s** of %s B of the game\'s code, code nothing reaches included.' % (headline(m), num(m.code)), '', '```']
    for what, (b, n) in (('M1  certified: byte exact, or behaviour exact where the original is assembly', m1),
                         ('M2  byte exact, every name in place, every function documented', m2)):
        out += [what, '    %s  %6s   %s / %s B, %s of %s functions' % (
            bar(b, m.code, BAR_W), pct(b, m.code), num(b), num(m.code), num(n), num(len(m.all)))]
    out += ['```']
    if not m.graded:
        out += ['', 'Not measured yet, so counted as 0 above: run `tools/grade.py`.']
    if not m.mapped:
        out += ['', 'The library code is not told apart from the game\'s yet, so the count above is of all functions.']
    out += ['', '![Progress of the whole game and by area](%s)' % PICTURES[0], '',
            '![Every function by area, coloured by status](%s)' % PICTURES[1], '',
            'Every box is one function, sized by its code bytes and grouped by area: blue M2, light blue byte exact '
            'with names or its header missing, green behaviour exact, amber written but not certified, grey to do.', '', '| | |', '|---|---|',
            '| Functions byte exact | %s of %s |' % (num(m.of(M2, EXACT)[1]), num(len(m.all))),
            '| Functions behaviour exact, assembly in the original | %s, %s B |' % (num(m.of(BEHAVES)[1]), num(m.of(BEHAVES)[0])),
            '| Written, not certified yet | %s functions, %s B |' % (num(wr[1]), num(wr[0]))]
    if m.mapped:
        out += ['| Outside the count: %s | %s B |' % (k, num(b)) for k, b in sorted(m.classes.items()) if k != 'game']
    out += ['', 'Percentages are rounded down. What is written counts in neither M1 nor M2 until it is certified. '
            'Generated by `tools/progress.py`.']
    return '\n'.join(out)


def cell(a, b, bars=True):
    return '%s%s: %s B' % ('`%s` ' % bar(a, b, CELL_W) if bars else '', pct(a, b), num(a))


def detail_block(m):
    out = ['| Area | Functions | Code | Behaviour exact | M1 | M2 |', '|---|--:|--:|--:|---|---|']
    for name, size in m.areas() + [(None, m.code)]:
        of = lambda *s: m.of(*s, area=name)
        out.append('| %s | %s | %s B | %s | %s | %s |' % (
            name or '**All**', num(of(*ORDER)[1]), num(size), cell(of(BEHAVES)[0], size, False),
            cell(of(*CERTIFIED)[0], size), cell(of(M2)[0], size)))
    return '\n'.join(out)


# ---------------------------------------------------------------- the pictures

def head(w, h):
    return ['<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d" '
            'font-family="-apple-system,Segoe UI,Helvetica,Arial,sans-serif">' % (w, h, w, h),
            '<rect width="%d" height="%d" fill="#ffffff"/>' % (w, h)]


def text(x, y, size, s, fill=INK, more=''):
    return '<text x="%g" y="%g" font-size="%d" fill="%s"%s>%s</text>' % (x, y, size, fill, more, html.escape(s))


def legend(y):
    out, x = [], 16
    for k in ORDER:
        out.append('<rect x="%d" y="%d" width="12" height="12" fill="%s"/>' % (x, y, COLOUR[k]))
        out.append(text(x + 16, y + 10, 11, LEGEND[k], SUB))
        x += 28 + 6 * len(LEGEND[k])
    return out


def bars(m):
    """one bar for each measure of the whole game, one for each area"""
    W, L, H, STEP, BOLD = 930, 170, 16, 22, ' font-weight="600"'
    w, y, body = W - L - 220, 84, []

    def row(name, parts, note):
        nonlocal y
        body.append(text(L - 8, y + 12, 12, name, INK, ' text-anchor="end"'))
        body.append('<rect x="%d" y="%d" width="%d" height="%d" rx="3" fill="%s"/>' % (L, y, w, H, TRACK))
        x = L
        for share, colour in parts:
            if share > 0:
                body.append('<rect x="%.1f" y="%d" width="%.1f" height="%d" fill="%s"/>' % (x, y, w * share, H, colour))
                x += w * share
        body.append(text(L + w + 8, y + 12, 11, note, SUB))
        y += STEP
    body.append(text(16, y, 14, 'Whole game', INK, BOLD))
    y += 10
    for name, status in (('M1', CERTIFIED), ('M2', (M2,))):
        b = m.of(*status)[0]
        row(name, [(m.of(s)[0] / (m.code or 1), COLOUR[s]) for s in status], '%s of %.1f KB' % (pct(b, m.code), m.code / 1024))
    y += 24
    body.append(text(16, y, 14, 'By area', INK, BOLD))
    y += 10
    for name, size in m.areas():
        row(name, [(m.of(s, area=name)[0] / (size or 1), COLOUR[s]) for s in ORDER[:-1]], 'M1 %s, M2 %s of %.1f KB' % (
            pct(m.of(*CERTIFIED, area=name)[0], size), pct(m.of(M2, area=name)[0], size), size / 1024))
    out = head(W, y + 14)
    out += [text(16, 28, 17, '%s: %s' % (TITLE, headline(m)), INK, BOLD)] + legend(42)
    return '\n'.join(out + body + ['</svg>']) + '\n'


def squarify(items, x, y, w, h):
    """[(weight, thing)], largest first -> (x, y, w, h, thing), filling the rectangle with near squares."""
    items = [i for i in items if i[0] > 0]
    if not items or w <= 0 or h <= 0:
        return
    scale = w * h / sum(i[0] for i in items)
    i = 0
    while i < len(items):
        side = min(w, h)
        if side <= 0:
            return
        row, area, worst = [], 0.0, None
        for weight, thing in items[i:]:
            a = weight * scale
            thick = (area + a) / side
            big, small = max(row[0][0] if row else 0, weight) * scale, weight * scale       # largest first
            now = max(big / thick ** 2, thick ** 2 / small)
            if worst is not None and now > worst:
                break
            row.append((weight, thing))
            area, worst = area + a, now
        i += len(row)
        thick, off = area / side, 0.0
        for weight, thing in row:
            length = weight * scale / thick
            yield (x + off, y, length, thick, thing) if w < h else (x, y + off, thick, length, thing)
            off += length
        if w < h:
            y, h = y + thick, h - thick
        else:
            x, w = x + thick, w - thick


def treemap(m):
    """Every function a box. Those to do are one path for each area, which keeps the file small;
    the others say on hover what they are."""
    W, H, T, PAD = 1200, 760, 52, 1.5
    out = head(W, H + T) + [text(16, 22, 16, '%s: %s. Every function, sized by its code bytes' % (TITLE, headline(m)),
                                 INK, ' font-weight="600"')] + legend(32)
    parts = {}
    for r in m.all.values():
        parts.setdefault(r.area, []).append(r)
    big_first = sorted(((sum(r.size for r in rs), (part, rs)) for part, rs in parts.items()), key=lambda i: (-i[0], i[1][0]))
    for gx, gy, gw, gh, (part, rs) in squarify(big_first, 0, T, W, H):
        label = 14 if gw > 60 and gh > 24 else 0
        out.append('<rect x="%.1f" y="%.1f" width="%.1f" height="%.1f" fill="#f6f8fa" stroke="#ffffff"/>' % (gx, gy, gw, gh))
        if label:
            out.append(text(round(gx + 3, 1), round(gy + 11, 1), 10, part))
        items = sorted(((r.size, r) for r in rs), key=lambda i: (-i[0], i[1].va))
        todo = []
        for bx, by, bw, bh, r in squarify(items, gx + PAD, gy + PAD + label, gw - 2 * PAD, gh - 2 * PAD - label):
            bw, bh = max(bw - .5, .3), max(bh - .5, .3)
            if r.status == TODO:
                todo.append('M%.1f %.1fh%.1fv%.1fh-%.1fz' % (bx, by, bw, bh, bw))
            else:
                out.append('<rect x="%.1f" y="%.1f" width="%.1f" height="%.1f" fill="%s"><title>%s</title></rect>' % (
                    bx, by, bw, bh, COLOUR[r.status], html.escape('%s %08X, %s B, %s' % (r.name, r.va, num(r.size), r.status))))
        if todo:
            out.append('<path fill="%s" d="%s"/>' % (COLOUR[TODO], ''.join(todo)))
    return '\n'.join(out + ['</svg>']) + '\n'


# ---------------------------------------------------------------- writing them

def put_block(s, name, body):
    """the text with the block between its markers, or None when it has no markers"""
    start, end = '<!-- %s:start -->' % name, '<!-- %s:end -->' % name
    i, j = s.find(start), s.find(end)
    return None if i < 0 or j < i else s[:i] + start + '\n' + body + '\n' + s[j:]


def main(argv):
    m = Measured()
    status, detail = status_block(m), detail_block(m)
    if m.old:
        print('progress: %d sources changed since they were graded (%s%s); run tools/grade.py' % (
            len(m.old), ', '.join(m.old[:5]), ', ...' if len(m.old) > 5 else ''), file=sys.stderr)
    if '--print' in argv:
        print(status + '\n\n' + detail)
        return 0
    want = {os.path.join(grade.ROOT, PICTURES[0]): bars(m), os.path.join(grade.ROOT, PICTURES[1]): treemap(m)}
    readme = page = open(README, encoding='utf-8').read() if os.path.exists(README) else ''
    for name, body in (('progress', status), ('progress-detail', detail)):
        new = put_block(page, name, body)
        if new is None:
            print('README.md has no %s markers; the block is:\n\n%s\n' % (name, body))
        else:
            page = new
    if page != readme:
        want[README] = page
    now = lambda p: open(p, encoding='utf-8').read() if os.path.exists(p) else None
    stale = [p for p, s in want.items() if now(p) != s]
    if '--check' in argv:
        if stale:
            print('progress: stale: ' + ', '.join(os.path.relpath(p, grade.ROOT) for p in stale), file=sys.stderr)
        return int(bool(stale))
    for p in stale:
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', encoding='utf-8', newline='\n') as f:
            f.write(want[p])
    for name, st in (('M1', CERTIFIED), ('M2', (M2,)), ('behaviour exact', (BEHAVES,)), ('written, not certified', (WRITTEN,)), ('to do', (TODO,))):
        b, n = m.of(*st)
        print('%-20s %6s %9s of %s bytes %6s functions' % (name, pct(b, m.code), num(b), num(m.code), num(n)))
    if m.elsewhere:
        print('%d tagged functions are not of class game and do not count' % m.elsewhere)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
