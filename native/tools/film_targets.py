"""Offline targets shared by the wide film training and native benchmark scripts."""
from pathlib import Path

import mlx.core as mx
import numpy as np


def teacher(rows, filename, out, source):
    h, w = 224, 320
    if source:
        source = Path(source)
        if (source/filename).read_bytes() != (out/filename).read_bytes():
            raise ValueError('Decoded frames differ from teacher inputs')
        targets = np.load(source/(filename+'.vsr.npy'), mmap_mode='r')
        if targets.shape != (len(rows),4*h,4*w,3):
            raise ValueError('Unexpected teacher target shape')
        for frame in targets:
            yield mx.array(frame).astype(mx.float32)
    else:
        from teach import big
        for row in rows:
            rgb = mx.array(row[:3*h*w].reshape(1,h,w,3)).astype(mx.float32)/255
            yield big(rgb)[0]
