/* The same code as magic/m_hades/ring_mesh.c, with the addresses of m_night (tools/clone.py). */
#include "ff7.h"
#define SetFastStack(top) \
    __asm__ volatile("move $8,%0" : : "r"(top) : "$8", "memory"); \
    __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); \
    __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); \
    __asm__ volatile("move $29,$8" : : : "$8", "memory")
#define ResetStack() \
    __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); \
    __asm__ volatile("lw $29,0($29)" : : : "$8", "memory")
#define FAST_STACK_TOP 0x1F8003FC
typedef union {
    u32 word;
    CVECTOR part;
} Shade;
typedef struct {
    Shade end;                  /* 00 */
    Shade start;                /* 04 */
    Shade now;                  /* 08: where the ribbon is drawn */
    Shade last;                 /* 0C: one piece before */
} RibbonShades;
typedef union {
    u16 word;
    struct { u8 u, v; } at;
} TexturePoint;
typedef struct {
    s32 *model;                 /* 000 */
    u32 *order;                 /* 004 */
    s32 shift;                  /* 008: taken from 14 to make a depth coarser */
    void *packet;               /* 00C */
    s32 texturePage;            /* 010 */
    s32 facing;                 /* 014 */
    s32 unk018;                 /* 018 */
    s32 depth;                  /* 01C */
    s32 lastDepth;              /* 020: of the ribbon's edge before */
    s32 flag;                   /* 024 */
    SVECTOR corners[4];         /* 028: of a face; for a ribbon the way to its two sides and the point it goes through */
    SVECTOR edge[4];            /* 048: the ribbon's points across */
    u32 screen[8];              /* 068: the same on the screen */
    u32 lastScreen[8];          /* 088: those of the edge before */
    RibbonShades outer;         /* 0A8 */
    RibbonShades inner;         /* 0B8 */
    SVECTOR turn;               /* 0C8 */
    MATRIX matrix;              /* 0D0 */
    u8 unk0F0[0x20];            /* 0F0 */
    VECTOR sides[2];            /* 110: two sides of a triangle */
    TexturePoint uv[4];         /* 130 */
    Shade ringColour;           /* 138 */
    Shade nextRingColour;       /* 13C */
} HadesWork;
extern void *DrawNightmareStreak(HadesWork *work, s32 part);
#include "gte.h"
s32 *DrawNightmareStreakFaces(HadesWork *work, u8 *points, s32 *list, s32 part);

/*
 * @routine m_night 801B0E58 DrawNightmareStreak
 * WHAT IT DOES: Draws one streak.
 * HOW: The mesh has shaded quads only, so the three empty lists before them are skipped. The stack is in the fast RAM
 *      while they are drawn.
 * Entry: the working memory with model, order table, shift, packet pointer and the two colours; how far the first colour goes to
 *        the second. Exit: the place behind the last packet.
 */
void *DrawNightmareStreak(HadesWork *work, s32 part)
{
    u8 *points;
    s32 *list;

    points = (u8 *)(work->model + 1);
    list = (s32 *)(points + *work->model);
    work->texturePage = *list & ~0xFFFF;
    SetFastStack(FAST_STACK_TOP);
    DrawNightmareStreakFaces(work, points, list + 3, part);
    ResetStack();
    return work->packet;
}
