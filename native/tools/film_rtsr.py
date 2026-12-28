"""4x RTSR adaptation. Run in build/film-net/all with ../wide teacher data."""
import sys
from pathlib import Path
import re
import numpy as np
from scipy.fft import dctn, idctn
import mlx.core as mx
import mlx.nn as nn
import mlx.optimizers as opt
from functools import partial

root = Path(__file__).resolve().parents[1]
src = Path('../wide')
out = Path('../rtsr')
out.mkdir(exist_ok=True)
rng = np.random.default_rng(19)
mx.random.seed(19)
H,W = 224,320
Y = mx.array([.299,.587,.114])

def shuffle(x,s):
    b,h,w,c = x.shape
    return x.reshape(b,h,w,c//(s*s),s,s).transpose(0,1,4,2,5,3).reshape(b,h*s,w*s,-1)

class RTSR(nn.Module):
    # Figure 3, https://arxiv.org/abs/2411.13362. Predict a residual
    # over source luma to keep the original DC level at initialization.
    def __init__(self):
        super().__init__()
        widths = [4]+[24]*8+[96]
        self.layers = [nn.Conv2d(a,b,3,padding=1) for a,b in zip(widths,widths[1:])]
        self.layers.append(nn.Conv2d(24,16,3,padding=1))
        for i,l in enumerate(self.layers):
            l.bias = mx.zeros_like(l.bias)
            if i in (2,4,6,9):
                l.weight = l.weight*.1

    def __call__(self,y):
        b,h,w = y.shape
        x = y.reshape(b,h//2,2,w//2,2).transpose(0,1,3,2,4).reshape(b,h//2,w//2,4)
        L = self.layers
        f = z = L[0](x)
        for i in (1,3,5):
            z = z + 2*L[i+1](nn.relu(L[i](z)))
        z = shuffle(L[8](f+L[7](z)),2)
        return shuffle(L[9](z)+y[...,None],4)[...,0]

def save(name):
    model.save_weights(str(out/(name+'.safetensors')))
    with (out/(name+'.bin')).open('wb') as f:
        for l in model.layers:
            np.asarray(l.weight).tofile(f)
            np.asarray(l.bias).tofile(f)

def half(x):
    b,h,w = x.shape
    return x.reshape(b,h//2,2,w//2,2).mean((2,4))

def objective(net,x,a,b):
    y = net(x)[:,16:-16,16:-16]
    a,b = a[:,16:-16,16:-16], b[:,16:-16,16:-16]
    # Two teacher Laplacian pyramids, including their low frequency band.
    loss = 0
    if emphasize_detail:
        # Match energy in small regions in both directions. Keep the two
        # target gradients separate so misaligned edges cannot cancel.
        def strength(z):
            grad = z[:,1:,:]-z[:,:-1,:]
            return mx.sqrt(mx.mean(grad[:,:144].reshape(-1,9,16,10,16)**2,(2,4))+1e-8)
        for axes in ((0,1,2),(0,2,1)):
            target = (strength(a.transpose(*axes))+strength(b.transpose(*axes)))*.5
            loss += 1.5*mx.abs(strength(y.transpose(*axes))-target).mean()
    for _ in range(3):
        bands = []
        for t in (y,a,b):
            low = half(t)
            bands.append(t-mx.repeat(mx.repeat(low,2,1),2,2))
        loss += mx.abs(bands[0]-bands[1]).mean()+mx.abs(bands[0]-bands[2]).mean()
        y,a,b = half(y),half(a),half(b)
    return loss+mx.abs(y-a).mean()+mx.abs(y-b).mean()

def train(count,rate,batches,prefix):
    optimizer = opt.Adam(learning_rate=opt.cosine_decay(rate,count,rate/10))
    state = [model.state,optimizer.state]
    grad = nn.value_and_grad(model,objective)
    @partial(mx.compile,inputs=state,outputs=state)
    def step(x,a,b):
        loss,g = grad(model,x,a,b)
        optimizer.update(model,g)
        return loss
    for i in range(1,count+1):
        v = step(*(mx.array(t) for t in batches()))
        mx.eval(v,state)
        if i%500 == 0:
            print(prefix,i,v.item(),flush=True)
            save(prefix+str(i))

def synthetic():
    # Known clean edges, gradients and periodic textures. Approximate the
    # decoder's quantizer, without encoding or modifying a disc frame.
    table = (root/'platform/movie/sharp.c').read_text().split('coarse[64] = {')[1].split('}')[0]
    q = np.array(re.findall(r'\d+',table),np.float32).reshape(8,8)
    scales = np.loadtxt(src/'inputs.txt',usecols=4)
    y,x = np.indices((192,192),dtype=np.float32)
    samples = []
    for _ in range(1024):
        a = rng.uniform(.03,.65)+rng.uniform(-.2,.2)*x/192
        for k in range(6):
            angle = float(rng.uniform(0,np.pi)) if k else 0.
            u = y*float(np.cos(angle))+x*float(np.sin(angle))
            mask = u % float(rng.uniform(10,85)) < float(rng.uniform(2,12)) if k==0 else u<rng.uniform(-20,200)
            a += mask*rng.uniform(-.25,.25)
        samples.append(a.clip(0,1))
    truth = np.array(samples,np.float32)
    small = truth.reshape(-1,48,4,48,4).mean((2,4))*255-128
    blocks = small.reshape(-1,6,8,6,8).transpose(0,1,3,2,4)
    step = q*rng.choice(scales,(len(truth),1,1,1,1)).astype(np.float32)/8
    step[...,0,0] = 2
    freq = dctn(blocks,axes=(-2,-1),norm='ortho')
    recon = idctn(np.round(freq/step)*step,axes=(-2,-1),norm='ortho')
    low = recon.transpose(0,1,3,2,4).reshape(-1,48,48)
    return np.round(low+128).clip(0,255)/255,truth

if __name__ == '__main__':
    sys.path.insert(0,str(Path.cwd()))
    from teach import big
    model = RTSR()
    emphasize_detail = '--detail' in sys.argv
    low,truth = synthetic()
    def pretrain():
        i = rng.integers(960,size=12)
        return low[i],truth[i],truth[i]
    if emphasize_detail:
        model.load_weights(str(out/'dual2000.safetensors'))
    else:
        train(1000,.0007,pretrain,'pre')
    rgb = np.fromfile(src/'inputs',np.uint8).reshape(84,-1)[:,:H*W*3].reshape(84,H,W,3)
    video = np.load(src/'inputs.vsr.npy',mmap_mode='r')
    xs,es,vs = [],[],[]
    for frame,target in zip(rgb,video):
        x = mx.array(frame).astype(mx.float32)/255
        xs.append(np.array(x @ Y))
        es.append(np.array(big(x[None])[0] @ Y))
        vs.append(np.array(mx.array(target).astype(mx.float32) @ Y))
    def crops():
        batch = []
        for i in rng.integers(84,size=12):
            r,c = 2*rng.integers([89,137])
            patch = np.s_[4*r:4*r+192,4*c:4*c+192]
            batch.append((xs[i][r:r+48,c:c+48],es[i][patch],vs[i][patch]))
        return [np.stack(t) for t in zip(*batch)]
    if emphasize_detail:
        train(1500,.00012,crops,'detail')
    else:
        train(2000,.0003,crops,'dual')
