/* The same code as magic/m_queig/rocks.c, with the addresses of m_queir (tools/clone.py). */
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
extern s32 StartEffectTask(void (*task)(void));
#include "gte.h"
#define RUNNING(type) ((type *)&effect_tasks[current_effect_task])
#define QUAD_COLOUR 0x2C808080
#define QUAD_HALF_CLEAR 0x2E000000
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[3];               /* 0C */
    s16 picture;                /* 12: where the picture begins in the texture */
    s16 size;                   /* 14 */
    s16 speed;                  /* 16: upwards is below 0 */
    s16 pull;                   /* 18: added to the speed */
    s16 unk1A[3];               /* 1A */
} StoneTask;
typedef struct {
    s16 x, y;                   /* 00: from its place to its corner */
    u8 u, v;                    /* 04 */
    u8 width, height;           /* 06 */
    u32 colour;                 /* 08 */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} StonePicture;
extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);
extern void *DrawEffectSprite(StonePicture *picture, u32 *order, s32 shift, void *packet);
extern StonePicture quake2_stone_request;
extern MATRIX quake2_stone_matrix;
extern void *quake2_packet;

/*
 * @routine m_queir 801B1894 DrawQuake2Stone
 * WHAT IT DOES: Draws one stone that flies up from the ground.
 * HOW: A picture that always faces the camera. Its speed changes by the task's pull. From the fifth of its eight frames on it gets darker.
 * Entry: nothing; the running task holds place, picture, size, speed and pull. Exit: the packet pointer moves on.
 */
void DrawQuake2Stone(void)
{
    StoneTask *task;
    u32 colour;

    task = RUNNING(StoneTask);
    quake2_stone_request.u = task->picture;
    quake2_stone_matrix.m[0][0] = task->size;
    quake2_stone_matrix.m[1][1] = task->size;
    PlaceBillboard(&task->place, -(task->size >> 4), &quake2_stone_matrix);
    SetRotMatrix(&quake2_stone_matrix);
    SetTransMatrix(&quake2_stone_matrix);
    if (task->frame >= 4) {
        colour = QUAD_COLOUR | QUAD_HALF_CLEAR;
        colour -= (task->frame - 4) * 0x202020;
        quake2_stone_request.colour = colour;
    }
    quake2_packet = DrawEffectSprite(&quake2_stone_request, battle_frame->depths, 12, quake2_packet);
    if (!battle_paused) {
        task->place.vy += task->speed;
        task->speed += task->pull;
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        }
    }
}
