"""slim.py OUT STEPS: one body in place of two. Learns to draw what the full net draws, on the taught shots' disc pictures and others of every film."""
import os, sys, time
import numpy as np, mlx.core as mx, mlx.nn as nn, mlx.optimizers as optim
from mlx.utils import tree_map
from full import Drawer, load
from kit import ROOT, WORK, Film, Motion, lay_around
from net import enlarged, spread
class Slim(nn.Module):
    def __init__(self, width=96, mid=48, top=24):
        super().__init__(); c=lambda a,b: nn.Conv2d(a,b,3,padding=1)
        self.a=c(20,width); self.b=[c(width,width) for _ in range(5)]; self.soft=c(width,24); self.up=nn.Conv2d(width,mid,1); self.m1=c(mid+3,mid); self.m2=c(mid,mid); self.down=nn.Conv2d(mid,top,1)
        self.t1=c(top+1,top); self.t2=c(top,top); self.t3=c(top,1); self.k=c(mid,2)
    def __call__(self,x,both=False):
        h=first=self.a(x)
        for i,l in enumerate(self.b): h=l(h); h=nn.relu(h) if i<4 else h+first
        out=self.soft(h); light,colour=spread(out[...,:16],4),enlarged(x[...,2:4])+spread(out[...,16:],2); N,H,W,_=x.shape; lk=nn.leaky_relu
        half=light.reshape(N,H*2,2,W*2,2).mean((2,4))[...,None]; m=lk(self.m1(mx.concatenate([enlarged(self.up(lk(h,.1))),half,colour],-1)),.1); m=m+lk(self.m2(m),.1)
        t=lk(self.t1(mx.concatenate([enlarged(self.down(m)),light],-1)),.1); t=t+lk(self.t2(t),.1); r=light+self.t3(t),colour+self.k(m); return (*r,out) if both else r
def folded(w): return mx.concatenate([w[...,:1],w[...,1:2]+w[...,20:36].sum(-1,keepdims=True),w[...,2:3]+w[...,36:44:2].sum(-1,keepdims=True),w[...,3:4]+w[...,37:44:2].sum(-1,keepdims=True),w[...,4:20]],-1)
def from_full(full):
    s=Slim(); n=full.net; s.a.weight=folded(n.a.weight); s.a.bias=n.a.bias+0
    for p,q in zip(s.b,n.b): p.weight=q.weight+0; p.bias=q.bias+0
    for k in ('soft','up','m2','down','t2','t3','k'): getattr(s,k).weight=getattr(full,k).weight+0; getattr(s,k).bias=getattr(full,k).bias+0
    for k in ('m1','t1'): getattr(s,k).weight=getattr(full,k).weight[...,:-1]; getattr(s,k).bias=getattr(full,k).bias+0
    return s
def others(count,seed=5):
    """Pictures of every film, at random places, as the net is given them."""
    import glob; names=sorted({l.split()[2].split('.')[0] for l in open(ROOT/'build/native/data/psx/movies/films.txt') if l[0]!='#' and l.split()[2]!='-'}); r=np.random.default_rng(seed); motion=Motion(); out=[]
    for name in names:
        try: f=Film(name)
        except Exception as e: print('no',name,repr(e)[:50]); continue
        at=sorted(f.at)
        for n in r.choice(at,min(count,len(at)),replace=False):
            n=int(n); near=[k for k in range(n-2,n+3) if k in f.at]; out.append(lay_around(motion,{k:f.dots(k) for k in near},{k:f.bright(k) for k in near},n)[0])
    return out
def teacher():
    os.environ['RAIN']='0'; t=Drawer('free'); t.load_weights(str(WORK/'runs/full/last.safetensors')); t.freeze(); return t
if __name__=='__main__':
    from alone import alone; alone('test'); mx.set_cache_limit(4*2**30); mx.set_memory_limit(16*2**30); out,steps=sys.argv[1],int(sys.argv[2]); O=WORK/'runs'/out; O.mkdir(exist_ok=True)
    full=teacher(); net=from_full(full); held=[v[0][5:6] for v in load('EARITHDD-0099-0-0,CANONHT1-0018-0-0,OPENINGE-1767-0-0'.split(',')).values()]; names=(WORK/'set/list.txt').read_text().split(); data=[v[0] for v in load(names).values()]; more=others(8); print(len(data),'shots,',len(more),'others',flush=True)
    kept=Slim(); mx.eval(net.parameters()); kept.update(tree_map(lambda a:a+0,net.parameters())); rate=optim.join_schedules([optim.linear_schedule(1e-5,4e-4,100),optim.cosine_decay(4e-4,steps-100,4e-6)],[100]); opt=optim.Adam(rate,betas=[.9,.99]); state=[net.state,opt.state]
    def cost(net,x,y,c,o):
        a,b,s=net(x,True); e=a-y; return mx.mean(mx.abs(e))+.5*mx.mean(mx.abs(e[:,1:]-e[:,:-1]))+.5*mx.mean(mx.abs(e[:,:,1:]-e[:,:,:-1]))+mx.mean(mx.abs(b-c))+.3*mx.mean(mx.abs(s-o)),mx.mean(mx.abs(e))*255
    g=nn.value_and_grad(net,cost)
    def both(x):
        o=full.soft(full.old(x)); return (*full(x),o)
    def step(x):
        (_,e),d=g(net,x,*[mx.stop_gradient(v) for v in both(x)]); opt.update(net,optim.clip_grad_norm(d,1.)[0]); return e
    step=mx.compile(step,inputs=state,outputs=state); rng=np.random.default_rng(1); t0=time.time(); s=[]; S=56
    def check(i):
        r=[]
        for x in held:
            p,q=full(mx.array(x)),kept(mx.array(x)); r.append((mx.mean(mx.abs(p[0]-q[0])).item()*255,mx.mean(mx.abs(p[1]-q[1])).item()*255))
        print('check',i,'light off, unseen:',np.round([a for a,_ in r],2),'colour',np.round([b for _,b in r],2),flush=True)
    check(0)
    for i in range(steps):
        X=[]
        for _ in range(10):
            p=more[rng.integers(len(more))] if rng.random()<.5 else (lambda a:a[rng.integers(len(a))])(data[rng.integers(len(data))]); h,w,_=p.shape; j,l=rng.integers(h-S+1),rng.integers(w-S+1); X.append(p[j:j+S,l:l+S])
        e=step(mx.array(np.stack(X))); mx.eval(state,e); s.append(e.item())
        if i%5==4: q=min(.98,i/(i+100)); kept.update(tree_map(lambda a,b:q*a+(1-q)*b,kept.parameters(),net.parameters())); mx.eval(kept.parameters())
        if i%500==499: print(i+1,'off %.2f'%np.mean(s),f'{time.time()-t0:.0f} s',flush=True); s=[]; check(i+1); kept.save_weights(str(O/'last.safetensors'))
