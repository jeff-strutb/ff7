#!/usr/bin/env python3
"""The README's progress blocks and pictures of the PlayStation game, from what the tools measured.

    python3 psx/tools/progress.py            rewrite the two blocks between psx/README.md's markers,
                                             psx/docs/status.svg and psx/docs/status-map.svg, and
                                             print the summary
    python3 psx/tools/progress.py --check    change nothing; exit 1 if any of them is stale
    python3 psx/tools/progress.py --print    print the blocks only

Progress is code bytes over all the code bytes of the game: class game in psx/config/functions.csv,
code nothing reaches included, Sony's library left out. A routine that several programs hold counts
in each of them. A routine's bytes count

  written     when a C file holds it and it is not certified yet;
  M1          when grade.py found it EXACT, or, for what was assembly in the original (tagged
              @behaves), when behave.py found that it does the same as the original;
  M2          when it is EXACT, no placeholder is left in its name or its body, its header says
              WHAT IT DOES and HOW, and build.py put its program together with no differing byte.

What is written counts in neither. The inputs are build/psx/grade.csv, build/psx/behave.csv and
build/psx/image.json, which are not tracked. Where they or the game are missing, as on a machine that only has the repository,
--check compares the README, the pictures and functions.csv with each other.

FF7_RELEASE=jp does the same for the Japanese release: psx/config/jp/functions.csv, build/psx-jp, the README's
progress-jp markers, psx/docs/status-jp.svg and psx/docs/status-map-jp.svg.
"""
import collections
import csv
import html
import json
import os
import re
import sys

PSX = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(PSX)
README = os.path.join(PSX, 'README.md')
RELEASE = os.environ.get('FF7_RELEASE') or 'us'
SUFFIX = '' if RELEASE == 'us' else '-' + RELEASE            # of the pictures, the markers and the directories
PICTURES = 'docs/status%s.svg' % SUFFIX, 'docs/status-map%s.svg' % SUFFIX
MARKS = 'progress' + SUFFIX, 'progress-detail' + SUFFIX
FUNCTIONS = os.path.join(PSX, 'config', *([] if RELEASE == 'us' else [RELEASE]), 'functions.csv')
GRADE, BEHAVE, IMAGE = (os.path.join(ROOT, 'build', 'psx' + SUFFIX, n) for n in ('grade.csv', 'behave.csv', 'image.json'))
TITLE = 'Final Fantasy VII, PlayStation' + {'us': '', 'jp': ', Japanese release'}[RELEASE]
BAR_W, CELL_W = 40, 12

M2, EXACT, BEHAVES, WRITTEN, TODO = 'M2', 'byte exact', 'behaviour exact', 'written', 'to do'
ORDER = (M2, EXACT, BEHAVES, WRITTEN, TODO)
CERTIFIED = (M2, EXACT, BEHAVES)
COLOUR = {M2: '#1f6feb', EXACT: '#8cb4f5', BEHAVES: '#2da44e', WRITTEN: '#e3b341', TODO: '#d0d7de'}
LEGEND = {M2: 'M2: byte exact, named and documented', EXACT: 'M1: byte exact, names or header missing',
          BEHAVES: 'M1: behaviour exact', WRITTEN: 'written, not certified yet', TODO: 'to do'}
INK, SUB, TRACK = '#24292f', '#57606a', '#e6e9ed'
ABOUT = {'main': 'the executable: kernel, sound, disc, menu windows', 'battle': 'the battle program, its start and its end', 'field': 'the field program, the disc change, the ending',
         'world': 'the world map', 'menu': 'the menu screens', 'mini': 'the minigames', 'magic': 'magic, summons and attacks'}


# ---------------------------------------------------------------- what is measured

class Routine:
    def __init__(self, seg, va, size, area):
        self.seg, self.va, self.size, self.area = seg, va, size, area
        self.name, self.status = 'func_%08X' % va, TODO


def functions():
    with open(FUNCTIONS, encoding='utf-8') as f:
        return list(csv.DictReader(f))


class Measured:
    def __init__(self):
        sys.path.insert(0, os.path.join(PSX, 'tools'))
        import behave
        import clone
        import grade
        import names
        import rom
        self.all, self.library, self.odd = {}, 0, []
        for r in functions():
            if r['class'] == 'game':
                k = r['segment'], int(r['address'], 16)
                self.all[k] = Routine(*k, int(r['bytes']), rom.BY[k[0]].group)
            else:
                self.library += int(r['bytes'])
        self.graded, self.built = os.path.exists(GRADE), os.path.exists(IMAGE)
        exact = set()
        if self.graded:
            for r in csv.DictReader(open(GRADE, encoding='utf-8')):
                if r['status'] == 'EXACT':
                    exact.add((r['segment'], int(r['address'], 16), r['file']))
        behaves = {}
        if os.path.exists(BEHAVE):
            behaves = {(r['segment'], int(r['address'], 16), r['file']): r['sha'] for r in csv.DictReader(open(BEHAVE, encoding='utf-8')) if r['status'] == 'SAME'}
        was_assembly = {(s, a) for s, files in behave.tagged().items() for f in files.values() for a in f.values()}
        whole = set()
        if self.built:
            whole = {s for s, r in json.load(open(IMAGE))['segments'].items() if r['diff'] == 0 and not r['error']}
        self.same = len(whole), len(rom.SEGS)
        self.old = []
        for p in grade.sources():
            rel = os.path.relpath(p, ROOT)
            if self.graded and os.path.getmtime(p) > os.path.getmtime(GRADE):
                self.old.append(rel)
            for k, (name, note, body) in clone.Source(p, True).fn.items():
                r = self.all.get(k)
                if r is None:
                    self.odd.append('%s %08X' % k)
                    continue
                ok = (*k, rel) in exact
                alike = k in was_assembly and behaves.get((*k, rel)) == behave.digest(p)
                if r.status in CERTIFIED or r.status == WRITTEN and not ok:
                    continue
                r.name = name
                said = 'WHAT IT DOES:' in note and re.search(r'\bHOW:', note)
                r.status = (BEHAVES if alike else WRITTEN) if not ok else M2 if said and k[0] in whole and not names.placeholders(name + ' ' + body) else EXACT
        self.code = sum(r.size for r in self.all.values())
        self.sums = collections.defaultdict(lambda: [0, 0])
        for r in self.all.values():
            for area in (None, r.area):
                s = self.sums[area, r.status]
                s[0] += r.size
                s[1] += 1

    def of(self, *status, area=None):
        """(bytes, routines) with one of these statuses"""
        l = [self.sums.get((area, s), (0, 0)) for s in status]
        return sum(b for b, _ in l), sum(n for _, n in l)

    def areas(self):
        """(name, bytes), largest first"""
        l = [(a, self.of(*ORDER, area=a)[0]) for a in {r.area for r in self.all.values()}]
        return sorted(l, key=lambda x: (-x[1], x[0]))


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
                         ('M2  byte exact, every name in place, every routine documented, its program rebuilt', m2)):
        out += [what, '    %s  %6s   %s / %s B, %s of %s routines' % (
            bar(b, m.code, BAR_W), pct(b, m.code), num(b), num(m.code), num(n), num(len(m.all)))]
    out += ['```']
    if not m.graded:
        out += ['', 'Not graded yet, so counted as 0 above: run `psx/tools/grade.py`.']
    if not m.built:
        out += ['', 'Not built yet, so nothing counts in M2: run `psx/tools/build.py`.']
    out += ['', '![Progress of the whole game and by area](%s)' % PICTURES[0], '',
            '![Every routine by area, coloured by status](%s)' % PICTURES[1], '',
            'Every box is one routine, sized by its code bytes and grouped by area: blue M2, light blue byte exact '
            'with names or its header missing, green behaviour exact, amber written but not certified, grey to do.', '', '| | |', '|---|---|',
            '| Routines byte exact | %s of %s |' % (num(m.of(M2, EXACT)[1]), num(len(m.all))),
            '| Routines behaviour exact, assembly in the original | %s, %s B |' % (num(m.of(BEHAVES)[1]), num(m.of(BEHAVES)[0])),
            '| Written, not certified yet | %s routines, %s B |' % (num(wr[1]), num(wr[0])),
            '| Programs rebuilt with no differing byte | %d of %d |' % m.same,
            '| Outside the count: Sony\'s library | %s B |' % num(m.library), '',
            'Percentages are rounded down. What is written counts in neither M1 nor M2 until it is certified. '
            'Generated by `psx/tools/progress.py`.']
    return '\n'.join(out)


def cell(a, b, bars=True):
    return '%s%s: %s B' % ('`%s` ' % bar(a, b, CELL_W) if bars else '', pct(a, b), num(a))


def detail_block(m):
    out = ['| Area | Routines | Code | Behaviour exact | Written, not certified | M1 | M2 |', '|---|--:|--:|--:|--:|---|---|']
    for name, size in m.areas() + [(None, m.code)]:
        of = lambda *s: m.of(*s, area=name)
        out.append('| %s | %s | %s B | %s | %s | %s | %s |' % (
            '%s: %s' % (name, ABOUT[name]) if name else '**All**', num(of(*ORDER)[1]), num(size), cell(of(BEHAVES)[0], size, False), cell(of(WRITTEN)[0], size, False),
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
    """Every routine a box. Those to do are one path for each area, which keeps the file small;
    the others say on hover what they are."""
    W, H, T, PAD = 1200, 760, 52, 1.5
    out = head(W, H + T) + [text(16, 22, 16, '%s: %s. Every routine, sized by its code bytes' % (TITLE, headline(m)),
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
        items = sorted(((r.size, r) for r in rs), key=lambda i: (-i[0], i[1].seg, i[1].va))
        todo = []
        for bx, by, bw, bh, r in squarify(items, gx + PAD, gy + PAD + label, gw - 2 * PAD, gh - 2 * PAD - label):
            bw, bh = max(bw - .5, .3), max(bh - .5, .3)
            if r.status == TODO:
                todo.append('M%.1f %.1fh%.1fv%.1fh-%.1fz' % (bx, by, bw, bh, bw))
            else:
                out.append('<rect x="%.1f" y="%.1f" width="%.1f" height="%.1f" fill="%s"><title>%s</title></rect>' % (
                    bx, by, bw, bh, COLOUR[r.status], html.escape('%s, %s %08X, %s B, %s' % (r.name, r.seg, r.va, num(r.size), r.status))))
        if todo:
            out.append('<path fill="%s" d="%s"/>' % (COLOUR[TODO], ''.join(todo)))
    return '\n'.join(out + ['</svg>']) + '\n'


# ---------------------------------------------------------------- writing them

def read(p):
    return open(p, encoding='utf-8').read() if os.path.exists(p) else ''


def put_block(s, name, body):
    """the text with the block between its markers, or None when it has no markers"""
    start, end = '<!-- %s:start -->' % name, '<!-- %s:end -->' % name
    i, j = s.find(start), s.find(end)
    return None if i < 0 or j < i else s[:i] + start + '\n' + body + '\n' + s[j:]


def agree():
    """without the game: do the README, the pictures and functions.csv say the same?"""
    page = read(README)
    said = re.search(r'\*\*(M1 [\d.]+%, M2 [\d.]+%)\*\* of ([\d,]+) B', page[max(page.find('<!-- %s:start -->' % MARKS[0]), 0):])
    code = num(sum(int(r['bytes']) for r in functions() if r['class'] == 'game'))
    ok = bool(said) and said.group(2) == code and all(said.group(1) in read(os.path.join(PSX, p)) for p in PICTURES)
    print('progress: no game or no grade here; the README, the pictures and functions.csv %s' % ('agree' if ok else 'DO NOT AGREE'))
    return int(not ok)


def main(argv):
    if '--check' in argv and not (os.path.exists(GRADE) and os.path.isdir(os.path.join(ROOT, 'orig', 'psx' + SUFFIX, 'MAGIC'))):
        return agree()
    m = Measured()
    blocks = status_block(m), detail_block(m)
    if m.old:
        print('progress: %d sources are newer than the grade (%s%s); run psx/tools/grade.py' % (
            len(m.old), ', '.join(m.old[:3]), ', ...' if len(m.old) > 3 else ''), file=sys.stderr)
    if '--print' in argv:
        print('\n\n'.join(blocks))
        return 0
    want = {os.path.join(PSX, PICTURES[0]): bars(m), os.path.join(PSX, PICTURES[1]): treemap(m)}
    page, lack = read(README), 0
    for name, body in zip(MARKS, blocks):
        new = put_block(page, name, body)
        if new is None:
            lack += 1
            print('psx/README.md has no %s markers' % name, file=sys.stderr)
        else:
            page = new
    if not lack:
        want[README] = page
    stale = [p for p, s in want.items() if read(p) != s]
    if '--check' in argv:
        if stale:
            print('progress: stale: ' + ', '.join(os.path.relpath(p, ROOT) for p in stale), file=sys.stderr)
        return int(bool(stale or lack))
    for p in stale:
        with open(p, 'w', encoding='utf-8', newline='\n') as f:
            f.write(want[p])
    for name, st in (('M1', CERTIFIED), ('M2', (M2,)), ('behaviour exact', (BEHAVES,)), ('written, not certified', (WRITTEN,)), ('to do', (TODO,))):
        b, n = m.of(*st)
        print('%-20s %6s %9s of %s bytes %6s routines' % (name, pct(b, m.code), num(b), num(m.code), num(n)))
    if m.odd:
        print('%d tagged routines are not of class game and do not count: %s' % (len(m.odd), ', '.join(m.odd[:5])))
    return int(bool(lack))


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
