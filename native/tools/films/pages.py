"""pages.py CHECKPOINT:WIDTH: the pages of letters on black (PAGES in kit.py) as that net draws them, to pages/: the example for
a net that is taught detail. It has to be one that draws them clean."""
import sys

import numpy as np

from judge import draw
from kit import PAGES, STILL_W, TIMES, WORK, Film


def main(name):
    out = WORK / 'pages'
    out.mkdir(exist_ok=True)
    for film, first, last in PAGES:
        pictures = draw(name, film, first, last - first + 1).astype(np.float32)
        bright = pictures @ np.array([.299, .587, .114], np.float32)
        colour = np.stack([.5643 * (pictures[..., 2] - bright), .7133 * (pictures[..., 0] - bright)], 1)
        n, _, h, w = colour.shape
        colour = colour.reshape(n, 2, h // 2, 2, w // 2, 2).mean((3, 5))
        for left in range(0, Film(film).w, STILL_W):
            path = out / f'{film}-{first:04}-0-{left}.c'
            here = np.s_[..., left * TIMES:(left + STILL_W) * TIMES]
            np.clip(bright[here] + .5, 0, 255).astype(np.uint8).tofile(path.with_suffix('.y'))
            path.with_suffix('.n').write_text(str(n))
            np.clip(colour[..., left * 2:(left + STILL_W) * 2] + 128.5, 0, 255).astype(np.uint8).tofile(path)
            print(path.stem, n, 'pictures', flush=True)


if __name__ == '__main__':
    main(sys.argv[1])
