"""VC5 SP3 C1XX local-symbol hash (proven by probe fit 2026-09-05):
   h = 0; for each char: h = (h << 2) + (h >> 4) + c   (32-bit)
   bucket = (h ^ (h >> 16)) & 15
/Od assigns frame slots by walking buckets 0..15 ascending; within a bucket the LATER declaration
comes first (nearest ebp). Function-scope locals only; compiler temporaries follow."""
import sys
def h(s):
    v = 0
    for c in s: v = ((v << 2) + (v >> 4) + ord(c)) & 0xffffffff
    return v
def bucket(s):
    v = h(s); return (v ^ (v >> 16)) & 15
def frame_order(decl):
    return [decl[i] for i in sorted(range(len(decl)), key=lambda i: (bucket(decl[i]), -i))]
if __name__ == '__main__':
    for n in sys.argv[1:]: print(f"{n:16s} bucket {bucket(n):2d}")
