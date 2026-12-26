/* The geometry processor's instructions the submarine game needs beside those of gte.h.
 * Names end in _b where the command stands without the two nops, and in _m where the operand is a member of a record
 * and not a pointer. */
#ifndef SUBMAR_GTE_H
#define SUBMAR_GTE_H

#include "gte.h"

#define gte_nop() __asm__ volatile("nop")

/* Single control registers, from values. */
#define gte_SetGeomScreen(h) __asm__ volatile("ctc2 %0,$26" : : "r"(h))
#define gte_ldbkdir(r, g, b) __asm__ volatile("ctc2 %0,$13;ctc2 %1,$14;ctc2 %2,$15" : : "r"(r), "r"(g), "r"(b))
#define gte_ldfcdir(r, g, b) __asm__ volatile("ctc2 %0,$21;ctc2 %1,$22;ctc2 %2,$23" : : "r"(r), "r"(g), "r"(b))
#define gte_ldR11R12(v) __asm__ volatile("ctc2 %0,$0" : : "r"(v))
#define gte_ldR13R21(v) __asm__ volatile("ctc2 %0,$1" : : "r"(v))
#define gte_ldR22R23(v) __asm__ volatile("ctc2 %0,$2" : : "r"(v))
#define gte_ldR31R32(v) __asm__ volatile("ctc2 %0,$3" : : "r"(v))
#define gte_ldR33(v) __asm__ volatile("ctc2 %0,$4" : : "r"(v))
#define gte_ldR13R21_0() __asm__ volatile("ctc2 $0,$1")
#define gte_ldR31R32_0() __asm__ volatile("ctc2 $0,$3")
#define gte_ldL11L12(v) __asm__ volatile("ctc2 %0,$8" : : "r"(v))
#define gte_ldL13L21(v) __asm__ volatile("ctc2 %0,$9" : : "r"(v))
#define gte_ldL22L23(v) __asm__ volatile("ctc2 %0,$10" : : "r"(v))
/* The first column of the colour matrix: what the first light gives to red, green and blue. */
#define gte_ldlightcol(r, g, b) __asm__ volatile("ctc2 %0,$16;ctc2 %1,$17;ctc2 %2,$19" : : "r"(r), "r"(g), "r"(b))
#define gte_ldlightcol_0() __asm__ volatile("ctc2 $0,$16;ctc2 $0,$17;ctc2 $0,$19")
#define gte_getflg(v) __asm__ volatile("cfc2 %0,$31" : "=r"(v))

/* Single data registers, from values. */
#define gte_ldVXY0(v) __asm__ volatile("mtc2 %0,$0" : : "r"(v))
#define gte_ldVZ0(v) __asm__ volatile("mtc2 %0,$1" : : "r"(v))
#define gte_ldVXYZ0(xy, z) __asm__ volatile("mtc2 %0,$0;mtc2 %1,$1" : : "r"(xy), "r"(z))
#define gte_ldVXY1(v) __asm__ volatile("mtc2 %0,$2" : : "r"(v))
#define gte_ldVZ1(v) __asm__ volatile("mtc2 %0,$3" : : "r"(v))
#define gte_ldVXY2(v) __asm__ volatile("mtc2 %0,$4" : : "r"(v))
#define gte_ldVZ2(v) __asm__ volatile("mtc2 %0,$5" : : "r"(v))
#define gte_ldVZ1_0() __asm__ volatile("mtc2 $0,$3")
#define gte_ldrgbv(v) __asm__ volatile("mtc2 %0,$6" : : "r"(v))
#define gte_ldir3(x, y, z) __asm__ volatile("mtc2 %0,$9;mtc2 %1,$10;mtc2 %2,$11" : : "r"(x), "r"(y), "r"(z))
#define gte_ldsxy1v(v) __asm__ volatile("mtc2 %0,$14" : : "r"(v))
#define gte_ldsxy2v(v) __asm__ volatile("mtc2 %0,$15" : : "r"(v))
#define gte_ldsz03(a, b) __asm__ volatile("mtc2 %0,$16;mtc2 %1,$19" : : "r"(a), "r"(b))
#define gte_ldlzc(v) __asm__ volatile("mtc2 %0,$30" : : "r"(v))
#define gte_getlzc(v) __asm__ volatile("mfc2 %0,$31;nop" : "=r"(v))
#define gte_getotz(v) __asm__ volatile("mfc2 %0,$7" : "=r"(v))
#define gte_getopz(v) __asm__ volatile("mfc2 %0,$24" : "=r"(v))
#define gte_getmac1(v) __asm__ volatile("mfc2 %0,$25" : "=r"(v))
#define gte_getmac2(v) __asm__ volatile("mfc2 %0,$26" : "=r"(v))
#define gte_getmac3(x, y, z) __asm__ volatile("mfc2 %0,$25;mfc2 %1,$26;mfc2 %2,$27" : "=r"(x), "=r"(y), "=r"(z))
#define gte_getsxy1(v) __asm__ volatile("mfc2 %0,$13" : "=r"(v))
#define gte_getsxy2(v) __asm__ volatile("mfc2 %0,$14" : "=r"(v))
#define gte_getsz12(a, b) __asm__ volatile("mfc2 %0,$17;mfc2 %1,$18" : "=r"(a), "=r"(b))

/* Members of a record, by its address and the member's offset. */
#define gte_ldv0_at(p, n) \
    __asm__ volatile("lwc2 $0,%1(%0);lwc2 $1,%2(%0)" : : "r"(p), "i"(n), "i"((n) + 4))
#define gte_ldv1_at(p, n) \
    __asm__ volatile("lwc2 $2,%1(%0);lwc2 $3,%2(%0)" : : "r"(p), "i"(n), "i"((n) + 4))
#define gte_ldv2_at(p, n) \
    __asm__ volatile("lwc2 $4,%1(%0);lwc2 $5,%2(%0)" : : "r"(p), "i"(n), "i"((n) + 4))
#define gte_stsxy0_at(p, n) __asm__ volatile("swc2 $12,%1(%0)" : : "r"(p), "i"(n) : "memory")
#define gte_stsxy1_at(p, n) __asm__ volatile("swc2 $13,%1(%0)" : : "r"(p), "i"(n) : "memory")
#define gte_stsxy2_at(p, n) __asm__ volatile("swc2 $14,%1(%0)" : : "r"(p), "i"(n) : "memory")
#define gte_stsz1_at(p, n) __asm__ volatile("swc2 $17,%1(%0)" : : "r"(p), "i"(n) : "memory")
#define gte_stsz2_at(p, n) __asm__ volatile("swc2 $18,%1(%0)" : : "r"(p), "i"(n) : "memory")
#define gte_stotz_at(p, n) __asm__ volatile("swc2 $7,%1(%0)" : : "r"(p), "i"(n) : "memory")
#define gte_stopz_at(p, n) __asm__ volatile("swc2 $24,%1(%0)" : : "r"(p), "i"(n) : "memory")
#define gte_strgb_at(p, n) __asm__ volatile("swc2 $22,%1(%0)" : : "r"(p), "i"(n) : "memory")

/* Members of records. */
#define gte_ldv0_m(v) __asm__ volatile("lwc2 $0,%0;lwc2 $1,%1" : : "m"(*(s32 *)&(v).vx), "m"(*(s32 *)&(v).vz))
#define gte_ldv1_m(v) __asm__ volatile("lwc2 $2,%0;lwc2 $3,%1" : : "m"(*(s32 *)&(v).vx), "m"(*(s32 *)&(v).vz))
#define gte_ldv2_m(v) __asm__ volatile("lwc2 $4,%0;lwc2 $5,%1" : : "m"(*(s32 *)&(v).vx), "m"(*(s32 *)&(v).vz))
#define gte_ldir1_m(w) __asm__ volatile("lwc2 $9,%0" : : "m"(w))
#define gte_ldir2_0() __asm__ volatile("mtc2 $0,$10")
#define gte_ldir3_m(w) __asm__ volatile("lwc2 $11,%0" : : "m"(w))
#define gte_stsxy0_m(w) __asm__ volatile("swc2 $12,%0" : "=m"(w))
#define gte_stsxy1_m(w) __asm__ volatile("swc2 $13,%0" : "=m"(w))
#define gte_stsxy2_m(w) __asm__ volatile("swc2 $14,%0" : "=m"(w))
#define gte_stsz1_m(w) __asm__ volatile("swc2 $17,%0" : "=m"(w))
#define gte_stsz2_m(w) __asm__ volatile("swc2 $18,%0" : "=m"(w))
#define gte_stotz_m(w) __asm__ volatile("swc2 $7,%0" : "=m"(w))
#define gte_stopz_m(w) __asm__ volatile("swc2 $24,%0" : "=m"(w))
#define gte_strgb_m(w) __asm__ volatile("swc2 $22,%0" : "=m"(w))
#define gte_stlvnl_m(v) \
    __asm__ volatile("swc2 $25,%0;swc2 $26,%1;swc2 $27,%2" : "=m"((v).vx), "=m"((v).vy), "=m"((v).vz))

/* Commands. */
#define gte_sqr0() __asm__ volatile("nop;nop;cop2 0x0A00428")
#define gte_sqr0_b() __asm__ volatile("cop2 0x0A00428")
#define gte_gpf0() __asm__ volatile("nop;nop;cop2 0x190003D")
#define gte_gpf0_b() __asm__ volatile("cop2 0x190003D")
#define gte_op12() __asm__ volatile("nop;nop;cop2 0x178000C")
#define gte_rtps_b() __asm__ volatile("cop2 0x0180001")
#define gte_rtpt_b() __asm__ volatile("cop2 0x0280030")
#define gte_nclip_b() __asm__ volatile("cop2 0x1400006")
#define gte_avsz4_b() __asm__ volatile("cop2 0x168002E")
#define gte_llv0() __asm__ volatile("nop;nop;cop2 0x04A6012")
#define gte_llv1() __asm__ volatile("nop;nop;cop2 0x04AE012")
#define gte_llv1_b() __asm__ volatile("cop2 0x04AE012")
#define gte_llv2_b() __asm__ volatile("cop2 0x04B6012")

/* Turning a matrix column by column: the result of one column is kept in $12 to $14 while the next is worked out. */
#define gte_getcolumn() __asm__ volatile("mfc2 $12,$9;mfc2 $13,$10;mfc2 $14,$11" : : : "$12", "$13", "$14")
#define gte_packcolumn() \
    __asm__ volatile("andi $12,$12,0xFFFF;sll $13,$13,16;or $12,$12,$13;andi $14,$14,0xFFFF" : : : "$12", "$13", "$14")
#define gte_ldcolumn0() __asm__ volatile("mtc2 $12,$0;mtc2 $14,$1")
#define gte_ldcolumn1() __asm__ volatile("mtc2 $12,$2;mtc2 $14,$3")
#define gte_ldcolumn2() __asm__ volatile("mtc2 $12,$4;mtc2 $14,$5")
#define gte_stcolumn0(r) __asm__ volatile("sh $12,0(%0);sh $13,6(%0);sh $14,12(%0)" : : "r"(r) : "memory")
#define gte_stcolumn1(r) __asm__ volatile("sh $12,2(%0);sh $13,8(%0);sh $14,14(%0)" : : "r"(r) : "memory")
#define gte_stcolumn2(r) __asm__ volatile("sh $12,4(%0);sh $13,10(%0);sh $14,16(%0)" : : "r"(r) : "memory")
#define gte_rtv1() __asm__ volatile("nop;nop;cop2 0x048E012")
#define gte_rtv2() __asm__ volatile("nop;nop;cop2 0x0496012")

/* The square root through a table: brings the sum of squares to eight bits, by an even number of steps, and gives the
 * half of the steps to take back. bits holds the sum's leading zeros. */
#define SCALE_SQUARE(sum, bits, shift) \
    bits = (bits >> 1) * 2; \
    shift = (31 - bits) / 2; \
    if (bits == 32) { \
        sum = 0; \
    } \
    if (bits < 24) { \
        sum >>= 24 - bits; \
    } else { \
        sum <<= bits - 24; \
    }

#endif
