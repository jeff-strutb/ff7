/* The geometry macros the pictures on the world map use beside those of world_gte.h: three points at once,
 * and one point loaded the way the exhaust of the models needs it. */
#ifndef PICTURE_GTE_H
#define PICTURE_GTE_H

#define gte_TakePointers(a, b, c) \
    __asm__ volatile("move $12,%0" : : "r"(a) : "$12"); \
    __asm__ volatile("move $13,%0" : : "r"(b) : "$13"); \
    __asm__ volatile("move $14,%0" : : "r"(c) : "$14")

#define gte_LoadV3(a, b, c) { \
    gte_TakePointers(a, b, c); \
    __asm__ volatile("lwc2 $0,0($12);lwc2 $1,4($12);lwc2 $2,0($13);lwc2 $3,4($13);lwc2 $4,0($14);lwc2 $5,4($14)"); }
/* One point, with the pointer moved by a statement of its own. */
#define gte_LoadPoint(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12"); \
    __asm__ volatile("lwc2 $0,0($12);lwc2 $1,4($12)"); }
#define gte_StoreXY3(a, b, c) { \
    gte_TakePointers(a, b, c); \
    __asm__ volatile("swc2 $12,0($12);swc2 $13,0($13);swc2 $14,0($14)" : : : "memory"); }
#define gte_StoreZ3(a, b, c) { \
    gte_TakePointers(a, b, c); \
    __asm__ volatile("swc2 $17,0($12);swc2 $18,0($13);swc2 $19,0($14)" : : : "memory"); }
#define gte_StoreZ(r) __asm__ volatile("move $12,%0;swc2 $19,0($12)" : : "r"(r) : "$12", "memory")

#endif
