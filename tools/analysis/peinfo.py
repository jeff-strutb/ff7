import struct, sys, re, collections

def analyze(path):
    d = open(path, 'rb').read()
    pe = struct.unpack('<I', d[0x3c:0x40])[0]
    assert d[pe:pe+4] == b'PE\0\0'
    machine, nsec, tds, symptr, nsym, optsz, chars = struct.unpack('<HHIIIHH', d[pe+4:pe+24])
    opt = pe + 24
    magic, lmaj, lmin, szcode, szinit, szuninit, entry, basecode, basedata, imgbase = struct.unpack('<HBBIIIIIII', d[opt:opt+32])
    subsys = struct.unpack('<H', d[opt+68:opt+70])[0]
    ndd = struct.unpack('<I', d[opt+92:opt+96])[0]
    dd = [struct.unpack('<II', d[opt+96+8*i:opt+104+8*i]) for i in range(ndd)]
    import datetime
    print(f"== {path}")
    print(f"machine={machine:#x} nsec={nsec} timestamp={datetime.datetime.utcfromtimestamp(tds)} linker={lmaj}.{lmin:02d} subsys={subsys} imagebase={imgbase:#x} entry={imgbase+entry:#x} coff_symbols={nsym} chars={chars:#x}")
    print(f"sizeofcode={szcode} init={szinit} uninit={szuninit}")
    secs = []
    so = opt + optsz
    for i in range(nsec):
        s = d[so+40*i:so+40*i+40]
        name = s[:8].rstrip(b'\0').decode('latin1')
        vsize, vaddr, rsize, rptr = struct.unpack('<IIII', s[8:24])
        flags = struct.unpack('<I', s[36:40])[0]
        secs.append((name, vaddr, vsize, rptr, rsize, flags))
        print(f"  sect {name:8s} rva={vaddr:#08x} vsize={vsize:9d} raw={rsize:9d} flags={flags:#010x}")
    def rva2off(rva):
        for name, vaddr, vsize, rptr, rsize, fl in secs:
            if vaddr <= rva < vaddr + max(vsize, rsize):
                return rptr + (rva - vaddr)
        return None
    def cstr(off):
        e = d.index(b'\0', off)
        return d[off:e].decode('latin1', 'replace')
    names = ['export','import','resource','exception','security','basereloc','debug','arch','globalptr','tls','loadconfig','boundimport','iat','delayimport','com','reserved']
    for i,(rva,sz) in enumerate(dd):
        if rva: print(f"  dd {names[i]:12s} rva={rva:#x} size={sz}")
    # exports
    erva, esz = dd[0]
    if erva:
        o = rva2off(erva)
        nfun, nnames, addrfun, addrnames, addrord = struct.unpack('<IIIII', d[o+20:o+40])
        print(f"exports: {nfun} functions, {nnames} names")
        for i in range(min(nnames, 40)):
            nrva = struct.unpack('<I', d[rva2off(addrnames)+4*i:][:4])[0]
            print("   ", cstr(rva2off(nrva)))
    # imports
    irva, isz = dd[1]
    imports = {}
    if irva:
        o = rva2off(irva)
        while True:
            ilt, tds_, fwd, namerva, iat = struct.unpack('<IIIII', d[o:o+20])
            if namerva == 0: break
            dll = cstr(rva2off(namerva))
            fns = []
            t = rva2off(ilt or iat)
            while True:
                v = struct.unpack('<I', d[t:t+4])[0]
                if v == 0: break
                if v & 0x80000000: fns.append(f"#{v & 0xffff}")
                else: fns.append(cstr(rva2off(v)+2))
                t += 4
            imports[dll] = fns
            o += 20
        for dll, fns in imports.items():
            print(f"import {dll}: {len(fns)}  {' '.join(fns[:12])}{' ...' if len(fns)>12 else ''}")
    # debug dir
    drva, dsz = dd[6]
    if drva:
        o = rva2off(drva)
        for i in range(dsz//28):
            ch, tds2, maj, mn, typ, sz, arva, aptr = struct.unpack('<IIHHIIII', d[o+28*i:o+28*i+28])
            print(f"debug entry type={typ} size={sz} ptr={aptr:#x} sig={d[aptr:aptr+4]!r}")
            if typ == 2:
                print("   codeview:", d[aptr:aptr+min(sz,120)])
    # text analysis
    for name, vaddr, vsize, rptr, rsize, fl in secs:
        if fl & 0x20 and rsize:
            t = d[rptr:rptr+rsize]
            n_pushebp = t.count(b'\x55\x8b\xec')
            n_subesp = len(re.findall(rb'(?<![\x00-\xff]{0}\x90)\x83\xec.', t))
            n_int3_pad = t.count(b'\xcc\xcc\xcc\xcc')
            n_ret_int3 = len(re.findall(rb'(?:\xc3|\xc2..)\xcc', t))
            n_ehprolog = t.count(b'\x6a\xff\x68')  # push -1; push handler
            n_fs0 = t.count(b'\x64\xa1\x00\x00\x00\x00')
            n_call = t.count(b'\xe8')
            # distinct call targets
            tgts = set()
            base = imgbase + vaddr
            for m in re.finditer(rb'\xe8', t):
                p = m.start()
                if p+5 > len(t): continue
                rel = struct.unpack('<i', t[p+1:p+5])[0]
                tg = base + p + 5 + rel
                if base <= tg < base + rsize and (tg - base) % 1 == 0:
                    tgts.add(tg)
            # rough count of function starts by int3/nop padding followed by code
            starts = len(re.findall(rb'\xcc(?=[\x55\x83\x56\x53\x57\x8b\xa1\xe8\x33\x6a\xb8\xe9\xc3\x51\x81])', t))
            print(f"[{name}] size={rsize} push-ebp-mov-ebp-esp={n_pushebp} sub-esp-imm8={n_subesp} EH-prologs(6aff68)={n_ehprolog} fs:[0]-reads={n_fs0} call-rel32={n_call} distinct-call-targets={len(tgts)} int3-runs={n_int3_pad} ret-then-int3={n_ret_int3}")
            # estimate function count from call targets + padding
            fpu = sum(t.count(op) for op in [b'\xd8', b'\xd9', b'\xda', b'\xdb', b'\xdc', b'\xdd', b'\xde', b'\xdf'])
            mmx = len(re.findall(rb'\x0f[\x60-\x6f\x70-\x7f\xd0-\xff]', t))
            print(f"[{name}] x87-opcode-bytes~{fpu} possible-mmx-opcodes~{mmx} emms={t.count(b'\x0f\x77')} cpuid={t.count(b'\x0f\xa2')} rdtsc={t.count(b'\x0f\x31')}")
    # RTTI / C++ markers
    for pat, label in [(b'.?AV', 'RTTI type descriptors .?AV'), (b'.?AU', 'RTTI .?AU'), (b'??_7', 'vftable mangled'), (b'??', 'mangled-ish'), (b'@@', '@@ mangling'), (b'__thiscall', 'thiscall str'), (b'.pdb', '.pdb'), (b'\\Release\\', 'Release path'), (b'\\Debug\\', 'Debug path'), (b'C:\\', 'C:\\ paths'), (b'.cpp', '.cpp'), (b'.c\0', '.c'), (b'Assert', 'Assert'), (b'assert', 'assert'), (b'.obj', '.obj'), (b'Microsoft', 'Microsoft'), (b'MSVCRT', 'MSVCRT'), (b'GLIDE', 'GLIDE'), (b'glide', 'glide'), (b'OpenGL', 'OpenGL'), (b'Direct3D', 'Direct3D'), (b'DirectSound', 'DirectSound'), (b'RAMP', 'RAMP'), (b'MIDI', 'MIDI'), (b'Yamaha', 'Yamaha'), (b'AWE', 'AWE')]:
        c = d.count(pat)
        if c: print(f"marker {label!r}: {c}")
    return d, secs, imgbase

if __name__ == '__main__':
    for p in sys.argv[1:]:
        analyze(p)
