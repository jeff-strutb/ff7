/* All Creation: rings gather before the attacker, and a beam goes from there over the targets. */
#include "../m_jibaku2/attack_calls.h"

#define NEW_TASK(run) (&effect_tasks[StartEffectTask(run)])

#define BEAM_POINTS 122
#define BEAM_SPEED 120

/* How the stage is faded behind an effect. effect_more.h knows only the parts of its colour. */
typedef struct {
    u8 red, green, blue;        /* 00: the colour it goes to */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far, 0x1000 is all */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

extern u8 cinematicEffectActive;
extern u8 all_creation_textures[];
extern SVECTOR all_creation_beam_points[BEAM_POINTS];
extern SVECTOR all_creation_beam_first_shape[BEAM_POINTS];
extern SVECTOR all_creation_beam_last_shape[BEAM_POINTS];
extern SVECTOR all_creation_ring_turn;
extern ModelDrawRequest all_creation_ring_request;
extern s16 all_creation_beam_fade;
extern VECTOR all_creation_beam_scale;
extern SVECTOR all_creation_beam_turn;
extern ModelDrawRequest all_creation_beam_request;
extern s16 all_creation_flash_red;
extern s16 all_creation_flash_white;
extern void *all_creation_packets;
extern s16 all_creation_targets;
extern SVECTOR all_creation_center;

extern void AllCreationPacketBufferTask(void);

/*
 * @routine m_shinra 801B0088 DrawAllCreationRingTask
 * WHAT IT DOES: Draws one ring of the light that gathers.
 * HOW: A model that shrinks from six times its size to nothing in 20 frames while it comes out of the dark.
 * Entry: the running task: the place. Exit: nothing.
 */
void DrawAllCreationRingTask(void)
{
    MovingEffectTask *task;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&all_creation_ring_turn, &matrix);
    scale.vx = scale.vy = scale.vz = 0x6000 - task->frame * 1200;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    all_creation_ring_request.fade = 0x1000 - task->frame * 200;
    all_creation_packets = DrawEffectModel(&all_creation_ring_request, battle_frame->depths, 12, all_creation_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shinra 801B01E8 DrawAllCreationBeamTask
 * WHAT IT DOES: Draws the ball of light and the beam that comes out of it.
 * HOW: One model. It swells for 40 frames, changes its shape in frames 45 to 48, point by point between two tables, grows long up to frame 69,
 *      and then gets thinner until it ends in frame 90.
 * Entry: the running task: the place, and in valueC the angle to the targets. Exit: nothing.
 */
void DrawAllCreationBeamTask(void)
{
    MovingEffectTask *task;
    MATRIX matrix;
    MATRIX view;
    SVECTOR *fromShape;
    SVECTOR *toShape;
    SVECTOR *shape;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *point;
    s16 step;
    s16 i;

    task = &effect_tasks[current_effect_task];
    all_creation_beam_turn.vy = task->frame * 64;
    RotMatrix(&all_creation_beam_turn, &matrix);
    RotMatrixY(task->valueC, &matrix);
    ScaleMatrix(&matrix, &all_creation_beam_scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    all_creation_beam_request.fade = all_creation_beam_fade;
    all_creation_packets = DrawEffectModel(&all_creation_beam_request, battle_frame->depths, 12, all_creation_packets);
    if (!battle_paused) {
        if (task->frame < 40) {
            all_creation_beam_scale.vx = all_creation_beam_scale.vy = all_creation_beam_scale.vz = rsin(task->frame * 25) * 3600 >> 12;
        }
        if (task->frame >= 45 && task->frame < 70) {
            step = task->frame - 45;
            if (step < 4) {
                for (i = 0, fromShape = all_creation_beam_first_shape, toShape = all_creation_beam_last_shape, shape = all_creation_beam_points; i < BEAM_POINTS; i++) {
                    from = &fromShape[i];
                    to = &toShape[i];
                    point = &shape[i];
                    point->vx = from->vx + (to->vx - from->vx) * step / 4;
                    point->vy = from->vy + (to->vy - from->vy) * step / 4;
                    point->vz = from->vz + (to->vz - from->vz) * step / 4;
                }
            } else {
                all_creation_beam_scale.vy += 800;
            }
        }
        if (task->frame >= 70) {
            all_creation_beam_scale.vx = all_creation_beam_scale.vz -= 180;
        }
        if (task->frame == 80) {
            all_creation_beam_request.flags |= DRAW_HALF_CLEAR;
        }
        task->frame++;
        if (task->frame == 90) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shinra 801B0504 FlashAllCreationScreenTask
 * WHAT IT DOES: Makes the screen white as the beam starts, and takes the white back.
 * HOW: The green and blue part goes down, up again in frames 30 to 39, and down from frame 55 on. The red part has an extra that goes down to 0.
 *      The task ends after 86 frames.
 * Entry: the running task. Exit: nothing.
 */
void FlashAllCreationScreenTask(void)
{
    MovingEffectTask *task;
    s16 red;

    task = &effect_tasks[current_effect_task];
    red = all_creation_flash_red + all_creation_flash_white;
    if (red > 240) {
        red = 240;
    }
    battle_packet_pointer = AddScreenColour(red, all_creation_flash_white, all_creation_flash_white);
    if (!battle_paused) {
        if (task->frame < 30) {
            all_creation_flash_white -= 8;
        }
        if (task->frame >= 30 && task->frame < 40) {
            all_creation_flash_white += 24;
        }
        if (task->frame >= 55) {
            all_creation_flash_white -= 8;
        }
        if (all_creation_flash_red > 0) {
            all_creation_flash_red -= 6;
        }
        task->frame++;
        if (task->frame == 86) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shinra 801B0664 DirectAllCreationTask
 * WHAT IT DOES: Runs All Creation from the first ring to the hit.
 * HOW: A timetable. Frame 40 finds the angle to the targets, starts the ball of light before the attacker and darkens the stage. A ring starts
 *      every tenth frame up to 69, the flash in frame 85, and the hits are shown in frame 155. Frame 185 brings the stage back.
 * Entry: the running task: the attacker. Exit: nothing.
 */
void DirectAllCreationTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *shown;
    SVECTOR unusedTurn;
    VECTOR unusedScale;
    MATRIX unusedMatrix;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 40) {
            GetActorBonePosition(task->otherActor, actor_part_numbers[task->otherActor].parts[0], &task->place);
            task->place.vy -= 200;
            task->valueC = ratan2(all_creation_center.vx - task->place.vx, all_creation_center.vz - task->place.vz);
            shown = NEW_TASK(DrawAllCreationBeamTask);
            shown->valueC = task->valueC;
            shown->step.vx = rsin(task->valueC) * BEAM_SPEED >> 12;
            shown->step.vz = rcos(task->valueC) * BEAM_SPEED >> 12;
            shown->place.vx = task->place.vx;
            shown->place.vy = task->place.vy;
            shown->place.vz = task->place.vz;
            shown->place.vx += shown->step.vx * 3;
            shown->place.vz += shown->step.vz * 3;
            STAGE_FADE->red = STAGE_FADE->green = STAGE_FADE->blue = 24;
            FadeStageBrightness(0x1000, 40);
            PlayBattleSoundAtActor(310, task->otherActor, 0);
        }
        if (task->frame >= 40 && task->frame < 70 && !(task->frame % 10)) {
            shown = NEW_TASK(DrawAllCreationRingTask);
            shown->place.vx = task->place.vx;
            shown->place.vy = 0;
            shown->place.vz = task->place.vz;
        }
        if (task->frame == 85) {
            StartEffectTask(FlashAllCreationScreenTask);
            PlayBattleSoundAtActor(374, task->otherActor, 0);
        }
        if (task->frame == 155) {
            for (i = 0; i < ACTORS; i++) {
                if (all_creation_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 185) {
            FadeStageBrightness(0, 10);
            cinematicEffectActive = 0;
            task->state = -1;
        }
    }
}

/*
 * @routine m_shinra 801B0950 StartAllCreation
 * WHAT IT DOES: Starts All Creation.
 * HOW: Starts the task that changes the packet buffers, loads the textures, finds the middle of the targets and starts the timetable.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StartAllCreation(s32 targets, s32 attacker)
{
    StartEffectTask(AllCreationPacketBufferTask);
    EffectTexturesLoad(all_creation_textures, 0, 0, 0);
    all_creation_targets = targets;
    GetTargetsCentre(targets, &all_creation_center);
    effect_tasks[StartEffectTask(DirectAllCreationTask)].otherActor = attacker;
    cinematicEffectActive = 1;
}
