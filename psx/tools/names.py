#!/usr/bin/env python3
"""Names: collected from the lots, checked, and put in place of the tokens.

    python3 psx/tools/names.py merge          fold psx/config/names.d/*.csv into psx/config/names.csv
    python3 psx/tools/names.py check LOT      what merge would leave out of one lot's names
    python3 psx/tools/names.py apply          put the names in the C under psx/src; safe to repeat
    python3 psx/tools/names.py left [LOT]     the tokens still in the C, by lot; with a lot, each of them

A routine that pc_pairs.csv pairs with a function of the PC version takes the name it has there (config/names.csv),
so that both trees call one thing by one name. Of the pairs only those count whose PC file fits the program: an
effect's own file, or one that several effects share. psx/config/names_own.csv goes before everything: names
settled by hand, where a lot's and the PC's name are both wrong or two things want one name.

Rows are segment,token,name,meaning. A token stands for a thing until it has a name:

    func_800A31A0     a routine, by its address
    D_800F3944        data, by its address
    Unit.unk34        a field nobody could tell, with the record that has it; or a field with a prefix
                      of its own and the offset, un34

An address means something only together with the program that uses it (rom.py). A row counts for the
program the address lies in: a battle lot may name data of the kernel. What lies past a program's end,
its cleared data, belongs to the program loaded highest below it.

merge leaves out, and prints: a second name for one thing (for a routine the lot that holds it wins,
otherwise the name most lots give); one name for two things that some program can see both of; a name
that is a word of C, a name of Sony's library, or only says an address again. A token that has a name
in names.csv keeps it: change it there by hand. A routine that is a copy of a named one (lots.py) and
what the copy refers to get the same names, each in its own program. Exit 1 when something was left out.

apply changes whole identifiers, outside strings, and asks of each what it means in the program the
file belongs to. A field is changed after . or -> and inside its record, where only one record of the
file has it, or where the declarations say which record it is. The programs that share a header share its fields' names. A name a file already uses for something else is left out of that file and printed.
"""
import collections
import csv
import functools
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import codemap  # noqa: E402
import grade  # noqa: E402
import lots  # noqa: E402
import rom  # noqa: E402
import sym  # noqa: E402

NAMES = os.path.join(rom.CONFIG, 'names.csv')
PROPOSED = os.path.join(rom.CONFIG, 'names.d')
OWN = os.path.join(rom.CONFIG, 'names_own.csv')
PAIRS = os.path.join(rom.CONFIG, 'pc_pairs.csv')
PC = os.path.join(rom.ROOT, 'config', 'names.csv')
COLS = ['segment', 'token', 'name', 'meaning']
CODE = re.compile(r'(func|D)_([0-9A-F]{8})$')
FIELD = re.compile(r'(?:(\w+)\.)?((?:unk|[a-z][a-z_]*?)[0-9A-F]{2,4})$')
OF = re.compile(r'(?:\n \*)?\s+of\s+(\w+)')            # "func_80012345 of battle"
SKIP = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/', re.S)
RECORD = re.compile(r'\b(?:struct|union)\b\s*(\w*)\s*\{')
# what says nothing: the tokens, and names a machine draft gives
DRAFT = (r'(?:func|D|sub|loc|L|FUN|DAT|LAB|PTR)_[0-9A-Fa-f]{6,8}|unk(?:nown)?_?[0-9A-Fa-f]*|args?_?\d+|arg_[0-9A-Fa-f]+|param_?\d+|'
         r'local_?[0-9A-Fa-f]*\d[0-9A-Fa-f]*|var_[a-z]?\d+|te?mp_?[a-z]?\d+|[a-z]{1,4}Var\d+|field_?[0-9A-Fa-f]*\d[0-9A-Fa-f]*')
GENERIC = 'func function sub fn loc data dat var d byte half word value flag flags array ptr global table tbl obj unk unknown'.split()
KEYWORDS = set('auto break case char const continue default do double else enum extern float for goto if int long register return short '
               'signed sizeof static struct switch typedef union unsigned void volatile while asm inline NULL '
               's8 u8 s16 u16 s32 u32 s64 u64'.split())


def rows(path):
    if not os.path.exists(path):
        return []
    with open(path, encoding='utf-8-sig', newline='') as f:
        return [{k: (v or '').strip() for k, v in r.items() if k} for r in csv.DictReader(f)]


def blank(text, keep_comments=False):
    """the text with strings (and comments) turned to spaces, every place where it was"""
    return SKIP.sub(lambda m: m.group(0) if keep_comments and m.group(0)[0] == '/' else re.sub(r'[^\n]', ' ', m.group(0)), text)


def placeholders(text):
    """the tokens and draft names in a piece of C, comments and strings left out"""
    return sorted(set(re.findall(r'\b(?:%s)\b' % DRAFT, blank(text))))


# ---------------------------------------------------------------- what an address means

def owner(seg, va):
    """the program an address belongs to when code of seg uses it"""
    s = rom.where(seg, va)
    if s:
        return s
    if not rom.LOW <= va < 0x80200000:
        return seg if va >> 24 == 0x1F else 'main'
    below = [n for n in rom.BY[seg].sees if rom.BY[n].va <= va]
    return max(below, key=lambda n: rom.BY[n].va) if below else seg


def sees(a, b):
    """is there a program that sees both?"""
    return a == b or a in rom.BY[b].sees or b in rom.BY[a].sees


def token(seg, va):
    s = owner(seg, va)
    return ('func_%08X' if codemap.get(s, va) or s == 'main' and 'func_%08X' % va in entries() else 'D_%08X') % va


def key(seg, tok):
    """a row's (segment, token), made one for every way of saying it; None when it is no token"""
    m = CODE.match(tok)
    if m:
        va = int(m.group(2), 16)
        return owner(seg, va), token(seg, va)
    return (seg, tok) if FIELD.match(tok) else None


def library():
    return {('main', 'func_' + r['address'].upper()): r['name'] for r in rows(os.path.join(rom.CONFIG, 'library.csv'))}


@functools.lru_cache(None)
def entries():
    """the library's routines: some are entries in the middle of another"""
    return {tok for _, tok in library()}


class Table:
    """the names in force: library.csv and names.csv"""

    def __init__(self):
        self.names, self.fields = dict(library()), collections.defaultdict(dict)
        for r in rows(NAMES):
            if CODE.match(r['token']):
                self.names[r['segment'], r['token']] = r['name']
            else:
                self.fields[r['segment']][r['token']] = r['name']

    def of(self, seg, va):
        """what code of seg calls an address: its name or its token"""
        t = token(seg, va)
        return self.names.get((owner(seg, va), t), t)


class Here:
    """the same for the release the tools work on (rom.RELEASE), with its own addresses"""

    def __init__(self):
        self.t = sym.table()

    def of(self, seg, va):
        return self.t.name.get((owner(seg, va), va)) or token(seg, va)


# ---------------------------------------------------------------- merge

def why_not(tok, name):
    if not re.fullmatch(r'[A-Za-z_]\w*', name):
        return 'no identifier'
    if name in KEYWORDS:
        return 'a word of C'
    m = CODE.match(tok)
    if m and m.group(2)[3:].lower() in name.lower() or re.fullmatch(DRAFT, name):
        return 'only says where it lies'
    m = re.match(r'(.*?)_*(?:0x)?([0-9A-Fa-f]*\d[0-9A-Fa-f]*)$', name)
    if m and m.group(1).lower().strip('_') in GENERIC:
        return 'only says where it lies'
    return None


def home(k):
    """the lot that holds a routine"""
    m = CODE.match(k[1])
    va = m and int(m.group(2), 16)
    return next((n for n, l in lots.lots().items() for s, a, b in l if m and s == k[0] and a <= va < b), None)


def of_pc():
    """{key: the name the paired function has in the PC version}"""
    said, pairs = {r['token']: r['name'] for r in rows(PC)}, rows(PAIRS)
    files, users = collections.defaultdict(collections.Counter), collections.defaultdict(set)
    for r in pairs:
        files[r['segment']][r['file']] += 1
        users[r['file']].add(r['segment'])
    out = {}
    for r in pairs:
        n = files[r['segment']]
        fits = r['file'] == n.most_common(1)[0][0] or len(users[r['file']]) >= 8 or n[r['file']] >= 3
        name, tok = said.get(r['pc']), 'func_' + r['address']
        if fits and name and not why_not(tok, name):
            out[r['segment'], tok] = name
    return out


def spread(named):
    """names for the copies of named routines and for what they refer to -> {key: (name, meaning)}"""
    import clone
    out = {}
    for (seg, va), f in lots.first_of_shape().items():
        if (f.seg, f.va) == (seg, va):
            continue
        m = clone.moves(f, codemap.get(seg, va))
        for a, b in sorted((m or {}).items()):
            x, y = (owner(f.seg, a), token(f.seg, a)), (owner(seg, b), token(seg, b))
            if x != y and x in named and y not in named and y not in out:
                out[y] = named[x][0], 'as %s of %s' % (x[1], x[0])
    return out


def merge():
    have, refused, said = {}, [], collections.defaultdict(list)
    for r in rows(NAMES):
        have[r['segment'], r['token']] = r['name'], r.get('meaning', '')
    lib = library()
    for p in sorted(glob.glob(os.path.join(PROPOSED, '*.csv'))):
        lot, table = os.path.splitext(os.path.basename(p))[0], rows(p)
        if table and not set(COLS) <= set(table[0]):
            refused.append('%s: its columns are not %s' % (lot, ','.join(COLS)))
            continue
        for r in table:
            seg, tok, name = r['segment'], r['token'], r['name']
            k = key(seg, tok) if seg in rom.BY else None
            if not name or name == tok:
                continue
            why = 'no such token or segment' if k is None else 'library.csv has a name for it' if k in lib else why_not(tok, name)
            if why:
                refused.append('%s: %s for %s %s: %s' % (lot, name, seg, tok, why))
            else:
                said[k].append((lot, name, r['meaning']))
    pick, pc, second = {}, of_pc(), {}
    for r in rows(OWN):
        pick[key(r['segment'], r['token'])] = r['name'], r['meaning']
    meant = lambda k: next((m for _, _, m in said.get(k, ()) if m), '')
    own = set(pick)
    for k, (_, m) in list(pick.items()):
        pick[k] = pick[k][0], m or meant(k)
    for k, n in pc.items():
        if k not in own and k not in lib and k not in have:
            pick[k] = n, meant(k)
    for k, ps in sorted(said.items()):
        if k in own:
            continue
        kinds = sorted({n for _, n, _ in ps})
        if k in have:
            if kinds != [have[k][0]]:
                refused.append('%s %s is %s already; also proposed: %s' % (*k, have[k][0], ', '.join(x for x in kinds if x != have[k][0])))
            continue
        h = home(k)
        top = collections.Counter(dict((l, n) for l, n, _ in ([x for x in ps if x[0] == h] or ps)).values()).most_common()
        if len(top) > 1 and top[0][1] == top[1][1]:
            refused.append('%s %s: two names: %s' % (*k, ', '.join('%s (%s)' % (n, ' '.join(sorted({l for l, m, _ in ps if m == n}))) for n in kinds)))
            continue
        n = top[0][0]
        if k in pick:                                # the PC's name, unless something near has it already
            second[k] = n, meant(k)
            continue
        if len(kinds) > 1:
            refused.append('%s %s is %s; also proposed: %s' % (*k, n, ', '.join('%s (%s)' % (x, ' '.join(sorted({l for l, m, _ in ps if m == x}))) for x in kinds if x != n)))
        pick[k] = n, next(m for _, x, m in sorted(ps, key=lambda x: not x[2]) if x == n)

    taken = collections.defaultdict(set)
    for (s, t), n in list(lib.items()) + [(k, n) for k, (n, _) in have.items()]:
        taken[n].add((s, t))
    field = lambda t: not CODE.match(t)

    def rivals(k, n):
        """other things of that name that some program sees beside k; a field only clashes inside its record"""
        return sorted(o for o in taken[n] if o != k and sees(o[0], k[0]) and o[1][-8:] != k[1][-8:] and (
            field(o[1]) == field(k[1])) and (not field(k[1]) or o[0] == k[0] and o[1].split('.')[0] == k[1].split('.')[0]))
    out, new = dict(have), 0
    for k, (n, _) in pick.items():
        taken[n].add(k)
    for k, (n, why) in list(pick.items()):
        if k in pc and k not in own and rivals(k, n):
            taken[n].discard(k)
            if k in second:
                pick[k] = second[k]
                taken[second[k][0]].add(k)
            else:
                del pick[k]
    for k, (n, why) in pick.items():
        r = rivals(k, n)
        if r:
            refused.append('%s for %s %s: also the name of %s' % (n, *k, ', '.join('%s %s' % x for x in r)))
        else:
            out[k], new = (n, why), new + 1
    copies = 0
    for k, (n, why) in sorted(spread({**{k: (n, '') for k, n in lib.items()}, **out}).items()):
        if k not in lib and not rivals(k, n):        # two copies in one program: the second needs a name of its own
            taken[n].add(k)
            out[k], copies = (n, why), copies + 1
    if new or copies:
        os.makedirs(rom.CONFIG, exist_ok=True)
        with open(NAMES + '.new', 'w', encoding='utf-8', newline='') as f:
            w = csv.writer(f, lineterminator='\n')
            w.writerow(COLS)
            order = [s.name for s in rom.SEGS]
            w.writerows([s, t, n, why] for (s, t), (n, why) in sorted(out.items(), key=lambda x: (order.index(x[0][0]), field(x[0][1]), x[0][1][-8:], x[0][1])))
        os.replace(NAMES + '.new', NAMES)
    for x in refused:
        print('left out:', x)
    print('%d names added, %d more for copies, %d in all, %d left out' % (new, copies, len(out), len(refused)))
    return int(bool(refused))


def check(lot):
    """what merge would leave out of one lot's names; nothing is written"""
    import contextlib
    import io
    global NAMES
    was, NAMES = NAMES, os.path.join(rom.BUILD, 'names_check_%d.csv' % os.getpid())
    said = io.StringIO()
    with contextlib.redirect_stdout(said):
        merge()
    if os.path.exists(NAMES):
        os.remove(NAMES)
    NAMES = was
    mine = {r['name'] for r in rows(os.path.join(PROPOSED, lot + '.csv'))}
    bad = [x for x in said.getvalue().split('\n') if x.startswith('left out:') and (lot in x or mine & set(re.findall(r'\w+', x)))]
    print('\n'.join(bad) if bad else '%d names, nothing left out' % len(mine))
    return int(bool(bad))


# ---------------------------------------------------------------- apply

def tree():
    """-> {file under psx/src: the programs it is for}. A header is for the files that include it."""
    out, inc = {}, collections.defaultdict(set)
    for d, _, fs in os.walk(rom.SRC):
        for n in sorted(fs):
            p = os.path.join(d, n)
            if n.endswith('.c'):
                out[p] = {s for s, _, _ in grade.tags(p) if s in rom.BY}
            if n.endswith(('.c', '.h')):
                for h in re.findall(r'^\s*#\s*include\s+"([^"]+)"', open(p, encoding='utf-8').read(), re.M):
                    q = os.path.normpath(os.path.join(d, h))
                    if q.startswith(rom.SRC + os.sep) and os.path.exists(q):
                        inc[q].add(p)
    for h in inc:
        seen, todo = set(), [h]
        while todo:
            for p in inc.get(todo.pop(), ()):
                if p not in seen:
                    seen.add(p)
                    todo.append(p)
        out[h] = {s for p in seen if p.endswith('.c') for s in out[p]}
    return out


def included(p, full):
    """the headers of the tree that a file includes, by whatever way"""
    out, todo = set(), [p]
    while todo:
        q = todo.pop()
        for h in re.findall(r'^\s*#\s*include\s+"([^"]+)"', full[q], re.M):
            x = os.path.normpath(os.path.join(os.path.dirname(q), h))
            if x in full and x not in out:
                out.add(x)
                todo.append(x)
    return out - {p}


def records(code):
    """-> [(name, start, end, {words})] of the records declared in a file"""
    out = []
    for m in RECORD.finditer(code):
        z, depth = m.end(), 1
        while z < len(code) and depth:
            depth += (code[z] == '{') - (code[z] == '}')
            z += 1
        n = re.match(r'\s*(\w+)', code[z:])
        out.append((m.group(1) or (n.group(1) if n else ''), m.end(), z, set(re.findall(r'\w+', code[m.end():z]))))
    return out


def declared(name, places):
    """the type a name is declared with, in the first of the places that has it"""
    words = r'(?:(?:extern|static|register|const|volatile|struct|__inline__)\s+)*([A-Za-z_]\w*)\s*[\s*]'
    end = r'%s\s*(?:\([\w\s*,]*\)\s*)?(?:\[[^\]]*\]\s*)*' % re.escape(name)
    d = re.compile(r'(?:^|[;{}])\s*' + words + r'[\s*]*(?:\w+\s*(?:\[[^\]]*\]\s*)*(?:=[^,;]*)?,[\s*]*)*' + end + r'[;,={]|[(,]\s*' + words + r'\s*\**\s*' + end + '[,)]', re.M)
    for x in places:
        l = [m.group(1) or m.group(2) for m in d.finditer(x)]
        l = [w for w in l if w not in ('return', 'else', 'case', 'goto', 'sizeof')]
        if l:
            return l[-1]
    return None


def record_of(code, at, text, held, depth=0):
    """the record of the thing in front of the . or -> before `at`, from the declarations; None when it does not say"""
    z = len(code[:at].rstrip())
    z -= 2 if code[z - 2:z] == '->' else 1
    a = z
    while True:                                      # back over one [..], (..) or word
        a = len(code[:a].rstrip())
        if a and code[a - 1] in ')]':
            n = 0
            while a:
                a -= 1
                n += (code[a] in ')]') - (code[a] in '([')
                if not n:
                    break
            if code[a] == '(' and not re.search(r'\w\s*$', code[:a]):
                break
            continue
        m = re.search(r'\w+$', code[:a])
        if not m:
            return None
        a = m.start()
        break
    word = re.match(r'\w+', code[a:z])
    front = code[:a].rstrip()
    if word and front.endswith(('.', '->')):          # a field of something else
        r = record_of(code, a, text, held, depth)
        return next((declared(word.group(0), [blank_of[s:e]]) for blank_of in text for n, s, e, _ in records(blank_of) if n == r and declared(word.group(0), [blank_of[s:e]])), None)
    if not word:                                     # (..): a cast says it, otherwise what stands inside
        x = code[a + 1:z].strip()
        x = x[:x.rindex(')')].strip() if ')' in x else x
        m = re.match(r'[&*(\s]*\(\s*(?:struct\s+)?(\w+)\s*\*+\s*\)', '(' + x if not x.startswith('(') else x)
        if m:
            return m.group(1)
        m = re.match(r'[&*\s]*(\w+)', x)
        return declared(m.group(1), [code[:a]] + text) if m else None
    w = word.group(0)
    if depth < 4:
        for x in text:                               # a macro stands for its text
            m = re.search(r'^[ \t]*#[ \t]*define[ \t]+%s(?:\([^)]*\))?[ \t]+(.+)$' % w, x, re.M)
            if m:
                y = m.group(1) + '->'
                return record_of(y, len(y), text, held, depth + 1)
    start = [m.start() for m in re.finditer(r'^\{', code[:a], re.M)]
    top = code.rfind('\n\n', 0, start[-1]) if start else 0
    return declared(w, [code[max(top, 0):a]] + text)


def other_use(code, name):
    """does a file use the name for something that is not the global?"""
    if re.search(r'^[A-Za-z_][\w \t*]*\b%s\b\s*[\[(;,=]' % name, code, re.M):
        return bool(re.search(r'^[ \t]+(?:(?:struct|unsigned|signed|const|volatile|register)\s+)*(?!return\b|else\b|goto\b|case\b)[A-Za-z_]\w*[ \t*]+%s\s*[\[;,=)]' % name, code, re.M))
    return bool(re.search(r'(?<![.>\w])%s\b' % name, code))


def apply():
    t, files, total, left_out = Table(), 0, 0, []
    known = {va for (_, tok) in t.names for va in [tok[-8:]]}
    todo = tree()
    full = {p: open(p, encoding='utf-8').read() for p in todo}
    table = {}

    def decided(q):
        """the names of the fields of a file's records: {(record, field): name}. The programs that share a header share them; most votes win"""
        if q not in table:
            votes = collections.defaultdict(collections.Counter)
            for g in todo[q]:
                for tok, n in t.fields.get(g, {}).items():
                    rec, f = FIELD.match(tok).groups()
                    for r in records(blank(full[q])):
                        if f in r[3] and rec in (None, r[0]):
                            votes[r[0], f][n] += 1
            for k, c in sorted(votes.items()):
                if len(c) > 1:
                    left_out.append('%s: %s.%s is %s; also proposed: %s' % (os.path.relpath(q, rom.ROOT), *k, c.most_common(1)[0][0], ', '.join(sorted(set(c) - {c.most_common(1)[0][0]}))))
            table[q] = {k: c.most_common(1)[0][0] for k, c in votes.items()}
        return table[q]

    for p, segs in sorted(todo.items()):
        s, rel = full[p], os.path.relpath(p, rom.ROOT)
        if not segs:
            continue
        code, to, fields = blank(s), {}, {}
        for tok in set(re.findall(r'\b(?:func|D)_[0-9A-F]{8}\b', s)):
            if tok[-8:] not in known:
                continue
            va = int(tok[-8:], 16)
            means = {t.of(g, va) for g in segs}
            if len(means) > 1:
                left_out.append('%s: %s means %s in the programs that share the file' % (rel, tok, ' and '.join(sorted(means))))
                continue
            n = means.pop()
            if n == tok or CODE.match(n):
                continue
            if other_use(code, n):
                left_out.append('%s: %s for %s: the file uses the name for something else' % (rel, n, tok))
            else:
                to[tok] = n
        recs = records(code)
        held = [(p, r) for r in recs] + [(q, r) for q in sorted(included(p, full)) for r in records(blank(full[q]))]
        reach = [r for _, r in held]
        for f in {w for r in reach for w in r[3] if FIELD.match(w)}:
            if not re.search(r'\b%s\b' % f, code):
                continue
            by = {}
            for q, r in held:
                if f in r[3]:
                    n = decided(q).get((r[0], f))
                    if n and n in r[3]:
                        left_out.append('%s: %s for %s.%s: the record has that field' % (rel, n, r[0], f))
                        n = None
                    by[r[0]] = n
            if set(by.values()) != {None}:
                fields[f] = by
        text = [code] + [blank(full[q]) for q in sorted(included(p, full))]
        strings = [m.span() for m in SKIP.finditer(s) if m.group(0)[0] != '/']
        hits = 0

        def one(m):
            nonlocal hits
            w, at = m.group(0), m.start()
            n = to.get(w)
            other = OF.match(s, m.end()) if CODE.match(w) and w[-8:] in known else None
            if other and other.group(1) in rom.BY:                   # a comment on another program's routine
                n = t.of(other.group(1), int(w[-8:], 16))
                n = None if n == w else n
            if n is None and w in fields and code[at] != ' ':
                by, inside = fields[w], next((r for r, a, b, _ in recs if a <= at < b), None)
                if inside is not None:
                    n = by.get(inside)
                elif code[max(0, at - 80):at].rstrip().endswith(('.', '->')):
                    n = next(iter(by.values()))
                    if len(set(by.values())) > 1:
                        r = record_of(code, at, text, held)
                        n = by.get(r)
                        if r not in by:
                            left_out.append('%s: %s: %s have the field, and the use at line %d does not say which' % (
                                rel, w, ', '.join(sorted(by)), code.count('\n', 0, at) + 1))
            if n is None or any(a <= at < b for a, b in strings):
                return w
            hits += 1
            return n
        new = re.sub(r'\b[A-Za-z_]\w*\b', one, s) if to or fields else s
        if hits:
            with open(p + '.new', 'w', encoding='utf-8') as f:
                f.write(new)
            os.replace(p + '.new', p)
            files, total = files + 1, total + hits
    p = os.path.join(rom.CONFIG, 'copies.csv')       # what the copying tool changes stands in the same words
    if os.path.exists(p):
        table = rows(p)
        import clone                                 # it reads names too
        first = lots.first_of_shape()
        for r in table:
            seg, va = r['segment'], int(r['address'], 16)
            f = first.get((seg, va))
            here = set((f and clone.moves(f, codemap.get(seg, va)) or {}).values())

            def named(m, c, s):
                other, a = OF.match(s, m.end()), int(m.group(1), 16)
                # what the copy took over untouched is still the source's
                of = other.group(1) if other and other.group(1) in rom.BY else f.seg if c == 'text' and f and a not in here else seg
                return t.of(of, a)
            for c in ('text', 'here'):
                r[c] = re.sub(r'\b(?:func|D)_([0-9A-F]{8})\b', lambda m, c=c, s=r[c]: named(m, c, s), r[c])
        with open(p + '.new', 'w', encoding='utf-8', newline='') as f:
            w = csv.DictWriter(f, ['segment', 'address', 'text', 'here'], lineterminator='\n')
            w.writeheader()
            w.writerows(table)
        os.replace(p + '.new', p)
    for x in left_out:
        print('left out:', x)
    print('%d tokens named in %d files; grade them again' % (total, files))
    return int(bool(left_out))


# ---------------------------------------------------------------- left

def left(which=None):
    of = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
    table = [(s, a, b, n) for n, l in lots.lots().items() for s, a, b in l]
    if which and which not in {x[3] for x in table}:
        raise SystemExit('names: no such lot: ' + which)
    for p in tree():
        if not p.endswith('.c'):
            continue
        tg = grade.tags(p)
        lot = next((n for s, a, b, n in table if tg and s == tg[0][0] and a <= tg[0][1] < b), 'no lot')
        code = blank(open(p, encoding='utf-8').read())
        for w in re.findall(r'\b(?:func_[0-9A-F]{8}|D_[0-9A-F]{8}|unk_?[0-9A-F]+)\b', code):
            m = CODE.match(w)
            k = (owner(tg[0][0], int(m.group(2), 16)), w) if m and tg else (os.path.basename(p), w)
            of[lot]['routines' if w[0] == 'f' else 'data' if w[0] == 'D' else 'fields'][k] += 1
            of['all']['routines' if w[0] == 'f' else 'data' if w[0] == 'D' else 'fields'][k] += 1
    if which:
        for kind in ('routines', 'data', 'fields'):
            for (s, w), n in sorted(of[which][kind].items(), key=lambda x: (-x[1], x[0])):
                print('%5d  %-10s %s' % (n, s, w))
    for lot in [which] if which else [x for x in lots.lots() if x in of] + [x for x in ('no lot', 'all') if x in of]:
        print('%-16s %5d routines %5d data %5d fields' % (lot, *(len(of[lot][k]) for k in ('routines', 'data', 'fields'))))
    return 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['merge']:
        sys.exit(merge())
    if a == ['apply']:
        sys.exit(apply())
    if a[:1] == ['check'] and len(a) == 2:
        sys.exit(check(a[1]))
    if a[:1] == ['left'] and len(a) < 3:
        sys.exit(left(*a[1:]))
    raise SystemExit(__doc__)
