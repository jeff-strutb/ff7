"""Score a COFF .obj function against original bytes with relocation masking.
usage: score.py <obj> <symbol-substring> <orig.bin> [--dump N] [--ctx N]
Prints size, first divergence offset, and a side-by-side disassembly window."""
import struct, sys
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

def parse_obj(path):
    d = open(path, 'rb').read()
    nsec = struct.unpack_from('<H', d, 2)[0]
    symptr = struct.unpack_from('<I', d, 8)[0]
    nsym = struct.unpack_from('<I', d, 12)[0]
    strtab = symptr + nsym * 18
    def symname(i):
        off = symptr + i * 18
        raw = d[off:off + 8]
        if raw[:4] == b'\0\0\0\0':
            so = struct.unpack_from('<I', raw, 4)[0]
            return d[strtab + so:d.index(b'\0', strtab + so)].decode('latin1')
        return raw.split(b'\0')[0].decode('latin1')
    secs = []
    for s in range(nsec):
        off = 20 + s * 40
        name = d[off:off + 8].split(b'\0')[0].decode('latin1')
        size = struct.unpack_from('<I', d, off + 16)[0]
        raw = struct.unpack_from('<I', d, off + 20)[0]
        roff = struct.unpack_from('<I', d, off + 24)[0]
        nrel = struct.unpack_from('<H', d, off + 32)[0]
        secs.append(dict(name=name, size=size, raw=raw, roff=roff, nrel=nrel))
    syms = []
    i = 0
    while i < nsym:
        off = symptr + i * 18
        nm = symname(i)
        val = struct.unpack_from('<I', d, off + 8)[0]
        secnum = struct.unpack_from('<h', d, off + 12)[0]
        cls = d[off + 16]; aux = d[off + 17]
        syms.append((i, nm, val, secnum, cls))
        i += 1 + aux
    return d, secs, syms, symname

def find_func(path, want):
    d, secs, syms, symname = parse_obj(path)
    # function symbols: class 2 (external) or 3 (static) in a .text section
    cands = [s for s in syms if s[3] > 0 and secs[s[3] - 1]['name'].startswith('.text') and want in s[1] and s[4] in (2, 3)]
    if not cands:
        raise SystemExit('symbol not found: ' + want + '  have: ' + ', '.join(s[1] for s in syms if s[3] > 0 and s[4] in (2, 3))[:2000])
    idx, nm, val, secnum, cls = cands[0]
    sec = secs[secnum - 1]
    # function extent: up to next symbol in same section, else section end
    nxt = min([s[2] for s in syms if s[3] == secnum and s[2] > val and s[4] in (2, 3)] + [sec['size']])
    code = d[sec['raw'] + val:sec['raw'] + nxt]
    relocs = {}
    for r in range(sec['nrel']):
        o = sec['roff'] + r * 10
        rva = struct.unpack_from('<I', d, o)[0]
        sidx = struct.unpack_from('<I', d, o + 4)[0]
        typ = struct.unpack_from('<H', d, o + 8)[0]
        if val <= rva < nxt:
            relocs[rva - val] = (symname(sidx), typ)
    return nm, code, relocs

FUNC_VA = 0x41fb14
def main():
    global FUNC_VA
    obj, want, origp = sys.argv[1:4]
    if '--va' in sys.argv: FUNC_VA = int(sys.argv[sys.argv.index('--va') + 1], 16)
    ctx = 12
    if '--ctx' in sys.argv: ctx = int(sys.argv[sys.argv.index('--ctx') + 1])
    nm, code, relocs = find_func(obj, want)
    orig = open(origp, 'rb').read()
    mask = set()
    for off, (sym, typ) in relocs.items():
        for k in range(4): mask.add(off + k)
    # relocation consistency: every DIR32/REL32 site of a symbol must imply the same original address
    import collections
    bases = collections.defaultdict(set)
    for off, (sym, typ) in sorted(relocs.items()):
        if off + 4 > len(orig): continue
        addend = struct.unpack_from('<i', code, off)[0]
        ov = struct.unpack_from('<I', orig, off)[0]
        if typ == 0x14:  # REL32: target = site_va + 4 + disp ; site_va = FUNC_VA + off
            base = (FUNC_VA + off + 4 + struct.unpack_from('<i', orig, off)[0] - addend) & 0xffffffff
        else:
            base = (ov - addend) & 0xffffffff
        bases[sym].add(base)
    bad = {s_: b for s_, b in bases.items() if len(b) > 1}
    if '--relocs' in sys.argv:
        for s_ in sorted(bases, key=lambda k: min(bases[k])): print(f"  {s_:40s} -> {', '.join(f'{b:#x}' for b in sorted(bases[s_]))}")
    if bad:
        print(f"RELOC INCONSISTENT ({len(bad)} symbols map to >1 address): " + '; '.join(f"{s_}: {[hex(b) for b in sorted(b)]}" for s_, b in list(bad.items())[:8]))
    n = min(len(code), len(orig))
    diffs = [i for i in range(n) if i not in mask and code[i] != orig[i]]
    first = diffs[0] if diffs else None
    print(f"{nm}: recomp {len(code)} B, orig {len(orig)} B, relocs {len(relocs)}, masked-diff bytes {len(diffs)}")
    if not diffs and len(code) == len(orig):
        print("MATCH"); return
    if first is None:
        print("prefix matches; size differs"); first = n
    print(f"first divergence at +{first:#x}")
    if '--all' in sys.argv:
        # list divergence regions (gaps > 8 bytes between diffs start a new region)
        regs = []
        for i in diffs:
            if regs and i - regs[-1][1] <= 8: regs[-1][1] = i
            else: regs.append([i, i])
        print(f"{len(regs)} divergence regions:", ' '.join(f"+{a:#x}..+{b:#x}" for a, b in regs[:60]))
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    start = max(0, first - 40)
    # align start to an instruction boundary by disassembling from 0 (cheap enough)
    def window(buf, label):
        out = []
        insns = list(md.disasm(buf, 0))
        # find insn index covering 'start'
        k0 = next((k for k, ins in enumerate(insns) if ins.address + ins.size > start), 0)
        for ins in insns[max(0, k0 - 2):k0 + ctx]:
            flag = '<<' if ins.address <= first < ins.address + ins.size else '  '
            out.append(f"{flag} +{ins.address:05x}: {ins.mnemonic} {ins.op_str}")
        return out
    a = window(orig, 'orig'); b = window(code, 'recomp')
    w = max(len(x) for x in a) + 2
    print(f"{'ORIG':<{w}}RECOMP")
    for i in range(max(len(a), len(b))):
        print(f"{(a[i] if i < len(a) else ''):<{w}}{b[i] if i < len(b) else ''}")

if __name__ == '__main__':
    main()
