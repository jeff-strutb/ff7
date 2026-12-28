"""Run in build/film-net after film_width.py 3000 48 64 96 and the 32-channel run. Requires macOS."""
import argparse
import os
import struct
import subprocess
from pathlib import Path
import numpy as np
from safetensors.numpy import load_file

parser = argparse.ArgumentParser()
parser.add_argument('--probe', action='store_true', help='time the larger shapes before fitting')
parser.add_argument('--from96',action='store_true')
parser.add_argument('--steps', type=int, default=3000)
parser.add_argument('widths', type=int, nargs='*')
args = parser.parse_args()
if args.probe and args.from96:
    parser.error('Choose either a timing probe or trained checkpoints.')
widths = args.widths or ([96,128,160,192] if args.probe or args.from96 else [0,16,32,48,64,96])
if any(w not in (0,16,24,32,48,64,96,128,160,192) for w in widths):
    parser.error('Unsupported Metal model width.')
if (args.probe or args.from96) and any(0<w<96 for w in widths):
    parser.error('Widening requires at least 96 channels.')
out = Path('width-gpu').resolve()
native = Path('../../native').resolve()
exe = out/'bench'
subprocess.run(['clang','-O3','-std=gnu11','-fobjc-arc','-DFF7_FILM_COMPUTE','-DFILM_TEST_RGBA',
                '-DFILM_TEST_REQUIRE_GPU','-Iplatform/include','-Iplatform/host',
                'platform/movie/str.c','platform/movie/mdec.c','platform/movie/sharp.c',
                'platform/movie/tests/steady.c','platform/host/posix/host_posix.c',
                'platform/host/apple/film_gpu.m','-framework','Foundation','-framework','Metal',
                '-framework','MetalPerformanceShadersGraph','-framework','MetalPerformanceShaders','-o',exe],cwd=native,check=True)
refs = np.load(out/'ref.npy',mmap_mode='r')
for width in widths:
    env = os.environ.copy()
    env.pop('FF7_FILM_GPU',None)
    env.pop('FF7_FILM_AUTO',None)
    env.pop('FF7_STEADY_FILMS',None)
    work = out/('probe' if args.probe else 'from96' if args.from96 else '.')/f'c{width}'
    work.mkdir(parents=True,exist_ok=True)
    if width:
        folder = out if width>32 else Path('width')
        if args.probe:
            # Reuse the trained 96 channels and pad with zeros for timing.
            params = load_file(out/'c96-3000.safetensors')
            for key,v in params.items():
                params[key] = np.pad(v,[(0,width-96 if n==96 else 0) for n in v.shape])
        else:
            path = Path('shutB.safetensors') if width==16 else folder/f'c{width}-{args.steps}.safetensors'
            if args.from96:
                path = out/f'c{width}-from96-{args.steps}.safetensors'
            params = load_file(path)
        assert params['a.weight'].shape==(width,3,3,4)
        assert all(np.isfinite(v).all() for v in params.values())
        binary = work/'opening.bin'
        with binary.open('wb') as f:
            f.write(struct.pack('<4sI',b'FF7Y',width))
            for k in ['a',*(f'b.{i}' for i in range(5)),'c']:
                params[k+'.weight'].transpose(1,2,3,0).astype('<f4').tofile(f)
                params[k+'.bias'].astype('<f4').tofile(f)
        env['FF7_FILM_GPU'] = str(binary)
    proc = subprocess.Popen([exe,'../native/data/psx/movies/OPENINGE.MOV','946','125'],
                            stdout=subprocess.PIPE,env=env)
    errors = []
    for n in range(946,1071):
        pixels = proc.stdout.read(320*224*64)
        if len(pixels)!=320*224*64:
            raise RuntimeError(f'GPU bench failed at {width}, frame {n}, exit {proc.wait()}')
        if n in (990,991,1003,1015,1023):
            (work/f'{n}.rgba').write_bytes(pixels)
        if n%4!=3:
            continue
        rgba = np.frombuffer(pixels,np.uint8).reshape(896,1280,4)
        y = rgba[:,:,:3] @ np.array([.299,.587,.114],np.float32)
        e = (y-refs[n-940])[36:-36,36:-36]
        errors.append([n,np.mean(abs(e)),np.mean(abs(np.diff(e,axis=0))),np.mean(abs(np.diff(e,axis=1)))])
    stats = proc.stdout.read().decode().splitlines()
    assert proc.wait()==0
    np.savetxt(work/'errors.txt',errors)
    print(width,len(errors),'MAE dy dx',np.mean(errors,0)[1:],stats[1],flush=True)
