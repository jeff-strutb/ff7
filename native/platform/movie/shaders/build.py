"""Regenerate both runtime shaders from film.hlsl with glslang and SPIRV-Tools. Then dxbc.c, on Windows."""
import json
from pathlib import Path
import struct
import subprocess
import tempfile
import zlib

root = Path(__file__).resolve().parent
src = root/'film.hlsl'
words = {}
with tempfile.TemporaryDirectory() as tmp:
    for entry in ('transform','multiply','gather','point1','join','finish'):
        binary = Path(tmp)/(entry+'.spv')
        subprocess.run(['glslangValidator','-D','-g0','-V','-S','comp','-e',entry,str(src),'-o',str(binary)],check=True)
        optimized = Path(tmp)/(entry+'.opt.spv')
        subprocess.run(['spirv-opt','-O','--target-env=vulkan1.0',str(binary),'-o',str(optimized)],check=True)
        subprocess.run(['spirv-val','--target-env','vulkan1.0',str(optimized)],check=True)
        data = optimized.read_bytes()
        words[entry] = struct.unpack('<%dI' % (len(data)//4),data)
with (root/'film_shader.h').open('w') as out:
    print('/* From film.hlsl via build.py. */\n#ifdef FILM_SPIRV',file=out)
    for entry, w in words.items():
        print('static const uint32_t film_%s[] = {' % entry,file=out)
        for i in range(0,len(w),8):
            print('    '+''.join('0x%08x,' % v for v in w[i:i+8]),file=out)
        print('};',file=out)
    print('#else\n#define FILM_HLSL_SUM 0x%08xu' % zlib.crc32(src.read_bytes()),file=out)
    print('static const char film_hlsl[] =',file=out)
    for line in src.read_text().splitlines(True):
        print(json.dumps(line),file=out)
    print(';\n#endif',file=out)
