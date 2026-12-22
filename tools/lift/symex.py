"""From the machine code of one /Od function to blocks of source-level statements.

VC5 /Od evaluates one statement at a time and keeps nothing in a register between
statements, so a store, an unused call or a jump ends a statement and everything before it
is that statement's expression tree. Expressions are tuples:

  ('c', n)                    integer constant (signed 32 bit)
  ('fc', text, size)          float or double constant from .rdata
  ('g', va) ('fp', off)       address of a global / of a place in the frame (off from ebp)
  ('ld', size, sg, addr)      load; sg is 's', 'u', 'f' or None (a plain narrow or 32-bit move)
  ('b', op, a, b) ('u', op, a)
  ('ext', size, sg, e)        narrowing cast that is widened again
  ('call', k)                 k indexes Func.calls
  ('rel', op, a, b, uns)      comparison; op as in C
  ('bool', c) ('cond', c, a, b) ('and', a, b) ('or', a, b) ('not', a)
  ('post', addr, size, sg, d) x++ / x-- by d; ('set', addr, size, sg, value) assignment as a value
  ('i2f', e, uns) ('f2i', e) ('strlen', p) ('strcmp', a, b)
"""
import struct
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_REG, X86_OP_IMM, X86_OP_MEM

MD = Cs(CS_ARCH_X86, CS_MODE_32)
MD.detail = True

REG = {}
for full, names in {'eax': ('ax', 'al', 'ah'), 'ebx': ('bx', 'bl', 'bh'), 'ecx': ('cx', 'cl', 'ch'), 'edx': ('dx', 'dl', 'dh')}.items():
    REG[full] = (full, 32, 0)
    REG[names[0]] = (full, 16, 0)
    REG[names[1]] = (full, 8, 0)
    REG[names[2]] = (full, 8, 8)
for full, half in (('esi', 'si'), ('edi', 'di'), ('ebp', 'bp'), ('esp', 'sp')):
    REG[full] = (full, 32, 0)
    REG[half] = (full, 16, 0)

INV = {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}
SWAP = {'==': '==', '!=': '!=', '<': '>', '>': '<', '<=': '>=', '>=': '<='}
JCC = {'je': ('==', 0), 'jne': ('!=', 0), 'jl': ('<', 0), 'jge': ('>=', 0), 'jg': ('>', 0), 'jle': ('<=', 0),
       'jb': ('<', 1), 'jae': ('>=', 1), 'ja': ('>', 1), 'jbe': ('<=', 1), 'js': ('<', 0), 'jns': ('>=', 0)}
SETCC = {'set' + k[1:]: v for k, v in JCC.items()}


class Unsupported(Exception):
    pass


class NotATemp(Unsupported):
    """A frame slot taken for a compiler temporary that the source must have named."""
    def __init__(self, slot, why):
        super().__init__(why)
        self.slot = slot


class NeedsGoto(Unsupported):
    """Jumps, as (end of the block, target), that no structured statement gives."""
    def __init__(self, jumps, why):
        super().__init__(why)
        self.jumps = jumps


class Op:
    __slots__ = ('kind', 'reg', 'imm', 'base', 'index', 'scale', 'disp', 'size')


class Ins:
    __slots__ = ('va', 'size', 'mn', 'ops', 'text', 'raw')


def decode(code, va):
    out = []
    for i in MD.disasm(code, va):
        x = Ins()
        x.va, x.size, x.mn, x.text, x.raw = i.address, i.size, i.mnemonic, i.mnemonic + ' ' + i.op_str, bytes(i.bytes)
        x.ops = []
        for o in i.operands:
            p = Op()
            p.size = o.size
            if o.type == X86_OP_REG:
                p.kind, p.reg = 'r', i.reg_name(o.reg)
            elif o.type == X86_OP_IMM:
                p.kind, p.imm = 'i', o.imm
            elif o.type == X86_OP_MEM:
                p.kind = 'm'
                p.base = i.reg_name(o.mem.base) if o.mem.base else None
                p.index = i.reg_name(o.mem.index) if o.mem.index else None
                p.scale, p.disp = o.mem.scale, o.mem.disp & 0xFFFFFFFF
                if o.mem.segment:
                    p.kind = 'seg'
            x.ops.append(p)
        out.append(x)
    return out


def s32(n):
    n &= 0xFFFFFFFF
    return n - (1 << 32) if n >> 31 else n


def const(n):
    return ('c', s32(n))


def ftext(raw):
    """Shortest C literal that gives exactly these bits."""
    size = len(raw)
    v = struct.unpack('<f' if size == 4 else '<d', raw)[0]
    if v != v or v in (float('inf'), float('-inf')):
        raise Unsupported('float constant is not a number')
    for p in range(1, 18):
        t = '%.*g' % (p, v)
        if 'e' in t and 1e-5 < abs(v) < 1e9:
            t = ('%.*f' % (max(0, p - 1 - int(t.split('e')[1])), float(t)))
        w = struct.pack('<f' if size == 4 else '<d', float(t))
        if w == raw:
            break
    if '.' not in t and 'e' not in t:
        t += '.0'
    return t + ('f' if size == 4 else '')


def walk(e):
    """Every tuple node of an expression."""
    if isinstance(e, tuple):
        yield e
        for x in e:
            if isinstance(x, tuple):
                yield from walk(x)


def subst(e, old, new, times=1):
    """Replace up to `times` occurrences of a node; returns (expression, replaced)."""
    if e == old:
        return new, 1
    if not isinstance(e, tuple):
        return e, 0
    out, n = [], 0
    for x in e:
        if isinstance(x, tuple) and n < times:
            x, k = subst(x, old, new, times - n)
            n += k
        out.append(x)
    return (tuple(out), n) if n else (e, 0)


class Call:
    __slots__ = ('va', 'target', 'args', 'widths', 'conv', 'used', 'ext', 'floats', 'this', 'com', 'masked')

    def __init__(self, va, target, args, conv):
        self.va, self.target, self.args, self.conv = va, target, args, conv
        self.used, self.ext, self.floats, self.this, self.com = False, None, False, None, None


class Block:
    __slots__ = ('va', 'end', 'ins', 'stmts', 'term', 'state', 'preds', 'live')

    def __init__(self, va):
        self.va, self.stmts, self.term, self.state, self.preds, self.ins = va, [], ('fall',), None, [], []


class State:
    __slots__ = ('r', 'fp', 'args', 'flags', 'embed')

    def __init__(self, o=None):
        self.r = dict(o.r) if o else {}
        self.fp = list(o.fp) if o else []
        self.args = list(o.args) if o else []
        self.flags = o.flags if o else None
        self.embed = dict(o.embed) if o else {}


class Func:
    """Blocks, calls and frame facts of one function."""

    def __init__(self, img, va, size, env, named=()):
        self.keep = set(named)   # slots known to be named locals
        self.new = va not in env.get('exact', ())     # shapes learnt from the differences, for what still differs
        self.birth, self.clock = {}, 0                # register -> when the value in it was begun
        self.leaf, self.led = {}, {}                  # register -> how the sum in it was put together
        self.moves = {}                               # halves of a double moved through registers
        self.wide = set()
        self.this = None
        self.img, self.va, self.size, self.env = img, va, size, env
        self.code = img.read(va, size)
        self.ins = decode(self.code, va)
        if not self.ins or sum(i.size for i in self.ins) != size:
            raise Unsupported('does not decode to its end')
        self.calls = []
        self.frame = 0
        self.saves = []
        self.rounds = set()
        self.temps = {}          # frame offset -> order of first use, for compiler temporaries
        self.tables = {}
        self.selx = {}
        self.intrinsics = False
        self.problems = []
        self._frame()
        self._blocks()
        self._temps()
        self._run()

    # ---- frame -----------------------------------------------------------------------------
    def _frame(self):
        I = self.ins
        if len(I) < 3 or I[0].text != 'push ebp' or I[1].text != 'mov ebp, esp':
            raise Unsupported('no ebp frame')
        k = 2
        if I[k].mn == 'sub' and I[k].text.startswith('sub esp,'):
            self.frame = I[k].ops[1].imm
            k += 1
        elif I[k].text == 'push ecx' and not (k + 1 < len(I) and I[k + 1].text.startswith('fstp dword ptr [esp]')):
            self.frame = 4
            k += 1
        elif I[k].mn == 'mov' and k + 1 < len(I) and I[k].text.startswith('mov eax, 0x') and I[k + 1].mn == 'call' \
                and self.env.get('chkstk') == I[k + 1].ops[0].imm:
            self.frame = I[k].ops[1].imm
            k += 2
        while k < len(I) and I[k].text in ('push ebx', 'push esi', 'push edi') and self._is_save(k):
            self.saves.append(I[k].text[5:])
            k += 1
        if self.va in self.env['this']:
            self.this = s32(I[k].ops[0].disp)
            k += 1
        self.first = k

    def _is_save(self, k):
        """A pushed callee-saved register that nothing has set is a save, not an argument."""
        r = self.ins[k].text[5:]
        return any(i.text == 'pop ' + r for i in self.ins[k:])

    def _epilogue(self):
        """Address of the one epilogue (/Od has exactly one)."""
        I = self.ins
        k = len(I) - 1
        while k >= 0 and I[k].mn not in ('ret', 'retn'):
            k -= 1
        if k < 0:
            raise Unsupported('no return')
        self.retn = I[k].ops[0].imm if I[k].ops else 0
        j = k - 1
        if I[j].text != 'pop ebp':
            raise Unsupported('epilogue')
        if j and I[j - 1].text == 'mov esp, ebp':
            j -= 1
        for r in self.saves:
            if I[j - 1].text != 'pop ' + r:
                raise Unsupported('epilogue saves')
            j -= 1
        if any(i.mn.startswith('ret') for i in I[:j]):
            raise Unsupported('more than one return')
        self.epi = I[j].va
        self.epi_end = I[k].va + I[k].size
        return j, k

    def _blocks(self):
        I = self.ins
        j, k = self._epilogue()
        body = I[self.first:j] + I[k + 1:]
        if not body:
            self.blocks, self.at, self.next = [], {}, {}
            return
        index = {i.va: n for n, i in enumerate(body)}
        leaders = {body[0].va} if body else set()
        for n, i in enumerate(body):
            if i.mn == 'jmp' or (i.mn[0] == 'j' and i.mn != 'jmp'):
                if i.ops and i.ops[0].kind == 'i':
                    leaders.add(i.ops[0].imm)
                elif i.ops and i.ops[0].kind == 'm':
                    t = self._table(body, n)
                    leaders.update(t['targets'])
                    leaders.add(t['default'])
                if n + 1 < len(body):
                    leaders.add(body[n + 1].va)
        self.blocks, cur = [], None
        for i in body:
            if i.va in leaders or cur is None:
                cur = Block(i.va)
                self.blocks.append(cur)
            cur.ins.append(i)
        self.at = {b.va: b for b in self.blocks}
        for t in leaders:
            if t != self.epi and t not in self.at:
                raise Unsupported('jump to %#x outside the body' % t)
        order = self.blocks
        for n, b in enumerate(order):
            last = b.ins[-1]
            b.end = last.va + last.size
            b.live = True
        self.next = {}
        for n, b in enumerate(order):
            nx = b.end if b.end in self.at or b.end == self.epi else None
            self.next[b.va] = nx
        for b in order:
            for s in self.succ(b):
                if s in self.at:
                    self.at[s].preds.append(b)

    def succ(self, b):
        last = b.ins[-1]
        nx = self.next[b.va]
        if last.mn == 'jmp':
            if last.ops[0].kind == 'i':
                return [last.ops[0].imm]
            t = self.tables[last.va]
            return sorted(set(t['targets']))
        if last.mn[0] == 'j':
            return [nx, last.ops[0].imm]
        return [nx]

    def _table(self, body, n):
        """The jump table behind `jmp [reg*4 + T]`, with its bound, bias and optional byte map."""
        i = body[n]
        o = i.ops[0]
        if o.scale != 4 or o.base or o.disp < 0x401000:
            raise Unsupported('indirect jump')
        p = [body[n - d] if n >= d else None for d in range(1, 12)]
        bytemap = None
        q = 0
        if p[0] and p[0].mn == 'mov' and p[0].ops[0].size == 1 and p[0].ops[1].kind == 'm':
            bytemap = p[0].ops[1].disp
        while q < 10 and p[q] and p[q].mn != 'ja':
            q += 1
        if q >= 10 or not p[q] or p[q].mn != 'ja' or p[q + 1].mn != 'cmp' or p[q + 1].ops[0].kind != 'm':
            raise Unsupported('jump table without its bound')
        count = p[q + 1].ops[1].imm + 1
        slot = s32(p[q + 1].ops[0].disp)
        bias = 0
        a, b, c = p[q + 2], p[q + 3], p[q + 4]
        if a and b and c and a.mn == 'mov' and b.mn in ('sub', 'add') and c.mn == 'mov' and a.ops[0].kind == 'm' \
                and s32(a.ops[0].disp) == slot and c.ops[1].kind == 'm' and s32(c.ops[1].disp) == slot:
            bias = b.ops[1].imm if b.mn == 'sub' else -b.ops[1].imm
        idx = list(self.img.read(bytemap, count)) if bytemap else range(count)
        targets = [self.img.u32(o.disp + 4 * k) for k in idx]
        t = dict(slot=slot, bias=s32(bias), targets=targets, default=p[q].ops[0].imm, bytemap=bytemap, table=o.disp)
        self.tables[i.va] = t
        return t

    # ---- compiler temporaries ----------------------------------------------------------------
    def _temps(self):
        """Frame slots the compiler made: switch selectors, conditional values, integer to float
        moves, the value before a deferred x++ in an argument, and spilled float results."""
        uses = {}
        flat = [i for b in self.blocks for i in b.ins]
        end = Ins()
        end.va, end.size, end.mn, end.ops, end.text, end.raw = 0, 0, 'end', [], 'end', b''
        flat += [end] * 4
        for n, i in enumerate(flat):
            for k, o in enumerate(i.ops):
                if o.kind == 'm' and o.base == 'ebp' and not o.index:
                    d = s32(o.disp)
                    if d < 0:
                        w = k == 0 and (i.mn == 'mov' or i.mn in ('fstp', 'fst', 'fistp'))
                        uses.setdefault(d, []).append((n, 'w' if w else ('a' if i.mn == 'lea' else 'r'), i, o.size))
        uses.pop(self.this, None)
        if self.new:
            self.wide = {d for d, u in uses.items() if any(x[3] == 8 and x[2].mn[0] == 'f' and x[2].mn != 'fild' for x in u)}
            for n in range(len(flat) - 3):
                q = self.double_move(flat, n)
                if q:
                    self.moves[flat[n].va] = q
                    for half in q:
                        if half[0] == 'fp' and half[1] + 4 in uses:
                            uses[half[1] + 4] = [x for x in uses[half[1] + 4] if not n <= x[0] < n + 4]
                            if not uses[half[1] + 4]:
                                del uses[half[1] + 4]
        self.uses = uses
        sel, cond, conv, post, spill = set(), {}, set(), set(), set()
        for t in self.tables.values():
            sel.add(t['slot'])
        starts = {b.va: b for b in self.blocks}
        void, objs, sure = set(), set(), set()
        for d, u in uses.items():
            if d in sel or d in self.keep or any(x[1] == 'a' for x in u):
                continue
            W = [x for x in u if x[1] == 'w']
            R = [x for x in u if x[1] == 'r']
            if len(W) == 1 and R and all(x[2].mn == 'cmp' and x[2].ops[0].kind == 'm' and x[2].ops[1].kind == 'i' for x in R):
                n0 = W[0][0]
                chain = R[0][0] == n0 + 1 and all(flat[x[0] + 1].mn in ('je', 'jg', 'ja', 'jbe', 'jl', 'jle', 'jb') for x in R)
                tail = flat[R[-1][0] + 1:R[-1][0] + 3]
                if chain and len(tail) == 2 and tail[0].mn in ('je', 'jbe', 'jle') and tail[1].mn == 'jmp':
                    sel.add(d)
                    if len(R) > 1:
                        sure.add(d)
                    continue
            if len(W) == 1 and not R:
                n = W[0][0]
                q = [x for x in uses.get(d - 4, []) if x[2].mn == 'fild' and x[3] == 8]
                if q and q[0][0] == n + 1 and W[0][2].ops[1].kind == 'i' and W[0][2].ops[1].imm == 0:
                    conv.add(d)
                    sure.add(d)
                    continue
                if W[0][2].mn == 'fst' and flat[n + 1].mn == 'fstp':
                    self.rounds.add(d)             # sin and the like, rounded to float
                    spill.add(d)
                    continue
                if W[0][2].mn[0] == 'f' and self.new:
                    continue                       # a = b = value
                void.add(d)
            if len(W) == 1 and len(R) == 2 and self.com_object(flat, W[0][0], R):
                objs.add(d)
                continue
            if len(W) == 1 and len(R) == 1 and R[0][2].mn == 'fild' and R[0][3] == 8 and R[0][0] == W[0][0] + 2:
                conv.add(d)
                sure.add(d)
                continue
            if len(W) == 1 and len(R) == 1:
                n, r = W[0][0], R[0][0]
                if (R[0][2].mn == 'fild' or self.new and R[0][2].mn[:2] == 'fi' and R[0][3] == 4) and r == n + 1:
                    conv.add(d)
                    continue
                if W[0][2].mn == 'mov' and r == n + 1 and R[0][2].mn == 'mov' and flat[r + 1].mn == 'push' \
                        and self._inc_before_call(flat, r + 2):
                    post.add(d)
                    continue
                if W[0][2].mn == 'fstp' and n and flat[n - 1].mn == 'call' and R[0][2].mn[0] == 'f':
                    spill.add(d)
                    continue
            if len(W) == 2 and len(R) == 1:
                a, b, r = W[0][0], W[1][0], R[0][0]
                J = flat[b + 1].va
                if self.new and self.settled(flat, a):
                    continue                       # if (0) x = ...; else x = ...;
                if flat[a + 1].mn == 'jmp' and flat[a + 1].ops[0].kind == 'i' and b < r <= b + 8 and flat[a + 1].ops[0].imm == J \
                        and flat[a + 2].va in starts and J in starts and r < len(flat) - 4 and flat[r].va < starts[J].end \
                        and not any(x.mn == 'call' or x.ops and x.ops[0].kind == 'm' and x.mn[:3] not in ('cmp', 'pus', 'fld') for x in flat[b + 1:r]):
                    cond[d] = (flat[a].va, flat[b].va, J)
                    continue
        # a temporary is never above a named local, and temporaries come in order of first use;
        # a slot stored once and never read is the selector of an empty switch only below another one
        cand = sel | set(cond) | conv | post | spill | objs
        hard = {t['slot'] for t in self.tables.values()} | sel
        void = {d for d in void if any(d < c for c in cand)}
        cand |= void
        first = {d: uses[d][0][0] for d in uses}
        while True:
            low = min([d for d in uses if d not in cand] + [0])
            temps = sorted((d for d in cand if d < low), reverse=True)
            wrong = None
            for a, c in zip(temps, temps[1:]):
                if first.get(a, 0) > first.get(c, 0) and not (a in conv and c in conv):
                    wrong = a if a not in hard else c if c not in hard else None
                    if wrong is not None:
                        break
            if wrong is None:
                break
            cand.discard(wrong)
        self.void = void & set(temps)
        self.sel = (sel | self.void) & set(temps) | {t['slot'] for t in self.tables.values()}
        self.cond = {d: cond[d] for d in cond if d in temps}
        self.sel |= sure & sel
        self.conv, self.post, self.spill = conv & (set(temps) | sure), post & set(temps), spill & set(temps)
        for k, d in enumerate(temps):
            self.temps[d] = k
        self.low = low                           # the lowest named local
        for d in self.sel | self.conv:            # known for what they are, wherever they lie
            self.temps.setdefault(d, len(self.temps))

    @staticmethod
    def settled(flat, a):
        """Is the store at `a` behind the test of a constant? xor r,r; test r,r; je"""
        if a < 3 or flat[a - 1].mn not in ('je', 'jne') or flat[a - 2].mn != 'test' or flat[a - 2].ops[0].kind != 'r':
            return False
        r, i = flat[a - 2].ops[0].reg, flat[a - 3]
        return bool(i.ops) and i.ops[0].kind == 'r' and i.ops[0].reg == r and (
            i.mn == 'mov' and i.ops[1].kind == 'i' or i.mn == 'xor' and i.ops[1].kind == 'r' and i.ops[1].reg == r)

    def double_move(self, flat, n):
        """mov r,[A]; mov [B],r; mov q,[A+4]; mov [B+4],q  where A or B holds a double."""
        I = flat[n:n + 4]
        if any(i.mn != 'mov' for i in I):
            return None
        a, b, c, d = (i.ops for i in I)
        ok = a[0].kind == c[0].kind == b[1].kind == d[1].kind == 'r' and a[1].kind == c[1].kind == b[0].kind == d[0].kind == 'm'
        if not ok or a[1].size != 4 or b[0].size != 4 or b[1].reg != a[0].reg or d[1].reg != c[0].reg:
            return None
        for x, y in ((a[1], c[1]), (b[0], d[0])):
            if x.index or y.index or x.base not in ('ebp', None) or y.base != x.base or s32(y.disp) != s32(x.disp) + 4:
                return None
        key = lambda o: ('fp', s32(o.disp)) if o.base else ('g', o.disp)
        A, B = key(a[1]), key(b[0])
        if not any(k[0] == 'fp' and k[1] in self.wide for k in (A, B)):
            return None
        return A, B

    @staticmethod
    def com_object(flat, w, R):
        """T = object expression; mov r,[T]; mov v,[r]; mov s,[T]; push s; call [v+n] with arguments
        already pushed or a call in the expression: the object of a virtual call is kept in a temporary."""
        a, c = R[0][0], R[1][0]
        if a != w + 1 or c != a + 2 or flat[a + 1].mn != 'mov' or flat[c + 1].mn != 'push' or flat[c + 2].mn != 'call' \
                or flat[c + 2].ops[0].kind != 'm' or flat[w].mn != 'mov' or flat[w].ops[1].kind != 'r':
            return False
        k = w - 1
        while k >= 0 and k > w - 12 and flat[k].mn in ('mov', 'add', 'movsx', 'xor', 'imul', 'shl', 'lea'):
            if flat[k].ops[0].kind == 'm':
                return False
            k -= 1
        return k >= 0 and flat[k].mn in ('push', 'call')

    @staticmethod
    def _inc_before_call(flat, n):
        for i in flat[n:n + 40]:
            if i.mn == 'call' or i.mn[0] == 'j':
                return False
            if i.mn == 'mov' and i.ops[0].kind == 'm' and i.ops[1].kind == 'r':
                return True
        return False

    # ---- symbolic execution --------------------------------------------------------------------
    def _run(self):
        seen = {}
        for b in self.blocks:
            pred = [p for p in b.preds if p.va < b.va and p.state is not None]
            st = State(pred[0].state) if pred else State()
            self._exec(b, st)
            b.state = st

    def addr(self, st, o):
        parts = None
        if o.base == 'ebp':
            if o.index:
                parts = ('fp', s32(o.disp))
                ix = self._scaled(self.reg(st, o.index), o.scale)
                return ('b', '+', parts, ix)
            return ('fp', s32(o.disp))
        if o.base == 'esp':
            return ('sp', o.disp)
        terms = []
        if o.base:
            terms.append(self.reg(st, o.base))
        if o.index:
            terms.append(self._scaled(self.reg(st, o.index), o.scale))
        isg = self.img.section(o.disp) is not None and o.disp >= 0x401000
        if self.new and len(terms) == 2:
            if o.base == o.index:
                terms = [('b', '*', terms[0], const(1 + o.scale))]
            elif o.scale > 1 and (isg or o.size == 0 or self.in_lea) and self.birth.get(o.index, 0) < self.birth.get(o.base, 0):
                terms.reverse()
        if isg:
            a = ('g', o.disp)
            for t in terms:
                a = ('b', '+', a, t)
            return a
        if not terms:
            return const(o.disp)
        a = terms[0]
        for t in terms[1:]:
            a = ('b', '+', a, t)
        if o.disp:
            a = ('b', '+', a, const(o.disp))
        return a

    @staticmethod
    def _scaled(e, k):
        return e if k == 1 else ('b', '*', e, const(k))

    def reg(self, st, name):
        full, w, sh = REG[name]
        v = st.r.get(full)
        if v is None:
            raise Unsupported('%s read before it is set' % name)
        e, ew = v
        if w == 32:
                return self.use(e)
        if sh:
            raise Unsupported('high byte register')
        return self.use(e)

    def use(self, e):
        for x in walk(e):
            if x[0] == 'call':
                self.calls[x[1]].used = True
        return e

    def setr(self, st, name, e, w=None):
        full, rw, sh = REG[name]
        if sh:
            raise Unsupported('high byte register')
        old = st.r.get(full)
        if rw == 8 and old and old[0] == ('c', 0) and old[1] == 32 and e[0] == 'ld' and e[1] == 1:
            st.r[full] = (('ld', 1, 'u', e[3]), 32)
            return
        if rw == 16 and old and old[0] == ('c', 0) and old[1] == 32 and e[0] == 'ld' and e[1] == 2:
            st.r[full] = (('ld', 2, 'u', e[3]), 32)
            return
        st.r[full] = (e, w or rw)

    def load(self, st, addr, size, sg=None):
        """A load, seeing through temporaries, constants and assignments used as values."""
        key = (addr, size)
        if addr[0] == 'fp' and addr[1] in self.temps and addr[1] in self.sel:
            return ('sel', addr[1])
        if addr[0] == 'fp' and addr[1] in self.temps and ('t', addr[1]) in st.embed:
            return st.embed[('t', addr[1])]
        if key in st.embed:
            return st.embed.pop(key)
        if addr[0] == 'g' and self.img.section(addr[1]) == '.rdata' and sg == 'f':
            return ('fc', ftext(self.img.read(addr[1], size)), size)
        return ('ld', size, sg, addr)

    def val(self, st, o):
        if o.kind == 'i':
            v = o.imm
            if o.size == 4 or o.size == 0:
                if self.img.section(v & 0xFFFFFFFF) and (v & 0xFFFFFFFF) >= 0x401000:
                    return ('g', v & 0xFFFFFFFF)
            return const(v)
        if o.kind == 'r':
            return self.reg(st, o.reg)
        if o.kind == 'm':
            return self.load(st, self.addr(st, o), o.size)
        raise Unsupported('segment register')

    def regs_read_later(self, b, n, full):
        """Is a register read again in this block before it is written?"""
        for i in b.ins[n + 1:]:
            if i.mn == 'call':
                return False
            for k, o in enumerate(i.ops):
                if o.kind == 'm' and full in (REG.get(o.base, ('',))[0], REG.get(o.index, ('',))[0]):
                    return True
                if o.kind == 'r' and REG.get(o.reg, ('',))[0] == full and not (k == 0 and i.mn in ('mov', 'movsx', 'movzx', 'lea')) \
                        and not (i.mn == 'xor' and i.ops[0].kind == 'r' and i.ops[1].kind == 'r' and i.ops[0].reg == i.ops[1].reg):
                    return True
            if i.ops and i.ops[0].kind == 'r' and REG.get(i.ops[0].reg, ('',))[0] == full:
                return False
            if i.mn == 'cdq' and full == 'edx':
                return False
        return False

    def store(self, b, n, st, addr, size, e, sg=None):
        """A store: a statement, a temporary, a deferred x++ or an assignment used as a value."""
        if addr[0] == 'fp' and addr[1] in self.temps:
            d = addr[1]
            if d in self.sel:
                self.selx.setdefault(d, (e, size))
                if d in self.void:
                    b.stmts.append(('drop', self.use(e), size))
                return
            if d in self.cond:
                if self.new and size in (1, 2) and sg is None and not (e[0] == 'ld' and e[1] == size or e[0] == 'ext' and e[1] == size):
                    e = ('ext', size, 's', e)
                b.stmts.append(('tmp', d, e, size, sg))
                st.embed.pop(('t', d), None)
                st.embed[('t', d)] = ('tv', d)
                return
            if d in self.post:
                e = ('dly', d, e)
            if d in self.rounds:
                e = ('f32', e)
            st.embed[('t', d)] = e
            return
        cop = None
        if e[0] == 'b' and e[2][0] == 'ld' and e[2][3] == addr and e[2][1] == size:
            cop = e[1]
        if cop in ('+', '-') and e[3][0] == 'c':
            d = e[3][1] if cop == '+' else -e[3][1]
            old = e[2]
            for full, (v, w) in list(st.r.items()):
                if v is e or v == e or not self.regs_read_later(b, n, full):
                    continue
                for cand in [x for x in walk(v) if x[0] == 'ld' and x[3] == addr and x[1] == size]:
                    v2, k = subst(v, cand, ('post', addr, size, cand[2], d))
                    if k:
                        st.r[full] = (v2, w)
                        return
            for k, (v, w) in enumerate(st.args):
                for x in walk(v):
                    if x[0] == 'dly':
                        for cand in [y for y in walk(x[2]) if y[0] == 'ld' and y[3] == addr and y[1] == size]:
                            x2, m = subst(x, cand, ('post', addr, size, cand[2], d))
                            if m:
                                st.args[k] = (subst(v, x, x2)[0], w)
                                return
            if self.new and b.stmts and b.stmts[-1][0] == '=':     # if (!(a = *p++))
                _, A, sz, s0, v = b.stmts[-1]
                for full, (h, w) in list(st.r.items()):
                    if h[0] == 'ld' and h[1] == sz and h[3] == A and self.regs_read_later(b, n, full):
                        for cand in [x for x in walk(v) if x[0] == 'ld' and x[3] == addr and x[1] == size]:
                            v2, k = subst(v, cand, ('post', addr, size, cand[2], d))
                            if k:
                                b.stmts.pop()
                                st.r[full] = (('set', A, sz, h[2], v2), w)
                                return
        if st.args or st.fp:
            st.embed[(addr, size)] = ('set', addr, size, sg, e)
            return
        b.stmts.append(('=', addr, size, sg, e))

    def _exec(self, b, st):
        I = b.ins
        n = 0
        while n < len(I):
            k = self.macro(b, n, st)
            if k:
                n += k
                continue
            i = I[n]
            h = getattr(self, 'x_' + i.mn.replace(' ', '_'), None)
            if h:
                h(b, n, i, st)
                if i.mn != 'lea' or REG[i.ops[0].reg][0] not in self.led:
                    self.born(i)
            elif i.mn in JCC:
                b.term = ('br', self.cond_of(st, *JCC[i.mn]), i.ops[0].imm)
            elif i.mn in SETCC:
                op, uns = SETCC[i.mn]
                full = REG[i.ops[0].reg][0]
                c = self.cond_of(st, op, uns)
                st.r[full] = (('bool', c), 32)
            else:
                raise Unsupported(i.text)
            n += 1
        if b.term[0] == 'fall':
            b.term = ('jmp', self.next[b.va])
            if b.term[1] is None:
                raise Unsupported('runs off its end')
        if b.term[1] == self.epi and b.term[0] == 'jmp':
            self.ret_value(b, st)

    def ret_value(self, b, st):
        """The value left in eax (or on the float stack) when a block goes to the epilogue."""
        if st.fp:
            b.stmts.append(('ret', self.use(st.fp[-1]), 'f'))
            return
        v = st.r.get('eax')
        if not v or not self.unread(b):
            return
        if v[0][0] == 'call' and not self.calls[v[0][1]].used:
            b.stmts.append(('ret?', v[0], v[1]))
        else:
            b.stmts.append(('ret', self.use(v[0]), v[1]))

    @staticmethod
    def unread(b):
        """Was eax written in this block and not read since? /Od leaves nothing else unread."""
        eax = lambda name: REG.get(name, ('',))[0] == 'eax'
        for i in reversed(b.ins):
            if i.mn == 'jmp':
                continue
            if i.mn in ('call', 'idiv', 'div'):
                return True
            if i.mn in ('cdq', 'fnstsw', 'rep stosd', 'rep stosb'):
                return False
            zero = i.mn == 'xor' and i.ops[0].kind == i.ops[1].kind == 'r' and i.ops[0].reg == i.ops[1].reg
            for k, o in enumerate(i.ops):
                if o.kind == 'r' and eax(o.reg):
                    if k == 0 and i.mn not in ('cmp', 'test', 'push', 'imul') or zero or (i.mn == 'imul' and k == 0 and len(i.ops) > 1):
                        return True
                    return False
                if o.kind == 'm' and (eax(o.base) or eax(o.index)):
                    return bool(i.ops[0].kind == 'r' and eax(i.ops[0].reg) and i.mn not in ('cmp', 'test', 'push'))
        return False

    # ---- moves
    def x_mov(self, b, n, i, st):
        d, s = i.ops
        if 'seg' in (d.kind, s.kind):
            raise Unsupported('segment register')
        if d.kind == 'r':
            if d.reg in ('esp', 'ebp'):
                raise Unsupported(i.text)
            if s.kind == 'm':
                a = self.addr(st, s)
                e = self.load(st, a, s.size)
                if e[0] == 'ld' and s.size < 4 and e[2] is None:
                    pass
                self.setr(st, d.reg, e)
            elif s.kind == 'r':
                old = st.r.get(REG[d.reg][0])
                if self.new and REG[d.reg][1] == 8 and old and old == (('c', 0), 16):
                    st.r[REG[d.reg][0]] = (('ext', 1, 'u', self.reg(st, s.reg)), 16)       # (u8) of a wider value
                    return
                self.setr(st, d.reg, self.reg(st, s.reg))
            else:
                self.setr(st, d.reg, self.val(st, s))
            return
        a = self.addr(st, d)
        if a[0] == 'sp':
            raise Unsupported('argument written in place')
        e = self.val(st, s)
        if s.kind == 'r' and e == ('c', 0):
            self.zero(b, a, d.size)
            return
        self.store(b, n, st, a, d.size, e)

    def zero(self, b, a, size):
        """Zeros stored from a register are the rest of an initialiser, or a small memset."""
        def at(x):
            return (x[2], x[3][1]) if x[0] == 'b' and x[1] == '+' and x[3][0] == 'c' else (x[0], x[1]) if x[0] in ('fp', 'g') else (x, 0)
        if b.stmts and b.stmts[-1][0] == 'fill' and b.stmts[-1][2] == ('c', 0):
            _, p, v, n = b.stmts[-1]
            (o, k), (q, m) = at(p), at(a)
            if o == q and m == k + n:
                b.stmts[-1] = ('fill', p, v, n + size)
                return
        b.stmts.append(('fill', a, ('c', 0), size))

    def x_movsx(self, b, n, i, st):
        self._movx(i, st, 's')

    def x_movzx(self, b, n, i, st):
        self._movx(i, st, 'u')

    def _movx(self, i, st, sg):
        d, s = i.ops
        w = REG[d.reg][1]
        if s.kind == 'm':
            e = self.load(st, self.addr(st, s), s.size, sg)
            if e[0] == 'set':
                e = ('set', e[1], e[2], sg, e[4])
            elif e[0] != 'ld':
                e = ('ext', s.size, sg, e)
        else:
            e = self.reg(st, s.reg)
            e = self.extend(e, s.size, sg)
        st.r[REG[d.reg][0]] = (e, w)

    def extend(self, e, size, sg):
        if e[0] == 'call':
            c = self.calls[e[1]]
            if c.ext is None:
                c.ext = (size, sg)
            if c.ext == (size, sg):
                return e
        if e[0] == 'ld' and e[1] == size:
            return ('ld', size, sg, e[3])
        return ('ext', size, sg, e)

    in_lea = False

    def born(self, i):
        """Note when the value each register holds was begun."""
        self.clock += 1
        if i.mn == 'call':
            for r in ('eax', 'ecx', 'edx'):
                self.birth[r] = self.clock
                self.leaf.pop(r, None), self.led.pop(r, None)
            return
        if not i.ops or i.ops[0].kind != 'r':
            return
        full = REG.get(i.ops[0].reg, (None,))[0]
        if i.mn in ('mov', 'movsx', 'movzx', 'lea'):
            s = i.ops[1]
            rs = [REG[r][0] for r in ((s.base, s.index) if s.kind == 'm' else (s.reg,) if s.kind == 'r' else ()) if r in REG and r not in ('ebp', 'esp')]
            self.birth[full] = min([self.birth.get(r, 0) for r in rs] + [self.clock])
            self.led.pop(full, None)
            self.leaf.pop(full, None)
        elif i.mn == 'xor' and i.ops[1].kind == 'r' and i.ops[1].reg == i.ops[0].reg:
            self.birth[full] = self.clock

    def summed(self, d, s, full, e, r):
        """The sum as it was written, from the order its terms were begun in; None when nothing is known."""
        rf = REG[s.reg][0]
        db, rb = self.birth.get(full, 0), self.birth.get(rf, 0)
        was, mine, his = self.led.pop(full, None), self.leaf.get(full), self.leaf.get(rf)
        out = None
        if was and was[0] == e:                    # lea r,[a+b+c]; add r,x     a + c + b + x
            _, x, y, c = was
            out = ('b', '+', ('b', '+', ('b', '+', x, c), y), r)
        elif mine and mine[0] == e:
            _, x, leaf, at, kind = mine[:5]
            if kind == 'm' and rb < at:            # B + leaf, then what was ready before it
                whole = ('b', '+', r, x) if rb < db else ('b', '+', x, r)
                out = ('b', '+', whole, leaf)
                self.leaf[full] = (out, whole, leaf, at, 'm')
                self.birth[full] = min(db, rb)
                return out
        elif his and his[0] == r and his[4] == 'r' and his[5] < db < his[3]:
            out = ('b', '+', ('b', '+', his[1], e), his[2])
        self.birth[full] = min(db, rb)
        self.leaf.pop(full, None)
        return out

    def x_lea(self, b, n, i, st):
        self.in_lea = True
        o = i.ops[1]
        a = self.addr(st, o)
        self.in_lea = False
        if self.new and o.base and o.index and o.scale == 1 and o.base != o.index and o.base not in ('ebp', 'esp'):
            x, y = self.reg(st, o.base), self.reg(st, o.index)
            bx, by = self.birth.get(o.base, 0), self.birth.get(o.index, 0)
            c = const(o.disp)
            glob = self.img.section(o.disp) is not None and o.disp >= 0x401000
            for (p, bp, q, r) in ((x, bx, y, o.index), (y, by, x, o.base)):
                h = self.leaf.get(r)
                if h and h[0] == q and h[4] == 'r' and h[5] < bp < h[3] and not glob:
                    a = ('b', '+', ('b', '+', h[1], p), h[2])
                    if o.disp:
                        a = ('b', '+', a, c)
                    break
            else:
                if o.disp and not glob:
                    if by < bx:
                        x, y = y, x
                    self.setr(st, i.ops[0].reg, a)
                    self.born(i)
                    self.led[REG[i.ops[0].reg][0]] = (a, x, y, c)
                    return
        if a[0] == 'sp':
            raise Unsupported('address of the argument area')
        self.setr(st, i.ops[0].reg, a)

    def x_push(self, b, n, i, st):
        o = i.ops[0]
        if o.kind == 'r':
            full, w, _ = REG[o.reg]
            nx = b.ins[n + 1] if n + 1 < len(b.ins) else None
            if nx and nx.mn == 'fstp' and nx.ops[0].kind == 'm' and nx.ops[0].base == 'esp':
                st.args.append((('room', 4), 32))
                return
            v = st.r.get(full)
            if v is None:
                raise Unsupported('push of an unset register')
            st.args.append((self.use(v[0]), v[1]))
            return
        st.args.append((self.val(st, o), 32))

    def x_call(self, b, n, i, st):
        o = i.ops[0]
        ftol = self.env.get('ftol')
        if o.kind == 'i' and o.imm == ftol:
            st.r['eax'] = (('f2i', self.use(st.fp.pop())), 32)
            st.r.pop('edx', None)
            return
        if o.kind == 'i':
            target = ('g', o.imm)
        elif o.kind == 'm':
            target = self.load(st, self.addr(st, o), 4)
        else:
            target = self.reg(st, o.reg)
        nx = b.ins[n + 1] if n + 1 < len(b.ins) else None
        ci = self.env['ci'].get(o.imm) if o.kind == 'i' else None
        if ci:                                    # pow, sin ... as intrinsics take the float stack
            k = 2 if ci in ('pow', 'atan2', 'fmod') else 1
            args = tuple(self.use(e) for e in st.fp[-k:])
            if len(args) < k:
                raise Unsupported('intrinsic without its operands')
            del st.fp[-k:]
            self.intrinsics = True
            st.fp.append(('math', ci) + args)
            return
        if nx and nx.mn == 'fstp' and n + 2 < len(b.ins):
            nx = b.ins[n + 2]
        conv, cnt, reuse = 'cdecl', 0, 0
        nx1 = b.ins[n + 1] if n + 1 < len(b.ins) else None
        esp0 = lambda x: x and x.mn == 'fstp' and x.ops[0].kind == 'm' and x.ops[0].base == 'esp' and not x.ops[0].disp
        if esp0(nx1):                             # the last argument's place takes the result, for the outer call
            cnt = reuse = nx1.ops[0].size
        elif nx1 and nx1.mn == 'add' and nx1.ops[0].kind == 'r' and nx1.ops[0].reg == 'esp' and n + 2 < len(b.ins) and esp0(b.ins[n + 2]):
            reuse = b.ins[n + 2].ops[0].size
            cnt = nx1.ops[1].imm + reuse
        elif nx and nx.mn == 'add' and nx.ops[0].kind == 'r' and nx.ops[0].reg == 'esp':
            cnt = nx.ops[1].imm
        elif nx and nx.text == 'pop ecx' and st.args:
            cnt = 4
        else:
            known = None
            if target[0] == 'g':
                known = self.env['retn'].get(target[1])
            elif target[0] == 'ld' and target[3][0] == 'g' and target[3][1] in self.img.imports:
                known = self.env['argbytes'].get(self.img.imports[target[3][1]])
            if target[0] == 'g' and target[1] in self.env['this']:
                known = self.env['retn'].get(target[1], 0)
            if known:
                conv, cnt = 'stdcall', known
            elif known is None and target[0] != 'g' and st.args:
                cnt = self.popped(b, n, sum(self.argsize(a) for a in st.args))
                conv = 'stdcall' if cnt else 'cdecl'
        args = []
        while cnt > 0:
            if not st.args:
                raise Unsupported('call takes more than was pushed')
            a = st.args.pop()
            args.append(a)
            cnt -= self.argsize(a)
        if reuse:
            st.args.append((('room', reuse), 32))
        c = Call(i.va, target, args, conv)
        if target[0] == 'g' and target[1] in self.env['this']:
            c.this = self.reg(st, 'ecx')
        # a method of a COM object: the table is read before the object is pushed
        if n and b.ins[n - 1].mn == 'push' and args and target[0] == 'ld' and target[3][0] == 'b' and target[3][3][0] == 'c' \
                and target[3][2] == ('ld', 4, None, args[0][0]) and target[3][3][1] % 4 == 0:
            c.com = target[3][3][1] // 4
        elif n and b.ins[n - 1].mn == 'push' and args and target == ('ld', 4, None, ('ld', 4, None, args[0][0])):
            c.com = 0
        self.calls.append(c)
        k = len(self.calls) - 1
        for a, _ in args:
            self.use(a)
        self.use(target)
        for r in ('eax', 'ecx', 'edx'):
            st.r.pop(r, None)
        st.r['eax'] = (('call', k), 32)
        st.r['edx'] = (('hi', k), 32)
        b.stmts.append(('call', k))
        if target[0] == 'g' and target[1] in self.env['fret'] and self.leaves(b, n) or self.fp_result(b, n):
            c.floats = True
            st.fp.append(('call', k))
            st.r.pop('eax')

    def leaves(self, b, n):
        """Is this call the last thing before the epilogue, so that its result is returned?"""
        rest = [i for i in b.ins[n + 1:] if not (i.mn == 'add' and i.ops[0].kind == 'r' and i.ops[0].reg == 'esp')]
        return self.succ(b) == [self.epi] and all(i.mn == 'jmp' for i in rest)

    def popped(self, b, n, pushed):
        """How much an indirect call inside the arguments of another takes off the stack: what is
        left over when the outer call's clean-up is known."""
        depth, I = pushed, b.ins
        for k in range(n + 1, len(I)):
            i = I[k]
            if i.mn == 'push':
                depth += 4
            elif i.mn == 'sub' and i.ops[0].kind == 'r' and i.ops[0].reg == 'esp':
                depth += i.ops[1].imm
            elif i.mn == 'call':
                nx = I[k + 1] if k + 1 < len(I) else None
                if nx and nx.mn == 'fstp' and k + 2 < len(I):
                    nx = I[k + 2]
                if nx and nx.mn == 'add' and nx.ops[0].kind == 'r' and nx.ops[0].reg == 'esp':
                    p = depth - nx.ops[1].imm
                    return p if 0 <= p <= pushed else pushed
                r = self.env['retn'].get(i.ops[0].imm, 0) if i.ops[0].kind == 'i' else None
                if r is None:
                    return pushed
                depth -= r
        return pushed

    def fp_result(self, b, n):
        """Does the code after a call take its result from st(0)?"""
        depth, ours = 0, True                     # is eax still the result?
        for i in b.ins[n + 1:n + 14]:
            if i.mn == 'call' and i.ops[0].kind == 'i' and i.ops[0].imm == self.env.get('ftol'):
                return depth == 0
            if depth == 0 and ours and any(o.kind == 'm' and 'eax' in (o.base, o.index) for o in i.ops):
                return False
            if i.ops and i.ops[0].kind == 'r' and i.ops[0].reg in ('eax', 'ax', 'al') and i.mn.startswith(('mov', 'lea', 'xor')):
                ours = False
            if i.mn == 'fnstsw':
                if depth == 0:
                    return False
                continue
            if i.mn in ('fld', 'fild', 'fld1', 'fldz', 'fldpi'):
                depth += 1
            elif i.mn[0] == 'f':
                if i.mn in ('fcompp', 'faddp', 'fsubp', 'fmulp', 'fdivp', 'fsubrp', 'fdivrp'):
                    return depth <= 1
                if depth == 0:
                    return True
                if i.mn in ('fstp', 'fcomp', 'fistp'):
                    depth -= 1
            elif i.mn == 'call':
                return False
        return False

    @staticmethod
    def argsize(a):
        return 8 if a[0][0] == 'dbl' else 4

    # ---- arithmetic
    def bin(self, b, n, i, st, op):
        d, s = i.ops
        if d.kind == 'm':
            raise Unsupported(i.text)
        full, w, sh = REG[d.reg]
        cur = st.r.get(full)
        if cur is None:
            raise Unsupported('%s of an unset register' % i.mn)
        e, ew = cur
        r = self.val(st, s)
        if w == 8 and s.kind == 'i' and ew > 8:
            m = s.imm & 0xFF
            if op == '&':
                r = const((m << sh) | (0xFFFFFFFF & ~(0xFF << sh)))
            elif op in ('|', '^'):
                r = const(m << sh)
            else:
                raise Unsupported(i.text)
            w = ew
        elif sh:
            raise Unsupported(i.text)
        if ew == 16 and w == 16 and r[0] == 'c' and op in ('&', '|', '^'):
            r = const(r[1] & 0xFFFF)
        if ew == 8 and w == 8 and r[0] == 'c' and op in ('&', '|', '^'):
            r = const(r[1] & 0xFF)
        if ew < 32 and w == 32 and op == '&' and r == ('c', (1 << ew) - 1):
            st.flags = None
            st.r[full] = (self.extend(self.use(e), ew // 8, 'u'), 32)
            return
        if ew != 32 and w == 32:
            raise Unsupported('wide operation on a narrow value')
        self.use(e)
        st.flags = None
        # and 0xFF / 0xFFFF after a dword load of a frame slot reads a u8 / u16 variable
        if self.new and op == '&' and w == 16 and s.kind == 'i' and (s.imm & 0xFFFF) >> 8 == 0xFF:
            op = 'u&'                              # the whole word is masked only when it is unsigned
        if self.new and w == 32 and op == '+' and self.fold(op, e, r) == ('b', '+', e, r):
            if s.kind == 'r':
                out = self.summed(d, s, full, e, r)
                rf = REG[s.reg][0]
                if out is None:
                    out = ('b', '+', e, r)
                    if e[0] == 'ld' and e[1] == 4:
                        self.leaf[full] = (out, r, e, self.clock, 'r', self.birth.get(rf, 0))
                st.r[full] = (out, w)
                return
            if s.kind == 'm':
                self.leaf[full] = (('b', '+', e, r), e, r, self.clock, 'm')
        if self.new and op == '&' and r in (('c', 0xFF), ('c', 0xFFFF)) and w == 32 and not str(e[0]).startswith(('abs', 'sgn')):
            if e[0] == 'ld' and e[1] == 4 and e[3][0] == 'fp':
                st.r[full] = (('mask', 1 if r[1] == 0xFF else 2, e[3]), 32)
            elif e[0] == 'call' and self.calls[e[1]].ext is None:
                c = self.calls[e[1]]
                c.ext, c.masked = (1 if r[1] == 0xFF else 2, 'u'), True
                st.r[full] = (e, 32)
            elif e[0] == 'b' and e[1] == '&' and e[3] == r:
                st.r[full] = (('ext', 1 if r[1] == 0xFF else 2, 'u', e), 32)
            else:
                st.r[full] = (('b', '&', e, r), 32)
            return
        if op == '&' and r in (('c', 0xFF), ('c', 0xFFFF)) and w == 32:
            size = 1 if r[1] == 0xFF else 2
            if e[0] == 'ld' and e[1] == 4 and e[3][0] == 'fp':
                st.r[full] = (('mask', size, e[3]), 32)
                return
            if e[0] == 'call' and self.calls[e[1]].ext is None:
                self.calls[e[1]].ext = (size, 'u')
                st.r[full] = (e, 32)
                return
            if e[0] not in ('ld', 'sgn') and not str(e[0]).startswith('abs'):
                st.r[full] = (('ext', size, 'u', e), 32)
                return
        st.r[full] = (self.fold(op, e, r), w)

    def fold(self, op, a, r):
        """Undo the compiler's own shapes: conditional masks and division by powers of two."""
        if a[0] == 'mask-1':                       # neg; sbb        -> c ? -1 : 0
            c = a[1]
            if op == '&':
                return ('cond', c, r, const(0))
            if op == '+' and r[0] == 'c':
                return ('cond', c, const(r[1] - 1), r)
        if a[0] == 'mask-0':                       # setcc; dec / not -> c ? 0 : -1
            c = a[1]
            if op == '&':
                return ('cond', self.negate(c), r, const(0)) if a[2] == 'dec' else ('cond', c, const(0), r)
        if a[0] == 'cond' and op == '+' and r[0] == 'c' and a[3] == ('c', 0) and a[2][0] == 'c':
            return ('cond', a[1], const(a[2][1] + r[1]), r)
        if op == '-' and r == ('sgn', a):
            return ('half', a)
        if op == '+' and r[0] == 'b' and r[1] == '&' and r[2] == ('sgn', a) and r[3][0] == 'c':
            return ('round', a, r[3][1] + 1)
        if op == '^' and r[0] == 'sgn':
            if a == r[1]:
                return ('abs1', a)
            if a[0] == 'abs3':
                return ('abs4', a[1], a[2])
        if op == '-' and r[0] == 'sgn':
            if a == ('abs1', r[1]):
                return ('abs2', r[1])
            if a[0] == 'abs4' and a[1] == r[1]:
                return ('b', '%', a[1], const(a[2] + 1))
        if op == '&' and a[0] == 'abs2' and r[0] == 'c':
            return ('abs3', a[1], r[1])
        return ('b', op, a, r)

    def x_add(self, b, n, i, st):
        if i.ops[0].kind == 'r' and i.ops[0].reg == 'esp':
            return
        if i.ops[0].kind == 'r' and i.ops[1].kind == 'i' and st.r.get(REG[i.ops[0].reg][0], (None,))[0] and \
                st.r[REG[i.ops[0].reg][0]][0][0] == 'scan~':
            full = REG[i.ops[0].reg][0]
            st.r[full] = (('strlen', st.r[full][0][1]), 32)
            return
        self.bin(b, n, i, st, '+')

    def x_sub(self, b, n, i, st):
        if i.ops[0].kind == 'r' and i.ops[0].reg == 'esp':
            size = i.ops[1].imm
            nx = b.ins[n + 1]
            if size == 8 and nx.mn == 'fstp' and nx.ops[0].base == 'esp':
                st.args.append((('room', 8), 32))
                return
            raise Unsupported('structure passed by value')
        self.bin(b, n, i, st, '-')

    def x_and(self, b, n, i, st):
        self.bin(b, n, i, st, '&')

    def x_or(self, b, n, i, st):
        o = i.ops
        if self.new and o[0].kind == 'r' and o[1].kind == 'i' and o[0].size == 2 and o[1].imm & 0xFFFF == 0xFFFF:
            st.r[REG[o[0].reg][0]] = (const(-1), 16)
            return
        if o[0].kind == 'r' and o[1].kind == 'i' and s32(o[1].imm) == -1:
            st.r[REG[o[0].reg][0]] = (const(-1), 32)
            return
        if o[0].kind == 'r' and o[1].kind == 'i' and o[0].size < 4 and REG[o[0].reg][2] == 0 and REG[o[0].reg][0] not in st.r \
                and (o[1].imm + 1) & ((1 << 8 * o[0].size) - 1) == 0:
            st.r[REG[o[0].reg][0]] = (const(-1), 8 * o[0].size)
            return
        self.bin(b, n, i, st, '|')

    def x_xor(self, b, n, i, st):
        o = i.ops
        if o[0].kind == 'r' and o[1].kind == 'r' and o[0].reg == o[1].reg:
            st.r[REG[o[0].reg][0]] = (const(0), REG[o[0].reg][1])
            return
        self.bin(b, n, i, st, '^')

    def x_imul(self, b, n, i, st):
        o = i.ops
        if len(o) == 1:
            e, w = st.r['eax']
            if o[0].size != 1:
                raise Unsupported(i.text)
            st.r['eax'] = (('b', '*', self.use(e), self.val(st, o[0])), 8)
            return
        full, w, _ = REG[o[0].reg]
        if len(o) == 3:
            a, r = self.val(st, o[1]), const(o[2].imm)
        else:
            a, r = self.reg(st, o[0].reg), self.val(st, o[1])
        st.r[full] = (('b', '*', a, r), w)

    def x_cdq(self, b, n, i, st):
        if self.new and self.reg(st, 'eax') == ('c', 0):
            st.r['eax'] = (('b', '*', ('c', 0), ('zvar',)), 32)       # nothing times something, divided
        st.r['edx'] = (('sgn', self.reg(st, 'eax')), 32)

    def x_idiv(self, b, n, i, st):
        a, w = st.r['eax']
        if i.ops[0].size != 4:
            raise Unsupported(i.text)
        d = self.val(st, i.ops[0])
        uns = i.mn == 'div'
        st.r['eax'] = (('b', 'u/' if uns else '/', a, d), 32)
        st.r['edx'] = (('b', 'u%' if uns else '%', a, d), 32)

    x_div = x_idiv

    def x_neg(self, b, n, i, st):
        full, w, _ = REG[i.ops[0].reg]
        e, ew = st.r[full]
        nx = b.ins[n + 1] if n + 1 < len(b.ins) else None
        if nx and nx.mn == 'sbb' and nx.ops[0].kind == 'r' and nx.ops[1].kind == 'r' and nx.ops[0].reg == nx.ops[1].reg == i.ops[0].reg:
            st.r[full] = (('mask-1', self.truth(self.use(e))), 32)
            return
        if e[0] == 'mask-1':
            nx2 = nx and nx.mn == 'dec' and nx.ops[0].kind == 'r' and nx.ops[0].reg == i.ops[0].reg
            borrow = e[1][0] == 'rel' and e[1][4] and e[1][1] == '<'
            st.r[full] = (('mask-1neg', e[1]) if nx2 else ('bool', e[1]) if borrow else ('cond', e[1], const(1), const(0)), 32)
            return
        st.r[full] = (('u', '-', self.use(e)), ew)

    def truth(self, e):
        if e[0] == 'bool':
            return e[1]
        return ('rel', '!=', e, ('c', 0), 0)

    def x_sbb(self, b, n, i, st):
        o = i.ops
        full = REG[o[0].reg][0] if o[0].kind == 'r' else None
        if full and o[1].kind == 'r' and o[1].reg == o[0].reg and st.r.get(full, ((None,),))[0][0] == 'mask-1':
            return
        f = st.flags
        if full and o[1].kind == 'r' and o[1].reg == o[0].reg and f and f[0] == 'cmp':
            st.r[full] = (('mask-1', ('rel', '<', f[1], f[2], 1)), 32)        # the borrow of an unsigned compare
            return
        raise Unsupported(i.text)

    def x_inc(self, b, n, i, st):
        full, w, _ = REG[i.ops[0].reg]
        e, ew = st.r[full]
        if e[0] == 'mask-1':
            st.r[full] = (('bool', self.negate(e[1])), 32)
        elif e[0] == 'bool':
            st.r[full] = (('cond', e[1], const(2), const(1)), 32)
        else:
            raise Unsupported(i.text)

    def x_dec(self, b, n, i, st):
        full, w, _ = REG[i.ops[0].reg]
        e, ew = st.r[full]
        if e[0] == 'bool':
            st.r[full] = (('mask-0', e[1], 'dec'), 32)
        elif e[0] == 'mask-1neg':
            st.r[full] = (('cond', e[1], const(0), const(-1)), 32)
        else:
            raise Unsupported(i.text)

    def x_not(self, b, n, i, st):
        full, w, _ = REG[i.ops[0].reg]
        e, ew = st.r[full]
        if e[0] == 'mask-1':
            st.r[full] = (('mask-0', e[1], 'not'), 32)
        elif e[0] == 'scan':
            st.r[full] = (('scan~', e[1]), 32)
        else:
            st.r[full] = (('u', '~', self.use(e)), ew)

    def shift(self, i, st, op):
        o = i.ops
        full, w, sh = REG[o[0].reg]
        e, ew = st.r[full]
        self.use(e)
        c = const(o[1].imm) if o[1].kind == 'i' else self.reg(st, 'ecx')
        if len(o) < 2:
            c = const(1)
        if self.new and op == '>>' and e == ('c', 0):
            e = ('b', '*', ('c', 0), ('zvar',))
        if op == '>>' and c[0] == 'c':
            if e[0] == 'half' and c[1] == 1:
                st.r[full] = (('b', '/', e[1], const(2)), 32)
                return
            if e[0] == 'round' and e[2] == 1 << c[1]:
                st.r[full] = (('b', '/', e[1], const(e[2])), 32)
                return
        if op == '<<' and c[0] == 'c' and w == 32 and c[1] < 31:
            st.r[full] = (('b', '*', e, const(1 << c[1])) if c[1] < 12 else ('b', '<<', e, c), w)
            return
        st.r[full] = (('b', op, e, c), min(w, ew) if w != 32 else 32)

    def x_shl(self, b, n, i, st):
        self.shift(i, st, '<<')

    def x_sar(self, b, n, i, st):
        self.shift(i, st, '>>')

    def x_shr(self, b, n, i, st):
        self.shift(i, st, 'u>>')

    # ---- comparisons
    def x_cmp(self, b, n, i, st):
        a, r = self.val(st, i.ops[0]), self.val(st, i.ops[1])
        st.flags = ('cmp', a, r)

    def x_test(self, b, n, i, st):
        o = i.ops
        if o[0].kind == 'r' and o[0].reg == 'ah':
            f = st.r.get('eax')
            if not f or f[0][0] != 'fsw':
                raise Unsupported('test ah')
            st.flags = ('fcmp', f[0][1], f[0][2], o[1].imm, len(f[0]) > 3)
            return
        if o[0].kind == 'r' and o[1].kind == 'r' and o[0].reg == o[1].reg:
            st.flags = ('cmp', self.reg(st, o[0].reg), ('c', 0))
            return
        raise Unsupported(i.text)

    def cond_of(self, st, op, uns):
        f = st.flags
        if f is None or f[0] == 'stale':
            raise Unsupported('condition without a comparison')
        if f[0] == 'cmp':
            return ('rel', op, f[1], f[2], uns)
        _, a, r, mask, swapped = f
        true_if_set = {1: '<', 0x41: '<=', 0x40: '=='}.get(mask)
        if true_if_set is None or op not in ('==', '!='):
            raise Unsupported('float comparison')
        c = ('frel', SWAP[true_if_set] if swapped else true_if_set, a, r)
        # test ah,m; jne -> taken when the bit is set
        return c if op == '!=' else self.negate(c)

    @staticmethod
    def negate(c):
        if c[0] == 'rel':
            return ('rel', INV[c[1]], c[2], c[3], c[4])
        if c[0] == 'frel':
            return ('frel', INV[c[1]], c[2], c[3])
        if c[0] == 'and':
            return ('or', Func.negate(c[1]), Func.negate(c[2]))
        if c[0] == 'or':
            return ('and', Func.negate(c[1]), Func.negate(c[2]))
        if c[0] == 'not':
            return c[1]
        if c[0] == 'comma':
            return ('comma', c[1], Func.negate(c[2]))
        return ('not', c)

    # ---- jumps
    def x_jmp(self, b, n, i, st):
        if i.ops[0].kind == 'i':
            b.term = ('jmp', i.ops[0].imm)
            return
        t = self.tables[i.va]
        b.term = ('table', t)

    def x_nop(self, b, n, i, st):
        raise Unsupported('nop: inline assembly')

    # ---- x87
    def fmem(self, st, o, integer=False):
        a = self.addr(st, o)
        if integer:
            e = self.load(st, a, o.size, None if o.size == 4 else 's')
            return ('i2f', e, 0)
        return self.load(st, a, o.size, 'f')

    def x_fld(self, b, n, i, st):
        o = i.ops[0]
        if o.kind == 'r':
            raise Unsupported(i.text)
        st.fp.append(self.fmem(st, o))

    def x_fild(self, b, n, i, st):
        o = i.ops[0]
        if o.size == 8:
            a = self.addr(st, o)
            if a[0] != 'fp' or ('t', a[1]) not in st.embed or a[1] not in self.conv:
                raise Unsupported('64-bit integer to float')
            st.fp.append(('i2f', st.embed[('t', a[1])], 1))
            return
        st.fp.append(self.fmem(st, o, True))

    def x_fld1(self, b, n, i, st):
        raise Unsupported('fld1: inline assembly')

    def fstore(self, b, n, i, st, pop):
        o = i.ops[0]
        if o.kind == 'r':
            if pop:
                st.fp.pop()
                return
            raise Unsupported(i.text)
        e = self.use(st.fp.pop())
        if o.base == 'esp':
            if not st.args or st.args[-1][0] != ('room', o.size) or not pop:
                raise Unsupported('float argument')
            st.args[-1] = ((('dbl', e) if o.size == 8 else ('flt', e)), 32)
            return
        a = self.addr(st, o)
        if self.new and not pop and not (a[0] == 'fp' and a[1] in self.temps):
            q = next((x for x in b.ins[n + 1:] if x.mn not in ('mov', 'lea', 'movsx', 'xor')), None)
            if q is not None and q.mn == 'fstp' and q.ops[0].kind == 'm':
                st.fp.append(('set', a, o.size, 'f', e))
                return
        self.store(b, n, st, a, o.size, e, 'f')
        if not pop:
            st.fp.append(self.load(st, a, o.size, 'f'))

    def x_fstp(self, b, n, i, st):
        self.fstore(b, n, i, st, True)

    def x_fst(self, b, n, i, st):
        self.fstore(b, n, i, st, False)

    def farith(self, i, st, op, rev):
        a = st.fp.pop()
        r = self.fmem(st, i.ops[0], i.mn.startswith('fi'))
        if r[0] == 'call' and op in '+*':
            a, r = r, a                              # a spilled result was evaluated first
        st.fp.append(('b', op, r, a) if rev else ('b', op, a, r))

    def farithp(self, st, op, rev):
        top, under = st.fp.pop(), st.fp.pop()
        st.fp.append(('b', op, top, under) if rev else ('b', op, under, top))

    def x_fadd(self, b, n, i, st): self.farith(i, st, '+', False)
    def x_fsub(self, b, n, i, st): self.farith(i, st, '-', False)
    def x_fsubr(self, b, n, i, st): self.farith(i, st, '-', True)
    def x_fmul(self, b, n, i, st): self.farith(i, st, '*', False)
    def x_fdiv(self, b, n, i, st): self.farith(i, st, '/', False)
    def x_fdivr(self, b, n, i, st): self.farith(i, st, '/', True)
    x_fiadd, x_fisub, x_fimul, x_fidiv = x_fadd, x_fsub, x_fmul, x_fdiv
    def x_fisubr(self, b, n, i, st): self.farith(i, st, '-', True)
    def x_fidivr(self, b, n, i, st): self.farith(i, st, '/', True)
    def x_faddp(self, b, n, i, st): self.farithp(st, '+', False)
    def x_fmulp(self, b, n, i, st): self.farithp(st, '*', False)

    def _pop_arith(self, b, n, i, st):
        # told apart by opcode: DE E8 st1-st0, DE E0 st0-st1, DE F8 st1/st0, DE F0 st0/st1
        k = i.raw[1] & 0xF8
        self.farithp(st, '-' if k in (0xE8, 0xE0) else '/', k in (0xE0, 0xF0))

    x_fsubp = x_fsubrp = x_fdivp = x_fdivrp = _pop_arith

    def x_fchs(self, b, n, i, st):
        st.fp.append(('u', '-', st.fp.pop()))

    def x_fcomp(self, b, n, i, st):
        a = self.use(st.fp.pop())
        st.r['fsw'] = (a, self.fmem(st, i.ops[0]))

    def x_fcompp(self, b, n, i, st):
        top, under = self.use(st.fp.pop()), self.use(st.fp.pop())
        st.r['fsw'] = ('swap', under, top)

    def x_fnstsw(self, b, n, i, st):
        f = st.r.pop('fsw')
        if f[0] == 'swap':
            # st(0) was the second operand written: x < y is tested as y > x
            st.r['eax'] = (('fsw', f[1], f[2], 'swap'), 32)
        else:
            st.r['eax'] = (('fsw', f[0], f[1]), 32)

    # ---- block moves and string intrinsics
    def macro(self, b, n, st):
        I = b.ins
        i = I[n]
        if i.mn == 'repne scasb':
            e = self.reg(st, 'edi')
            st.r['ecx'] = (('scan', e), 32)
            st.r['edi'] = (('scanend', e), 32)
            return 1
        if i.mn == 'sub' and i.ops[0].kind == 'r' and i.ops[0].reg == 'edi' and st.r.get('ecx', ((None,),))[0][0] == 'scan~':
            st.r['edi'] = (('scansrc', st.r['ecx'][0][1]), 32)
            return 1
        short = i.mn == 'mov' and st.r.get('edi', ((None,),))[0][0] == 'scanend' and n and I[n - 1].mn == 'repne scasb'
        if short or i.mn == 'add' and i.ops[0].kind == 'r' and i.ops[0].reg == 'edi' and st.r.get('edi', ((None,),))[0][0] == 'scanend' \
                and s32(i.ops[1].imm) == -1:
            # strcat of a literal: its bytes are stored behind the end
            to, k, src, total = st.r['edi'][0][1], n + (not short), [], 0
            self.intrinsics = True
            while k < len(I) and I[k].mn == 'mov':
                o = I[k].ops
                if o[0].kind == 'r' and o[1].kind == 'm' and not o[1].base and not o[1].index and k + 1 < len(I) and I[k + 1].mn == 'mov':
                    src.append(o[1].disp)
                elif o[0].kind == 'm' and o[0].base == 'edi' and o[1].kind == 'r' and len(src):
                    total += o[0].size
                else:
                    break
                k += 1
                if total and self.img.cstr(src[0]) is not None and total == len(self.img.cstr(src[0])) + 1:
                    b.stmts.append(('strcat', to, ('g', src[0])))
                    return k - n
            if short:
                raise Unsupported('scan')
            st.r['edi'] = (('strend', to), 32)
            return 1
        if i.mn == 'repe cmpsb':
            c = self.reg(st, 'ecx')
            if c[0] != 'c':
                raise Unsupported('repe cmpsb')
            self.intrinsics = True
            x, y = self.reg(st, 'esi'), self.reg(st, 'edi')
            s = self.img.cstr(y[1]) if y[0] == 'g' else None
            st.flags = ('cmp', ('strcmp', x, y) if s is not None and len(s) + 1 == c[1] else ('memcmp', x, y, c), ('c', 0))
            return 1
        if i.mn == 'rep movsd':
            c = self.reg(st, 'ecx')
            src, dst = self.reg(st, 'esi'), self.reg(st, 'edi')
            if c[0] == 'c':
                size, k = 4 * c[1], 1
                while n + k < len(I) and I[n + k].mn in ('movsw', 'movsb'):
                    size += 2 if I[n + k].mn == 'movsw' else 1
                    k += 1
                if dst[0] == 'strend':
                    b.stmts.append(('strcat', dst[1], src))
                    return k
                if self.new and self.birth.get('esi', 0) < self.birth.get('edi', 0):
                    self.intrinsics = True
                    b.stmts.append(('memcpy', dst, src, const(size)))
                    return k
                b.stmts.append(('copy', dst, src, size))
                return k
            tail = [x.mn for x in I[n + 1:n + 4]]
            if tail == ['mov', 'and', 'rep movsb'] and c[0] == 'b' and c[1] == 'u>>':
                self.intrinsics = True
                size = c[2]
                if src[0] == 'scansrc' and size[0] == 'scan~':
                    if dst[0] == 'strend':
                        b.stmts.append(('strcat', dst[1], src[1]))
                    else:
                        b.stmts.append(('strcpy', dst, src[1]))
                else:
                    b.stmts.append(('memcpy', dst, src, size))
                return 4
            raise Unsupported('rep movsd')
        if i.mn == 'rep stosd':
            c = self.reg(st, 'ecx')
            dst, v = self.reg(st, 'edi'), self.reg(st, 'eax')
            if c[0] == 'c':
                size, k = 4 * c[1], 1
                while n + k < len(I) and I[n + k].mn in ('stosw', 'stosb'):
                    size += 2 if I[n + k].mn == 'stosw' else 1
                    k += 1
                b.stmts.append(('fill', dst, v, size))
                return k
            tail = [x.mn for x in I[n + 1:n + 4]]
            if tail == ['mov', 'and', 'rep stosb'] and c[0] == 'b' and c[1] == 'u>>':
                self.intrinsics = True
                b.stmts.append(('memset', dst, v, c[2]))
                return 4
            raise Unsupported('rep stosd')
        if i.mn in ('stosw', 'stosb', 'movsw', 'movsb', 'rep movsb', 'rep stosb', 'repe cmpsb'):
            raise Unsupported(i.mn)
        if i.va in self.moves and n + 3 < len(I):
            A, B = self.moves[i.va]
            self.store(b, n, st, B, 8, self.load(st, A, 8, 'f'), 'f')
            for r in (I[n].ops[0].reg, I[n + 2].ops[0].reg):
                st.r.pop(r, None)
            return 4
        if self.new and (i.mn == 'mov' and i.ops[1].kind == 'm'):
            k = self.copy_pair(b, n, st)
            if k:
                return k
        k = self.copy_run(b, n, st)
        return k

    def copy_pair(self, b, n, st):
        """mov r,[p+i*8]; mov q,[p+i*8+4]; ... mov [d+j*8],r; mov [d+j*8+4],q: eight bytes assigned at once."""
        I = b.ins
        if n + 3 >= len(I) or I[n + 1].mn != 'mov':
            return 0
        a, c = I[n].ops, I[n + 1].ops
        same = lambda x, y: x.kind == y.kind == 'm' and x.size == y.size == 4 and (x.base, x.index, x.scale) == (y.base, y.index, y.scale) \
            and s32(y.disp) == s32(x.disp) + 4
        if a[0].kind != 'r' or c[0].kind != 'r' or not same(a[1], c[1]) or a[1].base in ('ebp', 'esp') or not (a[1].base or a[1].index) \
                or a[0].reg in (a[1].base, a[1].index) or a[0].reg == c[0].reg:
            return 0
        for m in range(n + 2, min(n + 12, len(I) - 1)):
            x, y = I[m].ops, I[m + 1].ops
            if I[m].mn == I[m + 1].mn == 'mov' and x[0].kind == 'm' and x[1].kind == 'r' and x[1].reg == a[0].reg:
                if y[1].kind != 'r' or y[1].reg != c[0].reg or not same(x[0], y[0]):
                    return 0
                src = self.addr(st, a[1])
                for q in range(n + 2, m):
                    h = getattr(self, 'x_' + I[q].mn, None)
                    if not h or I[q].ops and I[q].ops[0].kind == 'm':
                        return 0
                    h(b, q, I[q], st)
                    self.born(I[q])
                b.stmts.append(('copy', self.addr(st, x[0]), src, 8))
                return m + 2 - n
            if I[m].mn not in ('mov', 'movsx', 'xor', 'add', 'lea', 'shl', 'imul', 'and') or not x or x[0].kind != 'r' \
                    or x[0].reg in (a[0].reg, c[0].reg) or REG[x[0].reg][0] in (a[0].reg, c[0].reg):
                return 0
        return 0

    def copy_run(self, b, n, st):
        """mov r,[S]; mov [D],r; mov r,[S+4]; mov [D+4],r ... through address registers that are
        not loaded again: a structure assignment."""
        I = b.ins

        def pair(k):
            if k + 1 >= len(I) or I[k].mn != 'mov' or I[k + 1].mn != 'mov':
                return None
            a, c = I[k].ops, I[k + 1].ops
            if a[0].kind == 'r' and a[1].kind == 'm' and c[0].kind == 'm' and c[1].kind == 'r' and c[1].reg == a[0].reg:
                s, d = a[1], c[0]
                if s.index or d.index or (s.base == d.base and s.base not in ('ebp', None)) or 'esp' in (s.base, d.base):
                    return None
                if s.base in ('ebp', None) and d.base in ('ebp', None):
                    return None
                return s.base, s32(s.disp), d.base, s32(d.disp), s.size
            return None
        first = pair(n)
        if first:
            run, k = [first], n + 2
            while True:
                p = pair(k)
                last = run[-1]
                if not p or (p[0], p[2]) != (first[0], first[2]) or p[1] != last[1] + last[4] or p[3] != last[3] + last[4]:
                    break
                run.append(p)
                k += 2
            if len(run) > 1:
                src, dst = self.addr(st, I[n].ops[1]), self.addr(st, I[n + 1].ops[0])
                b.stmts.append(('copy', dst, src, sum(p[4] for p in run)))
                for r in ('eax', 'ecx', 'edx'):
                    st.r.pop(r, None)
                return 2 * len(run)
        # eight bytes: both halves are loaded, then the address, then both are stored
        if n + 1 < len(I) and I[n].mn == I[n + 1].mn == 'mov':
            a, c = I[n].ops, I[n + 1].ops
            if a[0].kind == c[0].kind == 'r' and a[1].kind == c[1].kind == 'm' and a[1].size == c[1].size == 4 \
                    and a[1].base == c[1].base and a[1].base not in (None, 'ebp', 'esp') and not a[1].index and not c[1].index \
                    and s32(c[1].disp) == s32(a[1].disp) + 4 and a[0].reg != a[1].base:
                for m in range(n + 2, min(n + 9, len(I) - 1)):
                    x, y = I[m].ops, I[m + 1].ops
                    if I[m].mn == I[m + 1].mn == 'mov' and x[0].kind == y[0].kind == 'm' and x[1].kind == y[1].kind == 'r' \
                            and x[1].reg == a[0].reg and y[1].reg == c[0].reg:
                        src = self.addr(st, a[1])
                        for q in range(n + 2, m):
                            h = getattr(self, 'x_' + I[q].mn, None)
                            if not h:
                                return 0
                            h(b, q, I[q], st)
                        b.stmts.append(('copy', self.addr(st, x[0]), src, 8))
                        return m + 2 - n
        return 0
