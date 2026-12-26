"""Names and addresses.

psx/config/library.csv     address,name                    Sony's library, by its own names
psx/config/names.csv       segment,token,name,meaning      the game's routines, data and record fields

A token is what a thing is called until it has a name: func_800A317C for a routine, D_800F3944 for
data, a prefix and an offset for the field of a shared record. A token always resolves. A name
resolves through the tables, first in the segment that uses it, then in those the segment sees.
"""
import csv
import os
import re

import rom

TOKEN = re.compile(r'^(?:func|D)_([0-9A-F]{8})(?:_\w+)?$')
_t = None


def _read(name):
    p = os.path.join(rom.CONFIG, name)
    return list(csv.DictReader(open(p, encoding='utf-8'))) if os.path.exists(p) else []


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

    def _add(self, s, va, name):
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
