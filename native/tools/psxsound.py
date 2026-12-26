#!/usr/bin/env python3
"""psxsound.py: takes the sound of the USA PlayStation release off the owner's discs, byte for byte.

    psxsound.py [--discs FOLDER] [--out FOLDER]

FOLDER of the discs (reference/psx) is searched for .bin images; those of the USA release are known by
their executables SCUS_941.63, .64 and .65. Written to the out folder (build/native/data/psx):

    INSTR.ALL INSTR.DAT INSTR2.ALL INSTR2.DAT EFFECT.ALL   the files of the disc's SOUND folder
    AKAO001.SND ...                                        each song as it lies in the game's files,
                                                           header and all, by the number in its header
    DRIVER.TAB REVERB.TAB                                  the sound driver's and the sound library's tables,
                                                           cut out of the executable

Nothing is converted. Songs lie in the field files, the world map's, the battles' and the small games'
files and in the credits, plain or packed; packed ones are unpacked, as the game does before it plays them.
A few files hold an older version of a song: the header has the time it was made, and the last one counts."""
import argparse, os, struct, sys, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SONGS = 99
NOT_ON_DISC = {16, 18, 98}                      # numbers no USA disc has a song for
BASE = 0x80010000                               # where the executable is loaded
TABLES = {'DRIVER.TAB': (0x800498A8, 0x8004A62C), 'REVERB.TAB': (0x8004AB5C, 0x8004ABAC + 10 * 68)}
FILES = ['INSTR.ALL', 'INSTR.DAT', 'INSTR2.ALL', 'INSTR2.DAT', 'EFFECT.ALL']


class Disc:
    """The files of a disc image with raw sectors of 2352 bytes."""
    def __init__(self, path):
        self.f = open(path, 'rb')
        self.path = path
        self.files = {}
        root = self.sectors(16, 1)[156:190]
        if self.sectors(16, 1)[1:6] == b'CD001':
            self.walk(*struct.unpack_from('<I4xI', root, 2), '')

    def sectors(self, first, count):
        self.f.seek(first * 2352)
        raw = self.f.read(count * 2352)
        return b''.join(raw[i + 24:i + 2072] for i in range(0, len(raw), 2352))

    def walk(self, first, size, name):
        d, i = self.sectors(first, (size + 2047) // 2048), 0
        while i < size:
            n = d[i]
            if n == 0:
                i = (i // 2048 + 1) * 2048
                continue
            at, length = struct.unpack_from('<I4xI', d, i + 2)
            own = d[i + 33:i + 33 + d[i + 32]]
            if own not in (b'\0', b'\1'):
                own = name + own.decode('latin1').split(';')[0]
                if d[i + 25] & 2:
                    self.walk(at, length, own + '/')
                else:
                    self.files[own] = (at, length)
            i += n

    def read(self, name):
        at, length = self.files[name]
        return self.sectors(at, (length + 2047) // 2048)[:length]


def unpack(d, most=1 << 30):
    """The game's own packing: 8 flags, then a byte or a place in the last 4096 bytes with a length each."""
    out, i, n = bytearray(), 0, len(d)
    while i < n and len(out) < most:
        flags = d[i]
        i += 1
        for bit in range(8):
            if i >= n:
                break
            if flags >> bit & 1:
                out.append(d[i])
                i += 1
            elif i + 1 < n:
                back = len(out) - 1 - ((len(out) - 19 - (d[i] | (d[i + 1] & 0xF0) << 4)) & 0xFFF)
                for k in range(back, back + (d[i + 1] & 15) + 3):
                    out.append(out[k] if k >= 0 else 0)
                i += 2
            else:
                i = n
    return bytes(out)


def songs(d):
    """Each song in d: its number, its time and its bytes."""
    i = d.find(b'AKAO')
    while i >= 0:
        if i + 32 <= len(d):
            number, size, reverb = struct.unpack_from('<HHH', d, i + 4)
            made = d[i + 10:i + 16]
            whole = i + 16 + size <= len(d)
            if 0 < number <= SONGS and size and whole and reverb < 10 and made[0] in (0x96, 0x97):
                yield number, made, d[i:i + 16 + size]
        i = d.find(b'AKAO', i + 4)


def field_script(d):
    """The first part of a field's file, with the script and the songs."""
    head = unpack(d[4:200], 28)
    first, second = struct.unpack_from('<II', head)
    return unpack(d[4:], second - first + 28)


def parts(d):
    """A file, and all that lies packed in it at the start of a sector."""
    yield d
    for at in range(0, len(d) - 8, 2048):
        size = struct.unpack_from('<I', d, at)[0]
        if 32 < size <= len(d) - at - 4 and size < 700000:
            if at == 0 or unpack(d[at + 4:at + 44])[:4] == b'AKAO':
                yield unpack(d[at + 4:at + 4 + size])
    at = d.find(b'\x1f\x8b\x08')
    while at >= 0:
        try:
            yield zlib.decompressobj(31).decompress(d[at:])
        except zlib.error:
            pass
        at = d.find(b'\x1f\x8b\x08', at + 3)


def collect(disc, found, seen):
    for name, (at, length) in sorted(disc.files.items()):
        folder = name.split('/')[0]
        if name.startswith('MOVIE/STAFF'):
            texts = lambda d: [d]
        elif folder == 'FIELD' and name.endswith('.DAT'):
            texts = lambda d: [field_script(d)]
        elif folder in ('WORLD', 'MINI', 'ENEMY6'):
            texts = parts
        else:
            continue
        d = disc.read(name)
        if d in seen:
            continue
        seen.add(d)
        for text in texts(d):
            for number, made, block in songs(text):
                if number not in found or made > found[number][0]:
                    found[number] = (made, block, name)


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    p.add_argument('--discs', default=os.path.join(ROOT, 'reference', 'psx'))
    p.add_argument('--out', default=os.path.join(ROOT, 'build', 'native', 'data', 'psx'))
    a = p.parse_args()
    discs = {}
    for folder, _, names in os.walk(a.discs):
        for n in names:
            if n.lower().endswith('.bin'):
                try:
                    disc = Disc(os.path.join(folder, n))
                except (struct.error, IndexError):
                    continue
                for k in (1, 2, 3):
                    if 'SCUS_941.6%d' % (k + 2) in disc.files:
                        discs[k] = disc
    if 1 not in discs:
        sys.exit('psxsound: disc 1 of the USA PlayStation release is not under ' + a.discs)
    exe = discs[1].read('SCUS_941.63')
    if exe[:8] != b'PS-X EXE' or struct.unpack_from('<I', exe, 24)[0] != BASE or exe[0x80049C40 - BASE + 0x800] != 0xA0:
        sys.exit('psxsound: the executable on disc 1 is not the one expected')
    out = {n: discs[1].read('SOUND/' + n) for n in FILES}
    for n, (first, end) in TABLES.items():
        out[n] = exe[first - BASE + 0x800:end - BASE + 0x800]
    found, seen = {}, set()
    for k in sorted(discs):
        if set(range(1, SONGS + 1)) - set(found) - NOT_ON_DISC:
            collect(discs[k], found, seen)
    for number, (_, block, _) in found.items():
        out['AKAO%03d.SND' % number] = block
    os.makedirs(a.out, exist_ok=True)
    for n, d in out.items():
        with open(os.path.join(a.out, n), 'wb') as f:
            f.write(d)
    missing = [n for n in range(1, SONGS + 1) if n not in found]
    print('psxsound: %d songs and %d files in %s' % (len(found), len(out) - len(found), a.out))
    print('psxsound: no song numbered', ', '.join(map(str, missing)))
    if set(missing) - NOT_ON_DISC:
        sys.exit('psxsound: songs are missing; are all three discs under %s?' % a.discs)


if __name__ == '__main__':
    main()
