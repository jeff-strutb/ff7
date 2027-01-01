"""The net that draws from five pictures, in MLX, number for number what window.c and the GPU make of the same weights."""
import os
import struct

import mlx.core as mx
import mlx.nn as nn
import numpy as np

from kit import INPUTS, NOWHERE, TIMES

BACK, OUTPUTS, DEEP = 28, 24, 5
MOST = 16                       # frames that the picture drawn last can stand for, as MOST_FRAMES in window.c

# Of likeness(), as in window.c: the most it says, and how many levels off the frame before and the picture drawn last
# are when it says nothing.
SURE, APART, SLIPPED = 20., 4., 6.
DRIFT, DRIFTING = 4, 3          # of tears(): quarters of a dot that are a slow drift, and how many cells round one that do
CELL = 4                        # dots of a cell that moves as one, as MOTION_CELL


def enlarged(c):
    """Colour (batch, h, w, n) evenly enlarged by two, as wider() in enlarge.h does it."""
    for axis in (1, 2):
        n = c.shape[axis]
        before = mx.concatenate([mx.take(c, mx.array([0]), axis), mx.take(c, mx.arange(n - 1), axis)], axis)
        after = mx.concatenate([mx.take(c, mx.arange(1, n), axis), mx.take(c, mx.array([n - 1]), axis)], axis)
        shape = list(c.shape)
        shape[axis] *= 2
        c = mx.stack([.25 * before + .75 * c, .75 * c + .25 * after], axis + 1).reshape(shape)
    return c


def spread(x, times):
    """The numbers of a dot side by side, as the dots that take its place."""
    n, h, w, c = x.shape
    kinds = c // (times * times)
    return x.reshape(n, h, w, times, times, kinds).transpose(0, 1, 3, 2, 4, 5).reshape(n, h * times, w * times, kinds)


class Net(nn.Module):
    """Seven layers. In go five frames laid over the middle one (four numbers each), and the picture drawn last, laid
    over it too, with how many frames it stands for in each quarter of a dot. Out comes the picture. What is drawn is the
    mean of that and the one drawn last, each for as many frames as it stands for, where likeness() finds that it holds.
    A net that was let say how far it holds learnt to let go of it everywhere, and still drawings shimmered."""

    def __init__(self, width):
        super().__init__()
        self.a = nn.Conv2d(INPUTS + BACK, width, 3, padding=1)
        self.b = [nn.Conv2d(width, width, 3, padding=1) for _ in range(DEEP)]
        self.c = nn.Conv2d(width, OUTPUTS, 3, padding=1)
        self.more = [[nn.Conv2d(width, width, 3, padding=1), nn.Conv2d(width, width, 3, padding=1)] for _ in range(int(os.environ.get('DEEPER', 0)))]
        for pair in self.more: pair[1].weight, pair[1].bias = pair[1].weight * 0, pair[1].bias * 0
        self.still = bool(os.environ.get('STILL'))
        self.noise = int(os.environ.get('NOISE', 0))
        if self.noise: self.n = nn.Conv2d(self.noise, width, 3, padding=1); self.n.weight = self.n.weight * .03

    def __call__(self, x, back):
        h = self.a(mx.concatenate([x, back], -1))
        if self.noise: h = h + self.n(mx.random.normal((*x.shape[:3], self.noise), key=mx.random.key(5) if self.still else None))
        first = h
        for i, layer in enumerate(self.b):
            h = layer(h)
            h = nn.relu(h) if i < DEEP - 1 else h + first
        for one, two in self.more: h = h + two(nn.relu(one(h)))
        out = self.c(h)
        sure = likeness(x, back, out)
        holds = .5 + .5 * sure / (1 + mx.abs(sure))
        frames = spread(holds * MOST * back[..., 24:], 2)
        stays = frames / (frames + 1)
        fine = mx.repeat(mx.repeat(stays, 2, 1), 2, 2)
        bright, colour = spread(out[..., :16], TIMES), enlarged(x[..., 2:4]) + spread(out[..., 16:], 2)
        return (bright + fine * (spread(back[..., :16], TIMES) - bright),
                colour + stays * (spread(back[..., 16:24], 2) - colour), mx.minimum(frames + 1, MOST))

    def save_model(self, path):
        """As the game reads it: channels, layers, inputs, then each layer's weights and what is added."""
        with open(path, 'wb') as f:
            f.write(struct.pack('<4s3I', b'FF7W', self.a.weight.shape[0], DEEP + 2, INPUTS + BACK))
            for layer in (self.a, *self.b, self.c):
                for values in (layer.weight.transpose(1, 2, 3, 0), layer.bias):
                    values = np.array(values).astype('<f4')
                    assert np.isfinite(values).all()
                    values.tofile(f)


def likeness(x, back, out):
    """How well the picture drawn last fits this frame: SURE where nothing differs, less the more it does, and -SURE at
    most. Two things tell: the frame before, laid over this one, in the mean of five by five dots; and the picture itself
    beside what the net now draws, in that of three by three. The second finds a drift too slow to show between two
    frames, before it adds up to a slip. Nothing is learnt through this, or the net would learn to be let go."""
    n, h, w, _ = x.shape
    even = enlarged(x[..., 2:4]).reshape(n, h, 2, w, 2, 2).mean((2, 4))
    slip = mx.concatenate([(back[..., :16] - out[..., :16]).mean(-1, keepdims=True),
                           (back[..., 16:24] - out[..., 16:]).reshape(n, h, w, 4, 2).mean(-2) - even], -1)
    apart = mx.maximum(mean_round(x[..., 5:8] - x[..., 1:4], 2) / APART, mean_round(slip, 1) / SLIPPED)
    return mx.stop_gradient(SURE * mx.clip(1 - 255 * apart, -1, 1))


def mean_round(apart, near):
    """How far three numbers are off, together, in the mean of the dots round each, `near` to each side."""
    side = 2 * near + 1
    padded = mx.pad(apart, ((0, 0), (near, near), (near, near), (0, 0)), mode='edge')
    rows = sum(padded[:, i:i + apart.shape[1]] for i in range(side))
    return mx.abs(sum(rows[:, :, i:i + apart.shape[2]] for i in range(side)) / side**2).sum(-1, keepdims=True)


def nothing_drawn(x):
    """What stands in for the picture drawn last where there is none: the frame itself."""
    return mx.concatenate([mx.repeat(x[..., 1:2], 16, -1), mx.tile(x[..., 2:4], (1, 1, 1, 4)),
                           mx.zeros((*x.shape[:3], 4))], -1)


def tears(none, ways):
    """Where a cell has moved and one round it has not moved with it: the old picture has a step there. And where a cell
    seems to stand but several round it drift, for then it most likely does too."""
    cells = mx.where(none, 9999, ways)[:, ::CELL, ::CELL]
    padded = mx.pad(cells, ((0, 0), (1, 1), (1, 1), (0, 0)), mode='edge')
    h, w = cells.shape[1:3]
    apart = mx.stack([mx.abs(padded[:, j:j + h, i:i + w] - cells).max(-1) for j in range(3) for i in range(3)]).max(0)
    size = mx.abs(padded).max(-1)
    drifts = (size > 0) & (size <= DRIFT)
    drifting = sum(drifts[:, j:j + h, i:i + w].astype(mx.int32) for j in range(3) for i in range(3))
    torn = (apart > 0) & ((cells != 0).any(-1) | (drifting >= DRIFTING))
    return mx.repeat(mx.repeat(torn, CELL, 1), CELL, 2)[:, :ways.shape[1]]


def carried(bright, colour, frames, ways, x):
    """The picture drawn last and what it stands for, laid over the frame x along the ways: quarters of a dot, so whole
    large dots."""
    n, h, w, _ = x.shape
    none = ways[..., :1] == NOWHERE
    ways = mx.where(ways == NOWHERE, 0, ways.astype(mx.int32))
    wx, wy = ways[..., 0], ways[..., 1]
    whole = 1 - tears(none, ways).astype(mx.float32)    # and less than whole beside a tear, or its edge would show
    whole = whole * mx.maximum(2 * mean_round(whole[..., None], 2)[..., 0] - 1, 0)
    row, column = mx.arange(h)[None, :, None], mx.arange(w)[None, None, :]
    out = []

    def pick(times, j, i, dx, dy):
        y = mx.clip(times * row + j + dy, 0, times * h - 1)
        return (y * (times * w) + mx.clip(times * column + i + dx, 0, times * w - 1)).reshape(n, -1)

    flat = bright.reshape(n, -1)
    for j in range(TIMES):
        for i in range(TIMES):
            out.append(mx.take_along_axis(flat, pick(TIMES, j, i, wx, wy), 1).reshape(n, h, w))
    flat, count, counts = colour.reshape(n, -1, 2), frames.reshape(n, -1), []
    for j in range(2):
        for i in range(2):
            at = pick(2, j, i, (wx + 1) >> 1, (wy + 1) >> 1)
            counts.append(whole * mx.take_along_axis(count, at, 1).reshape(n, h, w) / MOST)
            at = mx.broadcast_to(at[..., None], (n, h * w, 2))
            both = mx.take_along_axis(flat, at, 1).reshape(n, h, w, 2)
            out += [both[..., 0], both[..., 1]]
    return mx.where(none, nothing_drawn(x), mx.stack(out + counts, -1))


def begun(path, width):
    """A net to start from. `path` is a checkpoint of this net or of a forerunner: with fewer inputs, which start at
    nothing, or with more outputs, which are left out."""
    net = Net(width)
    old = {name: value for name, value in mx.load(path).items()}
    known = np.array(old['a.weight'])
    first = np.zeros((width, 3, 3, INPUTS + BACK), np.float32)
    first[..., :known.shape[-1]] = known
    old.update({'a.weight': mx.array(first), 'c.weight': old['c.weight'][:OUTPUTS], 'c.bias': old['c.bias'][:OUTPUTS]})
    net.load_weights(list(old.items()), strict=False)
    mx.eval(net.parameters())
    return net
