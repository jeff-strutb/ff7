/* The geometry macros the chocobo race adds to those of gte.h: most of them take one pointer for a
 * whole primitive or for a row of values. */
#ifndef CHOCOBO_GTE_H
#define CHOCOBO_GTE_H

/* the three corners of a POLY_G3 or the first three of a POLY_G4 */
#define gte_stsxy3_g3(p) __asm__ volatile("swc2 $12,8(%0);swc2 $13,16(%0);swc2 $14,24(%0)" : : "r"(p) : "memory")
/* the depths of three and of four corners */
#define gte_stsz3c(r) __asm__ volatile("swc2 $17,0(%0);swc2 $18,4(%0);swc2 $19,8(%0)" : : "r"(r) : "memory")
#define gte_stsz4c(r) __asm__ volatile("swc2 $16,0(%0);swc2 $17,4(%0);swc2 $18,8(%0);swc2 $19,12(%0)" : : "r"(r) : "memory")
/* the flags of the last command, into a variable */
#define gte_getflg(v) __asm__ volatile("cfc2 %0,$31;nop" : "=r"(v))
#define gte_nop() __asm__ volatile("nop")

#endif
