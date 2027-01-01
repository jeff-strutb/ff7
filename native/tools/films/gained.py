"""gained.py CHECKPOINT:WIDTH...: how much of the taught shots' detail a net draws by itself.

It is asked of the shots kept for checking; with USE=train, of some that it was taught with.
fine: the picture's finest part (all that a blur of 1.5 dots takes away), as a part of the taught shot's. finest: the same of
  a blur of .7. right: how far that part is the taught shot's own, 1 being all of it; detail of its own making lowers it.
apart: how far light is from the taught shot's, in levels of 255. false: the same where the shot is flat, as round letters.
flicker: how much the finest part changes back and forth over three pictures, as a part of the taught shot's.
"""
import os
import sys

import numpy as np
from scipy.ndimage import gaussian_filter, maximum_filter, minimum_filter

from judge import LIGHT, draw
from kit import taught_shots

MOST = 12       # pictures of a shot


def fine(light, blur):
    return light - gaussian_filter(light, (0, blur, blur))


def gains(name, uses=('valid',), every=1):
    """A row for each shot: fine, finest, right, apart, flicker, false."""
    rows = []
    for film, first, true, _, top, left in taught_shots(uses)[::every]:
        true = np.asarray(true[:MOST], np.float32)
        h, w = true.shape[1:]
        light = draw(name, film, first, len(true))[:, 4 * top:4 * top + h, 4 * left:4 * left + w].astype(np.float32) @ LIGHT
        ours, asked, bits, whole = fine(light, 1.5), fine(true, 1.5), fine(light, .7), fine(true, .7)
        back, forth = (a[1:-1] - (a[:-2] + a[2:]) / 2 for a in (ours, asked))
        flat = maximum_filter(true, (1, 5, 5)) - minimum_filter(true, (1, 5, 5)) < 5
        rows.append((ours.std() / asked.std(), bits.std() / whole.std(),
                     (ours * asked).mean() / (ours.std() * asked.std()), abs(light - true).mean(),
                     back.std() / forth.std(), abs(light - true)[flat].mean() if flat.any() else np.nan))
    return rows


def main(*nets):
    print(f'{"":44} fine finest right apart flicker false')
    for name in nets:
        rows = gains(name, ('train',), 7) if os.environ.get('USE') == 'train' else gains(name)
        print(f'{name[-44:]:44} ' + ' '.join(f'{v:.3f}' for v in np.nanmean(rows, 0)), flush=True)


if __name__ == '__main__':
    main(*sys.argv[1:])
