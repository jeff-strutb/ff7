#!/usr/bin/env python3
"""Extract the original bytes of every function in config/functions.csv from orig/ff7.exe into
build/match/orig/0x<VA>.bin (the body) and 0x<VA>_full.bin (body + trailing jump tables, up to `end`)."""
import os, csv
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'orig', 'ff7.exe'); OUT = os.path.join(ROOT, 'build', 'match', 'orig')
IMAGE_BASE, TEXT_RVA, TEXT_RAW = 0x400000, 0x1000, 0x400
os.makedirs(OUT, exist_ok=True)
d = open(EXE, 'rb').read()
off = lambda va: va - IMAGE_BASE - TEXT_RVA + TEXT_RAW
n = 0
for row in csv.DictReader(open(os.path.join(ROOT, 'config', 'functions.csv'))):
    va, size = int(row['va'], 16), int(row['size'])
    open(os.path.join(OUT, f'0x{va:08x}.bin'), 'wb').write(d[off(va):off(va) + size])
    if row.get('end'):
        end = int(row['end'], 16); open(os.path.join(OUT, f'0x{va:08x}_full.bin'), 'wb').write(d[off(va):off(end)])
    n += 1
print(f'{n} functions extracted to {os.path.relpath(OUT, ROOT)}')
