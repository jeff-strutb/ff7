#!/usr/bin/env python3
"""Names: collected from the writers, checked, and put in place of the tokens.

    python3 tools/names.py merge     fold config/names.d/*.csv into config/names.csv
    python3 tools/names.py apply     put the names in src and include; safe to repeat
    python3 tools/names.py left      the tokens still in src and include, most used first

A token stands for a thing until it has a name:

    func_0041FB14     a function, by its address (FUN_0041fb14 in older files is the same token)
    D_00BE3A68        a global, by its address (DAT_00be3a68 and g_be3a68 are the same token)
    bu34              a field of a shared record: the record's prefix and the field's offset,
                      declared with the offset beside it: /* 0x34 */ u8 bu34;
    BattleUnit.f34    a field without a prefix of its own, with the record that has it
    Eff20a            a struct, union, class, enum or typedef declared in src or include

A local or a parameter is never a token, and apply never touches one: VC5 /Od gives a local its
place in the frame by its name (tools/c1hash.py), so another name is other code. Fields are changed
only after . or -> and inside a record's declaration, functions and globals only by their address.

Proposals are rows of token,name,meaning, and lot if known: the CSV of the lot that holds the
function (its file name without .csv). Where they disagree, the proposal from the function's own
lot wins; otherwise the name most files propose. What that does not settle is printed and left
out, and so is a name that is taken, that is a word of C++, or that only says an address or an
offset again. A token that has a name in names.csv keeps it: change it there by hand.
Exit 1 when something was left out.
"""
import bisect
import collections
import csv
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import grade  # noqa: E402

NAMES = os.path.join(grade.CONFIG, 'names.csv')
PROPOSED = os.path.join(grade.CONFIG, 'names.d')
WORD = re.compile(r'[A-Za-z_]\w*')
FIELD = re.compile(r'/\*\s*\+?0x([0-9A-Fa-f]+)\s*\*/[^;/\n]*?\b([a-z][a-z_]*?)([0-9A-Fa-f]{2,4})\b\s*(?:\[[^;]*)?;')
CODE_TOKEN = r'(?:func|FUN|D|DAT)_[0-9A-Fa-f]{8}|g_(?=[a-f]*\d)[0-9a-f]{6}'
GENERIC = ('field unk unknown func function sub fn loc data dat var d f offset byte half word val value flag flags arr array ptr '
           'struct member global g gbl s u bss table tbl item obj object actor unit param arg pad at rec record').split()
NOTHING = 'field unk unknown func function sub fn loc dat d f offset'.split()         # say nothing before any number
KEYWORDS = set('''asm auto bad_cast bad_typeid bool break case catch char class const const_cast continue default delete do double
    dynamic_cast else enum except explicit extern false finally float for friend goto if inline int long mutable namespace new
    operator private protected public register reinterpret_cast return short signed sizeof static static_cast struct switch
    template this throw true try type_info typedef typeid typename union unsigned using virtual void volatile wchar_t while
    __asm __cdecl __declspec __fastcall __int64 __stdcall s8 u8 s16 u16 s32 u32 s64 u64 f32 f64 NULL TRUE FALSE'''.split())


def sources():
    return grade.sources() + grade.headers()


def rel(p):
    return os.path.relpath(p, grade.ROOT)


def canonical(t):
    """func_0041FB14 and D_00BE3A68 for every way of writing them"""
    va = grade.token_address(t)
    return t if va is None else ('func_%08X' if t[0] in 'fF' else 'D_%08X') % va


_prefixes = None


def prefixes():
    """what the headers and files put before a field's offset"""
    global _prefixes
    if _prefixes is None:
        _prefixes = set()
        for p in sources():
            for at, pre, digits in FIELD.findall(grade.read(p)):
                if int(at, 16) == int(digits, 16):
                    _prefixes.add(pre)
        _prefixes -= {'pad', 'f', 'g_', 'func_', 'd_'}
    return _prefixes


_field_rx = None


def field_rx():
    global _field_rx
    if _field_rx is None:
        _field_rx = r'(?:%s)[0-9A-F]{2,4}' % '|'.join(sorted(prefixes())) if prefixes() else r'(?!)'
    return _field_rx


# What a name must not look like to count as one: the tokens, and the names a machine draft
# gives to what nobody has looked at.
DRAFT = (r'(?:sub|LAB|PTR|loc|thunk_FUN)_[0-9A-Fa-f]{6,8}|g_[a-z]*?(?=[a-f]*\d)[0-9a-f]{6}|unk(?:nown)?_?[0-9A-Fa-f]*|f(?=[A-Fa-f]*\d)[0-9A-Fa-f]{1,4}|'
         r'_(?=[a-f]*\d)[0-9a-f]{2,4}|field_?[0-9A-Fa-f]*\d[0-9A-Fa-f]*|fm\d+|args?_?\d+|arg_[0-9A-Fa-f]+|param_?\d+|local_?[0-9A-Fa-f]*\d[0-9A-Fa-f]*|'
         r'var_?[0-9A-Fa-f]*\d[0-9A-Fa-f]*|[a-z]{1,4}Var\d+|te?mp_?\d+|auStack_\w+|in_\w+_offset')


def placeholders(text):
    """the placeholders in a piece of C++, comments and strings left out"""
    return sorted(set(re.findall(r'\b(?:%s|%s|%s)\b' % (CODE_TOKEN, field_rx(), DRAFT), grade.blank(text))))


def digits(token):
    va = grade.token_address(token)
    if va is not None:
        return '%08X' % va
    m = re.search(r'[0-9A-Fa-f]+$', token)
    return m.group(0) if m else ''


def restates(token, name):
    """does the name only say where the thing lies?"""
    d = digits(token).lstrip('0').upper() or '0'
    if len(d) >= 5 and d[-5:].lower() in name.lower():
        return True
    if re.fullmatch('%s|%s|%s' % (CODE_TOKEN, field_rx(), DRAFT), name):
        return True
    m = re.match(r'(.*?)(?:_+(?:0x)?(?=[A-Fa-f]*\d)([0-9A-Fa-f]+)|(\d[0-9A-Fa-f]*))$', name)
    if not m:
        return False
    tail = m.group(2) or m.group(3)
    rest, n = m.group(1).lower().strip('_'), tail.lstrip('0').upper() or '0'
    if rest in GENERIC or rest in prefixes() or not rest:
        return n == d or len(tail) > 1 or rest in NOTHING
    return len(d) > 1 and n == d and '_' + tail in name


def rows(path):
    if not os.path.exists(path):
        return []
    with open(path, encoding='utf-8-sig', newline='') as f:
        return [{k: (v or '').strip() for k, v in r.items() if k} for r in csv.DictReader(f)]


class Tree:
    """What the names have to fit in: the words, records, types and macros of the source."""

    def __init__(self):
        self.text = {p: grade.read(p) for p in sources()}
        self.code = {p: grade.blank(s) for p, s in self.text.items()}
        self.words = {p: set(WORD.findall(s)) for p, s in self.code.items()}
        self.macros = {m for s in self.code.values() for m in re.findall(r'^\s*#\s*define\s+(\w+)', s, re.M)}
        self.records, self.spans, self.types = collections.defaultdict(list), {}, set()
        for p, s in self.code.items():
            self.spans[p] = []
            for m in re.finditer(r'\b(struct|union|class|enum)\b\s*(\w*)[^;{}()]*\{', s):
                z = grade.closing(s, m.end() - 1)
                if z is None:
                    continue
                name = m.group(2) or (re.match(r'\}\s*(\w*)', s[z:]) or m).group(1)
                self.types.add(name)
                if m.group(1) != 'enum':
                    self.spans[p].append((m.end(), z))
                    self.records[name].append(set(WORD.findall(s[m.end():z])))
            self.types |= {t for t in re.findall(r'\b(?:struct|union|class|enum)\s+(\w+)\s*[;{:]', s)}
            self.types |= {t for t in re.findall(r'\btypedef\b[^;{}]*?(\w+)\s*(?:\[[^;]*\])?;', s)}
            self.types |= {t for t in re.findall(r'\btypedef\b[^;{}]*?\(\s*\*\s*(\w+)\s*\)', s)}
        self.types -= {''}
        self.types -= KEYWORDS

    def holders(self, field):
        return [n for n, bodies in self.records.items() for b in bodies if field in b]

    def kind(self, token):
        """'' for a function or a global, its prefix or record for a field, 'type' for a type; None for no token"""
        if grade.token_address(token) is not None:
            return ''
        m = re.fullmatch(r'(\w+)\.(\w+)', token)
        if m:
            return m.group(1) + '.' if m.group(1) in self.records else None
        if re.fullmatch(field_rx(), token):
            return re.match(r'[a-z_]+?(?=[0-9A-F]{2,4}$)', token).group(0)
        return 'type' if token in self.types else None


def tagged():
    """the functions whose tag gives a real name already: {token: name}"""
    out = {}
    for p in grade.sources():
        for _, va, name in grade.TAG.findall(grade.read(p)):
            if grade.token_address(name) is None:
                out['func_%08X' % int(va, 16)] = name
    return out


def library():
    """{token: name} for what config/library.csv names in a way the source can write"""
    out = {}
    for r in rows(os.path.join(grade.CONFIG, 'library.csv')):
        if re.fullmatch(r'[A-Za-z_]\w*', r.get('name', '')) and grade.token_address(r['name']) is None:
            out['func_%08X' % grade.number(r['va'])] = r['name']
    return out


def merge():
    have = rows(NAMES)
    named = {canonical(r['token']): r['name'] for r in have}
    lib, tags, tree = library(), tagged(), Tree()
    said, own, refused = collections.defaultdict(list), collections.defaultdict(set), []
    for p in sorted(glob.glob(os.path.join(PROPOSED, '*.csv'))):
        lot = os.path.splitext(os.path.basename(p))[0]
        for r in rows(p):
            t, n = canonical(r.get('token', '')), r.get('name', '')
            if not t or not n or t == n:
                continue
            if r.get('lot'):
                own[t].add(os.path.splitext(r['lot'])[0])
            why = None
            if tree.kind(t) is None:
                why = 'no token'
            elif t in lib:
                why = 'config/library.csv has a name for it'
            elif tags.get(t, n) != n:
                why = 'its tag calls it ' + tags[t]
            elif not re.fullmatch(r'[A-Za-z_]\w*', n):
                why = 'no identifier'
            elif n in KEYWORDS:
                why = 'a word of C++'
            elif restates(t, n):
                why = 'only says where it lies'
            if why:
                refused.append('%s: %s for %s: %s' % (lot, n, t, why))
            else:
                said[t].append((lot, n, r.get('meaning', '')))

    pick = {}
    for t, ps in sorted(said.items()):
        kinds = {n for _, n, _ in ps}
        if t in named:
            if kinds != {named[t]}:
                refused.append('%s is %s already; also proposed: %s' % (t, named[t], ', '.join(sorted(kinds - {named[t]}))))
            continue
        home = [x for x in ps if x[0] in own[t]]
        top = collections.Counter(dict((l, n) for l, n, _ in (home or ps)).values()).most_common()
        if len(top) > 1 and top[0][1] == top[1][1]:
            refused.append('%s: no majority: %s' % (t, ', '.join('%s (%s)' % (n, ' '.join(sorted({l for l, m, _ in ps if m == n})))
                                                                 for n in sorted(kinds))))
            continue
        n = top[0][0]
        if len(kinds) > 1:
            print('chosen: %s for %s; also proposed: %s' % (n, t, ', '.join(sorted(kinds - {n}))))
        pick[t] = (n, next(m for _, x, m in sorted(ps, key=lambda x: (x[0] not in own[t], not x[2])) if x == n))

    # one name, one thing: among functions, data and types, and inside one record
    space = lambda t: '' if tree.kind(t) in ('', 'type') else tree.kind(t)
    taken = collections.defaultdict(set)
    for t, n in list(named.items()) + list(tags.items()) + list(lib.items()) + [(t, n) for t, (n, _) in pick.items()]:
        taken[n].add(t)
    out = []
    for t, (n, why) in sorted(pick.items()):
        g = space(t)
        rivals = [x for x in taken[n] if x != t and (space(x) == g or not space(x))]
        field = t.split('.')[-1]
        spelt = [w for w in tree.words.values() if n in w and any(canonical(x) == t for x in w)] if not g else []
        clash = None
        if rivals:
            clash = 'also the name of ' + ', '.join(sorted(rivals))
        elif n in tree.macros or n in tree.types:
            clash = 'a macro or type has the name'
        elif '.' in t and len(tree.holders(field)) != 1:
            clash = 'the field is in %d records, and a use does not say which: give it a prefix' % len(tree.holders(field))
        elif g and any(field in b and n in b for bodies in tree.records.values() for b in bodies):
            clash = 'its record has a field of that name'
        elif spelt and t not in tags:
            clash = 'used for something else in ' + ', '.join(rel(p) for p, w in tree.words.items() if any(w is x for x in spelt))
        if clash:
            refused.append('%s for %s: %s' % (n, t, clash))
        else:
            out.append(dict(token=t, name=n, meaning=why))
    order = lambda r: (tree.kind(r['token']) or '', r['token'])
    allrows = sorted([dict(token=r['token'], name=r['name'], meaning=r.get('meaning', '')) for r in have] + out, key=order)
    if out:
        grade.write_csv(NAMES, ['token', 'name', 'meaning'], allrows)
    for x in refused:
        print('left out:', x)
    print('%d names added, %d in all, %d proposals left out' % (len(out), len(allrows), len(refused)))
    return int(bool(refused))


TYPEWORD = r'(?:(?:const|static|register|unsigned|signed|struct|union|volatile)\s+)*[A-Za-z_]\w*'
DECL = re.compile(r'(?:^|[;{}]|\bfor\s*\()\s*(%s)([\s*&]+)([A-Za-z_]\w*)\s*(?=[,;=\[(])' % TYPEWORD)
NOT_TYPES = {'return', 'else', 'case', 'goto', 'delete', 'new', 'sizeof', 'throw', 'extern', 'typedef', 'do', 'default'}


def local_names(code, f):
    """the parameters and locals of a tagged function: names no rename may collide with"""
    if f.open is None or f.close is None:
        return set()
    out = set()
    a = code.index('(', f.at)
    for part in code[a + 1:f.open].split(','):
        m = re.findall(r'[A-Za-z_]\w*', part.split('[')[0])
        if len(m) > 1:
            out.add(m[-1])
    body = code[f.open:f.close + 1]
    pos = 0
    while True:
        m = DECL.search(body, pos)
        if not m:
            return out
        pos = m.end(3) if m.end(3) > pos else pos + 1
        if m.group(1).split()[0] in NOT_TYPES:
            continue
        out.add(m.group(3))
        depth, piece = 0, []
        for c in body[m.end(3):]:                       # int a = f(x, y), *b, c[4];
            if c == ';' or depth < 0:
                break
            depth += (c in '([{') - (c in ')]}')
            piece.append('\0' if c == ',' and not depth else c)
        for more in ''.join(piece).split('\0')[1:]:
            n = re.match(r'[\s*&]*([A-Za-z_]\w*)', more)
            if n:
                out.add(n.group(1))


def apply():
    tree = Tree()
    to = {}
    for more in (library(), tagged(), {canonical(r['token']): r['name'] for r in rows(NAMES)}):
        to.update(more)
    things = {t: n for t, n in to.items() if grade.token_address(t) is not None}
    fields, types, bad = {}, {}, []
    for t, n in to.items():
        k = tree.kind(t)
        if t in things or k is None:                    # a type or a field named before is gone from the source
            continue
        if k == 'type':
            types[t] = n
        elif '.' in t and len(tree.holders(t.split('.')[1])) != 1:
            if tree.holders(t.split('.')[1]):
                bad.append('%s: the field is in several records, and a use does not say which' % t)
        else:
            fields[t.split('.')[-1]] = n
    # a local or a parameter with the new name would hide the thing
    for p in grade.sources():
        code = grade.blank(tree.text[p], True)
        for f in grade.functions(tree.text[p], code):
            if f.open is None or f.close is None:
                continue
            body = code[f.at:f.close]
            used = {things.get(canonical(w)) or types.get(w) for w in set(WORD.findall(body))} - {None}
            mine = local_names(code, f)
            for n in sorted(used & mine):
                bad.append('%s: %s has a local or parameter %s, which would hide the name' % (rel(p), f.name, n))
            for w in sorted(w for w in mine if grade.token_address(w) is not None or w in types):
                bad.append('%s: %s has a local or parameter called %s, which is a token' % (rel(p), f.name, w))
    if bad:
        print('\n'.join('nothing done: ' + b for b in bad))
        return 1
    files = total = 0
    for p, s in tree.text.items():
        spans, code, hits = tree.spans[p], tree.code[p], 0
        strings = {m.start(): m.end() for m in grade.SKIP.finditer(s) if m.group(0)[0] != '/'}
        starts = sorted(strings)

        def new(m):
            nonlocal hits
            w, at = m.group(0), m.start()
            i = bisect.bisect_right(starts, at) - 1
            if i >= 0 and at < strings[starts[i]]:
                return w                                # inside a string: it is data
            n = things.get(canonical(w))
            if n is None and code[at] != ' ':           # below, comments are left as they are
                before = code[max(0, at - 200):at].rstrip()[-2:] if w in fields else ''
                if w in fields and (before[-1:] == '.' or before == '->' or any(a <= at < z for a, z in spans)):
                    n = fields[w]
                elif w in types and not (before[-1:] == '.' or before == '->'):
                    n = types[w]
            hits += n is not None and n != w
            return n or w
        t = WORD.sub(new, s)
        if t != s:
            with open(p + '.new', 'w', encoding='latin-1', newline='') as f:
                f.write(t)
            os.replace(p + '.new', p)
            files += 1
            total += hits
    print('%d tokens named in %d files' % (total, files))
    return 0


def left():
    c, where = collections.Counter(), collections.defaultdict(set)
    rx = re.compile(r'\b(?:%s|%s)\b' % (CODE_TOKEN, field_rx()))
    for p in sources():
        for t in rx.findall(grade.blank(grade.read(p))):
            t = canonical(t)
            c[t] += 1
            where[t].add(p)
    for t, n in sorted(c.items(), key=lambda x: (-x[1], x[0])):
        print('%6d  %-16s in %d files' % (n, t, len(where[t])))
    kinds = collections.Counter({'func_': 'functions', 'D_': 'data'}.get(t[:t.find('_') + 1], 'fields') for t in c)
    print('%d tokens left: %s' % (len(c), ', '.join('%d %s' % (kinds[k], k) for k in ('functions', 'data', 'fields'))))
    return 0


if __name__ == '__main__':
    todo = {'merge': merge, 'apply': apply, 'left': left}
    if len(sys.argv) != 2 or sys.argv[1] not in todo:
        raise SystemExit(__doc__)
    sys.exit(todo[sys.argv[1]]())
