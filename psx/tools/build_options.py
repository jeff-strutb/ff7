"""How each part of the game was built: config/build.csv.

old / new     which ASPSX: the older one adds the low half of an indexed global's address first
early / late  which GCC: the later one can fill the delay slot of a return
li            the newest ASPSX: constants from 0 to 32767 with addiu, not ori
G8            globals of 8 bytes or less through $gp
mem, addr     -fforce-mem and -fforce-addr: values and addresses in memory go through a register first
unroll        -funroll-loops

The addresses are the American release's. config/jp/build.csv says what is otherwise in the Japanese one, by the same addresses.

A file says otherwise in a line of its own: /* @build new early */
"""
import csv
import functools
import os
import re

import rom
import sym

OWN = re.compile(r'^/\* @build ([\w ]+?)(?::.*)?\*/', re.M)


@functools.lru_cache(None)
def table():
    own = [os.path.join(rom.CONFIG, 'build.csv')] if rom.RELEASE != 'us' else []
    return [(r['segment'], int(r['from'], 16), int(r['to'], 16), r['options'].split())
            for p in own + [os.path.join(rom.CONFIG_US, 'build.csv')] if os.path.exists(p) for r in csv.DictReader(open(p, encoding='utf-8'))]


def options(seg, va, text=''):
    m = OWN.search(text)
    if m:
        return m.group(1).split()
    va = sym.american(seg, va)                       # the table has the American addresses
    for key in (seg, rom.BY[seg].group):
        for s, a, b, o in table():
            if s == key and a <= va <= b:
                return o
    return ['old', 'early']
