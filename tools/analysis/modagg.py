import re,collections,json,bisect,sys
F=sys.argv[1]                       # the saved output of modmap.py
fn=json.load(open('fnlist.json')); starts=[f[0] for f in fn]
L={};H={};N=collections.Counter()
m=0
for line in open(F):
    if line.startswith('module map'): m=1; continue
    if line.startswith('fp% by'): break
    if m and line.startswith('0x'):
        a,b,r,n,p=line.split(None,4); p=p.strip(); a=int(a,16); b=int(b,16)
        L[p]=min(L.get(p,a),a); H[p]=max(H.get(p,b),b); N[p]+=int(n)
def fpstat(lo,hi):
    i=bisect.bisect_left(starts,lo); j=bisect.bisect_right(starts,hi)
    fs=fn[i:j]; 
    if not fs: return 0,0,0
    b=sum(f[1] for f in fs); fb=sum(f[1] for f in fs if f[2]); return len(fs),b,100*fb/b
print(f"{'lo':10s} {'hi':10s} {'refs':>4s} {'fns':>5s} {'KB':>6s} {'fp%':>5s}  path")
for p in sorted(L,key=lambda p:L[p]):
    n,b,pct=fpstat(L[p],H[p])
    print(f"{L[p]:#010x} {H[p]:#010x} {N[p]:4d} {n:5d} {b/1024:6.1f} {pct:5.1f}  {p}")
