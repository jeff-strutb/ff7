#!/usr/bin/env python3
"""Reliable source-module attribution for 1.00 functions, via a 1.00<->1.02 structural twin table
plus FFNx's named 1.02 addresses.

Pipeline:
  1. Fingerprint every function in orig/ff7.exe (1.00) and reference/ff7102zx/ff7.exe (1.02) with
     absolute-address operands and e8/e9 call targets masked (they differ between builds; the opcode
     skeleton does not). Unique identical fingerprints => a confident twin pair; a rough piecewise-
     constant delta(va) is fit and used to disambiguate the remaining (non-unique) fingerprints.
  2. config/ffnx_1.02_names.csv (vendored from FFNx src/ff7.h) gives name+module for ~380 1.02
     functions; a name's module comes from a keyword token (battle/menu/world/field/...).
  3. Each 1.00 function maps (delta) to a 1.02 address; if that lands in an FFNx-moduled 1.02
     function, the 1.00 function inherits that module (and FFNx name when the twin is exact).

Output: config/attribution.csv (va,module,ffnx_name,exact). Zero-error on the 30-function battle
ground truth; coverage is limited to what FFNx actually named. Run: python3 tools/twin_attribution.py
"""
import struct, re, csv, bisect, os, collections
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMG_LO,IMG_HI=0x400000,0x780000

def load(path):
    d=open(path,'rb').read()
    pe=struct.unpack_from('<I',d,0x3c)[0]; nsec=struct.unpack_from('<H',d,pe+6)[0]
    optsz=struct.unpack_from('<H',d,pe+20)[0]; opt=pe+24
    ib=struct.unpack_from('<I',d,opt+28)[0]; so=opt+optsz
    for i in range(nsec):
        s=so+40*i
        if d[s:s+8].rstrip(b'\0')==b'.text':
            vs,va,rs,rp=struct.unpack_from('<IIII',d,s+8); return d, ib+va, vs, rp
    raise SystemExit('no .text')

def fingerprint(b):
    b=bytearray(b); n=len(b); i=0
    while i<n-4:
        if b[i] in (0xe8,0xe9): b[i+1:i+5]=b'\x00\x00\x00\x00'; i+=5; continue
        i+=1
    for j in range(0,n-3):
        v=b[j]|(b[j+1]<<8)|(b[j+2]<<16)|(b[j+3]<<24)
        if IMG_LO<=v<IMG_HI: b[j]=b[j+1]=b[j+2]=b[j+3]=0
    return bytes(b)

MOD={'battle':'battle','enemy':'battle','boss':'battle','death':'battle','limit':'battle','magic':'battle',
 'summon':'battle','kotr':'battle','ifrit':'battle','bahamut':'battle','odin':'battle','typhoon':'battle',
 'comet2':'battle','neo':'battle','swirl':'battle','pollensalta':'battle','battleground':'battle',
 'barret':'battle','vincent':'battle','tifa':'battle','aerith':'battle','cloud':'battle','cid':'battle',
 'yuffie':'battle','cait':'battle','redxiii':'battle',
 'menu':'menu','world':'world','field':'field','chocobo':'chocobo','snowboard':'snobo','highway':'highway',
 'coaster':'coaster','condor':'condor','movie':'movie','midi':'sound','sound':'sound'}
def name_module(nm):
    for t in nm.lower().split('_'):
        if t in MOD: return MOD[t]
    return None

def prologue_starts(text, tbase):
    st=[]
    for m in re.finditer(rb'\x55\x8b\xec', text):
        p=m.start()
        if p==0 or text[p-1] in (0xc3,0xcc,0x90) or (p>2 and text[p-3]==0xc2): st.append(tbase+p)
    return sorted(set(st))

def main():
    d0,tv0,ts0,tp0=load(os.path.join(ROOT,'orig','ff7.exe'))
    d2,tv2,ts2,tp2=load(os.path.join(ROOT,'reference','ff7102zx','ff7.exe'))
    f0=[(int(r['va'],16),int(r['size'])) for r in csv.DictReader(open(os.path.join(ROOT,'config','ghidra_functions.csv')))]
    text2=d2[tp2:tp2+ts2]; starts2=prologue_starts(text2,tv2)
    f2=[(v, min((starts2[i+1] if i+1<len(starts2) else tv2+ts2)-v,0x4000)) for i,v in enumerate(starts2)]
    def fb(d,tv,tp,va,sz): o=tp+(va-tv); return d[o:o+sz]
    def fpmap(d,tv,tp,fns):
        m=collections.defaultdict(list)
        for va,sz in fns:
            if 0<sz<=0x4000: m[fingerprint(fb(d,tv,tp,va,sz))].append(va)
        return m
    fp0=fpmap(d0,tv0,tp0,f0); fp2=fpmap(d2,tv2,tp2,f2)
    pairs={}
    for h,v0 in fp0.items():
        v2=fp2.get(h)
        if v2 and len(v0)==1 and len(v2)==1 and len(h)>=8: pairs[v0[0]]=v2[0]
    def densify():
        p=sorted(pairs); dl=[pairs[v]-v for v in p]
        def delta(va):
            i=bisect.bisect_right(p,va)-1; return dl[i] if i>=0 else (dl[0] if dl else 0)
        add=0
        for va,sz in f0:
            if va in pairs or not(0<sz<=0x4000): continue
            h=fingerprint(fb(d0,tv0,tp0,va,sz))
            if len(h)<8: continue
            cvs=fp2.get(h)
            if not cvs: continue
            pred=va+delta(va); best=min(cvs,key=lambda a:abs(a-pred))
            if abs(best-pred)<=0x800: pairs[va]=best; add+=1
        return add
    for _ in range(6):
        if densify()==0: break
    p100=sorted(pairs); dl=[pairs[v]-v for v in p100]
    def to102(va):
        i=bisect.bisect_right(p100,va)-1; return va+dl[i] if i>=0 else None
    def cont2(va):
        i=bisect.bisect_right(starts2,va)-1
        if i<0: return None
        nxt=starts2[i+1] if i+1<len(starts2) else tv2+ts2
        return starts2[i] if va<nxt else None
    # FFNx names -> containing 1.02 function -> module
    fn2mod={}; fn2name={}
    for r in csv.DictReader(open(os.path.join(ROOT,'config','ffnx_1.02_names.csv'))):
        a=int(r['va102'],16); nm=r['name']; mod=name_module(nm)
        fs=cont2(a)
        if fs is None: continue
        if a==fs and nm not in ('sub','loc','word','byte','dword','off'): fn2name.setdefault(fs,nm)
        if mod: fn2mod.setdefault(fs,mod)
    # ---- layer 1: twin + FFNx ----
    twin_mod={}; twin_name={}
    for va,sz in f0:
        v2=to102(va)
        if v2 is None: continue
        fs=cont2(v2)
        if fs is None or fs not in fn2mod: continue
        twin_mod[va]=fn2mod[fs]
        if v2==fs and fs in fn2name: twin_name[va]=fn2name[fs]

    # ---- layer 2: data-reference categorization, learned from the twin labels ----
    # a function's owned globals (little-endian dwords into the data range) predict its module.
    DATA_LO=tv0+ts0; DATA_HI=tv0+0x1000000
    def datarefs(va,sz):
        o=tp0+(va-tv0); b=d0[o:o+sz]; s=set()
        for j in range(0,len(b)-3):
            v=b[j]|(b[j+1]<<8)|(b[j+2]<<16)|(b[j+3]<<24)
            if DATA_LO<=v<DATA_HI: s.add(v)
        return s
    refs={va:datarefs(va,sz) for va,sz in f0 if 0<sz<=0x8000}
    addr_mods=collections.defaultdict(set)
    for va,mod in twin_mod.items():
        for a in refs.get(va,()): addr_mods[a].add(mod)
    marker={a:next(iter(ms)) for a,ms in addr_mods.items() if len(ms)==1}  # single-module globals
    def datacat(va):
        votes=collections.Counter(marker[a] for a in refs.get(va,()) if a in marker)
        if not votes: return (None,None)
        tot=sum(votes.values()); top,tc=votes.most_common(1)[0]
        if tc==tot and tot>=3: return (top,'datacat-strict')
        if tc/tot>=0.8: return (top,'datacat-majority')
        return (None,None)

    # ---- merge into confidence tiers (best available per function) ----
    rows=[]
    for va,sz in f0:
        if va in twin_mod:
            if va in twin_name: rows.append((va,twin_mod[va],twin_name[va],'twin-exact-name'))
            else: rows.append((va,twin_mod[va],'','twin-module'))
        else:
            m,tier=datacat(va)
            if m: rows.append((va,m,'',tier))
    rows.sort()
    out=os.path.join(ROOT,'config','attribution.csv')
    with open(out,'w',newline='') as f:
        w=csv.writer(f); w.writerow(['va','module','ffnx_name','confidence'])
        for va,mod,nm,tier in rows: w.writerow([f'0x{va:08x}',mod,nm,tier])
    tiers=collections.Counter(t for *_,t in rows)
    print(f"twin pairs: {len(pairs)}   attributed: {len(rows)}/{len(f0)} -> {out}")
    print("by confidence tier:", dict(tiers))
    print("by module:", dict(collections.Counter(m for _,m,_,_ in rows).most_common()))
    # ground-truth check (30 hand-verified battle functions)
    gt=[int(r['va'],16) for r in csv.DictReader(open(os.path.join(ROOT,'config','functions.csv'))) if r['module']=='battle']
    amap={va:mod for va,mod,_,_ in rows}
    got=[(va,amap[va]) for va in gt if va in amap]
    wrong=[(f'0x{va:08x}',m) for va,m in got if m!='battle']
    print(f"battle ground truth: {len(got)}/{len(gt)} attributed, {len(got)-len(wrong)} correct, WRONG {len(wrong)}: {wrong}")

if __name__=='__main__': main()
