"""japanese_pictures.py: the pictures with words in them, from the Japanese International disc, laid out like the PC's.

japanese.py calls pictures(); each picture goes to ja/pic under the name of the PC's file it stands in for. The PC has the
sheets of Fort Condor twice as large, too, in quarters (a to d); those are made here from the disc's dots."""
import struct
from psxpictures import tex
from psxsound import unpack

FORT, HELP, SNOW = 'MINI/CONDOR3.LZS', 'MINI/CONDOR4.LZS', 'MINI/TIM2.LZS'
MESSAGES, NAMES, NOTES, CURSORS = 118948, 151780, 217444, 52708      # where the pictures of the fort are in its file
RESULTS = 81584
SIGNS = {10112: 'ea_k', 14272: 'eb_k', 18432: 'ec_k', 22592: 'eg_k', 26752: 'eita_k'}
# from the disc's sheet of cursors into the PC's: left, top, width, height, new left, new top. The PC has the orders of the
# units twice, the second time in small letters, which the disc does not have.
ORDERS = [(144, 0, 40, 84, 144, 0), (192, 0, 64, 96, 192, 0),
          (144, 4, 32, 12, 0, 196), (144, 20, 32, 12, 32, 196), (144, 52, 32, 12, 64, 196),
          (144, 36, 32, 12, 32, 212), (144, 68, 32, 12, 64, 212)]
WHITE, YELLOW = 1, 2                                           # the orders are white on the disc
SIDE = 256


def tim(d, at):
    """dots (a byte each), width, height and colours of the picture there"""
    kind = struct.unpack_from('<I', d, at + 4)[0]
    size, _, _, across, down = struct.unpack_from('<IHHHH', d, at + 8)
    colours = struct.unpack_from('<%dH' % (across * down), d, at + 20)
    at += 8 + size
    w, h = struct.unpack_from('<HH', d, at + 8)
    dots = d[at + 12:at + 12 + w * 2 * h]
    if kind & 7 == 0:
        dots = bytes(v for b in dots for v in (b & 15, b >> 4))
    return dots, w * (4 if kind & 7 == 0 else 2), h, colours


def larger(dots, w, h):
    """twice as large, with the steps of slanting lines filled in"""
    out = bytearray(4 * w * h)
    for y in range(h):
        for x in range(w):
            i = y * w + x
            e = dots[i]
            b, g = dots[i - w] if y else e, dots[i + w] if y < h - 1 else e
            l, r = dots[i - 1] if x else e, dots[i + 1] if x < w - 1 else e
            q = [e] * 4
            if b != g and l != r:
                q = [l if l == b else e, r if b == r else e, l if l == g else e, r if g == r else e]
            j = 4 * w * y + 2 * x
            out[j:j + 2], out[j + 2 * w:j + 2 * w + 2] = q[:2], q[2:]
    return bytes(out)


def part(dots, w, x, y, width, height):
    return b''.join(dots[(y + i) * w + x:][:width] for i in range(height))


def paste(out, w, piece, width, x, y):
    for i in range(len(piece) // width):
        out[(y + i) * w + x:(y + i) * w + x + width] = piece[i * width:(i + 1) * width]


def split(b):
    """head and colours, dots, of a texture file of the PC"""
    at = 236 + 4 * struct.unpack_from('<I', b, 4 * 22)[0]
    return b[:at], bytearray(b[at:at + SIDE * SIDE]), b[at + SIDE * SIDE:]


def quarters(name, dots, make):
    dots = larger(dots, SIDE, SIDE)
    for i, letter in enumerate('abcd'):
        yield name + letter, make(part(dots, 2 * SIDE, i % 2 * SIDE, i // 2 * SIDE, SIDE, SIDE))


def fort(d, pc):
    out = {}
    for name, at, parts in ('emes00', MESSAGES, 4), ('emes01', NAMES, 2), ('emes08', NOTES, 0):
        dots, _, _, colours = tim(d, at)
        make = lambda q: tex(SIDE, SIDE, q, colours[:16])
        out[name] = make(dots)
        if parts:
            out.update(list(quarters(name, dots, make))[:parts])
    dots, w, _, _ = tim(d, CURSORS)
    small, large = split(pc['eunit01.tex']), larger(dots, w, SIDE)
    pieces = []
    for x, y, width, height, left, top in ORDERS:
        for scale, source in (1, dots), (2, large):
            piece = part(source, w * scale, *(scale * n for n in (x, y, width, height)))
            if x == 144:
                piece = piece.replace(bytes([WHITE]), bytes([YELLOW]))
            pieces.append((scale, piece, width * scale, left * scale, top * scale))
    for scale, piece, width, x, y in pieces:
        if scale == 1:
            paste(small[1], SIDE, piece, width, x, y)
    out['eunit01'] = b''.join(small)
    sheet = bytearray(4 * SIDE * SIDE)
    files = [split(pc['eunit01%s.tex' % c]) for c in 'abcd']
    for i, f in enumerate(files):
        paste(sheet, 2 * SIDE, f[1], SIDE, i % 2 * SIDE, i // 2 * SIDE)
    for scale, piece, width, x, y in pieces:
        if scale == 2:
            paste(sheet, 2 * SIDE, piece, width, x, y)
    for i, f in enumerate(files):
        out['eunit01' + 'abcd'[i]] = f[0] + part(sheet, 2 * SIDE, i % 2 * SIDE, i // 2 * SIDE, SIDE, SIDE) + f[2]
    return out


def snow(d):
    out = {}
    for at, name in SIGNS.items():
        dots, w, h, colours = tim(d, at)
        out[name] = tex(w, h, dots, colours)
    dots, w, h, colours = tim(d, RESULTS)
    sheet = bytearray(2 * SIDE * SIDE)
    paste(sheet, 2 * SIDE, dots, w, 0, 0)
    out['estamp0'] = out['estamp1'] = tex(2 * SIDE, SIDE, sheet, colours)
    return out


# The help page of Fort Condor names the buttons of the PlayStation; the PC's page has the names the buttons have in the
# game's own menu. Those go in here in Japanese. Left, top, width and height of what is there, in the disc's dots, and the word
BUTTONS = [(24, 32, 42, 13, '決定'), (24, 54, 42, 13, 'キャンセル'), (24, 97, 42, 13, '決定'), (24, 119, 42, 13, 'キャンセル'),
           (22, 148, 78, 12, 'ヘルプ'), (22, 171, 78, 12, 'スタート'),
           (201, 32, 42, 13, '決定'), (201, 54, 42, 13, 'キャンセル'), (201, 97, 42, 13, '決定'), (201, 119, 42, 13, 'キャンセル'),
           (196, 143, 115, 15, 'まえのページ'), (196, 171, 115, 19, 'つぎのページ')]
BARE = 20, 0                                                   # stone with nothing on it
INKS = (31 | 9 << 5 | 31 << 10, 19 | 5 << 5 | 19 << 10, 1)     # of the PC's words for buttons: light, middle, dark
CELL, ACROSS, SHEET = 24, 42, 1024


def help_page(d, font, widths, letters):
    """the page twice as large, as a TIM file; font: the dots of ja/font.tex; letters: a text's cells there"""
    dots, w, h, colours = tim(d, 0)
    dots, colours = bytearray(dots), list(colours)
    for x, y, width, height, _ in BUTTONS:
        for down in range(0, height, 15):                      # the bare place is no higher
            paste(dots, w, part(dots, w, *BARE, width, min(15, height - down)), width, x, y + down)
    used = [0] * 256
    for v in dots:
        used[v] += 1
    inks = sorted(range(1, 256), key=lambda i: used[i])[:3]
    for i, colour in zip(inks, INKS):                          # three colours that hardly anything has
        colours[i] = colour
    ink = dict(zip((3, 2, 1), inks))
    out = bytearray(larger(dots, w, h))
    for x, y, _, height, word in BUTTONS:
        at, top = 2 * x, 2 * y + height - CELL // 2
        for cell in letters('【%s】' % word):
            before, room = 2 * (widths[cell] >> 5), 2 * (widths[cell] & 31)
            left, line = cell % ACROSS * CELL, cell // ACROSS * CELL
            for j in range(CELL):
                for i in range(CELL):
                    v = font[(line + j) * SHEET + left + i]
                    if v:
                        out[(top + j) * 2 * w + at + before + i] = ink[v]
            at += room
    return (struct.pack('<IIIHHHH', 16, 9, 12 + 512, 0, 480, 256, 1) + struct.pack('<256H', *colours) +
            struct.pack('<IHHHH', 12 + len(out), 0, 0, w, 2 * h) + bytes(out))


def pictures(disc, pc, *letters):
    """{name: file}; pc the PC's files of Fort Condor; letters as help_page takes them"""
    read = lambda n: (lambda d: unpack(d[4:4 + struct.unpack_from('<I', d)[0]]))(disc.read(n))
    out = {name + '.tex': d for name, d in {**fort(read(FORT), pc), **snow(read(SNOW))}.items()}
    out['ehelp1.tim'] = help_page(read(HELP), *letters)
    return out
