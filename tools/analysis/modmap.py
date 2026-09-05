import sys, struct, re, collections, bisect
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
d=open('orig/ff7.exe','rb').read()
pe=struct.unpack('<I',d[0x3c:0x40])[0]; nsec=struct.unpack('<H',d[pe+6:pe+8])[0]; optsz=struct.unpack('<H',d[pe+20:pe+22])[0]; opt=pe+24
imgbase=struct.unpack('<I',d[opt+28:opt+32])[0]; so=opt+optsz
secs=[]
for i in range(nsec):
    s=d[so+40*i:so+40*i+40]; name=s[:8].rstrip(b'\0'); vsize,vaddr,rsize,rptr=struct.unpack('<IIII',s[8:24]); secs.append((name,vaddr,vsize,rptr,rsize))
def off2va(off):
    for name,vaddr,vsize,rptr,rsize in secs:
        if rptr<=off<rptr+rsize: return imgbase+vaddr+(off-rptr)
tname,tva,tvs,tptr,trs=[s for s in secs if s[0]==b'.text'][0]
t=d[tptr:tptr+trs]; base=imgbase+tva; end=base+len(t)
# --- function census by linear sweep: starts = call targets U (prologue after ret/int3/jmp)
md=Cs(CS_ARCH_X86,CS_MODE_32)
tgts=set()
for m in re.finditer(rb'\xe8',t):
    p=m.start()
    if p+5>len(t): continue
    tg=base+p+5+struct.unpack('<i',t[p+1:p+5])[0]
    if base<=tg<end: tgts.add(tg)
# prologues preceded by ret/int3/nop
pro=set()
for m in re.finditer(rb'\x55\x8b\xec',t):
    p=m.start()
    if p>0 and t[p-1] in (0xc3,0xcc,0x90) or (p>2 and t[p-3]==0xc2): pro.add(base+p)
# int3-padding boundaries: byte after a run of cc that is a plausible opcode
pad=set()
for m in re.finditer(rb'\xcc+',t):
    e=m.end()
    if e<len(t) and t[e] in (0x55,0x83,0x56,0x53,0x57,0x8b,0xa1,0x33,0x6a,0xb8,0x51,0x81,0xe8,0x68,0xd9,0x8d,0x66,0x80,0xc7,0x0f,0xf3): pad.add(base+e)
starts=sorted(tgts|pro|pad)
print("call targets",len(tgts)," prologue-after-boundary",len(pro)," after-padding",len(pad)," union",len(starts))
fp_b=nofp_b=0; fp_n=nofp_n=0
fnlist=[]
for i,va in enumerate(starts):
    nxt=starts[i+1] if i+1<len(starts) else end
    sz=nxt-va
    fp = t[va-base:va-base+3]==b'\x55\x8b\xec'
    fnlist.append((va,sz,fp))
    if fp: fp_b+=sz; fp_n+=1
    else: nofp_b+=sz; nofp_n+=1
print(f"fp fns {fp_n} bytes {fp_b} ({100*fp_b/len(t):.1f}% of .text); no-fp {nofp_n} bytes {nofp_b}")
# --- module map from source path strings
paths=sorted(set(re.findall(rb'[A-Za-z]:\\[A-Za-z0-9_\\. -]+\.(?:cpp|CPP|c|h)\x00',d)))
# index push imm32 / mov imm32 refs in text: build map imm->positions
refs=collections.defaultdict(list)
for m in re.finditer(rb'[\x68\xb8\xb9\xba\xbe\xbf\xbb]',t):
    p=m.start()
    if p+5<=len(t):
        v=struct.unpack('<I',t[p+1:p+5])[0]; refs[v].append(base+p)
# also mov [ebp-x], imm32 (c7 45 xx imm32) and push offset within c7 forms: skip
mods={}
svas=[bisect.bisect_right([f[0] for f in fnlist],0)]
fstarts=[f[0] for f in fnlist]
def fn_of(va):
    i=bisect.bisect_right(fstarts,va)-1
    return fnlist[i] if i>=0 else None
rows=[]
for pth in paths:
    for m in re.finditer(re.escape(pth),d):
        va=off2va(m.start())
        if va is None: continue
        rs=refs.get(va,[])
        if not rs: continue
        fns=sorted({fn_of(r)[0] for r in rs})
        rows.append((min(fns),max(fns),len(rs),len(fns),pth[:-1].decode()))
rows.sort()
print("\nmodule map (from __FILE__ strings passed to the tracking allocator): lo hi refs fns path")
for r in rows: print(f"{r[0]:#x} {r[1]:#x} {r[2]:4d} {r[3]:4d} {r[4]}")
# fp% per 64KB with lib boundary hint
print("\nfp% by 64KB bin (fns, bytes-in-fp%)")
bins=collections.defaultdict(lambda:[0,0,0])
for va,sz,fp in fnlist:
    k=(va-base)//0x10000; bins[k][0]+=1; bins[k][1]+=sz; bins[k][2]+=sz if fp else 0
for k in sorted(bins): print(f"{base+k*0x10000:#x} {bins[k][0]:4d} {100*bins[k][2]/bins[k][1]:5.1f}")
# top call targets
cnt=collections.Counter()
for m in re.finditer(rb'\xe8',t):
    p=m.start()
    if p+5>len(t): continue
    tg=base+p+5+struct.unpack('<i',t[p+1:p+5])[0]
    if base<=tg<end: cnt[tg]+=1
print("\ntop call targets:")
for va,c in cnt.most_common(25):
    ins=list(md.disasm(t[va-base:va-base+24],va))[:4]
    print(f"  {va:#x} x{c:5d}  "+" ; ".join(f"{i.mnemonic} {i.op_str}" for i in ins))
# strings referencing CRT
for s in [b'runtime error',b'R6002',b'GetCommandLineA',b'MEMORY ERROR: COULD NOT ALLOCATE']:
    p=d.find(s)
    print(s, f"at VA {off2va(p):#x}" if p>=0 else 'none')
# largest fp functions
big=sorted([f for f in fnlist if f[2]],key=lambda f:-f[1])[:12]
print("\nlargest /Od-style functions:"); 
for va,sz,fp in big: print(f"  {va:#x} {sz}")
import json; json.dump(fnlist,open('fnlist.json','w'))
