"""What a whole program says about its routines: how many arguments each takes and whether it returns anything.

A routine's own code shows the registers it reads before it sets them. Its callers show more: a register
set up for a call that nothing else reads is an argument, and a v0 read after the call is a result.
Kept under build/psx/lift by the hash of this module and front.py.
"""
import hashlib
import os
import pickle

import codemap
import front
import rom


def _hash():
    return hashlib.sha1(b''.join(open(m.__file__, 'rb').read() for m in (front, codemap)) + open(os.path.abspath(__file__), 'rb').read()).hexdigest()[:12]


# Library routines that only jump into the system, or into the middle of another: their code does not show
# how many arguments they take.
STUBS = dict(x.split(':') for x in '''VectorNormal:2 VectorNormalSS:2 PadInit:1 InitHeap:2 FlushCache:0 _bu_init:0
 _96_remove:0 SetMem:1 SystemError:2 DeliverEvent:2 OpenEvent:4 CloseEvent:1 WaitEvent:1 TestEvent:1 EnableEvent:1
 DisableEvent:1 InitPAD:4 StartPAD:0 StopPAD:0 PAD_init:2 PAD_dr:0 ReturnFromException:0 ResetEntryInt:0
 HookEntryInt:1 UnDeliverEvent:2 open:2 read:3 write:3 close:1 format:1 firstfile:2 nextfile:1 erase:1
 ChangeClearPAD:1 ChangeClearRCnt:2 exit:1 puts:1 setjmp:1 strcmp:2 strncmp:3 bcopy:3 memcpy:3 rand:0 srand:1
 strlen:1 memchr:3 GPU_cw:1 memset:3 _card_info:1 _card_load:1 _card_auto:1 _card_write:3 _new_card:0
 InitCARD2:1 StartCARD2:0 StopCARD2:0'''.split())
STUBS = {k: int(v) for k, v in STUBS.items()}


class Facts:
    def __init__(self):
        self.t = {}
        self.dir = os.path.join(rom.BUILD, 'lift', 'facts-' + _hash())

    def seg(self, name):
        """{address: [register arguments, stack arguments, returns, known]} of one program"""
        if name in self.t:
            return self.t[name]
        p = os.path.join(self.dir, name + '.pkl')
        if os.path.exists(p):
            self.t[name] = pickle.load(open(p, 'rb'))
            return self.t[name]
        t = self.t[name] = self.make(name)
        os.makedirs(self.dir, exist_ok=True)
        with open(p + '.%d' % os.getpid(), 'wb') as h:
            pickle.dump(t, h)
        os.replace(p + '.%d' % os.getpid(), p)
        return t

    def of(self, seg, va):
        w = rom.where(seg, va)
        return self.seg(w).get(va) if w else None

    def make(self, name):
        fs = codemap.of(name)
        out, codes = {f.va: [0, 0, False, True] for f in fs}, {}
        self.t[name] = out
        for f in fs:
            try:
                codes[f.va] = front.Code(f, lambda o: 0)
            except Exception:                            # shown when that routine itself is lifted
                out[f.va][3] = False
        for c in codes.values():                         # library stubs jump out and tell nothing
            if any(o.o == 'odd' and str(o.x).startswith('jr') for B in c.blocks for o in B.ops):
                out[c.f.va][3] = False
        for turn in range(6):
            go = False
            for va, c in codes.items():
                c.sig = lambda o, s=name: self.sure(s, o)
                live = c.liveness(False)
                e = live[c.blocks[0]]
                n = max([r - 3 for r in e if r in (4, 5, 6, 7)], default=0)
                k = max([int(r[1:]) // 4 - 3 for r in e if isinstance(r, str) and r[0] == 'p' and r[1:].isdigit()], default=0)
                if k > 0:
                    n = 4
                o = out[va]
                if n > o[0] or k > o[1]:
                    o[0], o[1], go = max(n, o[0]), max(k, o[1]), True
                go |= self.callers(name, c, live, out)
            if not go:
                break
        for c in codes.values():                         # a register a call has just spoilt is no argument of the next call
            for B in c.blocks:
                ok = {4, 5, 6, 7}
                for o in B.ops:
                    if o.o in ('call', 'callr'):
                        g = out.get(o.x) if o.o == 'call' and rom.where(name, o.x) == name else None
                        if g and not g[1]:
                            n = 0
                            while n < 4 and 4 + n in ok:
                                n += 1
                            g[0] = min(g[0], n)
                        ok = set()
                    elif o.d in (4, 5, 6, 7):
                        ok.add(o.d)
        for va, c in codes.items():
            out[va][2] = out[va][2] or self.sets(c)
        if name == 'main':
            for l in open(os.path.join(rom.PSX, 'config', 'library.csv'), encoding='utf-8'):
                l = l.split(',')
                if len(l) > 1 and l[1] in STUBS:
                    va = int(l[0], 16)
                    out[va] = [STUBS[l[1]], 0, out[va][2] if va in out else True, True]
        return out

    def count(self, seg, o):
        if o.o == 'callr':
            return None
        g = self.of(seg, o.x)
        return g[0] if g and g[3] else None

    def sure(self, seg, o):
        """as count, but an unknown routine reads nothing: a guess here would spread to every caller"""
        return self.count(seg, o) or 0

    def callers(self, name, c, live, out):
        go = False
        for B in c.blocks:
            fresh, last = {}, -1                         # registers set since the last call and not read yet
            for j, o in enumerate(B.ops):
                for r in o.a:
                    fresh.pop(r, None)
                if o.o in ('call', 'callr'):
                    g = out.get(o.x) if o.o == 'call' and rom.where(name, o.x) == name else None
                    if g is not None:
                        n = g[0]
                        while n < 4 and 4 + n in fresh:
                            n += 1
                        if n > g[0]:
                            g[0], go = n, True
                        k = c.outgoing(B, last, j) if n == 4 else 0
                        if k > g[1]:
                            g[1], go = k, True
                        if not g[2] and self.used(c, B, j, live):
                            g[2] = go = True
                    fresh, last = {}, j
                elif o.d is not None:
                    fresh[o.d] = o
        return go

    def used(self, c, B, j, live):
        """is v0 read after the call at j before anything sets it?"""
        for o in B.ops[j + 1:]:
            if 2 in c.uses(o):
                return True
            if o.d == 2 or o.o in ('call', 'callr'):
                return False
        return any(2 in live[s] for s in B.succ())

    def sets(self, c):
        """does the routine leave something in v0 that nothing in it reads?"""
        for B in c.blocks:
            if B.term[0] != 'ret':
                continue
            quiet = not any(o.d == 2 or o.o in ('call', 'callr') or 2 in o.a for o in B.ops)
            for P in [B] + (B.preds if quiet else []):
                for o in reversed(P.ops):
                    if o.d == 2 and o.o not in ('call', 'callr'):
                        if P is B or len(P.succ()) == 1:
                            return True
                        break
                    if o.o in ('call', 'callr') or 2 in o.a:
                        break
        return False

    # ---- what the graph asks
    def args(self, f, o):
        """-> (register arguments, stack arguments) or (None, 0)"""
        if o.o == 'callr':
            return None, 0
        g = self.of(f.seg, o.x)
        return (g[0], g[1]) if g and g[3] else (None, 0)

    def returns(self, f):
        return self.seg(f.seg)[f.va][2]
