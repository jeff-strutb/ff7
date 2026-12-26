/* The geometry macros in the form this program was built with: each takes its pointer over into $12 first. */
#ifndef ENDING_GTE_H
#define ENDING_GTE_H

#define gte_LoadRotation(r) __asm__ volatile("move $12,%0;lw $13,0($12);lw $14,4($12);ctc2 $13,$0;ctc2 $14,$1;lw $13,8($12);lw $14,12($12);lw $15,16($12);ctc2 $13,$2;ctc2 $14,$3;ctc2 $15,$4" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadV0(r) __asm__ volatile("move $12,%0;lwc2 $0,0($12);lwc2 $1,4($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadOuterFirst(r) __asm__ volatile("move $12,%0;lw $13,0($12);lw $14,4($12);ctc2 $13,$0;lw $15,8($12);ctc2 $14,$2;ctc2 $15,$4" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadOuterSecond(r) __asm__ volatile("move $12,%0;lwc2 $11,8($12);lwc2 $9,0($12);lwc2 $10,4($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_StoreVector(r) __asm__ volatile("move $12,%0;swc2 $25,0($12);swc2 $26,4($12);swc2 $27,8($12)" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_OuterProduct() __asm__ volatile("nop;nop;cop2 0x178000C")      /* with 12 bits of fraction */

#endif
