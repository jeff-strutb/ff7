"""hold.py RUN HEAD SHOT none4: draws a taught shot and steadies it by the mean along the motion, as window.c does."""
import sys
import numpy as np, mlx.core as mx
from full import GIVEN, Drawer, WORK, Film, Motion, blurred, enlarged, lay_around, shots_in
from kit import NOWHERE
from judge import joined
def shot(name):
    motion=Motion()
    for path,film,first,ys,cs,top,left in shots_in('taught'):
        if name not in (film,path.stem): continue
        f=Film(film); xs,ws=[],[]
        for k in range(len(ys)):
            near=[n for n in range(first+k-2,first+k+3) if n in f.at]; x,w=lay_around(motion,{n:f.dots(n) for n in near},{n:f.bright(n) for n in near},first+k)
            c=np.s_[top:top+ys.shape[1]//4,left:left+320]; xs.append(x[c]); ws.append(w[c])
        return mx.array(np.stack(xs)),mx.array(np.stack(ws))
def flow(ways):
    """Each dot's way to the picture before at the full size, even between the cells, and where it can be trusted."""
    none=(ways[...,:1]==NOWHERE)[:,::4,::4]; c=mx.where(none,0,ways[:,::4,::4].astype(mx.float32)); ok=1-none.astype(mx.float32); p=lambda a,r:mx.pad(a,((0,0),(r,r),(r,r),(0,0)),mode='edge'); h,w=c.shape[1:3]
    C,O=p(c,2),p(ok,2); top=bottom=0
    for j in range(5):
        for i in range(5):
            q=C[:,j:j+h,i:i+w]; same=O[:,j:j+h,i:i+w]*(mx.abs(q-c).max(-1,keepdims=True)<=4); top=top+q*same; bottom=bottom+same
    c=top/mx.maximum(bottom,1); sure=ok*(bottom>=10)
    for _ in range(4): c=enlarged(c)
    return c,mx.repeat(mx.repeat(sure,16,1),16,2)
def moved(a,way,t=1):
    """The picture a, laid over this one. t: how many times smaller than the full size it is."""
    n,h,w,c=a.shape; f=way[:,t//2::t,t//2::t]/t if t>1 else way
    y=mx.arange(h)[None,:,None]+mx.round(f[...,1]).astype(mx.int32); x=mx.arange(w)[None,None]+mx.round(f[...,0]).astype(mx.int32); inside=((y>=0)&(y<h)&(x>=0)&(x<w))[...,None]
    at=(mx.clip(y,0,h-1)*w+mx.clip(x,0,w-1)).reshape(n,-1,1); return mx.take_along_axis(a.reshape(n,-1,c),mx.broadcast_to(at,(n,h*w,c)),1).reshape(n,h,w,c),inside
def film(d,x,ways,held,most,near=6.):
    out=[]; rain=last=None; told=[]
    for k in range(len(x)):
        g=x[k:k+1]; h,w=g.shape[1]*4,g.shape[2]*4; way,sure=flow(ways[k:k+1]); fresh=mx.random.normal((1,h,w,1)),mx.random.normal((1,h//2,w//2,1))
        if held==2: fresh=fresh[0]*0,fresh[1]*0
        if held==1 and rain:
            (a,i),(b,j)=moved(rain[0],way),moved(rain[1],way,2); ok=sure*i; fresh=mx.where(ok>.5,a,fresh[0]),mx.where((sure[:,::2,::2]*j)>.5,b,fresh[1])
        rain=fresh; GIVEN[0]=rain; y,c=d(g)
        if most>1:
            count=mx.ones(y.shape)
            if last:
                (ly,i),(lc,_),(ln,_)=moved(last[0],way),moved(last[1],way,2),moved(last[2],way)
                apart=mx.maximum(mx.abs(blurred(ly-y,7)),mx.maximum(*(mx.abs(blurred(enlarged(lc-c)[...,u:u+1],7)) for u in (0,1))))*255; keep=sure*i*mx.clip(2-2*apart/near,0,1); fr=mx.minimum(ln*keep,most-1); q=fr/(fr+1)
                y=y+q*(ly-y); qc=q[:,::2,::2]; c=c+qc*(lc-c); count=fr+1
            last=(y,c,count); told.append(mx.mean(count).item())
        mx.eval(y,c,rain); out.append(np.array(mx.round(joined(y,c)[0]*255)).astype(np.uint8))
    if told: print('  drawings in the mean, by picture:',np.round(told,1),flush=True)
    return np.stack(out)
if __name__=='__main__':
    from alone import alone; alone('drawing'); mx.set_memory_limit(16*2**30); run,head,name=sys.argv[1:4]; x,w=shot(name)
    d=Drawer(head); run=='start' or d.load_weights(str(WORK/f'runs/{run}/last.safetensors')); mx.random.seed(3)
    for tag in (sys.argv[4] if len(sys.argv)>4 else 'held4').split(','):
        held,most=dict(plain=(0,1),held4=(1,4),none4=(2,4))[tag]; np.save(WORK/(f'seed/h-{run}-{tag}.npy' if name=='JUNON' else f'seed/h-{run}-{tag}-{name}.npy'),film(d,x,w,held,most)); print(run,tag,flush=True)
