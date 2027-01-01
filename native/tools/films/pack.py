"""pack.py MODEL.pth [OUT]: Real-ESRGAN's realesr-general-x4v3 as the game reads it (film_gpu.h). Needs torch and numpy.
The model is at github.com/xinntao/Real-ESRGAN, among the files of release v0.2.5.0."""
import struct, sys
from pathlib import Path
import numpy as np, torch
w = torch.load(sys.argv[1], map_location='cpu', weights_only=True)
w = {k.removeprefix('body.'): np.asarray(v.float()).astype('<f4') for k, v in w.get('params', w).items()}
convs = sorted(int(k.split('.')[0]) for k, v in w.items() if v.ndim == 4)           # every other one is the slopes' place
width = w['0.weight'].shape[0]
assert convs == list(range(0, 2*len(convs), 2)) and w[f'{convs[-1]}.weight'].shape[0] == 48
with open(sys.argv[2] if len(sys.argv) > 2 else Path(__file__).resolve().parents[2]/'models/full.ff7e', 'wb') as f:
    f.write(struct.pack('<4s2I', b'FF7E', width, len(convs)))
    for n in convs:
        part = [w.pop(f'{n}.weight').transpose(2, 3, 1, 0), w.pop(f'{n}.bias')] + ([w.pop(f'{n+1}.weight')] if n < convs[-1] else [])
        for v in part:
            assert np.isfinite(v).all()
            v.tofile(f)
assert not w
