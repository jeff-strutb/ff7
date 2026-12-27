#!/usr/bin/env python3
"""Takes the Japanese text of the fields and the world map off the Japanese International discs, for the port's language choice.

    japanese_fields.py --pc DATA --discs DISCS --out DIR [--check]

DATA   the PC game's data folder (field/flevel.lgp, wm/world_us.lgp)
DISCS  the folder with the PlayStation discs (.bin): Final Fantasy VII International (Japan), any one of the three
DIR    gets ja/field.bin and ja/world.bin. Where it has a field/flevel.lgp of its own (tools/uncensor.py), that is the
       one the port plays and the one the places below are taken from
--check  also counts how each message lies in its window

The PC's scripts are those of the USA release, and nearly every message, choice and window of theirs stands in the
Japanese script too, with other numbers and other sizes. So a text is not looked up by its number but by the place of
the instruction that shows it, in the PC's script. What does not pair is listed when the tool runs.

ja/field.bin, all numbers with the lower byte first, places counted from the start of the file, 0 for none:
    char 'JAF1'; u32 fields, rows, names, tutorials      how many
    u32 first[fields + 1]            by number of the field, its first row; the next one's is the end
    row[rows], 12 bytes              in the order of their places
        u16 at                       place of the instruction in the field's script section
        u8 what, window              its code (0x2F counts as 0x50) and window
        0x40 message   u32 text
        0x43 map name  u32 text, english
        0x48 choice    u32 text; u8 first, last          the lines with answers
        0x50 window    s16 left, top, width, height      as the script has them
        0x36 number    s16 x, y                          the clock or number in a window
        0x0F name      u32 text                          a character's name out of a text
    names[names]: u32 english, text  the names of places, for a saved name; the likelier of two first
    u32 character[9]                 the characters' own names
    tutorials[tutorials]: u16 field, number; u32 script, length      from 0; the orders are menu_05.cpp's
    texts, each ends with 255, in the letters of the Japanese font
ja/world.bin:
    char 'JAW1'; u32 messages
    message[messages], 16 bytes: u32 text, english (for a region's name); s16 left, top, width, height (width 0: none)
    texts"""
import argparse, collections, difflib, os, struct, sys, zlib
from concurrent.futures import ProcessPoolExecutor

from ja_letters import CODE
from psxsound import Disc, unpack
from uncensor import SIZES, SPECIAL_OPS, find

MESSAGE, MAP_NAME, CHOICE, WINDOW, RESIZE, EXTRA, CHARACTER = 0x40, 0x43, 0x48, 0x50, 0x2F, 0x36, 0x0F
TEXT_AT = {MESSAGE: 2, MAP_NAME: 1, CHOICE: 3, CHARACTER: 3}
SHOWN = {MESSAGE, MAP_NAME, CHOICE, WINDOW, RESIZE, 0x51, 0x55, EXTRA}
LINE = b'\xe7'
PAGE_WIDTHS = {0xFA: 231, 0xFB: 441, 0xFC: 672, 0xFD: 882, 0xFE: 1092}      # where the font's widths of each page start

# fields with another name on the disc
RENAMED = {'sbwy4_1': '4SBWY_1', 'sbwy4_2': '4SBWY_2', 'sbwy4_22': '4SBWY_22', 'sbwy4_3': '4SBWY_3', 'sbwy4_4': '4SBWY_4',
           'sbwy4_5': '4SBWY_5', 'sbwy4_6': '4SBWY_6', 'min51_1': '5MIN1_1', 'min51_2': '5MIN1_2', 'tower5': '5TOWER',
           'min71': '7MIN1', 'qa': 'Q_1', 'qb': 'Q_2', 'qc': 'Q_3', 'qd': 'Q_4'}

# The books of the library lie in another order, as the passwords are other words. What a shelf says while each of the
# four passwords is the right one was followed through both scripts: {place in the PC's script: Japanese message}
SHELVES = {
    'blin62_2': {2871: 10, 2886: 33, 2943: 9, 2958: 5, 3011: 6, 3032: 6, 3053: 16, 3068: 16, 3113: 8, 3128: 8, 3173: 7,
                 3188: 9, 3233: 23, 3248: 10, 3301: 4, 3322: 11, 3337: 11, 3394: 12, 3409: 12, 3458: 29, 3473: 13,
                 3561: 15, 3582: 15, 3597: 17},
    'blin62_3': {2867: 8, 2888: 15, 2903: 13, 3003: 17, 3024: 10, 3039: 10, 3123: 4, 3144: 4, 3159: 13, 3251: 3, 3266: 3,
                 3323: 30, 3344: 30, 3359: 4, 3408: 28, 3429: 28, 3450: 5, 3465: 30, 3510: 7, 3525: 5, 3574: 27, 3589: 8},
}
# Names on the doors of the Honey Bee Inn, which only the later releases have; of our own making:
# minna no heya, koibito no heya, joousama no heya, &%&% no heya
DOORS = {3464: '7f99737bfb18fb0f', 2791: 'fdbcfb917bfb18fb0f', 2973: 'fa9cfec0fb227bfb18fb0f', 3190: 'd6d3d6d37bfb18fb0f'}
# The shop of the Battle Arena has one long list in Japanese and two pages in the PC's script. The pages are put together
# from the lines of the list: {place of the choice: (Japanese message, first of the five lines, words above them)}
SHOP = {5621: (0x2D, 0, 0), 5640: (0x2D, 5, 1), 6524: (0x2E, 0, 0), 6543: (0x2E, 5, 1), 7411: (0x2F, 0, 0), 7430: (0x2F, 5, 1)}
SHOP_WINDOWS = {5611: 0, 5630: 0, 6514: 0, 6533: 0, 7401: 0, 7420: 0}
PAGES = '3f3f630d7b2fd016', '3f3f7d6f7b2fd016'          # tsugi no peeji, mae no peeji

# The lessons in the menu: the PC's file and its field, the Japanese field and the numbers of its scripts there
LESSONS = ('mds7_w.tut', 'mds7_w2', range(1, 10)), ('mds7pb.tut', 'mds7pb_1', (3,)), ('junpb.tut', 'junpb_2', range(1, 10))
# What they say of memory cards, their slots and their fifteen files does not hold here: these texts are left out of the
# lesson about saving
CARDS = {*range(6, 12), 19, 20, 21, *range(23, 32)}
# The PC's status screen has the added effects on a page of their own. Before this text the button is pressed once more,
# and the text stands where the PC's lesson has it
STATUS, STATUS_TEXT, STATUS_PLACE = 7, 38, (60, 34)

DEFAULT_NAMES = 'MENU/NAMEMENU.MNU', 0x8E34, 12         # nine of them
WORLD_TEXTS = 0x1E5C0                                   # in WORLD/WORLD.BIN, unpacked
REGIONS = 20                                            # the first messages are the names of the regions
# window of each message, from the scripts of the world map (they set it just before)
WORLD_WINDOWS = {
    20: (96, 160, 127, 41), 21: (118, 160, 84, 41), 22: (50, 160, 220, 41), 23: (60, 160, 210, 57), 24: (108, 160, 104, 41),
    25: (76, 160, 167, 41), 26: (56, 160, 207, 57), 27: (51, 160, 217, 57), 28: (93, 160, 134, 41), 29: (73, 160, 174, 41),
    30: (53, 160, 214, 41), 31: (51, 160, 217, 41), 32: (118, 160, 84, 25), 33: (88, 160, 144, 25), 34: (128, 160, 64, 25),
    35: (63, 160, 193, 41), 36: (56, 160, 207, 41), 37: (58, 160, 224, 57), 38: (45, 160, 230, 41), 39: (80, 160, 160, 57),
    40: (61, 160, 197, 41), 41: (61, 160, 197, 57), 42: (74, 160, 172, 57), 43: (91, 160, 137, 73), 45: (86, 160, 147, 73),
    47: (83, 160, 153, 73), 49: (52, 160, 217, 41), 50: (76, 160, 167, 57), 51: (57, 160, 204, 57), 52: (48, 160, 223, 57),
    53: (60, 5, 200, 73), 54: (71, 160, 177, 57), 55: (118, 160, 84, 41), 56: (103, 160, 114, 41), 57: (56, 5, 208, 153),
    58: (50, 5, 220, 121), 59: (18, 5, 283, 73), 60: (48, 160, 210, 57), 61: (18, 5, 283, 89)}


def die(s):
    sys.exit('japanese_fields: ' + s)


# ---- the two releases' files ------------------------------------------------------------------------
def lgp(path):
    b = open(path, 'rb').read()
    out = {}
    for i in range(struct.unpack_from('<I', b, 12)[0]):
        name = b[16 + 27 * i:36 + 27 * i].split(b'\0')[0].decode('latin1').lower()
        at = struct.unpack_from('<I', b, 36 + 27 * i)[0]
        out[name] = b[at + 24:at + 24 + struct.unpack_from('<I', b, at + 20)[0]]
    return out


def pc_script(b):
    """the script section of a field of the PC: the first of nine"""
    at = struct.unpack_from('<I', unpack(b[4:200], 10), 6)[0]
    size = struct.unpack_from('<I', unpack(b[4:400], at + 4), at)[0]
    return unpack(b[4:], at + 4 + size)[at + 4:at + 4 + size]


def ps_script(b):
    """the same of a field of the PlayStation: the first of seven"""
    first, second = struct.unpack_from('<II', unpack(b[4:200], 28))
    return unpack(b[4:], second - first + 28)[28:28 + second - first]


def japanese_disc(folder):
    for d, _, files in sorted(os.walk(folder)):
        for f in sorted(files):
            if f.lower().endswith('.bin') and 'japan' in f.lower():
                disc = Disc(os.path.join(d, f))
                if 'FIELD/MD1_1.DAT' in disc.files and 'WORLD/WORLD.BIN' in disc.files:
                    return disc
    die('no disc of Final Fantasy VII International (Japan) in ' + folder)


# ---- texts ----------------------------------------------------------------------------------------
def end(t):
    """the place of the end mark, or -1 when there is none. The lengths of the codes are the same in both releases."""
    i = 0
    while i < len(t):
        c = t[i]
        if c == 0xFF:
            return i
        i += {0xDD: 4, 0xE2: 6}.get(t[i + 1] if i + 1 < len(t) else 0, 2) if c == 0xFE else 2 if 0xFA <= c <= 0xFD else 1
    return -1


def texts_of(s):
    """Every text of a field with its end mark. The number in front is a byte's: the first text's place says how many."""
    so = struct.unpack_from('<H', s, 4)[0]
    if not so or so + 4 > len(s) or s[so:so + 4] == b'AKAO':
        return []
    n = (struct.unpack_from('<H', s, so + 2)[0] - 2) // 2
    out = []
    for o in struct.unpack_from('<%dH' % n, s, so + 2):
        t = s[so + o:]
        e = end(t)
        out.append(t[:e + 1] if e >= 0 and t[:4] != b'AKAO' else None)
    return out


# ---- the scripts and how they pair -----------------------------------------------------------------
def scripts(s):
    """names of the entities, {(entity, script): [(place, instruction)]}"""
    n, so, songs = s[2], *struct.unpack_from('<HH', s, 4)
    who = [s[32 + 8 * i:40 + 8 * i].split(b'\0')[0] for i in range(n)]
    table = 32 + 8 * n + 4 * songs
    starts = [struct.unpack_from('<32H', s, table + 64 * i) for i in range(n)]
    edges = sorted({x for t in starts for x in t if x < so} | {so})
    out = {}
    for e in range(n):
        for k in range(32):
            a = starts[e][k]
            if a >= so or k and a == starts[e][k - 1]:
                continue
            z, i, code = edges[edges.index(a) + 1], a, []
            while i < z:
                op = s[i]
                size = 2 + SPECIAL_OPS.get(s[i + 1], 0) if op == 0x0F else max(3, s[i + 1]) if op == 0x28 else SIZES[op]
                code.append((i, s[i:i + size]))
                i += size
            out[e, k] = code
    return who, out


def likeness(b):
    """what two instructions must have alike to be a pair: not the lengths of jumps, the numbers of texts and the sizes"""
    o = b[0]
    if o in (0x10, 0x11):
        return 0x10,
    if o in (0x12, 0x13):
        return 0x12,
    if o in (0x14, 0x16, 0x18, 0x30, 0x31, 0x32, 0xCB, 0xCC):
        return o, b[1:-1]
    if o in (0x15, 0x17, 0x19):
        return o - 1, b[1:-2]
    if o in (MAP_NAME, 0x24):
        return o,
    if o == CHOICE:
        return o, b[1], b[2], b[6]
    if o in (WINDOW, RESIZE):
        return WINDOW, b[1]
    if o in (MESSAGE, 0x51, 0x55, EXTRA):
        return o, b[1]
    if o == CHARACTER and b[1] == 0xFD:
        return o, b[1], b[2]
    return o, b[1:]


def pairs(a, b):
    """{index in a: index in b}"""
    x, y, out = [likeness(i[1]) for i in a], [likeness(i[1]) for i in b], {}
    for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, x, y, autojunk=False).get_opcodes():
        if t == 'equal':
            out.update(zip(range(i1, i2), range(j1, j2)))
            continue
        # where the arguments differ, by the codes alone
        p, q = [c[0] for c in x[i1:i2]], [c[0] for c in y[j1:j2]]
        for u, m1, m2, n1, n2 in difflib.SequenceMatcher(None, p, q, autojunk=False).get_opcodes():
            if u == 'equal':
                out.update(zip(range(i1 + m1, i1 + m2), range(j1 + n1, j1 + n2)))
    return out


def rect(b):
    return struct.unpack_from('<4h', b, 2)


def window_before(code, i):
    """the last instruction before the i-th that places the same window, or None"""
    w = code[i][1][2 if code[i][1][0] == CHOICE else 1]
    for j in range(i - 1, -1, -1):
        if code[j][1][0] in (WINDOW, RESIZE) and code[j][1][1] == w:
            return j
    return None


def shop_page(t, first, page):
    """a page of the shop's list: what is in hand, the other page, five things, nothing"""
    lines = t[:-1].split(LINE)
    cancel = lines[11]
    return LINE.join([lines[0], b'\xfe\xe9' + bytes.fromhex(PAGES[page])] +
                     [l.replace(b'\xfe\xe9', b'') for l in lines[1 + first:6 + first]] + [cancel]) + b'\xff'


def fitting(r, t, widths):
    """a window for a text where the PC's is and the Japanese script sets none: 8 left of the text and 12 right of it, as
    most of the disc's own have, and as many lines as the longest page"""
    pages = lines_of(t, widths)
    width, height = min(8 + max(map(max, pages)) + 12, 304), min(max(map(len, pages)), 13) * 16 + 9
    return r[0] + (r[2] - width) // 2, r[1] + (r[3] - height if r[1] > 100 else 0), width, height


# The buttons of the PlayStation in the texts get the names that they have in the game's own menu, as in the PC's texts.
SIGNS = {0xF6: '決定', 0xF7: 'メニュー', 0xF8: 'きりかえ', 0xF9: 'キャンセル'}
WORDS = {'L1': 'まえのページ', 'R1': 'つぎのページ', 'L2': 'カメラ', 'R2': 'ターゲット', 'セレクト': 'ヘルプ', 'SELECT': 'ヘルプ',
         'START': 'スタート'}
# Where they stand in a drawing of the pad, or where another thing holds for the PC: our own words
OWN = {
    ('mds7_w2', 4046): '　【方向キー】　　　　　　　【ボタン】\n　　　上　　　　　　　　　メニュー:メニュー\n'
                       '　左　　右:歩く　　　　　　決定:話す/決定\n　　　下　　　　　　　キャンセル:走る/取り消し',
    ('mds7_w2', 4061): '『はじめからやりなおすには』\n　メインメニューの「おわる」をえらんで\n　いちどゲームをおわらせてください。',
    ('junin1a', 2379): '【決定】　【キャンセル】　【メニュー】\n【きりかえ】のどれかを押す',
    ('junbin5', 1866): '　　　　　　【メニュー】…頭\n【きりかえ】…右手　　【決定】…左手\n　　　　　　【キャンセル】…足',
    ('subin_1b', 4169): '【メニュー】:前進(シフトアップ)\n【きりかえ】:ギョライ発射!\n【キャンセル】:後退(シフトダウン)',
    **{(f, at + 14 * i): '「【%s】!」' % n for f, at in (('junin1a', 2008), ('jundoc1a', 2827))
       for i, n in enumerate(('決定', 'きりかえ', 'メニュー', 'キャンセル'))},
}

# Lines that the names make too long for a window: {field: ((what stands there, what goes there), ...)}
SHORTER = {
    'mds7_w2': (('押しっぱなしにしていると', '押しつづけていると'),),
    'junpb_2': (('押しっぱなしにしていると', '押しつづけていると'),),
    'subin_1b': (('水平上昇　', '上昇　'), ('水平下降　', '下降　')),
    'rcktin4': (('そこんとこにある', ''), ('きりかえ】のボタンの', 'きりかえ】の')),
}


def units(t):
    """a text cut into letters and codes"""
    out, i = [], 0
    while i < len(t):
        n = 1
        if t[i] == 0xFE and i + 1 < len(t) and t[i + 1] >= 0xD2:
            n = {0xDD: 4, 0xE2: 6}.get(t[i + 1], 2)
        elif 0xFA <= t[i] <= 0xFE:
            n = 2
        out.append(bytes(t[i:i + n]))
        i += n
    return out


def spelt(text):
    return [b'\xe7' if c == '\n' else CODE[c] for c in text]


def buttons(t):
    """the text with the names of the buttons"""
    u, out, i = units(t), [], 0
    button, opened, closed = spelt('ボタン'), spelt('【')[0], spelt('】')[0]
    quoted = spelt('『')[0], spelt('』')[0]
    at = lambda i, w: u[i:i + len(w)] == w
    names = [([bytes([c])], n) for c, n in SIGNS.items()] + [(spelt(w), n) for w, n in WORDS.items()]
    default = spelt('(初期状態では') + [b'\xf9'] + spelt(')')
    while i < len(u):
        if at(i, default):
            i += len(default)
            continue
        q = u[i] == quoted[0]
        hit = next(((w, n) for w, n in names if at(i + q, w) and (not q or u[i + q + len(w):][:1] == [quoted[1]] or
                                                                at(i + q + len(w), button + [quoted[1]]))), None)
        if not hit:
            out.append(u[i])
            i += 1
            continue
        i += q + len(hit[0])
        if at(i, button):
            i += 3
        elif u[i][:1] == b'\xfe' and len(u[i]) == 2 and u[i][1] >= 0xD2 and at(i + 1, button):      # behind a colour
            del u[i + 1:i + 4]
        if q:
            i += 1
            if at(i, button):
                i += 3
        inside = opened in out and closed not in out[len(out) - out[::-1].index(opened):]
        out += spelt(hit[1]) if inside else [opened, *spelt(hit[1]), closed]
    return b''.join(out)


def name_buttons(name, codes, rows, widths, taken):
    """puts the names in, and makes a window wider where they need it"""
    for code in codes:
        for m, (at, x) in enumerate(code):
            r = rows.get(at)
            if x[0] not in (MESSAGE, CHOICE) or not r:
                continue
            t = b''.join(spelt(OWN[name, at])) + b'\xff' if (name, at) in OWN else buttons(r[2])
            if t == r[2]:
                continue
            for a, b in SHORTER.get(name, ()):
                t = t.replace(b''.join(spelt(a)), b''.join(spelt(b)))
            old, new = (max(map(max, lines_of(b, widths))) for b in (r[2], t))
            rows[at] = (r[0], r[1], t, r[3])
            taken['with names of buttons'] += 1
            w = window_before(code, m)
            if new <= old or w is None:
                continue
            at, y = code[w]
            left, top, width, height = rows[at][2] if at in rows else rect(y)
            need = min(new + 20, 312)
            if width < need and new + 8 > width:
                left = max(4, min(left - (need - width) // 2, 316 - need))
                rows[at] = (WINDOW, y[1], (left, top, need, height), 'ours')


def field(work):
    """one field: its rows, its names, what did not pair"""
    name, pc, ps, widths = work
    s, t = pc_script(pc), ps_script(ps)
    en, ja = texts_of(s), texts_of(t)
    (who, a), (whoja, b) = scripts(s), scripts(t)
    rows, names, notes, taken = {}, [], [], collections.Counter()
    seen, place = collections.Counter(), {}
    for i, e in enumerate(whoja):                       # an entity is known by its name, the n-th of that name
        place[e, seen[e]] = i
        seen[e] += 1
    seen = collections.Counter()
    text = lambda n: ja[n] if n < len(ja) else None
    for i, e in enumerate(who):
        j = place.get((e, seen[e]))
        seen[e] += 1
        for k in range(32):
            code = a.get((i, k))
            if not code:
                continue
            other = b.get((j, k), [])
            pair = pairs(code, other)
            numbers = [(x[1][TEXT_AT[x[1][0]]] if x[1][0] in (MESSAGE, CHOICE) else None) for x in other]
            shelf = SHELVES.get(name, {})
            for m, (at, x) in enumerate(code):          # a shelf's message is another one, and so is its window
                if x[0] == MESSAGE and at in shelf:
                    pair[m] = numbers.index(shelf[at])
                    w, v = window_before(code, m), window_before(other, pair[m])
                    if w is not None and v is not None:
                        pair[w] = v
            for m, (at, x) in enumerate(code):
                op = x[0]
                y = other[pair[m]][1] if m in pair else None
                if op in (MESSAGE, CHOICE):
                    if name == 'coloin1' and at in SHOP:
                        n, first, page = SHOP[at]
                        rows[at] = (op, x[2], shop_page(ja[n], first, page), (x[4], x[5]))
                        taken['put together'] += 1
                        continue
                    if name == 'onna_4' and at in DOORS:
                        rows[at] = (op, x[1], bytes.fromhex(DOORS[at]) + b'\xff', None)
                        taken['our own'] += 1
                        continue
                    n = y[TEXT_AT[op]] if y else None
                    if n is None:                       # the same text elsewhere in the field
                        same = {z[1][TEXT_AT[op]] for z, w in links(a, b, who, whoja)
                                if w[1][0] == op and w[1][TEXT_AT[op]] == x[TEXT_AT[op]]}
                        if len(same) == 1:
                            n = same.pop()
                            taken['by its number'] += 1
                    if n is None or text(n) is None:
                        notes.append('%s: the message at %d has no Japanese' % (name, at))
                        continue
                    taken['message' if op == MESSAGE else 'choice'] += 1
                    lines = (y[4], y[5]) if op == CHOICE else None
                    if op == CHOICE and lines != (x[4], x[5]):
                        taken['choice with other lines'] += 1
                        if y[5] - y[4] != x[5] - x[4]:  # only in the makers' test rooms
                            notes.append('%s: the choice at %d has another number of answers' % (name, at))
                            lines = x[4], min(x[5], y[5])
                    rows[at] = (op, x[2 if op == CHOICE else 1], text(n), lines)
                elif op == MAP_NAME:
                    n = y[1] if y else 0 if name == 'sichi' else None      # its own script does not give its name
                    e_ = en[x[1]] if x[1] < len(en) else None
                    if n is None or text(n) is None or e_ is None:
                        notes.append('%s: the map name at %d has no Japanese' % (name, at))
                        continue
                    taken['map name'] += 1
                    e_ = e_.replace(b'\xe2', b'\x0c\0').replace(b'\xe3', b'\x0e\x02').replace(b'\xe4', b'\xa9\x02')
                    rows[at] = (op, 0, text(n), e_)
                    names.append((e_, text(n)))
                elif op in (WINDOW, RESIZE):
                    if name == 'coloin1' and at in SHOP_WINDOWS:
                        # as wide as the list's own, with eight lines
                        left, top, width, _ = rect(next(z for _, z in other if z[0] == RESIZE and rect(z)[3] == 12 * 16 + 9))
                        rows[at] = (WINDOW, x[1], (left, top, width, 8 * 16 + 9), 'ours')
                        continue
                    if y is None:                       # the window its message has in Japanese, if the text fits it
                        r = None
                        for l in range(m + 1, len(code)):
                            z = code[l][1]
                            if z[0] in (WINDOW, RESIZE) and z[1] == x[1]:
                                break
                            if z[0] in (MESSAGE, CHOICE) and z[2 if z[0] == CHOICE else 1] == x[1] and l in pair:
                                t_ = text(other[pair[l]][1][TEXT_AT[z[0]]])
                                v = window_before(other, pair[l])
                                r = rect(other[v][1]) if v is not None else None
                                if t_ and (r is None or r[2] < 8 + max(map(max, lines_of(t_, widths)))):
                                    r = fitting(rect(x), t_, widths)
                                    taken['window made for its text'] += 1
                                else:
                                    taken['window of its message'] += 1
                                break
                        if r is None:                   # nothing is said in it there: it stays the PC's
                            taken['window without a message'] += 1
                        else:
                            rows[at] = (WINDOW, x[1], r, 'ours')
                        continue
                    taken['window'] += 1
                    if rect(y) != rect(x):
                        rows[at] = (WINDOW, x[1], rect(y), None)
                elif op == EXTRA and y and y[3:5] != x[3:5]:
                    taken['number in another place'] += 1
                    rows[at] = (EXTRA, x[1], (y[3], y[4]), None)
                elif op == CHARACTER and x[1] == 0xFD and y and text(y[3]):
                    rows[at] = (CHARACTER, 0, text(y[3]), None)
    name_buttons(name, a.values(), rows, widths, taken)
    return name, rows, names, notes, taken


def lines_of(t, widths):
    """how wide each line of a text is, page by page: [[width]]. A name counts as six letters, a number as five."""
    pages, x, i, even = [[]], 0, 0, False
    while True:
        c = t[i]
        i += 1
        if c in (0xFF, 0xE7, 0xE8, 0xE9) or c == 0xFE and t[i] == 0xE0:
            pages[-1].append(x)
            x = 0
            if c == 0xFF:
                return pages
            if c != 0xE7:
                pages.append([])
                i += c == 0xFE
            continue
        n, at = 1, c
        if 0xEA <= c <= 0xF5:
            n, at = 6, 0x9C
        elif 0xF6 <= c <= 0xF9:
            x += 16
            continue
        elif c == 0xFE and t[i] >= 0xD2:
            n, at = {0xDE: 5, 0xDF: 4, 0xE1: 5, 0xE2: 6}.get(t[i], 0), 0x33
            even ^= t[i] == 0xE9
            i += {0xDD: 3, 0xE2: 5}.get(t[i], 1)
        elif c >= 0xFA:
            at = PAGE_WIDTHS[c] + t[i]
            i += 1
        w = widths[at]
        x += n * (13 if even else (w & 31) + (w >> 5))


def strays(t):
    """the codes in a text that the font has no letter for"""
    out, i = [], 0
    while t[i] != 0xFF:
        c = t[i]
        if c == 0xFE and t[i + 1] >= 0xD2:
            if t[i + 1] not in range(0xD2, 0xEA) or t[i + 1] in range(0xE3, 0xE9):
                out.append(t[i:i + 2])
            i += {0xDD: 4, 0xE2: 6}.get(t[i + 1], 2)
        elif c >= 0xFA:
            if t[i + 1] >= (231 if c == 0xFB else 210):
                out.append(t[i:i + 2])
            i += 2
        else:
            i += 1
    return out


def layout(work):
    """--check: how the messages of a field lie in their windows, as far as one script tells: [(place, what is wrong)]"""
    name, pc, rows, widths = work
    out, slack = [], collections.Counter()
    for code in scripts(pc_script(pc))[1].values():
        window = {}
        for at, x in code:
            if x[0] in (WINDOW, RESIZE):
                r = rows.get(at)
                window[x[1]] = r[2] if r else rect(x), bool(r and r[3])
            elif x[0] in (MESSAGE, CHOICE):
                r = rows.get(at)
                if not r:
                    continue
                t = r[2]
                bad = strays(t)
                if bad:
                    out.append((at, 'no letter for ' + ' '.join(b.hex() for b in bad)))
                pages = lines_of(t, widths)
                if x[0] == CHOICE and r[3][1] >= len(pages[-1]):
                    out.append((at, 'answers behind the last line'))
                if r[1] not in window:                  # it stands where another script has put it
                    slack['placed elsewhere'] += 1
                    continue
                (left, top, width, height), ours = window[r[1]]
                if min(width, height) < 0 or width > 312 or height > 224:
                    out.append((at, 'a window of %d by %d' % (width, height)))
                least = width - 8 - max(map(max, pages))
                slack[min(least, 20)] += 1
                if least < 0:
                    out.append((at, 'a line is %d wider than its window of %d%s' %
                                (-least, width, '' if ours else ', as on the disc')))
                if (height - 9) // 16 < 1:
                    out.append((at, 'a window %d high' % height))
    return name, out, slack


def links(a, b, who, whoja):
    """every pair of instructions of a field: (Japanese, PC)"""
    for (e, k), code in a.items():
        if e < len(whoja) and who[e] == whoja[e] and (e, k) in b:
            for m, n in pairs(code, b[e, k]).items():
                yield b[e, k][n], code[m]


# ---- the lessons -----------------------------------------------------------------------------------
def orders(d, i=0):
    """a lesson's script, up to and with its end: 0 a wait, 16 a text, 18 a place, 17 the end, any other a button"""
    out = []
    while i < len(d):
        n = {0: 3, 18: 5}.get(d[i], 1)
        if d[i] == 16:
            n = end(d[i + 1:]) + 2
        out.append(d[i:i + n])
        i += n
        if out[-1][0] == 17:
            return out
    die('a lesson does not end')


def button(o):
    return o[0] not in (0, 16, 18, 0xFF)


def lesson(number, saving, en, ja):
    """The Japanese script with the buttons of the PC's, whose menus it works"""
    if saving:
        n, out = -1, []
        for o in ja:
            n += o[0] == 16
            if o[0] != 16 or n not in CARDS:
                out.append(o)
        ja = [o for i, o in enumerate(out) if o[0] != 18 or i + 1 == len(out) or out[i + 1][0] != 18]
    if number == STATUS:
        n, out = -1, []
        for o in ja:
            n += o[0] == 16
            if o[0] == 16 and n == STATUS_TEXT:
                if out[-1][0] == 18:
                    out.pop()
                out += [b'\x09', struct.pack('<B2H', 18, *STATUS_PLACE)]
            out.append(o)
        ja = out
    p, q = [o[0] for o in en if button(o)], [i for i, o in enumerate(ja) if button(o)]
    drop = set()
    for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, p, [ja[i][0] for i in q], autojunk=False).get_opcodes():
        if t == 'insert':
            drop |= set(q[j1:j2])
        elif t != 'equal':
            die('the buttons of lesson %d do not pair' % number)
    out = [o for i, o in enumerate(ja) if i not in drop]
    assert [o[0] for o in out if button(o)] == p
    return b''.join(o[:1] + buttons(o[1:]) if o[0] == 16 else o for o in out)


def lessons(files, script, ids):
    out = []
    for file, name, numbers in LESSONS:
        d, s = files[file], script[name]
        starts = struct.unpack_from('<9H', d)
        songs = struct.unpack_from('<H', s, 6)[0]
        at = struct.unpack_from('<%dI' % songs, s, 32 + 8 * s[2])
        for n, k in enumerate(numbers):
            status = STATUS if len(numbers) > 1 else -1
            out.append((ids[name], n, lesson(n if n == status else -1, n == 0 and len(numbers) > 1,
                                             orders(d, starts[n]), orders(s, at[k]))))
    return out


# ---- the files that are made -----------------------------------------------------------------------
class Pool:
    """the texts behind the tables, each once"""
    def __init__(self, at):
        self.at, self.body, self.known = at, bytearray(), {}

    def __call__(self, t):
        if t not in self.known:
            self.known[t] = self.at + len(self.body)
            self.body += t
        return self.known[t]


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--pc', required=True)
    p.add_argument('--discs', required=True)
    p.add_argument('--out', required=True)
    p.add_argument('--check', action='store_true')
    o = p.parse_args()
    disc = japanese_disc(o.discs)
    own = os.path.join(o.out, 'field/flevel.lgp')
    files = lgp(own if os.path.isfile(own) else find(o.pc, 'field', 'flevel.lgp'))
    b = files['maplist']
    ids = {b[2 + 32 * i:34 + 32 * i].split(b'\0')[0].decode('latin1').lower(): i
           for i in range(struct.unpack_from('<H', b)[0])}
    b, widths = disc.read('INIT/WINDOW.BIN'), b''
    while len(b) > 6 and struct.unpack_from('<H', b)[0]:            # the font's; its last part is the widths
        n = struct.unpack_from('<H', b)[0]
        widths, b = zlib.decompress(b[6:6 + n], 31), b[6 + n:]
    work, notes = [], []
    for name in sorted(ids, key=ids.get):
        if name in files:
            there = 'FIELD/%s.DAT' % RENAMED.get(name, name).upper()
            if there in disc.files:
                work.append((name, files[name], disc.read(there), widths))
            else:
                notes.append('%s: no such field on the disc' % name)
    with ProcessPoolExecutor(min(4, os.cpu_count() or 1)) as ex:
        made = list(ex.map(field, work, chunksize=8))
    taken = collections.Counter()
    for m in made:
        notes += m[3]
        taken += m[4]
    by_id = {ids[m[0]]: m for m in made}
    count = max(ids.values()) + 1
    names = collections.Counter(n for m in made for n in m[2])
    names = [n for n, _ in names.most_common() if n[0] != b'\xff']
    script = {n: ps_script(disc.read('FIELD/%s.DAT' % n.upper())) for _, n, _ in LESSONS}
    taught = lessons(files, script, ids)
    rows = [(at, *r) for i in range(count) if i in by_id for at, r in sorted(by_id[i][1].items())]
    size = 20 + 4 * (count + 1) + 12 * len(rows) + 8 * len(names) + 4 * 9 + 12 * len(taught)
    text = Pool(size)
    out, n = bytearray(struct.pack('<4s4I', b'JAF1', count, len(rows), len(names), len(taught))), 0
    for i in range(count + 1):
        out += struct.pack('<I', n)
        n += len(by_id[i][1]) if i in by_id else 0
    for at, op, window, what, more in rows:
        out += struct.pack('<HBB', at, op, window)
        if op in (MESSAGE, CHARACTER):
            out += struct.pack('<II', text(what), 0)
        elif op == MAP_NAME:
            out += struct.pack('<II', text(what), text(more))
        elif op == CHOICE:
            out += struct.pack('<IBBH', text(what), *more, 0)
        elif op == WINDOW:
            out += struct.pack('<4h', *what)
        else:
            out += struct.pack('<2hI', *what, 0)
    for e, j in names:
        out += struct.pack('<II', text(e), text(j))
    file, at, step = DEFAULT_NAMES
    b = disc.read(file)[at:at + 9 * step]
    for i in range(9):
        t = b[i * step:(i + 1) * step]
        if not 0 < end(t) < 10:
            die('the names of the characters are not in ' + file)
        out += struct.pack('<I', text(t[:end(t) + 1]))
    for f, n, t in taught:
        out += struct.pack('<HHII', f, n, text(t), len(t))
    assert len(out) == size
    os.makedirs(os.path.join(o.out, 'ja'), exist_ok=True)
    with open(os.path.join(o.out, 'ja/field.bin'), 'wb') as f:
        f.write(out + text.body)

    if o.check:
        slack = collections.Counter()
        for m, files_ in zip(made, work):
            name, bad, n = layout((m[0], files_[1], m[1], widths))
            slack += n
            for at, s in bad:
                print('  %s at %d: %s' % (name, at, s))
        print('japanese_fields: room at the right of the widest line: ' +
              ', '.join('%s: %d' % x for x in sorted(slack.items(), key=str)))

    b = disc.read('WORLD/WORLD.BIN')
    ja = zlib.decompressobj(31).decompress(b[b.index(b'\x1f\x8b\x08'):])[WORLD_TEXTS:]
    own = os.path.join(o.out, 'wm/world_us.lgp')
    en = lgp(own if os.path.isfile(own) else find(o.pc, 'wm', 'world_us.lgp'))['mes']
    count, of = struct.unpack_from('<H', ja)[0], struct.unpack_from('<H', en)[0]
    if count != of or count != 62:
        die('the messages of the world map: %d in Japanese, %d in English' % (count, of))
    text = Pool(8 + 16 * count)
    out = bytearray(struct.pack('<4sI', b'JAW1', count))
    whole = lambda d, i: (lambda t: t[:end(t) + 1])(d[struct.unpack_from('<H', d, 2 + 2 * i)[0]:])
    for i in range(count):
        out += struct.pack('<II4h', text(buttons(whole(ja, i))), text(whole(en, i)) if i < REGIONS else 0,
                           *WORLD_WINDOWS.get(i, (0, 0, 0, 0)))
    with open(os.path.join(o.out, 'ja/world.bin'), 'wb') as f:
        f.write(out + text.body)
    for s in notes:
        print('japanese_fields: ' + s)
    print('japanese_fields: %d fields, %s; %d names of places, %d lessons, %d messages of the world map' %
          (len(made), ', '.join('%d %s' % (v, k) for k, v in taken.most_common()), len(names), len(taught), count))


if __name__ == '__main__':
    main()
