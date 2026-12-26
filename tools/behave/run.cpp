/* Runs the original's hand-written assembly and our C++ for it on the same input and compares what they leave.
   Built and started by tools/behave.py. The original's image lies at its own addresses, our code beside it; both
   use the original's globals and call the original's other functions. Every case fills a stretch of memory with
   random data, puts together the arguments the function expects, runs the original, puts the memory back, runs
   ours, and compares the memory, the result, the saved registers, the stack and the floating point stack. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "names.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define ARENA 0x30000000
#define ROOM 0x60000
#define TABLES 0x34000000
#define TEXELS (TABLES)
#define BLEND_IN (TABLES + 0x40000)
#define BLEND_OUT (TABLES + 0x80000)
#define UNPACK (TABLES + 0x100000)
#define SHADES (TABLES + 0x140000)
#define PALETTE (TABLES + 0x150000)
#define COLOURS (TABLES + 0x151000)
#define TABLE_ROOM 0x160000

#define B(o) (*(u8 *)(ARENA + (o)))
#define W(o) (*(u16 *)(ARENA + (o)))
#define I(o) (*(int *)(ARENA + (o)))
#define F(o) (*(float *)(ARENA + (o)))

static u32 args[12], nargs, self, target, keepEsp, wantEsp;
static u32 rEax, rEbx, rEsi, rEdi, rEbp, rEsp, rFlags;
static u16 control;
static u16 env[14];
static int used, kind;                  /* bytes of the arena in play; which sort of numbers this case has */
static u32 logAt;                       /* where the stand-ins note their calls */

static u32 seedA = 2463534242u;
static u32 rnd(void)
{
    seedA ^= seedA << 13;
    seedA ^= seedA >> 17;
    seedA ^= seedA << 5;
    return seedA * 2654435761u ^ seedA >> 15;
}
static int in(int low, int high) { return low + (int)(rnd() % (u32)(high - low + 1)); }
static float unit(void) { return (float)((rnd() & 0xffffff) / 16777216.0); }

static u32 odd[] = { 0, 0x80000000, 0x7f800000, 0xff800000, 0x7fc00000, 0xffc12345, 1, 0x80000001, 0x007fffff, 0x7f7fffff,
    0xff7fffff, 0x3f800000, 0xbf800000, 0x3f000000, 0xbf000000, 0x3f7fffff, 0x437f0000, 0x437effff, 0x4f000000, 0xcf000000,
    0x4effffff, 0x5f000000, 0xdf000000, 0x4b000001, 0x3effffff, 0x4b7fffff, 0x3fc00000, 0x40200000 };

/* a float of the sort the case has: 0 any size near one, 1 from 0 to 1, 2 whole numbers and halves, 3 odd ones among them, 4 any bits */
static float real(void)
{
    u32 bits;
    int sort = kind;

    if (sort == 3) {
        if (rnd() % 5 == 0) {
            return *(float *)&odd[rnd() % (sizeof odd / 4)];
        }
        sort = 0;
    }
    if (sort == 4) {
        bits = rnd();
        return *(float *)&bits;
    }
    if (sort == 1) {
        return unit();
    }
    if (sort == 2) {
        return in(-600, 600) * 0.5f;
    }
    bits = rnd();
    bits = (bits & 0x807fffff) | (u32)in(119, 135) << 23;
    return *(float *)&bits;
}
static float between(double low, double high) { return (float)(low + (high - low) * unit()); }
static void reals(int at, int n) { while (n--) { F(at) = real(); at += 4; } }
static void fixed(int at, double low, double high)      /* a 32.32 number */
{
    *(__int64 *)(ARENA + at) = (__int64)((low + (high - low) * ((rnd() >> 1) / 2147483648.0)) * 4294967296.0);
}

/* the stand-ins for what a test must not really call */
static int __cdecl standLog(char *text)
{
    *(u32 *)logAt = 0x10001;
    ((u32 *)logAt)[1] = strlen(text);
    logAt += 8;
    return 0;
}
static u32 allotted;
static u32 __cdecl standAllocate(int n, int size, char *name, int line)
{
    u32 *p = (u32 *)logAt;
    p[0] = 0x10002; p[1] = n; p[2] = size; p[3] = line; p[4] = strlen(name);
    logAt += 20;
    if (allotted) {
        memset((void *)allotted, 0, n * size);
    }
    return allotted;
}
static int __cdecl standSort(u32 table, int by, int row, u32 item)
{
    u32 *p = (u32 *)logAt;
    p[0] = 0x10003; p[1] = table; p[2] = by; p[3] = row; p[4] = item;
    logAt += 20;
    return 0;
}
static void patch(u32 at, void *to)
{
    *(u8 *)at = 0xe9;
    *(u32 *)(at + 1) = (u32)to - at - 5;
}

__declspec(naked) static void go(void)
{
    __asm {
        pushad
        mov keepEsp, esp
        fninit
        fldcw control
        mov ecx, nargs
        test ecx, ecx
        jz ready
    more:
        push dword ptr args[ecx * 4 - 4]
        dec ecx
        jnz more
    ready:
        mov wantEsp, esp
        mov ecx, self
        mov eax, 0x5a5a5a5a
        mov edx, 0x6b6b6b6b
        mov ebx, 0x11111111
        mov esi, 0x22222222
        mov edi, 0x33333333
        mov ebp, 0x44444444
        call dword ptr target
        mov rEax, eax
        mov rEbx, ebx
        mov rEsi, esi
        mov rEdi, edi
        mov rEbp, ebp
        mov rEsp, esp
        mov esp, keepEsp
        pushfd
        pop rFlags
        fnstenv env
        fninit
        cld
        popad
        ret
    }
}
static u32 *marks, markCount;            /* the places of our code that a jump leads to or passes by: function, offset, a copy that leaves there (sort 0),
                                           or a copy with that comparison off by one (sort 1), sort */
#define LANDING 0x33333333              /* what edi holds when our code starts, and it keeps it: a marked copy jumps there */
__declspec(naked) static void landed(void)
{
    __asm {
        mov esp, keepEsp
        fninit
        cld
        mov rEax, LANDING
        popad
        ret
    }
}
static int run(u32 at)
{
    target = at;
    __try {
        go();
    } __except (1) {
        __asm fninit
        __asm cld
        rEax = 0xdeadbeef;
        return GetExceptionCode();
    }
    rEsp -= wantEsp;
    return 0;
}

#define ARG(v) (args[nargs++] = (u32)(v))
#define AT(o) (ARENA + (o))
static void argFloat(float f) { args[nargs++] = *(u32 *)&f; }

/* ---------------------------------------------------------------- the cases */

static void matrices3(int)              /* (left, right, result), which may be one another */
{
    static u8 same[] = { 0, 0, 0, 0, 1, 2, 3 };
    int s = same[rnd() % 7];
    reals(0, 48);
    ARG(AT(0));
    ARG(AT(s == 3 ? 0 : 64));
    ARG(AT(s == 1 ? 0 : s == 2 ? 64 : 128));
    used = 192;
}
static void matrixPoint(int n)          /* (matrix, point, result) */
{
    int s = rnd() % 5;
    reals(0, 48);
    ARG(AT(0));
    ARG(AT(64));
    ARG(AT(s == 0 ? 64 : s == 1 && n ? 0 : 128));
    used = 192;
}
static void matrixOnly(int) { reals(0, 16); ARG(AT(0)); used = 64; }
static void pointResult(int method)
{
    reals(0, 8);
    if (method) self = AT(64);
    ARG(AT(0));
    ARG(AT(rnd() % 4 ? 16 : 0));
    used = 80;
}
static void twoPointers(int n)          /* n pointers to eight bytes each */
{
    int i;
    used = 64;
    for (i = 0; i < n; i++) ARG(AT(rnd() % 5 ? i * 8 : 0));
    if (rnd() % 4 == 0) I(0) = rnd() % 2 ? -1 : 0;
    if (rnd() % 4 == 0) I(4) = in(-1, 0);
}
static void shiftWide(int) { ARG(rnd()); ARG(rnd()); ARG(rnd() % 8 ? in(0, 66) : rnd()); used = 4; }
static void oneInt(int) { ARG(rnd()); used = 4; }
static void oneReal(int) { argFloat(real()); used = 4; }
static void realToMemory(int) { argFloat(real()); ARG(AT(8)); used = 32; }
static void bitsToMemory(int)
{
    u32 b = rnd();
    if (rnd() % 2) b = (b & 0x807fffff) | (u32)in(110, 180) << 23;
    ARG(b); ARG(AT(8)); used = 32;
}
static void divide(int)
{
    int a = (int)rnd() >> in(0, 24), b = (int)rnd() >> in(0, 24), c;
    double q;
    do {
        c = (int)rnd() >> in(0, 28);
        q = c ? (double)a * b / c : 9e99;
        if (q > 2147483000.0 || q < -2147483000.0) { a >>= 1; b >>= 1; }
    } while (q > 2147483000.0 || q < -2147483000.0);
    ARG(a); ARG(b); ARG(c); used = 4;
}

static void sortEntry(int)
{
    float d = rnd() % 4 ? unit() : real();
    argFloat(d); ARG(AT(0)); ARG(AT(32));
    used = 0x100; logAt = AT(0x80);
    I(32 + 16) = in(0, 300);
    F(32 + 20) = rnd() % 4 ? (float)in(1, 300) : real();
    F(32 + 12) = rnd() % 4 ? between(0, 70000) : real();
}

static void graphicsRecord(int at)
{
    I(at + 0x930) = AT(0);
    I(0x10) = rnd() % 3 ? 1 << rnd() % 32 : 0;
    I(0x2c) = AT(0x3000);
    I(at + 0x7a4) = in(1, 64) * 4;
    I(at + 0x7a8) = AT(0x3000);
}
static void pixelAddress(int set)
{
    used = 0xb000;
    graphicsRecord(0x1000);
    ARG(in(0, 40)); ARG(in(0, 6)); if (set) ARG(rnd()); ARG(AT(0x1000));
}
static void copyRect(int twice)
{
    int pitchA = in(8, 64) * 4, pitchB = in(8, 64) * 4, w = in(1, 20), h = in(1, 8);
    used = 0x4000;
    ARG(twice ? w : w * 2 + in(0, 1)); ARG(h); ARG(in(0, 9)); ARG(in(0, 4)); ARG(pitchA); ARG(AT(0));
    ARG(in(0, 9)); ARG(in(0, 4)); ARG(pitchB); ARG(rnd() % 8 ? AT(0x2000) : AT(0x20));
}

static void softTables(int)
{
    int i, g = 0x55000, f = g + 0x79c;
    used = 0x57000;
    I(f + 16) = 0;                                      /* a format of 16 bits, by masks */
    I(f + 0x40) = 0xf800; I(f + 0x44) = 0x07e0; I(f + 0x48) = 0x1f; I(f + 0x4c) = 0;
    I(f + 0x50) = 11; I(f + 0x54) = 5; I(f + 0x58) = 0; I(f + 0x5c) = 0;
    I(f + 0x70) = 31; I(f + 0x74) = 63; I(f + 0x78) = 31; I(f + 0x7c) = 1;
    if (rnd() & 1) { I(f + 0x40) = 0x7c00; I(f + 0x44) = 0x03e0; I(f + 0x50) = 10; I(f + 0x74) = 31; I(f + 0x4c) = 0x8000; I(f + 0x5c) = 15; }
    I(f + 0x3c) = rnd() & 1;
    for (i = 0; i < 4; i++) if (!I(f + 0x70 + i * 4)) I(f + 0x70 + i * 4) = 1;
    ARG(AT(0)); ARG(AT(g));
}

static void addBytes(int) { ARG(AT(0)); ARG(AT(rnd() % 4 ? 8 : 1)); used = 16; }
static void coloursToBytes(int sort)
{
    int i;
    used = 64;
    for (i = 0; i < 8; i++) F(i * 4) = kind >= 3 ? real() : sort == 2 ? (float)(rnd() % 2 ? in(0, 255) : between(0, 255)) : between(-0.2, 1.3);
    ARG(AT(0)); ARG(AT(16)); ARG(AT(rnd() % 6 ? 40 : in(0, 7) * 4));
}
/* 0 full colour, 1 plain, 2 with a colour, 3 above ambient, 4 both */
static void light(int sort)
{
    int i;
    used = 0x100;
    if (kind < 3) {
        for (i = 0; i < 12; i++) F(i * 4) = between(-1, 1);
        for (i = 0; i < 4; i++) F(64 + i * 4) = rnd() % 8 ? between(-1, 1) : (float)in(-1, 1);
        for (i = 0; i < 4; i++) F(80 + i * 4) = rnd() % 4 ? between(0, 300) : (float)in(0, 255);
        for (i = 0; i < 4; i++) F(96 + i * 4) = rnd() % 4 ? unit() : in(0, 2) * 0.5f;
        if (sort >= 3) for (i = 0; i < 3; i++) F(i * 16 + 12) = between(0, 1);
        if (rnd() % 8 == 0) for (i = 0; i < 4; i++) F(64 + i * 4) = 0.0f;       /* just the ambient light */
        if (rnd() % 8 == 0) for (i = 0; i < 12; i++) F(i * 4) = (float)(i % 4 == 3 ? in(0, 1) : 0), F(80 + i % 4 * 4) = (float)in(254, 256);
        if (rnd() % 8 == 0) for (i = 0; i < 12; i++) F(i * 4) = (float)in(-1, 1);
    } else {
        reals(0, 28);
    }
    if (sort == 2 || sort == 4) { ARG(rnd()); ARG(AT(96)); }
    ARG(AT(0)); ARG(AT(64)); ARG(AT(80)); ARG(sort ? rnd() : AT(112)); ARG(AT(128));
}
static void fog(int vertex)
{
    int g = 0x100, edge = rnd() % 8;
    float nearZ = between(-2, 10), farZ = nearZ + between(0.1, 90), z = between(nearZ - 10, farZ + 10);
    used = 0x1000;
    if (edge == 0) z = nearZ;
    if (edge == 1) z = farZ;
    F(g + 0x18c) = nearZ; F(g + 0x190) = farZ;
    F(g + 0x1a0) = 255.0f / farZ;
    if (vertex) {
        int i;
        for (i = 0; i < 16; i++) F(64 + i * 4) = edge < 2 ? 0.0f : between(-0.3, 0.3);
        F(64 + 10 * 4) = edge < 2 ? 1.0f : between(0.6, 1);
        for (i = 0; i < 3; i++) F(i * 4) = edge < 2 ? 0.0f : between(-3, 3);
        F(8) = z;
        I(g + 0x19c) = AT(64);
        ARG(AT(0));
    } else {
        I(g + 0x17c) = rnd() % 8 ? 2 : in(0, 4);
        F(g + 0x184) = z;
    }
    ARG(AT(g));
}
static void scaleColour(int)
{
    int i;
    used = 64;
    for (i = 0; i < 4; i++) F(i * 4) = kind >= 3 ? real() : rnd() % 3 ? between(0, 255) : in(0, 510) * 0.5f;
    argFloat(kind >= 3 ? real() : rnd() % 3 ? unit() : in(0, 4) * 0.25f); ARG(AT(0)); ARG(AT(rnd() % 6 ? 32 : in(0, 3)));
}
static void mixColours(int)
{
    int i;
    float a = unit();
    used = 64;
    for (i = 0; i < 8; i++) F(i * 4) = kind >= 3 ? real() : rnd() % 3 ? between(0, 255) : (float)in(0, 255);
    if (rnd() % 4 == 0) a = in(0, 4) * 0.25f;
    argFloat(kind >= 3 ? real() : a); argFloat(kind >= 3 ? real() : 1.0f - a); ARG(AT(0)); ARG(AT(16)); ARG(AT(40));
}
static void triangleColours(int)
{
    int i, k, groups = in(0, 3), first = 0;
    used = 0x3000; logAt = AT(0x2f00);
    allotted = rnd() % 10 ? AT(0x2000) : 0;
    I(9 * 4) = 60; I(13 * 4) = groups;
    I(20 * 4) = AT(0x1800); I(23 * 4) = AT(0x400); I(27 * 4) = AT(0x100);
    for (i = 0; i < groups; i++) {
        k = in(0, 18);
        I(0x100 + i * 56 + 4) = first; I(0x100 + i * 56 + 8) = k; I(0x100 + i * 56 + 12) = in(0, 100);
        first += k;
    }
    for (i = 0; i < 60; i++) for (k = 0; k < 12; k++) W(0x400 + i * 24 + k * 2) = in(0, 99);
    ARG(rnd() % 30 ? AT(0) : 0);
}

static void finishVertex(int)
{
    int g = 0x1000;
    used = 0x1000 + 0x27b8 + 700 * 4;
    I(0x2c) = in(0, 699); I(0x34) = in(0, 699);
    F(8) = real();
    I(0x38) = AT(0x100);
    F(0x100 + 0x18) = real(); F(0x100 + 0x1c) = real();
    if (rnd() % 4) B(0x3c) = 0;
    if (rnd() % 2) I(0x3c) &= 0xff;
    I(g + 99 * 4) = AT(0x200);
    F(0x200 + 56) = real(); F(0x200 + 60) = real(); F(0x200 + 64) = real();
    ARG(AT(0)); ARG(AT(g));
}
static void modelVertices(int)
{
    static u32 finish[] = { A_FinishFullVisibleVertex, A_FinishFlatDepthVisibleVertex, A_FinishFlatVisibleVertex,
        A_FinishTexturedDepthVisibleVertex, A_FinishTexturedVisibleVertex, A_FinishSmoothDepthVisibleVertex, A_FinishSmoothVisibleVertex };
    int i, k, n = in(1, 6), g = 0x1000, b = 0x200;
    float w = in(1, 8) * 0.25f;
    used = 0x1000 + 0x27b8 + 700 * 4; logAt = AT(0x800);
    for (i = 0; i < n; i++) {
        F(i * 32) = rnd() % 4 ? between(-40, 700) : in(-1, 641) * 1.0f;
        F(i * 32 + 4) = rnd() % 4 ? between(-40, 520) : in(-1, 481) * 1.0f;
        F(i * 32 + 8) = rnd() % 4 ? between(-0.1, 1.1) : (float)in(0, 1);
        F(i * 32 + 24) = unit(); F(i * 32 + 28) = unit();
        if (kind >= 3) reals(i * 32, 3);
    }
    for (i = 0; i < 16; i++) F(0x300 + i * 4) = i % 5 ? 0.0f : w;
    if (rnd() % 3 == 0) for (i = 0; i < 16; i++) F(0x300 + i * 4) += between(-0.001, 0.001);
    if (rnd() % 9 == 0) F(0x300 + 60) = between(-1, 0);
    if (rnd() % 9 == 0) F(0x300 + 60) = 0.0f;
    if (rnd() % 9 == 0) F(0x300 + 60) = 0.0f, F(0x300 + 44) = between(-1, 1);
    I(b + 8) = rnd() % 12 ? n + in(0, 2) : n - 1;
    I(b + 12) = AT(0x400);
    I(b + 20) = in(0, 100); I(b + 24) = in(0, 100); I(b + 36) = in(300, 640); I(b + 40) = in(200, 480);
    I(b + 48) = AT(0x300);
    for (k = 56; k <= 64; k += 4) F(b + k) = (float)in(1, 65536);
    I(g + 340 + 28) = finish[rnd() % 7];
    I(g + 99 * 4) = AT(b);
    ARG(n); ARG(AT(0)); ARG(AT(b)); ARG(AT(g));
}

/* the memory routines: how many values come before the size, and what else there is */
static void fill(int most) { used = 0x400; ARG(rnd()); ARG(rnd() % 40 ? in(0, most) : 0x10000 * 0); ARG(AT(0x100 + in(0, 7))); }
static void fill24(int) { used = 0x400; ARG(rnd()); ARG(rnd()); ARG(rnd()); ARG(in(1, 60)); ARG(AT(0x100 + in(0, 7))); }
static void copy(int unit) { int d = in(0, 0x200); used = 0x400; ARG(in(0, 200) / unit); ARG(AT(rnd() % 3 ? 0x200 + d % 64 : d)); ARG(AT(rnd() % 3 ? 0x80 + in(0, 7) : in(0, 0x200))); }
static void fillRect(int) { used = 0x800; ARG(rnd()); ARG(in(4, 60)); ARG(in(1, 8)); ARG(in(0, 40)); ARG(AT(0x100 + in(0, 7))); }
static void fillRect24(int) { used = 0x1000; ARG(rnd()); ARG(rnd()); ARG(rnd()); ARG(in(1, 30)); ARG(in(1, 8)); ARG(in(0, 40)); ARG(AT(0x100 + in(0, 7))); }
static void copyRows(int) { used = 0x1000; ARG(in(4, 60)); ARG(in(1, 8)); ARG(in(0, 40)); ARG(in(0, 40)); ARG(AT(0x100 + in(0, 7))); ARG(AT(rnd() % 4 ? 0x900 + in(0, 7) : 0x100 + in(0, 90))); }

static int way(int across, int pitch) { static int s[] = { 1, -1 }; return s[rnd() & 1] * (rnd() & 1 ? across : pitch); }
static void runLine(int)
{
    int pitch = in(32, 128) * 2;
    used = 0x8000;
    *(int *)A_lineDoubleSteps = in(0, 12);
    *(int *)A_lineSparePixels = in(0, 3);
    *(int *)A_lineErrorLimit = in(-60, 60);
    *(int *)A_lineSteadyErrorStep = in(-40, 40);
    *(int *)A_lineMixedErrorStep = in(-40, 40);
    ARG(in(-80, 80)); ARG(way(2, pitch)); ARG(way(2, pitch)); ARG(rnd()); ARG(AT(0x3000)); ARG(AT(0x4800));
    if (rnd() % 3 == 0) *(int *)A_lineErrorLimit = args[0] + in(-1, 1);
}
static void straightLine(int) { used = 0x4000; ARG(in(rnd() % 9 ? 1 : -1, 40)); ARG(way(2, in(32, 128) * 2)); ARG(rnd()); ARG(AT(0x2000)); }

static void drawRecord(void)            /* what spans, sprites and lines share */
{
    int k, shift = in(4, 8);
    used = 0x16000;
    I(4) = rnd() % 5 ? in(16, 128) * 4 : 0x1000;
    I(8) = AT(0x2000); I(0x40) = AT(0xc000);
    I(0xc) = in(0, 2); I(0x10) = in(rnd() % 9 ? 1 : -1, 6);
    I(0x14) &= 0xffff;
    I(0x3c) = rnd() % 5 ? in(16, 128) * 4 : 0x1000;
    fixed(0x18, 24, 50); fixed(0x20, -4, 4);
    fixed(0x28, 24, 90); fixed(0x30, -4, 4);
    if (rnd() % 2) { I(0x5c + 4) = in(-90000, 90000); }
    for (k = 0; k < 3; k++) {
        fixed(0x8c + k * 16, 60, 190); fixed(0x94 + k * 16, -0.4, 0.4);
        fixed(0xbc + k * 16, 60, 190); fixed(0xc4 + k * 16, -8, 8);
    }
    B(0x10c) = shift; I(0x110) = (1 << shift) - 1; I(0x114) = 255;
    I(0x118) = TEXELS; I(0x11c) = PALETTE;
    I(0x124) = COLOURS + 0x400; I(0x128) = COLOURS + 0x1400; I(0x12c) = COLOURS + 0x2400;
    I(0x134) = AT(0x1000);
    for (k = 0; k < 0x400; k++) I(0x1000 + k * 4) = in(0, 1000);
    I(0x13c) = BLEND_IN; I(0x140) = BLEND_OUT;
    I(0x150) = UNPACK; I(0x154) = SHADES;
}
static void span(int sort)
{
    drawRecord();
    for (int k = 0x168; k < 0xd98; k += 4) I(k) &= 0xffff;
    I(0x14c) = rnd() % 4 ? *(u16 *)(TEXELS + (rnd() & 0x1fffe)) : 0;
    if (sort == 1) fixed(0x6c, 0, 255.9);               /* u says how much of the picture stays */
    ARG(AT(0));
}
static void spritePlace(void) { fixed(0x6c, 0, 60); fixed(0x7c, 0, 60); fixed(0x18, 0, 30); }
static void sprite(int)
{
    drawRecord(); spritePlace();
    ARG(in(rnd() % 9 ? 1 : -2, 40)); ARG(in(rnd() % 9 ? 1 : -2, 6)); ARG(in(0, 256)); ARG(AT(0));
}
static void scaledSprite(int)
{
    drawRecord(); spritePlace();
    ARG(in(rnd() % 9 ? 1 : -2, 40)); ARG(in(rnd() % 9 ? 1 : -2, 6)); ARG(AT(0x1000)); ARG(AT(0x1200)); ARG(AT(0));
}
static void spriteOffsets(int)
{
    drawRecord();
    ARG(in(-1, 60)); ARG(in(-1, 60)); ARG(AT(0x1000)); ARG(AT(0x1800)); ARG(AT(0));
}
static void texelOffsets(int) { drawRecord(); ARG(in(-1, 100)); ARG(AT(0x1000)); ARG(AT(0)); }
static void depthLine(int)
{
    int pitch, zPitch;
    drawRecord();
    I(4) = pitch = in(32, 128) * 2; I(0x3c) = zPitch = in(16, 64) * 4;
    I(8) = AT(0x2000 + 0x4800); I(0x40) = AT(0xc000 + 0x4800);
    I(0xc) = in(0, 5); I(0x1c) = in(0, 40);
    I(0xec) = in(rnd() % 9 ? 1 : -1, 30);
    I(0xf0) = way(2, pitch); I(0xf4) = way(2, pitch);
    I(0xfc) = way(4, zPitch); I(0x100) = way(4, zPitch);
    ARG(AT(0));
}

__int64 helpers[4] = { 3, 5, 7, 9 };      /* makes the linker take in the 64 bit helpers our code calls */
static void useHelpers(int n)
{
    helpers[0] *= helpers[1]; helpers[1] /= helpers[2]; helpers[2] %= helpers[3]; helpers[3] <<= n; helpers[0] >>= n;
    *(unsigned __int64 *)&helpers[1] >>= n;
}

struct Test { char *name; u32 at; void (*make)(int); int sort, returns, share; u32 ours; };
#define T(name, make, sort, returns, share) { #name, A_##name, make, sort, returns, share, 0 },
static Test tests[] = {
#include "tests.h"
    { 0 }
};
static int nan(u32 a) { return (a & 0x7fffffff) > 0x7f800000; }
static int skipped(int o, void (*make)(int), u32 a, u32 b)
{
    if (nan(a) && nan(b) && (make == matrices3 || make == matrixPoint || make == pointResult || make == finishVertex || make == modelVertices)) {
        return 1;                                       /* one that is not a number is as good as another */
    }
    /* where the span routines keep the stack pointer */
    return (make == span || make == sprite || make == scaledSprite) && o >= 0x158 && o < 0x15c;
}

static u8 before[ROOM], after[ROOM];
static int reach;                       /* how much of the memory this case looks at: what it uses, or now and then all */
static void keep(u8 *to, u8 *from)
{
    memcpy(to, from, reach);
    memcpy(to + ROOM - 64, from + ROOM - 64, 64);       /* the notes of the stand-ins */
}
static int alike(u8 *a, u8 *b) { return !memcmp(a, b, reach) && !memcmp(a + ROOM - 64, b + ROOM - 64, 64); }


static void fail(char *what, int c, u32 a, u32 b, int at)
{
    u32 k;
    printf("\n  case %d, numbers %d, control %03x: %s", c, kind, control, what);
    if (at >= 0) printf(" +0x%x", at);
    printf(": original %08x, ours %08x; arguments", a, b);
    for (k = 0; k < nargs; k++) printf(" %x", args[k]);
}

static void setUp(Test *t, int c)
{
    static u32 stale[ROOM / 4];
    int i;
    u32 *w;

    nargs = 0; self = 0x77777777; logAt = AT(ROOM - 64); allotted = 0;
    kind = "0001112234"[rnd() % 10] - '0';
    control = rnd() & 1 ? 0x27f : 0x07f;
    used = 0x100;
    if (!c || t->make != softTables) for (w = (u32 *)ARENA, i = 0; i < (t->make == softTables ? ROOM / 4 : 0x1000 / 4); i++) w[i] = rnd();
    if (!stale[1]) for (i = 0; i < ROOM / 4; i++) stale[i] = rnd();
    if (t->make != softTables) memcpy((void *)AT(0x1000), stale + rnd() % 0x8000, 0xa000);
    t->make(t->sort);
    if (used > 0x1000 && t->make != softTables) {       /* the buffers behind what make has set up */
        if (t->make == span || t->make == sprite || t->make == scaledSprite || t->make == depthLine) {
            memcpy((void *)AT(0x2000), stale + rnd() % 0x8000, used - 0x2000);
            if (rnd() & 1) {                            /* depths close to one another, often the same */
                I(0x60) = in(-1, 1); I(0x50) = in(-1, 1); I(0x144) = I(0x58);
                for (i = 0xc000; i < used; i += 4) I(i) = I(0x58) + I(i) % 3;
            }
        }
    }
}

int main(int argc, char **argv)
{
    FILE *f = fopen(argv[1], "rb");
    int cases = atoi(argv[2]), part = atoi(argv[3]), parts = atoi(argv[4]), n, i, bad = 0;
    u32 head[4], base = argc > 5 ? strtoul(argv[5], 0, 0) : 1;
    u8 *globals, *tablesKept;
    u32 k, dataAt = 0, dataSize = 0;

    if (!VirtualAlloc((void *)ARENA, ROOM, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE) ||
        !VirtualAlloc((void *)TABLES, TABLE_ROOM, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE)) { printf("no room\n"); return 2; }
    fread(head, 4, 4, f);                               /* pieces, pairs, data address, data size */
    for (k = 0; k < head[0]; k++) {
        u32 piece[3];                                   /* address, room, bytes */
        fread(piece, 4, 3, f);
        if (k && !VirtualAlloc((void *)piece[0], piece[1], MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE)) { printf("no room at %x\n", piece[0]); return 2; }
        if (!k) { fseek(f, 0x1000, SEEK_CUR); piece[0] += 0x1000; piece[2] -= 0x1000; }     /* reserved by an empty section */
        fread((void *)piece[0], 1, piece[2], f);
    }
    for (k = 0; k < head[1]; k++) {
        u32 pair[2];
        fread(pair, 4, 2, f);
        for (i = 0; tests[i].name; i++) if (tests[i].at == pair[0]) tests[i].ours = pair[1];
    }
    dataAt = head[2]; dataSize = head[3];
    fread(&markCount, 4, 1, f);
    marks = (u32 *)malloc(markCount * 16 + 1);
    fread(marks, 16, markCount, f);
    fclose(f);
    useHelpers(3);
    VirtualAlloc((void *)(LANDING & ~0xffff), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
    patch(LANDING, landed);
    patch(A_LogText, standLog); patch(A_AllocateClearedMemory, standAllocate); patch(A_AddSortTableEntry, standSort);

    for (k = 0; k < TABLE_ROOM; k += 4) *(u32 *)(TABLES + k) = rnd();
    for (k = 0; k < 0x20000; k += 3) *(u8 *)(TEXELS + k) = 0;
    for (k = 0; k < 0x10000; k++) ((u32 *)BLEND_IN)[k] &= 0xffff;
    for (k = 0; k < 256; k++) ((u32 *)PALETTE)[k] &= 0xffff;
    for (k = 0; k < 0x3000 / 4; k++) ((u32 *)COLOURS)[k] &= 0xffff;
    tablesKept = (u8 *)malloc(TABLE_ROOM); memcpy(tablesKept, (void *)TABLES, TABLE_ROOM);
    globals = (u8 *)malloc(dataSize);

    for (n = 0; tests[n].name; n++) {
        Test *t = &tests[n];
        int fails = 0, c, total, crashed = 0, byKind[5] = { 0, 0, 0, 0, 0 };
        if (n % parts != part) continue;
        if (!t->ours) { printf("%-34s no compiled code\n", t->name); bad++; continue; }
        printf("%s: ", t->name); fflush(stdout);
        seedA = base * 7919 + n * 104729 + 1;
        total = t->share ? t->share : cases;
        memcpy(globals, (void *)dataAt, dataSize);
        for (c = 0; c < total; c++) {
            int x, y, wrong = 0;
            u32 e[7];
            setUp(t, c);
            reach = c % 16 ? (used + 0xfff) & ~0xfff : ROOM;
            if (reach > ROOM) reach = ROOM;
            keep(before, (u8 *)ARENA);
            { u32 l = logAt, a = allotted;
              x = run(t->at);
              e[0] = rEax; e[1] = rEbx; e[2] = rEsi; e[3] = rEdi; e[4] = rEbp; e[5] = rEsp; e[6] = env[4];
              keep(after, (u8 *)ARENA); keep((u8 *)ARENA, before);
              logAt = l; allotted = a; }
            y = run(t->ours);
            if (x) crashed++;
            if (x != y) { wrong = 1; if (fails < 3) fail("stopped", c, x, y, -1); }
            else if (!x) {
                if (t->returns && rEax != e[0]) { wrong = 1; if (fails < 3) fail("result", c, e[0], rEax, -1); }
                /* Two of the original's routines lose registers of their caller: TransformModelVertices moves the stack
                   the wrong way after each call, RoundToNearest stores eight bytes where it has room for four. Their
                   callers keep nothing in them, and C++ has no word for it. */
                if (t->make == modelVertices || t->at == A_RoundToNearest) { e[1] = rEbx; e[2] = rEsi; e[3] = rEdi; }
                if (rEbx != e[1] || rEsi != e[2] || rEdi != e[3] || rEbp != e[4] || rEsp != e[5]) { wrong = 1; if (fails < 3) fail("saved registers", c, e[5], rEsp, -1); }
                if (env[4] != e[6]) { wrong = 1; if (fails < 3) fail("floating point stack", c, e[6], env[4], -1); }
                if (!alike((u8 *)ARENA, after)) {
                    int said = 0;
                    for (i = 0; i < ROOM; i = i + 4 == reach && reach < ROOM ? ROOM - 64 : i + 4) if (*(u32 *)(after + i) != *(u32 *)(ARENA + i) && !skipped(i, t->make, *(u32 *)(after + i), *(u32 *)(ARENA + i))) {
                        wrong = 1;
                        if (fails < 3 && said++ < 3) fail("memory", c, *(u32 *)(after + i), *(u32 *)(ARENA + i), i);
                    }
                }
            }
            keep((u8 *)ARENA, before);
            if (wrong) { fails++; byKind[kind]++; }
        }
        /* the five values of a line are set by its test and only read by the two routines, so they are left out */
        for (k = 0; k < dataSize; k += 4) {
            u32 at = dataAt + k;
            if (*(u32 *)(globals + k) != *(u32 *)at && at != A_lineDoubleSteps && at != A_lineSparePixels && at != A_lineErrorLimit &&
                at != A_lineSteadyErrorStep && at != A_lineMixedErrorStep) { printf("  a global was changed: %x\n", at); fails++; break; }
        }
        if (memcmp(tablesKept, (void *)TABLES, TABLE_ROOM)) { printf("  a table was changed\n"); fails++; memcpy((void *)TABLES, tablesKept, TABLE_ROOM); }
        printf("%s%-34s %s %d of %d cases differ", "\n", t->name, fails ? "DIFFERS" : "SAME   ", fails, total);
        if (fails) printf(" (by numbers: %d %d %d %d %d)", byKind[0], byKind[1], byKind[2], byKind[3], byKind[4]);
        if (crashed) printf(", %d stop the original", crashed);
        printf("\n");
        fflush(stdout);
        for (k = 0; k < markCount; k++) {
            u32 *m = marks + k * 4;
            if (m[0] != t->at) continue;
            for (c = 0; c < total; c++) {
                setUp(t, c);
                if (m[3]) {
                    u32 l = logAt, result;
                    int x;
                    reach = (used + 0xfff) & ~0xfff;
                    if (reach > ROOM) reach = ROOM;
                    keep(before, (u8 *)ARENA);
                    x = run(t->at);
                    result = rEax;
                    keep(after, (u8 *)ARENA); keep((u8 *)ARENA, before);
                    logAt = l;
                    if (run(m[2]) != x) break;
                    if (t->returns && rEax != result || !alike((u8 *)ARENA, after)) {
                        for (i = 0; i < reach && (*(u32 *)(after + i) == *(u32 *)(ARENA + i) || skipped(i, t->make, 0, 0)); i += 4) ;
                        if (i < reach || t->returns && rEax != result || memcmp(after + ROOM - 64, (void *)AT(ROOM - 64), 64)) break;
                    }
                } else {
                    run(m[2]);
                    if (rEax == LANDING) break;
                }
            }
            if (c == total) printf("%s %s +0x%x\n", m[3] ? "NOT NOTICED" : "NOT REACHED", t->name, m[1]);
        }
        fflush(stdout);
        if (fails) bad++;
    }
    return bad != 0;
}
