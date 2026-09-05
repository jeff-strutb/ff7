"""Instruction-aligned scorer. usage: score2.py <obj> <symbol> <orig.bin> [--n N] [--ctx N] [--relocs] [--all]"""
import sys, re, struct, difflib, collections, os
sys.path.insert(0, os.path.dirname(__file__))
from score import find_func
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
FUNC_VA = 0x41fb14
md = Cs(CS_ARCH_X86, CS_MODE_32)
def norm(ins, relocs=None):
    m, o = ins.mnemonic, ins.op_str
    if m.startswith('j') or m == 'call':
        if re.match(r'^0x[0-9a-f]+$', o): return m + ' T'
    if relocs is not None:
        if any(off in relocs for off in range(ins.address, ins.address + ins.size)):
            # the relocated field is the LAST number in the operand string (disp32 or imm32)
            nums = list(re.finditer(r'(?<![a-z])(0x[0-9a-f]+|\d+)(?![a-z0-9*])', o))
            if nums:
                last = nums[-1]; o = o[:last.start()] + 'A' + o[last.end():]
    else:
        o = re.sub(r'0x[0-9a-f]{6,}', 'A', o)          # absolute addresses / relocated immediates
    return m + ' ' + o
def dis(buf): return list(md.disasm(buf, 0))
def main():
    obj, want, origp = sys.argv[1:4]
    n = int(sys.argv[sys.argv.index('--n') + 1]) if '--n' in sys.argv else 1
    ctx = int(sys.argv[sys.argv.index('--ctx') + 1]) if '--ctx' in sys.argv else 10
    nm, code, relocs = find_func(obj, want)
    orig = open(origp, 'rb').read()
    code = code[:len(orig)]          # function body only; the trailing jump tables are compared by score.py --raw
    codep = bytearray(code)
    for off in relocs:
        if off + 4 <= len(codep): codep[off:off+4] = b'\xaa\xaa\xaa\x00'   # sentinel 0x00aaaaaa -> 'A'
    a, b = dis(orig), dis(bytes(codep))
    na, nb = [norm(i) for i in a], [norm(i) for i in b]
    sm = difflib.SequenceMatcher(None, na, nb, autojunk=False)
    blocks = sm.get_matching_blocks()
    matched = sum(bl.size for bl in blocks)
    ops = [op for op in sm.get_opcodes() if op[0] != 'equal']
    print(f"{nm}: orig {len(orig)} B / {len(a)} insns; recomp {len(code)} B / {len(b)} insns; aligned {matched} insns; {len(ops)} divergence blocks")
    # reloc consistency over aligned instructions
    bases = collections.defaultdict(set); bad = 0
    off2ins_b = {i.address: i for i in b}
    for bl in blocks:
        for k in range(bl.size):
            ia, ib = a[bl.a + k], b[bl.b + k]
            if ia.size != ib.size: continue
            for off in range(ib.address, ib.address + ib.size):
                if off in relocs:
                    sym, typ = relocs[off]
                    rel = off - ib.address
                    addend = struct.unpack_from('<i', code, off)[0]
                    ov = struct.unpack_from('<I', orig, ia.address + rel)[0]
                    if typ == 0x14: base = (FUNC_VA + ia.address + rel + 4 + struct.unpack_from('<i', orig, ia.address + rel)[0] - addend) & 0xffffffff
                    else: base = (ov - addend) & 0xffffffff
                    bases[sym].add(base)
    incons = {s: v for s, v in bases.items() if len(v) > 1}
    if incons and '--sites' in sys.argv:
        for bl in blocks:
            for k in range(bl.size):
                ia, ib = a[bl.a + k], b[bl.b + k]
                if ia.size != ib.size: continue
                for off in range(ib.address, ib.address + ib.size):
                    if off in relocs and relocs[off][0] in incons:
                        sym, typ = relocs[off]; rel = off - ib.address
                        addend = struct.unpack_from('<i', code, off)[0]; ov = struct.unpack_from('<I', orig, ia.address + rel)[0]
                        print(f"    site recomp+{ib.address:#x} orig+{ia.address:#x} {sym} addend {addend:#x} orig value {ov:#x} -> base {(ov-addend)&0xffffffff:#x}   | {ia.mnemonic} {ia.op_str}")
    if '--relocs' in sys.argv:
        for s in sorted(bases, key=lambda k: min(bases[k])): print(f"  {s:44s} {', '.join(f'{x:#x}' for x in sorted(bases[s]))}")
    if incons: print(f"RELOC INCONSISTENT: " + '; '.join(f"{s}: {[hex(x) for x in sorted(v)]}" for s, v in list(incons.items())[:6]))
    else: print(f"relocs consistent over aligned code ({len(bases)} symbols)")
    if not ops:
        if len(code) == len(orig): print("STRUCTURAL MATCH (all instructions aligned)")
        return
    if '--all' in sys.argv:
        for tag, i1, i2, j1, j2 in ops[:80]:
            print(f"  {tag:8s} orig[{i1}:{i2}] +{a[i1].address if i1 < len(a) else len(orig):#x}  recomp[{j1}:{j2}] +{b[j1].address if j1 < len(b) else len(code):#x}  ({i2-i1} vs {j2-j1} insns)")
    for tag, i1, i2, j1, j2 in ops[:n]:
        print(f"--- {tag} orig[{i1}:{i2}] recomp[{j1}:{j2}]  (orig +{a[i1].address if i1 < len(a) else len(orig):#x}, recomp +{b[j1].address if j1 < len(b) else len(code):#x})")
        la = [f"+{i.address:05x}: {i.mnemonic} {i.op_str}" for i in a[max(0, i1 - 3):min(len(a), max(i2, i1 + 1) + ctx)]]
        lb = [f"+{i.address:05x}: {i.mnemonic} {i.op_str}" for i in b[max(0, j1 - 3):min(len(b), max(j2, j1 + 1) + ctx)]]
        w = max([len(x) for x in la] + [10]) + 2
        print(f"{'ORIG':<{w}}RECOMP")
        for k in range(max(len(la), len(lb))):
            print(f"{(la[k] if k < len(la) else ''):<{w}}{lb[k] if k < len(lb) else ''}")
main()
