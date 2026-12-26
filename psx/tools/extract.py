#!/usr/bin/env python3
"""Take the game's programs off the disc.

    python3 psx/tools/extract.py             reference/Final Fantasy VII (USA) (Disc 1)/*.bin to orig/psx
    python3 psx/tools/extract.py --to DIR    the same to another place
    python3 psx/tools/extract.py --check     write nothing; compare the disc with orig/psx, exit 1 if they differ

With FF7_RELEASE=jp: from reference/Final Fantasy VII International (Japan) (Disc 1)/*.bin to orig/psx-jp.

The disc is ISO 9660 in raw sectors of 2352 bytes (MODE2). A file is copied as it
lies on the disc. The big programs also go to img/ as they are in memory,
unpacked where they are packed. The
films, the fields, the stages and most of the enemies stay on the disc: FILES says
what is taken. Nothing of it is ever tracked.
"""
import fnmatch
import glob
import os
import struct
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RELEASE = os.environ.get('FF7_RELEASE') or 'us'
TITLE, EXE = {'us': ('Final Fantasy VII (USA) (Disc 1)', 'SCUS_941.63'), 'jp': ('Final Fantasy VII International (Japan) (Disc 1)', 'SLPS_010.57')}[RELEASE]
TO = os.path.join(ROOT, 'orig', 'psx' if RELEASE == 'us' else 'psx-' + RELEASE)
PLACES = [os.path.join(ROOT, 'reference', x, TITLE, '*.bin') for x in ('psx', '')]
DISC = next((p for p in PLACES if glob.glob(p)), PLACES[0])
RAW, SECTOR = 2352, 2048
FILES = ('SYSTEM.CNF', EXE, 'BATTLE/*', 'ENEMY6/*', 'FIELD/DSCHANGE.X', 'FIELD/ENDING.X', 'FIELD/FIELD.BIN', 'INIT/*', 'MAGIC/*',
         'MENU/*', 'MINI/*', 'MINT/*', 'SOUND/*', 'STARTUP/*', 'WORLD/*')
LEFT = 'MINT/MOVIE_ID.BIN', 'WORLD/WM0.BOT'


class Disc:
    def __init__(self, path):
        self.f = open(path, 'rb')
        pvd = self.read(16, SECTOR)
        if pvd[:6] != b'\x01CD001':
            raise SystemExit('extract: %s is not a disc image of raw sectors with an ISO 9660 volume' % path)
        self.root = struct.unpack_from('<I', pvd, 156 + 2)[0], struct.unpack_from('<I', pvd, 156 + 10)[0]

    def read(self, lba, size):
        """size bytes from a sector on: behind 12 bytes of sync, 4 of header and 8 of subheader each"""
        n = (size + SECTOR - 1) // SECTOR
        self.f.seek(lba * RAW)
        raw = self.f.read(n * RAW)
        return b''.join(raw[k * RAW + 24:k * RAW + 24 + SECTOR] for k in range(n))[:size]

    def walk(self, at=None, path=''):
        """-> (path, first sector, bytes) of every file"""
        lba, size = at or self.root
        d = self.read(lba, size)
        for s in range(0, size, SECTOR):             # an entry never crosses a sector
            p = s
            while p < s + SECTOR and d[p]:
                n = d[p + 32]
                name, ext, ln = d[p + 33:p + 33 + n], struct.unpack_from('<I', d, p + 2)[0], struct.unpack_from('<I', d, p + 10)[0]
                if name not in (b'\0', b'\1'):
                    q = path + name.decode('ascii').split(';')[0]
                    if d[p + 25] & 2:
                        yield from self.walk((ext, ln), q + '/')
                    else:
                        yield q, ext, ln
                p += d[p]


def unpacked(d):
    """a packed program holds its size, the size of its cleared data, then gzip -> the program, or None"""
    k = d.find(b'\x1f\x8b\x08', 0, 16)
    return zlib.decompressobj(31).decompress(d[k:]) if k >= 0 else None


def files():
    """-> (path below orig/psx or orig/psx-jp, bytes) of everything that is taken"""
    found = glob.glob(DISC)
    if not found:
        raise SystemExit('extract: no disc image at ' + os.path.relpath(DISC, ROOT))
    disc = Disc(found[0])
    for path, lba, size in disc.walk():
        if path in LEFT or not any(fnmatch.fnmatchcase(path, p) and path.count('/') == p.count('/') for p in FILES):
            continue
        d = disc.read(lba, size)
        yield path, d
        p = unpacked(d) or (d if path.endswith('.X') else None)
        if p and not path.startswith('INIT/'):
            yield 'img/' + os.path.basename(path), p


def main():
    a = sys.argv[1:]
    check = a == ['--check']
    if a and not check and not (len(a) == 2 and a[0] == '--to'):
        raise SystemExit(__doc__)
    to = os.path.abspath(a[1]) if len(a) == 2 else TO
    n = size = differ = 0
    for path, d in files():
        p = os.path.join(to, path)
        n, size = n + 1, size + len(d)
        same = os.path.exists(p) and open(p, 'rb').read() == d
        differ += not same
        if not same and not check:
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, 'wb') as f:
                f.write(d)
    print('%d files, %s bytes from the disc: %d %s %s' % (n, format(size, ','), differ, 'differ from' if check else 'written to', os.path.relpath(to, ROOT)))
    return check and differ > 0


if __name__ == '__main__':
    sys.exit(main())
