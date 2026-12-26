/* The geometry macros in the form this part was built with: each takes its pointer over into $12 first. */
#ifndef WORLD_2_GTE_H
#define WORLD_2_GTE_H

#define gte_LoadV0(r) __asm__ volatile("move $12,%0;lwc2 $0,0($12);lwc2 $1,4($12)" : : "r"(r) : "$12")
#define gte_StoreXY(r) __asm__ volatile("move $12,%0;swc2 $14,0($12)" : : "r"(r) : "$12", "memory")
#define gte_StoreDepth(r) __asm__ volatile("move $12,%0;mfc2 $13,$19;nop;sra $13,$13,2;sw $13,0($12)" : : "r"(r) : "$12", "$13", "memory")
#define gte_StoreVector(r) __asm__ volatile("move $12,%0;swc2 $25,0($12);swc2 $26,4($12);swc2 $27,8($12)" : : "r"(r) : "$12", "memory")

#endif
