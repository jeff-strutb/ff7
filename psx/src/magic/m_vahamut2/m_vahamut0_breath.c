/* The same code as magic/m_vahamut0/breath.c, with the addresses of m_vahamut2 (tools/clone.py). */
#include "ff7.h"
extern void *battle_packet_pointer;
extern s32 RotTransPers3(SVECTOR *a, SVECTOR *b, SVECTOR *c, u32 *sa, u32 *sb, u32 *sc, s32 *cue, s32 *flag);
extern SVECTOR neo_bahamut_ray_corners[3];

/*
 * @routine m_vahamut2 801B577C ProjectNeoBahamutRay
 * WHAT IT DOES: Begins the packet of one streak of light.
 * HOW: Projects the three points of the streak's own small shape through the matrix that is set.
 * Entry: nothing. Exit: the packet, still without its colours; the packet pointer moves on.
 */
POLY_G3 *ProjectNeoBahamutRay(void)
{
    POLY_G3 *triangle;
    s32 cue;
    s32 flag;

    triangle = battle_packet_pointer;
    RotTransPers3(&neo_bahamut_ray_corners[0], &neo_bahamut_ray_corners[1], &neo_bahamut_ray_corners[2], (s32 *)&triangle->x0, (s32 *)&triangle->x1, (s32 *)&triangle->x2,
        &cue, &flag);
    triangle->tag = 0x06000000;
    battle_packet_pointer = triangle + 1;
    return triangle;
}
