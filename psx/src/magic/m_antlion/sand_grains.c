/* The grains that fly up from the turning sand. */
/* @build new early */
#include "whirlsand.h"

#define GRAIN_SIZE 2
#define FULL_LIGHT 10                   /* frames before a grain gets darker */
#define FADING 5

/* What a grain is moved and drawn with. */
typedef struct {
    SVECTOR place;              /* 00 */
    MATRIX matrix;              /* 08 */
    s32 depth;                  /* 28 */
    s32 cue;                    /* 2C */
    s32 flag;                   /* 30 */
} GrainWork;

extern CVECTOR whirlsand_grain_colour;
extern GrainWork *whirlsand_grain_work;
extern s32 whirlsand_grain_amount;

/*
 * @routine m_antlion 801B3708 DrawWhirlsandGrain
 * WHAT IT DOES: Draws one grain as a square of two by two and moves it on.
 * HOW: Each frame it turns a little round the pit's middle and rises, with seven eighths of the last frame's speed. It ends after 15 frames, darker
 *      in the last five.
 * Entry: nothing; the running task is the grain. Exit: the battle's packet pointer moves on when the grain can be seen.
 */
void DrawWhirlsandGrain(void)
{
    MovingEffectTask *task;
    POLY_F4 *packet;
    s32 n;

    task = &effect_tasks[current_effect_task];
    packet = battle_packet_pointer;
    n = task->frame;
    if (n < FULL_LIGHT) {
        setColour0(packet, *(u32 *)&whirlsand_grain_colour);
    } else {
        n -= FULL_LIGHT;
        if (n < FADING) {
            DpqColor(&whirlsand_grain_colour, (n << 12) / FADING, (CVECTOR *)&packet->r0);
            packet->code = 42;
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&whirlsand_view);
    SetTransMatrix(&whirlsand_view);
    whirlsand_grain_work->depth = RotTransPers(&task->place, (u32 *)&packet->x0, &whirlsand_grain_work->cue, &whirlsand_grain_work->flag);
    if (!(whirlsand_grain_work->flag & TOO_FAR_OUT)) {
        packet->tag = 0x5000000;
        packet->x2 = packet->x0;
        packet->x1 = packet->x3 = packet->x2 + GRAIN_SIZE;
        packet->y1 = packet->y0;
        packet->y2 = packet->y3 = packet->y1 + GRAIN_SIZE;
        AddPrim(&battle_frame->depths[whirlsand_grain_work->depth >> 2], packet);
        battle_packet_pointer = packet + 1;
    }
    if (!battle_paused) {
        task->frame++;
        whirlsand_grain_work->place.vx = 0;
        whirlsand_grain_work->place.vy = 0x80;
        whirlsand_grain_work->place.vz = 0;
        RotMatrix(&whirlsand_grain_work->place, &whirlsand_grain_work->matrix);
        whirlsand_grain_work->place.vx = task->place.vx;
        whirlsand_grain_work->place.vy = task->place.vy + task->step.vy;
        whirlsand_grain_work->place.vz = task->place.vz;
        ApplyMatrixSV(&whirlsand_grain_work->matrix, &whirlsand_grain_work->place, &task->place);
        task->step.vy = task->step.vy * 7 >> 3;
    }
}

/*
 * @routine m_antlion 801B3910 StartWhirlsandGrains
 * WHAT IT DOES: Starts the grains, up to three in each frame.
 * HOW: The number follows the opening and the closing of the pit. A grain starts at a random place inside the pit, on the sand.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void StartWhirlsandGrains(void)
{
    MovingEffectTask *task;
    MovingEffectTask *grain;
    s32 amount;
    s32 share;
    s32 distance;
    s32 angle;
    s32 n;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        n = task->frame;
        if (n < OPENING) {
            share = (n << 12) / OPENING;
            amount = share * 768 >> 12;
        } else {
            n -= OPENING;
            if (n < OPEN) {
                amount = 768;
            } else {
                n -= OPEN;
                if (n >= CLOSING) {
                    task->state = -1;
                    return;
                }
                share = (n << 12) / CLOSING;
                amount = (0x1000 - share) * 768 >> 12;
            }
        }
        whirlsand_grain_amount += amount;
        while (amount >= 256) {
            grain = &effect_tasks[StartEffectTask(DrawWhirlsandGrain)];
            angle = rand() & 0xFFF;
            distance = (whirlsand_radius << 12 >> 12) * (rand() & 0xFFF) >> 12;
            grain->place.vx = rsin(angle) * distance >> 12;
            grain->place.vz = rcos(angle) * distance >> 12;
            grain->place.vy = GetWhirlsandDepth(&grain->place);
            grain->step.vy = -(rand() % 100 + 200);
            amount -= 256;
        }
        task->frame++;
    }
}
