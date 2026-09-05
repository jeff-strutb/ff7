import json,sys,collections
sys.path.insert(0,'.')
from codestyle import load
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
t,base=load('orig/ff7.exe'); md=Cs(CS_ARCH_X86,CS_MODE_32)
fn=json.load(open('fnlist.json'))
od_b=opt_b=unk_b=0; opt_bins=collections.Counter(); opt_n=0
for va,sz,fp in fn:
    if fp: od_b+=sz; continue
    e=s=0
    for ins in md.disasm(t[va-base:va-base+sz],va):
        if '[ebp' in ins.op_str: e+=1
        if '[esp' in ins.op_str or ins.mnemonic in('push','pop') and ins.op_str in('esi','edi','ebx'): s+=1
    if e>s: od_b+=sz
    elif s>0: opt_b+=sz; opt_n+=1; opt_bins[(va-base)//0x10000]+=sz
    else: unk_b+=sz
T=len(t)
print(f"/Od-style bytes {od_b} ({100*od_b/T:.1f}%), optimized-style {opt_b} ({100*opt_b/T:.1f}%, {opt_n} fns), unclassified (no stack refs) {unk_b} ({100*unk_b/T:.1f}%)")
print("optimized bytes by 64KB bin:")
for k in sorted(opt_bins): print(f"  {base+k*0x10000:#x} {opt_bins[k]:7d}")
