"""From build/film-net/all. Benchmark the actual decoder and both native paths."""
import os
import subprocess
import sys
from film_rtsr import root, out, src, H, W, RTSR, mx, np, Y
sys.path.insert(0,os.getcwd())
from teach import big

movie = root/'platform/movie'
films = root.parent/'build/native/data/psx/movies'
for name,files in [('original',['sharp.c']),('candidate',['tests/rtsr.c','-DRTSR_CHECK'])]:
    subprocess.run(['clang','-O3','-std=gnu11','-I../include','-I../host','-DFILM_TEST_RGBA',
                    'str.c','mdec.c','tests/steady.c','../host/posix/host_posix.c',*files,
                    '-framework','Accelerate','-o',out.resolve()/name],cwd=movie,check=True)

assert [int(t.split()[1]) for t in (src/'test.in.txt').read_text().splitlines()] == list(range(988,1028))
rows = np.fromfile(src/'test.in',np.uint8).reshape(40,-1)[:,:H*W*3].reshape(40,H,W,3)
video = np.load(src/'test.in.vsr.npy',mmap_mode='r')
refs = []
for x,v in zip(rows,video):
    g = big(mx.array(x[None]).astype(mx.float32)/255)[0]
    refs.append([np.array(t @ Y)*255 for t in (g,mx.array(v).astype(mx.float32))])

for tag in ['original','dual500','dual1000','dual1500','dual2000','detail500','detail1000','detail1500']:
    baseline = tag=='original'
    env = os.environ.copy()
    env['RTSR_BIN'] = str(out/(tag+'.bin'))
    exe = out/('original' if baseline else 'candidate')
    p = subprocess.Popen([exe,films/'OPENINGE.MOV','988','40'],env=env,stdout=subprocess.PIPE)
    if not baseline:
        x = np.frombuffer(p.stdout.read(H*W*4),np.float32).reshape(1,H,W)
        pred = np.frombuffer(p.stdout.read(H*W*64),np.float32).reshape(H,W,4,4)
        y = pred.transpose(0,2,1,3).reshape(H*4,W*4)+x[0].repeat(4,0).repeat(4,1)
        model = RTSR()
        model.load_weights(str(out/(tag+'.safetensors')))
        delta = np.abs(y-np.array(model(mx.array(x)))[0]).max()
        print(tag,'native max error',delta,flush=True)
        assert delta < 1e-4
    errors = []
    for i,targets in enumerate(refs):
        rgba = np.frombuffer(p.stdout.read(H*W*64),np.uint8).reshape(4*H,4*W,4)
        luma = rgba[:,:,:3] @ np.array([.299,.587,.114],np.float32)
        errors.append([np.mean(abs((luma-t)[36:-36,36:-36])) for t in targets])
    stats = p.stdout.read().decode().splitlines()
    assert p.wait()==0
    print(tag,'ESRGAN/VSR MAE',np.mean(errors,0),stats[1],flush=True)
