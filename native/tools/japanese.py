#!/usr/bin/env python3
"""japanese.py: the Japanese language, from the owner's Japanese International disc and PC data.

    japanese.py --pc DATA [--discs FOLDER] [--out FOLDER]

FOLDER of the discs (reference/psx) is searched for the first disc of the Japanese release. Written to the out
folder (build/native/data/ja):

    font.tex      its letters, 42 to a row in cells of 24 (letter n of the font's width table is cell n), with the
                  colours of the PC's font. The disc has them in cells of 12; each dot becomes four, with the steps
                  of slanting lines filled in
    widths.bin    the room each letter takes, as the game's own table has it
    kernel.bin    the 18 sections of texts (names and descriptions of magic, items, ...), each behind its size
    scenes.bin    for each of the 256 scenes the names of 3 enemies and 32 attacks, 32 bytes each
    lines.bin     what enemies say: how many, then for each the scene and the place of the text in the scene's
                  scripts of the enemies (16 bits each) and the place of the Japanese one in this file
    words.bin     the program's own words: how many, then for each the address in ff7.exe and the place in this
                  file; which belong together is in config/japanese/words.csv
    tables.bin    the order of the items by name (320 numbers of 16 bits), the three pages of letters to type
                  names with (90 letters each) and the pages' names (8 bytes each)
    names.bin     the names in a new game: how many, then for each the PC's and the Japanese one, 12 bytes each
    pic/          the pictures with words in them (japanese_pictures.py)
    letters.bin   how many, then for each letter its Unicode number and its code in the game's texts, 16 bits
                  each, a second byte below its page

Numbers are little-endian and of 32 bits where nothing else is said; texts end with 0xFF."""
import argparse, csv, os, re, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ja_letters import CODE, letters
from japanese_pictures import pictures
from psxpictures import lgp, there
from psxsound import Disc, ROOT

CONFIG = os.path.join(ROOT, 'native', 'config', 'japanese', 'words.csv')
LETTERS = 1302                                     # as many as the width table has
CELL, ACROSS, SIDE = 24, 42, 1024
WHERE = {'SLPS_010.57': 0x80010000 - 2048, 'BATTLE': 0x800A0000, 'MINI': 0x800A0000, 'MENU': 0x801D0000}
ORDER = ('MENU/ITEMMENU.MNU', 0x801D37B8, 640)
PAGES = [('MENU/NAMEMENU.MNU', 0x801D8EEC + 92 * i, 90) for i in range(3)] + [('MENU/NAMEMENU.MNU', 0x801D8EAC, 24)]
RACERS = ('MINI/CHOCOBO.BIN', 0x800B2F20, 264)


def die(s):
    sys.exit('japanese: ' + s)


class Programs:
    """The programs of the disc, unpacked, by the addresses they run at."""
    def __init__(self, disc):
        self.disc, self.files = disc, {}

    def read(self, name, at, n=None):
        if name not in self.files:
            d = self.disc.read(name)
            k = d.find(b'\x1f\x8b\x08', 0, 16)
            self.files[name] = zlib.decompressobj(31).decompress(d[k:]) if k >= 0 else d
        d, at = self.files[name], at - WHERE[name.split('/')[0]]
        if not 0 <= at < len(d):
            die('%s has nothing at %X' % (name, at))
        return d[at:at + n] if n else d[at:d.index(b'\xff', at) + 1]


def entries(d):
    """The packed parts of WINDOW.BIN or KERNEL.BIN."""
    out, at = [], 0
    while at + 6 <= len(d):
        size, plain, kind = struct.unpack_from('<3H', d, at)
        if not size or kind == 0xFFFF:
            break
        out.append((kind, zlib.decompressobj(31).decompress(d[at + 6:at + 6 + size])))
        at += 6 + size
    return out


def scenes(d):
    out = []
    for block in range(0, len(d), 0x2000):
        for x in struct.unpack_from('<16I', d, block):
            if x != 0xFFFFFFFF:
                out.append(zlib.decompressobj(31).decompress(d[block + x * 4:block + 0x2000]))
    return out


# ---- the font ------------------------------------------------------------------------------------------------
def sheet(d):
    """a picture of 4 bits a dot: its width and its dots"""
    p = 8 + struct.unpack_from('<I', d, 8)[0]
    w, h = struct.unpack_from('<2H', d, p + 8)
    return w * 4, bytes(v for b in d[p + 12:p + 12 + w * 2 * h] for v in (b & 15, b >> 4))


def cells(one, two):
    """the letters in the order of the width table, 12 x 12 dots of 0 to 3 each. Two lie on each sheet at
    one place, in the lower and the upper two bits"""
    parts = ((one, 0, 0, 231), (one, 0, 11, 210), (one, 2, 0, 231), (one, 2, 11, 210), (two, 0, 0, 210), (two, 2, 0, 210))
    for (width, dots), shift, row, n in parts:
        for i in range(n):
            x, y = i % 21 * 12, (row + i // 21) * 12
            lines = [dots[(y + j) * width + x:(y + j) * width + x + 12] for j in range(12)]
            yield [[v >> shift & 3 for v in l.ljust(12, b'\0')] for l in lines]


def twice(c):
    """a letter twice as large: a corner between two dots that are alike is filled in with them"""
    at = lambda x, y: c[y][x] if 0 <= x < 12 and 0 <= y < 12 else 0
    out = [[0] * CELL for _ in range(CELL)]
    for y in range(12):
        for x in range(12):
            e, up, down, left, right = at(x, y), at(x, y - 1), at(x, y + 1), at(x - 1, y), at(x + 1, y)
            q = [e] * 4
            if up != down and left != right:
                q = [left if left == up else e, right if right == up else e,
                     left if left == down else e, right if right == down else e]
            out[2 * y][2 * x:2 * x + 2], out[2 * y + 1][2 * x:2 * x + 2] = q[:2], q[2:]
    return out


def font(window, like):
    parts = entries(window)
    if len(parts) != 4 or len(parts[3][1]) < LETTERS:
        die('WINDOW.BIN is not the one of the Japanese release')
    dots = bytearray(SIDE * SIDE)
    n = 0
    for n, c in enumerate(cells(sheet(parts[1][1]), sheet(parts[2][1])), 1):
        x, y = (n - 1) % ACROSS * CELL, (n - 1) // ACROSS * CELL
        for j, line in enumerate(twice(c)):
            dots[(y + j) * SIDE + x:(y + j) * SIDE + x + CELL] = bytes(line)
    if n != LETTERS:
        die('%d letters, not %d' % (n, LETTERS))
    head = list(struct.unpack_from('<59I', like))
    head[15:17] = SIDE, SIDE
    colours = like[236:236 + 4 * head[22]]
    return struct.pack('<59I', *head) + colours + bytes(dots), parts[3][1][:LETTERS]


# ---- the texts -----------------------------------------------------------------------------------------------
def kernel(d):
    out = [t for kind, t in entries(d) if kind == 9]
    if len(out) != 18:
        die('KERNEL.BIN has %d sections of texts' % len(out))
    return b''.join(struct.pack('<I', len(t)) + t for t in out)


SCRIPTS, NAMES, ATTACKS = 0xE80, 0x298, 0x880      # places in a scene


def said(scene):
    """the texts in the scripts of the scene's three enemies, by enemy and script: the place in the scripts, the text"""
    out = {}
    for enemy in range(3):
        own = struct.unpack_from('<H', scene, SCRIPTS + 2 * enemy)[0]
        if own == 0xFFFF:
            continue
        for number, first in enumerate(struct.unpack_from('<16H', scene, SCRIPTS + own)):
            if first == 0xFFFF:
                continue
            p, here = SCRIPTS + own + first, []
            while p < len(scene) and scene[p] != 0x73:
                c = scene[p]
                p += 1
                if c == 0x93:
                    e = scene.index(b'\xff', p) + 1
                    here.append((p - SCRIPTS, scene[p:e]))
                    p = e
                elif c == 0xA0:
                    p = scene.index(b'\0', p + 1) + 1
                else:
                    p += {0x60: 1, 0x61: 2, 0x62: 3, 0x70: 2, 0x71: 2, 0x72: 2}.get(c, 2 if c < 4 or 0x10 <= c < 0x14 else 0)
            out[enemy, number] = here
    return out


# Where the English needs two messages for one of the Japanese, that one stays for both. By the scene and how many
# messages the script has here and there: which Japanese one goes with each
SPLIT = {(8, 7): {81: (0, 1, 2, 3, 4, 5, 5, 6), 229: (0, 1, 2, 2, 3, 4, 5, 6), 230: (0, 1, 2, 2, 3, 4, 5, 6), 234: (0, 1, 2, 2, 3, 4, 5, 6)},
         (2, 1): dict.fromkeys((134, 214, 228), (0, 0)), (3, 2): dict.fromkeys((232, 233), (0, 0, 1))}


def pack(head, texts):
    """how many; for each its head and the place of its text; the texts"""
    size = 4 + sum(len(h) + 4 for h in head)
    out, body, seen = [struct.pack('<I', len(head))], bytearray(), {}
    for h, t in zip(head, texts):
        if t not in seen:
            seen[t] = size + len(body)
            body += t
        out.append(h + struct.pack('<I', seen[t]))
    return b''.join(out) + bytes(body)


def battle(pc, ja):
    names, heads, texts = [], [], []
    three = lambda s: b''.join(s[NAMES + 184 * i:NAMES + 184 * i + 32] for i in range(3)) + s[ATTACKS:ATTACKS + 1024]
    for scene, (p, j) in enumerate(zip(pc, ja)):
        names.append(three(j))
        other = said(j)
        for key, own in said(p).items():
            texts_ = [t for _, t in other.get(key, [])]
            pairs = range(len(own)) if len(own) == len(texts_) else SPLIT.get((len(own), len(texts_)), {}).get(scene)
            if pairs is None:
                die('scene %d: the enemies say %d things on the PC and %d in Japanese' % (scene, len(own), len(texts_)))
            for (at, _), i in zip(own, pairs):
                heads.append(struct.pack('<HH', scene, at))
                texts.append(texts_[i])
    order = sorted(range(len(heads)), key=lambda i: struct.unpack('<HH', heads[i]))
    return b''.join(names), pack([heads[i] for i in order], [texts[i] for i in order])


def racers(programs):
    """The names of the racers. The PC has 45; the Japanese release puts them together from halves, which are in three
    lists of eleven: of three and three letters, of two and four, of four and two. 45 of those, each half in turn."""
    d = programs.read(*RACERS)
    half = lambda kind, i: d[88 * kind + 8 * i:88 * kind + 8 * i + 6]
    for n in range(45):
        kind, i = n % 3, n // 3
        cut = (3, 2, 4)[kind]
        yield 0x96E318 + 7 * n, half(kind, i % 11)[:cut] + half(kind, (i * 4 + 5 + i // 11) % 11)[cut:] + b'\xff'


def names(ours, theirs):
    """The names in the records a new game begins with."""
    out = [(a[132 * i + 16:132 * i + 28], b[132 * i + 16:132 * i + 28]) for a, b in [(ours, theirs)] for i in range(9)]
    out = [(a, b) for a, b in out if a[0] != 0xFF and b[0] != 0xFF]
    return struct.pack('<I', len(out)) + b''.join(a + b for a, b in out)


def characters():
    out = sorted((ord(c), int.from_bytes(code, 'big')) for c, code in CODE.items())
    return struct.pack('<I', len(out)) + b''.join(struct.pack('<HH', *x) for x in out)


def places(text):
    """a text as numbers of letters in the font"""
    out, page = [], 0
    for b in letters(text, False):
        if 0xFA <= b <= 0xFE and not page:
            page = b
        else:
            out.append(b + {0: 0, 0xFA: 231, 0xFB: 441, 0xFC: 672, 0xFD: 882, 0xFE: 1092}[page])
            page = 0
    return out


def words(programs):
    heads, texts = map(list, zip(*((struct.pack('<I', a), t) for a, t in racers(programs))))
    for row in csv.DictReader(open(CONFIG, encoding='utf-8')):
        if row['file']:
            t = programs.read(row['file'], int(row['japanese'], 16))
            t = t[:-1].rstrip(letters(' ', False)) + b'\xff'
        else:
            t = letters(row['japanese'])
        heads.append(struct.pack('<I', int(row['pc'], 16)))
        texts.append(t)
    return pack(heads, texts)


def main():
    a = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    a.add_argument('--pc', required=True)
    a.add_argument('--discs', default=os.path.join(ROOT, 'reference', 'psx'))
    a.add_argument('--out', default=os.path.join(ROOT, 'build', 'native', 'data', 'ja'))
    a = a.parse_args()
    image = None
    for folder, _, files in sorted(os.walk(a.discs, followlinks=True)):
        for f in sorted(files):
            if f.lower().endswith('.bin') and not image:
                d = Disc(os.path.join(folder, f))
                image = d if 'SLPS_010.57' in d.files else None
    if not image:
        print('japanese: no Japanese disc in %s: the port will have English alone' % a.discs)
        return
    pc = lambda *names: open(there(a.pc, *names), 'rb').read()
    programs = Programs(image)
    made = {}
    made['font.tex'], made['widths.bin'] = font(image.read('INIT/WINDOW.BIN'), lgp(there(a.pc, 'menu', 'menu_us.lgp'))['usfont_a_h.tex'])
    made['kernel.bin'] = kernel(image.read('INIT/KERNEL.BIN'))
    made['scenes.bin'], made['lines.bin'] = battle(scenes(pc('battle', 'scene.bin')), scenes(image.read('BATTLE/SCENE.BIN')))
    made['words.bin'] = words(programs)
    made['tables.bin'] = b''.join(programs.read(*t) for t in [ORDER] + PAGES)
    records = lambda d: entries(d)[3][1]                # section 3: the characters of a new game
    made['names.bin'] = names(records(pc('kernel', 'kernel.bin')), records(image.read('INIT/KERNEL.BIN')))
    made['letters.bin'] = characters()
    fort = lgp(there(a.pc, 'minigame', 'condor.lgp'))
    for name, d in pictures(image, fort, made['font.tex'][-SIDE * SIDE:], made['widths.bin'], places).items():
        made[os.path.join('pic', name)] = d
    os.makedirs(os.path.join(a.out, 'pic'), exist_ok=True)
    for name, d in made.items():
        with open(os.path.join(a.out, name), 'wb') as f:
            f.write(d)
    print('japanese: ' + ', '.join('%s %d' % (n, len(d)) for n, d in made.items() if 'pic' not in n) + ', %d pictures' % sum('pic' in n for n in made))


if __name__ == '__main__':
    main()
