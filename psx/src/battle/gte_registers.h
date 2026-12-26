/* Single registers of the geometry processor, for the routines that were written in assembly. */
#ifndef GTE_REGISTERS_H
#define GTE_REGISTERS_H

/* Data registers: 0 to 5 three points, 6 a colour, 7 the depth for the drawing list, 8 the share of the far colour,
 * 12 to 14 the points on the screen, 20 to 22 colours, 24 which way a face is seen. */
#define gte_mtc2(value, reg) __asm__ volatile("mtc2 %0,$" #reg : : "r"(value))
#define gte_mfc2(value, reg) __asm__ volatile("mfc2 %0,$" #reg ";nop" : "=r"(value))
#define gte_lwc2(reg, from) __asm__ volatile("lwc2 $" #reg ",0(%0)" : : "r"(from))
#define gte_swc2(reg, to) __asm__ volatile("swc2 $" #reg ",0(%0)" : : "r"(to) : "memory")

/* Control registers: 0 to 4 the turn, 7 how far away, 31 what went wrong. */
#define gte_ctc2(value, reg) __asm__ volatile("ctc2 %0,$" #reg : : "r"(value))
#define gte_cfc2(value, reg) __asm__ volatile("cfc2 %0,$" #reg ";nop" : "=r"(value))

#endif
