"""full.py OUT free STEPS: teaches the full net the detail of the taught shots, which SeedVR2 7B drew (taught/, 4 times the disc's
size). It draws a picture for itself, without the one drawn last; hold.py is what steadies them. The net of the game:
  RAIN=0 TEXTURE=10 EXACT=.3 EDGE=8 SHIFT=.02 CRITIC=.1 PLAIN=.3 RATE=3e-4 START=(a shorter run) TEACH_FILE=set/list.txt
  python full.py full free 10000
then slim.py, which makes one body of its two, and pack.py, which writes native/models/full.ff7r."""
import os, sys, time
from pathlib import Path
sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
from functools import partial
import mlx.core as mx, mlx.nn as nn, mlx.optimizers as optim, numpy as np
from mlx.utils import tree_map, tree_flatten, tree_unflatten
from kit import WORK, Film, Motion, lay_around, shots_in
from net import DEEP, begun, enlarged, nothing_drawn, spread
from train import blurred
S, B = int(os.environ.get('SIDE', 48)), int(os.environ.get('BATCH', 12))
SHIFT, CRITIC = float(os.environ.get('SHIFT', .003)), float(os.environ.get('CRITIC', .3))

def twice(x): return mx.repeat(mx.repeat(x, 2, 1), 2, 2)

def half_of(x): n, h, w, c = x.shape; return x.reshape(n, h//2, 2, w//2, 2, c).mean((2, 4))
class Context(nn.Module):
    """Sees the picture at a half, a quarter and an eighth of its size, so that a strand of hair is one strand and not bits of it."""
    def __init__(self, width, sizes=(96, 128, 160, 192)):
        super().__init__(); c = lambda a, b: nn.Conv2d(a, b, 3, padding=1)
        self.a = c(20, sizes[0]); self.d = [[c(p, q), c(q, q)] for p, q in zip(sizes, sizes[1:])]; self.deep = [c(sizes[-1], sizes[-1]) for _ in range(2)]
        self.u = [[nn.Conv2d(q, p, 1), c(p, p)] for p, q in zip(sizes[1:-1], sizes[2:])]; self.out = nn.Conv2d(sizes[1], width, 1); self.out.weight = self.out.weight*0; self.out.bias = self.out.bias*0
    def __call__(self, x):
        f = lambda v: nn.leaky_relu(v, .1); h = f(self.a(x)); kept = []
        for a, b in self.d: h = f(a(half_of(h))); h = h+f(b(h)); kept.append(h)
        for l in self.deep: h = h+f(l(h))
        for (a, b), k in zip(self.u[::-1], kept[-2::-1]): h = f(a(enlarged(h)))+k; h = h+f(b(h))
        return self.out(enlarged(h))
GIVEN = [None]                      # the random numbers, where they come from outside: (full size, half size)
class Drawer(nn.Module):
    def __init__(self, head, width=96, mid=32, top=16):
        super().__init__()
        self.net, self.head = begun(str(WORK/'runs/start/last.safetensors'), width), head
        if os.environ.get('CONTEXT'): self.context = Context(width)
        if head == 'free':           # the old stage stays as it was and gives the soft picture; all detail is drawn at the full size
            mid, top = int(os.environ.get('MID', 48)), int(os.environ.get('TOP', 24)); self.soft = begun(str(WORK/'runs/start/last.safetensors'), width).c; self.soft.freeze(); self.first = begun(str(WORK/'runs/start/last.safetensors'), width); self.first.freeze()
            self.up = nn.Conv2d(width, mid, 1); self.m1 = nn.Conv2d(mid+4, mid, 3, padding=1); self.m2 = nn.Conv2d(mid, mid, 3, padding=1); self.down = nn.Conv2d(mid, top, 1)
            self.t1 = nn.Conv2d(top+2, top, 3, padding=1); self.t2 = nn.Conv2d(top, top, 3, padding=1); self.t3 = nn.Conv2d(top, 1, 3, padding=1); self.k = nn.Conv2d(mid, 2, 3, padding=1)
            for l in (self.t3, self.k): l.weight = l.weight*.1; l.bias = l.bias*0
        if head == 'fine':
            self.up = nn.Conv2d(width, mid*4, 1); self.m1 = nn.Conv2d(mid+4, mid, 3, padding=1); self.m2 = nn.Conv2d(mid, mid, 3, padding=1)
            self.t1 = nn.Conv2d(mid+2, top, 3, padding=1); self.t2 = nn.Conv2d(top, top, 3, padding=1); self.t3 = nn.Conv2d(top, 1, 3, padding=1)
            self.k = nn.Conv2d(mid, 2, 3, padding=1)
            for l in (self.t3, self.k): l.weight = l.weight*0; l.bias = l.bias*0
    def rain(self, shape):
        if os.environ.get('RAIN') == '0': return mx.zeros(shape)
        if GIVEN[0] is None: return mx.random.normal(shape)
        return GIVEN[0][0 if shape[1] > 500 else 1]
    def old(self, x):
        n = self.first; h = first = n.a(mx.concatenate([x, nothing_drawn(x)], -1))
        for i, l in enumerate(n.b): h = l(h); h = nn.relu(h) if i < DEEP-1 else h+first
        return h
    def __call__(self, x):
        n = self.net; h = n.a(mx.concatenate([x, nothing_drawn(x)], -1))
        if 'context' in self: h = h+self.context(x)
        first = h
        for i, l in enumerate(n.b): h = l(h); h = nn.relu(h) if i < DEEP-1 else h+first
        for a, b in n.more: h = h + b(nn.relu(a(h)))
        out = (self.soft if self.head == 'free' else n.c)(h if self.head != 'free' else mx.stop_gradient(self.old(x))); light, colour = spread(out[..., :16], 4), enlarged(x[..., 2:4])+spread(out[..., 16:], 2)
        if self.head == 'free':
            N, H, W, _ = x.shape; lk = nn.leaky_relu; half = light.reshape(N, H*2, 2, W*2, 2).mean((2, 4))[..., None]
            m = lk(self.m1(mx.concatenate([enlarged(self.up(lk(h, .1))), half, colour, self.rain((N, H*2, W*2, 1))], -1)), .1); m = m+lk(self.m2(m), .1)
            t = lk(self.t1(mx.concatenate([enlarged(self.down(m)), light, self.rain(light.shape)], -1)), .1); t = t+lk(self.t2(t), .1)
            return light+self.t3(t), colour+self.k(m)
        if self.head == 'fine':
            N, H, W, _ = x.shape; lk = nn.leaky_relu
            half = light.reshape(N, H*2, 2, W*2, 2).mean((2, 4))[..., None]
            m = lk(self.m1(mx.concatenate([spread(self.up(lk(h, .1)), 2), half, colour, self.rain((N, H*2, W*2, 1))], -1)), .1); m = m+lk(self.m2(m), .1)
            t = lk(self.t1(mx.concatenate([twice(m), light, self.rain(light.shape)], -1)), .1); t = t+lk(self.t2(t), .1)
            light, colour = light+self.t3(t), colour+self.k(m)
        return light, colour

class Judge(nn.Module):
    """Looks at each dot first and only then goes coarser, by means, so that it has no grid of its own."""
    def __init__(self):
        super().__init__(); w = (6, 32, 64, 128, 128)
        self.a = [nn.Conv2d(p, q, 3, padding=1) for p, q in zip(w, w[1:])]; self.b = [nn.Conv2d(q, q, 3, padding=1) for q in w[1:]]
        self.c = [nn.Conv2d(q, 1, 3, padding=1) for q in w[2:]]
    def __call__(self, x):
        seen, said = [], []
        for i, (a, b) in enumerate(zip(self.a, self.b)):
            x = nn.leaky_relu(a(x), .2); x = b(x); x = nn.leaky_relu(x/mx.sqrt(mx.mean(x*x, -1, keepdims=True)+1e-6), .2); seen.append(x)
            if i: said.append(self.c[i-1](x))
            if i < 3: n, h, w, c = x.shape; x = x.reshape(n, h//2, 2, w//2, 2, c).mean((2, 4))
        return said, seen

def shown(light, colour, x, at):
    a = mx.concatenate([light, enlarged(colour), enlarged(enlarged(x[..., 1:4]))], -1); j, i = at
    return a[:, j:j+4*S-8, i:i+4*S-8]
TEXTURE, RATE, EXACT = float(os.environ.get('TEXTURE', 0)), float(os.environ.get('RATE', 4e-4)), float(os.environ.get('EXACT', .5))
EDGE = float(os.environ.get('EDGE', 0)); wide = nn.MaxPool2d(5, 1, 2)
def edges(ours, true):
    """Where the shot has a line or an edge the drawing is held to it dot by dot, and so are the steps across and down."""
    strong = mx.stop_gradient(mx.clip((wide(true)+wide(-true)-.1)/.15, 0, 1)); e = ours-true
    return mx.mean(mx.abs(e)*strong)+.5*mx.mean(mx.abs(e[:, 1:]-e[:, :-1])*strong[:, 1:])+.5*mx.mean(mx.abs(e[:, :, 1:]-e[:, :, :-1])*strong[:, :, 1:])
PLAIN = float(os.environ.get('PLAIN', 1))
def calm(y):
    """The shot with only that part of its grain where a surface is plain; lines and what has a shape stay whole."""
    low = blurred(y, 3); nine = nn.MaxPool2d(9, 1, 4); plain = blurred(1-mx.clip((nine(low)+nine(-low)-.06)/.08, 0, 1), 5)
    return y+(PLAIN-1)*plain*(y-low)
def texture(ours, true, side=32, many=48):
    """How far the small patches of the two are apart as a crowd, place by place: seen through filters that are new each time,
    what they say is put in order within each window and compared. Which dot is light is free; a mesh is another crowd than grain."""
    out = 0; c = ours.shape[-1]
    for size, step in ((3, 1), (7, 1), (7, 2)):
        f = mx.random.normal((many, size, size, c)); f = f-f.mean((1, 2), keepdims=True); f = f/mx.sqrt((f*f).sum((1, 2, 3), keepdims=True))
        def crowd(a):
            a = mx.conv2d(a, f, padding=size//2*step, dilation=step); n, h, w, k = a.shape; h, w = h//side, w//side
            a = a[:, :h*side, :w*side].reshape(n, h, side, w, side, k).transpose(0, 1, 3, 5, 2, 4).reshape(n, h, w, k, side*side)
            return mx.sort(a, -1)
        out = out+mx.mean(mx.abs(crowd(ours)-mx.stop_gradient(crowd(true))))
    return out/3
def mean(l): return sum(l)/len(l)

def load(names):
    out, motion = {}, Motion()
    for path, film, first, ys, cs, top, left in shots_in('taught'):
        if film not in names and path.stem not in names: continue
        f = Film(film); xs = []
        for k in range(len(ys)):
            near = [n for n in range(first+k-2, first+k+3) if n in f.at]
            x, _ = lay_around(motion, {n: f.dots(n) for n in near}, {n: f.bright(n) for n in near}, first+k); xs.append(x[top:top+ys.shape[1]//4, left:left+320])
        out[path.stem] = np.stack(xs), np.array(ys), (np.array(cs).transpose(0, 2, 3, 1).astype(np.int16)-128).astype(np.int8)
    return out

def merged(into, new):
    """What was kept, put into a state that has its empty parts as well."""
    for k, v in (new.items() if isinstance(new, dict) else enumerate(new)):
        if isinstance(v, (dict, list)): merged(into[k], v)
        else: into[k] = v
def main(out, head, steps):
    from alone import alone; alone('test'); mx.set_cache_limit(4*2**30); mx.set_memory_limit(16*2**30)
    steps, O = int(steps), WORK/'runs'/out; O.mkdir(parents=True, exist_ok=True); data = list(load(Path(os.environ['TEACH_FILE']).read_text().split() if os.environ.get('TEACH_FILE') else os.environ.get('TEACH', 'JUNON').split(',')).values()); held = load(os.environ['HELD'].split(',')) if os.environ.get('HELD') else {}; print(len(data), 'shots,', sum(len(d[0]) for d in data), 'pictures', flush=True)
    net, critic = Drawer(head), Judge()
    if os.environ.get('START'): net.load_weights(str(WORK/'runs'/os.environ['START']/'last.safetensors'), strict=not os.environ.get('CONTEXT'))
    kept = Drawer(head); mx.eval(net.parameters(), critic.parameters()); kept.update(tree_map(lambda a: a+0, net.parameters()))
    rate = optim.join_schedules([optim.linear_schedule(1e-5, RATE, 100), optim.cosine_decay(RATE, steps-100, 2e-5)], [100])
    one, two = optim.Adam(rate, betas=[.8, .99]), optim.Adam(4e-4, betas=[.5, .95]); state = [net.state, one.state, critic.state, two.state, mx.random.state]
    def cost(net, x, y, c, at, part):
        a, b = net(x); real, sr = critic(shown(y, c, x, at)); false, sf = critic(shown(a, b, x, at))
        said = mean([mx.mean(nn.softplus(mx.stop_gradient(r)-f)) for r, f in zip(real, false)])
        alike = mean([mx.mean(mx.abs(p-mx.stop_gradient(q)))/mx.mean(mx.abs(mx.stop_gradient(q))) for p, q in zip(sf, sr)])
        low = mx.mean(mx.abs(blurred(a, 5)-blurred(y, 5))); col = mx.mean(mx.abs(b-c))
        return 6*low+3*col+EXACT*mx.mean(mx.abs(a-y))+(EDGE*edges(a, y) if EDGE else 0)+TEXTURE*(tex:=texture(a, y)+texture(b, c, 16))+part*(CRITIC*said+min(1., CRITIC*3)*alike), (a, b, mx.stack([low*255, col*255, said, tex*255]))
    def caught(critic, a, b, x, y, c, at):
        s = shown(y, c, x, at); real, _ = critic(s); near, _ = critic(s+SHIFT*mx.random.normal(s.shape)); false, _ = critic(shown(a, b, x, at))
        return mean([mx.mean(nn.softplus(f-r))+2*mx.mean((n-r)**2) for r, n, f in zip(real, near, false)]), mean([mx.mean(r > f) for r, f in zip(real, false)])
    g1, g2 = nn.value_and_grad(net, cost), nn.value_and_grad(critic, caught)
    def step(x, y, c, at, part):
        if PLAIN < 1: y = calm(y)
        (_, (a, b, told)), g = g1(net, x, y, c, at, part); one.update(net, optim.clip_grad_norm(g, 1.)[0])
        (_, right), g = g2(critic, a, b, x, y, c, at); two.update(critic, g); return mx.concatenate([told, right[None]])
    steps_at = {}; rng = np.random.default_rng(1); began = time.time(); sums = []
    begin, going = 0, O/'going.safetensors'; trees = dict(net=net, critic=critic, kept=kept, one=one, two=two)
    if going.exists():
        old = mx.load(str(going)); begin = int(old.pop('step')); one.init(net.trainable_parameters()); two.init(critic.trainable_parameters())
        for k, t in trees.items():
            v = tree_unflatten([(n[len(k)+1:], a) for n, a in old.items() if n.startswith(k+'.')])
            if k in ('one', 'two'): merged(t.state, v)
            else: t.update(v)
        mx.eval(state, kept.parameters()); print('goes on at', begin, flush=True)
    rng = np.random.default_rng(1+begin)
    for i in range(begin, steps):
        if i % 1000 == 0 and i > begin:
            kept.save_weights(str(O/f'{i}.safetensors')); flat = {f'{k}.{n}': a for k, t in trees.items() for n, a in tree_flatten(t.state if k in ('one', 'two') else t.parameters())}
            mx.save_safetensors(str(O/'fresh.safetensors'), flat | {'step': mx.array(i)}); (O/'fresh.safetensors').replace(going); check(out, i, kept, held)
        X, Y, C = [], [], []
        for _ in range(B):
            x, y, c = data[rng.integers(len(data))]; n, h, w, _ = x.shape; k, j, l = rng.integers(n), rng.integers(h-S+1), rng.integers(w-S+1)
            X.append(x[k, j:j+S, l:l+S]); Y.append(y[k, 4*j:4*(j+S), 4*l:4*(l+S), None]); C.append(c[k, 2*j:2*(j+S), 2*l:2*(l+S)])
        at = ((0, 1), (1, 6), (3, 3), (6, 4), (5, 0), (2, 7))[i % 6]
        if at not in steps_at: steps_at[at] = mx.compile(partial(lambda at, x, y, c, part: step(x, y, c, at, part), at), inputs=state, outputs=state)
        told = steps_at[at](mx.array(np.stack(X)), mx.array(np.stack(Y)).astype(mx.float32)/255, mx.array(np.stack(C)).astype(mx.float32)/255, mx.array(min(1, i/200))); mx.eval(state, told); sums.append(np.array(told))
        if i % 5 == 4: q = min(.98, i/(i+100)); kept.update(tree_map(lambda a, b: q*a+(1-q)*b, kept.parameters(), net.parameters())); mx.eval(kept.parameters())
        if i % (TELL := min(steps//5, 1000)) == TELL-1: print(out, i+1, 'low %.2f colour %.2f critic %.2f texture %.3f right %.2f'%tuple(np.mean(sums, 0)), f'{time.time()-began:.0f} s', flush=True); sums = []
    kept.save_weights(str(O/'last.safetensors')); check(out, steps, kept, held); see(out, head, kept)

def check(out, step, net, held):
    """On shots kept out, beside SeedVR2's own: speckle where a surface is plain, strength of edges, and how like they are."""
    rows = []; nine = nn.MaxPool2d(9, 1, 4)
    for x, y, _ in held.values():
        k = len(x)//2; a = net(mx.array(x[k:k+1]))[0]*255; t = mx.array(y[k:k+1, ..., None]).astype(mx.float32); s = blurred(t, 3); r = np.array(nine(s)+nine(-s)).ravel()
        h, g = (np.array(v-blurred(v, 3)).ravel() for v in (a, t)); pl, ed = r < np.percentile(r, 40), r > np.percentile(r, 80); rows.append((h[pl].std()/g[pl].std(), h[ed].std()/g[ed].std(), np.corrcoef(h[ed], g[ed])[0, 1]))
    if rows: print(f'{out} check {step}: speckle %.2f edges %.2f of SeedVR2, like it on edges %.3f'%tuple(np.mean(rows, 0)), flush=True)
def see(out, head, net):
    from judge import joined
    for name, (x, y, c) in load(os.environ.get('SHOW', 'JUNON').split(',')).items():
        q = []
        for k in range(len(x)): q.append(np.array(mx.round(joined(*net(mx.array(x[k:k+1])))[0]*255)).astype(np.uint8))
        np.save(WORK/f'seed/one-{out}-{name}.npy', np.stack(q))
    v = mx.array(x[:1]); mx.eval(net(v)); t = time.time(); [mx.eval(net(v)) for _ in range(20)]; print(out, 'ms a picture', round((time.time()-t)*50, 1), flush=True)

if __name__ == '__main__': main(*sys.argv[1:])
