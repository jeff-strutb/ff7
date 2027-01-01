"""What the other scripts here share: the films, their scenes and how they are split, and the lessons.

They teach the net that draws a film's picture from five of them (platform/movie/window.c). Run them with a Python that
has MLX, numpy and scipy. Everything that is made goes to build/film-net/window, which git ignores: it holds pictures
from the player's discs.
"""
import ctypes
import json
import multiprocessing
import os
import re
import subprocess
import zlib
from collections import OrderedDict
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MOVIE = ROOT / 'native/platform/movie'
DISC = ROOT / 'build/native/data/psx/movies'
WORK = ROOT / 'build/film-net/window'

TIMES = 4
SIDE, FRAMES, INPUTS = 64, 8, 20    # of a lesson: points each way, pictures, numbers a point (lessons.c has the same)
STILL_H, STILL_W = 224, 320         # what a still shows, in the disc's points; a wide picture makes two
NOWHERE = 32767                     # MOTION_NOWHERE
AROUND = (-1, 1, -2, 2)             # the neighbours, in the order that window.c lays them
MOST_COARSE = 24                    # a picture that is rounded more coarsely is no example of anything
POINTER = ctypes.c_void_p
# Pictures of the disc's own that no lesson is made of: where their stills are no example of them. The large net makes
# letters that fade a little lumpy, and stars get lost in the mean of the pictures.
NOT_HELD = {'OPENINGE': ((1, 330),), 'ENDING2E': (), 'ENDING3E': ()}
# Scenes that are kept to judge with: each has one of these pictures.
JUDGED = {'OPENINGE': (300, 1300), 'FF_DAIKU': (500,), 'WEAPON0': (200,), 'WEAPON2': (180,), 'HWINDFLY': (380,),
          'JUNSEA': (20,), 'NVLMK': (150,), 'JENOVA_E': (300,), 'FUNERAL': (270,), 'GOLD1': (330,), 'BIKEGET': (370,),
          'ENDING2E': (1000, 3000)}
# Films that show the same place, there and back or by day and night: all of one kind go to the same use.
SAME_PLACE = r'(._ROPE|FSHIP2|BOOG[UD]|JUNAIR|JUNELE|JUNIN|ZMIND|LAST4_[23])'
TWICE = ('FCAR',)                   # CAR_1209 again
LONGEST = 200                       # pictures of a scene; a longer one is shared out in parts


def pointer(array):
    return array.ctypes.data_as(POINTER)


def library(name, sources, *options, watched=()):
    """A C library of these sources, built anew when one of them is newer."""
    out = WORK / name
    WORK.mkdir(parents=True, exist_ok=True)
    sources = [Path(s) for s in sources]
    watched = [*sources, *watched, *(MOVIE / f for f in ('clean.h', 'enlarge.h', 'motion.h', 'film.h'))]
    if not out.exists() or out.stat().st_mtime < max(s.stat().st_mtime for s in watched):
        fresh = out.with_suffix(f'.{os.getpid()}')      # several programs may build it at once
        subprocess.run(['cc', '-O3', '-dynamiclib', f'-I{MOVIE}', *options, *map(str, sources), '-o', str(fresh)],
                       check=True)
        fresh.replace(out)      # a program that has the old one loaded keeps it
    return ctypes.CDLL(str(out))


MOTION = MOVIE / 'motion.c'


class Motion:
    """The game's own search for motion (motion.c)."""

    def __init__(self):
        self.lib = library('motion.dylib', [MOTION])
        self.lib.motion_new.restype = POINTER
        self.lib.motion_new.argtypes = [ctypes.c_int, ctypes.c_int]
        self.lib.motion_find.argtypes = [POINTER] * 4
        self.lib.motion_lay_over.argtypes = [POINTER, POINTER, POINTER, ctypes.c_int, ctypes.c_int, POINTER, ctypes.c_uint]
        self.lib.motion_find.restype = self.lib.motion_lay_over.restype = None
        self.searches = {}

    def find(self, bright, other):
        """For each cell, how far off it is in the other picture, in quarters of a point."""
        h, w = bright.shape
        if (h, w) not in self.searches:
            self.searches[h, w] = self.lib.motion_new(w, h)
        cells = np.empty(((h + 3) // 4, (w + 3) // 4, 2), np.int16)
        self.lib.motion_find(self.searches[h, w], pointer(bright), pointer(other), pointer(cells))
        return cells

    def lay_over(self, dots, other, cells):
        h, w, _ = dots.shape
        over = np.empty((h, w, 4), np.float32)
        self.lib.motion_lay_over(pointer(dots), pointer(other), pointer(cells), w, h, pointer(over), 4)
        return over


def by_point(cells, h, w):
    return np.repeat(np.repeat(cells, 4, 0), 4, 1)[:h, :w]


def disc_films():
    """(name, file, width, height, count) of every film; no size for those from the disc, whose pictures have it."""
    out = {}
    for line in (DISC / 'films.txt').read_text().splitlines():
        words = line.split()
        if line[0] != '#' and words[2] != '-':
            w, h, count, kind = map(int, words[5:9])
            out[words[2].split('.')[0]] = (words[2], *((w, h, count) if kind else (0, 0, count)))
    return [(name, *row) for name, row in sorted(out.items())]


FILMS = tuple(row[0] for row in disc_films())


def _pictures():
    lib = library('pictures.dylib', [HERE / 'pictures.c', MOVIE / 'mdec.c', MOVIE / 'str.c'])
    lib.film_picture.argtypes = [POINTER, ctypes.c_size_t, ctypes.c_int, ctypes.c_int] + [POINTER] * 4
    return lib


def unpack_films():
    """The codes of every film's pictures, by the game's own reader, to films/."""
    (WORK / 'films').mkdir(parents=True, exist_ok=True)
    lib = _pictures()
    for name, file, w, h, count in disc_films():
        codes, table = (WORK / f'films/{name}{end}' for end in ('.codes', '.txt'))
        if not table.exists():
            assert lib.film_unpack(str(DISC / file).encode(), w, h, count, str(codes).encode(), str(table).encode()), name


class Film:
    """A film's pictures: brightness as it was unpacked, the same cleaned, and the colour at half the size."""
    KEPT = 24

    def __init__(self, name):
        self.name, self.lib = name, _pictures()
        self.codes = np.memmap(WORK / f'films/{name}.codes', np.uint8, 'r')
        table = np.loadtxt(WORK / f'films/{name}.txt', dtype=int, ndmin=2)
        self.table = {int(row[0]): row for row in table}
        self.at = self.table            # the numbers there are
        self.coarse = table[:, 3]
        self.w, self.h = map(int, table[0, 4:6])
        self.kept = OrderedDict()

    def raw(self, number, cleaned=True):
        """rough, bright, colour"""
        if (number, cleaned) in self.kept:
            self.kept.move_to_end((number, cleaned))
            return self.kept[number, cleaned]
        _, begin, size, _, w, h = map(int, self.table[number])
        data = np.array(self.codes[begin:begin + size])
        rough, bright = np.empty((h, w), np.float32), np.empty((h, w), np.float32) if cleaned else None
        colour = np.empty((2, h // 2, w // 2), np.float32)
        self.lib.film_picture(pointer(data), size, w, h, pointer(rough), pointer(bright) if cleaned else None,
                              pointer(colour[0]), pointer(colour[1]))
        self.kept[number, cleaned] = out = rough, bright, colour
        if len(self.kept) > self.KEPT:
            self.kept.popitem(last=False)
        return out

    def rough(self, number):
        return self.raw(number)[0]

    def bright(self, number):
        return self.raw(number)[1]

    def colour(self, number):
        return self.raw(number)[2]      # blue, red

    def dots(self, number):
        """The four numbers that a net gets for each point, as window.c makes them."""
        rough, bright, colour = self.raw(number)
        planes = [rough[..., None], bright[..., None], twice(colour.transpose(1, 2, 0))]
        return np.ascontiguousarray(np.concatenate(planes, -1) / 255, np.float32)


def twice(planes):
    """Planes (h, w, n) evenly enlarged by two, as wider() in enlarge.h does it."""
    for axis in (0, 1):
        n = planes.shape[axis]
        padded = np.concatenate([planes.take([0], axis), planes, planes.take([-1], axis)], axis)
        before, here, after = (padded.take(range(k, k + n), axis) for k in (0, 1, 2))
        shape = list(planes.shape)
        shape[axis] *= 2
        planes = np.stack([.25 * before + .75 * here, .75 * here + .25 * after], axis + 1).reshape(shape)
    return planes


def stretches(name):
    """(first, last) of a film's scenes: from cut to cut, and long ones parted where one picture turns into another."""
    film = Film(name)
    numbers = sorted(film.at)
    h, w = film.h // 8 * 8, film.w // 8 * 8
    small = np.stack([film.raw(n, False)[0][:h, :w].reshape(h // 8, 8, w // 8, 8).mean((1, 3)) for n in numbers])
    count = len(small)
    step = np.abs(np.diff(small, axis=0)).mean((1, 2))
    cuts = [0]
    for i in range(1, count):
        near = np.r_[step[max(0, i - 5):i - 1], step[i:i + 4]]
        if step[i - 1] > max(12, 3 * np.median(near) + 4) and i - cuts[-1] > 3:
            cuts.append(i)
    far = np.zeros(count)
    if count > 24:
        far[12:-12] = np.abs(small[24:] - small[:-24]).mean((1, 2))

    def part(a, b):
        inner = range(a + 30, b - 30)
        at = max(inner, key=lambda i: far[i]) if len(inner) else None
        return part(a, at) + part(at, b) if at is not None and far[at] > 20 else [(numbers[a], numbers[b - 1])]
    out = []
    for a, b in (scene for a, b in zip(cuts, cuts[1:] + [count]) for scene in part(a, b)):
        parts = (b - a) // LONGEST + 1
        edges = [a + (b - a + 1) * i // parts for i in range(parts + 1)]
        out += [(i, j - 1) for i, j in zip(edges, edges[1:])]
    return out


def scenes():
    """(film, first, last, use) of every scene. A whole scene is for one use: train, valid or test."""
    kept = WORK / 'scenes.json'
    if kept.exists():
        return [tuple(row) for row in json.loads(kept.read_text())]
    with multiprocessing.get_context('spawn').Pool(10) as pool:
        found = dict(zip(FILMS, pool.map(stretches, FILMS, 1)))
    groups = {}
    for name in (name for name in FILMS if name not in TWICE):
        place = re.match(SAME_PLACE, name)
        for i, (a, b) in enumerate(found[name]):
            if b - a >= 7:
                groups.setdefault(place[1] if place else f'{name} {i}', []).append((name, int(a), int(b)))
    out, rest = [], []
    for rows in groups.values():
        judged = any(a <= n <= b for name, a, b in rows for n in JUDGED.get(name, ()))
        if judged:
            out += [(*row, 'test') for row in rows]
        else:
            rest.append(rows)
    np.random.default_rng(202612).shuffle(rest)
    for i, rows in enumerate(rest):
        out += [(*row, 'valid' if i < len(rest) // 12 else 'train') for row in rows]
    kept.write_text(json.dumps(sorted(out)))
    return sorted(out)


PARTS = 4


def still_parts():
    """Each part of the pool that stills.py made: its rows (film, picture, use, pictures put together, its first column)
    and its stills. One of a film that is less high is mirrored below."""
    for part in range(PARTS):
        rows = json.loads((WORK / f'pool/{part}.json').read_text())
        bright = np.memmap(WORK / f'pool/{part}.y', np.uint8, 'r').reshape(len(rows), STILL_H * TIMES, STILL_W * TIMES)
        colour = np.memmap(WORK / f'pool/{part}.c', np.uint8, 'r').reshape(len(rows), 2, STILL_H * 2, STILL_W * 2)
        yield rows, bright, colour


def shots_in(folder):
    """(path, film, first picture, brightness, colour, top, left) of each shot there: a picture after another, 320 of the
    disc's points wide, from that row and column on. Its name is FILM-FIRST-TOP-LEFT."""
    for path in sorted((WORK / folder).glob('*.c')):
        film, *numbers = path.stem.split('-')
        first, top, left = map(int, numbers)
        colour = np.memmap(path, np.uint8, 'r')
        bright = np.memmap(path.with_suffix('.y'), np.uint8, 'r')
        count = int((WORK / folder / f'{path.stem}.n').read_text())
        high = len(bright) // count // (STILL_W * TIMES)
        yield (path, film, first, bright.reshape(count, high, STILL_W * TIMES),
               colour.reshape(count, 2, high // 2, STILL_W * 2), top, left)


def taught_shots(uses):
    if os.environ.get('ONLY'): return [(f, a, *rest) for _, f, a, *rest in shots_in('taught') if f in os.environ['ONLY'].split(',')]
    """The taught shots, from taught/: (film, first picture, brightness, colour, top, left). One in ten of those of scenes to
    learn from is kept out to check with, whichever the others are."""
    out = []
    for path, film, first, *rest in shots_in('taught'):
        start, use = next((a, use) for name, a, b, use in scenes() if name == film and a <= first <= b)
        if use == 'train' and zlib.crc32(f'{film}-{start}'.encode()) % 10 == 0:
            use = 'valid'
        if use in uses:
            out.append((film, first, *rest))
    return out


# Light letters on black, (film, first, last): pages.py. The taught shots have none, and a net that was asked for detail and
# never saw one drew false lines round every letter.
PAGES = (('CAR_1209', 44, 92), ('CAR_1209', 130, 198), ('CAR_1209', 408, 485), ('JENOVA_E', 40, 160), ('ENDING3E', 990, 1100))
# Taught shots of another game's films of the same kind, for the made lessons: a folder of FILM-FIRST.y and .c, 1280 x 640
MORE = os.environ.get('MORE_SHOTS')
NOT_MORE = {'opening-0196', 'opening-2742', 'opening-2779'}


def more_shots():
    for path in sorted(Path(MORE).glob('*.c')) if MORE else ():
        if path.stem not in NOT_MORE:
            yield (np.memmap(path.with_suffix('.y'), np.uint8, 'r').reshape(-1, 640, 1280),
                   np.memmap(path, np.uint8, 'r').reshape(-1, 2, 320, 640))


def as_still(plane, times):
    """A plane of a picture, or its left part, mirrored below to a still's height."""
    more = STILL_H * times - plane.shape[-2]
    room = [(0, 0)] * (plane.ndim - 2) + [(0, more), (0, 0)]
    return np.pad(plane, room, mode='symmetric') if more else plane


class Lessons:
    """Made lessons (lessons.c): in, ways to the picture before, and the clean brightness and colour asked for."""

    def __init__(self, uses=('train',), taught=False):
        self.stills = []                # each a brightness and a colour that lie in one piece
        taught = [shot[2:4] for shot in taught_shots(uses)] + (list(more_shots()) if 'train' in uses else []) if taught else []
        for y, c in taught:
            for i in range(3, len(y), 6):   # one of six pictures: more are much the same
                self.stills.append((np.ascontiguousarray(as_still(y[i], TIMES)), np.ascontiguousarray(as_still(c[i], 2))))
        for rows, y, c in still_parts() if not taught else ():
            self.stills += [(y[i], c[i]) for i, row in enumerate(rows) if row[2] in uses]
        self.places = [(ctypes.c_void_p * len(self.stills))(*(still[n].ctypes.data for still in self.stills))
                       for n in (0, 1)]
        self.lib = library('lessons.dylib', [HERE / 'lessons.c', MOTION], '-ffast-math')
        self.lib.lesson_make.argtypes = [ctypes.c_ulonglong, POINTER, POINTER, ctypes.c_int, ctypes.c_float,
                                         ctypes.c_int] + [POINTER] * 4
        self.lib.lesson_make.restype = None
        self.taps = np.load(WORK / 'taps.npy').astype(np.float64)
        self.soften(0)
        films = sorted({name for name, *_ in scenes()})
        coarse = [np.loadtxt(WORK / f'films/{film}.txt', dtype=int, ndmin=2)[:, 3] for film in films]
        self.coarse = [c[c <= MOST_COARSE] for c in coarse if (c <= MOST_COARSE).any()]

    def soften(self, part):
        """How the stills are made small: as was fitted to the disc, or that much on the way to a plain mean."""
        plain = np.r_[np.zeros(4), np.full(4, .25), np.zeros(4)]
        taps = (self.taps + part * (plain - self.taps)).astype(np.float32)
        self.lib.lesson_kernel(pointer(taps), pointer(taps))

    def one(self, seed):
        rng = np.random.default_rng(seed)
        given = np.empty((FRAMES, SIDE, SIDE, INPUTS), np.float32)
        ways = np.empty((FRAMES, SIDE, SIDE, 2), np.int16)
        bright = np.empty((FRAMES, 4 * SIDE, 4 * SIDE), np.uint8)
        colour = np.empty((FRAMES, 2 * SIDE, 2 * SIDE, 2), np.int8)
        noise = float(rng.uniform(.1, 1.5))
        coarse = int(rng.choice(self.coarse[rng.integers(len(self.coarse))]))
        self.lib.lesson_make(seed, *self.places, len(self.stills), noise, coarse,
                             *map(pointer, (given, ways, bright, colour)))
        return given, ways, bright, colour, np.ones((FRAMES, SIDE, SIDE), np.uint8)


class Holds:
    """Lessons of the disc's own pictures, where they stand. What is asked for is the still that was made of all of them,
    and it counts only where the picture is sure to stand (the fifth array)."""

    def __init__(self, uses=('train',)):
        from scipy import ndimage
        self.image = ndimage
        self.motion = Motion()
        self.films = OrderedDict()
        self.parts = list(still_parts())
        self.at = [(p, i, row[0], row[1], row[4]) for p, (rows, _, _) in enumerate(self.parts)
                   for i, row in enumerate(rows) if row[2] in uses and row[3] > 4.5
                   and not any(a <= row[1] <= b for a, b in NOT_HELD.get(row[0], ()))]

    def film(self, name):
        film = self.films.pop(name, None) or Film(name)
        self.films[name] = film
        if len(self.films) > 12:
            self.films.popitem(last=False)
        return film

    def calm(self, plane):
        return self.image.gaussian_filter(plane, (0, 1, 1) if plane.ndim == 3 else 1.5)

    def _stands(self, film, frame, still):
        apart = self.image.maximum_filter(abs(self.calm(film.bright(frame)) - self.calm(film.bright(still))), 5)
        colour = abs(self.calm(film.colour(frame)) - self.calm(film.colour(still))).max(0)
        return (apart < 1.6) & (np.repeat(np.repeat(colour, 2, 0), 2, 1) < 2.5)

    def _place(self, rng, sure, picture, left_most):
        """Of a dozen places, the one with the most to see that is sure to stand."""
        best = None
        for _ in range(12):
            top = 2 * rng.integers(0, (picture.shape[0] - SIDE) // 2 + 1)
            left = left_most + 2 * rng.integers(0, (STILL_W - SIDE) // 2 + 1)
            here = sure[top:top + SIDE, left:left + SIDE].mean()
            score = here * min(30, picture[top:top + SIDE, left:left + SIDE].std())
            if here > .5 and (best is None or score > best[0]):
                best = score, top, left
        return best and best[1:]

    def one(self, seed):
        rng = np.random.default_rng(seed)
        while True:
            part, row, name, still, left_most = self.at[rng.integers(len(self.at))]
            film = self.film(name)
            first = still - int(rng.integers(0, FRAMES))
            frames = range(first - 2, first + FRAMES + 2)
            if any(n not in film.at for n in frames):
                continue
            sure = np.stack([self._stands(film, first + t, still) for t in range(FRAMES)])
            place = self._place(rng, sure.all(0), film.bright(still), left_most)
            if place:
                break
        top, left = place
        cut = np.s_[top:top + SIDE, left:left + SIDE]
        near = Near(film, frames, top, left)
        given = np.empty((FRAMES, SIDE, SIDE, INPUTS), np.float32)
        ways = np.empty((FRAMES, SIDE, SIDE, 2), np.int16)
        for t in range(FRAMES):
            given[t], ways[t] = near.laid(self.motion, first + t)
        _, ys, cs = self.parts[part]
        left -= left_most
        y = ys[row][4 * top:4 * (top + SIDE), 4 * left:4 * (left + SIDE)]
        c = cs[row][:, 2 * top:2 * (top + SIDE), 2 * left:2 * (left + SIDE)].transpose(1, 2, 0).astype(np.int16) - 128
        return (given, ways, np.repeat(y[None], FRAMES, 0), np.repeat(c[None].astype(np.int8), FRAMES, 0),
                sure[(slice(None), *cut)].astype(np.uint8))


class Near:
    """A lesson's place in some of a film's pictures, and enough round it for the search of motion, so that not all of
    every picture has to be searched."""
    ROUND = 48                          # a search goes 32 points and more

    def __init__(self, film, numbers, top, left):
        a, b = max(0, top - self.ROUND) // 8 * 8, max(0, left - self.ROUND) // 8 * 8
        cut = np.s_[a:min(film.h, top + SIDE + self.ROUND) // 8 * 8, b:min(film.w, left + SIDE + self.ROUND) // 8 * 8]
        self.inner = np.s_[top - a:top - a + SIDE, left - b:left - b + SIDE]
        self.dots = {n: np.ascontiguousarray(film.dots(n)[cut]) for n in numbers}
        self.bright = {n: np.ascontiguousarray(film.bright(n)[cut]) for n in numbers}

    def laid(self, motion, number):
        laid, back = lay_around(motion, self.dots, self.bright, number)
        return laid[self.inner], back[self.inner]


class Clips:
    """Lessons of the disc's own pictures, moving or not, and what is asked for is the shot with the detail that was put
    into it (taught/)."""

    PAGES_PART = .15                    # of these lessons

    def __init__(self, uses=('train',)):
        self.motion = Motion()
        self.shots = [shot for shot in taught_shots(uses) if len(shot[2]) >= 7]
        lengths = np.array([len(shot[2]) for shot in self.shots], float)
        self.often = lengths / lengths.sum()
        pages = [shot[1:] for shot in shots_in('pages')] if 'train' in uses and not os.environ.get('ONLY') else []
        if pages:
            self.shots += pages
            self.often = np.r_[(1 - self.PAGES_PART) * self.often, np.full(len(pages), self.PAGES_PART / len(pages))]
        self.films = {shot[0]: Film(shot[0]) for shot in self.shots}

    def one(self, seed):
        rng = np.random.default_rng(seed)
        name, first, ys, cs, up, aside = self.shots[rng.choice(len(self.shots), p=self.often)]
        film, high = self.films[name], ys.shape[1] // TIMES
        # a short shot is gone through and then stands, which the disc's pictures do as well
        begin = int(rng.integers(0, max(1, len(ys) - FRAMES + 1)))
        numbers = [min(begin + t, len(ys) - 1) for t in range(FRAMES)]
        whole = film.bright(first + numbers[FRAMES // 2])[up:up + high, aside:aside + STILL_W]
        places = [(2 * rng.integers(0, (high - SIDE) // 2 + 1), 2 * rng.integers(0, (STILL_W - SIDE) // 2 + 1))
                  for _ in range(3)]
        top, left = max(places, key=lambda at: min(30, whole[at[0]:at[0] + SIDE, at[1]:at[1] + SIDE].std()))
        near = Near(film, [n for n in range(first + numbers[0] - 2, first + numbers[-1] + 3) if n in film.at],
                    up + top, aside + left)
        given = np.empty((FRAMES, SIDE, SIDE, INPUTS), np.float32)
        ways = np.zeros((FRAMES, SIDE, SIDE, 2), np.int16)
        for t, n in enumerate(numbers):
            if t and n == numbers[t - 1]:
                given[t] = given[t - 1]
                continue
            given[t], ways[t] = near.laid(self.motion, first + n)
        y = ys[numbers, 4 * top:4 * (top + SIDE), 4 * left:4 * (left + SIDE)]
        c = cs[numbers, :, 2 * top:2 * (top + SIDE), 2 * left:2 * (left + SIDE)].transpose(0, 2, 3, 1)
        return given, ways, y, (c.astype(np.int16) - 128).astype(np.int8), np.ones((FRAMES, SIDE, SIDE), np.uint8)


def lay_around(motion, dots, bright, number):
    """A picture's numbers with its neighbours' laid over it, as window.c does it, and each point's way to the picture
    before. A neighbour that is not in `dots` is the picture itself."""
    h, w, _ = dots[number].shape
    laid = np.empty((h, w, INPUTS), np.float32)
    laid[..., :4] = dots[number]
    way = np.full((h, w, 2), NOWHERE, np.int16)
    for n, step in enumerate(AROUND):
        other = number + step
        if other not in dots:
            laid[..., 4 + 4 * n:8 + 4 * n] = dots[number]
            continue
        cells = motion.find(bright[number], bright[other])
        laid[..., 4 + 4 * n:8 + 4 * n] = motion.lay_over(dots[number], dots[other], cells)
        if step == -1:
            way = by_point(cells, h, w)
    return laid, way


def _teach(uses, seed, step, queue, real, taught):
    lessons, holds = Lessons(uses, taught), (Clips if taught else Holds)(uses) if real else None
    while True:
        lessons.soften(np.random.default_rng(seed).uniform(0, .6))
        is_real = real and np.random.default_rng(seed + 7).random() < real
        queue.put((holds if is_real else lessons).one(seed))
        seed += step


class Feed:
    """Batches of lessons from a few processes. Each has seeds of its own, so no lesson comes twice. `real` is the part
    of them that is the disc's own pictures. `taught`: all of them ask for the taught shots."""

    def __init__(self, uses=('train',), workers=4, start=10**6, ahead=48, real=0., taught=False):
        context = multiprocessing.get_context('spawn')
        self.queue = context.Queue(ahead)
        self.workers = [context.Process(target=_teach, args=(uses, start + i, workers, self.queue, real, taught), daemon=True)
                        for i in range(workers)]
        for worker in self.workers:
            worker.start()

    def batch(self, size):
        return [np.stack(arrays) for arrays in zip(*(self.queue.get() for _ in range(size)))]

    def stop(self):
        for worker in self.workers:
            worker.terminate()
