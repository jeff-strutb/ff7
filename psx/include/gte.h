/* The geometry processor's instructions, as Sony's inline macros gave them to C.
 * r is a pointer unless the name says otherwise. The two nops in front of a command are
 * the macro's: the processor needs them after its registers are loaded. */
#ifndef GTE_H
#define GTE_H

#define gte_ldv0(r) __asm__ volatile("lwc2 $0,0(%0);lwc2 $1,4(%0)" : : "r"(r))
#define gte_ldv1(r) __asm__ volatile("lwc2 $2,0(%0);lwc2 $3,4(%0)" : : "r"(r))
#define gte_ldv2(r) __asm__ volatile("lwc2 $4,0(%0);lwc2 $5,4(%0)" : : "r"(r))
#define gte_ldv3(a, b, c) __asm__ volatile("lwc2 $0,0(%0);lwc2 $1,4(%0);lwc2 $2,0(%1);lwc2 $3,4(%1);lwc2 $4,0(%2);lwc2 $5,4(%2)" : : "r"(a), "r"(b), "r"(c))
#define gte_ldv3c(r) __asm__ volatile("lwc2 $0,0(%0);lwc2 $1,4(%0);lwc2 $2,8(%0);lwc2 $3,12(%0);lwc2 $4,16(%0);lwc2 $5,20(%0)" : : "r"(r))
#define gte_ldrgb(r) __asm__ volatile("lwc2 $6,0(%0)" : : "r"(r))
#define gte_ldlvl(r) __asm__ volatile("lwc2 $9,0(%0);lwc2 $10,4(%0);lwc2 $11,8(%0)" : : "r"(r))
#define gte_lddp(v) __asm__ volatile("mtc2 %0,$8" : : "r"(v))                                  /* a value */

#define gte_SetRotMatrix(r) __asm__ volatile("lw $12,0(%0);lw $13,4(%0);ctc2 $12,$0;ctc2 $13,$1;lw $12,8(%0);lw $13,12(%0);lw $14,16(%0);ctc2 $12,$2;ctc2 $13,$3;ctc2 $14,$4" : : "r"(r) : "$12", "$13", "$14")
#define gte_SetLightMatrix(r) __asm__ volatile("lw $12,0(%0);lw $13,4(%0);ctc2 $12,$8;ctc2 $13,$9;lw $12,8(%0);lw $13,12(%0);lw $14,16(%0);ctc2 $12,$10;ctc2 $13,$11;ctc2 $14,$12" : : "r"(r) : "$12", "$13", "$14")
#define gte_SetColorMatrix(r) __asm__ volatile("lw $12,0(%0);lw $13,4(%0);ctc2 $12,$16;ctc2 $13,$17;lw $12,8(%0);lw $13,12(%0);lw $14,16(%0);ctc2 $12,$18;ctc2 $13,$19;ctc2 $14,$20" : : "r"(r) : "$12", "$13", "$14")
#define gte_SetTransMatrix(r) __asm__ volatile("lw $12,20(%0);lw $13,24(%0);ctc2 $12,$5;lw $14,28(%0);ctc2 $13,$6;ctc2 $14,$7" : : "r"(r) : "$12", "$13", "$14")

#define gte_rtps() __asm__ volatile("nop;nop;cop2 0x0180001")
#define gte_rtpt() __asm__ volatile("nop;nop;cop2 0x0280030")
#define gte_rt() __asm__ volatile("nop;nop;cop2 0x0480012")
#define gte_rtv0() __asm__ volatile("nop;nop;cop2 0x0486012")
#define gte_rtv0tr() __asm__ volatile("nop;nop;cop2 0x0480012")
#define gte_rtir() __asm__ volatile("nop;nop;cop2 0x049E012")
#define gte_nclip() __asm__ volatile("nop;nop;cop2 0x1400006")
#define gte_avsz3() __asm__ volatile("nop;nop;cop2 0x158002D")
#define gte_avsz4() __asm__ volatile("nop;nop;cop2 0x168002E")
#define gte_dpcs() __asm__ volatile("nop;nop;cop2 0x0780010")
#define gte_dpct() __asm__ volatile("nop;nop;cop2 0x0F8002A")
#define gte_nccs() __asm__ volatile("nop;nop;cop2 0x108041B")
#define gte_ncds() __asm__ volatile("nop;nop;cop2 0x0E80413")
#define gte_ncs() __asm__ volatile("nop;nop;cop2 0x0C8041E")

#define gte_stsxy(r) __asm__ volatile("swc2 $14,0(%0)" : : "r"(r) : "memory")
#define gte_stsxy0(r) __asm__ volatile("swc2 $12,0(%0)" : : "r"(r) : "memory")
#define gte_stsxy1(r) __asm__ volatile("swc2 $13,0(%0)" : : "r"(r) : "memory")
#define gte_stsxy2(r) __asm__ volatile("swc2 $14,0(%0)" : : "r"(r) : "memory")
#define gte_stsxy3(a, b, c) __asm__ volatile("swc2 $12,0(%0);swc2 $13,0(%1);swc2 $14,0(%2)" : : "r"(a), "r"(b), "r"(c) : "memory")
#define gte_stdp(r) __asm__ volatile("swc2 $8,0(%0)" : : "r"(r) : "memory")
#define gte_stflg(r) __asm__ volatile("cfc2 $12,$31;nop;sw $12,0(%0)" : : "r"(r) : "$12", "memory")
#define gte_stsz(r) __asm__ volatile("swc2 $19,0(%0)" : : "r"(r) : "memory")
#define gte_stszotz(r) __asm__ volatile("mfc2 $12,$19;nop;sra $12,$12,2;sw $12,0(%0)" : : "r"(r) : "$12", "memory")
#define gte_stotz(r) __asm__ volatile("swc2 $7,0(%0)" : : "r"(r) : "memory")
#define gte_stopz(r) __asm__ volatile("swc2 $24,0(%0)" : : "r"(r) : "memory")
#define gte_stlvl(r) __asm__ volatile("swc2 $9,0(%0);swc2 $10,4(%0);swc2 $11,8(%0)" : : "r"(r) : "memory")
#define gte_stlvnl(r) __asm__ volatile("swc2 $25,0(%0);swc2 $26,4(%0);swc2 $27,8(%0)" : : "r"(r) : "memory")
#define gte_strgb(r) __asm__ volatile("swc2 $22,0(%0)" : : "r"(r) : "memory")
#define gte_strgb3(a, b, c) __asm__ volatile("swc2 $20,0(%0);swc2 $21,0(%1);swc2 $22,0(%2)" : : "r"(a), "r"(b), "r"(c) : "memory")

#endif
