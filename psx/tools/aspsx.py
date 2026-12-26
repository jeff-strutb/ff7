#!/usr/bin/env python3
"""What Sony's assembler (ASPSX) makes of the compiler's output, as plain
instructions that any MIPS assembler encodes one for one.

The compiler writes macros and leaves delays to the assembler. ASPSX

  - puts a nop behind every branch and jump that stands outside a noreorder block;
  - puts a nop between a load and an instruction that reads what it loads;
  - puts nops between mflo/mfhi and a mult/div that follows too closely;
  - puts a nop between a load and a macro that reads its result; the older one also when lui comes first;
  - puts a nop behind a division whose result the next instruction reads;
  - spells out li, la, div, rem and the loads and stores that name a global.

translate(text) gives the new text. Everything in it stands in noreorder.
"""
import re

LOADS = {'lb', 'lbu', 'lh', 'lhu', 'lw', 'lwl', 'lwr', 'lwc2'}
STORES = {'sb', 'sh', 'sw', 'swl', 'swr', 'swc2'}
BRANCH = {'j', 'jal', 'jr', 'jalr', 'b', 'bal', 'beq', 'bne', 'beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez', 'bltzal', 'bgezal'}
REG = re.compile(r'\$(\d+|sp|fp|gp|at|ra)\b')
ALIAS = {'sp': '29', 'fp': '30', 'gp': '28', 'at': '1', 'ra': '31'}
MEM = re.compile(r'^(.*?)(?:\((\$\w+)\))?$')
NUM = re.compile(r'^-?(0x[0-9a-fA-F]+|\d+)$')


def regs(s):
    return {ALIAS.get(r, r) for r in REG.findall(s)}


def split(line):
    line = line.split('#')[0].strip()
    p = line.split(None, 1)
    return p[0], [x.strip() for x in p[1].split(',')] if len(p) > 1 else []


def reads(m, a):
    """the registers an instruction reads (after expansion)"""
    if m in STORES or m in ('beq', 'bne', 'mult', 'multu', 'div', 'divu', 'mtc2', 'ctc2', 'jr', 'blez', 'bgtz', 'bltz', 'bgez', 'beqz', 'bnez', 'mtlo', 'mthi'):
        return regs(','.join(a))
    if m in ('lwl', 'lwr'):
        return regs(','.join(a))
    if m == 'jalr':
        return regs(a[-1])
    return regs(','.join(a[1:]))


def hi_lo(sym):
    return '%%hi(%s)' % sym, '%%lo(%s)' % sym


def li(r, v, short=False):
    v &= 0xffffffff
    if short and v < 0x8000:
        return ['addiu %s,$0,%d' % (r, v)]
    if v < 0x10000:
        return ['ori %s,$0,%d' % (r, v)]
    if v >= 0xffff8000:
        return ['addiu %s,$0,%d' % (r, v - (1 << 32))]
    if not v & 0xffff:
        return ['lui %s,%d' % (r, v >> 16)]
    return ['lui %s,%d' % (r, v >> 16), 'ori %s,%s,%d' % (r, r, v & 0xffff)]


def divide(m, a):
    if len(a) == 2:
        return ['%s $0,%s,%s' % (m, a[0], a[1])]
    d, s, t = a
    if NUM.match(t):
        raise ValueError('division by a constant: %s %s' % (m, a))
    op, un, get = 'div' if 'u' not in m else 'divu', m.endswith('u'), 'mfhi' if m.startswith('rem') else 'mflo'
    out = ['%s $0,%s,%s' % (op, s, t), 'bnez %s,.+12' % t, 'nop', 'break 7']
    if not un:
        out += ['addiu $1,$0,-1', 'bne %s,$1,.+20' % t, 'lui $1,0x8000', 'bne %s,$1,.+12' % s, 'nop', 'break 6']
    return out + ['%s %s' % (get, d)]


def control(m, a):
    """a move to or from a GTE control register, which llvm-mc does not know for this processor"""
    r, c = (int(ALIAS.get(x, x).lstrip('$')) for x in a)
    return '.word 0x%08X' % ((0x48C00000 if m == 'ctc2' else 0x48400000) | r << 16 | c << 11)


def expand(m, a, small, old=False, short=False):
    """one line of the compiler -> a list of instructions"""
    if m == 'li':
        return li(a[0], int(a[1], 0), short)
    if m == 'move':
        return ['addu %s,%s,$0' % (a[0], a[1])]
    if m == 'la':
        s, r = MEM.match(a[1]).groups()          # an address is never made from $gp
        if NUM.match(s) and not r:               # a fixed address is a number like any other
            return li(a[0], int(s, 0), short)
        h, l = hi_lo(s)
        if not r:
            return ['lui %s,%s' % (a[0], h), 'addiu %s,%s,%s' % (a[0], a[0], l)]
        if r != a[0]:
            return ['lui %s,%s' % (a[0], h), 'addiu %s,%s,%s' % (a[0], a[0], l), 'addu %s,%s,%s' % (a[0], a[0], r)]
        return ['lui $1,%s' % h, 'addiu $1,$1,%s' % l, 'addu %s,%s,$1' % (a[0], a[0])]
    if m in LOADS or m in STORES:
        s, r = MEM.match(a[1]).groups()
        s = s or '0'
        if NUM.match(s):
            v = int(s, 0)
            if -0x8000 <= v < 0x8000:
                return ['%s %s,%d(%s)' % (m, a[0], v, r or '$0')]
            h, l = ((v + 0x8000) >> 16) & 0xffff, ((v & 0xffff) ^ 0x8000) - 0x8000
        elif re.split('[+-]', s)[0] in small and not r:
            return ['%s %s,%%gp_rel(%s)($28)' % (m, a[0], s)]
        else:
            h, l = hi_lo(s)
        t = a[0] if m in LOADS and not r and m not in ('lwc2', 'lwl', 'lwr') else '$1'
        if r and NUM.match(s):                   # an offset too large for the instruction
            return ['lui $1,%s' % h, 'addu $1,%s,$1' % r, '%s %s,%s($1)' % (m, a[0], l)]
        if r and old:                            # the older one adds the low half first
            return ['lui $1,%s' % h, 'addiu $1,$1,%s' % l, 'addu $1,$1,%s' % r, '%s %s,0($1)' % (m, a[0])]
        return ['lui %s,%s' % (t, h)] + (['addu $1,$1,%s' % r] if r else []) + ['%s %s,%s(%s)' % (m, a[0], l, t)]
    if m in ('div', 'divu', 'rem', 'remu'):
        return divide(m, a)
    if m in ('ulw', 'usw', 'ulh', 'ulhu', 'ush'):
        s, r = MEM.match(a[1]).groups()
        if s and not NUM.match(s):               # a name: each half forms its own address
            if m not in ('ulw', 'usw'):
                raise ValueError('%s of a name: %s' % (m, a))
            x, end = ('lwl', 'lwr') if m == 'ulw' else ('swl', 'swr'), '(%s)' % r if r else ''
            return expand(x[0], [a[0], s + '+3' + end], small, old, short) + expand(x[1], [a[0], s + end], small, old, short)
        v = int(s or '0', 0)
        if m == 'ulw':
            return ['lwl %s,%d(%s)' % (a[0], v + 3, r), 'lwr %s,%d(%s)' % (a[0], v, r)]
        if m == 'usw':
            return ['swl %s,%d(%s)' % (a[0], v + 3, r), 'swr %s,%d(%s)' % (a[0], v, r)]
        if m == 'ush':
            return ['sb %s,%d(%s)' % (a[0], v, r), 'srl $1,%s,8' % a[0], 'sb $1,%d(%s)' % (v + 1, r)]
        return ['%s $1,%d(%s)' % ('lb' if m == 'ulh' else 'lbu', v + 1, r), 'lbu %s,%d(%s)' % (a[0], v, r), 'sll $1,$1,8', 'or %s,%s,$1' % (a[0], a[0])]
    if m in ('addu', 'add', 'subu', 'sub', 'and', 'or', 'xor', 'slt', 'sltu', 'addiu') and NUM.match(a[-1]):
        v = int(a[-1], 0)
        if len(a) == 2:
            a = [a[0], a[0], a[1]]
        if m in ('subu', 'sub'):
            m, v = {'subu': 'addu', 'sub': 'add'}[m], -v
        if m in ('and', 'or', 'xor'):
            if 0 <= v < 0x10000:
                return ['%si %s,%s,%d' % (m, a[0], a[1], v)]
        elif -0x8000 <= v < 0x8000:
            return ['%s %s,%s,%d' % ({'addu': 'addiu', 'add': 'addi', 'slt': 'slti', 'sltu': 'sltiu', 'addiu': 'addiu'}[m], a[0], a[1], v)]
        return li('$1', v) + ['%s %s,%s,$1' % (m, a[0], a[1])]
    if m == 'j' and a[0].startswith('$'):
        return ['jr ' + a[0]]
    if m == 'jal' and a[-1].startswith('$'):
        return ['jalr ' + a[-1]]
    if m in ('beq', 'bne') and NUM.match(a[1]):
        if int(a[1], 0) == 0:
            return ['%s %s,$0,%s' % (m, a[0], a[2])]
        return li('$1', int(a[1], 0)) + ['%s %s,$1,%s' % (m, a[0], a[2])]
    if m == 'cop2':                              # a GTE command, by its number
        return ['.word 0x%08X' % (0x4A000000 | int(a[0], 0))]
    if m in ('negu', 'neg'):
        return ['subu %s,$0,%s' % (a[0], a[-1])]
    if m == 'not':
        return ['nor %s,$0,%s' % (a[0], a[-1])]
    if m in ('sll', 'srl', 'sra') and a[-1].startswith('$'):
        m += 'v'
    if len(a) == 2 and m in ('sll', 'srl', 'sra', 'addu', 'subu', 'and', 'or', 'xor'):
        a = [a[0]] + a
    return ['%s %s' % (m, ','.join(a))]


LOCAL = re.compile(r'\$L(?=C?\d)')
EPILOGUE = re.compile(r'\t\.set\tnoreorder\n(\tlw\t\$31,.*\n)(\t.*\n)\tj\t\$31\n(\taddu\t\$sp,.*\n)\t\.set\treorder\n')


def translate(text, gp=(), old=False, early=False, short=False):
    """gp: a container of the names that lie in the small data; old: the older ASPSX;
    early: the older compiler, which never fills the delay slot of a return; short: li with addiu"""
    text = '\n'.join(l if '.asci' in l else LOCAL.sub('.L', l) for l in text.split('\n'))   # 2.6.3 writes $L5 for .L5
    if early:
        text = EPILOGUE.sub(lambda m: m.group(2) + m.group(1) + m.group(3) + '\tj\t$31\n', text)
    sized = {n for n, z in re.findall(r'\.extern\s+(\w+),\s*(\d+)', text) if 0 < int(z) <= 8}
    gp = {n for n in sized if n in gp}           # an array without a size is not small data
    out, reorder = ['\t.set noreorder', '\t.set noat', '\t.set nomacro'], True
    load = None                 # the register a load in the last slot is bringing
    since = 9                   # instructions since the last mflo or mfhi
    before = ''

    def emit(ins, free):
        nonlocal load, since, before
        m, a = split(ins)
        if load and m != 'nop' and load in reads(m, a):
            out.append('\tnop')
            since += 1
        if free and not old and m in ('mult', 'multu', 'div', 'divu'):
            while since < 2:
                out.append('\tnop')
                since += 1
        out.append('\t' + control(m, a) if m in ('ctc2', 'cfc2') else '\t' + ins)
        slot = not free and before in BRANCH                 # a load in a delay slot: the next line is not what runs next
        before = m
        load = next(iter(regs(a[0]))) if not slot and (m in LOADS or m in ('mfc2', 'cfc2')) and m not in ('lwc2', 'lwl') else None
        since = 0 if m in ('mflo', 'mfhi') else since + 1

    app = False                 # between #APP and #NO_APP: the source's own instructions
    lines = []
    for line in text.split('\n'):                    # the source's own instructions may share a line
        app = line.lstrip().startswith('#APP') or app and not line.lstrip().startswith('#NO_APP')
        lines += line.split(';') if app else [line]
    app = False
    for line in lines:
        if line.lstrip().startswith(('#APP', '#NO_APP')):
            app = line.lstrip().startswith('#APP')
            continue
        if line.lstrip().startswith(('.ascii', '.asciz', '.byte')):
            out.append(line)
            continue
        s = line.split('#')[0].strip()
        if not s:
            continue
        if re.match(r'^[\w.$]+:', s):
            out.append(s)
            continue
        if s.startswith('.set'):
            w = s.split()[1]
            reorder = {'reorder': True, 'noreorder': False}.get(w, reorder)
            continue
        if s.startswith(('.frame', '.mask', '.fmask', '.file', '.loc', '.extern', '.version', '.ident', '.option', '.type', '.size', '.ent', '.end')):
            if s.startswith('.ent'):
                out.append('\t.globl %s\n\t.type %s,@function' % (s.split()[1], s.split()[1]))
            continue
        if s.startswith('.'):
            s = {'.rdata': '.section .rodata'}.get(s, s.replace('.half', '.hword'))
            out.append('\t' + s)
            continue
        m, a = split(line)
        if old and load and (m in LOADS or m in STORES) and (load in reads(m, a) or m in LOADS and load in regs(a[0])):
            emit('nop', reorder)                 # the older one waits in front of the whole macro, and between
                                                 # two loads into one register
        for x in expand(m, a, gp, old, short):
            emit(x, reorder)
        if len(a) == 3 and m in ('div', 'divu', 'rem', 'remu'):
            load = next(iter(regs(a[0])))        # ASPSX waits after a quotient as after a load
        if reorder and not app and m in BRANCH:
            emit('nop', True)
    return '\n'.join(out) + '\n'
