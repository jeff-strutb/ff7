"""compare.py A B: how far the outputs of two compute tests (compute.c) lie apart."""
import sys
import numpy as np

a, b = (np.fromfile(p, np.float32) for p in sys.argv[1:3])
if a.size != b.size or not a.size:
    sys.exit('different sizes: %d, %d' % (a.size, b.size))
off = np.abs(a - b)
print('%d numbers, largest %.4g, difference at most %.3g, mean %.3g' % (a.size, np.abs(a).max(), off.max(), off.mean()))
sys.exit(int(off.max() > (float(sys.argv[3]) if len(sys.argv) > 3 else 1e-4)))
