"""stills.py: the clean stills that the lessons are made of. In order:

  stills.py frames       the films' pictures, and the scenes shared out (scenes.json)
  stills.py draw PART    a quarter of the stills, PART 0 to 3, by the large net, whose numbers are in net.bin
  stills.py taps         how a still is made small so that it is like the disc's frame

A still is drawn from a frame and those near it put together, each laid over it along its motion, so what the packing did
to one alone is gone: most of these films moves. The large net draws it from four sides, and its light and colour are held to the disc's.
"""
import json
import sys

import numpy as np
from scipy import ndimage

from kit import (NOWHERE, PARTS, STILL_H, STILL_W, TIMES, WORK, Film, Motion, as_still, by_point, scenes,
                 still_parts, unpack_films)

APART = 16                      # pictures from one still to the next, about


def calm(plane):
    return ndimage.gaussian_filter(plane, (0, 1, 1) if plane.ndim == 3 else 1.5)


def put_together(motion, film, still, first, last):
    """The picture's brightness and colour as the mean of it and up to eight pictures each way, laid over it along their
    motion, for as long as each point stays as it is, and of how many pictures that is. A point that moved is read from
    between others, which softens it a little: it counts for half."""
    now, level = film.dots(still), film.bright(still)
    h, w = level.shape
    calm_now = calm(255 * now[..., 1:].transpose(2, 0, 1))
    total, count = np.zeros((h, w, 4), np.float32), np.ones((h, w), np.float32)
    for way in (-1, 1):
        same = np.ones((h, w), np.float32)
        for step in range(1, 9):
            frame = still + way * step
            if not first <= frame <= last or frame not in film.at:
                break
            cells = motion.find(level, film.bright(frame))
            laid, ways = motion.lay_over(now, film.dots(frame), cells), by_point(cells, h, w)
            off = abs(calm(255 * laid[..., 1:].transpose(2, 0, 1)) - calm_now)
            off = np.maximum(ndimage.maximum_filter(off[0], 5) - 1.5, off[1:].max(0) - 2.5)
            same = np.minimum(same, np.clip(1 - off / 2, 0, 1) * (ways[..., 0] != NOWHERE))
            if same.mean() < .02:
                break
            part = same * np.where((ways != 0).any(-1), .5, 1)
            total += part[..., None] * (laid - now)
            count += part
    total *= 255 / count[..., None]
    colour = total[..., 2:].reshape(h // 2, 2, w // 2, 2, 2).mean((1, 3)).transpose(2, 0, 1)
    return film.rough(still) + total[..., 0], film.colour(still) + colour, count


def large_net():
    """realesr-general-x4v3 of Real-ESRGAN, from net.bin: how many layers, then for each the numbers a dot has going in
    and coming out, its weights, what is added, and the slopes below nothing."""
    import mlx.core as mx
    mx.set_memory_limit(5 * 2**30)
    mx.set_cache_limit(2**30)
    data, at, layers = (WORK / 'net.bin').read_bytes(), 4, []

    def numbers(count):
        nonlocal at
        at += 4 * count
        return mx.array(np.frombuffer(data, '<f4', count, at - 4 * count)).astype(mx.float16)

    for _ in range(int.from_bytes(data[:4], 'little')):
        inputs, outputs = np.frombuffer(data, '<i4', 2, at)
        at += 8
        weight = numbers(int(9 * inputs * outputs)).reshape(3, 3, int(inputs), int(outputs)).transpose(3, 0, 1, 2)
        layers.append((weight, numbers(int(outputs)), numbers(int(outputs))))

    def large(x):
        h = x.astype(mx.float16)
        for i, (weight, add, slope) in enumerate(layers):
            h = mx.conv2d(h, weight, padding=1) + add
            h = mx.where(h > 0, h, h * slope) if i < len(layers) - 1 else h
        n, height, width, _ = h.shape
        h = h.reshape(n, height, width, 3, 4, 4).transpose(0, 1, 4, 2, 5, 3).reshape(n, 4 * height, 4 * width, 3)
        return mx.clip(h + mx.repeat(mx.repeat(x, 4, 1), 4, 2), 0, 1).astype(mx.float32)

    apart = mx.array([[.299, .587, .114], [-.1687359, -.3312641, .5], [.5, -.4186876, -.0813124]])

    @mx.compile
    def draw(x):
        turned = (large(x) + large(x[:, :, ::-1])[:, :, ::-1] + large(x[:, ::-1])[:, ::-1]
                  + large(x[:, ::-1, ::-1])[:, ::-1, ::-1])
        return (turned * .25) @ apart.T
    return lambda picture: np.array(draw(mx.array(picture[None].astype(np.float32)))[0]) * 255


def joined(bright, colour):
    blue, red = np.repeat(np.repeat(colour, 2, 1), 2, 2)
    return np.clip(np.stack([bright + 1.402 * red, bright - .3437 * blue - .7143 * red, bright + 1.772 * blue], -1),
                   0, 255) / 255


def held_to(large, small, blur):
    """The large plane with the small one's level."""
    h, w = small.shape
    apart = ndimage.gaussian_filter(small - large.reshape(h, 4, w, 4).mean((1, 3)), blur)
    return large + ndimage.zoom(apart, 4, order=1, grid_mode=True, mode='nearest')


def draw(part):
    net, motion = large_net(), Motion()
    jobs = [(film, int(still), first, last, use) for film, first, last, use in scenes()
            for still in sorted({int(n) for n in np.linspace(first, last, max(1, round((last - first) / APART)) + 2)[1:-1]})
            if still in Film(film).at]
    jobs = jobs[part::PARTS]
    (WORK / 'pool').mkdir(exist_ok=True)
    rows, films = [], {}
    with (open(WORK / f'pool/{part}.y', 'wb') as ys, open(WORK / f'pool/{part}.c', 'wb') as cs,
          open(WORK / f'pool/{part}.lr', 'wb') as small):
        for i, (name, still, first, last, use) in enumerate(jobs):
            film = films.pop(name, None) or Film(name)
            films[name] = film
            bright, colour, count = put_together(motion, film, still, first, last)
            if bright.std() < 6:        # an even picture teaches nothing
                continue
            drawn = net(joined(bright, colour))
            h, w = bright.shape
            half = drawn[..., 1:].reshape(h * 2, 2, w * 2, 2, 2).mean((1, 3)).transpose(2, 0, 1)
            large = np.clip(held_to(drawn[..., 0], bright, 3) + .5, 0, 255).astype(np.uint8)
            half = np.stack([held_to(half[n], colour[n], 2) for n in (0, 1)])
            half = np.clip(half + 128.5, 0, 255).astype(np.uint8)
            for left in range(0, w, STILL_W):
                here, there = np.s_[..., left * 4:(left + STILL_W) * 4], np.s_[..., left * 2:(left + STILL_W) * 2]
                ys.write(as_still(large[here], TIMES).tobytes())
                cs.write(as_still(half[there], 2).tobytes())
                own = as_still(bright[:, left:left + STILL_W], 1)
                small.write(np.round(own * 100).astype(np.int16).tobytes())
                rows.append((name, still, use, float(count.mean()), left))
            if i % 50 == 0:
                print(f'{i / len(jobs):.0%} of {len(jobs)}', flush=True)
    (WORK / f'pool/{part}.json').write_text(json.dumps(rows))
    print(len(rows), 'stills of', np.mean([row[3] for row in rows]), 'pictures each')


def taps():
    """Twelve weights, the same down and across, that make the first part's stills most like the disc's frames."""
    from scipy.optimize import minimize
    rows, stills, _ = next(still_parts())
    small = np.memmap(WORK / 'pool/0.lr', np.int16, 'r').reshape(len(rows), -1)
    given, wanted = [], []
    for i in range(0, len(rows), 8):
        padded = np.pad(np.asarray(stills[i], np.float32), 4, mode='edge')
        views = np.lib.stride_tricks.sliding_window_view(padded, (12, 12))[::TIMES, ::TIMES][:STILL_H, :STILL_W]
        views = views + views[:, :, ::-1] + views[..., ::-1] + views[:, :, ::-1, ::-1]
        some = np.random.default_rng(i).integers(0, STILL_H * STILL_W, 2500)
        given.append(views[:, :, :6, :6].reshape(-1, 36)[some] / 4)
        wanted.append(small[i][some] / 100.)
    given, wanted = np.concatenate(given).astype(np.float64), np.concatenate(wanted)

    def half(free):
        return np.r_[free, 1 - free.sum()]

    def cost(free):
        apart = given @ np.outer(half(free), half(free)).ravel() - wanted
        return (apart * apart).mean() + 60 * np.sum(np.diff(half(free), 2)**2)

    found = half(minimize(cost, np.array([0, 0, 0, .02, .48]), method='BFGS').x)
    found = np.r_[found, found[::-1]] / 2
    np.save(WORK / 'taps.npy', found.astype(np.float32))
    print(found.round(4))


if __name__ == '__main__':
    if sys.argv[1:] == ['frames']:
        unpack_films()
        print(len(scenes()), 'scenes')
    elif sys.argv[1:] == ['taps']:
        taps()
    elif len(sys.argv) == 3 and sys.argv[1] == 'draw':
        draw(int(sys.argv[2]))
    else:
        sys.exit(__doc__)
