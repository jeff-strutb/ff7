"""Sample codegen style of a PE .text: frame pointers, /Od store-reload signatures,
thiscall density, x87 density, function-size distribution. Uses capstone."""
import struct, sys, re, collections
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

def load(path):
    d = open(path, 'rb').read()
    pe = struct.unpack('<I', d[0x3c:0x40])[0]
    nsec = struct.unpack('<H', d[pe+6:pe+8])[0]
    optsz = struct.unpack('<H', d[pe+20:pe+22])[0]
    opt = pe + 24
    imgbase = struct.unpack('<I', d[opt+28:opt+32])[0]
    so = opt + optsz
    for i in range(nsec):
        s = d[so+40*i:so+40*i+40]
        name = s[:8].rstrip(b'\0')
        vsize, vaddr, rsize, rptr = struct.unpack('<IIII', s[8:24])
        if name == b'.text':
            return d[rptr:rptr+rsize], imgbase + vaddr
    raise SystemExit('no .text')

def main(path, label):
    t, base = load(path)
    end = base + len(t)
    # function starts = direct call targets
    tgts = set()
    for m in re.finditer(rb'\xe8', t):
        p = m.start()
        if p + 5 > len(t): continue
        rel = struct.unpack('<i', t[p+1:p+5])[0]
        tg = base + p + 5 + rel
        if base <= tg < end: tgts.add(tg)
    starts = sorted(tgts)
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = False
    stats = collections.Counter()
    sizes = []
    fp_sizes = []
    nofp_sizes = []
    x87_dense = 0
    od_like = 0
    per_fn = []
    N = len(starts)
    for i, va in enumerate(starts):
        nxt = starts[i+1] if i+1 < N else end
        off = va - base
        blob = t[off:off+min(nxt-va, 65536)]
        insns = list(md.disasm(blob, va))
        if not insns: continue
        # crude end: last ret before int3 padding, else up to next start
        n = len(insns)
        # find end: first 'int3' after a ret, or end
        endi = n
        for k, ins in enumerate(insns):
            if ins.mnemonic == 'int3':
                endi = k; break
        insns = insns[:endi]
        if not insns: continue
        size = insns[-1].address + insns[-1].size - va
        sizes.append(size)
        mn = [ins.mnemonic for ins in insns]
        ops = [ins.op_str for ins in insns]
        fp = len(insns) >= 2 and mn[0] == 'push' and ops[0] == 'ebp' and mn[1] == 'mov' and ops[1] == 'ebp, esp'
        eh = len(insns) >= 2 and mn[0] == 'push' and ops[0] in ('-1', '0xffffffff')
        stats['fns'] += 1
        if fp: stats['frame_ptr'] += 1; fp_sizes.append(size)
        else: nofp_sizes.append(size)
        if eh: stats['eh_frame'] += 1
        # /Od signature: store to [ebp-N] then immediately reload same slot into a reg
        sr = 0
        for k in range(len(insns)-1):
            a, b = insns[k], insns[k+1]
            if a.mnemonic == 'mov' and a.op_str.startswith('dword ptr [ebp') and b.mnemonic == 'mov' and b.op_str.endswith(a.op_str.split(', ')[0]) and ', ' in a.op_str:
                dst = a.op_str.split(', ')[0]
                if b.op_str.split(', ')[1] == dst:
                    sr += 1
        # also: 'mov eax, dword ptr [ebp+8]' style arg reloads counted
        x87 = sum(1 for m_ in mn if m_.startswith('f') and m_ not in ('fs',))
        calls = sum(1 for m_ in mn if m_ == 'call')
        thiscall = 0
        vcall = 0
        for k in range(1, len(insns)):
            if mn[k] == 'call':
                if ops[k].startswith('dword ptr [e') and not ops[k].startswith('dword ptr [0x'):
                    vcall += 1
                # ecx set within 3 insns before
                for j in range(max(0, k-3), k):
                    if mn[j] == 'mov' and ops[j].startswith('ecx, '):
                        thiscall += 1; break
        esp_locals = sum(1 for o in ops if '[esp' in o)
        ebp_locals = sum(1 for o in ops if '[ebp' in o)
        mmx = sum(1 for m_ in mn if m_ in ('movq','movd','paddw','psubw','pmullw','pmulhw','punpcklbw','punpckhbw','packuswb','emms','paddd','psrlw','psraw','psllw','pand','por','pxor','pcmpgtw'))
        per_fn.append((va, size, len(insns), fp, sr, x87, calls, thiscall, vcall, esp_locals, ebp_locals, mmx))
        stats['insns'] += len(insns)
        stats['store_reload'] += sr
        stats['x87'] += x87
        stats['calls'] += calls
        stats['thiscall_like'] += thiscall
        stats['vcalls'] += vcall
        stats['esp_locals'] += esp_locals
        stats['ebp_locals'] += ebp_locals
        stats['mmx'] += mmx
        if x87 * 4 > len(insns): x87_dense += 1
        if sr >= 3 and sr * 15 > len(insns): od_like += 1
    fns = stats['fns']
    print(f"== {label}: {fns} functions (direct-call targets), {stats['insns']} insns, .text {len(t)} B")
    print(f"  frame-pointer prologue: {stats['frame_ptr']} ({100*stats['frame_ptr']/fns:.1f}%)   EH frame: {stats['eh_frame']}")
    print(f"  store-then-reload same ebp slot (unoptimised signature): {stats['store_reload']} total; functions that look /Od: {od_like} ({100*od_like/fns:.1f}%)")
    print(f"  locals via [esp]: {stats['esp_locals']}  via [ebp]: {stats['ebp_locals']}")
    print(f"  x87 insns: {stats['x87']} ({100*stats['x87']/stats['insns']:.2f}% of insns); x87-dense functions (>25%): {x87_dense} ({100*x87_dense/fns:.1f}%)")
    print(f"  calls: {stats['calls']}; ecx-loaded-before-call (thiscall-like): {stats['thiscall_like']}; indirect reg calls (vtable/fptr): {stats['vcalls']}; mmx insns: {stats['mmx']}")
    sizes.sort()
    import statistics
    print(f"  size: median {statistics.median(sizes)} B, mean {statistics.mean(sizes):.0f}, p90 {sizes[int(0.9*len(sizes))]}, p99 {sizes[int(0.99*len(sizes))]}, max {sizes[-1]}")
    big = sorted(per_fn, key=lambda r: -r[1])[:15]
    print("  largest:")
    for r in big:
        print(f"    {r[0]:#x} {r[1]:7d} B  insns={r[2]:6d} fp={int(r[3])} storeReload={r[4]:4d} x87={r[5]:5d} calls={r[6]:4d} vcalls={r[8]:3d} mmx={r[11]}")
    if fp_sizes and nofp_sizes:
        print(f"  fp fns: n={len(fp_sizes)} median {statistics.median(fp_sizes)} B; no-fp fns: n={len(nofp_sizes)} median {statistics.median(nofp_sizes)} B")
    # buckets by size
    buckets = collections.Counter()
    for s in sizes:
        b = '<64' if s < 64 else '<256' if s < 256 else '<1K' if s < 1024 else '<4K' if s < 4096 else '<16K' if s < 16384 else '>=16K'
        buckets[b] += 1
    print("  size buckets:", dict(buckets))
    bytes_b = collections.Counter()
    for s in sizes:
        b = '<64' if s < 64 else '<256' if s < 256 else '<1K' if s < 1024 else '<4K' if s < 4096 else '<16K' if s < 16384 else '>=16K'
        bytes_b[b] += s
    print("  bytes by bucket:", dict(bytes_b))
    return per_fn

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
