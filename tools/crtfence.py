#!/usr/bin/env python3
"""Fence the statically linked library code of ff7.exe -> config/library.csv.

    python3 tools/crtfence.py            # rebuild config/library.csv
    python3 tools/crtfence.py --check    # rebuild in memory, compare, print the summary
    python3 tools/crtfence.py -v         # also list what stayed unresolved in the library blocks

Method.  The exe was linked with the Service Pack 3 multithreaded CRT.  Its
LIBCMT.LIB and LIBC.LIB are taken from the service pack itself (reference/msvc/sp3,
unpacked once with cabextract into build/sp3lib); every other library, and the CRT
when the service pack is not on hand, comes from tools/msvc5sp3/lib.  They are COFF
archives and their members are parsed directly.  Every code section of every member is laid over
.text with its relocated fields masked, and a hit only counts when

  1. its start, or one of its public symbols, is a function start of
     config/ghidra_functions.csv,
  2. every relocation in it is consistent: the address the exe holds for a
     symbol (dword minus addend, or call target) is the same at every site in
     the whole library, equals the place the symbol's own section was matched
     at, and for __imp_ symbols is the IAT slot of the import of that name.

Sections with many fixed bytes and one possible place are accepted first.  The
symbol addresses they imply then decide the short or repeated ones, until
nothing more can be decided.  A section that still fits several places is left
out, never guessed.

Extension.  Two further rules, each named in the evidence column:
  thunk      a bare `jmp [IAT]` (ff 25): the import library's stub, named from
             the import table.
  neighbour  functions that fit no section, lying in a gap whose two sides are
             both matched library functions, when nothing in the gap refers to
             a game source path.  The linker puts a library's members side by
             side, so such a gap can only hold another member of the library.
A function is never fenced for lacking a frame pointer.

Library order is preference order: a section that is byte-identical in two
libraries is credited to the first one.
"""
import bisect
import collections
import csv
import io
import os
import re
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, 'orig', 'ff7.exe')
LIBDIR = os.path.join(ROOT, 'tools', 'msvc5sp3', 'lib')
SP3EXE = os.path.join(ROOT, 'reference', 'msvc', 'sp3', 'vssp3_1.exe')
SP3DIR = os.path.join(ROOT, 'build', 'sp3lib')
FUNCS = os.path.join(ROOT, 'config', 'ghidra_functions.csv')
OUT = os.path.join(ROOT, 'config', 'library.csv')

# Static-code libraries that a VC5 link can pull in.  Debug libraries and
# pure import libraries are not listed: the latter only give ff 25 thunks.
LIBS = ['LIBCMT.LIB', 'LIBC.LIB', 'LIBCI.LIB', 'LIBCIMT.LIB', 'LIBCP.LIB', 'LIBCPMT.LIB',
        'OLDNAMES.LIB', 'DXGUID.LIB', 'DDRAW.LIB', 'DSOUND.LIB', 'DINPUT.LIB', 'D3DRM.LIB',
        'STRMBASE.LIB', 'STRMIIDS.LIB', 'AMSTRMID.LIB', 'QUARTZ.LIB', 'UUID.LIB', 'OLE32.LIB',
        'WINMM.LIB', 'MSACM32.LIB', 'LARGEINT.LIB', 'COMSUPP.LIB', 'VFW32.LIB', 'LZ32.LIB',
        'SCRNSAVE.LIB', 'GLAUX.LIB', 'ATL.LIB', 'MFCUIA32.LIB', 'CTL3D32S.LIB', 'PENTER.LIB']
MINFIX = 14          # fixed bytes needed to accept a unique hit with no other support


class Exe:
    def __init__(self, path=EXE):
        d = self.d = open(path, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        nsec, optsz = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
        self.base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
        so = pe + 24 + optsz
        self.secs = []
        for i in range(nsec):
            name = d[so + 40 * i:so + 40 * i + 8].rstrip(b'\0').decode()
            vs, va, rs, rp = struct.unpack_from('<4I', d, so + 40 * i + 8)
            self.secs.append((name, self.base + va, vs, rp, rs))
        _, self.tva, self.tsize, rp, rs = self.secs[0]
        self.text = d[rp:rp + self.tsize]
        self.iat = {}
        rva = struct.unpack_from('<I', d, pe + 24 + 96 + 8)[0]
        while True:
            ilt, _, _, nm, ft = struct.unpack_from('<5I', d, self.off(self.base + rva))
            if not nm:
                break
            dll = self.cstr(self.base + nm)
            k = 0
            while True:
                e = struct.unpack_from('<I', d, self.off(self.base + (ilt or ft) + 4 * k))[0]
                if not e:
                    break
                fn = '#%d' % (e & 0xffff) if e >> 31 else self.cstr(self.base + e + 2)
                self.iat[self.base + ft + 4 * k] = (dll, fn)
                k += 1
            rva += 20

    def off(self, va):
        for _, s, vs, rp, rs in self.secs:
            if s <= va < s + max(vs, rs):
                return rp + va - s
        raise ValueError(hex(va))

    def cstr(self, va):
        o = self.off(va)
        return self.d[o:self.d.index(b'\0', o)].decode('latin1')

    def at(self, va, n):
        return self.text[va - self.tva:va - self.tva + n]


def load_functions():
    with open(FUNCS) as f:
        return [(int(r['va'], 16), int(r['size']), r['name']) for r in csv.DictReader(f)]


def object_blocks(exe, funcs):
    """Starts of linked objects: a function start that is 16-aligned and preceded by 0xCC fill."""
    out = [funcs[0][0]]
    for (a, s, _), (b, _, _) in zip(funcs, funcs[1:]):
        if b % 16 == 0 and b > a + s and exe.at(b - 1, 1) == b'\xcc':
            out.append(b)
    return out


def library_files():
    """[(library name, origin, path)] in preference order."""
    out = []
    if not os.path.isdir(SP3DIR) and os.path.exists(SP3EXE) and shutil.which('cabextract'):
        subprocess.run(['cabextract', '-q', '-F', '*/vc/lib/libc*.lib', '-d', SP3DIR, SP3EXE], check=True)
    for name in ('LIBCMT.LIB', 'LIBC.LIB'):
        p = os.path.join(SP3DIR, 'VS97_SP3', 'all', 'vc', 'lib', name.lower())
        if os.path.exists(p):
            out.append((name, 'SP3', p))
    if not out:
        print('warning: service pack libraries not found, using the base 5.0 CRT only', file=sys.stderr)
    for name in LIBS:
        p = os.path.join(LIBDIR, name)
        if os.path.exists(p):
            out.append((name, 'base', p))
    return out


# --- COFF archives -----------------------------------------------------------------

def members(path):
    with open(path, 'rb') as f:
        data = f.read()
    if data[:8] != b'!<arch>\n':
        return
    longnames, off = b'', 8
    while off + 60 <= len(data):
        raw, size = data[off:off + 16].rstrip(), int(data[off + 48:off + 58].strip(b' \0'))
        body = data[off + 60:off + 60 + size]
        off += 60 + size + (size & 1)
        if raw == b'/':
            continue
        if raw == b'//':
            longnames = body
            continue
        if raw.startswith(b'/'):
            k = int(raw[1:])
            name = longnames[k:longnames.index(b'\0', k)].decode('latin1')
        else:
            name = raw.decode('latin1')
        yield name.rstrip('/').replace('\\', '/').split('/')[-1].lower(), body


Section = collections.namedtuple('Section', 'rank origin lib member secno data relocs syms mask fixed')


def code_sections(rank, origin, lib, member, b):
    """Yield the code sections of a COFF object with their relocations and symbols."""
    if len(b) < 20 or struct.unpack_from('<H', b, 0)[0] != 0x14c:
        return
    nsec, _, symoff, nsym, opt = struct.unpack_from('<HIIIH', b, 2)
    strtab = symoff + 18 * nsym
    syms, i = {}, 0
    while i < nsym:
        e = b[symoff + 18 * i:symoff + 18 * i + 18]
        val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', e, 8)
        if e[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', e, 4)[0]
            nm = b[o:b.index(b'\0', o)]
        else:
            nm = e[:8].rstrip(b'\0')
        syms[i] = (nm.decode('latin1'), val, sec, typ, cls)
        i += 1 + aux
    for s in range(nsec):
        h = 20 + opt + 40 * s
        _, _, size, rp, relp, _, nrel, _, ch = struct.unpack_from('<IIIIIIHHI', b, h + 8)
        if b[h:h + 8] == b'.text$x\0':      # EH cleanup funclets look alike everywhere
            continue
        if not ch & 0x20 or not size or not rp:
            continue
        data = b[rp:rp + size]
        rels, mask = [], bytearray(size)
        for r in range(nrel):
            o, si, ty = struct.unpack_from('<IIH', b, relp + 10 * r)
            nm, val, sec, _, cls = syms[si]
            if ty not in (6, 7, 0x14):      # DIR32, DIR32NB, REL32
                break
            add = struct.unpack_from('<i', data, o)[0]
            # a static symbol belongs to its member; section symbols carry value 0
            key = nm if cls == 2 else (rank, member, sec, val)
            rels.append((o, ty, key, add))
            mask[o:o + 4] = b'\1\1\1\1'
        else:
            mine = sorted((v, n, c) for n, v, sec, _, c in syms.values()
                          if sec == s + 1 and c in (2, 3, 6) and not n.startswith('.text'))
            body = len(data.rstrip(b'\x90\xcc'))      # alignment fill proves nothing
            yield Section(rank, origin, lib, member, s + 1, data, rels, mine, bytes(mask),
                          body - sum(mask[:body]))


def strip_import(sym):
    s = sym[len('__imp_'):]
    s = s[1:] if s.startswith('_') else s
    return s.split('@')[0]


# --- matching ----------------------------------------------------------------------

def longest_fixed(sec):
    best = (0, 0)
    for m in re.finditer(rb'\0+', sec.mask):
        best = max(best, (m.end() - m.start(), m.start()))
    return best[1], best[0]


def places(exe, sec, starts):
    o, n = longest_fixed(sec)
    if n < 2:
        return []
    needle, out, p = sec.data[o:o + n], [], -1
    while True:
        p = exe.text.find(needle, p + 1)
        if p < 0:
            return out
        a = p - o
        if a >= 0 and any(exe.tva + a + v in starts for v in
                          [0] + [v for v, _, c in sec.syms if c == 2]) and a + len(sec.data) <= len(exe.text):
            t = exe.text[a:a + len(sec.data)]
            if all(m or x == y for m, x, y in zip(sec.mask, sec.data, t)):
                out.append(exe.tva + a)


def implied(exe, sec, va):
    """[(symbol key, address)] that this section placed at va says about its references."""
    out = []
    for o, ty, key, add in sec.relocs:
        v = struct.unpack('<i', exe.at(va + o, 4))[0]
        if ty == 0x14:
            out.append((key, (va + o + 4 + v - add) & 0xffffffff))
        elif ty == 7:
            out.append((key, (v - add + exe.base) & 0xffffffff))
        else:
            out.append((key, (v - add) & 0xffffffff))
    return out


def own(sec, va):
    out = [((sec.rank, sec.member, sec.secno, 0), va)]
    for v, n, c in sec.syms:
        out.append((n if c == 2 else (sec.rank, sec.member, sec.secno, v), va + v))
    return out


def build(exe, funcs, verbose=False):
    starts = {f[0] for f in funcs}
    cand = []
    for rank, (lib, origin, p) in enumerate(library_files()):
        for member, body in members(p):
            for sec in code_sections(rank, origin, lib, member, body):
                pl = places(exe, sec, starts)
                if pl:
                    cand.append((sec, pl))
    imp_ok = {}
    for slot, (dll, fn) in exe.iat.items():
        imp_ok[slot] = fn
    addr, placed, support = {}, {}, collections.Counter()
    conflicts = collections.Counter()

    def fits(sec, va):
        """None if inconsistent, else how many references agree with known facts."""
        n = 0
        loc = {}
        for key, a in implied(exe, sec, va) + own(sec, va):
            if loc.setdefault(key, a) != a:
                return None
            if isinstance(key, str) and key.startswith('__imp_'):
                if imp_ok.get(a) != strip_import(key):
                    return None
                n += 1
            elif key in addr:
                if addr[key] != a:
                    return None
                n += 1
            elif isinstance(key, str) and not (exe.base < a < exe.secs[-1][1]):
                if key not in ('__except_list', '__fltused', '__acrtused'):
                    return None
        return n

    def accept(sec, va, how):
        placed[va] = (sec, how)
        for key, a in implied(exe, sec, va) + own(sec, va):
            addr.setdefault(key, a)

    # Greedy, strongest first.  LIBC and LIBCMT hold many byte-identical sections;
    # ties go to library order, so the first acceptance per address wins.
    todo = sorted(cand, key=lambda c: (len(c[1]) > 1, -c[0].fixed, c[0].rank))
    for need in (40, 24, MINFIX):
        for sec, pl in todo:
            free = [p for p in pl if p not in placed and fits(sec, p) is not None]
            if len(free) == 1 and sec.fixed >= need:
                accept(sec, free[0], 'match')
    changed = True
    while changed:
        changed = False
        for sec, pl in todo:
            ok = [(fits(sec, p), p) for p in pl if p not in placed]
            ok = [(n, p) for n, p in ok if n]
            if len(ok) == 1:
                # either this section's own symbol is already called/known, or its
                # references all point at known library symbols
                accept(sec, ok[0][1], 'match-by-reference')
                changed = True

    vas = [f[0] for f in funcs]
    rows = {}
    for va, (sec, how) in placed.items():
        end = va + len(sec.data)
        i = bisect.bisect_left(vas, va)
        while i < len(vas) and vas[i] < end:
            a, size, _ = funcs[i]
            names = [(c != 2, n) for v, n, c in sec.syms if va + v == a and not n.startswith('$')]
            before = [(v, n) for v, n, c in sec.syms if va + v < a and not n.startswith('$')]
            if names:
                nm = min(names)[1]
            elif before:
                nm = '%s+0x%x' % (before[-1][1], a - va - before[-1][0])
            else:
                nm = '%s+0x%x' % (sec.member, a - va)
            if a not in rows or sec.fixed > rows[a][3]:
                rows[a] = (nm, sec.lib, '%s; %s %s; %d of %d bytes fixed, %d relocations consistent' % (
                    how, sec.origin, sec.member, sec.fixed, len(sec.data), len(sec.relocs)), sec.fixed)
            i += 1
    for a, size, _ in funcs:
        if exe.at(a, 2) == b'\xff\x25':
            slot = struct.unpack('<I', exe.at(a + 2, 4))[0]
            if slot in exe.iat:
                dll, fn = exe.iat[slot]
                rows[a] = (fn, dll, 'thunk; jmp [0x%x] = %s!%s' % (slot, dll, fn), 6)

    # neighbours
    paths = [struct.pack('<I', p) for p in path_addresses(exe)]
    named = {a: k for k, a in addr.items() if isinstance(k, str)}
    left, i = [], 0
    while i < len(funcs):
        if funcs[i][0] in rows:
            i += 1
            continue
        j = i
        while j < len(funcs) and funcs[j][0] not in rows:
            j += 1
        gap = funcs[i:j]
        t = exe.at(gap[0][0], (funcs[j][0] if j < len(funcs) else exe.tva + exe.tsize) - gap[0][0])
        if 0 < i and j < len(funcs) and len(gap) <= 8:
            if any(p in t for p in paths):
                left += [(f, 'the gap refers to a game source path') for f in gap]
            elif rows[funcs[i - 1][0]][1].upper().endswith('.DLL') or rows[funcs[j][0]][1].upper().endswith('.DLL'):
                left += [(f, 'an import thunk is no library neighbour') for f in gap]
            else:
                for f in gap:
                    rows[f[0]] = (named.get(f[0], f[2]), 'LIBCMT.LIB', 'neighbour; between %s and %s%s' % (
                        rows[funcs[i - 1][0]][0], rows[funcs[j][0]][0],
                        '; name from a matched reference' if f[0] in named else ''), 0)
        i = j
    if verbose:
        for f, why in left:
            print('unresolved 0x%08x %5d %s: %s' % (f[0], f[1], f[2], why))
    return rows


def path_addresses(exe):
    _, dva, _, rp, rs = [s for s in exe.secs if s[0] == '.data'][0]
    data = exe.d[rp:rp + rs]
    return {dva + m.start(): m.group()[:-1].decode('latin1')
            for m in re.finditer(rb'[A-Za-z]:\\[A-Za-z0-9_\\. -]+\.(?:cpp|CPP|c|h)\0', data)}


def render(rows, funcs):
    size = {f[0]: f[1] for f in funcs}
    s = io.StringIO()
    w = csv.writer(s, lineterminator='\n')
    w.writerow(['va', 'size', 'name', 'library', 'evidence'])
    for a in sorted(rows):
        w.writerow(['0x%08x' % a, size[a]] + list(rows[a][:3]))
    return s.getvalue()


# library functions the matching places but cannot name, named from what they do
PROVEN = {0x7A5DEA: ('__CIatan2', 'LIBCMT.LIB',
                     'its dispatch table at 0x98E1E0 names atan2; jumps to __cintrindisp2')}


def main():
    exe, funcs = Exe(), load_functions()
    rows = build(exe, funcs, '-v' in sys.argv)
    for va, r in PROVEN.items():
        rows[va] = r
    txt = render(rows, funcs)
    if '--check' in sys.argv:
        with open(OUT) as f:
            same = f.read() == txt
        print('config/library.csv is %s' % ('current' if same else 'STALE'))
        if not same:
            sys.exit(1)
    else:
        with open(OUT, 'w') as f:
            f.write(txt)
    size = {f[0]: f[1] for f in funcs}
    n, b = collections.Counter(), collections.Counter()
    for a, r in rows.items():
        k = (r[2].split(';')[0], r[1])
        n[k] += 1
        b[k] += size[a]
    for k in sorted(n):
        print('%-20s %-14s %4d functions %6d bytes' % (k + (n[k], b[k])))
    print('total %d functions, %d bytes' % (len(rows), sum(b.values())))


if __name__ == '__main__':
    main()
