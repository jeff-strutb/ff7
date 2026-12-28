"""Run from build/film-net. Default compares the shipping table and three fine-tunes."""
import os
import subprocess
import sys
from pathlib import Path
import numpy as np
from safetensors.numpy import load_file

out = Path('width')
movie = Path('../../native/platform/movie').resolve()
films = Path('../native/data/psx/movies')
refs = np.load(out/'ref.npy',mmap_mode='r')
labels = sys.argv[1:] or ['shipping','c16-3000','c24-3000','c32-3000']
if os.getenv('FF7_STEADY_FILMS') is not None:
    raise SystemExit('Unset FF7_STEADY_FILMS before testing')

def compile_net(label):
    work = out/label
    work.mkdir(exist_ok=True)
    source = movie/'sharp.c'
    if label!='shipping':
        name,_,bits = label.partition('_')
        limit = { '':2047, '16bit':32767 }[bits]
        params = load_file(out/(name+'.safetensors'))
        width = len(params['a.bias'])
        assert width in (16,24,32)
        scales,biases,coeffs = [],[],[]
        for key in ['a',*(f'b.{i}' for i in range(5)),'c']:
            a = params[key+'.weight'].transpose(1,2,3,0)
            scale = np.maximum(np.abs(a).max((0,1,2)),1e-6)/limit
            scales.extend(scale.tolist())
            biases.extend(params[key+'.bias'].tolist())
            coeffs.extend(np.rint(a/scale).astype(int).flatten().tolist())
        assert len(coeffs)==9*width*(4+5*width+24) and len(biases)==6*width+24
        with (work/'sharp_tables.h').open('w') as f:
            print('enum { SHARP_WEIGHTS=%d, SHARP_ADDED=%d };'%(len(coeffs),len(biases)),file=f)
            print('static const char *sharp_films[]={"OPENINGE.MOV"};',file=f)
            print('static const struct {int film,table,from,turns;} sharp_scenes[]={{0,0,1,0}};',file=f)
            for typ,key,values in [('float','steps',scales),('float','added',biases),('int16_t','weights',coeffs)]:
                print(f'static const {typ} sharp_{key}[1][{len(values)}] = {{ {{',file=f)
                for i in range(0,len(values),16):
                    print(','.join(map(str,values[i:i+16]))+',',file=f)
                print('} };',file=f)
        text = source.read_text()
        changes = [('N = 16, LAST_N',f'N = {width}, LAST_N')]
        if width == 32:
            changes += [('sums[4][LAST_N','sums[4][N'),('N / LANES, 4, s->w','N / LANES, 2, s->w')]
        for old,new in changes:
            assert old in text
            text = text.replace(old,new)
        source = work/'sharp.c'
        source.write_text(text)
    exe = work/'bench'
    subprocess.run(['clang','-O3','-std=gnu11','-DFILM_TEST_RGBA','-I',movie,
                    '-I',movie.parent/'host','-I',movie.parent/'include',
                    movie/'str.c',movie/'mdec.c',source,movie/'tests/steady.c',
                    movie.parent/'host/posix/host_posix.c','-o',exe],check=True)
    return exe

for label in labels:
    exe = compile_net(label)
    # Stay outside both weight transitions. Use every fourth frame for
    # reference errors and the whole continuous run for shimmer and timing.
    proc = subprocess.Popen([exe,films/'OPENINGE.MOV','946','125'],stdout=subprocess.PIPE)
    errors = []
    for n in range(946,1071):
        pixels = proc.stdout.read(320*224*64)
        if n in (990,991,1003,1015,1023):
            (exe.parent/f'{n}.rgba').write_bytes(pixels)
        if n%4!=3:
            continue
        rgba = np.frombuffer(pixels,np.uint8).reshape(896,1280,4)
        y = rgba[:,:,:3] @ np.array([.299,.587,.114],np.float32)
        e = (y-refs[n-940])[36:-36,36:-36]
        errors.append([n,np.mean(abs(e)),np.mean(abs(np.diff(e,axis=0))),np.mean(abs(np.diff(e,axis=1)))])
    stats = proc.stdout.read().decode().splitlines()
    assert proc.wait()==0
    np.savetxt(exe.parent/'errors.txt',errors)
    print(label,len(errors),'MAE dy dx',np.mean(errors,0)[1:],stats[1],flush=True)
