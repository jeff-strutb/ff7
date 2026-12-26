/* The same code as mini/highway/triangles.c, with the addresses of jet (tools/clone.py). */
#include "ff7.h"
#include "gte.h"
#define gte_StoreScreen(r) __asm__ volatile("swc2 $12,0(%0);swc2 $13,4(%0);swc2 $14,8(%0)" : : "r"(r) : "memory")

/*
 * @routine jet 800A84A4 ProjectCoasterTriangle
 * WHAT IT DOES: puts the three corners of a triangle on the screen.
 * HOW: all three together.
 * Entry: the points, and where their places on the screen go. Exit: three pairs of x and y.
 */
void ProjectCoasterTriangle(SVECTOR *points, s32 *screen)
{
    gte_ldv3c(points);
    gte_rtpt();
    gte_StoreScreen(screen);
}
