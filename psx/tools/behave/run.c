/* Runs MIPS words the way the PlayStation does: the R3000's instructions with their delay slots and load delays, the
 * traps on overflow, main memory, the fast RAM and the geometry processor. psx/tools/behave.py loads it and has it run
 * the original's routine and ours from the same state.
 *
 * Not modelled: time. An instruction that reads a result of the geometry processor too early gets the new value here. */
#include <stdint.h>
#include <string.h>

typedef uint32_t u32;
typedef int32_t s32;
typedef int64_t s64;
typedef uint16_t u16;
typedef int16_t s16;
typedef uint8_t u8;

#define RAM_SIZE 0x800000                /* 2 MB as in the machine; what lies above holds our compiled code */
#define FAST_AT 0x1F800000
#define FAST_SIZE 0x400

enum { END_RETURN, END_LIMIT, END_TRAP, END_FAULT, END_ALIGN, END_UNKNOWN };

typedef struct {
    u32 r[32];
    u32 hi, lo;
    u32 cop[64];                         /* 0-31 data, 32-63 control */
    u32 pc;
    u32 end;
    u32 at;                              /* where it ended */
    u32 bad;                             /* the address that was not there */
    u32 steps;
    u32 calls;                           /* calls of routines that are only noted down */
    u32 call[256][6];
} Cpu;

/* ------------------------------------------------------------------ the geometry processor */

#define C(n) (g[32 + (n)])
#define D(n) (g[n])

static s64 low(s64 v, s64 a, s64 b, u32 *flag, u32 bit)
{
    if (v < a) { *flag |= bit; return a; }
    if (v > b) { *flag |= bit; return b; }
    return v;
}

static s64 mac(s64 v, int i, u32 *flag)  /* MAC1 to MAC3 have 44 bits */
{
    if (v > 0x7FFFFFFFFFFLL) *flag |= 1u << (31 - i);
    if (v < -0x80000000000LL) *flag |= 1u << (28 - i);
    return (s64)((uint64_t)v << 20) >> 20;
}

static s64 mac0(s64 v, u32 *flag)
{
    if (v > 0x7FFFFFFFLL) *flag |= 1u << 16;
    if (v < -0x80000000LL) *flag |= 1u << 15;
    return v;
}

static s64 ir(s64 v, int i, int lm, u32 *flag) { return low(v, lm ? 0 : -0x8000, 0x7FFF, flag, 1u << (25 - i)); }

static void set_macs(u32 *g, const s64 *m, int sf, int lm, u32 *flag)
{
    for (int i = 1; i <= 3; i++) {
        s32 v = (s32)(m[i - 1] >> (sf ? 12 : 0));
        D(24 + i) = v;
        D(8 + i) = (u32)ir(v, i, lm, flag);
    }
}

static void push_colour(u32 *g, u32 *flag)
{
    u32 v = D(6) & 0xFF000000;
    for (int i = 0; i < 3; i++) v |= (u32)low((s32)D(25 + i) >> 4, 0, 255, flag, 1u << (21 - i)) << 8 * i;
    D(20) = D(21); D(21) = D(22); D(22) = v;
}

static s16 half(const u32 *g, int base, int n) { return (s16)(g[32 + base + n / 2] >> (n & 1 ? 16 : 0)); }

static void vertex(const u32 *g, int n, s32 *v)
{
    if (n < 3) { v[0] = (s16)D(2 * n); v[1] = (s16)(D(2 * n) >> 16); v[2] = (s16)D(2 * n + 1); }
    else { v[0] = (s16)D(9); v[1] = (s16)D(10); v[2] = (s16)D(11); }
}

static void transform(u32 *g, int mx, const s32 *v, const s64 *t, s64 *out, u32 *flag)
{
    static const int at[3] = { 0, 8, 16 };
    for (int i = 0; i < 3; i++) {
        s64 m = t[i] * 4096;
        for (int k = 0; k < 3; k++) {
            s32 e;
            if (mx < 3) e = half(g, at[mx], 3 * i + k);
            else if (i == 0) e = k == 2 ? (s16)D(8) : (s32)((D(6) & 255) << 4) * (k ? 1 : -1);
            else e = half(g, 0, i == 1 ? 2 : 4);
            m = mac(m + (s64)e * v[k], i + 1, flag);
        }
        out[i] = m;
    }
}

static u32 divide(u32 h, u32 z, u32 *flag)
{
    static u8 table[257];
    static int made;
    if (!made) {
        for (int i = 0; i < 257; i++) { int x = (0x40000 / (i + 0x100) + 1) / 2 - 0x101; table[i] = x < 0 ? 0 : x; }
        made = 1;
    }
    if (h < z * 2) {
        int s = 0;
        while (s < 16 && !((z << s) & 0x8000)) s++;
        uint64_t n = (uint64_t)h << s;
        u32 d = z << s, u = table[((d & 0x7FFF) + 0x40) >> 7] + 0x101;
        d = (0x2000080 - d * u) >> 8;
        d = (0x80 + d * u) >> 8;
        n = (n * d + 0x8000) >> 16;
        return n > 0x1FFFF ? 0x1FFFF : (u32)n;
    }
    *flag |= 1u << 17;
    return 0x1FFFF;
}

static void project(u32 *g, int n, int last, int sf, int lm, u32 *flag)
{
    s32 v[3];
    s64 t[3] = { (s32)C(5), (s32)C(6), (s32)C(7) }, m[3];
    vertex(g, n, v);
    transform(g, 0, v, t, m, flag);
    for (int i = 0; i < 3; i++) D(25 + i) = (u32)(m[i] >> (sf ? 12 : 0));
    D(9) = (u32)ir((s32)D(25), 1, lm, flag);
    D(10) = (u32)ir((s32)D(26), 2, lm, flag);
    low(m[2] >> 12, -0x8000, 0x7FFF, flag, 1u << 22);
    D(11) = (u32)low((s32)D(27), lm ? 0 : -0x8000, 0x7FFF, &(u32){ 0 }, 0);
    D(16) = D(17); D(17) = D(18); D(18) = D(19);
    D(19) = (u32)low(m[2] >> 12, 0, 0xFFFF, flag, 1u << 18);
    s64 q = divide(C(26) & 0xFFFF, D(19), flag);
    s64 x = mac0(q * (s16)D(9) + (s32)C(24), flag) >> 16, y = mac0(q * (s16)D(10) + (s32)C(25), flag) >> 16;
    D(12) = D(13); D(13) = D(14);
    D(14) = (u32)(low(x, -0x400, 0x3FF, flag, 1u << 14) & 0xFFFF) | (u32)low(y, -0x400, 0x3FF, flag, 1u << 13) << 16;
    if (last) {
        s64 p = mac0(q * (s16)C(27) + (s32)C(28), flag);
        D(24) = (u32)p;
        D(8) = (u32)low(p >> 12, 0, 0x1000, flag, 1u << 12);
    }
}

static void cue(u32 *g, const s64 *in, int sf, int lm, u32 *flag) /* mixes a colour with that of the distance by IR0 */
{
    s64 m[3];
    for (int i = 0; i < 3; i++) {
        s64 d = mac((s64)(s32)C(21 + i) * 4096 - in[i], i + 1, flag) >> (sf ? 12 : 0);
        d = ir((s32)d, i + 1, 0, flag);
        m[i] = mac(d * (s16)D(8) + in[i], i + 1, flag);
    }
    set_macs(g, m, sf, lm, flag);
    push_colour(g, flag);
}

static void light(u32 *g, int n, int sf, int lm, u32 *flag)
{
    s32 v[3];
    s64 none[3] = { 0 }, back[3] = { (s32)C(13), (s32)C(14), (s32)C(15) }, m[3];
    if (n < 3) {
        vertex(g, n, v);
        transform(g, 1, v, none, m, flag);
        set_macs(g, m, sf, lm, flag);
    }
    vertex(g, 3, v);
    transform(g, 2, v, back, m, flag);
    set_macs(g, m, sf, lm, flag);
}

static void tint(u32 *g, s64 *m)
{
    for (int i = 0; i < 3; i++) m[i] = (s64)((D(6) >> 8 * i) & 255) * (s16)D(9 + i) * 16;
}

static int command(u32 *g, u32 w)
{
    int sf = w >> 19 & 1, lm = w >> 10 & 1;
    u32 flag = 0;
    s64 m[3];
    switch (w & 63) {
    case 0x01: project(g, 0, 1, sf, lm, &flag); break;
    case 0x30: for (int i = 0; i < 3; i++) project(g, i, i == 2, sf, lm, &flag); break;
    case 0x06: {
        s64 x0 = (s16)D(12), y0 = (s16)(D(12) >> 16), x1 = (s16)D(13), y1 = (s16)(D(13) >> 16), x2 = (s16)D(14), y2 = (s16)(D(14) >> 16);
        D(24) = (u32)mac0(x0 * y1 + x1 * y2 + x2 * y0 - x0 * y2 - x1 * y0 - x2 * y1, &flag);
        break;
    }
    case 0x2D: case 0x2E: {
        int four = (w & 63) == 0x2E;
        s64 z = (s64)(D(17) & 0xFFFF) + (D(18) & 0xFFFF) + (D(19) & 0xFFFF) + (four ? D(16) & 0xFFFF : 0);
        s64 v = mac0((s16)C(four ? 30 : 29) * z, &flag);
        D(24) = (u32)v;
        D(7) = (u32)low(v >> 12, 0, 0xFFFF, &flag, 1u << 18);
        break;
    }
    case 0x12: {
        s32 v[3];
        int mx = w >> 17 & 3, cv = w >> 13 & 3;
        s64 t[3] = { 0 };
        vertex(g, w >> 15 & 3, v);
        if (cv < 3) for (int i = 0; i < 3; i++) t[i] = (s32)C((cv == 0 ? 5 : cv == 1 ? 13 : 21) + i);
        if (cv == 2) {                   /* the far colour: the machine loses the first column's part */
            s32 a[3] = { v[0], 0, 0 }, b[3] = { 0, v[1], v[2] };
            s64 none[3] = { 0 };
            transform(g, mx, a, t, m, &flag);
            for (int i = 0; i < 3; i++) ir((s32)(m[i] >> (sf ? 12 : 0)), i + 1, 0, &flag);
            transform(g, mx, b, none, m, &flag);
        } else transform(g, mx, v, t, m, &flag);
        set_macs(g, m, sf, lm, &flag);
        break;
    }
    case 0x0C: {
        s64 a = (s16)C(0), b = (s16)C(2), c = (s16)C(4), x = (s16)D(9), y = (s16)D(10), z = (s16)D(11);
        m[0] = b * z - c * y; m[1] = c * x - a * z; m[2] = a * y - b * x;
        set_macs(g, m, sf, lm, &flag);
        break;
    }
    case 0x28: for (int i = 0; i < 3; i++) m[i] = (s64)(s16)D(9 + i) * (s16)D(9 + i); set_macs(g, m, sf, lm, &flag); break;
    case 0x3D: case 0x3E:
        for (int i = 0; i < 3; i++) {
            m[i] = (s64)(s16)D(8) * (s16)D(9 + i);
            if ((w & 63) == 0x3E) m[i] = mac(m[i] + ((s64)(s32)D(25 + i) << (sf ? 12 : 0)), i + 1, &flag);
        }
        set_macs(g, m, sf, lm, &flag); push_colour(g, &flag); break;
    case 0x10: for (int i = 0; i < 3; i++) m[i] = (s64)((D(6) >> 8 * i) & 255) << 16; cue(g, m, sf, lm, &flag); break;
    case 0x2A:
        for (int k = 0; k < 3; k++) { for (int i = 0; i < 3; i++) m[i] = (s64)((D(20) >> 8 * i) & 255) << 16; cue(g, m, sf, lm, &flag); }
        break;
    case 0x11: for (int i = 0; i < 3; i++) m[i] = (s64)(s16)D(9 + i) * 4096; cue(g, m, sf, lm, &flag); break;
    case 0x29: tint(g, m); cue(g, m, sf, lm, &flag); break;
    case 0x1E: light(g, 0, sf, lm, &flag); push_colour(g, &flag); break;
    case 0x20: for (int k = 0; k < 3; k++) { light(g, k, sf, lm, &flag); push_colour(g, &flag); } break;
    case 0x1B: light(g, 0, sf, lm, &flag); tint(g, m); set_macs(g, m, sf, lm, &flag); push_colour(g, &flag); break;
    case 0x3F: for (int k = 0; k < 3; k++) { light(g, k, sf, lm, &flag); tint(g, m); set_macs(g, m, sf, lm, &flag); push_colour(g, &flag); } break;
    case 0x13: light(g, 0, sf, lm, &flag); tint(g, m); cue(g, m, sf, lm, &flag); break;
    case 0x16: for (int k = 0; k < 3; k++) { light(g, k, sf, lm, &flag); tint(g, m); cue(g, m, sf, lm, &flag); } break;
    case 0x1C: light(g, 3, sf, lm, &flag); tint(g, m); set_macs(g, m, sf, lm, &flag); push_colour(g, &flag); break;
    case 0x14: light(g, 3, sf, lm, &flag); tint(g, m); cue(g, m, sf, lm, &flag); break;
    default: return 0;
    }
    if (flag & 0x7F87E000) flag |= 1u << 31;
    C(31) = flag;
    return 1;
}

static u32 from_cop(u32 *g, int n)
{
    switch (n) {
    case 1: case 3: case 5: case 8: case 9: case 10: case 11: return (u32)(s32)(s16)g[n];
    case 7: case 16: case 17: case 18: case 19: return g[n] & 0xFFFF;
    case 15: return g[14];
    case 28: case 29: {
        u32 v = 0;
        for (int i = 0; i < 3; i++) { s32 x = (s16)g[9 + i] >> 7; v |= (u32)(x < 0 ? 0 : x > 31 ? 31 : x) << 5 * i; }
        return v;
    }
    case 32 + 4: case 32 + 12: case 32 + 20: case 32 + 26: case 32 + 27: case 32 + 29: case 32 + 30: return (u32)(s32)(s16)g[n];
    }
    return g[n];
}

static void to_cop(u32 *g, int n, u32 v)
{
    if (n == 15) { g[12] = g[13]; g[13] = g[14]; g[14] = v; return; }
    if (n == 28) { for (int i = 0; i < 3; i++) g[9 + i] = (v >> 5 * i & 31) << 7; return; }
    if (n == 30) {
        u32 x = v & 0x80000000 ? ~v : v, k = 0;
        while (k < 32 && !(x & 0x80000000)) { x <<= 1; k++; }
        g[30] = v; g[31] = k; return;
    }
    if (n == 29 || n == 31) return;
    if (n == 36 || n == 44 || n == 52 || n == 58 || n == 59 || n == 61 || n == 62) v = (u32)(s32)(s16)v;
    if (n == 63) { v &= 0x7FFFF000; if (v & 0x7F87E000) v |= 0x80000000; }
    g[n] = v;
}

/* ------------------------------------------------------------------ the processor */

static u8 *where(u8 *ram, u8 *fast, u32 a, u32 n)
{
    u32 b = a & 0x1FFFFFFF;
    if (a >= FAST_AT && a + n <= FAST_AT + FAST_SIZE) return fast + (a - FAST_AT);
    if ((a < 0x20000000 || a >> 29 == 4 || a >> 29 == 5) && b + n <= RAM_SIZE && b >= 0x100) return ram + b;
    return 0;
}

/* Runs until the routine returns to `back`. noted: routines that are not run; their arguments are kept and they give 0.
 * seen: one byte for each word of the code from `code` on: 1 it ran, 2 a branch there was taken, 4 it was not. */
void run(Cpu *c, u8 *ram, u8 *fast, u32 back, u32 limit, const u32 *noted, u32 notes, u32 code, u32 words, u8 *seen)
{
    u32 *r = c->r, pc = c->pc, next = pc + 4, n = 0;
    int slow = 0;                        /* the register a load fills behind the next instruction, and its value */
    u32 value = 0;
    c->calls = 0;
    for (;; n++) {
        u32 w, at = pc, a, b, v, x, put = 0;
        s32 imm;
        int rs, rt, rd, pending = slow, load = 0;
        u32 pend = value, lv = 0;
        u8 *m;
        if (pc == back) { if (pending) r[pending] = pend; c->end = END_RETURN; break; }
        if (n >= limit) { c->end = END_LIMIT; break; }
        for (u32 k = 0; k < notes; k++) if (pc == noted[k]) {
            if (pending) { r[pending] = pend; slow = 0; }
            if (c->calls < 256) { u32 *l = c->call[c->calls]; l[0] = pc; memcpy(l + 1, r + 4, 16); l[5] = r[29]; }
            c->calls++;
            r[2] = 0;
            pc = r[31]; next = pc + 4;
            goto again;
        }
        m = where(ram, fast, pc, 4);
        if (!m || pc & 3) { c->end = END_FAULT; c->bad = pc; break; }
        memcpy(&w, m, 4);
        if (pc - code < words * 4) seen[(pc - code) / 4] |= 1;
        rs = w >> 21 & 31; rt = w >> 16 & 31; rd = w >> 11 & 31; imm = (s16)w;
        a = r[rs]; b = r[rt];
        pc = next; next = pc + 4;
        slow = 0;
#define SET(reg, val) do { put = (reg); v = (val); } while (0)
#define BRANCH(cond) do { int t_ = (cond); if (at - code < words * 4) seen[(at - code) / 4] |= t_ ? 2 : 4; if (t_) next = at + 4 + ((u32)imm << 2); } while (0)
#define FAIL(why) do { c->end = (why); c->at = at; goto out; } while (0)
#define MEM(size) do { x = a + (u32)imm; if (x & ((size) - 1)) FAIL(END_ALIGN); m = where(ram, fast, x, size); if (!m) { c->bad = x; FAIL(END_FAULT); } } while (0)
        v = 0;
        switch (w >> 26) {
        case 0:
            switch (w & 63) {
            case 0: SET(rd, b << (w >> 6 & 31)); break;
            case 2: SET(rd, b >> (w >> 6 & 31)); break;
            case 3: SET(rd, (u32)((s32)b >> (w >> 6 & 31))); break;
            case 4: SET(rd, b << (a & 31)); break;
            case 6: SET(rd, b >> (a & 31)); break;
            case 7: SET(rd, (u32)((s32)b >> (a & 31))); break;
            case 8: next = a; break;
            case 9: next = a; SET(rd, at + 8); break;
            case 16: SET(rd, c->hi); break;
            case 17: c->hi = a; break;
            case 18: SET(rd, c->lo); break;
            case 19: c->lo = a; break;
            case 24: { s64 p = (s64)(s32)a * (s32)b; c->lo = (u32)p; c->hi = (u32)(p >> 32); break; }
            case 25: { uint64_t p = (uint64_t)a * b; c->lo = (u32)p; c->hi = (u32)(p >> 32); break; }
            case 26:
                if (!b) { c->hi = a; c->lo = (s32)a < 0 ? 1 : ~0u; }
                else if (a == 0x80000000 && b == ~0u) { c->lo = a; c->hi = 0; }
                else { c->lo = (u32)((s32)a / (s32)b); c->hi = (u32)((s32)a % (s32)b); }
                break;
            case 27: if (!b) { c->hi = a; c->lo = ~0u; } else { c->lo = a / b; c->hi = a % b; } break;
            case 32: x = a + b; if (~(a ^ b) & (a ^ x) & 0x80000000) FAIL(END_TRAP); SET(rd, x); break;
            case 33: SET(rd, a + b); break;
            case 34: x = a - b; if ((a ^ b) & (a ^ x) & 0x80000000) FAIL(END_TRAP); SET(rd, x); break;
            case 35: SET(rd, a - b); break;
            case 36: SET(rd, a & b); break;
            case 37: SET(rd, a | b); break;
            case 38: SET(rd, a ^ b); break;
            case 39: SET(rd, ~(a | b)); break;
            case 42: SET(rd, (s32)a < (s32)b); break;
            case 43: SET(rd, a < b); break;
            case 13: FAIL(END_TRAP);
            default: FAIL(END_UNKNOWN);
            }
            break;
        case 1: if (rt & 16) SET(31, at + 8); BRANCH(rt & 1 ? (s32)a >= 0 : (s32)a < 0); break;
        case 3: SET(31, at + 8);         /* and on */
        case 2: next = (at + 4 & 0xF0000000) | (w & 0x3FFFFFF) << 2; break;
        case 4: BRANCH(a == b); break;
        case 5: BRANCH(a != b); break;
        case 6: BRANCH((s32)a <= 0); break;
        case 7: BRANCH((s32)a > 0); break;
        case 8: x = a + (u32)imm; if (~(a ^ (u32)imm) & (a ^ x) & 0x80000000) FAIL(END_TRAP); SET(rt, x); break;
        case 9: SET(rt, a + (u32)imm); break;
        case 10: SET(rt, (s32)a < imm); break;
        case 11: SET(rt, a < (u32)imm); break;
        case 12: SET(rt, a & (w & 0xFFFF)); break;
        case 13: SET(rt, a | (w & 0xFFFF)); break;
        case 14: SET(rt, a ^ (w & 0xFFFF)); break;
        case 15: SET(rt, w << 16); break;
        case 18:
            if (w >> 25 & 1) { if (!command(c->cop, w)) FAIL(END_UNKNOWN); }
            else if (rs == 0) { load = rt; lv = from_cop(c->cop, rd); }
            else if (rs == 2) { load = rt; lv = from_cop(c->cop, rd + 32); }
            else if (rs == 4) to_cop(c->cop, rd, b);
            else if (rs == 6) to_cop(c->cop, rd + 32, b);
            else FAIL(END_UNKNOWN);
            break;
        case 32: MEM(1); load = rt; lv = (u32)(s32)(int8_t)*m; break;
        case 33: { s16 h; MEM(2); memcpy(&h, m, 2); load = rt; lv = (u32)(s32)h; break; }
        case 35: MEM(4); load = rt; memcpy(&lv, m, 4); break;
        case 36: MEM(1); load = rt; lv = *m; break;
        case 37: { u16 h; MEM(2); memcpy(&h, m, 2); load = rt; lv = h; break; }
        case 34: case 38: {              /* lwl, lwr: they see a load that is still on its way */
            u32 old = pending == rt ? pend : b, q, s;
            x = a + (u32)imm; m = where(ram, fast, x & ~3u, 4);
            if (!m) { c->bad = x; FAIL(END_FAULT); }
            memcpy(&q, m, 4); s = x & 3; load = rt;
            if (w >> 26 == 34) lv = q << 8 * (3 - s) | (s == 3 ? 0 : old & (0xFFFFFFu >> 8 * s));
            else lv = q >> 8 * s | (s ? old & ~(0xFFFFFFFFu >> 8 * s) : 0);
            break;
        }
        case 40: MEM(1); *m = (u8)b; break;
        case 41: MEM(2); memcpy(m, &b, 2); break;
        case 43: MEM(4); memcpy(m, &b, 4); break;
        case 42: case 46: {
            u32 s;
            x = a + (u32)imm; m = where(ram, fast, x & ~3u, 4); s = x & 3;
            if (!m) { c->bad = x; FAIL(END_FAULT); }
            if (w >> 26 == 42) for (u32 k = 0; k <= s; k++) m[k] = (u8)(b >> 8 * (3 - s + k));
            else for (u32 k = s; k < 4; k++) m[k] = (u8)(b >> 8 * (k - s));
            break;
        }
        case 50: { u32 q; MEM(4); memcpy(&q, m, 4); to_cop(c->cop, rt, q); break; }
        case 58: { u32 q; MEM(4); q = from_cop(c->cop, rt); memcpy(m, &q, 4); break; }
        default: FAIL(END_UNKNOWN);
        }
        if (pending && pending != load) r[pending] = pend;
        if (put) r[put] = v;
        if (load) { slow = load; value = lv; }
        r[0] = 0;
again:  ;
    }
out:
    c->pc = pc;
    c->steps = n;
}

/* the first byte of [a, b) that differs, or b */
u32 differs(const u8 *x, const u8 *y, u32 a, u32 b)
{
    while (a < b && b - a >= 4096 && !memcmp(x + a, y + a, 4096)) a += 4096;
    while (a < b && x[a] == y[a]) {
        a++;
        if (!(a & 4095)) while (b - a >= 4096 && !memcmp(x + a, y + a, 4096)) a += 4096;
    }
    return a < b ? a : b;
}
