"""pack.py RUN [OUT]: the slim net as the game reads it (film_gpu.h)."""
import sys,struct,numpy as np,mlx.core as mx
from kit import ROOT, WORK
w=mx.load(str(WORK/f'runs/{sys.argv[1]}/last.safetensors'))
with open(sys.argv[2] if len(sys.argv)>2 else ROOT/'native/models/full.ff7r','wb') as f:
    f.write(struct.pack('<4s3I',b'FF7R',96,48,24))
    for n in ['a',*(f'b.{i}' for i in range(5)),'soft','up','m1','m2','down','k','t1','t2','t3']:
        for v in (w[n+'.weight'].transpose(1,2,3,0),w[n+'.bias']): v=np.array(v).astype('<f4'); assert np.isfinite(v).all(); v.tofile(f)
