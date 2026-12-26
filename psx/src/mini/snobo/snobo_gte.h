/* The geometry macros in the form this program was built with: each takes its pointers over into
 * $12 to $14 first, a pointer at a time. The commands themselves are in gte.h. */
#ifndef SNOBO_GTE_H
#define SNOBO_GTE_H

#define gte_SetRot(r) __asm__ volatile("move $12,%0;lw $13,0($12);lw $14,4($12);ctc2 $13,$0;ctc2 $14,$1;lw $13,8($12);lw $14,12($12);lw $15,16($12);ctc2 $13,$2;ctc2 $14,$3;ctc2 $15,$4" : : "r"(r) : "$12", "$13", "$14", "$15")
#define gte_SetTrans(r) __asm__ volatile("move $12,%0;lw $13,20($12);lw $14,24($12);ctc2 $13,$5;lw $15,28($12);ctc2 $14,$6;ctc2 $15,$7" : : "r"(r) : "$12", "$13", "$14", "$15")

#define gte_LoadV0(r) __asm__ volatile("move $12,%0;lwc2 $0,0($12);lwc2 $1,4($12)" : : "r"(r) : "$12", "$13", "$14", "$15")
/* three corners */
#define gte_LoadV3(a, b, c) { \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14"); \
    __asm__ volatile("lwc2 $0,0($12);lwc2 $1,4($12);lwc2 $2,0($13);lwc2 $3,4($13);lwc2 $4,0($14);lwc2 $5,4($14)" : : : "$12", "$13", "$14", "$15"); \
}
/* a VECTOR of small values as vector 0 */
#define gte_LoadLongV0(r) __asm__ volatile("move $12,%0;lhu $14,4($12);lhu $13,0($12);sll $14,$14,16;or $13,$13,$14;mtc2 $13,$0;lwc2 $1,8($12)" : : "r"(r) : "$12", "$13", "$14", "$15")
/* a column of a matrix */
#define gte_LoadColumn(r) __asm__ volatile("move $12,%0;lhu $13,0($12);lhu $14,6($12);lhu $15,12($12);mtc2 $13,$9;mtc2 $14,$10;mtc2 $15,$11" : : "r"(r) : "$12", "$13", "$14", "$15")
#define gte_StoreColumn(r) __asm__ volatile("move $12,%0;mfc2 $13,$9;mfc2 $14,$10;mfc2 $15,$11;sh $13,0($12);sh $14,6($12);sh $15,12($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
/* three places on the screen, for the test of the side a triangle shows */
#define gte_LoadXY3(a, b, c) { \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14"); \
    __asm__ volatile("mtc2 $12,$12;mtc2 $14,$14;mtc2 $13,$13" : : : "$12", "$13", "$14", "$15"); \
}

#define gte_StoreXY(r) __asm__ volatile("move $12,%0;swc2 $14,0($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreXY3(a, b, c) { \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14"); \
    __asm__ volatile("swc2 $12,0($12);swc2 $13,0($13);swc2 $14,0($14)" : : : "$12", "$13", "$14", "$15", "memory"); \
}
#define gte_StoreZ3(r) __asm__ volatile("move $12,%0;swc2 $17,0($12);swc2 $18,4($12);swc2 $19,8($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreDepth(r) __asm__ volatile("move $12,%0;mfc2 $13,$19;nop;sra $13,$13,2;sw $13,0($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreClip(r) __asm__ volatile("move $12,%0;swc2 $24,0($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreLong(r) __asm__ volatile("move $12,%0;swc2 $9,0($12);swc2 $10,4($12);swc2 $11,8($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreSum(r) __asm__ volatile("move $12,%0;swc2 $25,0($12);swc2 $26,4($12);swc2 $27,8($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")

/* the turn of `by`, put into the part of the screen matrix that is set, goes to `to` */
#define TURN_MATRIX(by, to) { \
    gte_LoadColumn(&(by)->m[0][0]); \
    gte_rtir(); \
    gte_StoreColumn(&(to)->m[0][0]); \
    gte_LoadColumn(&(by)->m[0][1]); \
    gte_rtir(); \
    gte_StoreColumn(&(to)->m[0][1]); \
    gte_LoadColumn(&(by)->m[0][2]); \
    gte_rtir(); \
    gte_StoreColumn(&(to)->m[0][2]); \
}

#endif
