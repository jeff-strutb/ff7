"""Offline RealBasicVSR teacher for the OPENINGE training split. Use torch 2.8."""
import hashlib
import sys
from pathlib import Path
import numpy as np
import torch
import torch.nn.functional as F

checkpoint, folder = map(Path,sys.argv[1:])
if hashlib.sha256(checkpoint.read_bytes()).hexdigest() != '52f77c2c835aaa3fe675b3959b2f85010a6c6f63f77f7e279394646e55a4e376':
    raise ValueError('Expected OpenMMLab realbasicvsr 52f77c2c')
device = 'mps' if torch.backends.mps.is_available() else 'cpu'
state = torch.load(checkpoint,map_location='cpu',weights_only=True)['state_dict']
params = {k.removeprefix('generator_ema.'):v.to(device) for k,v in state.items() if k.startswith('generator_ema.')}
del state

def conv(x,name):
    w = params[name+'.weight']
    return F.conv2d(x,w,params[name+'.bias'],padding=w.shape[-1]//2)

def blocks(x,key):
    x = F.leaky_relu(conv(x,key+'.main.0'),.1)
    for n in range(20):
        p = f'{key}.main.2.{n}.conv'
        x = x+conv(F.relu(conv(x,p+'1')),p+'2')
    return x

def warp(x,flow,pad='zeros'):
    h,w = x.shape[-2:]
    y0,x0 = torch.meshgrid(torch.arange(h,device=device),torch.arange(w,device=device),indexing='ij')
    grid = torch.stack(((x0+flow[:,0])*2/(w-1)-1,(y0+flow[:,1])*2/(h-1)-1),-1)
    if pad == 'border':
        grid = grid.clamp(-1,1)
    return F.grid_sample(x,grid,align_corners=True)

def motion(a,b):
    key = 'basicvsr.spynet.'
    pair = (torch.cat((a,b),1)-params[key+'mean'].repeat(1,2,1,1))/params[key+'std'].repeat(1,2,1,1)
    pyramid = [pair]
    for _ in range(5):
        pyramid.append(F.avg_pool2d(pyramid[-1],2))
    flow = torch.zeros_like(pyramid[-1][:,:2])
    for i,p in enumerate(reversed(pyramid)):
        if i:
            flow = 2*F.interpolate(flow,scale_factor=2,mode='bilinear',align_corners=True)
        z = torch.cat((p[:,:3],warp(p[:,3:],flow,'border'),flow),1)
        for j in range(5):
            z = conv(z,key+f'basic_module.{i}.basic_module.{j}.conv')
            if j < 4:
                z = F.relu(z)
        flow = flow+z
    return flow

@torch.inference_mode()
def predict(rgb):
    x = conv(blocks(rgb,'image_cleaning.0'),'image_cleaning.1')+rgb
    backward = motion(x[:-1],x[1:])
    forward = motion(x[1:],x[:-1])
    zero = x.new_zeros((1,64,*x.shape[-2:]))
    future = []
    z = zero
    for i in reversed(range(len(x))):
        if future:
            z = warp(z,backward[i:i+1])
        z = blocks(torch.cat((x[i:i+1],z),1),'basicvsr.backward_resblocks')
        future.append(z)
    z = zero
    for i in range(len(x)):
        if i:
            z = warp(z,forward[i-1:i])
        z = blocks(torch.cat((x[i:i+1],z),1),'basicvsr.forward_resblocks')
        y = F.leaky_relu(conv(torch.cat((future.pop(),z),1),'basicvsr.fusion'),.1)
        for n in (1,2):
            y = F.leaky_relu(F.pixel_shuffle(conv(y,f'basicvsr.upsample{n}.upsample_conv'),2),.1)
        y = conv(F.leaky_relu(conv(y,'basicvsr.conv_hr'),.1),'basicvsr.conv_last')
        y += F.interpolate(x[i:i+1],scale_factor=4,mode='bilinear',align_corners=False)
        yield y[0].clamp(0,1).permute(1,2,0).cpu().numpy()

for file,cuts in [('inputs',[0,42,84]),('test.in',[0,40])]:
    raw = np.fromfile(folder/file,np.uint8).reshape(cuts[-1],-1)[:,:224*320*3].reshape(-1,224,320,3)
    dest = np.lib.format.open_memmap(folder/(file+'.vsr.npy'),'w+',np.float16,(len(raw),896,1280,3))
    for start,end in zip(cuts,cuts[1:]):
        # Overlap chunks for recurrent context without crossing the held-out gap.
        for i in range(start,end,10):
            lo,hi = max(start,i-3),min(end,i+13)
            x = torch.tensor(raw[lo:hi],device=device).permute(0,3,1,2).float()/255
            for j,y in enumerate(predict(x),lo):
                if i <= j < i+10:
                    if not np.isfinite(y).all():
                        raise ValueError('Nonfinite teacher output')
                    dest[j] = y
            print(file,i,flush=True)
    dest.flush()
