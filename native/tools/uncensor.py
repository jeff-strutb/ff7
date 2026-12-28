#!/usr/bin/env python3
"""Makes the two English scripts of the PC release's fields and world map. Both have its slips of spelling and grammar
corrected (native/config/script/corrected.txt); "Restored", the one in the fields themselves, also has back what the
release censored (native/config/script/uncensored.txt), and "English" is what the same messages say without that.
Puts back too the darkening background tiles that two fields lost, and Vincent's own moves where he was given Cloud's.

    uncensor.py --pc DATA --psx DISC1 --out DIR [--check]

DATA   the PC game's data folder (field/flevel.lgp, wm/world_us.lgp)
DISC1  the USA PlayStation disc 1 (.bin, 2352 bytes a sector), for messages taken over whole
DIR    gets field/flevel.lgp and wm/world_us.lgp: the PC's files with those messages changed; and field/english.bin:
       "ENG1", the number of messages, for each its field (its place in the archive's maplist; FFFF the world map), its
       number there and the place of its text in the file (2, 2 and 4 bytes, in this order); the texts, each up to FF

Fails if a row of a list no longer fits, or a changed line is wider than the window it is shown in.
--check changes nothing and lists the messages before and after."""
import argparse, os, re, struct, sys
from concurrent.futures import ProcessPoolExecutor

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LISTS = [os.path.join(HERE, 'config/script', f) for f in ('corrected.txt', 'uncensored.txt')]      # in this order
WORLD = 0xFFFF
MARGIN = 10             # what the game's own messages leave at least beside a line
SPECIAL = {'…': 0xA9, '“': 0xB2, '”': 0xB3}
# bytes of each field script instruction (its own byte included)
SIZES = [1,3,3,3,3,3,3,2,2,15,6,6,1,1,2,0,2,3,2,3,6,7,8,9,8,9,1,1,1,1,1,1, 11,2,5,3,3,9,2,2,0,1,2,2,5,7,2,10,4,4,4,2,2,4,5,8,6,6,6,4,1,1,1,1,
         3,5,6,2,1,5,1,5,7,4,2,2,1,5,1,5,10,6,4,2,2,3,7,7,5,5,5,7,8,10,8,1, 10,2,5,6,6,1,9,1,9,2,7,9,1,4,3,6,4,2,3,4,4,8,4,5,4,5,3,3,3,3,2,3,
         4,5,4,4,4,4,5,4,5,4,5,4,5,4,5,4,5,4,5,4,5,3,3,3,3,3,4,5,6,7,7,11, 2,2,3,3,2,11,9,9,6,6,2,4,1,6,3,3,5,5,4,3,6,6,2,4,5,4,3,5,5,4,1,2,
         11,8,15,12,1,3,3,2,2,2,4,3,3,3,2,2,13,2,2,16,10,10,4,4,3,1,15,2,4,1,1,11, 4,4,3,3,3,5,5,5,7,10,10,5,5,8,8,11,2,5,14,2,2,2,2,4,2,1,3,2,2,6,3,1]
# The PC's model list names Cloud's standing, walking and running for Vincent in these fields; every other field, and
# the PlayStation's VINCENT.BCX in all of them, has his own. Cloud's skeleton has other bones, so his arms and cape twist.
VINCENT_FIELDS = 'ancnt1', 'ancnt4', 'sea', 'sininb32', 'sky'
VINCENT_MOVES = (b'ACFE', b'AFDF'), (b'AAFF', b'AFEA'), (b'AAGA', b'AFEB')
SPECIAL_OPS = {0xF5: 1, 0xF6: 1, 0xF7: 2, 0xF8: 2, 0xFB: 1, 0xFC: 1, 0xFD: 2}


def die(s):
    sys.exit('uncensor: ' + s)


def code(s):
    """text in the game's letters; {in hex} what is no letter"""
    out = b''
    for i, part in enumerate(re.split(r'\{([0-9A-F]+)\}', s)):
        out += bytes.fromhex(part) if i & 1 else bytes(SPECIAL[c] if c in SPECIAL else ord(c) - 0x20 for c in part)
    return out


def find(folder, *path):
    """a file under folder, in whatever case its parts are"""
    for p in path:
        m = [e for e in os.listdir(folder) if e.lower() == p]
        if not m:
            die('no %s in %s' % ('/'.join(path), folder))
        folder = os.path.join(folder, m[0])
    return folder


def unpack(b, at=0):
    """LZS: the packed length, then eight items behind each byte of flags"""
    n = struct.unpack_from('<I', b, at)[0]
    i, end, out = at + 4, at + 4 + n, bytearray()
    while i < end:
        flags = b[i]
        i += 1
        for k in range(8):
            if i >= end:
                break
            if flags >> k & 1:
                out.append(b[i])
                i += 1
                continue
            lo, hi = b[i], b[i + 1]
            i += 2
            back = (len(out) - 18 - (lo | (hi & 0xF0) << 4)) & 0xFFF or 4096
            for _ in range((hi & 15) + 3):
                out.append(out[-back] if back <= len(out) else 0)
    return bytes(out)


def pack(d):
    """LZS with the same window and lengths"""
    out, i, n, seen = bytearray(4), 0, len(d), {}
    while i < n:
        flags, items = 0, bytearray()
        for k in range(8):
            if i >= n:
                break
            best = where = 0
            for p in reversed(seen.get(d[i:i + 3], ())[-24:]):
                if i - p > 4095:
                    break
                m = 3
                while m < 18 and i + m < n and d[p + m] == d[i + m]:
                    m += 1
                if m > best:
                    best, where = m, p
                    if m == 18:
                        break
            if best >= 3:
                at = (where - 18) & 0xFFF
                items += bytes((at & 0xFF, at >> 4 & 0xF0 | best - 3))
            else:
                best = 1
                flags |= 1 << k
                items.append(d[i])
            for p in range(i, i + best):
                seen.setdefault(d[p:p + 3], []).append(p)
            i += best
        out.append(flags)
        out += items
    struct.pack_into('<I', out, 0, len(out) - 4)
    return bytes(out)


def packed(d):
    b = pack(d)
    if unpack(b) != d:
        raise ValueError('packing went wrong')
    return b


def text_end(b, at):
    while b[at] != 0xFF:
        at += (4 if b[at + 1] == 0xDD else 2) if b[at] == 0xFE else 1
    return at


def texts_of(s, so):
    n = struct.unpack_from('<H', s, so)[0]
    return [s[so + o:text_end(s, so + o)] for o in struct.unpack_from('<%dH' % n, s, so + 2)]


def with_texts(s, new):
    """a field's script section with some messages changed ({number: bytes})"""
    so, songs = struct.unpack_from('<H', s, 4)[0], struct.unpack_from('<H', s, 6)[0]
    table = 32 + 8 * s[2]
    at = list(struct.unpack_from('<%dI' % songs, s, table))
    n = struct.unpack_from('<H', s, so)[0]
    offs = struct.unpack_from('<%dH' % n, s, so + 2)
    # some fields have numbers for more messages than there are: those point into what lies behind the
    # texts, the songs, and move with it
    first = min([a for a in at if a > so] or [len(s)])
    body, place, where = bytearray(struct.pack('<H', n) + bytes(2 * n)), {}, []
    for i, o in enumerate(offs):
        if so + o >= first:
            where.append(None)
            continue
        t = new.get(i, s[so + o:text_end(s, so + o)])
        if t not in place:
            place[t] = len(body)
            body += t + b'\xff'
        where.append(place[t])
    move = so + len(body) - first
    body += bytes(-move % 4)                # the songs keep their place in a word
    move += -move % 4
    where = [o + move if w is None else w for o, w in zip(offs, where)]
    if max(where) > 0xFFFF:
        die('a field has too much text')
    struct.pack_into('<%dH' % n, body, 2, *where)
    head = bytearray(s[:so])
    struct.pack_into('<%dI' % songs, head, table, *[a + move if a >= first else a for a in at])
    return bytes(head) + bytes(body) + s[first:]


def widths(pc):
    """the font's widths: the last part of window.bin, for the first page of letters"""
    import zlib
    b, i, w = open(find(pc, 'kernel', 'window.bin'), 'rb').read(), 0, b''
    while i + 6 < len(b):
        n = struct.unpack_from('<H', b, i)[0]
        if not n:
            break
        w = zlib.decompress(b[i + 6:i + 6 + n], 31)
        i += 6 + n
    return w


def lines_of(t, w):
    """(width, text) of each line, names as nine letters"""
    out, x, i, start = [], 0, 0, 0
    while i <= len(t):
        c = t[i] if i < len(t) else 0xE7
        if c in (0xE7, 0xE8):
            out.append((x, t[start:i]))
            x, start = 0, i + 1
        elif c == 0xFE:
            i += 3 if t[i + 1] == 0xDD else 1
        elif 0xEA <= c <= 0xF5:
            x += 9 * 8
        elif c == 0xE0:
            x += 10 * 3
        elif c == 0xE1:
            x += 4 * 3
        elif c < 0xE0:
            x += (w[c] & 31) + (w[c] >> 5)
        i += 1
    return out


def windows(s):
    """{message: the narrowest window it is shown in}"""
    n, so = s[2], struct.unpack_from('<H', s, 4)[0]
    base = 32 + 8 * n + 4 * struct.unpack_from('<H', s, 6)[0]
    starts = sorted({x for x in struct.unpack_from('<%dH' % (32 * n), s, base)} | {so})
    out = {}
    for a, z in zip(starts, starts[1:]):
        size, i = {}, a
        while i < z:
            op = s[i]
            if op in (0x50, 0x2F):
                size[s[i + 1]] = struct.unpack_from('<H', s, i + 6)[0]
            elif op == 0x40 and s[i + 1] in size:
                out[s[i + 2]] = min(out.get(s[i + 2], 999), size[s[i + 1]])
            elif op == 0x48 and s[i + 2] in size:
                out[s[i + 3]] = min(out.get(s[i + 3], 999), size[s[i + 2]])
            i += 2 + SPECIAL_OPS.get(s[i + 1], 0) if op == 0x0F else max(3, s[i + 1]) if op == 0x28 else SIZES[op]
    return out


def readable(t):
    back = {v: k for k, v in SPECIAL.items()}
    return ''.join(back.get(c) or (chr(c + 32) if c < 0x5F else ' / ' if c in (0xE7, 0xE8) else '.') for c in t)


class Disc:
    """files of a MODE2/2352 disc"""
    def __init__(self, path):
        self.f = open(path, 'rb')
        root = self.data(16, 2048)
        self.dirs = {'': struct.unpack_from('<I', root, 158)[0:1] + struct.unpack_from('<I', root, 166)[0:1]}

    def data(self, lba, size):
        out = b''
        for i in range((size + 2047) // 2048):
            self.f.seek((lba + i) * 2352 + 24)
            out += self.f.read(2048)
        return out[:size]

    def file(self, path):
        lba, size = self.dirs['']
        for part in path.split('/'):
            d, i, hit = self.data(lba, size), 0, None
            while i < len(d):
                if not d[i]:
                    i = (i // 2048 + 1) * 2048
                    continue
                name = d[i + 33:i + 33 + d[i + 32]].split(b';')[0].decode('latin1')
                if name == part:
                    hit = struct.unpack_from('<I', d, i + 2)[0], struct.unpack_from('<I', d, i + 10)[0]
                i += d[i]
            if not hit:
                die('the disc has no ' + path)
            lba, size = hit
        return self.data(lba, size)


def usa_texts(disc, field):
    d = unpack(disc.file('FIELD/%s.DAT' % field.upper()))
    p = struct.unpack_from('<7I', d, 0)
    s = d[28:28 + p[1] - p[0]]
    return texts_of(s, struct.unpack_from('<H', s, 4)[0])


# The PC release has no drawing that darkens: in these two fields it gave the tiles that do a white
# palette of its own, made their pixels for that, and in the second field moved them away and put the
# last of them on a page of solid tiles. The disc still has what they were.
DARK_TILES = ('lastmap', 'md_e1')


def disc_pixels(mim):
    """how to read a field's pictures: a function of the page's place, its bits and a pixel's place; the palettes"""
    size, _, _, _, count = struct.unpack_from('<I4H', mim, 0)
    colours, parts, at = struct.unpack_from('<%dH' % (256 * count), mim, 12), [], size
    while at + 12 <= len(mim):
        n, x, y, w, h = struct.unpack_from('<I4H', mim, at)
        if n < 12:
            break
        parts.append((x, y, w, h, at + 12))
        at += n

    def row(x, y, four, u, v):
        for px, py, w, h, at in parts:
            if px <= x + u // (4 if four else 2) < px + w and py <= y + v < py + h:
                at += ((y + v - py) * w + x - px) * 2
                if four:
                    return bytes(k for b in mim[at + u // 2:at + u // 2 + 8] for k in (b & 15, b >> 4))
                return mim[at + u:at + u + 16]
        die('a tile outside its picture')
    return row, colours


def with_dark_tiles(d, disc, name):
    """the field with its darkening tiles back as they were, and marked as such (kind 2)"""
    d = bytearray(d)
    at = struct.unpack_from('<9I', d, 6)[8]
    q = d.index(b'BACK', at) + 4
    q += 10 + 52 * struct.unpack_from('<H', d, q + 4)[0] + 2
    count = struct.unpack_from('<H', d, q + 5)[0]
    q += 27
    pages, p = {}, d.index(b'TEXTURE', q + 52 * count) + 7
    for i in range(42):                         # a page: is it used; then its tiles' size, its depth, the pixels
        used, _, depth = struct.unpack_from('<3H', d, p) if p + 6 <= len(d) else (0, 0, 0)
        p += 2
        if used:
            pages[i] = p + 4
            p += 4 + 65536 * depth
    t = unpack(disc.file('FIELD/%s.DAT' % name.upper()))
    row, colours = disc_pixels(unpack(disc.file('FIELD/%s.MIM' % name.upper())))
    p = struct.unpack_from('<7I', t, 0)
    t = t[28 + p[2] - p[0]:]
    first, end = struct.unpack_from('<2I', t, 8)
    if d[q - 27] != 1 or (end - first) // 14 != count:
        die('the tiles of %s are not those of the disc' % name)
    struct.pack_into('<H', d, q - 26 + 12, 26)  # the script's changes of the palettes go to all pages of mixed tiles
    done = {}
    for i in range(count):
        x, y, u, v, clut, page, _, group, _ = struct.unpack_from('<hhBBHHHBB', t, first + 14 * i)
        if not group & 0x80 or page >> 5 & 3 != 2:
            continue
        z, pal = q + 52 * i, (clut >> 6 & 511) - 480
        c = colours[256 * pal:256 * pal + 256]
        black = [k for k in range(256) if not c[k]]     # as MapBlackPaletteIndex: these are left out, by index 0
        place = (page & 15) * 64, (page >> 4 & 1) * 256, not page >> 7 & 3
        pixels = [bytes(0 if k in black else black[0] if not k and black else k for k in row(*place, u, v + r))
                  for r in range(16)]
        struct.pack_into('<hh', d, z, x, y)
        struct.pack_into('<H', d, z + 20, pal)
        d[z + 28] = 2
        to = struct.unpack_from('<H', d, z + 32)[0]
        if to > 25:                             # past the pages of mixed tiles: the same pixels stand on one of them
            same = done.get(b''.join(pixels))
            if same is None:
                die('%s has a tile without a page' % name)
            d[z + 12:z + 16], d[z + 32:z + 34], d[z + 40:z + 48] = same
            continue
        px, py = struct.unpack_from('<2H', d, z + 12)
        for r in range(16):
            o = pages[to] + (py + r) * 256 + px
            d[o:o + 16] = pixels[r]
        done.setdefault(b''.join(pixels), (d[z + 12:z + 16], d[z + 32:z + 34], d[z + 40:z + 48]))
    return bytes(d)


def with_vincents_moves(d, name):
    """the field with Vincent's own first three moves: the names are as long as Cloud's, so nothing shifts"""
    d = bytearray(d)
    m = struct.unpack_from('<I', d, 14)[0] + 4
    q = m + 6
    for _ in range(struct.unpack_from('<H', d, m + 2)[0]):
        n = struct.unpack_from('<H', d, q)[0]
        his, q = d[q + 2:q + 2 + n].endswith(b'main_vincent.char'), q + 4 + n
        moves, q = struct.unpack_from('<H', d, q + 12)[0], q + 44
        for i in range(moves):
            if his and i < 3:
                if d[q + 2:q + 6].upper() != VINCENT_MOVES[i][0]:
                    die('Vincent in %s does not have the moves of Cloud' % name)
                d[q + 2:q + 6] = VINCENT_MOVES[i][1]
            q += 4 + struct.unpack_from('<H', d, q)[0]
    return bytes(d)


def rows(path):
    space = lambda x: re.sub('^_|_$', ' ', x)
    for l in open(path, encoding='utf-8'):
        if l.strip() and not l.startswith('# ') and l.strip() != '#':
            a, b, where = l.rstrip('\n').split(' | ') if ' | | ' not in l else (l.split(' | | ')[0], '', l.rstrip('\n').split(' | | ')[1])
            for m in where.split():
                f, i = m.split('#')
                yield space(a), space(b), f, int(i)


def change(f, texts, lists, room, w, disc):
    """a field's messages by the two lists: {number: restored}, {number: English, where it differs}, what is too wide"""
    new, english, wide = {}, {}, []
    for k, todo in enumerate(lists):
        for x, y, _, i in todo:
            t = new.get(i, texts[i])
            if k:
                english.setdefault(i, t)
            if x == 'usa':
                t = usa_texts(disc, f)[i]
            elif code(x) not in t:
                die('%s#%d has no "%s"' % (f, i, x))
            else:
                t = t.replace(code(x), code(y))
            new[i] = t
    english = {i: t for i, t in english.items() if t != new[i]}
    for i, t in [*new.items(), *english.items()]:
        old = max(l[0] for l in lines_of(texts[i], w))
        for x, l in lines_of(t, w):
            if x > room.get(i, 999) - MARGIN and x > old:
                wide.append('%s#%d: a line of %d in a window of %d: %s' % (f, i, x, room[i], readable(l)))
    return new, english, wide


def field(name, data, lists, w, psx, check):
    """a field's file as it will be, and what change() says of its messages with their old texts"""
    d, disc, said = unpack(data), Disc(psx), None
    if name in DARK_TILES:
        d = with_dark_tiles(d, disc, name)
    if name in VINCENT_FIELDS:
        d = with_vincents_moves(d, name)
    if any(lists):
        sec = list(struct.unpack_from('<9I', d, 6))
        n = struct.unpack_from('<I', d, sec[0])[0]
        s = d[sec[0] + 4:sec[0] + 4 + n]
        texts = texts_of(s, struct.unpack_from('<H', s, 4)[0])
        said = change(name, texts, lists, windows(s), w, disc) + (texts,)
        new = with_texts(s, said[0])
        move = len(new) - n
        d = d[:6] + struct.pack('<9I', sec[0], *[x + move for x in sec[1:]]) + d[42:sec[0]] + \
            struct.pack('<I', len(new)) + new + d[sec[0] + 4 + n:]
    return data if check else packed(d), said


def english_file(messages):
    """[(field, message, text)] as the game reads them"""
    messages = sorted(messages)
    out, place = bytearray(b'ENG1' + struct.pack('<I', len(messages)) + bytes(8 * len(messages))), {}
    for k, (f, i, t) in enumerate(messages):
        if t not in place:
            place[t] = len(out)
            out += t + b'\xff'
        struct.pack_into('<HHI', out, 8 + 8 * k, f, i, place[t])
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pc', required=True)
    ap.add_argument('--psx', required=True)
    ap.add_argument('--out')
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args()
    if not a.check and not a.out:
        die('--out or --check')
    todo, w, wide, changed, english = {}, widths(a.pc), 0, 0, []
    for k, path in enumerate(LISTS):
        for r in rows(path):
            todo.setdefault(r[2], ([], []))[k].append(r)

    def note(f, number, said):
        nonlocal wide, changed
        new, plain, lines, texts = said
        changed += len(new)
        wide += len(lines)
        for l in lines:
            print('uncensor: ' + l)
        english.extend((number, i, t) for i, t in plain.items())
        if a.check:
            for i, t in new.items():
                print('%s#%d\n    %s\n    %s' % (f, i, readable(texts[i]), readable(t)))
                if i in plain:
                    print('    ' + readable(plain[i]))

    # the field archive: the changed ones are packed anew, and what follows them moves
    src = find(a.pc, 'field', 'flevel.lgp')
    b = open(src, 'rb').read()
    count = struct.unpack_from('<I', b, 12)[0]
    toc = []
    for i in range(count):
        e = 16 + 27 * i
        toc.append([b[e:e + 20].split(b'\0')[0].decode('latin1').lower(), e, struct.unpack_from('<I', b, e + 20)[0]])
    maps = next(o for n, _, o in toc if n == 'maplist') + 24
    maps = [b[maps + 2 + 32 * i:maps + 34 + 32 * i].split(b'\0')[0].decode('latin1').lower()
            for i in range(struct.unpack_from('<H', b, maps)[0])]
    out, at = bytearray(), 0
    head = bytearray(b)
    parts, entry, pool = [], {o: e + 20 for _, e, o in toc}, ProcessPoolExecutor(min(6, os.cpu_count() or 1))
    for name, e, o in sorted(toc, key=lambda t: t[2]):
        size = struct.unpack_from('<I', b, o + 20)[0]
        data = b[o + 24:o + 24 + size]
        if name in todo or name in DARK_TILES + VINCENT_FIELDS:
            data = pool.submit(field, name, data, todo.pop(name, ()), w, a.psx, a.check)
        parts.append((name, o, data, size))
    for name, o, data, size in parts:
        if not isinstance(data, bytes):
            data, said = data.result()
            if said:
                note(name, maps.index(name), said)
        out += b[at:o]
        struct.pack_into('<I', head, entry[o], len(out))
        out += b[o:o + 20] + struct.pack('<I', len(data)) + data
        at = o + 24 + size
    out += b[at:]
    first = min(t[2] for t in toc)
    out[:first] = head[:first]

    # the world map's messages: one file of the archive, which stays as long as it is
    src = find(a.pc, 'wm', 'world_us.lgp')
    world = bytearray(open(src, 'rb').read())
    for i in range(struct.unpack_from('<I', world, 12)[0]):
        e = 16 + 27 * i
        if world[e:e + 20].split(b'\0')[0].lower() == b'mes' and 'world' in todo:
            o = struct.unpack_from('<I', world, e + 20)[0]
            size = struct.unpack_from('<I', world, o + 20)[0]
            m = bytes(world[o + 24:o + 24 + size])
            t = texts_of(m, 0)
            said = change('world', t, todo.pop('world'), {}, w, None)
            note('world', WORLD, said + (t,))
            # a message in its place, or behind the last when it would grow past the next: the file has room there
            offs = struct.unpack_from('<%dH' % len(t), m, 2)
            free = max(q + len(x) + 1 for q, x in zip(offs, t))
            for i, x in sorted(said[0].items()):
                to = offs[i]
                if len(x) + 1 > min([q for q in offs if q > to] or [free]) - to:
                    to, free = free, free + len(x) + 1
                    if free > size:
                        die('world#%d has no room' % i)
                    struct.pack_into('<H', world, o + 24 + 2 + 2 * i, to)
                world[o + 24 + to:o + 24 + to + len(x) + 1] = x + b'\xff'
    if todo:
        die('no such field: ' + ' '.join(todo))
    if wide:
        die('%d lines are too wide' % wide)
    if not a.check:
        for p, d in (('field/flevel.lgp', out), ('wm/world_us.lgp', world), ('field/english.bin', english_file(english))):
            p = os.path.join(a.out, p)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, 'wb') as f:
                f.write(d)
    print('uncensor: %d messages, %d of them otherwise in English' % (changed, len(english)))


if __name__ == '__main__':
    main()
