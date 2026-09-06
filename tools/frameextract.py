"""Align my recompiled function to the original by mnemonic sequence and read off,
for each ebp-relative displacement, the mapping recomp_offset -> orig_offset."""
import sys, struct, re, collections, difflib
sys.path.insert(0,'tools')
from score import find_func
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

OBJ='build/match/obj/ad_data.obj'; SYM='BuildFieldTiles'
ORIG='build/match/orig/0x00623c98_full.bin'; VA=0x623c98
nm, code, relocs = find_func(OBJ, SYM)
orig=open(ORIG,'rb').read()
md=Cs(CS_ARCH_X86,CS_MODE_32)
def dis(blob, base):
    out=[]
    for i in md.disasm(blob, base):
        out.append(i)
    return out
oi=dis(orig, VA)
ri=dis(code, VA)  # recomp base VA irrelevant for ebp offsets
def key(i):  # mnemonic + operand shape (mask ebp disp and imm)
    s=i.op_str
    s=re.sub(r'ebp - 0x[0-9a-f]+','ebp-D',s)
    s=re.sub(r'ebp \+ 0x[0-9a-f]+','ebp+D',s)
    s=re.sub(r'0x[0-9a-f]+','I',s)
    return i.mnemonic+' '+s
ok=[key(i) for i in oi]; rk=[key(i) for i in ri]
sm=difflib.SequenceMatcher(a=ok, b=rk, autojunk=False)
disp=re.compile(r'ebp - (0x[0-9a-f]+)')
pairs=collections.Counter()
aligned=0
for tag,i1,i2,j1,j2 in sm.get_opcodes():
    if tag=='equal':
        for k in range(i2-i1):
            o=oi[i1+k]; r=ri[j1+k]; aligned+=1
            om=disp.search(o.op_str); rm=disp.search(r.op_str)
            if om and rm:
                pairs[(int(rm.group(1),16), int(om.group(1),16))]+=1
print(f"aligned {aligned} / orig {len(oi)}")
# recomp_off -> most common orig_off
byrec=collections.defaultdict(collections.Counter)
for (ro,oo),c in pairs.items(): byrec[ro][oo]+=c
print("recomp_off -> orig_off (count):")
for ro in sorted(byrec):
    top=byrec[ro].most_common(3)
    print(f"  -{ro:#05x} -> "+", ".join(f"-{o:#x}x{c}" for o,c in top))
