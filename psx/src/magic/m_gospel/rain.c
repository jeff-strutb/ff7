/* The rain of Great Gospel: 300 places for drops and splashes, one task that runs them all, and the task that lets them fall. White discs that
 * nothing starts are here too. */
#include "gospel.h"

#define DROP_LINE 0x52202020            /* a half clear line of two colours, dark at its upper end */

/* Working memory of a falling drop, in the fast RAM. */
typedef struct {
    SVECTOR next;               /* 00: where the drop is in the next frame */
    s32 depth;                  /* 08 */
    s32 cue;                    /* 0C */
    s32 flag;                   /* 10 */
} RainDropWork;

extern u8 gospel_splash_frames[];         /* the first byte is how many pictures the splash's sprite has */
extern s32 gospel_unused_disc_amount;
extern TintedSpriteRequest gospel_splash_request;
extern MATRIX gospel_splash_matrix;
extern MATRIX *gospel_splash_work;
extern RainDropWork *gospel_drop_work;
extern RainDrop gospel_drops[DROPS];
extern void (*gospel_drop_routines[DROPS])(RainDrop *drop);

/*
 * @routine m_gospel 801B1270 ClearGreatGospelDrops
 * WHAT IT DOES: Frees all places for drops.
 * HOW: A place is free when it has no routine.
 * Entry: nothing. Exit: nothing.
 */
void ClearGreatGospelDrops(void)
{
    s32 i;

    for (i = 0; i < DROPS; i++) {
        gospel_drop_routines[i] = 0;
    }
}

/*
 * @routine m_gospel 801B1294 TakeGreatGospelDrop
 * WHAT IT DOES: Takes a free place for a drop or a splash.
 * HOW: The first one without a routine. Its state and its frame begin at 0.
 * Entry: the routine that is to run it. Exit: the place, or 0 when none is free.
 */
RainDrop *TakeGreatGospelDrop(void (*run)(RainDrop *drop))
{
    s32 i;

    for (i = 0; i < DROPS; i++) {
        if (!gospel_drop_routines[i]) {
            gospel_drop_routines[i] = run;
            gospel_drops[i].state = 0;
            gospel_drops[i].frame = 0;
            return &gospel_drops[i];
        }
    }
    return 0;
}

/*
 * @routine m_gospel 801B130C RunGreatGospelRain
 * WHAT IT DOES: Runs all drops and splashes.
 * HOW: Calls the routine of each place that has one and frees the place when that is through. The task ends when nothing is left of
 *      the rain and no other effect task runs beside it.
 * Entry: nothing. Exit: nothing.
 */
void RunGreatGospelRain(void)
{
    MovingEffectTask *task;
    s32 count;
    s32 i;

    task = &effect_tasks[current_effect_task];
    count = 0;
    for (i = 0; i < DROPS; i++) {
        if (gospel_drop_routines[i]) {
            gospel_drop_routines[i](&gospel_drops[i]);
            if (gospel_drops[i].state == -1) {
                gospel_drop_routines[i] = 0;
            } else {
                count++;
            }
        }
    }
    if (!count && effect_task_count <= 1) {
        task->state = -1;
    }
}

/*
 * @routine m_gospel 801B1404 DrawGreatGospelUnusedDisc
 * WHAT IT DOES: Draws a white disc on the screen that opens and closes in four frames.
 * HOW: Sixteen half clear triangles, white in the middle and black at the edge, behind all else. Only StartGreatGospelUnusedDiscs starts it.
 *      16 bytes of its stack are never used.
 * Entry: nothing; the running task has the place on the screen and the radius in valueC. Exit: the packet pointer moves on.
 */
void DrawGreatGospelUnusedDisc(void)
{
    SVECTOR unused[2];
    MovingEffectTask *task;
    POLY_G3 *packet;
    s32 frame;
    s32 part;
    s32 radius;
    s32 i;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 2) {
        part = frame << 12 >> 1;
        radius = PART_OF(task->valueC, part);
    } else {
        frame -= 2;
        if (frame < 2) {
            part = frame << 12 >> 1;
            radius = PART_OF(task->valueC, 0x1000 - part);
        } else {
            task->state = -1;
            return;
        }
    }
    packet = gospel_packet_pointer;
    for (i = 0; i < 16; i++) {
        packet->tag = 0x06000000;
        setColour0(packet, 0x32FFFFFF);
        setColour1(packet, 0);
        setColour2(packet, 0);
        packet->x0 = task->place.vx;
        packet->y0 = task->place.vy;
        packet->x1 = task->place.vx + PART_OF(radius, rsin(i * 0x1000 / 16));
        packet->y1 = task->place.vy + PART_OF(radius, rcos(i * 0x1000 / 16));
        packet->x2 = task->place.vx + PART_OF(radius, rsin((i + 1) * 0x1000 / 16));
        packet->y2 = task->place.vy + PART_OF(radius, rcos((i + 1) * 0x1000 / 16));
        AddPrim(&battle_frame->behind, packet++);
    }
    gospel_packet_pointer = packet;
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_gospel 801B15D4 StartGreatGospelUnusedDiscs
 * WHAT IT DOES: Starts white discs for 22 frames.
 * HOW: A count grows by a chance number from 64 to 255 in every frame; for each full 256 a disc starts at a chance place in the right part of the
 *      screen. Nothing starts this task.
 * Entry: nothing. Exit: nothing.
 */
void StartGreatGospelUnusedDiscs(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        while (gospel_unused_disc_amount >= 0x100) {
            started = &effect_tasks[StartEffectTask(DrawGreatGospelUnusedDisc)];
            started->place.vx = rand() % 120 + 200;
            started->place.vy = rand() % 60 - 30;
            started->valueC = rand() % 100 + 100;
            gospel_unused_disc_amount -= 0x100;
        }
        gospel_unused_disc_amount += rand() % 0xC0 + 0x40;
        task->frame++;
        if (task->frame >= 22) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gospel 801B179C DrawGreatGospelSplash
 * WHAT IT DOES: Draws the splash of a drop on the ground.
 * HOW: A sprite that lies in the scene and shows its pictures once.
 * Entry: the splash. Exit: the packet pointer moves on.
 */
void DrawGreatGospelSplash(RainDrop *drop)
{
    gospel_splash_matrix.t[0] = drop->place.vx;
    gospel_splash_matrix.t[2] = drop->place.vz;
    CompMatrix(&gospel_view_matrix, &gospel_splash_matrix, gospel_splash_work);
    SetRotMatrix(gospel_splash_work);
    SetTransMatrix(gospel_splash_work);
    gospel_splash_request.frame = drop->frame;
    gospel_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&gospel_splash_request, battle_frame->depths, 12, gospel_packet_pointer);
    if (!battle_paused) {
        drop->frame++;
        if (drop->frame >= gospel_splash_frames[0]) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_gospel 801B1890 DrawGreatGospelRainDrop
 * WHAT IT DOES: Moves and draws one drop.
 * HOW: A line from where it is to where it will be. When that lies below the ground the drop ends and a splash takes a place of its own.
 * Entry: the drop. Exit: the packet pointer moves on.
 */
void DrawGreatGospelRainDrop(RainDrop *drop)
{
    LINE_G2 *packet;
    RainDrop *splash;

    gospel_drop_work->next.vx = drop->place.vx + drop->step.vx;
    gospel_drop_work->next.vy = drop->place.vy + drop->step.vy;
    gospel_drop_work->next.vz = drop->place.vz + drop->step.vz;
    if (gospel_drop_work->next.vy > 0) {
        splash = TakeGreatGospelDrop(DrawGreatGospelSplash);
        splash->place.vx = gospel_drop_work->next.vx;
        splash->place.vy = 0;
        splash->place.vz = gospel_drop_work->next.vz;
        drop->state = -1;
    } else {
        SetRotMatrix(&gospel_view_matrix);
        SetTransMatrix(&gospel_view_matrix);
        packet = gospel_packet_pointer;
        gospel_drop_work->depth = RotTransPers3(&drop->place, &gospel_drop_work->next, &gospel_drop_work->next, (u32 *)&packet->x0, (u32 *)&packet->x1,
                                          (u32 *)&packet->x1, &gospel_drop_work->cue, &gospel_drop_work->flag);
        if (!(gospel_drop_work->flag & TOO_FAR_OUT)) {
            packet->tag = 0x04000000;
            setColour0(packet, DROP_LINE);
            setColour1(packet, 0x606060);
            AddPrim(&battle_frame->depths[gospel_drop_work->depth >> 2], packet);
            gospel_packet_pointer = packet + 1;
        }
        if (!battle_paused) {
            drop->place.vx = gospel_drop_work->next.vx;
            drop->place.vy = gospel_drop_work->next.vy;
            drop->place.vz = gospel_drop_work->next.vz;
        }
    }
}

/*
 * @routine m_gospel 801B1A48 StartGreatGospelRain
 * WHAT IT DOES: Lets the rain fall for 60 frames.
 * HOW: It gets denser for 22 frames, goes on for 18 at up to 16 drops a frame, and gets thinner over half the width in the last 20. The drops
 *      begin high up at chance places and all fall alike.
 * Entry: nothing. Exit: nothing.
 */
void StartGreatGospelRain(void)
{
    MovingEffectTask *task;
    RainDrop *drop;
    s32 frame;
    s32 part;
    s32 amount;
    s32 narrower;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 22) {
            part = (frame << 12) / 22;
            amount = PART_OF(0x1000, part);
            narrower = 0;
        } else {
            frame -= 22;
            if (frame < 18) {
                amount = 0x1000;
                narrower = 0;
            } else {
                frame -= 18;
                if (frame < 20) {
                    part = (frame << 12) / 20;
                    amount = PART_OF(0x1000, 0x1000 - part);
                    narrower = 1;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        amount = (amount * task->frame & 0xFF) + amount;
        while (amount >= 0x100) {
            amount -= 0x100;
            drop = TakeGreatGospelDrop(DrawGreatGospelRainDrop);
            drop->place.vx = rand() % 4000 - 2000 >> narrower;
            drop->place.vy = rand() % 500 - 5000;
            drop->place.vz = rand() % 4000 - 2000 >> narrower;
            drop->step.vx = 0;
            drop->step.vy = 500;
            drop->step.vz = -50;
        }
        task->frame++;
    }
}
