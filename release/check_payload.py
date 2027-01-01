#!/usr/bin/env python3
"""check_payload.py: prove that a release carries none of the discs' data.

The programs are compiled with the game's data left out (native/build.sh, BARE=1); the setup's converter makes it of
the player's discs. This takes windows of 32 bytes from all that the converter makes of them, keeps those with enough
different bytes to mean something, and fails if a shipped file has one of them anywhere:

    program.bin, the data of ff7.exe     a window every 16 bytes
    the films                            a window every 2048 bytes
    everything else                      a window every 512 bytes

So 48 bytes in a row of a table, or 544 of a picture, model, text or sound, are found. A window that is text (names of
files, which the decompiled source has too) is counted but does not fail. What the C in this repository says itself is
let through at the places named in KNOWN, and so are bytes or numbers that only count up. An .apk is looked at file by file, unpacked, and a file that is there several times once.

    check_payload.py DATA --in FOLDER...      DATA: the folder the converter wrote (native/setup/tools/fc_main.c)
"""
import hashlib
import mmap
import multiprocessing
import os
import sys
import zipfile

WIN = 32
WINDOWS = {}

# (where in program.bin, bytes, where the same numbers are)
KNOWN = [
    (0x0ad50, 0x0e0, 'native/setup/convert/unpack.c: the lengths and distances of Deflate, from RFC 1951'),
    (0x15a480, 0x30, 'src/lib/graphics: 1.0 and the name of a source file'),
    (0x1cc7a0, 0x188, 'src/submarine/submarine.cpp: arrays of a function'),
]
OWN = os.path.join('ja', 'letters.bin')         # the port's own list, native/tools/ja_letters.py


def known(m):
    """The windows that are wholly in KNOWN."""
    return {bytes(m[o:o + WIN]) for at, n, _ in KNOWN for o in range(at, at + n - WIN + 1)}


def counts(w):
    """The same step from each byte to the next, or from each 16-bit number."""
    n = [w[i] | w[i + 1] << 8 for i in range(0, WIN, 2)]
    return len({b - a & 255 for a, b in zip(w, w[1:])}) == 1 or len({b - a & 65535 for a, b in zip(n, n[1:])}) == 1


def meaningful(w):
    return len(set(w)) >= 12


def is_text(w):
    return all(32 <= b < 127 or b in (0, 9, 10, 13) for b in w)


def read_windows(folder):
    n = 0
    for base, _, names in os.walk(folder):
        for name in sorted(names):
            path = os.path.join(base, name)
            rel = os.path.relpath(path, folder)
            step = 16 if rel == 'program.bin' else 2048 if rel.startswith(os.path.join('psx', 'movies')) else 512
            if rel == OWN or not os.path.getsize(path):
                continue
            with open(path, 'rb') as f, mmap.mmap(f.fileno(), 0, access=mmap.ACCESS_READ) as m:
                own = known(m) if rel == 'program.bin' else ()
                for o in range(0, len(m) - WIN + 1, step):
                    w = m[o:o + WIN]
                    if meaningful(w) and w not in own:
                        WINDOWS.setdefault(w, (rel, o))
            n += 1
    return n


def bodies(folders):
    seen = set()
    for folder in folders:
        for base, _, names in os.walk(folder):
            for name in sorted(names):
                path = os.path.join(base, name)
                if os.path.islink(path):
                    continue
                if name.endswith('.apk'):
                    with zipfile.ZipFile(path) as z:
                        found = [('%s: %s' % (name, n), z.read(n)) for n in z.namelist()]
                else:
                    found = [(os.path.relpath(path, folder), open(path, 'rb').read())]
                for what, body in found:
                    is_ = hashlib.sha256(body).digest()
                    if is_ not in seen and len(body) >= WIN:
                        seen.add(is_)
                        yield what, body


def look(job):
    """One piece of a file: the windows found in it, those that are text apart."""
    what, at, body = job
    hits, text = [], 0
    find = WINDOWS.get
    for i in range(len(body) - WIN + 1):
        w = body[i:i + WIN]
        is_ = find(w)
        if is_ is None:
            continue
        if is_text(w):
            text += 1
        elif not counts(w):
            hits.append((at + i, is_))
    return what, hits, text


def main():
    if len(sys.argv) < 4 or sys.argv[2] != '--in':
        sys.exit(__doc__)
    files = read_windows(sys.argv[1])
    if files < 300 or len(WINDOWS) < 500000:
        sys.exit('check_payload: too little was read of the discs\' data to prove anything')
    print('check_payload: %d windows of the discs\' data' % len(WINDOWS))
    piece = 1 << 20
    jobs, sizes = [], {}
    for what, body in bodies(sys.argv[3:]):
        sizes[what] = len(body)
        jobs += [(what, o, body[o:o + piece + WIN - 1]) for o in range(0, len(body), piece)]
    found = {}
    with multiprocessing.get_context('fork').Pool() as pool:
        for what, hits, text in pool.imap_unordered(look, jobs):
            h, t = found.get(what, ([], 0))
            found[what] = (h + hits, t + text)
    bad = 0
    for what in sorted(found):
        hits, text = found[what]
        bad += len(hits)
        if hits or text:
            print('%s: %d windows found, and %d of text' % (what, len(hits), text))
        for at, (rel, o) in sorted(hits)[:3]:
            print('    at 0x%x: %s at 0x%x' % (at, rel, o))
    if bad:
        sys.exit('check_payload: data of the discs is in what ships')
    print('check_payload: clean: %d files, %d MB' % (len(sizes), sum(sizes.values()) >> 20))


if __name__ == '__main__':
    main()
