"""From build/film-net: python ../../native/tools/film_width.py [steps] [width ...]."""
import argparse
import random
import subprocess
import sys
from functools import partial
from pathlib import Path
import numpy as np

sys.path.insert(0,str(Path.cwd()))
from net import Net, mx, nn, opt, up, goal, loss
from shot import slats

parser = argparse.ArgumentParser()
parser.add_argument('steps', nargs='?', type=int, default=3000)
parser.add_argument('widths', nargs='*', type=int)
parser.add_argument('--from96',action='store_true')
args = parser.parse_args()
steps = args.steps
widths = args.widths or [32,24,16]
start = 96 if args.from96 else 16
if steps<=200 or min(widths)<start:
    parser.error('Use more than 200 steps and widths at least as large as the source.')
out = Path('width-gpu' if max(widths)>32 else 'width')
out.mkdir(exist_ok=True)
H,W = 224,320
d = H*W
numbers = list(range(940,1076))
(out/'list').write_text(''.join(f'OPENINGE.MOV {n}\n' for n in numbers))
subprocess.run(['all/look','pick',out/'inputs',out/'list','../native/data/psx/movies'],check=True)
assert [int(line.split()[1]) for line in (out/'inputs.txt').read_text().splitlines()] == numbers
raw = np.fromfile(out/'inputs',np.uint8).reshape(len(numbers),8*d)
X,Y,K,S = [],[],[],[]
refs = np.lib.format.open_memmap(out/'ref.npy',mode='w+',dtype='float32',shape=(len(numbers),4*H,4*W))
for i,(n,row) in enumerate(zip(numbers,raw)):
    rgb = mx.array(row[:3*d].reshape(1,H,W,3)).astype(mx.float32)/255
    y,c = goal(rgb)
    mx.eval(y,c)
    refs[i] = np.array(y[0,:,:,0])*255
    if n%4==3:
        continue
    v = mx.array(row[3*d:].view(np.int16).astype(np.float32)/25500)
    x = mx.concatenate([v[:2*d].reshape(2,H,W).transpose(1,2,0)[None],
                        up(v[2*d:].reshape(2,H//2,W//2).transpose(1,2,0)[None],2)],-1)
    S.extend((len(X),int(r),int(q)) for r,q in np.argwhere(np.array(slats(x))))
    X.append(x[0]); Y.append(y[0]); K.append(c[0])
refs.flush()
X,Y,K = map(mx.stack,(X,Y,K))
mx.eval(X,Y,K)
base = Net(start)
base.load_weights(str(out/'c96-3000.safetensors') if args.from96 else 'shutB.safetensors')

def widen(width):
    # Duplicate feature maps. Split outgoing weights unequally so the
    # duplicate channels initially agree but receive distinct gradients.
    model = Net(width)
    ids = np.arange(width)%start
    split = np.ones(width,np.float32)
    for index in range(start):
        copies = np.flatnonzero(ids==index)
        share = np.linspace(.6,.4,len(copies))
        split[copies] = share/share.sum()
    assert np.allclose(np.bincount(ids,weights=split),1)
    for k,(old,new) in enumerate(zip([base.a,*base.b,base.c],[model.a,*model.b,model.c])):
        w,b = np.array(old.weight),np.array(old.bias)
        if k<6:
            w,b = w[ids],b[ids]
        if k:
            w = w[...,ids]*split
        new.weight,new.bias = mx.array(w),mx.array(b)
    return model

def fit(width):
    random.seed(5)
    model = widen(width)
    probe = X[:2,:64,:64]
    diff = max(mx.max(mx.abs(a-b)).item() for a,b in zip(base(probe),model(probe)))
    print(width,'initial max difference',diff,flush=True)
    assert diff < 1e-4
    top = .00004 if args.from96 else .00012
    schedule = opt.join_schedules([opt.linear_schedule(top/30,top,200),
                                   opt.cosine_decay(top,steps-200,1e-5)],[200])
    optimizer = opt.Adam(learning_rate=schedule)
    grad = nn.value_and_grad(model,loss)
    state = [model.state,optimizer.state]
    @partial(mx.compile,inputs=state,outputs=state)
    def step(x,y,c):
        value,g = grad(model,x,y,c)
        g,_ = opt.clip_grad_norm(g,1.)
        optimizer.update(model,g)
        return value
    def crop():
        if random.random()<.5:
            f,r,q = random.choice(S)
            return f,min(max(r*16-16+random.randrange(-8,8),0),H-48),min(max(q*16-16+random.randrange(-8,8),0),W-48)
        return random.randrange(len(X)),random.randrange(H-47),random.randrange(W-47)
    total = 0
    for i in range(1,steps+1):
        patches = [crop() for _ in range(16)]
        def batch(data,s):
            return mx.stack([data[f,s*r:s*(r+48),s*q:s*(q+48)] for f,r,q in patches])
        value = step(batch(X,1),batch(Y,4),batch(K,2))
        mx.eval(value,state)
        total += value.item()
        if i%100==0:
            print(width,i,total/100,flush=True)
            total=0
        if i==steps or i%1500==0:
            name = f'c{width}-from96-{i}' if args.from96 else f'c{width}-{i}'
            model.save_weights(str(out/(name+'.safetensors')))
for width in widths:
    fit(width)
