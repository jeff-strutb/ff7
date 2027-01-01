#!/usr/bin/env python3
"""tables.py OUT.c: the port's own lists that the converter needs, as C.

They stand in native/config and in native/tools/*.py, which make the same data for a build from the source tree: here
they are only written in another form. None of it is the game's."""
import csv, os, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0, os.path.join(ROOT, 'native', 'tools'))
sys.dont_write_bytecode = True
import japanese, japanese_fields as fields, japanese_pictures as pictures, uncensor
from ja_letters import letters

out = ['/* tables.c: made by native/setup/tools/tables.py */', '#include "tables.h"', '']


def text(b):
    return '{ (const uint8_t *)"%s", %d }' % (''.join('\\%03o' % c for c in b), len(b))


def spelt(s):
    return b''.join(fields.spelt(s))


def table(head, rows, size='[]'):
    out.append('const %s%s = {' % (head, size))
    out.extend('    %s,' % r for r in rows)
    out.append('};')


def counted(kind, name, rows):
    rows = list(rows)
    table('%s %s' % (kind, name), rows)
    out.append('const int %sCount = %d;' % (name, len(rows)))


assert len(uncensor.SIZES) == 256 and max(uncensor.SIZES) < 256 and fields.CARDS == {*range(6, 12), 19, 20, 21, *range(23, 32)}
out.append('const uint8_t kSizes[256] = { %s };' % ', '.join(map(str, uncensor.SIZES)))
for name, path in zip(('kCorrected', 'kUncensored'), uncensor.LISTS):
    counted('Changed', name, ('{ "%s", %d, %s, %s }' % (f, i, text(b'' if a == 'usa' else uncensor.code(a)), text(uncensor.code(b)))
                              for a, b, f, i in uncensor.rows(path)))
counted('char *const', 'kDarkFields', ('"%s"' % n for n in uncensor.DARK_TILES))
counted('char *const', 'kVincentFields', ('"%s"' % n for n in uncensor.VINCENT_FIELDS))
out.append('const char kVincentMoves[3][2][5] = { %s };' % ', '.join('{ "%s", "%s" }' % (a.decode(), b.decode()) for a, b in uncensor.VINCENT_MOVES))

code = sorted((ord(c), int.from_bytes(b, 'big')) for c, b in japanese.CODE.items())
counted('Letter', 'kLetters', ('{ 0x%04X, 0x%04X }' % c for c in code))
rows = []
for r in csv.DictReader(open(japanese.CONFIG, encoding='utf-8')):
    rows.append('{ 0x%s, "%s", 0x%s, { NULL, 0 } }' % (r['pc'], r['file'], r['japanese']) if r['file']
                else '{ 0x%s, NULL, 0, %s }' % (r['pc'], text(letters(r['japanese']))))
counted('Word', 'kWords', rows)
rows = []
for (own, other), scenes in japanese.SPLIT.items():
    rows += ['{ %d, %d, %d, { %s } }' % (own, other, s, ', '.join(map(str, p))) for s, p in scenes.items()]
counted('Split', 'kSplits', rows)
counted('Button', 'kButtons', ('{ %d, %d, %d, %d, { %s, -1 } }' % (x, y, w, h, ', '.join(map(str, japanese.places('【%s】' % t))))
                               for x, y, w, h, t in pictures.BUTTONS))

counted('Renamed', 'kRenamed', ('{ "%s", "%s" }' % r for r in fields.RENAMED.items()))
counted('Shelf', 'kShelves', ('{ "%s", %d, %d }' % (f, at, n) for f, s in fields.SHELVES.items() for at, n in s.items()))
counted('Own', 'kDoors', ('{ "onna_4", %d, %s }' % (at, text(bytes.fromhex(h) + b'\xff')) for at, h in fields.DOORS.items()))
counted('Shop', 'kShop', ('{ %d, %d, %d, %d }' % (at, *r) for at, r in fields.SHOP.items()))
assert set(fields.SHOP_WINDOWS.values()) == {0}
counted('int', 'kShopWindows', map(str, fields.SHOP_WINDOWS))
table('Text kShopPages', (text(b'\xfe\xe9' + bytes.fromhex(p)) for p in fields.PAGES))
signs = [(bytes([c]), n) for c, n in fields.SIGNS.items()] + [(spelt(w), n) for w, n in fields.WORDS.items()]
counted('Sign', 'kSigns', ('{ %s, %s }' % (text(a), text(spelt(n))) for a, n in signs))
for name, b in ('kButton', spelt('ボタン')), ('kDefault', spelt('(初期状態では') + b'\xf9' + spelt(')')):
    out.append('const Text %s = %s;' % (name, text(b)))
out.append('const uint8_t kOpened = %d, kClosed = %d, kQuoted[2] = { %d, %d };' % tuple(spelt('【】『』')))
counted('Own', 'kOwn', ('{ "%s", %d, %s }' % (f, at, text(spelt(t) + b'\xff')) for (f, at), t in fields.OWN.items()))
counted('Shorter', 'kShorter', ('{ "%s", %s, %s }' % (f, text(spelt(a)), text(spelt(b))) for f, l in fields.SHORTER.items() for a, b in l))
table('int16_t kWorldWindows', ('{ %d, %d, %d, %d }' % fields.WORLD_WINDOWS.get(i, (0, 0, 0, 0)) for i in range(62)), '[62][4]')
with open(sys.argv[1], 'w') as f:
    f.write('\n'.join(out) + '\n')
