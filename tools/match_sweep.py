#!/usr/bin/env python3
"""Compile every tagged TU under src/ with VC5 SP3 /Od and diff each @implements function
against the bytes of the original ff7.exe.

    python3 tools/match_sweep.py [file.cpp ...]     # all tagged TUs by default

Tag form (one line, directly above the function, preceded by a WHAT IT DOES comment):
    /* @implements 0x0041FB14 ff7 RunActorScript */
The function's size and the end of its trailing jump tables come from config/functions.csv.
A function is MATCH only when the body is byte-identical modulo relocations AND every
relocation site of every symbol implies one consistent original address AND the trailing
tables (up to `end`) also match. Writes build/match/report.csv.
"""
import os, re, sys, csv, glob, struct, subprocess, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from score import find_func

WINE = os.path.join(ROOT, 'tools', 'wine.sh')
CL = os.path.join(ROOT, 'tools', 'msvc5sp3', 'bin', 'CL.EXE')
EXE = os.path.join(ROOT, 'orig', 'ff7.exe')
OUT = os.path.join(ROOT, 'build', 'match')
IMAGE_BASE, TEXT_RVA, TEXT_RAW = 0x400000, 0x1000, 0x400

def load_map():
    m = {}
    with open(os.path.join(ROOT, 'config', 'functions.csv')) as f:
        for row in csv.DictReader(f):
            m[int(row['va'], 16)] = (int(row['size']), row['name'], int(row['end'], 16) if row.get('end') else None)
    return m

def orig_bytes(va, n):
    with open(EXE, 'rb') as f:
        f.seek(va - IMAGE_BASE - TEXT_RVA + TEXT_RAW); return f.read(n)

def tags(src):
    return [(int(m.group(1), 16), m.group(2), m.group(3)) for m in
            re.finditer(r'@implements\s+(0x[0-9A-Fa-f]+)\s+(\w+)\s+(\w+)', open(src).read())]

def compile_tu(src):
    obj = os.path.join(OUT, 'obj', os.path.splitext(os.path.basename(src))[0] + '.obj')
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    cmd = ['sh', WINE, CL, '/nologo', '/Od', '/W3', '/I', 'Z:' + os.path.join(ROOT, 'include'),
           '/c', 'Z:' + src, '/Fo' + 'Z:' + obj]
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    err = [l for l in (p.stdout + p.stderr).splitlines() if 'error' in l.lower() or 'warning' in l.lower()]
    return (obj if os.path.exists(obj) else None), err

def score_fn(obj, name, va, size, end):
    sym, code, relocs = find_func(obj, name)
    body = orig_bytes(va, size)
    mask = {off + k for off in relocs for k in range(4)}
    n = min(len(code), len(body))
    diffs = sum(1 for i in range(n) if i not in mask and code[i] != body[i])
    size_ok = len(code) >= len(body)
    # relocation consistency over the body
    bases = collections.defaultdict(set)
    for off, (s, typ) in relocs.items():
        if off + 4 > len(body): continue
        addend = struct.unpack_from('<i', code, off)[0]
        if typ == 0x14: base = (va + off + 4 + struct.unpack_from('<i', body, off)[0] - addend) & 0xffffffff
        else: base = (struct.unpack_from('<I', body, off)[0] - addend) & 0xffffffff
        bases[s].add(base)
    incons = sorted(s for s, b in bases.items() if len(b) > 1)
    tables_ok = None
    if end:
        full = orig_bytes(va, end - va)
        m = min(len(code), len(full))
        tables_ok = (len(code) == len(full)) and all(i in mask or code[i] == full[i] for i in range(m))
    status = 'MATCH' if diffs == 0 and size_ok and not incons and tables_ok is not False else 'DIFF'
    return dict(va=f'0x{va:08X}', name=name, status=status, size=size, recomp=len(code), diffs=diffs,
                reloc_incons=';'.join(incons), tables='ok' if tables_ok else ('n/a' if tables_ok is None else 'DIFF'),
                symbols=len(bases))

def main():
    files = sys.argv[1:] or sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.cpp'), recursive=True))
    fmap = load_map(); rows = []
    for src in files:
        src = os.path.abspath(src)
        t = tags(src)
        if not t: continue
        obj, err = compile_tu(src)
        for l in err: print('  ', l)
        for va, binname, name in t:
            if va not in fmap: print(f'{va:#010x} {name}: not in config/functions.csv'); continue
            size, mapname, end = fmap[va]
            if obj is None: rows.append(dict(va=f'0x{va:08X}', name=name, status='COMPILE-ERROR')); continue
            r = score_fn(obj, name, va, size, end); r['file'] = os.path.relpath(src, ROOT); rows.append(r)
            print(f"{r['status']:6s} {r['va']} {name:24s} {r['recomp']:6d}/{size:<6d} B  diffs={r['diffs']:<4d} relocs-consistent={'yes' if not r['reloc_incons'] else 'NO: ' + r['reloc_incons']}  tables={r['tables']}  {r['file']}")
    os.makedirs(OUT, exist_ok=True)
    keys = ['va', 'name', 'status', 'size', 'recomp', 'diffs', 'reloc_incons', 'tables', 'symbols', 'file']
    with open(os.path.join(OUT, 'report.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=keys); w.writeheader()
        for r in rows: w.writerow({k: r.get(k, '') for k in keys})
    n = sum(1 for r in rows if r['status'] == 'MATCH'); tot = sum(r.get('size', 0) for r in rows if r['status'] == 'MATCH')
    print(f"{n}/{len(rows)} tagged functions byte-exact ({tot} B of 3,843,584 B .text = {100*tot/3843584:.3f}%)")

if __name__ == '__main__':
    main()
