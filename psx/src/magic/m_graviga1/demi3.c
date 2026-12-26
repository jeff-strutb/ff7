/* The spell Demi3 on one target: the ball with its trail, the ring, the electricity, and the timetable. The bolts are in demi3_bolts.c. */
#include "demi.h"

#define BOLTS 20
#define PACKET_BYTES 0xF000

typedef struct {
    s16 state;                  /* 00: -1 while the place is free */
    u8 unk02[0x22];             /* 02 */
} BoltPlace;

extern u8 demi_3_textures[];
extern TintedSpriteRequest demi_3_trail_request;
extern SpriteRectRequest demi_3_ball_request;
extern SpriteRectRequest demi_3_ring_request;
extern TintedSpriteRequest demi_3_electricity_request;
extern BoltPlace demi_3_bolts[BOLTS];
extern u8 demi_3_packet_buffers[][PACKET_BYTES];
extern void *demi_3_packet_pointer;

extern void MoveDemi3Flight(void);
extern void RunDemi3Bolts(void);
extern void StartDemi3OnTarget(s32 target, s32 attacker);

/*
 * @routine m_graviga1 801B0000 DrawDemi3Trail
 * WHAT IT DOES: Draws one ball of the trail that Demi3 leaves on its way.
 * HOW: A sprite of five pictures, one for each frame. Behind it the texture page is changed, so that later packets add their light
 *      again.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawDemi3Trail(void)
{
    DemiEffectTask *task;
    MATRIX *matrix;

    task = RUNNING_DEMI_TASK;
    matrix = PlaceScaledBillboard(&task->place, 0x1200, 0);
    if (matrix->t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[matrix->t[2] >> 4], PAGE_ADDS);
        demi_3_trail_request.frame = task->frame;
        DRAW_SPRITE(&demi_3_trail_request, demi_3_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_graviga1 801B01C0 DrawDemi3Ball
 * WHAT IT DOES: Draws the ball on the target.
 * HOW: It opens for 15 frames, stands for 20, and in the last 15 it grows further and gets dark.
 * Entry: nothing; the running task has the place and how much nearer to the camera the ball is drawn. Exit: the packet pointer moves on.
 */
void DrawDemi3Ball(void)
{
    DemiEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 size;

    task = RUNNING_DEMI_TASK;
    frame = task->frame;
    if (frame < 15) {
        demi_3_ball_request.colour.r = demi_3_ball_request.colour.g = demi_3_ball_request.colour.b = 128;
        size = frame * 0x2400 / 15 + 0x100;
    } else {
        frame -= 15;
        if (frame < 20) {
            demi_3_ball_request.colour.r = demi_3_ball_request.colour.g = demi_3_ball_request.colour.b = 128;
            size = 0x2500;
        } else {
            frame -= 20;
            if (frame < 15) {
                demi_3_ball_request.colour.r = demi_3_ball_request.colour.g = demi_3_ball_request.colour.b = frame * -128 / 15 + 128;
                size = frame * 0x1B00 / 15 + 0x2500;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    matrix = PlaceScaledBillboard(&task->place, size, task->nearer);
    if (matrix->t[2] > 0) {
        ChangeTexturePage(&battle_frame->depths[matrix->t[2] >> 4], PAGE_ADDS);
        DRAW_RECT(&demi_3_ball_request, demi_3_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_graviga1 801B03A8 DrawDemi3Ring
 * WHAT IT DOES: Draws one of the two rings of lights that turn round the target.
 * HOW: Sixteen lights on a closed line that is a circle in its height and crosses itself in the middle. They run along it while the whole line
 *      turns about all three axes, and its size swings with a sine of 30 frames. They come up in 5 frames and go in the last 5 of 40.
 * Entry: nothing; the running task has the place, the turn in step, the radius in nearer and in state where the swing begins.
 * Exit: the packet pointer moves on.
 */
void DrawDemi3Ring(void)
{
    SVECTOR place;
    SVECTOR unused;
    MATRIX turned;
    DemiEffectTask *task;
    s32 frame;
    s32 radius;
    s32 angle;
    s32 i;

    task = RUNNING_DEMI_TASK;
    frame = task->frame;
    if (frame < 5) {
        demi_3_ring_request.colour.r = demi_3_ring_request.colour.g = demi_3_ring_request.colour.b = frame * 128 / 5;
    } else {
        frame -= 5;
        if (frame < 30) {
            demi_3_ring_request.colour.r = demi_3_ring_request.colour.g = demi_3_ring_request.colour.b = 128;
        } else {
            frame -= 30;
            if (frame < 5) {
                demi_3_ring_request.colour.r = demi_3_ring_request.colour.g = demi_3_ring_request.colour.b = frame * -128 / 5 + 128;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    radius = task->nearer * ((rsin((task->state + task->frame << 12) / 30) * 0x400 >> 12) + 0xC00) >> 12;
    for (i = 0; i < 16; i++) {
        angle = task->frame * 64 + i * 0x1000 / 16;
        place.vx = (rsin(angle) * rcos(angle) >> 12) * radius >> 12;
        place.vy = rcos(angle) * radius >> 12;
        place.vz = 0;
        RotMatrixYXZ(&task->step, &turned);
        ApplyMatrixSV(&turned, &place, &place);
        place.vx += task->place.vx;
        place.vy += task->place.vy;
        place.vz += task->place.vz;
        PlaceScaledBillboard(&place, 0x900, 0);
        DRAW_RECT(&demi_3_ring_request, demi_3_packet_pointer);
    }
    if (!battle_paused) {
        task->step.vx += 80;
        task->step.vy += 64;
        task->step.vz += 80;
        task->frame++;
    }
}

/*
 * @routine m_graviga1 801B0634 DrawDemi3Electricity
 * WHAT IT DOES: Draws one of the three flashes of electricity round the ball.
 * HOW: A sprite of 12 pictures that is seen beside the target's middle by a distance on the screen. It comes up in 5 frames and goes in the last
 *      5 of 50.
 * Entry: nothing; the running task has the place, that distance in step, the size, how much nearer it is drawn, and in state the first picture.
 * Exit: the packet pointer moves on.
 */
void DrawDemi3Electricity(void)
{
    DemiEffectTask *task;
    MATRIX *matrix;
    s32 frame;

    task = RUNNING_DEMI_TASK;
    frame = task->frame;
    if (frame < 5) {
        demi_3_electricity_request.colour.r = demi_3_electricity_request.colour.g = demi_3_electricity_request.colour.b = frame * 128 / 5;
    } else {
        frame -= 5;
        if (frame < 40) {
            demi_3_electricity_request.colour.r = demi_3_electricity_request.colour.g = demi_3_electricity_request.colour.b = 128;
        } else {
            frame -= 40;
            if (frame < 5) {
                demi_3_electricity_request.colour.r = demi_3_electricity_request.colour.g = demi_3_electricity_request.colour.b = frame * -128 / 5 + 128;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    demi_3_electricity_request.frame = (task->frame + task->state) % 12;
    matrix = PlaceScaledBillboard(&task->place, task->size, task->nearer);
    matrix->t[0] += task->step.vx;
    matrix->t[1] += task->step.vy;
    SetTransMatrix(matrix);
    DRAW_SPRITE(&demi_3_electricity_request, demi_3_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_graviga1 801B0E54 RunDemi3
 * WHAT IT DOES: Runs Demi3 at one target frame by frame.
 * HOW: Frame 0 darkens the stage, frame 4 sends the ball off with its sound; it needs 8 frames. Frame 12 opens the ball on the target with the
 *      three flashes, the bolts and a sound, frame 16 the two rings. Frame 19 tells the battle of the hit and ends the task.
 * Entry: nothing; the running task has the target, the caster and the target's middle. Exit: nothing.
 */
void RunDemi3(void)
{
    SVECTOR middle;
    SVECTOR unused;
    DemiEffectTask *task;
    DemiEffectTask *started;
    s32 frame;

    task = RUNNING_DEMI_TASK;
    if (!battle_paused) {
        frame = task->frame;
        if (!frame) {
            FadeStageBrightness(0x400, 4);
            stage_colour_red = 255;
            stage_colour_green = 255;
            stage_colour_blue = 255;
        }
        frame -= 4;
        if (!frame) {
            started = START_DEMI_TASK(MoveDemi3Flight);
            GetActorBonePosition(task->attacker, battleModels[task->attacker].centerPart, &started->place);
            middle = task->place;
            started->step.vx = (middle.vx - started->place.vx) / 8;
            started->step.vy = (middle.vy - started->place.vy) / 8;
            started->step.vz = (middle.vz - started->place.vz) / 8;
            PlayEffectSound(0x20, GetSoundPan(&started->place), 80);
        }
        if (frame == 12) {
            started = START_DEMI_TASK(DrawDemi3Ring);
            started->state = 0;
            started->place = task->place;
            started->nearer = 1000;
            started->step.vx = started->step.vy = started->step.vz = 0;
            started = START_DEMI_TASK(DrawDemi3Ring);
            started->state = 15;
            started->place = task->place;
            started->nearer = 1000;
            started->step.vx = 0;
            started->step.vy = 0x400;
            started->step.vz = 0;
        }
        if (frame == 8) {
            started = START_DEMI_TASK(DrawDemi3Electricity);
            started->state = 0;
            started->place = task->place;
            started->step.vx = 0;
            started->step.vy = -500;
            started->nearer = -battleModels[task->target].bodyRadius;
            started->size = 0x2000;
            started = START_DEMI_TASK(DrawDemi3Electricity);
            started->state = 2;
            started->place = task->place;
            started->step.vx = -300;
            started->step.vy = 0;
            started->nearer = -battleModels[task->target].bodyRadius;
            started->size = 0x2000;
            started = START_DEMI_TASK(DrawDemi3Electricity);
            started->state = 4;
            started->place = task->place;
            started->step.vx = 300;
            started->step.vy = 200;
            started->nearer = -battleModels[task->target].bodyRadius;
            started->size = 0x2000;
        }
        if (frame == 8) {
            started = START_DEMI_TASK(DrawDemi3Ball);
            started->place = task->place;
            started->nearer = -battleModels[task->target].bodyRadius;
            PlayEffectSound(0x20, GetSoundPan(&started->place), 74);
        }
        if (frame == 8) {
            started = START_DEMI_TASK(RunDemi3Bolts);
            started->place = task->place;
        }
        if (frame == 15) {
            ShowTargetHit(task->target);
        }
        if (frame >= 15) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_graviga1 801B13D4 EndDemi3Task
 * WHAT IT DOES: Gives Demi3 its buffer for packets, one of two by turns, and ends the spell.
 * HOW: When no other effect task runs any more it brings the stage's light back and ends.
 * Entry: nothing. Exit: the packet pointer stands at the start of a buffer.
 */
void EndDemi3Task(void)
{
    DemiEffectTask *task;

    task = RUNNING_DEMI_TASK;
    demi_3_packet_pointer = demi_3_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count <= 1) {
        FadeStageBrightness(0, 4);
        task->state = -1;
    }
}

/*
 * @routine m_graviga1 801B1464 StartDemi3
 * WHAT IT DOES: Starts the spell Demi3 when it goes at single targets.
 * HOW: Brings its textures to the video memory, starts the task that hands out the packet buffers, frees the places of the bolts, and starts the
 *      spell at each target with a pause of 8 frames between them.
 * Entry: the targets as bits, the caster. Exit: nothing.
 */
void StartDemi3(s32 targets, s32 attacker)
{
    s32 i;

    EffectTexturesLoad(demi_3_textures, 0, 0, 0);
    StartEffectTask(EndDemi3Task);
    for (i = 0; i < BOLTS; i++) {
        demi_3_bolts[i].state = -1;
    }
    ForEachTarget(targets, attacker, 8, StartDemi3OnTarget);
}
