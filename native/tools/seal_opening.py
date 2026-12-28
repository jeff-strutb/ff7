#!/usr/bin/env python3
"""Locks the picture behind the names of the opening, so that it can lie in the repository.

    seal_opening.py --data DATA PICTURE.jpg [--out native/pictures/opening.ff7p]
    seal_opening.py --data DATA --open native/pictures/opening.ff7p --out PICTURE.jpg

DATA     the PC game's data folder: the key is the game's own six parts of that picture (cd/cr_us.lgp)
PICTURE  a baseline JPEG in colour, 4:3; only what its picture needs is kept, byte for byte

The file: "FF7P", the first 16 bytes of the picture's SHA-256, then the picture, each 32 bytes of it xored with
SHA-256(key, those 16 bytes, the number of the 32 bytes as 4 bytes, low first). The key is the SHA-256 of opback_a.tex
to opback_f.tex, one after the other. platform/gfx/sealed.c opens it."""
import argparse, hashlib, os, struct, sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def archive(data):
    for d in os.listdir(data):
        if d.lower() == 'cd':
            for f in os.listdir(os.path.join(data, d)):
                if f.lower() == 'cr_us.lgp':
                    return open(os.path.join(data, d, f), 'rb').read()
    sys.exit('seal_opening: no cd/cr_us.lgp in ' + data)

def key(data):
    b, files = archive(data), {}
    for i in range(struct.unpack_from('<I', b, 12)[0]):
        name, at = struct.unpack_from('<20sI', b, 16 + 27 * i)
        size = struct.unpack_from('<I', b, at + 20)[0]
        files[name.split(b'\0')[0].decode().lower()] = b[at + 24:at + 24 + size]
    return hashlib.sha256(b''.join(files['opback_%s.tex' % c] for c in 'abcdef')).digest()

def mix(b, k, mark):
    stream = b''.join(hashlib.sha256(k + mark + struct.pack('<I', i)).digest() for i in range((len(b) + 31) // 32))
    return (int.from_bytes(b, 'big') ^ int.from_bytes(stream[:len(b)], 'big')).to_bytes(len(b), 'big')

def bare(d):
    """the JPEG with its tables, its size and its picture, and nothing else"""
    if d[:2] != b'\xff\xd8':
        sys.exit('seal_opening: this is no JPEG')
    out, i = d[:2], 2
    while d[i + 1] != 0xda:
        n = struct.unpack_from('>H', d, i + 2)[0]
        if 0xc1 <= d[i + 1] <= 0xcf and d[i + 1] != 0xc4:
            sys.exit('seal_opening: the JPEG must be a baseline one, not progressive')
        if d[i + 1] in (0xdb, 0xc0, 0xc4, 0xdd):
            out += d[i:i + 2 + n]
        i += 2 + n
    return out + d[i:d.rindex(b'\xff\xd9') + 2]

p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
p.add_argument('picture', nargs='?')
p.add_argument('--data', required=True)
p.add_argument('--open', metavar='FILE')
p.add_argument('--out')
a = p.parse_args()
k = key(a.data)
if a.open:
    b = open(a.open, 'rb').read()
    d = mix(b[20:], k, b[4:20])
    if b[:4] != b'FF7P' or hashlib.sha256(d).digest()[:16] != b[4:20]:
        sys.exit('seal_opening: this game does not open it')
    out = d
elif a.picture:
    d = bare(open(a.picture, 'rb').read())
    mark = hashlib.sha256(d).digest()[:16]
    out = b'FF7P' + mark + mix(d, k, mark)
else:
    p.error('a picture, or --open')
to = a.out or (None if a.open else os.path.join(HERE, 'pictures/opening.ff7p'))
if not to:
    p.error('--open needs --out')
open(to, 'wb').write(out)
print('%s: %d bytes' % (to, len(out)))
