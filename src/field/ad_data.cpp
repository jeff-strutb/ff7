/* src/field/ad_data.cpp -- field background tile/sprite builder.
 *
 * Module: C:\FF7\field\src\ad_data.cpp (from the __FILE__ map: this function's tracking-allocator
 * calls pass that path string; nearest anchor 482 B away -- see docs/MEMORY.md).
 * Original: ff7.exe 1.00, VC5 SP3 /Od. Verified by tools/match_sweep.py.
 */
#include "ff7_types.h"
#include "field_globals.h"
#include "field_fns.h"

#define AD_FILE "C:\\FF7\\field\\src\\ad_data.cpp"

/* one destination tile record is 0x105c bytes; g_cf1320[id] is a resource pointer whose
   +4 field is the 0x100-stride pixel plane. */
#define REC(id) (*(int *)(g_cf + 0x1320 + (id) * 4))
#define BI ((unsigned short)ai - (int)CF(s16, 0xa84))
#define DI ((unsigned short)ai - (int)CF(s16, 0xad4))

/* WHAT IT DOES: rebuild the field background tile layers from the loaded map data. Allocates
 * per-layer tile-record buffers, walks each source tile, decodes its page/UV via the shared
 * lookup helpers, computes its destination rect, and blits 4bpp/8bpp/direct pixels into the
 * layer plane; applies per-scene special-case fixups keyed on the scene id. Returns 1 on the
 * trivial / allocation-failure / empty-layer exits and the built result otherwise. No args;
 * all state is the field globals at 0xcf0000. */
/* @implements 0x00623C98 ff7 BuildFieldTiles */
int BuildFieldTiles(void)
{
    int ai;          /* outer tile index */
    int ri;          /* source rec index */
    int mode;        /* tile format 0/1/2 (local_30) */
    int fmt2;        /* local_c0 = copy of mode-ish */
    int flip;        /* local_60 */
    unsigned short sw;   /* local_28 source width base */
    unsigned short dw;   /* local_98 */
    unsigned short pid;  /* local_94 page id */
    int pix;         /* local_a4 dst plane */
    unsigned short sy;   /* local_80 */
    unsigned short dx;   /* local_90 */
    unsigned short sx;   /* local_88 */
    tagRECT rect;    /* local_4c */
    short pos0[2];   /* local_78 */
    short pos1[2];   /* local_7c */
    short depth;     /* local_9c */
    int srcA, srcB;  /* local_68 local_ac tile pixel sources */
    int src2;        /* local_64 */
    int src4;        /* local_84 */
    int p50;         /* local_50 */
    int minY;        /* not a local; via cf0ad8 */
    int accB, accBc, acc6c, acc54, acc34, acc10; /* running x accumulators b8 bc 6c 54 34 10 */
    unsigned short trkB, trk38, trk18, trk24;    /* page-id trackers b4 38 18 24 */
    short hdr3c, hdr70; unsigned short hdr5c, hdr58;  /* 3c 70 5c 58 */
    unsigned short u14;  /* local_14 */
    short a0;        /* local_a0 special index */
    int t8, tc, t8c; /* local_8 local_c local_8c */
    int r;           /* return uVar8 */
    int t;           /* iVar9 scratch */
    unsigned short q, dwc; /* uVar4/uVar3, uVar12 scratch */
    unsigned short sv;     /* uVar5 */
    short sh;        /* sVar6 */

    ai = 0; ri = 0; mode = 0; fmt2 = 0; flip = 0; sw = 0; dw = 0; pid = 0;
    pix = 0; sy = 0; dx = 0; sx = 0; depth = 0; srcA = 0; srcB = 0; src2 = 0;
    src4 = 0; p50 = 0; accB = 0; accBc = 0; acc6c = 0; acc54 = 0; acc34 = 0;
    acc10 = 0; trkB = 0; trk38 = 0; trk18 = 0; trk24 = 0; hdr3c = 0; hdr70 = 0;
    hdr5c = 0; hdr58 = 0; u14 = 0; a0 = 0; t8 = 0; tc = 0; t8c = 0;
    (void)minY; (void)t; (void)q; (void)dwc; (void)sv; (void)sh;

    if (CF(int, 0x1474) != 0)
        return 1;
    if (CF(s16, 0xacc) < 1)
        return 0;

    p50 = (unsigned short)CF(u16, 0x16fe);
    srcA = CF(int, 0xbc4);
    src2 = CF(int, 0xbc4);
    if (CF(int, 0xbf8) != 0)
        src4 = CF(int, 0xbf4);
    CF(s16, 0x1508) = (*(s16 *)(CFP(0xb04) + 0x10) - *(s16 *)(CFP(0xb04) + 0xc)) + 0x10;
    CF(s16, 0x150a) = (*(s16 *)(CFP(0xb04) + 0x12) - *(s16 *)(CFP(0xb04) + 0xe)) + 0x10;
    CF(s16, 0x1500) = *(s16 *)(CFP(0xb04) + 0xc);
    CF(s16, 0x1502) = *(s16 *)(CFP(0xb04) + 0xe);
    CF(s16, 0x1520) = CF(s16, 0x16fe);
    CF(s16, 0x1522) = CF(s16, 0x16fc);
    CF(s16, 0x150c) = CF(s16, 0xa84);
    hdr70 = CF(s16, 0x150a);   /* local_b0 = cf150a; reuse hdr slot temporarily */
    /* NOTE: frame not yet fitted; structural first. */
    CFP(0x1504) = FUN_0065f871((u32)(unsigned short)CF(s16, 0xa84) * 0x105c, AD_FILE, 0x646);
    CFP(0xaa8) = FUN_0065f871((u32)CF(s16, 0x150c) << 2, AD_FILE, 0x648);

    ri = 0;
    ai = 0;
    while ((int)(unsigned short)ai < (int)CF(s16, 0xa84)) {
        *(s16 *)(CFP(0x1504) + (unsigned short)ai * 0x105c) = *(s16 *)(CFP(0xabc) + 8 + (unsigned short)ai * 0x10);
        *(s16 *)(CFP(0x1504) + 2 + (unsigned short)ai * 0x105c) = *(s16 *)(CFP(0xabc) + 10 + (unsigned short)ai * 0x10);
        if (*(s16 *)(CFP(0x1504) + 2 + (unsigned short)ai * 0x105c) < CF(int, 0xad8))
            CF(int, 0xad8) = *(s16 *)(CFP(0x1504) + 2 + (unsigned short)ai * 0x105c);
        t = CFP(0x1504) + 0x30 + (unsigned short)ai * 0x105c;
        FUN_006499da(*(s16 *)(CFP(0xabc) + 0xe + (unsigned short)ai * 0x10), t);
        *(s16 *)(CFP(0x1504) + 0x32 + (unsigned short)ai * 0x105c) = 0xfff;
        if ((u32)*(u16 *)(CFP(0xac8) + 4 + (unsigned short)ri * 0x18) + (u32)*(u16 *)(CFP(0xac8) + 2 + (unsigned short)ri * 0x18) <= (unsigned short)ai)
            ri = (unsigned short)ri + 1;
        FUN_0064996a(*(s16 *)(CFP(0xac8) + (unsigned short)ri * 0x18), &mode, pos0, pos1, &fmt2);
        if (pos1[0] == 0x100) {
            if (mode == 0) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 4;
            else if (mode == 1) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 2;
            else if (mode == 2) pos0[0] = (pos0[0] + -0x400) - CF(s16, 0xbfc);
            flip = 1;
            depth = CF(s16, 0xbfe);
        } else {
            if (mode == 0) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 4;
            else if (mode == 1) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 2;
            else if (mode == 2) pos0[0] = pos0[0] - CF(s16, 0xbcc);
            flip = 0;
            depth = CF(s16, 0xbce);
        }
        depth = pos1[0] - depth;
        if (mode == 0) {
            SetRect(&rect,
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10)) / 2,
                    (int)depth + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10),
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10)) / 2 + 8,
                    depth + 0x10 + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10));
        } else {
            SetRect(&rect,
                    (int)pos0[0] + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10),
                    (int)depth + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10),
                    pos0[0] + 0x10 + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10),
                    depth + 0x10 + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10));
        }
        if (mode == 2) {
            q = (unsigned short)(accB / 0x100);
            if ((u32)q != (unsigned short)trkB) trkB = q;
            sh = (short)((accB % 0x100) % 0x10) * 0x10;
            dwc = (unsigned short)((accB % 0x100) / 0x10);
            sv = (unsigned short)((dwc & 0xffff) << 4);
            q = q + 0x1a;
            accB = accB + 1;
        } else {
            q = (unsigned short)(accBc / 0x100);
            if ((u32)q != (unsigned short)trk38) trk38 = q;  /* local_38 */
            sh = (short)((accBc % 0x100) % 0x10) * 0x10;
            dwc = (unsigned short)((accBc % 0x100) / 0x10);
            sv = (unsigned short)((dwc & 0xffff) << 4);
            accBc = accBc + 1;
        }
        dw = (unsigned short)sh;
        u14 = dwc;
        pid = q;
        sw = sv;
        *(int *)(REC(q) + 0xc) = 1;
        *(s16 *)(REC(q) + 0x18) = 0;
        *(u16 *)(CFP(0x1504) + 0xc + (unsigned short)ai * 0x105c) = dw;
        *(u16 *)(CFP(0x1504) + 0xe + (unsigned short)ai * 0x105c) = sw;
        *(float *)(CFP(0x1504) + 0x10 + (unsigned short)ai * 0x105c) = (float)dw / 256.0f;
        *(float *)(CFP(0x1504) + 0x14 + (unsigned short)ai * 0x105c) = (float)sw / 256.0f;
        *(u16 *)(CFP(0x1504) + 0x1056 + (unsigned short)ai * 0x105c) = q;
        *(s16 *)(CFP(0x1504) + 0x105a + (unsigned short)ai * 0x105c) = (s16)mode;
        pix = *(int *)(REC(pid) + 4);
        if (mode == 0) {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x10)) {
                if (flip == 0) {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf,
                                         *(s16 *)(CFP(0x1504) + 0x30 + (unsigned short)ai * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x1504) + 0x30 + (unsigned short)ai * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                } else {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf,
                                         *(s16 *)(CFP(0x1504) + 0x30 + (unsigned short)ai * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x1504) + 0x30 + (unsigned short)ai * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        } else {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x10)) {
                if (flip == 0) {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10) && (int)(unsigned short)sx < rect.right) {
                        if (mode == 1) {
                            *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xbd0) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0))),
                                             *(s16 *)(CFP(0x1504) + 0x30 + (unsigned short)ai * 0x105c));
                        } else {
                            t = (int)((u32)CF(u16, 0xbd0) * ((rect.top + (unsigned short)sy) - (unsigned short)sw)) / 2 + (unsigned short)sx;
                            sv = FUN_00646bb0(*(s16 *)(src2 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        }
                        dx = (unsigned short)dx + 1; sx = (unsigned short)sx + 1;
                    }
                } else {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10) && (int)(unsigned short)sx < rect.right) {
                        if (mode == 1) {
                            *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xc00) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00))),
                                             *(s16 *)(CFP(0x1504) + 0x30 + (unsigned short)ai * 0x105c));
                        } else if (src4 != 0) {
                            t = (int)(((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) / 2 + (unsigned short)sx;
                            sv = FUN_00646bb0(*(s16 *)(src4 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        }
                        dx = (unsigned short)dx + 1; sx = (unsigned short)sx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        }
        ai = (unsigned short)ai + 1;
    }
    FUN_00623a2a(CFP(0xaa8), CF(s16, 0x150c), CFP(0x1504), CF(u16, 0x16f8));
    CF(int, 0x1524) = 1;
    if (CF(u16, 0xb18) == 0xd2 || CF(u16, 0xb18) == 0x1fb) CF(s16, 0x150c) = CF(s16, 0x150c) - 1;
    if (CF(u16, 0xb18) == 0x174) CF(s16, 0x150c) = CF(s16, 0x150c) - 2;
    if (CF(u16, 0xb18) == 0x20d) *(s16 *)(CFP(0x1504) + 0x2800f8) = 10000;
    if (CF(u16, 0xb18) == 0x2ec) CF(s16, 0x150c) = CF(s16, 0x150c) - 4;
    if (CF(u16, 0xb18) == 0x112) *(s16 *)(CFP(0x1504) + 0x1eac80) = 10000;
    if (CF(u16, 0xb18) == 0xe6) {
        *(s16 *)(CFP(0x1504) + 0x28e600) = 10000;
        *(s16 *)(CFP(0x1504) + 0x28f65c) = 10000;
    }
    if (CF(u16, 0xb18) == 0x25b) {
        *(s16 *)(CFP(0x1504) + 0x86f70) = 10000;
        *(s16 *)(CFP(0x1504) + 0xa6a94) = 10000;
        *(s16 *)(CFP(0x1504) + 0xf97b0) = 10000;
        *(s16 *)(CFP(0x1504) + 0xfa80c) = 10000;
    }
    CF(s16, 0x14a8) = 0x280;
    CF(s16, 0x14aa) = 0x1e0;
    CF(s16, 0x14ac) = CF(s16, 0xacc) - CF(s16, 0xa84);
    CF(s16, 0x14b8) = (s16)trk38;
    CF(s16, 0x14c0) = (short)trkB + 0x1a;
    CF(s16, 0x14bc) = 0xf;
    CF(s16, 0x14c4) = 0x21;
    CFP(0x14b0) = FUN_0065f871((u32)(unsigned short)CF(s16, 0x14ac) * 0x105c, AD_FILE, 0x708);
    CFP(0xaac) = FUN_0065f871((u32)CF(s16, 0x14ac) << 2, AD_FILE, 0x709);
    CFP(0xb10) = FUN_0065f871((u32)CF(s16, 0x14ac) << 2, AD_FILE, 0x70b);
    if (CFP(0x14b0) == 0) return 0;
    if (CFP(0xb10) == 0) return 0;

    /* ---- Block B (dst cf14b0, 16x16, index ai-count1) ---- */
    dw = 0; sw = 0;
    CF(s16, 0xb1c) = (short)ri;
    ai = CF(s16, 0xa84);
    while ((int)(unsigned short)ai < (int)CF(s16, 0xacc)) {
        *(s16 *)(CFP(0x14b0) + BI * 0x105c) = *(s16 *)(CFP(0xabc) + 8 + (unsigned short)ai * 0x10);
        *(s16 *)(CFP(0x14b0) + 2 + BI * 0x105c) = *(s16 *)(CFP(0xabc) + 10 + (unsigned short)ai * 0x10);
        t = CFP(0x14b0) + 0x30 + BI * 0x105c;
        FUN_006499da(*(s16 *)(CFP(0xabc) + 0xe + (unsigned short)ai * 0x10), t);
        FUN_006499f5(CFP(0x14b0) + 0x32 + BI * 0x105c,
                     *(u8 *)(CFP(0xabc) + 4 + (unsigned short)ai * 0x10),
                     *(u8 *)(CFP(0xabc) + 5 + (unsigned short)ai * 0x10));
        *(float *)(CFP(0x14b0) + 4 + BI * 0x105c) =
            FUN_00623b7f(g_cf + 0xa88, *(s16 *)(CFP(0x14b0) + 0x32 + BI * 0x105c),
                         *(s16 *)(CFP(0xabc) + 8 + (unsigned short)ai * 0x10) * 2 + 0x140,
                         *(s16 *)(CFP(0xabc) + 10 + (unsigned short)ai * 0x10) * 2 + 0xf0);
        *(u8 *)(CFP(0x14b0) + 0x34 + BI * 0x105c) = *(u8 *)(CFP(0xac4) + (unsigned short)ai * 2) & 0x3f;
        *(u8 *)(CFP(0x14b0) + 0x35 + BI * 0x105c) = *(u8 *)(CFP(0xac4) + 1 + (unsigned short)ai * 2);
        *(int *)(CFP(0x14b0) + 0x1040 + BI * 0x105c) = 1;
        if ((*(u8 *)(CFP(0xac4) + (unsigned short)ai * 2) & 0x80) == 0)
            *(int *)(CFP(0x14b0) + 0x103c + BI * 0x105c) = 0;
        else
            *(int *)(CFP(0x14b0) + 0x103c + BI * 0x105c) = 1;
        *(s16 *)(CFP(0x14b0) + 0x2c + BI * 0x105c) = 0x10;
        *(s16 *)(CFP(0x14b0) + 0x2e + BI * 0x105c) = 0x10;
        *(int *)(CFP(0x14b0) + 0x104c + BI * 0x105c) = 0;
        if ((u32)*(u16 *)(CFP(0xac8) + 4 + (unsigned short)ri * 0x18) + (u32)*(u16 *)(CFP(0xac8) + 2 + (unsigned short)ri * 0x18) <= (unsigned short)ai)
            ri = (unsigned short)ri + 1;
        FUN_0064996a(*(s16 *)(CFP(0xac8) + (unsigned short)ri * 0x18), &mode, pos0, pos1, &fmt2);
        if (pos1[0] == 0x100) {
            if (mode == 0) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 4;
            else if (mode == 1) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 2;
            else if (mode == 2) pos0[0] = (pos0[0] + -0x400) - CF(s16, 0xbfc);
            flip = 1; depth = CF(s16, 0xbfe);
        } else {
            if (mode == 0) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 4;
            else if (mode == 1) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 2;
            else if (mode == 2) pos0[0] = pos0[0] - CF(s16, 0xbcc);
            flip = 0; depth = CF(s16, 0xbce);
        }
        depth = pos1[0] - depth;
        if (mode == 0) {
            SetRect(&rect,
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10)) / 2,
                    (int)depth + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10),
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10)) / 2 + 8,
                    depth + 0x10 + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10));
        } else {
            SetRect(&rect,
                    (int)pos0[0] + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10),
                    (int)depth + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10),
                    pos0[0] + 0x10 + (u32)*(u8 *)(CFP(0xabc) + 0xc + (unsigned short)ai * 0x10),
                    depth + 0x10 + (u32)*(u8 *)(CFP(0xabc) + 0xd + (unsigned short)ai * 0x10));
        }
        *(s16 *)(CFP(0x14b0) + 0x105a + BI * 0x105c) = (s16)mode;
        *(int *)(CFP(0x14b0) + 0x1c + BI * 0x105c) = rect.left;
        *(int *)(CFP(0x14b0) + 0x20 + BI * 0x105c) = rect.top;
        *(int *)(CFP(0x14b0) + 0x24 + BI * 0x105c) = rect.right;
        *(int *)(CFP(0x14b0) + 0x28 + BI * 0x105c) = rect.bottom;
        *(int *)(CFP(0x14b0) + 0x1050 + BI * 0x105c) = flip;
        *(s16 *)(CFP(0x14b0) + 0x1054 + BI * 0x105c) = (s16)fmt2;
        if (fmt2 == 2) {
            *(s16 *)(CFP(0x14b0) + 0x1054 + BI * 0x105c) = 0;
            *(u16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c) = CF(u16, 0x16f8) + 1;
        }
        if (mode == 2) {
            if (*(int *)(CFP(0x14b0) + 0x103c + BI * 0x105c) == 0) {
                q = (unsigned short)(accB / 0x100);
                if ((u32)q != (unsigned short)trkB) trkB = q;
                u14 = (unsigned short)((accB % 0x100) / 0x10);
                sw = (unsigned short)((u14 & 0xffff) << 4);
                dw = (unsigned short)(((accB % 0x100) % 0x10) * 0x10);
                *(u16 *)(CFP(0x14b0) + 0xc + BI * 0x105c) = dw;
                *(u16 *)(CFP(0x14b0) + 0xe + BI * 0x105c) = sw;
                *(float *)(CFP(0x14b0) + 0x10 + BI * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x14b0) + 0x14 + BI * 0x105c) = (float)sw / 256.0f;
                pid = q + 0x1a;
                *(u16 *)(CFP(0x14b0) + 0x1056 + BI * 0x105c) = q + 0x1a;
                accB = accB + 1;
            } else if (*(s16 *)(CFP(0x14b0) + 0x1054 + BI * 0x105c) == 0) {
                q = (unsigned short)(acc6c / 0x100);
                u14 = (unsigned short)((acc6c % 0x100) / 0x10);
                sw = (unsigned short)((u14 & 0xffff) << 4);
                dw = (unsigned short)(((acc6c % 0x100) % 0x10) * 0x10);
                *(u16 *)(CFP(0x14b0) + 0x18 + BI * 0x105c) = dw;
                *(u16 *)(CFP(0x14b0) + 0x1a + BI * 0x105c) = sw;
                *(float *)(CFP(0x14b0) + 0x10 + BI * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x14b0) + 0x14 + BI * 0x105c) = (float)sw / 256.0f;
                pid = q + 0x28;
                *(u16 *)(CFP(0x14b0) + 0x1058 + BI * 0x105c) = q + 0x28;
                acc6c = acc6c + 1;
            } else {
                q = (unsigned short)(acc34 >> 8);
                pid = (unsigned short)((pid & 0xffff00) | (q & 0xff)); /* local_94 low byte */
                if ((q & 0xff) != (unsigned short)trk18) trk18 = (short)pid;
                u14 = (unsigned short)(((acc34 & 0xffff) % 0x100) / 0x10);
                sw = (unsigned short)((u14 & 0xffff) << 4);
                dw = (unsigned short)(((acc34 & 0xffff) % 0x100) % 0x10 * 0x10);
                *(u16 *)(CFP(0x14b0) + 0x18 + BI * 0x105c) = dw;
                *(u16 *)(CFP(0x14b0) + 0x1a + BI * 0x105c) = sw;
                *(float *)(CFP(0x14b0) + 0x10 + BI * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x14b0) + 0x14 + BI * 0x105c) = (float)sw / 256.0f;
                sh = (short)pid + 0x21; pid = sh;
                *(s16 *)(CFP(0x14b0) + 0x1058 + BI * 0x105c) = sh;
                acc34 = (unsigned short)acc34 + 1;
            }
        } else if (*(int *)(CFP(0x14b0) + 0x103c + BI * 0x105c) == 0) {
            q = (unsigned short)(accBc / 0x100);
            pid = q;
            u14 = (unsigned short)((accBc % 0x100) / 0x10);
            sw = (unsigned short)((u14 & 0xffff) << 4);
            dw = (unsigned short)(((accBc % 0x100) % 0x10) * 0x10);
            *(u16 *)(CFP(0x14b0) + 0xc + BI * 0x105c) = dw;
            *(u16 *)(CFP(0x14b0) + 0xe + BI * 0x105c) = sw;
            *(float *)(CFP(0x14b0) + 0x10 + BI * 0x105c) = (float)dw / 256.0f;
            *(float *)(CFP(0x14b0) + 0x14 + BI * 0x105c) = (float)sw / 256.0f;
            *(u16 *)(CFP(0x14b0) + 0x1056 + BI * 0x105c) = q;
            if ((u32)q != (unsigned short)trk38) trk38 = q;
            accBc = accBc + 1;
        } else if (*(s16 *)(CFP(0x14b0) + 0x1054 + BI * 0x105c) == 0) {
            q = (unsigned short)(acc54 / 0x100);
            u14 = (unsigned short)((acc54 % 0x100) / 0x10);
            sw = (unsigned short)((u14 & 0xffff) << 4);
            dw = (unsigned short)(((acc54 % 0x100) % 0x10) * 0x10);
            *(u16 *)(CFP(0x14b0) + 0x18 + BI * 0x105c) = dw;
            *(u16 *)(CFP(0x14b0) + 0x1a + BI * 0x105c) = sw;
            *(float *)(CFP(0x14b0) + 0x10 + BI * 0x105c) = (float)dw / 256.0f;
            *(float *)(CFP(0x14b0) + 0x14 + BI * 0x105c) = (float)sw / 256.0f;
            pid = q + 0x18;
            *(u16 *)(CFP(0x14b0) + 0x1058 + BI * 0x105c) = q + 0x18;
            acc54 = acc54 + 1;
        } else {
            q = (unsigned short)(acc10 >> 8);
            pid = (unsigned short)((pid & 0xffff00) | (q & 0xff));
            if ((q & 0xff) != (unsigned short)trk24) trk24 = (short)pid;
            u14 = (unsigned short)(((acc10 & 0xffff) % 0x100) / 0x10);
            sw = (unsigned short)((u14 & 0xffff) << 4);
            dw = (unsigned short)(((acc10 & 0xffff) % 0x100) % 0x10 * 0x10);
            *(u16 *)(CFP(0x14b0) + 0x18 + BI * 0x105c) = dw;
            *(u16 *)(CFP(0x14b0) + 0x1a + BI * 0x105c) = sw;
            *(float *)(CFP(0x14b0) + 0x10 + BI * 0x105c) = (float)dw / 256.0f;
            *(float *)(CFP(0x14b0) + 0x14 + BI * 0x105c) = (float)sw / 256.0f;
            sh = (short)pid + 0xf; pid = sh;
            *(s16 *)(CFP(0x14b0) + 0x1058 + BI * 0x105c) = sh;
            acc10 = (unsigned short)acc10 + 1;
        }
        *(int *)(REC(pid) + 0xc) = 1;
        *(s16 *)(REC(pid) + 0x18) = 0;
        t8c = 0;
        pix = *(int *)(REC(pid) + 4);
        if (mode == 0) {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x10)) {
                if (flip == 0) {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf,
                                         *(s16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                } else {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf,
                                         *(s16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        } else {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x10)) {
                if (flip == 0) {
                    sx = (unsigned short)rect.left; dx = dw;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10)) {
                        int lim = (rect.right < (int)(u32)CF(u16, 0xbd0)) ? rect.right : (int)(u32)CF(u16, 0xbd0);
                        if (lim <= (int)(unsigned short)sx) break;
                        if (mode == 1) {
                            *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xbd0) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0))),
                                             *(s16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c));
                        } else {
                            t = (int)((u32)CF(u16, 0xbd0) * ((rect.top + (unsigned short)sy) - (unsigned short)sw)) / 2 + (unsigned short)sx;
                            sv = FUN_00646bb0(*(s16 *)(src2 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        }
                        sx = (unsigned short)sx + 1; dx = (unsigned short)dx + 1;
                    }
                } else {
                    sx = (unsigned short)rect.left; dx = dw;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x10)) {
                        int lim = (rect.right < (int)(u32)CF(u16, 0xc00)) ? rect.right : (int)(u32)CF(u16, 0xc00);
                        if (lim <= (int)(unsigned short)sx) break;
                        if (mode == 1) {
                            *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xc00) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00))),
                                             *(s16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c));
                        } else if (src4 != 0) {
                            t = (int)(((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) / 2 + (unsigned short)sx;
                            sv = FUN_00646bb0(*(s16 *)(src4 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        }
                        sx = (unsigned short)sx + 1; dx = (unsigned short)dx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        }
        if (CF(u16, 0xb18) == 0x8b && *(int *)(CFP(0x14b0) + 0x103c + BI * 0x105c) != 0 &&
            0.999f < *(float *)(CFP(0x14b0) + 4 + BI * 0x105c))
            *(float *)(CFP(0x14b0) + 4 + BI * 0x105c) = *(float *)(CFP(0x14b0) + 4 + BI * 0x105c) + 0.0002f;
        if (CF(u16, 0xb18) == 0x1ac && 0.993f < *(float *)(CFP(0x14b0) + 4 + BI * 0x105c) &&
            *(float *)(CFP(0x14b0) + 4 + BI * 0x105c) < 0.994f)
            *(int *)(CFP(0x14b0) + 4 + BI * 0x105c) = 0x3f7e48e9;
        if (0.9997f <= *(float *)(CFP(0x14b0) + 4 + BI * 0x105c))
            *(float *)(CFP(0x14b0) + 4 + BI * 0x105c) = *(float *)(CFP(0x14b0) + 4 + BI * 0x105c) - 0.0004f;
        if (CF(u16, 0xb18) == 0xae) {
            if (*(s16 *)(CFP(0x14b0) + 0x32 + BI * 0x105c) == 0xffc)
                *(int *)(CFP(0x14b0) + 4 + BI * 0x105c) = 0x3f7f9097;
            if (*(s16 *)(CFP(0x14b0) + 0x32 + BI * 0x105c) == 0xffe)
                *(int *)(CFP(0x14b0) + 4 + BI * 0x105c) = 0x3f7fb7e9;
        }
        if (CF(u16, 0xb18) == 0x2e6 && (u32)*(u16 *)(CFP(0x14b0) + 0x30 + BI * 0x105c) == CF(u16, 0x16f8) + 1)
            *(s16 *)(CFP(0x14b0) + BI * 0x105c) = 10000;
        ai = (unsigned short)ai + 1;
    }
    if (CF(u16, 0xb18) == 0x1a9) {
        a0 = 0x124;
        while ((unsigned short)a0 < 0x12f) {
            *(float *)(CFP(0x14b0) + 4 + (unsigned short)a0 * 0x105c) =
                *(float *)(CFP(0x14b0) + 4 + (unsigned short)a0 * 0x105c) - 0.01f;
            a0 = (unsigned short)a0 + 1;
        }
    }
    if (CF(u16, 0xb18) == 0x11f) {
        *(int *)(CFP(0x14b0) + 0x42760) = 0x3f7851ec;
        *(int *)(CFP(0x14b0) + 0x25d50) = 0x3f7851ec;
        *(int *)(CFP(0x14b0) + 0x24cf4) = 0x3f7851ec;
        *(int *)(CFP(0x14b0) + 0x23c98) = 0x3f7851ec;
    }
    if (CF(u16, 0xb18) == 0x94) {
        *(int *)(CFP(0x14b0) + 0xf0478) = 0x3f63d70a;
        *(int *)(CFP(0x14b0) + 0xd5b20) = 0x3f63d70a;
    }
    if (CF(u16, 0xb18) == 0x2f5) {
        *(float *)(CFP(0x14b0) + 0x136d44) = *(float *)(CFP(0x14b0) + 0x136d44) + 0.005f;
        *(float *)(CFP(0x14b0) + 0xf2530) = *(float *)(CFP(0x14b0) + 0xf2530) + 0.005f;
        *(float *)(CFP(0x14b0) + 0xf14d4) = *(float *)(CFP(0x14b0) + 0xf14d4) + 0.005f;
    }
    CF(int, 0x14b4) = 1;
    FUN_00642c74();
    FUN_00623a2a(CFP(0xaac), CF(s16, 0x14ac), CFP(0x14b0), CF(u16, 0x16f8));
    CF(s16, 0x14ba) = (short)trk38 + 1;
    CF(s16, 0x14c2) = (short)trkB + 0x1b;
    CF(s16, 0x14be) = (short)trk24 + 0x10;
    CF(s16, 0x14c6) = (short)trk18 + 0x22;
    hdr3c = (short)trk38 + 1;
    hdr5c = (short)trk24 + 0x10;
    hdr70 = (short)trkB + 0x1b;
    hdr58 = (short)trk18 + 0x22;
    if (CF(s16, 0xad0) < 1) return 1;

    /* ---- Block C (dst cf14dc, 32x32, index ai) ---- */
    CF(s16, 0x14d8) = CF(s16, 0xad4);
    CFP(0x14dc) = FUN_0065f871((u32)(unsigned short)CF(s16, 0xad4) * 0x105c, AD_FILE, 0x877);
    CFP(0xab4) = FUN_0065f871((u32)CF(s16, 0x14d8) << 2, AD_FILE, 0x878);
    CF(s16, 0x14d4) = 0x280;
    CF(s16, 0x14d6) = 0x1e0;
    CF(s16, 0x14d0) = CF(s16, 0x1500);
    CF(s16, 0x14d2) = CF(s16, 0x1502);
    ri = CF(s16, 0xb20);
    acc10 = 0; acc34 = 0; accBc = 0; accB = 0;
    ai = 0;
    while ((int)(unsigned short)ai < (int)CF(s16, 0xad4)) {
        int u10, rem, u12;
        *(s16 *)(CFP(0x14dc) + 0x1058 + (unsigned short)ai * 0x105c) = 0;
        *(s16 *)(CFP(0x14dc) + (unsigned short)ai * 0x105c) = *(s16 *)(CFP(0xac0) + 8 + (unsigned short)ai * 0x14);
        *(s16 *)(CFP(0x14dc) + 2 + (unsigned short)ai * 0x105c) = *(s16 *)(CFP(0xac0) + 10 + (unsigned short)ai * 0x14);
        t = CFP(0x14dc) + 0x30 + (unsigned short)ai * 0x105c;
        FUN_006499da(*(s16 *)(CFP(0xac0) + 0xe + (unsigned short)ai * 0x14), t);
        *(s16 *)(CFP(0x14dc) + 0x32 + (unsigned short)ai * 0x105c) = 0x1000;
        if ((u32)*(u16 *)(CFP(0xac8) + 4 + (unsigned short)ri * 0x18) + (u32)*(u16 *)(CFP(0xac8) + 2 + (unsigned short)ri * 0x18) <= (unsigned short)ai)
            ri = (unsigned short)ri + 1;
        FUN_0064996a(*(s16 *)(CFP(0xac8) + (unsigned short)ri * 0x18), &mode, pos0, pos1, &fmt2);
        *(s16 *)(CFP(0x14dc) + 0x105a + (unsigned short)ai * 0x105c) = (s16)mode;
        *(s16 *)(CFP(0x14dc) + 0x1054 + (unsigned short)ai * 0x105c) = (s16)fmt2;
        if (pos1[0] == 0x100) {
            if (mode == 0) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 4;
            else if (mode == 1) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 2;
            else if (mode == 2) pos0[0] = (pos0[0] + -0x400) - CF(s16, 0xbfc);
            flip = 1; depth = CF(s16, 0xbfe);
        } else {
            if (mode == 0) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 4;
            else if (mode == 1) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 2;
            else if (mode == 2) pos0[0] = pos0[0] - CF(s16, 0xbcc);
            flip = 0; depth = CF(s16, 0xbce);
        }
        depth = pos1[0] - depth;
        *(u8 *)(CFP(0x14dc) + 0x34 + (unsigned short)ai * 0x105c) = *(u8 *)(CFP(0xac4) + ((unsigned short)ai + (int)CF(s16, 0xacc)) * 2) & 0x3f;
        *(u8 *)(CFP(0x14dc) + 0x35 + (unsigned short)ai * 0x105c) = *(u8 *)(CFP(0xac4) + 1 + ((unsigned short)ai + (int)CF(s16, 0xacc)) * 2);
        *(int *)(CFP(0x14dc) + 0x1040 + (unsigned short)ai * 0x105c) = 1;
        if ((*(u8 *)(CFP(0xac4) + ((unsigned short)ai + (int)CF(s16, 0xacc)) * 2) & 0x80) == 0)
            *(int *)(CFP(0x14dc) + 0x103c + (unsigned short)ai * 0x105c) = 0;
        else
            *(int *)(CFP(0x14dc) + 0x103c + (unsigned short)ai * 0x105c) = 1;
        *(s16 *)(CFP(0x14dc) + 0x2c + (unsigned short)ai * 0x105c) = 0x20;
        *(s16 *)(CFP(0x14dc) + 0x2e + (unsigned short)ai * 0x105c) = 0x20;
        if (mode == 0) {
            SetRect(&rect,
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14)) / 2,
                    (int)depth + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14),
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14)) / 2 + 0x10,
                    depth + 0x20 + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14));
        } else {
            SetRect(&rect,
                    (int)pos0[0] + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14),
                    (int)depth + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14),
                    pos0[0] + 0x20 + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14),
                    depth + 0x20 + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14));
        }
        if (mode == 2) {
            if (*(int *)(CFP(0x14dc) + 0x103c + (unsigned short)ai * 0x105c) == 0) {
                u10 = accB / 0x40;
                if ((unsigned short)u10 != (unsigned short)trkB) trkB = (short)u10;
                rem = accB - u10 * 0x40; u12 = rem / 8; u14 = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = accB - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x14dc) + 0xc + (unsigned short)ai * 0x105c) = dw;
                *(s16 *)(CFP(0x14dc) + 0xe + (unsigned short)ai * 0x105c) = sw;
                *(float *)(CFP(0x14dc) + 0x10 + (unsigned short)ai * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x14dc) + 0x14 + (unsigned short)ai * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + hdr70; pid = sh;
                *(s16 *)(CFP(0x14dc) + 0x1056 + (unsigned short)ai * 0x105c) = sh;
                accB = accB + 1;
            } else {
                u10 = (int)(unsigned short)acc34 >> 6;
                if ((unsigned short)u10 != (unsigned short)trk18) trk18 = (short)u10;
                rem = (unsigned short)acc34 - u10 * 0x40; u12 = rem / 8; u14 = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = (unsigned short)acc34 - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x14dc) + 0x18 + (unsigned short)ai * 0x105c) = dw;
                *(s16 *)(CFP(0x14dc) + 0x1a + (unsigned short)ai * 0x105c) = sw;
                *(float *)(CFP(0x14dc) + 0x10 + (unsigned short)ai * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x14dc) + 0x14 + (unsigned short)ai * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + (short)hdr58; pid = sh;
                *(s16 *)(CFP(0x14dc) + 0x1058 + (unsigned short)ai * 0x105c) = sh;
                acc34 = (unsigned short)acc34 + 1;
            }
        } else {
            if (*(int *)(CFP(0x14dc) + 0x103c + (unsigned short)ai * 0x105c) == 0) {
                u10 = accBc / 0x40;
                if ((unsigned short)u10 != (unsigned short)trk38) trk38 = (short)u10;
                rem = accBc - u10 * 0x40; u12 = rem / 8; sv = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = accBc - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x14dc) + 0xc + (unsigned short)ai * 0x105c) = dw;
                *(s16 *)(CFP(0x14dc) + 0xe + (unsigned short)ai * 0x105c) = sw;
                *(float *)(CFP(0x14dc) + 0x10 + (unsigned short)ai * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x14dc) + 0x14 + (unsigned short)ai * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + hdr3c;
                *(s16 *)(CFP(0x14dc) + 0x1056 + (unsigned short)ai * 0x105c) = sh;
                accBc = accBc + 1;
            } else {
                u10 = (int)(unsigned short)acc10 >> 6;
                if ((unsigned short)u10 != (unsigned short)trk24) trk24 = (short)u10;
                rem = (unsigned short)acc10 - u10 * 0x40; u12 = rem / 8; sv = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = (unsigned short)acc10 - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x14dc) + 0x18 + (unsigned short)ai * 0x105c) = dw;
                *(s16 *)(CFP(0x14dc) + 0x1a + (unsigned short)ai * 0x105c) = sw;
                *(float *)(CFP(0x14dc) + 0x10 + (unsigned short)ai * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x14dc) + 0x14 + (unsigned short)ai * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + (short)hdr5c;
                *(s16 *)(CFP(0x14dc) + 0x1058 + (unsigned short)ai * 0x105c) = sh;
                acc10 = (unsigned short)acc10 + 1;
            }
            u14 = sv; pid = sh;
        }
        *(int *)(REC(pid) + 0xc) = 1;
        *(s16 *)(REC(pid) + 0x18) = 1;
        t8c = 0;
        pix = *(int *)(REC(pid) + 4);
        if (mode == 0) {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x20)) {
                if (flip == 0) {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf,
                                         *(s16 *)(CFP(0x14dc) + 0x30 + (unsigned short)ai * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x14dc) + 0x30 + (unsigned short)ai * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                } else {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf,
                                         *(s16 *)(CFP(0x14dc) + 0x30 + (unsigned short)ai * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x14dc) + 0x30 + (unsigned short)ai * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        } else {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x20)) {
                if (flip == 0) {
                    sx = (unsigned short)rect.left; dx = dw;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20)) {
                        int lim = (rect.right < (int)(u32)CF(u16, 0xbd0)) ? rect.right : (int)(u32)CF(u16, 0xbd0);
                        if (lim <= (int)(unsigned short)sx) break;
                        if (mode == 1) {
                            *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xbd0) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0))),
                                             *(s16 *)(CFP(0x14dc) + 0x30 + (unsigned short)ai * 0x105c));
                        } else {
                            t = (int)((u32)CF(u16, 0xbd0) * ((rect.top + (unsigned short)sy) - (unsigned short)sw)) / 2 + (unsigned short)sx;
                            sv = FUN_00646bb0(*(s16 *)(src2 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        }
                        sx = (unsigned short)sx + 1; dx = (unsigned short)dx + 1;
                    }
                } else {
                    sx = (unsigned short)rect.left; dx = dw;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20)) {
                        int lim = (rect.right < (int)(u32)CF(u16, 0xc00)) ? rect.right : (int)(u32)CF(u16, 0xc00);
                        if (lim <= (int)(unsigned short)sx) break;
                        if (mode == 1) {
                            *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xc00) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00))),
                                             *(s16 *)(CFP(0x14dc) + 0x30 + (unsigned short)ai * 0x105c));
                        } else if (src4 != 0) {
                            t = (int)(((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) / 2 + (unsigned short)sx;
                            sv = FUN_00646bb0(*(s16 *)(src4 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        }
                        sx = (unsigned short)sx + 1; dx = (unsigned short)dx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        }
        ai = (unsigned short)ai + 1;
    }
    CF(int, 0x14ec) = 1;
    FUN_00623a2a(CFP(0xab4), CF(s16, 0x14d8), CFP(0x14dc), CF(u16, 0x16f8));
    if ((int)CF(s16, 0xad0) == (int)CF(s16, 0xad4) || (int)CF(s16, 0xad0) - (int)CF(s16, 0xad4) < 0)
        return 1;

    /* ---- Block D (dst cf1544, overflow tiles, index ai-count) ---- */
    CF(s16, 0x1540) = CF(s16, 0xad0) - CF(s16, 0xad4);
    CFP(0x1544) = FUN_0065f871((u32)CF(s16, 0x1540) * 0x105c, AD_FILE, 0x974);
    CFP(0xab0) = FUN_0065f871((u32)CF(s16, 0x1540) << 2, AD_FILE, 0x975);
    if (CF(s16, 0xad4) != 0) {
        hdr3c = hdr3c + (short)trk38 + 1;
        hdr5c = (short)hdr5c + (short)trk24 + 1;
        hdr70 = hdr70 + (short)trkB + 1;
        hdr58 = (short)hdr58 + (short)trk18 + 1;
        acc10 = 0; acc34 = 0; accBc = 0; accB = 0;
    }
    CF(s16, 0x153c) = 0x280;
    CF(s16, 0x153e) = 0x1e0;
    CF(s16, 0x1538) = CF(s16, 0x1500);
    CF(s16, 0x153a) = CF(s16, 0x1502);
    CF(s16, 0x154a) = (short)hdr5c + (short)trk24;
    CF(s16, 0x154e) = (short)hdr58 + (short)trk18;
    ai = CF(s16, 0xad4);
    while ((int)(unsigned short)ai < (int)CF(s16, 0xad0)) {
        int u10, rem, u12;
        *(s16 *)(CFP(0x1544) + DI * 0x105c) = *(s16 *)(CFP(0xac0) + 8 + (unsigned short)ai * 0x14);
        *(s16 *)(CFP(0x1544) + 2 + DI * 0x105c) = *(s16 *)(CFP(0xac0) + 10 + (unsigned short)ai * 0x14);
        t = CFP(0x1544) + 0x30 + DI * 0x105c;
        FUN_006499da(*(s16 *)(CFP(0xac0) + 0xe + (unsigned short)ai * 0x14), t);
        if ((u32)*(u16 *)(CFP(0xac8) + 4 + (unsigned short)ri * 0x18) + (u32)*(u16 *)(CFP(0xac8) + 2 + (unsigned short)ri * 0x18) <= (unsigned short)ai)
            ri = (unsigned short)ri + 1;
        FUN_0064996a(*(s16 *)(CFP(0xac8) + (unsigned short)ri * 0x18), &mode, pos0, pos1, &fmt2);
        *(s16 *)(CFP(0x1544) + 0x105a + DI * 0x105c) = (s16)mode;
        *(s16 *)(CFP(0x1544) + 0x1054 + DI * 0x105c) = (s16)fmt2;
        if (fmt2 == 2) {
            *(s16 *)(CFP(0x1544) + 0x1054 + DI * 0x105c) = 0;
            *(u16 *)(CFP(0x1544) + 0x30 + DI * 0x105c) = CF(u16, 0x16f8) + 1;
        }
        if (pos1[0] == 0x100) {
            if (mode == 0) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 4;
            else if (mode == 1) pos0[0] = ((pos0[0] + -0x400) - CF(s16, 0xbfc)) * 2;
            else if (mode == 2) pos0[0] = (pos0[0] + -0x400) - CF(s16, 0xbfc);
            flip = 1; depth = CF(s16, 0xbfe);
        } else {
            if (mode == 0) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 4;
            else if (mode == 1) pos0[0] = (pos0[0] - CF(s16, 0xbcc)) * 2;
            else if (mode == 2) pos0[0] = pos0[0] - CF(s16, 0xbcc);
            flip = 0; depth = CF(s16, 0xbce);
        }
        depth = pos1[0] - depth;
        *(u8 *)(CFP(0x1544) + 0x34 + DI * 0x105c) = *(u8 *)(CFP(0xac4) + ((unsigned short)ai + (int)CF(s16, 0xacc)) * 2) & 0x3f;
        *(u8 *)(CFP(0x1544) + 0x35 + DI * 0x105c) = *(u8 *)(CFP(0xac4) + 1 + ((unsigned short)ai + (int)CF(s16, 0xacc)) * 2);
        *(int *)(CFP(0x1544) + 0x1040 + DI * 0x105c) = 1;
        if ((*(u8 *)(CFP(0xac4) + ((unsigned short)ai + (int)CF(s16, 0xacc)) * 2) & 0x80) == 0)
            *(int *)(CFP(0x1544) + 0x103c + DI * 0x105c) = 0;
        else
            *(int *)(CFP(0x1544) + 0x103c + DI * 0x105c) = 1;
        *(s16 *)(CFP(0x1544) + 0x2c + DI * 0x105c) = 0x20;
        *(s16 *)(CFP(0x1544) + 0x2e + DI * 0x105c) = 0x20;
        if (mode == 0) {
            SetRect(&rect,
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14)) / 2,
                    (int)depth + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14),
                    (int)((int)pos0[0] + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14)) / 2 + 0x10,
                    depth + 0x20 + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14));
        } else {
            SetRect(&rect,
                    (int)pos0[0] + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14),
                    (int)depth + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14),
                    pos0[0] + 0x20 + (u32)*(u8 *)(CFP(0xac0) + 0xc + (unsigned short)ai * 0x14),
                    depth + 0x20 + (u32)*(u8 *)(CFP(0xac0) + 0xd + (unsigned short)ai * 0x14));
        }
        *(s16 *)(CFP(0x1544) + 0x32 + DI * 0x105c) = 0;
        if (mode == 2) {
            if (*(int *)(CFP(0x1544) + 0x103c + DI * 0x105c) == 0) {
                u10 = accB / 0x40;
                if ((unsigned short)u10 != (unsigned short)trkB) trkB = (short)u10;
                rem = accB - u10 * 0x40; u12 = rem / 8; u14 = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = (unsigned short)mode /*local_2c placeholder*/; rem = accB - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x1544) + 0xc + DI * 0x105c) = dw;
                *(s16 *)(CFP(0x1544) + 0xe + DI * 0x105c) = sw;
                *(float *)(CFP(0x1544) + 0x10 + DI * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x1544) + 0x14 + DI * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + hdr70; pid = sh;
                *(s16 *)(CFP(0x1544) + 0x1056 + DI * 0x105c) = sh;
                accB = accB + 1;
            } else {
                u10 = (int)(unsigned short)acc34 >> 6;
                if ((unsigned short)u10 != (unsigned short)trk18) trk18 = (short)u10;
                rem = (unsigned short)acc34 - u10 * 0x40; u12 = rem / 8; u14 = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = (unsigned short)acc34 - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x1544) + 0x18 + DI * 0x105c) = dw;
                *(s16 *)(CFP(0x1544) + 0x1a + DI * 0x105c) = sw;
                *(float *)(CFP(0x1544) + 0x10 + DI * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x1544) + 0x14 + DI * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + (short)hdr58; pid = sh;
                *(s16 *)(CFP(0x1544) + 0x1058 + DI * 0x105c) = sh;
                acc34 = (unsigned short)acc34 + 1;
            }
        } else {
            if (*(int *)(CFP(0x1544) + 0x103c + DI * 0x105c) == 0) {
                u10 = accBc / 0x40;
                if ((unsigned short)u10 != (unsigned short)trk38) trk38 = (short)u10;
                rem = accBc - u10 * 0x40; u12 = rem / 8; sv = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = accBc - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x1544) + 0xc + DI * 0x105c) = dw;
                *(s16 *)(CFP(0x1544) + 0xe + DI * 0x105c) = sw;
                *(float *)(CFP(0x1544) + 0x10 + DI * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x1544) + 0x14 + DI * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + hdr3c;
                *(s16 *)(CFP(0x1544) + 0x1056 + DI * 0x105c) = sh;
                accBc = accBc + 1;
            } else {
                u10 = (int)(unsigned short)acc10 >> 6;
                if ((unsigned short)u10 != (unsigned short)trk24) trk24 = (short)u10;
                rem = (unsigned short)acc10 - u10 * 0x40; u12 = rem / 8; sv = (short)u12;
                sw = (unsigned short)((u12 & 0xffff) << 5);
                rem = (unsigned short)acc10 - u10 * 0x40 - u12 * 8;
                dw = (unsigned short)((rem % 8) * 0x20);
                *(u16 *)(CFP(0x1544) + 0x18 + DI * 0x105c) = dw;
                *(s16 *)(CFP(0x1544) + 0x1a + DI * 0x105c) = sw;
                *(float *)(CFP(0x1544) + 0x10 + DI * 0x105c) = (float)dw / 256.0f;
                *(float *)(CFP(0x1544) + 0x14 + DI * 0x105c) = (float)sw / 256.0f;
                sh = (short)u10 + (short)hdr5c;
                *(s16 *)(CFP(0x1544) + 0x1058 + DI * 0x105c) = sh;
                acc10 = (unsigned short)acc10 + 1;
            }
            u14 = sv; pid = sh;
        }
        *(int *)(REC(pid) + 0xc) = 1;
        *(s16 *)(REC(pid) + 0x18) = 1;
        t8c = 0;
        pix = *(int *)(REC(pid) + 4);
        if (mode == 0) {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x20)) {
                if (flip == 0) {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf,
                                         *(s16 *)(CFP(0x1544) + 0x30 + DI * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x1544) + 0x30 + DI * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                } else {
                    dx = dw; sx = (unsigned short)rect.left;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20) && (int)(unsigned short)sx < rect.right) {
                        *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf,
                                         *(s16 *)(CFP(0x1544) + 0x30 + DI * 0x105c));
                        *(u8 *)(*(int *)(REC(pid) + 4) + 1 + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                            FUN_00623ada((int)(*(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) & 0xf0) >> 4,
                                         *(s16 *)(CFP(0x1544) + 0x30 + DI * 0x105c));
                        dx = (unsigned short)dx + 2; sx = (unsigned short)sx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        } else {
            sy = sw;
            while ((unsigned short)sy < (unsigned short)(sw + 0x20)) {
                if (flip == 0) {
                    sx = (unsigned short)rect.left; dx = dw;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20)) {
                        int lim = (rect.right < (int)(u32)CF(u16, 0xbd0)) ? rect.right : (int)(u32)CF(u16, 0xbd0);
                        if (lim <= (int)(unsigned short)sx) break;
                        if (mode == 1) {
                            if (fmt2 == 2)
                                *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) = 1;
                            else
                                *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                    FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xbd0) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcA + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0))),
                                                 *(s16 *)(CFP(0x1544) + 0x30 + DI * 0x105c));
                        } else if (fmt2 == 2) {
                            t = (int)((u32)CF(u16, 0xbd0) * ((rect.top + (unsigned short)sy) - (unsigned short)sw)) / 2 + (unsigned short)sx;
                            sv = FUN_00646d22(*(s16 *)(src2 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        } else {
                            t = (int)(((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xbd0)) / 2 + (unsigned short)sx;
                            sv = FUN_00646bb0(*(s16 *)(src2 + t * 2), 2);
                            *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                        }
                        sx = (unsigned short)sx + 1; dx = (unsigned short)dx + 1;
                    }
                } else {
                    sx = (unsigned short)rect.left; dx = dw;
                    while ((unsigned short)dx < (unsigned short)(dw + 0x20)) {
                        int lim = (rect.right < (int)(u32)CF(u16, 0xc00)) ? rect.right : (int)(u32)CF(u16, 0xc00);
                        if (lim <= (int)(unsigned short)sx) break;
                        if (mode == 1) {
                            if (fmt2 == 2)
                                *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) = 1;
                            else
                                *(u8 *)(*(int *)(REC(pid) + 4) + (unsigned short)sy * 0x100 + (unsigned short)dx) =
                                    FUN_00623ada((int)(unsigned short)((u16)((CF(u16, 0xc00) >> 8) << 8) | *(u8 *)((unsigned short)sx + srcB + ((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00))),
                                                 *(s16 *)(CFP(0x1544) + 0x30 + DI * 0x105c));
                        } else if (src4 != 0) {
                            if (fmt2 == 2) {
                                t = (int)((u32)CF(u16, 0xc00) * ((rect.top + (unsigned short)sy) - (unsigned short)sw)) / 2 + (unsigned short)sx;
                                sv = FUN_00646d22(*(s16 *)(src4 + t * 2), 2);
                                *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                            } else {
                                t = (int)(((rect.top + (unsigned short)sy) - (unsigned short)sw) * (u32)CF(u16, 0xc00)) / 2 + (unsigned short)sx;
                                sv = FUN_00646bb0(*(s16 *)(src4 + t * 2), 2);
                                *(s16 *)(pix + ((unsigned short)sy * 0x100 + (unsigned short)dx) * 2) = sv;
                            }
                        }
                        sx = (unsigned short)sx + 1; dx = (unsigned short)dx + 1;
                    }
                }
                sy = (unsigned short)sy + 1;
            }
        }
        ai = (unsigned short)ai + 1;
    }
    CF(s16, 0x154c) = (short)trk24 + 1 + (short)hdr5c;
    CF(s16, 0x1550) = (short)trk18 + 1 + (short)hdr58;
    CF(int, 0x1554) = 1;
    FUN_00623a2a(CFP(0xab0), CF(s16, 0x1540), CFP(0x1544), CF(u16, 0x16f8));
    r = 1;
    return r;
}
