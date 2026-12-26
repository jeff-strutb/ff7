/* The geometry processor's macros as this program had them: they bring each address into $12, $13 or $14 on its own, and each
 * word of assembly is a statement of its own. They keep $15 for themselves too. */
#ifndef PHOENIX_GTE_H
#define PHOENIX_GTE_H

#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadCorner(a) gte_Address12(a); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_LoadColour(a) gte_Address12(a); GTE("lwc2 $6,0($12)")
#define gte_LoadFade(v) gte_Address12(v); GTE("mtc2 $12,$8")
#define gte_StorePoint(a) gte_Address12(a); GTE("swc2 $14,0($12)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreColour(a) gte_Address12(a); GTE("swc2 $22,0($12)")
#define gte_StoreFacing(a) gte_Address12(a); GTE("swc2 $24,0($12)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreCue(a) gte_Address12(a); GTE("swc2 $8,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_TransformOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0180001")
#define gte_Facing() GTE("nop"); GTE("nop"); GTE("cop2 0x1400006")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")
#define gte_AverageFour() GTE("nop"); GTE("nop"); GTE("cop2 0x168002E")
#define gte_FadeOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0780010")

/* Puts three points on the screen and gives the average of their depths; the fade by depth goes to the same word first. */
#define gte_RotateAverage3(a, b, c, sa, sb, sc, cue, flag, depth) \
    gte_LoadCorners(a, b, c); \
    gte_TransformThree(); \
    gte_StorePoints(sa, sb, sc); \
    gte_StoreCue(cue); \
    gte_StoreFlag(flag); \
    gte_AverageThree(); \
    gte_StoreAverageDepth(depth)

#endif
