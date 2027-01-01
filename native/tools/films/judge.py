"""judge.py lessons|scenes NAME...: how well a net draws scenes that it was not taught with.

NAME is CHECKPOINT:WIDTH, a net in MLX, or MODELS:WIDTH, the game's own code (player.c) with the nets of a directory, in
which is cWIDTH/library.bin: save_model in net.py writes one. USE=valid takes the scenes kept for choosing; without it,
the last test's. EACH=1 adds a row for each film.

lessons: made ones, whose true pictures are known (checkpoints only). error and slope: how far light and its slopes are
  from the true ones. hold, hold lines: rms change where the true picture does not change. moving: rms error of the change
  where it does. sharpness: the lines' slopes, as a part of the true ones.
scenes: the disc's own. far, beside: rms wobble of the lines of what stands, away from and within 12 points of
  what moves. pan: the same along the motion. shown: far and beside in a window 3840 wide. sharp: rms slope of the lines.
  seams: how much more the moving parts step at the seams of the motion's cells than between them, in per cent.
  follow, rest: how far the picture made small again is from the disc's, where it changes and where not: lag, ghosts and
  invented light raise them.
All are in levels of 255; a wobble is that of one picture against the mean of the two next to it.
"""
import ctypes
import json
import multiprocessing
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from concurrent.futures.process import BrokenProcessPool
from pathlib import Path

import mlx.core as mx
import numpy as np
from scipy import ndimage

from kit import (FRAMES, HERE, MOVIE, NOWHERE, WORK, Film, Lessons, Motion, by_point, disc_films, lay_around, library, pointer,
                 scenes)
from net import Net, carried, enlarged, nothing_drawn
from window import shown

USE = os.environ.get('USE', 'test')
LIGHT = np.array([.299, .587, .114], np.float32)


def player():
    native = MOVIE.parents[1]
    apple = ('Metal', 'MetalPerformanceShaders', 'MetalPerformanceShadersGraph', 'Foundation')
    sources = [HERE / 'player.c', *(MOVIE / f'{part}.c' for part in ('sharp', 'window', 'mdec', 'motion', 'str')),
               native / 'platform/host/posix/host_posix.c', native / 'platform/host/apple/film_gpu.m']
    return library('player.dylib', sources, '-fobjc-arc', '-DFF7_FILM_COMPUTE', f'-I{native}/platform/include',
                   f'-I{native}/platform/host', *(word for name in apple for word in ('-framework', name)))


def loaded(path, width):
    net = Net(int(width))
    net.load_weights(path)
    mx.eval(net.parameters())
    return net


def joined(bright, colour):
    """As show_band in sharp.c."""
    colour = enlarged(colour)
    blue, red = colour[..., :1], colour[..., 1:]
    return mx.clip(mx.concatenate([bright + 1.402 * red, bright - .3437 * blue - .7143 * red, bright + 1.772 * blue],
                                  -1), 0, 1)


def draw_with_net(path, width, name, first, count, before=8):
    net, motion, film = loaded(path, width), Motion(), Film(name)
    draw = mx.compile(lambda x, back: net(x, back))
    out, last = [], None
    for number in range(max(1, first - before), first + count):
        near = [n for n in range(number - 2, number + 3) if n in film.at]
        dots = {n: film.dots(n) for n in near}
        given, ways = lay_around(motion, dots, {n: film.bright(n) for n in near}, number)
        given = mx.array(given[None])
        last = draw(given, nothing_drawn(given) if last is None else carried(*last, mx.array(ways[None]), given))
        mx.eval(last)
        if number >= first:
            out.append(np.array(mx.round(joined(*last[:2])[0] * 255)).astype(np.uint8))
    return np.stack(out)


def draw_with_game(path, width, name, first, count, before=8):
    lib, film = player(), Film(name)
    file = next(file for title, file, *_ in disc_films() if title == name)
    assert lib.player_open(str(Path(path).resolve()).encode(), file.encode(), film.w, film.h, int(width))
    words, out = np.empty((4 * film.h, 4 * film.w, 4), np.uint8), []
    for number in range(max(1, first - before), first + count):
        near = [film.at[n] if n in film.at else (n, 0, 0) for n in range(number - 2, number + 3)]
        codes = [np.array(film.codes[row[1]:row[1] + row[2]]) for row in near]
        assert lib.player_picture(number, (ctypes.c_void_p * 5)(*(c.ctypes.data for c in codes)),
                                  (ctypes.c_size_t * 5)(*map(len, codes)), pointer(words))
        if number >= first:
            out.append(words[..., :3].copy())
    lib.player_close()
    return np.stack(out)


def draw(name, film, first, count):
    path, width = name.rsplit(':', 1)
    return (draw_with_net if path.endswith('.safetensors') else draw_with_game)(path, width, film, first, count)


def calm(plane):
    return ndimage.gaussian_filter(plane, (0, 1, 1) if plane.ndim == 3 else 1.5)


def standing(film, number):
    """Where the drawing stands from the frame before to the one after, told by calmed pictures so that the packing's
    noise does not hide the very dots that shimmer."""
    bright = [calm(film.bright(number + n)) for n in (-1, 0, 1)]
    colour = [calm(film.colour(number + n)) for n in (-1, 0, 1)]
    pairs = ((0, 1), (1, 2), (0, 2))
    apart = np.max([abs(bright[a] - bright[b]) for a, b in pairs], 0)
    other = np.max([abs(colour[a] - colour[b]).max(0) for a, b in pairs[:2]], 0)
    still = (apart < 2.5) & (np.repeat(np.repeat(other, 2, 0), 2, 1) < 4)
    return ndimage.binary_erosion(still, iterations=2)


def at_seams(plane, mask):
    """How much the picture steps from dot to dot across the seams of the motion's cells, and as much midway between them,
    both within the mask. They are alike unless the old picture was laid over in pieces that do not fit."""
    out = np.zeros(2)
    for light, inside in ((plane, mask), (plane.T, mask.T)):
        # a seam shows along an edge as well: how the step across it differs from the steps on both sides
        step = np.abs(-light[:, :-3] + 3 * light[:, 1:-2] - 3 * light[:, 2:-1] + light[:, 3:])
        at, inside = (np.arange(step.shape[1]) + 2) % 16, inside[:, 2:-1]
        for n, places in enumerate((at == 0, (at >= 5) & (at <= 11))):
            out[n] += step[:, places][inside[:, places]].sum() / places.sum()
    return out


def grown(mask, h, w):
    H, W = mask.shape
    rows, columns = ((np.arange(h) + .5) * H / h).astype(int), ((np.arange(w) + .5) * W / w).astype(int)
    return mask[rows][:, columns]


def judge_scene(job):
    name, (title, first, last) = job
    film, motion, taps = Film(title), Motion(), np.load(WORK / 'taps.npy')
    H, W, LARGE = film.h, film.w, np.s_[:4 * film.h, :4 * film.w]
    middle = (first + last) // 2
    start = max(first + 2, middle - 5)
    end = min(last - 1, start + 9)
    pictures = draw(name, title, start - 1, end - start + 3)
    light = [picture @ LIGHT for picture in pictures]
    sharper = float(os.environ.get('SHARPER', .32))     # as the film's shader has it
    tally = {}

    def add(key, values, mask):
        total = tally.setdefault(key, [0., 0.])
        total[0] += float(values[mask].sum())
        total[1] += int(mask.sum())

    def wobble(a, b, c):
        return (b - .5 * (a + c))**2 * (2 / 3)

    for number in range(start, end + 1):
        i = number - start + 1
        bright, before = film.bright(number), film.bright(number - 1)
        still = standing(film, number)
        least, most = ndimage.minimum_filter(bright, 3), ndimage.maximum_filter(bright, 3)
        lines, beside = most - least > 40, ndimage.distance_transform_edt(still) < 12
        held = still & lines
        t = wobble(*light[i - 1:i + 2])
        add('far', t, grown(held & ~beside, 4 * H, 4 * W))
        add('beside', t, grown(held & beside, 4 * H, 4 * W))
        down, across = np.gradient(light[i])
        add('sharp', down * down + across * across, grown(lines, 4 * H, 4 * W))

        cells = motion.find(bright, before)
        four = np.repeat(before[..., None], 4, 2).copy()
        over, ways = motion.lay_over(four, four, cells), by_point(cells, H, W)
        none = ways[..., 0] == NOWHERE
        moves = ~none & (abs(calm(over[..., 0] - bright)) < 2.5) & (ways != 0).any(-1) & lines
        fine = np.repeat(np.repeat(np.where(cells == NOWHERE, 0, cells), 16, 0), 16, 1)[LARGE]
        y, x = np.mgrid[LARGE]
        follows = light[i - 1][np.clip(y + fine[..., 1], 0, 4 * H - 1), np.clip(x + fine[..., 0], 0, 4 * W - 1)]
        add('pan', (light[i] - follows)**2 / 2, grown(moves, 4 * H, 4 * W))

        moving = grown(~ndimage.binary_dilation(still, iterations=2), 4 * H, 4 * W)
        total = tally.setdefault('seams', [0., 0.])
        for n, value in enumerate(at_seams(light[i], moving)):
            total[n] += float(value)

        changes = ndimage.binary_dilation(abs(calm(bright - before)) > 6)
        views = np.lib.stride_tricks.sliding_window_view(np.pad(light[i], 4, mode='edge'), (12, 12))[::4, ::4][:H, :W]
        apart = abs(views @ taps @ taps - bright)
        add('follow', apart, changes)
        add('rest', apart, ~changes)
        if (number - start) % 5 == 2:
            a, b, c = (np.array(shown(mx.array(pictures[k].astype(np.float32) / 255), 3840, 3840 * H // W, sharper) * 255) @ LIGHT
                       for k in (i - 1, i, i + 1))
            t = wobble(a, b, c)
            add('shown far', t, grown(held & ~beside, 3840 * H // W, 3840))
            add('shown beside', t, grown(held & beside, 3840 * H // W, 3840))
    return tally


ORDER = ('far', 'beside', 'pan', 'shown far', 'shown beside', 'sharp', 'seams', 'follow', 'rest')


def summary(tallies):
    out = []
    for key in ORDER:
        total = sum(np.array(tally.get(key, (0, 0))) for tally in tallies)
        value = total[0] / max(1, total[1])
        value = {'seams': 100 * (value - 1), 'follow': value, 'rest': value}.get(key, value**.5)
        out.append(f'{key} {value:.3f}')
    return '  '.join(out)


def judge_scenes(names):
    """What was judged is kept in judged.json, so that a second call with the same net costs nothing."""
    kept = WORK / 'judged-scenes.json'
    done = json.loads(kept.read_text()) if kept.exists() else {}
    wanted = [(film, first, last) for film, first, last, use in scenes() if use == USE and last - first >= 9]
    jobs = [(name, scene) for name in names for scene in wanted]

    def key(job):
        name, scene = job
        return f'{"-".join(ORDER)} {USE} {name} {os.path.getmtime(name.rsplit(":", 1)[0])} {scene}'
    for _ in range(6):          # another program's fault can reset the GPU, which ends a process here
        todo = [job for job in jobs if key(job) not in done]
        if not todo:
            break
        try:
            with ProcessPoolExecutor(1, mp_context=multiprocessing.get_context('spawn')) as pool:
                for job, tally in zip(todo, pool.map(judge_scene, todo)):
                    done[key(job)] = tally
        except BrokenProcessPool:
            print('the GPU was reset; going on', file=sys.stderr)
        kept.write_text(json.dumps(done))
    for name in names:
        print(name, summary([done[key((name, scene))] for scene in wanted]))
    for film in sorted({scene[0] for scene in wanted}) if os.environ.get('EACH') else ():
        for name in names:
            print(' ', film, name, summary([done[key((name, scene))] for scene in wanted if scene[0] == film]))


def judge_lessons(names, count=60):
    lessons = Lessons((USE,))
    lessons = [lessons.one(9 * 10**8 + i) for i in range(count)]
    inner = np.s_[:, 32:-32, 32:-32]
    for name in names:
        net = loaded(*name.rsplit(':', 1))
        sums = np.zeros(11)
        for given, ways, bright, colour, _ in lessons:
            given, drawn, back = mx.array(given), [], nothing_drawn(mx.array(given[:1]))
            for t in range(FRAMES):
                if t:
                    back = carried(*last, mx.array(ways[t:t + 1]), given[t:t + 1])
                last = net(given[t:t + 1], back)
                drawn.append(np.array(mx.round(joined(*last[:2])[0] * 255)) @ LIGHT)
            true = joined(mx.array(bright[..., None]).astype(mx.float32) / 255,
                          mx.array(colour).astype(mx.float32) / 255)
            true, drawn = (np.array(true * 255) @ LIGHT)[inner], np.stack(drawn)[inner]
            apart = drawn - true
            change = np.diff(apart, axis=0)[2:]
            holds = np.diff(true, axis=0)[2:] == 0
            slope, drawn_slope = np.diff(true, axis=2)[3:], np.diff(drawn, axis=2)[3:]
            lines = np.abs(slope) > 12
            held_lines = holds & np.pad(lines, ((0, 0), (0, 0), (0, 1)))
            sums += [abs(apart[3:]).sum(), apart[3:].size, abs(slope - drawn_slope).sum(),
                     (change[holds]**2).sum(), holds.sum(), (change[held_lines]**2).sum(), held_lines.sum(),
                     (change[~holds]**2).sum(), (~holds).sum(), (drawn_slope[lines]**2).sum(), (slope[lines]**2).sum()]
        s = sums
        print(f'{name} error {s[0] / s[1]:.3f} slope {s[2] / s[1]:.3f} hold {(s[3] / s[4])**.5:.3f} '
              f'hold lines {(s[5] / s[6])**.5:.3f} moving {(s[7] / s[8])**.5:.3f} '
              f'sharpness {(s[9] / s[10])**.5:.3f}', flush=True)


if __name__ == '__main__':
    what, *rest = sys.argv[1:] or ['']
    if what in ('lessons', 'scenes') and rest:
        (judge_lessons if what == 'lessons' else judge_scenes)(rest)
    else:
        sys.exit(__doc__)
