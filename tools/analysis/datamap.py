import struct, re, collections
d=open('orig/ff7.exe','rb').read()
pe=struct.unpack('<I',d[0x3c:0x40])[0]; nsec=struct.unpack('<H',d[pe+6:pe+8])[0]; optsz=struct.unpack('<H',d[pe+20:pe+22])[0]; opt=pe+24
imgbase=struct.unpack('<I',d[opt+28:opt+32])[0]; so=opt+optsz
for i in range(nsec):
    s=d[so+40*i:so+40*i+40]; name=s[:8].rstrip(b'\0'); vsize,vaddr,rsize,rptr=struct.unpack('<IIII',s[8:24])
    if name==b'.data': D=d[rptr:rptr+rsize]; dva=imgbase+vaddr; dvs=vsize
print(f".data raw {len(D)} B, virtual {dvs} B -> BSS {dvs-len(D)} B")
zero=sum(1 for b in D if b==0)
print(f"zero bytes in raw .data: {zero} ({100*zero/len(D):.1f}%)")
# classify 4KB pages
lo=imgbase; hi=imgbase+0xb50000
ptrs=0; strs=0
for i in range(0,len(D)-3,4):
    v=struct.unpack('<I',D[i:i+4])[0]
    if lo<=v<hi: ptrs+=1
print(f"dwords that look like image pointers: {ptrs} ({ptrs*4} B)")
sl=sum(len(m.group()) for m in re.finditer(rb'[\x20-\x7e]{6,}\x00',D))
print(f"printable string bytes: {sl}")
# per-64KB density of nonzero
print("nonzero% per 128KB of raw .data:")
for k in range(0,len(D),0x20000):
    ch=D[k:k+0x20000]; nz=sum(1 for b in ch if b)
    print(f"  {dva+k:#x} {100*nz/len(ch):5.1f}")
