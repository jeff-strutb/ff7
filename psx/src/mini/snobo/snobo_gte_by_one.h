/* Macros of snobo_gte.h once more, with a statement for each instruction. Loops with these are longer to the compiler,
 * and it moves fewer constants out of them. */
#ifndef SNOBO_GTE_BY_ONE_H
#define SNOBO_GTE_BY_ONE_H

#define GTE_STEP(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15")
#define GTE_STORE(text) __asm__ volatile(text : : : "$12", "$13", "$14", "$15", "memory")

#define gte_SetRotByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("lw $13,0($12)"); \
    GTE_STEP("lw $14,4($12)"); \
    GTE_STEP("ctc2 $13,$0"); \
    GTE_STEP("ctc2 $14,$1"); \
    GTE_STEP("lw $13,8($12)"); \
    GTE_STEP("lw $14,12($12)"); \
    GTE_STEP("lw $15,16($12)"); \
    GTE_STEP("ctc2 $13,$2"); \
    GTE_STEP("ctc2 $14,$3"); \
    GTE_STEP("ctc2 $15,$4"); \
}
#define gte_SetTransByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("lw $13,20($12)"); \
    GTE_STEP("lw $14,24($12)"); \
    GTE_STEP("ctc2 $13,$5"); \
    GTE_STEP("lw $15,28($12)"); \
    GTE_STEP("ctc2 $14,$6"); \
    GTE_STEP("ctc2 $15,$7"); \
}
#define gte_LoadColumnByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("lhu $13,0($12)"); \
    GTE_STEP("lhu $14,6($12)"); \
    GTE_STEP("lhu $15,12($12)"); \
    GTE_STEP("mtc2 $13,$9"); \
    GTE_STEP("mtc2 $14,$10"); \
    GTE_STEP("mtc2 $15,$11"); \
}
#define gte_StoreColumnByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("mfc2 $13,$9"); \
    GTE_STEP("mfc2 $14,$10"); \
    GTE_STEP("mfc2 $15,$11"); \
    GTE_STORE("sh $13,0($12)"); \
    GTE_STORE("sh $14,6($12)"); \
    GTE_STORE("sh $15,12($12)"); \
}

/* as TURN_MATRIX */
#define TURN_MATRIX_BY_ONE(by, to) { \
    gte_LoadColumnByOne(&(by)->m[0][0]); \
    gte_rtir(); \
    gte_StoreColumnByOne(&(to)->m[0][0]); \
    gte_LoadColumnByOne(&(by)->m[0][1]); \
    gte_rtir(); \
    gte_StoreColumnByOne(&(to)->m[0][1]); \
    gte_LoadColumnByOne(&(by)->m[0][2]); \
    gte_rtir(); \
    gte_StoreColumnByOne(&(to)->m[0][2]); \
}

#endif
