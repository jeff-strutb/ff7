"""What a window shows of a drawn picture: shaders/movie.shade in MLX, without the grain."""
import mlx.core as mx
import numpy as np

# The twelve dots that the shader reads, by the names FSR 1.0 gives them
NEAR = {'b': (0, -1), 'c': (1, -1), 'e': (-1, 0), 'f': (0, 0), 'g': (1, 0), 'h': (2, 0), 'i': (-1, 1), 'j': (0, 1),
        'k': (1, 1), 'l': (2, 1), 'n': (0, 2), 'q': (1, 2)}


def shown(picture, width, height, sharper=.32):
    """A picture (h, w, 3) of 0 to 1 in a window of that size."""
    h, w, _ = picture.shape
    return (smaller if width < w else larger)(picture, width, height, sharper)


def larger(picture, width, height, sharper):
    h, w, _ = picture.shape
    x, y = (mx.arange(width) + .5) / width * w - .5, (mx.arange(height) + .5) / height * h - .5
    left, top = mx.floor(x).astype(mx.int32), mx.floor(y).astype(mx.int32)
    p, q = (x - left)[None, :], (y - top)[:, None]
    dots = {name: picture[mx.clip(top + dy, 0, h - 1)][:, mx.clip(left + dx, 0, w - 1)]
            for name, (dx, dy) in NEAR.items()}
    light = {name: dot[..., 1] + .5 * (dot[..., 0] + dot[..., 2]) for name, dot in dots.items()}
    along_x = along_y = edge = 0
    for part, up, lf, here, rt, dn in (((1 - p) * (1 - q), 'b', 'e', 'f', 'g', 'j'), (p * (1 - q), 'c', 'f', 'g', 'h', 'k'),
                                       ((1 - p) * q, 'f', 'i', 'j', 'k', 'n'), (p * q, 'g', 'j', 'k', 'l', 'q')):
        up, lf, here, rt, dn = (light[name] for name in (up, lf, here, rt, dn))
        slope_x, slope_y = rt - lf, dn - up
        most_x = mx.maximum(mx.maximum(mx.abs(rt - here), mx.abs(here - lf)), 1 / 65536)
        most_y = mx.maximum(mx.maximum(mx.abs(dn - here), mx.abs(here - up)), 1 / 65536)
        even_x, even_y = mx.clip(mx.abs(slope_x) / most_x, 0, 1), mx.clip(mx.abs(slope_y) / most_y, 0, 1)
        along_x, along_y = along_x + slope_x * part, along_y + slope_y * part
        edge = edge + (even_x * even_x + even_y * even_y) * part
    size = along_x * along_x + along_y * along_y
    flat, over = size < 1 / 32768, 1 / mx.sqrt(mx.maximum(size, 1e-12))
    along_x, along_y = mx.where(flat, 1, along_x * over), mx.where(flat, 0, along_y * over)
    edge = .25 * edge * edge
    stretch = 1 + (1 / mx.maximum(mx.abs(along_x), mx.abs(along_y)) - 1) * edge
    squeeze, lobe = 1 - .5 * edge, .5 - .29 * edge
    total = weights = 0
    for name, (dx, dy) in NEAR.items():
        dx, dy = dx - p, dy - q
        a, b = (dx * along_x + dy * along_y) * stretch, (dy * along_x - dx * along_y) * squeeze
        far = mx.minimum(a * a + b * b, 1 / lobe)
        base, window = .4 * far - 1, lobe * far - 1
        weight = (1.5625 * base * base - .5625) * window * window
        total, weights = total + dots[name] * weight[..., None], weights + weight
    total = total / weights[..., None]
    inner = [dots[name] for name in 'fgjk']
    even = .125 * sum(inner) + .0625 * sum(dots[name] for name in 'bcehilnq')
    total = total + sharper * (total - even)
    least, most = mx.minimum(*inner[:2]), mx.maximum(*inner[:2])
    for dot in inner[2:]:
        least, most = mx.minimum(least, dot), mx.maximum(most, dot)
    return mx.clip(mx.minimum(mx.maximum(total, least), most), 0, 1)


def smaller(picture, width, height, sharper):
    """For a window with fewer dots than the picture: a mean over all that a dot of the window covers."""
    h, w, _ = picture.shape
    covers = min(w / width, 4.)

    def weights(n, of):
        apart = np.arange(of)[None] - ((np.arange(n) + .5) / n * of - .5)[:, None]
        part = np.where(abs(apart) < covers, np.sinc(apart / covers) * (.54 + .46 * np.cos(np.pi * apart / covers)), 0)
        return mx.array((part / part.sum(1, keepdims=True)).astype(np.float32))
    return mx.clip(mx.einsum('yj,xi,jic->yxc', weights(height, h), weights(width, w), picture), 0, 1)
