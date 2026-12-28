"""From build/film-net/all: python ../../../native/tools/film_wide.py ../wide"""
import sys
import subprocess
from pathlib import Path

sys.path.insert(0, str(Path.cwd()))
from net7 import mx, nn, np, opt, net_from, twice, partial

import argparse
parser = argparse.ArgumentParser()
parser.add_argument('out', type=Path)
parser.add_argument('source_dir', nargs='?')
parser.add_argument('--history', action='store_true')
parser.add_argument('--contrast', type=float, default=0.)
args = parser.parse_args()
history = args.history
out = args.out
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
if history:
    # Two prior frames, expressed as changes in raw and cleaned luma.
    # Missing frames (including across the evaluation gap) have zero delta.
    extra = np.zeros_like(frames)
    for i,n in enumerate(numbers):
        for age in (1,2):
            if i >= age and numbers[i-age] == n-age:
                extra[i,:,:,2*age-2:2*age] = frames[i-age,:,:,:2]-frames[i,:,:,:2]
    frames = np.concatenate((frames,extra),axis=-1)
from film_targets import teacher

source_dir = args.source_dir

from net7 import shuffle, up

class Wide(nn.Module):
    def __init__(self):
        super().__init__()
        self.a = nn.Conv2d(frames.shape[-1],32,3,padding=1)
        self.b = [nn.Conv2d(32,32,3,padding=1) for _ in range(7)]
        self.c = nn.Conv2d(32,24,3,padding=1)

    def __call__(self,x):
        f = z = self.a(x)
        for layer in self.b[:-1]:
            z = nn.relu(layer(z))
        y = self.c(f+self.b[-1](z))
        return shuffle(y[...,:16],4), up(x[...,2:4],2)+shuffle(y[...,16:],2)

# Preserve the old path. Two identity layers follow the last ReLU.
base = net_from('../shutB.safetensors')
model = Wide()
for old,new in zip([base.a,*base.b,base.c],
                   [model.a,*model.b[:4],model.b[-1],model.c]):
    m,_,_,k = old.weight.shape
    new.weight[:m] = 0
    new.weight[:m,:,:,:k] = old.weight
    new.bias[:m] = old.bias
for layer in model.b[4:6]:
    layer.weight = mx.zeros_like(layer.weight)
    layer.weight[:,1,1,:] = mx.eye(32)
    layer.bias = mx.zeros_like(layer.bias)
x = mx.array(frames[:1,:40,:40])
print('initial max error',mx.max(mx.abs(base(x[...,:4])[0]-model(x)[0])).item(),flush=True)

# Offline teacher. Match 8x8 blocks within two source pixels. Only trust
# matches within three luma levels, rejecting the outer border.
def aligned(i,j):
    src = frames[i,:,:,0]
    prev = frames[j,:,:,0]
    best = np.full((h//8,w//8),np.inf)
    yy,xx = np.indices(best.shape)*32
    sy,sx = yy.copy(),xx.copy()
    for dy in range(-2,3):
        for dx in range(-2,3):
            diff = np.abs(src-np.roll(prev,(-dy,-dx),(0,1)))
            cost = diff.reshape(h//8,8,w//8,8).mean((1,3))*255 + .1*(abs(dx)+abs(dy))
            take = cost < best
            sy[take],sx[take] = yy[take]+4*dy,xx[take]+4*dx
            best = np.minimum(best,cost)
    best[[0,-1],:] = best[:,[0,-1]] = np.inf
    weight = (.5*np.maximum(0,1-best/3)).astype(np.float32)
    expand = lambda a: a.repeat(32,0).repeat(32,1)
    iy,ix = np.indices((4*h,4*w))
    return targets[j][(iy+expand(sy-yy))%(4*h),(ix+expand(sx-xx))%(4*w)], expand(weight)

targets, colors = [], []
matrix = mx.array([[.299,.587,.114],[-.1687359,-.3312641,.5],[.5,-.4186876,-.0813124]])
for frame in teacher(data, 'inputs', out, source_dir):
    g = frame @ matrix.T
    targets.append(np.array(g[...,0]))
    colors.append(np.array(g[...,1:].reshape(2*h,2,2*w,2,2).mean((1,3))))
goals = []
for i,y in enumerate(targets):
    total, mass = y, 1
    for j in (() if source_dir else (i-1,i+1)):
        if 0 <= j < len(numbers) and abs(numbers[j]-numbers[i]) == 1:
            other, weight = aligned(i,j)
            total, mass = total + weight*other, mass + weight
    goals.append(total/mass)
print('targets ready',flush=True)

def loss(net,x,y,c):
    luma,chroma = net(x)
    e = luma[:,36:-36,36:-36,0]-y[:,36:-36,36:-36]
    # Preserve fine structure when the video teacher resolves narrow stripes.
    contrast = 0
    if args.contrast:
        def strength(z):
            return mx.sqrt(mx.mean((z[:,1:]-z[:,:-1])**2,axis=(1,2))+1e-8)
        a = strength(luma[:,36:-36,36:-36,0])
        b = strength(y[:,36:-36,36:-36])
        contrast = args.contrast*mx.mean(mx.abs(a-b))
    return (contrast+mx.mean(mx.abs(e))+mx.mean(mx.abs(e[:,1:]-e[:,:-1]))+
            mx.mean(mx.abs(e[:,:,1:]-e[:,:,:-1]))+
            1.5*mx.mean(mx.abs((chroma-c)[:,18:-18,18:-18])))

optimizer = opt.Adam(learning_rate=opt.cosine_decay(.00012,1200,.00001))
grad = nn.value_and_grad(model,loss)
state = [model.state,optimizer.state]
@partial(mx.compile,inputs=state,outputs=state)
def step(x,y,c):
    value,g = grad(model,x,y,c)
    optimizer.update(model,g)
    return value

for step_no in range(1,1201):
    batch = []
    for i in rng.integers(len(numbers),size=12):
        r,s = rng.integers([h-47,w-47])
        batch.append((frames[i][r:r+48,s:s+48], goals[i][4*r:4*r+192,4*s:4*s+192],
                      colors[i][2*r:2*r+96,2*s:2*s+96]))
    value = step(*(mx.array(np.stack(v)) for v in zip(*batch)))
    mx.eval(value,state)
    if step_no % 300 == 0:
        print(step_no,value.item(),flush=True)
        model.save_weights(str(out/f'wide-{step_no}.safetensors'))
