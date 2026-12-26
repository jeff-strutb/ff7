/* The rain on a battle's stage. */
#include "battle_effects.h"

#define DROPS 256
#define FALLS 0
#define SPLASH_ENDS 8

/* What a drop does. */
typedef struct {
    u8 state;                           /* 0x0  0 falls; from 1 on the pictures of its splash */
    u8 u;                               /* 0x1  where the splash's picture stands in the texture */
} DropState;

typedef struct {
    Node drops[DROPS];                  /* 0x0000 */
    u8 unk3400[0x400];                  /* 0x3400 */
    DropState states[DROPS];            /* 0x3800 */
} StageRain;

extern SVECTOR rainSplashCorners[];
extern SVECTOR rainStreakEnds[];
extern StageRain stageRain;

void *DrawRainSplash(u32 *order, s16 u);
void *DrawRainStreak(u32 **order);

/*
 * @routine battle 800C57B0 SetupStageRain
 * WHAT IT DOES: Gives the 256 drops of the rain their first places.
 * HOW: All start high up, each at another height and another place around the middle of the stage.
 * Entry: nothing. Exit: stageRain.
 */
void SetupStageRain(void)
{
    s32 i;
    Node *drop = stageRain.drops;
    DropState *state = stageRain.states;

    for (i = 0; i < DROPS; i++) {
        drop->place.vx = (AiRandomWord() & 0x3FFF) - 0x2000;
        drop->place.vy = -10000 - AiRandomWord() / 2;
        drop->place.vz = (AiRandomWord() & 0x3FFF) - 0x2000;
        drop->turn.vx = 0;
        drop->turn.vy = 0;
        drop->turn.vz = 0;
        drop->parent = &battle_camera_matrix;
        drop++;
        state->state = 0;
        state->u = 0;
        state++;
    }
}

/*
 * @routine battle 800C5864 DrawStageRain
 * WHAT IT DOES: Lets the rain fall and draws it.
 * HOW: A drop falls 400 each picture. Below the ground it becomes a splash of seven pictures on the ground, then it starts
 *      again from above.
 * Entry: nothing. Exit: nothing.
 */
void DrawStageRain(void)
{
    s32 i;
    Node *drop = stageRain.drops;
    DropState *state = stageRain.states;

    for (i = 0; i < DROPS; i++) {
        switch (state->state) {
        case FALLS:
            if (drop->place.vy > 0) {
                state->state = 1;
            } else {
                drop->place.vy += 400;
            }
            break;
        case SPLASH_ENDS:
            state->state = 0;
            drop->place.vy = -10000 - AiRandomWord() / 2;
            break;
        default:
            drop->place.vy = 0;
            break;
        }
        RotMatrixYXZ(&drop->turn, &drop->m);
        ApplyChildMatrix(drop);
        if (state->state == FALLS) {
            battle_packet_pointer = DrawRainStreak((u32 **)battle_frame->depths);
        } else {
            state->state++;
            state->u += 32;
            battle_packet_pointer = DrawRainSplash(&battle_frame->layers[2], state->u);
        }
        drop++;
        state++;
    }
}

/*
 * @routine battle 800C59B8 DrawRainSplash
 * WHAT IT DOES: Draws the splash of a drop on the ground.
 * HOW: A polygon of the picture whose corners are projected with the drop's place.
 * Entry: the layer, the picture's place in the texture. Exit: the end of the packets.
 */
void *DrawRainSplash(u32 *order, s16 u)
{
    POLY_FT4 *poly = battle_packet_pointer;

    SetPolyFT4(poly);
    poly->tpage = 650;
    poly->clut = GetClut(320, 510);
    poly->r0 = 128;
    poly->g0 = 128;
    poly->b0 = 128;
    RotTransPers4(&rainSplashCorners[0], &rainSplashCorners[1], &rainSplashCorners[2], &rainSplashCorners[3], (s32 *)&poly->x0, (s32 *)&poly->x1,
                  (s32 *)&poly->x2, (s32 *)&poly->x3, &WORK_A, &WORK_C);
    poly->u0 = u;
    poly->v0 = 160;
    poly->u1 = u + 32;
    poly->v1 = 160;
    poly->u2 = u;
    poly->v2 = 192;
    poly->u3 = u + 32;
    poly->v3 = 192;
    addPrim(order, poly);
    return poly + 1;
}

/*
 * @routine battle 800C5ADC DrawRainStreak
 * WHAT IT DOES: Draws a drop that falls.
 * HOW: A line from almost black to grey, sorted in by the depth of its end.
 * Entry: the list by depth. Exit: the end of the packets.
 */
void *DrawRainStreak(u32 **order)
{
    LINE_G2 *line = battle_packet_pointer;
    s32 cue;
    s32 flag;
    s32 depth;
    s32 place;

    SetLineG2(line);
    RotTransPers(&rainStreakEnds[0], (s32 *)&line->x0, &cue, &flag);
    depth = RotTransPers(&rainStreakEnds[1], (s32 *)&line->x1, &cue, &flag) >> 2;
    line->r1 = 128;
    line->g1 = 128;
    line->b1 = 128;
    line->r0 = 1;
    line->g0 = 1;
    line->b0 = 1;
    if (depth >= 2) {
        place = depth;
        if (place > 4096) {
            place = 4096;
        }
    } else {
        place = 2;
    }
    addPrim(order[place], line);
    return line + 1;
}
