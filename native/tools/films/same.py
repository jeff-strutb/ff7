"""same.py RUN FILM FIRST DUMP: the game's pictures (movie_test bench, FILM_DUMP) against the same drawn here by slim.py's net and hold.py."""
import sys
import numpy as np, mlx.core as mx
from hold import film
from kit import WORK, Film, Motion, lay_around
from slim import Slim
run, name, first, dump = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4]
d, motion, f, xs, ws = Slim(), Motion(), Film(name), [], []; d.load_weights(str(WORK/f'runs/{run}/last.safetensors')); b = np.fromfile(dump, np.uint8); h, w, _ = f.dots(first).shape if f.dots(first).ndim == 3 else (*f.dots(first).shape, 0)
b = b.reshape(-1, h*4, w*4, 4)[..., :3].astype(np.int16)
for k in range(first, first+len(b)):
    near = [n for n in range(k-2, k+3) if n in f.at and n >= first]; x, v = lay_around(motion, {n: f.dots(n) for n in near}, {n: f.bright(n) for n in near}, k); xs.append(x); ws.append(v)
e = abs(film(d, mx.array(np.stack(xs)), mx.array(np.stack(ws)), 2, 4).astype(np.int16)-b); print('mean off %.4f, over 1 level: %.5f%%, most %d'%(e.mean(), (e > 1).mean()*100, e.max()))
