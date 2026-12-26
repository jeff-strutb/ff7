/* The geometry macros in the form the chase was built with: each takes its pointer over into $12 first. */
#ifndef HIGHWAY_GTE_H
#define HIGHWAY_GTE_H

#define gte_ReadV0(r) __asm__ volatile("move $12,%0;lwc2 $0,0($12);lwc2 $1,4($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_ReadL0(r) __asm__ volatile("move $12,%0;lhu $14,4($12);lhu $13,0($12);sll $14,$14,16;or $13,$13,$14;mtc2 $13,$0;lwc2 $1,8($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_ReadColumn(r) __asm__ volatile("move $12,%0;lhu $13,0($12);lhu $14,6($12);lhu $15,12($12);mtc2 $13,$9;mtc2 $14,$10;mtc2 $15,$11" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_WriteColumn(r) __asm__ volatile("move $12,%0;mfc2 $13,$9;mfc2 $14,$10;mfc2 $15,$11;sh $13,0($12);sh $14,6($12);sh $15,12($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_WriteVector(r) __asm__ volatile("move $12,%0;swc2 $9,0($12);swc2 $10,4($12);swc2 $11,8($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_WriteShort(r) __asm__ volatile("move $12,%0;mfc2 $13,$9;mfc2 $14,$10;mfc2 $15,$11;sh $13,0($12);sh $14,2($12);sh $15,4($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_WriteXY(r) __asm__ volatile("move $12,%0;swc2 $14,0($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_WriteDepth(r) __asm__ volatile("move $12,%0;mfc2 $13,$19;nop;sra $13,$13,2;sw $13,0($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")

#define gte_UseRotation(r) __asm__ volatile("move $12,%0;lw $13,0($12);lw $14,4($12);ctc2 $13,$0;ctc2 $14,$1;lw $13,8($12);lw $14,12($12);lw $15,16($12);ctc2 $13,$2;ctc2 $14,$3;ctc2 $15,$4" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_UsePlace(r) __asm__ volatile("move $12,%0;lw $13,20($12);lw $14,24($12);ctc2 $13,$5;lw $15,28($12);ctc2 $14,$6;ctc2 $15,$7" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")

#define gte_Project() __asm__ volatile("nop;nop;cop2 0x0180001")
#define gte_TurnColumn() __asm__ volatile("nop;nop;cop2 0x049E012")
#define gte_TurnAndMove() __asm__ volatile("nop;nop;cop2 0x0480012")

/* out = a applied after b, turn and place */
#define gte_JoinMatrix(a, b, out) \
    gte_UseRotation(a); \
    gte_ReadColumn(b); gte_TurnColumn(); gte_WriteColumn(out); \
    gte_ReadColumn((char *)(b) + 2); gte_TurnColumn(); gte_WriteColumn((char *)(out) + 2); \
    gte_ReadColumn((char *)(b) + 4); gte_TurnColumn(); gte_WriteColumn((char *)(out) + 4); \
    gte_UsePlace(a); \
    gte_ReadL0((char *)(b) + 20); gte_TurnAndMove(); gte_WriteVector((char *)(out) + 20)

#endif
