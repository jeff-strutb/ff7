"""Run from build/film-net/all with the local net7.py, look, and shutB checkpoint.
Usage: python ../../../native/tools/film_temporal.py OUTPUT_DIRECTORY [CONTRAST_WEIGHT]
Requires MLX and NumPy. Only the opening shutter table is trained.
"""
import os
import sys
import subprocess
from pathlib import Path

sys.path.insert(0, str(Path.cwd()))
from net7 import mx, nn, np, opt, net_from, twice, partial

out = Path(sys.argv[1])
contrast_weight = float(sys.argv[2]) if len(sys.argv) > 2 else 80.0
out.mkdir(parents=True, exist_ok=True)
rng = np.random.default_rng(42)
mx.random.seed(42)
# Leave 988..1027 out of this fine-tune. The original model may have seen them.
numbers = [*range(946, 988), *range(1028, 1070)]
(out/'list').write_text(''.join(f'OPENINGE.MOV {i}\n' for i in numbers))
subprocess.run(['./look', 'pick', out/'inputs', out/'list',
                '../../native/data/psx/movies'], check=True)
assert [int(s.split()[1]) for s in (out/'inputs.txt').read_text().splitlines()] == numbers
h, w = 224, 320
d = h*w
data = np.fromfile(out/'inputs', np.uint8).reshape(len(numbers), 8*d)

def unpack(row):
    v = row[3*d:].view(np.int16).astype(np.float32)/25500
    y = v[:2*d].reshape(2,h,w).transpose(1,2,0)
    c = v[2*d:].reshape(2,h//2,w//2).transpose(1,2,0)
    return np.concatenate([y, twice(c)], axis=-1)

frames = np.stack([unpack(row) for row in data])
starts = [i for i in range(len(numbers)-2) if numbers[i+2] == numbers[i]+2]
base = net_from('../shutB.safetensors')
model = net_from('../shutB.safetensors')
optimizer = opt.Adam(learning_rate=0.000035)

def loss(net, x, ref, chroma):
    y, c = net(x)
    # Exclude the seven-pixel convolution border. Anchor detail and color
    # to the existing student and penalize jitter only in quiet regions.
    y = y[:,28:-28,28:-28]
    e = y - ref[:,28:-28,28:-28]
    anchor = mx.mean(e**2) + 2*mx.mean((c-chroma)**2)
    anchor += mx.mean((e[:,1:]-e[:,:-1])**2) + mx.mean((e[:,:,1:]-e[:,:,:-1])**2)
    # Preserve directional contrast for each patch, especially the slats.
    for axis in (1, 2):
        def contrast(a):
            diff = a[:,1:]-a[:,:-1] if axis == 1 else a[:,:,1:]-a[:,:,:-1]
            return mx.sqrt(mx.mean(diff**2, axis=(1,2,3)) + 1e-9)
        anchor += contrast_weight*mx.mean((contrast(y)-contrast(ref[:,28:-28,28:-28]))**2)
    src = x[:,7:-7,7:-7,:1]
    delta = mx.maximum(mx.abs(src[::3]-src[1::3]), mx.abs(src[2::3]-src[1::3]))
    mask = mx.exp(-((delta*85)**2))
    jitter = y[1::3] - (y[::3]+y[2::3])*.5
    energy = (jitter**2).reshape(-1,26,4,26,4).mean((2,4))
    return 1000*(anchor + 2*mx.mean(energy * mask[...,0]))

grad = nn.value_and_grad(model, loss)
state = [model.state, optimizer.state]
@partial(mx.compile, inputs=state, outputs=state)
def step(x):
    value, g = grad(model, x, *base(x))
    optimizer.update(model, g)
    return value

for i in range(1, 801):
    batch = []
    for j in rng.choice(starts, 6):
        r, s = rng.integers([h-39,w-39])
        batch.append(frames[j:j+3,r:r+40,s:s+40])
    value = step(mx.array(np.concatenate(batch)))
    mx.eval(value, state)
    if i in (100, 300, 800):
        print(i, value.item(), flush=True)
        model.save_weights(str(out/f'shutter-{i}.safetensors'))

# Use the local exporter unchanged except for its hard-coded shutter path.
exporter = Path('export.py').read_text()
assert exporter.count("'../shutB.safetensors'") == 1
(out/'export.py').write_text(exporter.replace("'../shutB.safetensors'", 'sys.argv[4]'))
for label in ('base', 100, 300, 800):
    checkpoint = '../shutB.safetensors' if label == 'base' else out/f'shutter-{label}.safetensors'
    header = out/f'{label}.h'
    subprocess.run([sys.executable, out/'export.py', header, 'g40', 'F', checkpoint],
                   env=dict(os.environ, PYTHONPATH=str(Path.cwd())), check=True)
    if label == 'base':
        if header.read_bytes() != Path('../../../native/platform/movie/sharp_tables.h').read_bytes():
            raise RuntimeError('Local checkpoints differ from native weights')
