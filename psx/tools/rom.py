"""The PlayStation game's programs and where they run.

The executable stays in memory. Everything else is an overlay: a program the
game loads over the last one when a part of it starts. Many overlays run at one
address, so an address means something only together with the program that uses
it. Here a program is a segment, and a routine is known by its segment and the
address it really runs at.

The files come from disc 1 (extract.py) and lie in orig/psx, which is not tracked.

FF7_RELEASE says which release the tools work on: us, the American one, when it is not set, or jp, the
Japanese International one. Both are made from the same C. The second has its own originals, results and
tables of addresses: orig/psx-jp, build/psx-jp, psx/asm-jp and psx/config/jp.
"""
import functools
import os
import struct
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PSX = os.path.join(ROOT, 'psx')
RELEASE = os.environ.get('FF7_RELEASE') or 'us'
if RELEASE not in ('us', 'jp'):
    raise SystemExit('FF7_RELEASE is us or jp, not ' + RELEASE)
SUFFIX = '' if RELEASE == 'us' else '-' + RELEASE
ORIG = os.path.join(ROOT, 'orig', 'psx' + SUFFIX)
BUILD = os.path.join(ROOT, 'build', 'psx' + SUFFIX)
SRC, ASM = os.path.join(PSX, 'src'), os.path.join(PSX, 'asm' + SUFFIX)
CONFIG_US = os.path.join(PSX, 'config')                  # what both releases share lies here
CONFIG = CONFIG_US if RELEASE == 'us' else os.path.join(CONFIG_US, RELEASE)
EXE = {'us': 'SCUS_941.63', 'jp': 'SLPS_010.57'}[RELEASE]

LOW, BATTLE, TOP, MENU = 0x80010000, 0x800A0000, 0x801B0000, 0x801D0000


class Seg:
    """name, file, va (load address), sees (the segments its addresses can mean, in order), group (its area)"""

    def __init__(self, name, file, va, sees, group):
        self.name, self.file, self.va, self.sees, self.group = name, file, va, (name,) + sees, group

    @functools.cached_property
    def data(self):
        d = open(os.path.join(ORIG, self.file), 'rb').read()
        if self.name == 'main':
            return d[2048:]
        k = d.find(b'\x1f\x8b\x08', 0, 16)          # size, .bss size, then the program packed by gzip
        return zlib.decompressobj(31).decompress(d[k:]) if k >= 0 else d

    @property
    def end(self):
        return self.va + len(self.data)

    def holds(self, a):
        return self.va <= a < self.end

    def word(self, a):
        return struct.unpack_from('<I', self.data, a - self.va)[0]

    def words(self, a, n):
        return list(struct.unpack_from('<%dI' % n, self.data, a - self.va))

    def bytes_(self, a, n):
        return self.data[a - self.va:a - self.va + n]


def _segs():
    m = ('main',)
    out = [Seg('main', EXE, LOW, (), 'main'),
           Seg('battle', 'BATTLE/BATTLE.X', BATTLE, m, 'battle'),
           Seg('batini', 'BATTLE/BATINI.X', TOP, ('battle', 'main'), 'battle'),
           Seg('batres', 'BATTLE/BATRES.X', TOP, ('battle', 'main'), 'battle'),
           Seg('brom', 'BATTLE/BROM.X', BATTLE, m, 'battle'),
           Seg('field', 'FIELD/FIELD.BIN', BATTLE, m, 'field'),
           Seg('dschange', 'FIELD/DSCHANGE.X', BATTLE, m, 'field'),
           Seg('ending', 'FIELD/ENDING.X', BATTLE, m, 'field'),
           Seg('world', 'WORLD/WORLD.BIN', BATTLE, m, 'world')]
    out += [Seg(n, 'MINI/%s.BIN' % n.upper(), BATTLE, m, 'mini')
            for n in ('chocobo', 'condor', 'highway', 'jet', 'snobo', 'snobo2', 'submar')]
    out += [Seg(n + 'menu', 'MENU/%sMENU.MNU' % n.upper(), MENU, m, 'menu')
            for n in 'bgin chng cnfg eqip form item limt mgic name paty save shop stat'.split()]
    for f in sorted(os.listdir(os.path.join(ORIG, 'MAGIC'))):
        if f.endswith('.BIN'):
            out.append(Seg('m_' + f[:-4].lower(), 'MAGIC/' + f, TOP, ('battle', 'main'), 'magic'))
    return out


SEGS = _segs()
BY = {s.name: s for s in SEGS}


def seg(name):
    return BY[name]


def where(s, a):
    """-> the segment an address means when code of segment s uses it, or None"""
    for n in BY[s].sees:
        if BY[n].holds(a):
            return n
    return None


def s16(x):
    return x - 0x10000 if x & 0x8000 else x
