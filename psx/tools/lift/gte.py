"""The geometry processor's instructions as the macros of psx/include/gte.h. The macros are read from
that file, so one added there is used here."""
import os
import re

import rom

REG = {'$12': 't4', '$13': 't5', '$14': 't6'}


def steps(body):
    """a macro's text -> what it does, in order"""
    out, reg = [], {}
    for x in body.split(';'):
        p = x.replace(',', ' ').split()
        if not p or p[0] == 'nop':
            continue
        m, a = p[0], p[1:]
        mem = re.match(r'(\d+)\(%(\d)\)', a[-1]) if a else None
        if m in ('lwc2', 'swc2') and mem:
            out.append((m, int(a[0][1:]), int(mem.group(2)), int(mem.group(1))))
        elif m == 'cop2':
            out.append(('cop2', int(a[0], 16)))
        elif m in ('mtc2', 'ctc2') and a[0][0] == '%':
            out.append((m, int(a[1][1:]), int(a[0][1:]), None))
        elif m == 'lw' and mem:
            reg[a[0]] = ('lw', int(mem.group(2)), int(mem.group(1)))
        elif m == 'ctc2':
            out.append(('ctc2', int(a[1][1:]), reg[a[0]][1], reg[a[0]][2]))
        elif m in ('mfc2', 'cfc2'):
            reg[a[0]] = (m, int(a[1][1:]), 0)
            out.append((m, int(a[1][1:])))
        elif m == 'sra':
            reg[a[0]] = reg[a[1]][:2] + (int(a[2]),)
        elif m == 'sw' and mem:
            out.append(('sw', reg[a[0]][0], reg[a[0]][1], reg[a[0]][2], int(mem.group(2)), int(mem.group(1))))
        else:
            return None
    return out


def table():
    out = []
    for l in open(os.path.join(rom.PSX, 'include', 'gte.h'), encoding='utf-8'):
        m = re.match(r'#define (gte_\w+)\(([^)]*)\) __asm__ volatile\("([^"]*)"', l)
        if m:
            s = steps(m.group(3))
            if s:
                out.append((m.group(1), len([x for x in m.group(2).split(',') if x.strip()]), s))
    out.sort(key=lambda t: -len(t[2]))
    return out


TABLE = None


def match(items, k):
    """the longest macro that says what the statements from k on do -> (name, [(address value, offset) or value], how many) or None"""
    global TABLE
    if TABLE is None:
        TABLE = table()
    for name, n, steps_ in TABLE:
        arg, ok = {}, True
        if k + len(steps_) > len(items):
            continue

        def give(q, key, val):
            if q in arg and arg[q][0] != key:
                return False
            arg[q] = (key, val)
            return True
        for s, i in zip(steps_, items[k:]):
            if s[0] == 'sw':
                if i.o != 'store' or i.x != 'sw':
                    ok = False
                    break
                v, sh = i.a[1], 0
                if s[3]:
                    if v.o != 'sra' or v.a[1].o != 'const':
                        ok = False
                        break
                    v, sh = v.a[0], v.a[1].imm
                ok = v.o == 'out' and v.x.o == 'gte' and v.x.x == (s[1], s[2]) and sh == s[3] and v.x is items[k + steps_.index(s) - 1] and v.inl is True and give(s[4], *place(i.a[0], i.imm - s[5]))
            elif i.o != 'gte' or i.x[0] != s[0] or i.x[1] != s[1]:
                ok = False
            elif s[0] in ('lwc2', 'swc2'):
                ok = give(s[2], *place(i.a[0], i.imm - s[3]))
            elif s[0] == 'ctc2' and s[3] is not None:
                v = i.a[0]
                ok = v.o == 'load' and v.x == 'lw' and v.inl is True and give(s[2], *place(v.a[0], v.imm - s[3]))
            elif s[0] in ('mtc2', 'ctc2'):
                ok = give(s[2], ('v', i.a[0].n), i.a[0])
            elif s[0] in ('mfc2', 'cfc2'):
                ok = len(steps_) > 1
            if not ok:
                break
        if ok:
            return name, [arg[q][1] for q in range(n)], len(steps_)
    return None


def place(v, off):
    """a key that is equal for equal addresses, and the address"""
    n = off
    while v.o == 'add' and v.a[1].o == 'const' and v.inl is True:
        n += v.a[1].imm if v.a[1].imm < 1 << 31 else v.a[1].imm - (1 << 32)
        v = v.a[0]
    if v.o in ('sp', 'const'):
        return (v.o, v.imm + n), (v, n)
    return (v.n, n), (v, n)
