"""Run from build/film-net/all with the same Python as film_wide.py."""
import os
import sys
import subprocess
from pathlib import Path
sys.path.insert(0,str(Path.cwd()))
from net7 import mx, np
from film_targets import teacher

source_dir = sys.argv[2] if len(sys.argv) > 2 else None


out = Path(sys.argv[1]).resolve()
movie = Path('../../../native/platform/movie').resolve()
films = Path('../../native/data/psx/movies').resolve()
numbers = range(988,1028)
(out/'test.list').write_text(''.join(f'OPENINGE.MOV {n}\n' for n in numbers))
subprocess.run(['./look','pick',out/'test.in',out/'test.list',films],check=True)
h,w = 224,320
rows = np.fromfile(out/'test.in',np.uint8).reshape(len(numbers),8*h*w)
references = []
for frame in teacher(rows, 'test.in', out, source_dir):
    references.append(np.array(frame @ mx.array([.299,.587,.114]))*255)

def export(path):
    weights = mx.load(str(path))
    steps, biases, coeffs = [], [], []
    for key in ['a',*(f'b.{i}' for i in range(7)),'c']:
        a = np.array(weights[key+'.weight']).transpose(1,2,3,0)
        scale = np.maximum(np.abs(a).max((0,1,2)),1e-6)/2047
        steps.extend(scale.tolist())
        biases.extend(weights[key+'.bias'].tolist())
        coeffs.extend(np.rint(a/scale).astype(int).flatten().tolist())
    inputs = weights["a.weight"].shape[-1]
    assert inputs in (4,8) and len(coeffs) == 72576 + 288*(inputs-4) and len(steps) == 280
    with (out/'wide.h').open('w') as f:
        print('#define SHARP_INPUTS',inputs,file=f)
        print('enum { SHARP_WEIGHTS=%d, SHARP_ADDED=280 };'%len(coeffs),file=f)
        print('static const char *sharp_films[]={"OPENINGE.MOV"};',file=f)
        print('static const struct {int film,table,from,turns;} sharp_scenes[]={{0,0,1,0}};',file=f)
        for typ,key,values in [('float','steps',steps),('float','added',biases),('int16_t','weights',coeffs)]:
            print(f'static const {typ} sharp_{key}[1][{len(values)}] = {{ {{',file=f)
            for i in range(0,len(values),16):
                print(','.join(map(str,values[i:i+16]))+',',file=f)
            print('} };',file=f)

    return inputs

# Isolated benchmark build. Keep the shipping table format and player untouched.
source = (movie/'sharp.c').read_text()
for old,new in [('sharp_tables.h','wide.h'),('N = 16, LAST_N','N = 32, LAST_N'),
                ('LAYERS = 7, ADDING = 5, LAST = 6','LAYERS = 9, ADDING = 7, LAST = 8'),
                ('BEYOND = 8','BEYOND = 10'),('sums[4][LAST_N','sums[4][N'),
                ('N / LANES, 4, s->w','N / LANES, 2, s->w')]:
    assert old in source
    source = source.replace(old,new)
(out/'wide.c').write_text(source)
test = (movie/'tests/steady.c').read_text()
marker = 'memcpy(frames[1][a]'
assert marker in test
test = test.replace(marker,'fwrite(frames[0][a],64,w*h,stdout);\n        '+marker)
(out/'bench.c').write_text(test)
for label in ['base',300,600,900,1200]:
    if label != 'base':
        inputs = export(out/f'wide-{label}.safetensors')
    exe = out/f'bench-{label}'
    subprocess.run(['clang','-O3','-std=gnu11','-I',movie,'-I',movie/'tests',
                    '-I',movie.parent/'host','-I',movie.parent/'include',
                    movie/'str.c',movie/'mdec.c',movie/'sharp.c' if label=='base' else out/'wide.c',
                    out/'bench.c',movie.parent/'host/posix/host_posix.c','-o',exe],check=True)
    for disabled in ([False,True] if label != 'base' and inputs == 8 else [False]):
        env = os.environ.copy()
        env.pop('FF7_TEST_NO_PRIOR',None)
        if disabled:
            env['FF7_TEST_NO_PRIOR'] = '1'
        proc = subprocess.Popen([exe,films/'OPENINGE.MOV','988','40'],stdout=subprocess.PIPE,env=env)
        errors = []
        for ref in references:
            rgba = np.frombuffer(proc.stdout.read(64*w*h),np.uint8).reshape(4*h,4*w,4)
            y = rgba[:,:,:3] @ np.array([.299,.587,.114],np.float32)
            e = (y-ref)[36:-36,36:-36]
            errors.append([np.mean(abs(e)),np.mean(abs(np.diff(e,axis=0))),np.mean(abs(np.diff(e,axis=1)))])
        stats = proc.stdout.read().decode().splitlines()
        assert proc.wait() == 0
        print(label,'no history' if disabled else 'normal','teacher MAE, dy, dx',np.mean(errors,axis=0),stats[1],flush=True)
