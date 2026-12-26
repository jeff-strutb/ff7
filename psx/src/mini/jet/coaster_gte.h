/* The geometry macros in the form this program was built with: each takes its pointer over into $12 first, and each
 * counts as a write to memory, so that what the pointer came from is read again for the next one. The commands
 * themselves are in gte.h. */
#ifndef COASTER_GTE_H
#define COASTER_GTE_H

#define gte_SetRot(r) __asm__ volatile("move $12,%0;lw $13,0($12);lw $14,4($12);ctc2 $13,$0;ctc2 $14,$1;lw $13,8($12);lw $14,12($12);lw $15,16($12);ctc2 $13,$2;ctc2 $14,$3;ctc2 $15,$4" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_SetTrans(r) __asm__ volatile("move $12,%0;lw $13,20($12);lw $14,24($12);ctc2 $13,$5;lw $15,28($12);ctc2 $14,$6;ctc2 $15,$7" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
/* a VECTOR of small values as vector 0 */
#define gte_LoadLongV0(r) __asm__ volatile("move $12,%0;lhu $14,4($12);lhu $13,0($12);sll $14,$14,16;or $13,$13,$14;mtc2 $13,$0;lwc2 $1,8($12)" : : "r"(r) : "$12", "$13", "$14", "memory")
/* a column of a matrix */
#define gte_LoadColumn(r) __asm__ volatile("move $12,%0;lhu $13,0($12);lhu $14,6($12);lhu $15,12($12);mtc2 $13,$9;mtc2 $14,$10;mtc2 $15,$11" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreColumn(r) __asm__ volatile("move $12,%0;mfc2 $13,$9;mfc2 $14,$10;mfc2 $15,$11;sh $13,0($12);sh $14,6($12);sh $15,12($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreLong(r) __asm__ volatile("move $12,%0;swc2 $9,0($12);swc2 $10,4($12);swc2 $11,8($12)" : : "r"(r) : "$12", "memory")

/* puts the matrix `from` into the space of the matrix `by`: its turn and its place go to `to` */
#define PUT_IN_SPACE(by, from, to) { \
    gte_SetRot(by); \
    gte_LoadColumn(from); \
    gte_rtir(); \
    gte_StoreColumn(to); \
    gte_LoadColumn((u8 *)(from) + 2); \
    gte_rtir(); \
    gte_StoreColumn((u8 *)(to) + 2); \
    gte_LoadColumn((u8 *)(from) + 4); \
    gte_rtir(); \
    gte_StoreColumn((u8 *)(to) + 4); \
    gte_SetTrans(by); \
    gte_LoadLongV0((u8 *)(from) + 20); \
    gte_rt(); \
    gte_StoreLong((u8 *)(to) + 20); \
}

/* what the hand-written triangle routines take from the processor's registers by themselves */
#define gte_PutColour(v) __asm__ volatile("mtc2 %0,$6" : : "r"(v))
#define gte_KeepCue(v) __asm__ volatile("mfc2 %0,$8;nop" : "=r"(v))
#define gte_ReadClip(v) __asm__ volatile("mfc2 %0,$24;nop" : "=r"(v))
#define gte_ReadDepth(v) __asm__ volatile("mfc2 %0,$7;nop" : "=r"(v))
#define gte_ReadColour(v) __asm__ volatile("mfc2 %0,$22;nop" : "=r"(v))

#endif
