"""In build/film-net: python ../../native/tools/film_refine.py [--extended] [96 160].
--prepare decodes the samples without starting MLX. Requires local all/look,
the original library checkpoints, net.py and net.bin.
"""
from pathlib import Path
import json
import random
import struct
import subprocess
import sys
import time
from functools import partial

import argparse
parser = argparse.ArgumentParser()
parser.add_argument('--extended', action='store_true')
parser.add_argument('--prepare', action='store_true')
parser.add_argument('--paced', action='store_true', help='Pause briefly between GPU batches')
parser.add_argument('--resume-epoch', type=int, default=0, help='Restart Adam from the saved best weights after this epoch')
parser.add_argument('widths', type=int, nargs='*')
args = parser.parse_args()
extended = args.extended
resume = args.resume_epoch
if resume and (not extended or not 0<resume<=12 or len(args.widths)!=1):
    parser.error('Resume one extended model from epoch 1 to 12')
out = Path('extended' if extended else 'refined')
out.mkdir(exist_ok=True)
films = sorted(Path('all/films').read_text().split())
parts = json.loads(Path('all/parts.json').read_text())['parts']
old = {tuple(line.split()) for line in Path('library/list').read_text().splitlines()}
rng = random.Random(773)
train, valid, test = [], [], []
for name in films:
    shots = [list(range(a, b-1)) for n,a,b,_ in parts if n == name]
    # Separate triples for model selection and final evaluation, unseen in the wide run.
    choices = [i for shot in shots for i in shot
               if all((name,str(j)) not in old for j in range(i,i+3))]
    rng.shuffle(choices)
    held = []
    for i in choices:
        if all(abs(i-j) >= 4 for j in held):
            held.append(i)
        if len(held) == 2:
            break
    assert len(held) == 2, name
    valid.append((name,held[0]))
    test.append((name,held[1]))
    for shot in shots:
        rng.shuffle(shot)
        taken = []
        for i in shot:
            if all(abs(i-j) >= 3 for j in held+taken):
                taken.append(i)
                train.append((name,i))
            if len(taken) == 4:
                break
assert {n for n,i in train} == set(films)
frames = sorted({(n,i+k) for n,i in train+valid+test for k in range(3)})
if extended:
    # Add disjoint sequences, reserving longer runs for independent motion tests.
    used = set(frames) | {(n,int(i)) for n,i in old}
    extra = random.Random(872)
    long_test = []
    for name in films:
        starts = [i for n,a,b,_ in parts if n==name for i in range(a,b-6)
                  if all((n,j) not in used for j in range(i,i+8))]
        if starts:
            i = extra.choice(starts)
            long_test.append((name,i))
            used.update((name,j) for j in range(i,i+8))
    for name,a,b,_ in parts:
        choices = list(range(a,b-1))
        extra.shuffle(choices)
        added = 0
        for i in choices:
            if any((name,j) in used for j in range(i,i+3)):
                continue
            train.append((name,i))
            used.update((name,j) for j in range(i,i+3))
            added += 1
            if added == 6:
                break
    print(len(long_test),'eight-frame test clips')
    (out/'clips.json').write_text(json.dumps(long_test))
    frames = sorted({(n,i+k) for n,i in train+valid+test for k in range(3)} |
                    {(n,i+k) for n,i in long_test for k in range(8)})
    assert len(frames)==3*len(train+valid+test)+8*len(long_test)
manifest = ''.join(f'{n} {i}\n' for n,i in frames)
print(len(films), 'films;', len(train), 'training triples;',len(frames),'total frames')
if not (out/'raw').exists() or not (out/'raw.txt').exists() or not (out/'list').exists() or (out/'list').read_text() != manifest or sum(1 for _ in (out/'raw.txt').open()) != len(frames):
    (out/'list').write_text(manifest)
    subprocess.run(['all/look','pick',out/'raw',out/'list','../native/data/psx/movies'],check=True)
rows = [line.split() for line in (out/'raw.txt').read_text().splitlines()]
assert [(n,int(i)) for n,i,*_ in rows] == frames

if args.prepare:
    sys.exit(0)

import numpy as np
sys.path.insert(0,str(Path.cwd()))
from net import Net, goal, up, mx, nn, opt, grads

mx.set_cache_limit(1024**3)
raw = np.memmap(out/'raw',dtype=np.uint8,mode='r')
offsets = {}
end = 0
for n,i,w,h,_ in rows:
    w,h = int(w),int(h)
    offsets[n,int(i)] = end,w,h
    end += 8*w*h
assert end == raw.size

def crop(key, hard, source):
    at,w,h = offsets[key]
    d = w*h
    row = raw[at:at+24*d].reshape(3,8*d)
    rgb = row[:,:3*d].reshape(3,h,w,3)
    planes = row[:,3*d:].view(np.int16)
    yy = planes[:,:2*d].reshape(3,2,h,w)
    cc = planes[:,2*d:].reshape(3,2,h//2,w//2)
    # Favour detailed areas in half of training batches. Use the same crop
    # on consecutive frames and keep context around the loss for both nets.
    def candidate():
        a,b = source.randrange(0,h-79,2),source.randrange(0,w-79,2)
        patch = yy[1,1,a+24:a+56,b+24:b+56].astype(np.float32)
        return sum(np.abs(np.diff(patch,axis=k)).mean() for k in (0,1)),a,b
    _,a,b = max(candidate() for _ in range(5 if hard else 1))
    return (rgb[:,a:a+80,b:b+80],yy[:,:,a+20:a+60,b+20:b+60],
            cc[:,:,(a+18)//2:(a+62)//2,(b+18)//2:(b+62)//2])

def targets(keys, training, sequence=False):
    result = []
    for i in range(0,len(keys),8):
        group = []
        for key in keys[i:i+8]:
            # Evaluate each of the six overlapping triples at exactly the same location.
            source = random.Random(key[0]) if sequence else rng
            group.append(crop(key,training and rng.random()<.5,source))
        rgb,y,c = [mx.array(np.concatenate(t)).astype(mx.float32) for t in zip(*group)]
        x = mx.concatenate([y.transpose(0,2,3,1),up(c.transpose(0,2,3,1),2)[:,2:-2,2:-2]],-1)/25500
        luma,chroma = goal(rgb/255)
        data = [x,luma[:,108:-108,108:-108],chroma[:,54:-54,54:-54]]
        data = [v.astype(mx.float16).reshape(-1,3,*v.shape[1:]) for v in data]
        mx.eval(data)
        if args.paced:
            time.sleep(.01)
        result.append(data)
        if i%400==0: print('targets',i,time.ctime())
    packed = [mx.concatenate(t) for t in zip(*result)]
    mx.eval(packed)
    return packed

def batch(data,indices):
    return [v[indices].reshape(-1,*v.shape[2:]).astype(mx.float32) for v in data]

def metrics(model,x,y,c):
    a,b = model(x)
    a,b = a[:,28:-28,28:-28],b[:,14:-14,14:-14]
    def distance(u,v):
        return mx.abs(u-v).mean()+sum(mx.abs(g-h).mean() for g,h in zip(grads(u),grads(v)))
    spatial = distance(a,y)+1.5*distance(b,c)
    def flicker(z):
        return z[1::3]-.5*(z[::3]+z[2::3])
    src = x[:,7:-7,7:-7,:1]
    delta = mx.maximum(mx.abs(src[1::3]-src[::3]),mx.abs(src[1::3]-src[2::3]))
    quiet = mx.exp(-((delta*85)**2))
    jitter = mx.abs(flicker(a)).reshape(-1,26,4,26,4).mean((2,4))
    return spatial, mx.mean(quiet[...,0]*jitter), mx.abs(flicker(a-y)).mean()

def objective(model,x,y,c):
    spatial,quiet,motion = metrics(model,x,y,c)
    return spatial+.75*quiet+.4*motion

def score(model,data):
    values = []
    for i in range(0,len(data[0]),8):
        v = mx.stack(metrics(model,*batch(data,mx.arange(i,min(i+8,len(data[0]))))))
        values.append(np.array(v))
    return np.mean(values,axis=0)

def export(model,width):
    folder = out/f'c{width}'
    folder.mkdir(exist_ok=True)
    model.save_weights(str(folder/'library.safetensors'))
    with (folder/'library.tmp').open('wb') as f:
        f.write(struct.pack('<4sI',b'FF7Y',width))
        for layer in [model.a,*model.b,model.c]:
            for v in [layer.weight.transpose(1,2,3,0),layer.bias]:
                a = np.array(v).astype('<f4')
                assert np.isfinite(a).all()
                a.tofile(f)
    (folder/'library.tmp').replace(folder/'library.bin')

def fit(width):
    model = Net(width)
    model.load_weights(f'library/c{width}/library.safetensors')
    baseline = score(model,validation)
    print(width,'baseline',baseline)
    best = reference = 1.
    seed = Path(f'refined/c{width}/library.safetensors')
    if resume:
        seed = out/f'c{width}/library.safetensors'
        assert seed.exists()
    if extended and seed.exists():
        model.load_weights(str(seed))
        start = score(model,validation)
        print(width,'warm start',start)
        if np.all(start < baseline):
            best = reference = float((start/baseline) @ np.array([.6,.2,.2]))
            export(model,width)
        else:
            model.load_weights(f'library/c{width}/library.safetensors')
    stale = 0
    rate = 1.6e-5 if width==96 else 1e-5
    schedule = opt.cosine_decay(rate, (7 if extended else 4)*((len(train)+7)//8), 1.5e-6)
    batch_size = 4 if resume else 8
    optimizer = opt.Adam(learning_rate=1.2e-6 if resume else schedule)
    grad = nn.value_and_grad(model,objective)
    state = [model.state,optimizer.state]
    @partial(mx.compile,inputs=state,outputs=state)
    def step(x,y,c):
        value,g = grad(model,x,y,c)
        g,_ = opt.clip_grad_norm(g,1.)
        optimizer.update(model,g)
        return value
    order = list(range(len(train)))
    shuffle = random.Random(99)
    for epoch in range(1+resume,13 if extended else 9):
        bank = training[(epoch-1)%len(training)]
        shuffle.shuffle(order)
        for i in range(0,len(order),batch_size):
            indices = mx.array(order[i:i+batch_size])
            inputs = batch(bank,indices)
            if extended and shuffle.random()<.5:
                inputs = [v[:,:,::-1,:] for v in inputs]
            value = step(*inputs)
            mx.eval(value,state)
            if args.paced:
                time.sleep(.01)
            if i%1600==0: print(width,epoch,i,value.item(),time.ctime())
        v = score(model,validation)
        rank = float((v/baseline) @ np.array([.6,.2,.2]))
        print(width,epoch,'validation',v,'relative',rank,time.ctime())
        if rank<best and np.all(v<=baseline):
            export(model,width)
            best = rank
        if best<reference-(.001 if extended else .0025):
            reference,stale = best,0
        else:
            stale += 1
        if epoch>=(6 if extended else 4) and stale>=(3 if extended else 2):
            break
    model.load_weights(f'library/c{width}/library.safetensors')
    if best==1.:
        print(width,'no candidate')
        return
    before = score(model,testing)
    if extended:
        long_before = score(model,clips)
    model.load_weights(str(out/f'c{width}/library.safetensors'))
    after = score(model,testing)
    print(width,'test',before,after,'relative',after/before)

    if extended:
        long_after = score(model,clips)
        print(width,'long test',long_before,long_after,'relative',long_after/long_before)

validation = targets(valid*(4 if extended else 1),False)
testing = targets(test*(4 if extended else 1),False)
if extended:
    clips = targets([(n,i+j) for n,i in long_test for j in range(6)],False,True)
if resume:
    rng.seed(773+resume)
training = [targets(train,True) for _ in range(0 if resume==12 else 3 if extended else 1)]
for width in args.widths or [96,160]:
    fit(width)
print('complete',time.ctime())
