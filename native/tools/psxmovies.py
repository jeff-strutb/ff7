#!/usr/bin/env python3
"""psxmovies.py: copies the game's films from the player's own PlayStation discs, as they are.

    native/tools/psxmovies.py [SOURCE...] [--out DIR] [--list]

A SOURCE is a raw image of a disc of the USA release (.bin, 2352 bytes a sector) or a folder that
holds some; without one, reference/psx. The discs may come one at a time; a film that is on several is
stored once.

Every film becomes one file in build/native/data/psx/movies, by its name on the disc: its sectors
from first to last, 2352 bytes each, unchanged. Whole raw sectors are kept because the marks in front
of the data tell pictures from sound, and how the sound was made. An .iso will not do: it lacks them.

films.txt beside them holds the discs' own tables of films, a row each: the disc, the film's number,
its file, its place on the screen (x y), then two numbers that are how loud the drive plays left and
right for a film from the disc and width and height for one in memory, its count of pictures and its
kind (0 from the disc, 2 in memory and endless, 3 in memory and once). A file of - is no film.
"""
import argparse
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RAW, DATA, USER = 2352, 24, 2048
MARK = b"\0" + b"\xff" * 10 + b"\0"
PROGRAMS = {b"SCUS_941.63": 1, b"SCUS_941.64": 2, b"SCUS_941.65": 3}
ROW = struct.Struct("<ii6H")


def die(text):
    sys.exit("psxmovies.py: " + text)


class Disc:
    """a raw image: its files by path, and which of the three discs it is (0: none of them)"""

    def __init__(self, path):
        self.path, self.f, self.files = path, open(path, "rb"), {}
        self.number = 0
        if self.f.read(12) != MARK:
            return
        head = self.data(16, 1)
        if head[1:6] != b"CD001":
            return
        at, size = struct.unpack_from("<I", head, 158)[0], struct.unpack_from("<I", head, 166)[0]
        self.walk("", at, size)
        boot = self.read("SYSTEM.CNF")
        self.number = next((n for name, n in PROGRAMS.items() if name in boot), 0)

    def data(self, at, count):
        self.f.seek(at * RAW)
        b = self.f.read(count * RAW)
        return b"".join(b[i + DATA:i + DATA + USER] for i in range(0, len(b), RAW))

    def walk(self, folder, at, size):
        d = self.data(at, (size + USER - 1) // USER)
        for block in range(0, len(d), USER):
            p = block
            while p < block + USER and d[p]:
                start, length = struct.unpack_from("<I", d, p + 2)[0], struct.unpack_from("<I", d, p + 10)[0]
                name = d[p + 33:p + 33 + d[p + 32]]
                if name not in (b"\0", b"\1"):
                    full = folder + name.decode("latin-1").split(";")[0].upper()
                    if d[p + 25] & 2:
                        self.walk(full + "/", start, length)
                    else:
                        self.files[full] = (start, length)
                p += d[p]

    def read(self, name):
        if name not in self.files:
            return b""
        at, size = self.files[name]
        return self.data(at, (size + USER - 1) // USER)[:size]

    def films(self):
        """the table's rows, each with the file that begins at its sector, and that file's sectors"""
        table = self.read("MINT/MOVIE_ID.BIN")
        if not table:
            die("%s has no table of films" % self.path)
        begins = {at: (name, size) for name, (at, size) in self.files.items()}
        for n in range(len(table) // ROW.size):
            at, size, x, y, w, h, frames, kind = ROW.unpack_from(table, n * ROW.size)
            if at not in begins:
                if size > 0:
                    die("disc %d: film %d is no file of the disc" % (self.number, n))
                continue
            name, length = begins[at]
            sectors = (length + USER - 1) // USER
            # the short ones that stand for a film left out hold no sector of one
            real = sectors > 1
            yield n, os.path.basename(name) if real else "-", (x, y, w, h, frames, kind), at, sectors


def find(sources):
    images = []
    for s in sources:
        if os.path.isdir(s):
            for folder, _, names in os.walk(s):
                images += [os.path.join(folder, n) for n in names if n.lower().endswith((".bin", ".img"))]
        elif os.path.isfile(s):
            images.append(s)
        else:
            die("%s is not there" % s)
    discs = {}
    for path in sorted(images):
        if os.path.getsize(path) < 1 << 20:
            continue
        d = Disc(path)
        if d.number:
            discs.setdefault(d.number, d)
    if not discs:
        die("no disc of the USA release, as a raw image, in " + ", ".join(sources))
    return [discs[n] for n in sorted(discs)]


def same(a, a_at, path, sectors):
    """whether a file holds the same film: all but the 4 bytes of each sector that say where it lies"""
    if os.path.getsize(path) != sectors * RAW:
        return False
    a.f.seek(a_at * RAW)
    with open(path, "rb") as f:
        for i in range(0, sectors, 512):
            x, y = a.f.read(min(512, sectors - i) * RAW), f.read(512 * RAW)
            if x != y:
                for p in range(0, len(x), RAW):
                    if x[p + 16:p + RAW] != y[p + 16:p + RAW]:
                        return False
    return True


def copy(disc, at, sectors, to):
    disc.f.seek(at * RAW)
    with open(to + ".part", "wb") as out:
        left = sectors
        while left:
            b = disc.f.read(min(left, 2048) * RAW)
            if not b or any(b[p:p + 12] != MARK for p in range(0, len(b), RAW)):
                die("%s ends early, or is damaged, at sector %d" % (disc.path, at + sectors - left))
            out.write(b)
            left -= len(b) // RAW
    os.replace(to + ".part", to)


def main():
    a = argparse.ArgumentParser(usage=__doc__.split("\n\n")[1].strip(), add_help=True)
    a.add_argument("source", nargs="*", default=[os.path.join(ROOT, "reference/psx")])
    a.add_argument("--out", default=os.path.join(ROOT, "build/native/data/psx/movies"))
    a.add_argument("--list", action="store_true")
    o = a.parse_args()
    discs, rows, taken, new, total = find(o.source), [], {}, 0, 0
    if not o.list:
        os.makedirs(o.out, exist_ok=True)
    for d in discs:
        for n, name, place, at, sectors in d.films():
            rows.append("%d %d %s %s" % (d.number, n, name, " ".join(map(str, place))))
            if name == "-" or o.list:
                continue
            to = os.path.join(o.out, name)
            if name in taken:
                if taken[name] != (d.number, at) and not same(d, at, to, sectors):
                    die("%s is another film on disc %d" % (name, d.number))
                continue
            taken[name] = (d.number, at)
            total += sectors * RAW
            if not (os.path.isfile(to) and same(d, at, to, sectors)):
                copy(d, at, sectors, to)
                new += 1
    # what an earlier run took from a disc that was not given now
    table, given = os.path.join(o.out, "films.txt"), {d.number for d in discs}
    if os.path.isfile(table) and not o.list:
        with open(table) as f:
            kept = [r for r in f.read().split("\n") if r[:1] in ("1", "2", "3") and int(r[0]) not in given]
        given |= {int(r[0]) for r in kept}
        rows = sorted(rows + kept, key=lambda r: (int(r.split()[0]), int(r.split()[1])))
    text = "# disc number file x y left/width right/height pictures kind\n" + "\n".join(rows) + "\n"
    if o.list:
        sys.stdout.write(text)
        return
    with open(table + ".part", "w") as f:
        f.write(text)
    os.replace(table + ".part", table)
    print("psxmovies: %d films from disc%s %s, %d of them new, %.0f MB in %s" % (
        len(taken), "s" * (len(discs) > 1), ", ".join(str(d.number) for d in discs), new, total / 1e6, o.out))
    if len(given) < 3:
        print("psxmovies: films of disc %s are still to come; give that disc too"
              % ", ".join(str(n) for n in (1, 2, 3) if n not in given))


main()
