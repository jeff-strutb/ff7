"""Names that are known already, for a comment beside the token: psx/config/names.csv and names.d (the same program,
then main, then battle), else the name of the PC routine that is its pair."""
import csv
import glob
import os
import re

import lots
import rom

_all = _pairs = None


def load():
    global _all, _pairs
    if _all is None:
        _all = {}
        for p in sorted(glob.glob(os.path.join(rom.CONFIG, 'names.d', '*.csv'))) + [os.path.join(rom.CONFIG, 'names.csv')]:
            if os.path.exists(p):
                for r in csv.DictReader(open(p, encoding='utf-8', errors='replace')):
                    if r.get('token') and r.get('name'):
                        _all[r.get('segment'), r['token']] = r['name'], r.get('meaning') or ''
        pc = lots.pc_names()
        _pairs = {}
        if os.path.exists(lots.PAIRS):
            for r in csv.DictReader(open(lots.PAIRS, encoding='utf-8')):
                m = re.search(r'[0-9A-Fa-f]{8}', r['pc'])
                n = pc.get('func_' + m.group(0).upper()) if m else None
                _pairs[r['segment'], int(r['address'], 16)] = r['pc'], r['file'], n
    return _all, _pairs


def short(name, meaning, n=90):
    s = meaning.replace('*/', '').strip()
    if len(s) > n:
        s = s[:n].rsplit(' ', 1)[0].rstrip(',;:') + ' ...'
    return name + (': ' + s if s else '')


def of(seg, token):
    """-> 'Name: meaning' for a token used in program seg, or None"""
    a, p = load()
    for s in (seg, 'main') + (('battle',) if rom.where(seg, rom.BY['battle'].va) == 'battle' else ()):     # the others stand where battle does
        if (s, token) in a:
            return short(*a[s, token])
    m = re.match(r'func_(8[0-9A-F]{7})$', token)
    if m:
        va = int(m.group(1), 16)
        x = p.get((rom.where(seg, va), va))
        if x and x[2]:
            return short(*x[2]) + ' (PC)'
    return None


def pair(seg, va):
    """-> 'func_00401000 in src/a.cpp, named X: meaning' or None"""
    x = load()[1].get((seg, va))
    return '%s in src/%s%s' % (x[0], x[1], ', named ' + short(*x[2], n=200) if x[2] else '') if x else None


def beside(seg, line):
    """an extern line with the name of its token behind it"""
    m = re.search(r'\b(?:func|D)_8[0-9A-F]{7}\b', line)
    n = of(seg, m.group(0)) if m else None
    return line + ' /* %s */' % n if n else line
