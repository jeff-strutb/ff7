"""Names and addresses.

psx/config/library.csv     address,name                    Sony's library, by its own names
psx/config/names.csv       segment,token,name,meaning      the game's routines, data and record fields

A token is what a thing is called until it has a name: func_800A317C for a routine, D_800F3944 for
data, a prefix and an offset for the field of a shared record. A token always resolves. A name
resolves through the tables, first in the segment that uses it, then in those the segment sees.

Tokens and names are the American release's. For the Japanese one (rom.RELEASE) psx/config/jp/addresses.csv
(segment,us,jp; carry.py) says where each lies; what only that release has stands in psx/config/jp/names.d,
with its own addresses.
"""
import bisect
import csv
import functools
import os
import re

import rom

TOKEN = re.compile(r'^(?:func|D)_([0-9A-F]{8})(?:_\w+)?$')
_t = None


def _read(name, where=rom.CONFIG_US):
    p = os.path.join(where, name)
    return list(csv.DictReader(open(p, encoding='utf-8'))) if os.path.exists(p) else []


@functools.lru_cache(None)
def moved():
    """-> {(segment, American address): address here}, or None for the American release itself"""
    if rom.RELEASE == 'us':
        return None
    return {(r['segment'], int(r['us'], 16)): int(r['jp'], 16) for r in _read('addresses.csv', rom.CONFIG)}


def here(s, va):
    """where the thing at an American address of segment s lies in this release, or None"""
    m = moved()
    return va if m is None else m.get((s, va))


@functools.lru_cache(None)
def _back():
    out = {}
    for (s, a), b in sorted((moved() or {}).items()):
        out.setdefault(s, []).append((b, a))
    return {s: sorted(l) for s, l in out.items()}


def american(s, va):
    """the American address of what lies here at va, or of what stands before it"""
    if moved() is None:
        return va
    l = _back().get(s, [])
    k = bisect.bisect(l, (va, 0xffffffff))
    return l[k - 1][1] if k else va


class Table:
    def __init__(self):
        self.va, self.name, self.fields = {}, {}, {}
        for r in _read('library.csv'):
            self._add('main', int(r['address'], 16), r['name'])
        for r in _read('names.csv'):
            m = TOKEN.match(r['token'])
            if m:
                self._add(r['segment'], int(m.group(1), 16), r['name'])
            else:
                self.fields[r['token']] = r['name']

        if rom.RELEASE != 'us':
            for r in (r for f in sorted(os.listdir(os.path.join(rom.CONFIG, 'names.d'))) if f.endswith('.csv') for r in _read(os.path.join('names.d', f), rom.CONFIG)):
                self._add(r['segment'], int(TOKEN.match(r['token']).group(1), 16), r['name'], True)

    def _add(self, s, va, name, own=False):
        va = va if own else here(s, va)
        if va is None:
            return
        if self.va.get((s, name), va) != va:
            raise SystemExit('name %s given to %08X and %08X in %s' % (name, self.va[s, name], va, s))
        self.va[s, name] = va
        self.name.setdefault((s, va), name)

    def resolve(self, s, name):
        """-> the address of a symbol used in segment s, or None"""
        for n in rom.BY[s].sees:
            if (n, name) in self.va:
                return self.va[n, name]
        m = TOKEN.match(name)
        if m and moved() is not None:
            return next((x for x in (here(n, int(m.group(1), 16)) for n in rom.BY[s].sees) if x is not None), None)
        return int(m.group(1), 16) if m else None

    def of(self, s, va, code=False):
        """-> what segment s calls an address: its name, or its token when it has none"""
        for n in rom.BY[s].sees:
            if (n, va) in self.name:
                return self.name[n, va]
        return ('func_%08X' if code else 'D_%08X') % va


def table():
    global _t
    if _t is None:
        _t = Table()
    return _t
