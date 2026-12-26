/* The same code as magic/m_jibaku2/blast_pieces.c, with the addresses of m_jibasiri (tools/clone.py). */
#define PlayEffectSound playSoundAsInEffectMoreHeader
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrixYXZ(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef PlayEffectSound
extern s32 StartDrawTask(void (*task)(void));
extern ModelDrawRequest jibasiri_whirl_request;
extern VECTOR jibasiri_whirl_scale;
extern void *jibasiri_packet_pointer;

/*
 * @routine m_jibasiri 801B0180 DrawJibasiriWhirl
 * WHAT IT DOES: Draws one whirl at the ground.
 * HOW: A model that turns round its upright axis, grows and gets darker for 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawJibasiriWhirl(void)
{
    SVECTOR turn;
    MATRIX screen;
    MATRIX world;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->frame << 6;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    jibasiri_whirl_scale.vx = jibasiri_whirl_scale.vz = task->frame * 256 + 0x3000;
    jibasiri_whirl_scale.vy = task->frame * 256 + 0x2000;
    ScaleMatrix(&world, &jibasiri_whirl_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    jibasiri_whirl_request.fade = 128 - task->frame * 4;
    jibasiri_packet_pointer = DrawEffectModel(&jibasiri_whirl_request, battle_frame->depths, 12, jibasiri_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}
