/* The geometry macros of snobo_gte.h with a statement for each instruction, the commands of gte.h and their two nops
 * included. The game was built with these: a loop is longer to the compiler with them, which decides the registers of
 * what lives across them. A file includes this header instead of snobo_gte.h. */
#ifndef SNOBO_GTE_SINGLE_H
#define SNOBO_GTE_SINGLE_H

#include "snobo_gte_by_one.h"

/* takes a pointer over into $12 */
#define GTE_POINTER(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15")
/* takes three over into $12 to $14 */
#define GTE_THREE(a, b, c) \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12", "$13", "$14", "$15"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14")

#define GTE_COMMAND(text) { \
    GTE_STEP("nop"); \
    GTE_STEP("nop"); \
    GTE_STEP(text); \
}
#undef gte_rtps
#undef gte_rtpt
#undef gte_rt
#undef gte_rtv0
#undef gte_rtir
#undef gte_nclip
#undef gte_avsz3
#undef gte_dpct
#define gte_rtps() GTE_COMMAND("cop2 0x0180001")
#define gte_rtpt() GTE_COMMAND("cop2 0x0280030")
#define gte_rt() GTE_COMMAND("cop2 0x0480012")
#define gte_rtv0() GTE_COMMAND("cop2 0x0486012")
#define gte_rtir() GTE_COMMAND("cop2 0x049E012")
#define gte_nclip() GTE_COMMAND("cop2 0x1400006")
#define gte_avsz3() GTE_COMMAND("cop2 0x158002D")
#define gte_dpct() GTE_COMMAND("cop2 0x0F8002A")

#define gte_SetRot(r) gte_SetRotByOne(r)
#define gte_SetTrans(r) gte_SetTransByOne(r)
#define TURN_MATRIX(by, to) TURN_MATRIX_BY_ONE(by, to)

#define gte_LoadV0(r) { \
    GTE_POINTER(r); \
    GTE_STEP("lwc2 $0,0($12)"); \
    GTE_STEP("lwc2 $1,4($12)"); \
}
/* three corners */
#define gte_LoadV3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STEP("lwc2 $0,0($12)"); \
    GTE_STEP("lwc2 $1,4($12)"); \
    GTE_STEP("lwc2 $2,0($13)"); \
    GTE_STEP("lwc2 $3,4($13)"); \
    GTE_STEP("lwc2 $4,0($14)"); \
    GTE_STEP("lwc2 $5,4($14)"); \
}
/* a VECTOR of small values as vector 0 */
#define gte_LoadLongV0(r) { \
    GTE_POINTER(r); \
    GTE_STEP("lhu $14,4($12)"); \
    GTE_STEP("lhu $13,0($12)"); \
    GTE_STEP("sll $14,$14,16"); \
    GTE_STEP("or $13,$13,$14"); \
    GTE_STEP("mtc2 $13,$0"); \
    GTE_STEP("lwc2 $1,8($12)"); \
}
/* three places on the screen, for the test of the side a triangle shows */
#define gte_LoadXY3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STEP("mtc2 $12,$12"); \
    GTE_STEP("mtc2 $14,$14"); \
    GTE_STEP("mtc2 $13,$13"); \
}

#define gte_StoreXY(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $14,0($12)"); \
}
#define gte_StoreXY3(a, b, c) { \
    GTE_THREE(a, b, c); \
    GTE_STORE("swc2 $12,0($12)"); \
    GTE_STORE("swc2 $13,0($13)"); \
    GTE_STORE("swc2 $14,0($14)"); \
}
#define gte_StoreZ3(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $17,0($12)"); \
    GTE_STORE("swc2 $18,4($12)"); \
    GTE_STORE("swc2 $19,8($12)"); \
}
#define gte_StoreDepth(r) { \
    GTE_POINTER(r); \
    GTE_STEP("mfc2 $13,$19"); \
    GTE_STEP("nop"); \
    GTE_STEP("sra $13,$13,2"); \
    GTE_STORE("sw $13,0($12)"); \
}
#define gte_StoreClip(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $24,0($12)"); \
}
#define gte_StoreLong(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $9,0($12)"); \
    GTE_STORE("swc2 $10,4($12)"); \
    GTE_STORE("swc2 $11,8($12)"); \
}
#define gte_StoreSum(r) { \
    GTE_POINTER(r); \
    GTE_STORE("swc2 $25,0($12)"); \
    GTE_STORE("swc2 $26,4($12)"); \
    GTE_STORE("swc2 $27,8($12)"); \
}

#endif
