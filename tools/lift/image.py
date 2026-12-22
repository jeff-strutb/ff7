"""The original image and the function map, read once and shared by the lifter's passes."""
import csv, os, struct

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
EXE = os.path.join(ROOT, 'orig', 'ff7.exe')
BASE = 0x400000
# four functions whose mapped size stops before their last statement (docs/DENOMINATOR.md)
CUT_SHORT = {0x52C215: 524, 0x52CF80: 524, 0x59DAD1: 491, 0x6B1DE4: 4}


class Image:
    def __init__(self, path=EXE):
        d = self.data = open(path, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3C)[0]
        nsec = struct.unpack_from('<H', d, pe + 6)[0]
        opt = struct.unpack_from('<H', d, pe + 20)[0]
        self.sections = []
        for k in range(nsec):
            o = pe + 24 + opt + 40 * k
            name = d[o:o + 8].rstrip(b'\0').decode()
            vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
            self.sections.append((name, BASE + va, max(vs, rs), rp, rs))
        self.imports = {}
        self._imports(pe)

    def section(self, va):
        for s in self.sections:
            if s[1] <= va < s[1] + s[2]:
                return s[0]
        return None

    def off(self, va):
        for _, sva, _, rp, rs in self.sections:
            if sva <= va < sva + rs:
                return rp + va - sva
        return None

    def read(self, va, n):
        o = self.off(va)
        return None if o is None else self.data[o:o + n]

    def u32(self, va):
        b = self.read(va, 4)
        return None if b is None or len(b) < 4 else struct.unpack('<I', b)[0]

    def cstr(self, va, limit=512):
        """The string at va if it reads as one, else None."""
        b = self.read(va, limit)
        if not b:
            return None
        n = b.find(b'\0')
        if n < 0:
            return None
        s = b[:n]
        return s if all(32 <= c < 127 or c in (9, 10, 13) for c in s) else None

    def _imports(self, pe):
        rva = struct.unpack_from('<I', self.data, pe + 24 + 104)[0]
        if not rva:
            return
        o = self.off(BASE + rva)
        while True:
            ilt, _, _, name, iat = struct.unpack_from('<IIIII', self.data, o)
            o += 20
            if not name:
                break
            dll = self.cstr(BASE + name).decode()
            k = 0
            while True:
                t = self.u32(BASE + (ilt or iat) + 4 * k)
                if not t:
                    break
                sym = '%s_%d' % (dll.split('.')[0], t & 0xFFFF) if t >> 31 else self.cstr(BASE + t + 2).decode()
                self.imports[BASE + iat + 4 * k] = sym
                k += 1

    def is_text(self, va):
        return self.section(va) == '.text'

    def is_data(self, va):
        s = self.section(va)
        return s is not None and s != '.text' and s != '.rsrc'


def functions():
    """{va: (size, name)} of every mapped function."""
    with open(os.path.join(ROOT, 'config', 'ghidra_functions.csv')) as f:
        out = {int(r['va'], 16): (int(r['size']), r['name']) for r in csv.DictReader(f)}
    for va, more in CUT_SHORT.items():
        out[va] = (out[va][0] + more, out[va][1])
    return out


def import_argbytes():
    """Argument bytes of each stdcall import, from the decorated names in the import libraries."""
    import glob, re
    out = {}
    for p in glob.glob(os.path.join(ROOT, 'tools', 'msvc5sp3', 'lib', '*.[Ll][Ii][Bb]')):
        for m in re.finditer(rb'__imp__(\w+)@(\d+)', open(p, 'rb').read()):
            out[m.group(1).decode()] = int(m.group(2))
    return out
