/* The enemy skill Great Whirlwind: grains of dust are drawn in from the ground round about, and puffs of dust turn upward in the middle. In its
 * second form the whirlwind also crosses the field from side to side. */
/* effect_more.h has the stage's colour as three bytes. Its declaration is kept out of the way of the record below. */
#define stage_colour_red stageRedAsInEffectHeader
#include "../m_conf/effect_draws.h"
#undef stage_colour_red

#define GRAINS 311
#define GRAINS_TOGETHER 4
#define PICTURES 12
#define EFFECT_SOUND 32

/* One grain of dust on its way to the whirlwind. */
typedef struct {
    s16 vx, vy, vz;             /* 00 */
    s16 size;                   /* 06: 0x1000 is 1 */
} DustGrain;

/* The whirlwind. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 angle;                  /* 0C: where it is in its swing to the sides */
    s16 angleStep;              /* 0E */
    s16 reach;                  /* 10: how far away the grains start at the most */
    s16 width;                  /* 12: twice that */
    s16 size;                   /* 14: 0x1000 is 1 */
    s16 unk16;                  /* 16 */
    s16 speed;                  /* 18: how far it goes in each frame */
    s16 unk1A[3];               /* 1A */
} WhirlwindTask;

/* One puff that turns upward; the task for four grains has only the last field. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: on the axis it turns about */
    s16 angle;                  /* 0C */
    s16 angleStep;              /* 0E */
    s16 size;                   /* 10 */
    s16 radius;                 /* 12 */
    s16 rise;                   /* 14 */
    s16 radiusStep;             /* 16 */
    s16 firstGrain;             /* 18 */
    s16 unk1A[3];               /* 1A */
} PuffTask;

extern CVECTOR stage_colour_red;
extern s16 stage_fade_level;

extern u8 whirlwind_textures[];
extern SpriteFrameRequest whirlwind_puff_request;
extern SpriteFrameRequest whirlwind_grain_request;
extern void *whirlwind_packet_pointer;
extern MovingEffectTask *whirlwind_packet_task;
extern s32 whirlwind_crosses_field;
extern s32 whirlwind_targets;
extern s32 whirlwind_next_grain;
extern DustGrain whirlwind_grains[];
extern SVECTOR whirlwind_place;
extern SVECTOR whirlwind_path_place;
extern VECTOR whirlwind_way;
extern VECTOR whirlwind_side;
extern VECTOR whirlwind_step;

extern void GreatWhirlwindPacketBufferTask(void);

/*
 * @routine m_daisenp 801B00A8 DrawGreatWhirlwindPuff
 * WHAT IT DOES: Draws one puff that turns upward and moves it on.
 * HOW: An animated sprite that faces the camera, one picture for each frame, a little nearer than it is. It turns about the whirlwind's middle,
 *      further and further out, rises and grows. The task ends after its 12 pictures.
 * Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
 */
void DrawGreatWhirlwindPuff(void)
{
    SVECTOR turn;
    SVECTOR out;
    MATRIX matrix;
    PuffTask *puff;

    puff = (PuffTask *)RUNNING;
    whirlwind_puff_request.frame = puff->frame;
    turn.vx = 0;
    turn.vy = puff->angle;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    out.vx = puff->radius;
    out.vy = 0;
    out.vz = 0;
    ApplyMatrixSV(&matrix, &out, &out);
    out.vx += puff->place.vx;
    out.vy += puff->place.vy;
    out.vz += puff->place.vz;
    PlaceScaledBillboard(&out, puff->size, -(puff->size >> 2));
    DRAW_SPRITE(&whirlwind_puff_request, whirlwind_packet_pointer);
    if (puff->frame >= PICTURES - 1) {
        puff->state = -1;
    }
    if (!battle_paused) {
        puff->place.vy += puff->rise;
        puff->angle -= puff->angleStep;
        puff->size += puff->size >> 8;
        puff->radius += puff->radiusStep;
        puff->radiusStep += puff->radiusStep >> 4;
        puff->frame++;
    }
}

/*
 * @routine m_daisenp 801B0250 DrawGreatWhirlwindDust
 * WHAT IT DOES: Draws four grains of dust and moves them to the whirlwind.
 * HOW: In each frame each goes a 32nd of the way that is left to it. All four show the picture of the same frame. The task ends after 12 pictures.
 * Entry: nothing; the running task holds the first grain's number. Exit: the packet pointer moves on.
 */
void DrawGreatWhirlwindDust(void)
{
    VECTOR way;
    PuffTask *dust;
    s32 grain;
    s32 length;
    s32 i;

    dust = (PuffTask *)RUNNING;
    whirlwind_grain_request.frame = dust->frame;
    grain = dust->firstGrain;
    for (i = 0; i < GRAINS_TOGETHER; i++) {
        if (!battle_paused) {
            way.vx = whirlwind_place.vx - whirlwind_grains[grain].vx;
            way.vy = whirlwind_place.vy - whirlwind_grains[grain].vy;
            way.vz = whirlwind_place.vz - whirlwind_grains[grain].vz;
            length = VectorNormal(&way, &way);
            length = SquareRoot0(length) >> 5;
            whirlwind_grains[grain].vx += length * way.vx >> 12;
            whirlwind_grains[grain].vy += length * way.vy >> 12;
            whirlwind_grains[grain].vz += length * way.vz >> 12;
        }
        PlaceScaledBillboard((SVECTOR *)&whirlwind_grains[grain], whirlwind_grains[grain].size, -(whirlwind_grains[grain].size >> 2));
        DRAW_SPRITE(&whirlwind_grain_request, whirlwind_packet_pointer);
        grain++;
        if (grain >= GRAINS) {
            grain = 0;
        }
    }
    if (dust->frame >= PICTURES - 1) {
        dust->state = -1;
    }
    if (!battle_paused) {
        dust->frame++;
    }
}

/*
 * @routine m_daisenp 801B04AC RunGreatWhirlwind
 * WHAT IT DOES: Runs the whirlwind.
 * HOW: Frames 2 to 44 lay out four new grains on the ground round it, five in the second form, frames 5 to 49 start three puffs each. The stage gets
 *      dark in 8 frames and light again from frame 48 on. The targets are hit in frame 55, and the task ends after frame 60. In the second form it
 *      goes across the field and swings to both sides of its way. It stands still while the battle is paused.
 * Entry: nothing; the running task is the whirlwind. Exit: its place in the effect's global; grains and puffs run as tasks.
 */
void RunGreatWhirlwind(void)
{
    WhirlwindTask *whirlwind;
    PuffTask *part;
    s32 amount;
    s32 grain;
    s32 i;
    s32 count;
    s16 dark;

    if (!battle_paused) {
        whirlwind = (WhirlwindTask *)RUNNING;
        if (whirlwind->frame > 1 && whirlwind->frame < 45) {
            grain = whirlwind_next_grain;
            part = (PuffTask *)START(DrawGreatWhirlwindDust);
            part->firstGrain = grain;
            count = (whirlwind_crosses_field != 0) + 4;
            for (i = 0; i < count; i++) {
                amount = rand() % 0x1000 + 0x800;
                whirlwind_grains[grain].vx = whirlwind->place.vx + rand() % whirlwind->width - whirlwind->reach;
                whirlwind_grains[grain].vy = 0;
                whirlwind_grains[grain].vz = whirlwind->place.vz + rand() % whirlwind->width - whirlwind->reach;
                whirlwind_grains[grain].size = whirlwind->size * amount >> 12;
                grain++;
                if (grain >= GRAINS) {
                    grain = 0;
                }
            }
            whirlwind_next_grain = grain;
        }
        if (whirlwind->frame > 4 && whirlwind->frame < 50) {
            for (i = 0; i < 3; i++) {
                amount = rand() % 0xA00 + 0xC00;
                part = (PuffTask *)START(DrawGreatWhirlwindPuff);
                part->place = whirlwind->place;
                part->angle = (whirlwind_next_grain + i & 0xFFF) * 64;
                part->angleStep = rand() % 28 + 32;
                part->size = whirlwind->size * amount >> 12;
                if (whirlwind_crosses_field) {
                    part->radius = rand() % 110 + 32;
                    part->rise = -(rand() % 220 + 400);
                    part->radiusStep = rand() % 80 + 100;
                } else {
                    part->radius = rand() % 180 + 48;
                    part->rise = -(rand() % 260 + 500);
                    part->radiusStep = rand() % 100 + 120;
                }
            }
        }
        if (whirlwind->frame < 8) {
            stage_colour_red.r = stage_colour_red.g = stage_colour_red.b = 0;
            dark = whirlwind->frame * 256;
        } else if (whirlwind->frame >= 48) {
            dark = 0x800 - (whirlwind->frame - 48) * 170;
        } else {
            dark = 0x800;
        }
        if (whirlwind->frame == 55) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & whirlwind_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (whirlwind->frame >= 60) {
            dark = 0;
            whirlwind->state = -1;
        }
        stage_fade_level = dark;
        if (whirlwind_crosses_field) {
            whirlwind_path_place.vx += whirlwind_step.vx;
            whirlwind_path_place.vy = 0;
            whirlwind_path_place.vz += whirlwind_step.vz;
            i = rsin(whirlwind->angle);
            whirlwind->angle += whirlwind->angleStep;
            grain = whirlwind->speed * 8;
            amount = grain * i >> 12;
            whirlwind->place.vx = (amount * whirlwind_side.vx >> 12) + whirlwind_path_place.vx;
            whirlwind->place.vy = 0;
            whirlwind->place.vz = (amount * whirlwind_side.vz >> 12) + whirlwind_path_place.vz;
        }
        whirlwind_place = whirlwind->place;
        whirlwind->frame++;
    }
}

/*
 * @routine m_daisenp 801B0B18 BeginGreatWhirlwind
 * WHAT IT DOES: Sets the whirlwind up at the middle of the targets.
 * HOW: In the second form it takes a point by chance beside the middle and the one opposite as the ends of its way, which it crosses in 60 frames,
 *      and it is larger. The side it swings to is at right angles to the way. The task ends itself.
 * Entry: nothing; the targets and the form in the effect's globals. Exit: the whirlwind runs as a task; its way, its side and its step.
 */
void BeginGreatWhirlwind(void)
{
    SVECTOR from;
    SVECTOR to;
    WhirlwindTask *whirlwind;
    s32 reach;
    s32 width;
    s32 length;

    whirlwind = (WhirlwindTask *)RUNNING;
    whirlwind->state = -1;
    whirlwind = (WhirlwindTask *)START(RunGreatWhirlwind);
    GetTargetsCentre(whirlwind_targets, &whirlwind->place);
    whirlwind->place.vy = 0;
    if (whirlwind_crosses_field) {
        whirlwind->angle = rand() % 0x1000;
        whirlwind->angleStep = rand() % 96 + 72;
        whirlwind->reach = 0xD80;
        whirlwind->width = whirlwind->reach * 2;
        whirlwind->size = 0x2507;
        reach = 0x7E0;
        width = reach * 2;
        from.vx = (rand() % width - reach) * 3;
        from.vz = (rand() % width - reach) * 3;
        to.vx = whirlwind->place.vx - from.vx;
        to.vy = 0;
        to.vz = whirlwind->place.vz - from.vz;
        from.vx = whirlwind->place.vx + from.vx;
        from.vy = 0;
        from.vz = whirlwind->place.vz + from.vz;
        whirlwind_path_place = from;
        whirlwind->place = whirlwind_path_place;
        whirlwind_way.vx = to.vx - from.vx;
        whirlwind_way.vy = 0;
        whirlwind_way.vz = to.vz - from.vz;
        length = VectorNormal(&whirlwind_way, &whirlwind_way);
        length = SquareRoot0(length) / 60;
        whirlwind_side.vx = -whirlwind_way.vz;
        whirlwind_side.vy = 0;
        whirlwind_side.vz = whirlwind_way.vx;
        whirlwind_step.vx = length * whirlwind_way.vx >> 12;
        whirlwind_step.vy = 0;
        whirlwind_step.vz = length * whirlwind_way.vz >> 12;
        whirlwind->speed = length;
    } else {
        whirlwind->reach = 0x900;
        whirlwind->width = whirlwind->reach * 2;
        whirlwind->size = 0x1EA0;
    }
    whirlwind_place = whirlwind->place;
}

/*
 * @routine m_daisenp 801B0E38 StartGreatWhirlwind
 * WHAT IT DOES: Starts the whirlwind in the form that was chosen before.
 * HOW: Starts the task that changes the drawing buffers, sends the textures to video RAM, starts the task that sets the whirlwind up and plays the
 *      sound.
 * Entry: targets as bits, attacker. Exit: the targets and the first grain's number in the effect's globals.
 */
void StartGreatWhirlwind(s32 targets, s32 attacker)
{
    whirlwind_packet_task = START(GreatWhirlwindPacketBufferTask);
    EffectTexturesLoad(whirlwind_textures, 0, 0, 0);
    StartEffectTask(BeginGreatWhirlwind);
    whirlwind_targets = targets;
    whirlwind_next_grain = 0;
    PlayEffectSound(EFFECT_SOUND, GetTargetsSoundPan(targets), 362);
}
