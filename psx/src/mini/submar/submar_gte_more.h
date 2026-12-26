/* The geometry processor's instructions that only the later files of the submarine game need. Names end as in
 * submar_gte.h: _b where the command stands without the two nops, _m where the operand is a member of a record. */
#ifndef SUBMAR_GTE_MORE_H
#define SUBMAR_GTE_MORE_H

#include "submar_gte.h"

/* Single registers. */
#define gte_ldir1v(v) __asm__ volatile("mtc2 %0,$9" : : "r"(v))
#define gte_ldir2v(v) __asm__ volatile("mtc2 %0,$10" : : "r"(v))
#define gte_ldir3r(v) __asm__ volatile("mtc2 %0,$11" : : "r"(v))
#define gte_ldVZ0_0() __asm__ volatile("mtc2 $0,$1")
#define gte_ldVXY2_0() __asm__ volatile("mtc2 $0,$4")
#define gte_lddp_0() __asm__ volatile("mtc2 $0,$8")
#define gte_getmac3rd(v) __asm__ volatile("mfc2 %0,$27" : "=r"(v))
#define gte_getir1(v) __asm__ volatile("mfc2 %0,$9" : "=r"(v))
#define gte_getir2(v) __asm__ volatile("mfc2 %0,$10" : "=r"(v))
#define gte_getir3(x, y, z) __asm__ volatile("mfc2 %0,$9;mfc2 %1,$10;mfc2 %2,$11" : "=r"(x), "=r"(y), "=r"(z))
#define gte_getsxy3(a, b, c) \
    __asm__ volatile("mfc2 %0,$12" : "=r"(a)); \
    __asm__ volatile("mfc2 %0,$13" : "=r"(b)); \
    __asm__ volatile("mfc2 %0,$14" : "=r"(c))
#define gte_getsz3(a, b, c) __asm__ volatile("mfc2 %0,$17;mfc2 %1,$18;mfc2 %2,$19" : "=r"(a), "=r"(b), "=r"(c))
#define gte_getrgb(v) __asm__ volatile("mfc2 %0,$22" : "=r"(v))
#define gte_ldfcr(v) __asm__ volatile("ctc2 %0,$21" : : "r"(v))
#define gte_ldfcg(v) __asm__ volatile("ctc2 %0,$22" : : "r"(v))
#define gte_ldfcb(v) __asm__ volatile("ctc2 %0,$23" : : "r"(v))

/* Members of a record, by its address and the member's offset. */
#define gte_ldir1_at(p, n) __asm__ volatile("lwc2 $9,%1(%0)" : : "r"(p), "i"(n))
#define gte_ldir2_at(p, n) __asm__ volatile("lwc2 $10,%1(%0)" : : "r"(p), "i"(n))
#define gte_ldir3_at(p, n) __asm__ volatile("lwc2 $11,%1(%0)" : : "r"(p), "i"(n))

/* Two or three registers from values, an instruction to a statement or all in one. */
#define gte_ldir3v(x, y, z) \
    gte_ldir1v(x); \
    gte_ldir2v(y); \
    gte_ldir3r(z)
#define gte_ldL11L21(a, b) __asm__ volatile("ctc2 %0,$8;ctc2 %1,$9" : : "r"(a), "r"(b))

/* A short vector for the interpolation. */
#define gte_ldsv(r) \
    __asm__ volatile("lhu $12,0(%0);lhu $13,2(%0);lhu $14,4(%0);mtc2 $12,$9;mtc2 $13,$10;mtc2 $14,$11" \
        : : "r"(r) : "$12", "$13", "$14")
/* The result of a turned place as the shift. */
#define gte_mvmac_tr() \
    __asm__ volatile("mfc2 $12,$25;mfc2 $13,$26;mfc2 $14,$27;ctc2 $12,$5;ctc2 $13,$6;ctc2 $14,$7" \
        : : : "$12", "$13", "$14")

/* Commands. */
#define gte_gpf12() __asm__ volatile("nop;nop;cop2 0x198003D")  /* takes the 12 bits of fraction off */
#define gte_rtv1_b() __asm__ volatile("cop2 0x048E012")
#define gte_rtv2_b() __asm__ volatile("cop2 0x0496012")
#define gte_avsz3_b() __asm__ volatile("cop2 0x158002D")
#define gte_dpcl_b() __asm__ volatile("cop2 0x0680029" : : : "$12")

/* The three turns with the sine and the cosine kept in $12 to $14, one instruction after the other. */
#define gte_getturn(pair) \
    __asm__ volatile("lw $12,%0" : : "m"(pair) : "$12"); \
    __asm__ volatile("srl $13,$12,16;andi $14,$12,0xFFFF" : : : "$13", "$14")
/* The first turn's sine and cosine, by its number in the table. */
#define gte_ldfirstturn(index) __asm__ volatile("lw $12,sin_cos_rows(%0)" : : "r"((index) * 4) : "$12")
#define gte_splitturn() __asm__ volatile("srl $13,$12,16;andi $14,$12,0xFFFF" : : : "$13", "$14")
#define gte_setturnx() \
    __asm__ volatile("li $12,4096;ctc2 $12,$0;ctc2 $0,$1;subu $12,$0,$14;sll $12,$12,16;or $12,$12,$13;ctc2 $12,$2;" \
        "sll $12,$14,16;ctc2 $12,$3;ctc2 $13,$4" : : : "$12")
#define gte_ldturnz0() \
    __asm__ volatile("sll $12,$14,16;or $12,$13,$12;mtc2 $12,$0;mtc2 $0,$1" : : : "$12")
#define gte_ldturnz12() \
    __asm__ volatile("subu $14,$0,$14;sll $13,$13,16;andi $12,$14,0xFFFF;or $12,$13,$12;mtc2 $12,$2;mtc2 $0,$3;" \
        "li $12,4096;mtc2 $0,$4;mtc2 $12,$5" : : : "$12", "$13", "$14")
#define gte_setturny() \
    __asm__ volatile("ctc2 $13,$0;ctc2 $14,$1;li $12,4096;ctc2 $12,$2;subu $14,$0,$14;andi $14,$14,0xFFFF;" \
        "ctc2 $14,$3;ctc2 $13,$4" : : : "$12", "$14")

/* The columns kept in $12 to $14 as short vectors. */
#define gte_stcolumnsv_at(p, n) \
    __asm__ volatile("sh $12,%1(%0);sh $13,%2(%0);sh $14,%3(%0)" \
        : : "r"(p), "i"(n), "i"((n) + 2), "i"((n) + 4) : "memory")
/* The same into fast RAM, to places given as numbers; the first one can be a member that a register reaches. */
#define gte_stcolumn_fast(a, b, c) \
    __asm__ volatile("sh $12,%0;sh $13,%1;sh $14,%2" : : "i"(a), "i"(b), "i"(c) : "memory")
#define gte_stfirst_fast(a, b, c) \
    __asm__ volatile("sh $12,%0;sh $13,%1;sh $14,%2" : "=m"(a) : "i"(b), "i"(c) : "memory")

#endif
