/* The colour tables of the ground, one for each step of distance, that go to a dark blue. */
#include "ff7.h"

extern s32 water_fog_added[16];
extern s32 water_fog_scale[16];
extern SVECTOR water_fog_colours[256];
extern s32 water_fog_noise[256];
extern u16 water_fog_table[256];

s32 GetWorldRandom(void);
void StoreImage(RECT *, u16 *);
void LoadImage(RECT *, u16 *);
s32 DrawSync(s32);
void SetRotMatrix(MATRIX *);
void SetTransMatrix(MATRIX *);
void RotTrans(SVECTOR *, VECTOR *, s32 *);

/*
 * @routine world 800B0250 InitUnderwaterFog
 * WHAT IT DOES: Reads the 256 colours at 0,480 of the video memory, from which the tables are made.
 * HOW: Each becomes a vector of red, green and blue, with 0x400 for one step of a colour. Each also gets a random
 *      number from 0 to 1020 that is added before the steps are cut off, so that the tables do not band.
 * Entry: nothing. Exit: water_fog_colours and water_fog_noise.
 */
void InitUnderwaterFog(void)
{
    RECT rect;
    u16 *colour;
    SVECTOR *vector;
    SVECTOR *end;
    s32 i;

    rect.x = 0;
    rect.y = 480;
    rect.w = 256;
    rect.h = 1;
    StoreImage(&rect, water_fog_table);
    DrawSync(0);
    colour = water_fog_table;
    end = &water_fog_colours[256];
    for (vector = water_fog_colours; vector < end; vector++) {
        vector->vx = *colour << 10 & 0x7C00;
        vector->vy = *colour << 5 & 0x7C00;
        vector->vz = *colour & 0x7C00;
        colour++;
    }
    for (i = 0; i < 256; i++) {
        water_fog_noise[i] = GetWorldRandom() * 4;
    }
}

/*
 * @routine world 800B0334 MakeUnderwaterFog
 * WHAT IT DOES: Makes the colour table of one step and puts it into the video memory below the first.
 * HOW: The geometry processor scales every colour by water_fog_scale / 128 and adds water_fog_added / 128 of four steps to the
 *      blue. The random part is added and the three parts are packed again.
 * Entry: the step, 0 to 15. Exit: line 480 + step of the video memory.
 */
void MakeUnderwaterFog(s32 step)
{
    VECTOR mixed;
    MATRIX matrix;
    RECT rect;
    s32 flag;
    u16 *colour;
    s32 *noise;
    SVECTOR *vector;
    SVECTOR *end;
    s32 extra;

    rect.x = 0;
    rect.y = step + 480;
    rect.w = 256;
    rect.h = 1;
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = water_fog_scale[step] << 5;
    matrix.m[0][1] = matrix.m[0][2] = matrix.m[1][0] = matrix.m[1][2] = matrix.m[2][0] = matrix.m[2][1] = 0;
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = water_fog_added[step] << 5;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    colour = water_fog_table;
    noise = water_fog_noise;
    end = &water_fog_colours[256];
    for (vector = water_fog_colours; vector < end; vector++) {
        RotTrans(vector, &mixed, &flag);
        extra = *noise++;
        mixed.vx += extra;
        mixed.vy += extra;
        mixed.vz += extra;
        *colour++ = (mixed.vx >> 10 & 0x1F) | (mixed.vy >> 5 & 0x3E0) | (mixed.vz & 0x7C00);
    }
    LoadImage(&rect, water_fog_table);
}
