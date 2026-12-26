/* Phoenix rises from the ground, with a shine behind it, and a burst of lights goes off. */
#include "phoenix.h"

#define RISE_FRAMES 45

/* A place that is put through a matrix, and what is needed to set it farther away. */
typedef struct {
    SVECTOR place;              /* 00 */
    VECTOR seen;                /* 08: from the camera */
    VECTOR unit;                /* 18: the direction, 0x1000 long */
    s32 flag;                   /* 28 */
} ShineWork;

typedef struct {
    VECTOR place;               /* 00 */
    s32 flag;                   /* 10 */
} RiseWork;

extern RiseWork *phoenix_rise_work;
extern ModelDrawRequest phoenix_shine_request;
extern MATRIX phoenix_shine_matrix;
extern ShineWork *phoenix_shine_work;
extern TintedSpriteRequest phoenix_burst_request;

/*
 * @routine m_phoenix 801B3C08 RaisePhoenix
 * WHAT IT DOES: Raises Phoenix for 45 frames.
 * HOW: Its height goes from 1000 to 2500 above the ground of the scene. The scene's matrix then gives its place in the battle.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RaisePhoenix(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame < RISE_FRAMES) {
            phoenix_place.vy = frame * -1500 / RISE_FRAMES - 1000;
        } else {
            task->state = -1;
        }
        task->frame++;
        SetRotMatrix(&phoenix_scene_matrix);
        SetTransMatrix(&phoenix_scene_matrix);
        RotTrans(&phoenix_place, &phoenix_rise_work->place, &phoenix_rise_work->flag);
        battleModels[SUMMON_ACTOR].x = phoenix_rise_work->place.vx;
        battleModels[SUMMON_ACTOR].y = phoenix_rise_work->place.vy;
        battleModels[SUMMON_ACTOR].z = phoenix_rise_work->place.vz;
    }
}

/*
 * @routine m_phoenix 801B3D30 DrawPhoenixShine
 * WHAT IT DOES: Draws the shine behind Phoenix for 60 frames.
 * HOW: The model faces the camera and lies 300 above Phoenix and 1000 farther from the camera. It grows from half its size to one and a half,
 *      and goes to the far colour in the last ten frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawPhoenixShine(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 50) {
        phoenix_shine_request.fade = 0;
    } else {
        frame -= 50;
        if (frame < 10) {
            phoenix_shine_request.fade = (frame << 12) / 10;
        } else {
            task->state = -1;
            return;
        }
    }
    phoenix_shine_matrix.m[0][0] = phoenix_shine_matrix.m[1][1] = (task->frame << 12) / 60 + 0x800;
    SetRotMatrix(&phoenix_view_matrix);
    SetTransMatrix(&phoenix_view_matrix);
    phoenix_shine_work->place.vx = phoenix_place.vx;
    phoenix_shine_work->place.vy = phoenix_place.vy - 300;
    phoenix_shine_work->place.vz = phoenix_place.vz;
    RotTrans(&phoenix_shine_work->place, &phoenix_shine_work->seen, &phoenix_shine_work->flag);
    VectorNormal(&phoenix_shine_work->seen, &phoenix_shine_work->unit);
    phoenix_shine_matrix.t[0] = phoenix_shine_work->seen.vx + (phoenix_shine_work->unit.vx * 1000 >> 12);
    phoenix_shine_matrix.t[1] = phoenix_shine_work->seen.vy + (phoenix_shine_work->unit.vy * 1000 >> 12);
    phoenix_shine_matrix.t[2] = phoenix_shine_work->seen.vz + (phoenix_shine_work->unit.vz * 1000 >> 12);
    SetRotMatrix(&phoenix_shine_matrix);
    SetTransMatrix(&phoenix_shine_matrix);
    battle_packet_pointer = DrawEffectModel(&phoenix_shine_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_phoenix 801B3F84 RunPhoenixBurst
 * WHAT IT DOES: Draws the burst of lights for 30 frames.
 * HOW: All lights grow to their size in five frames and get darker in the last five. Each one gets slower by a sixteenth in every frame.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunPhoenixBurst(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;
    s32 growth;
    s32 i;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        growth = (frame << 12) / 5;
        setSpriteColour(phoenix_burst_request, FULL_LIGHT);
    } else {
        frame -= 5;
        if (frame < 20) {
            growth = 0x1000;
            setSpriteColour(phoenix_burst_request, FULL_LIGHT);
        } else {
            frame -= 20;
            if (frame < 5) {
                part = (frame << 12) / 5;
                growth = 0x1000;
                phoenix_burst_request.colour.r = phoenix_burst_request.colour.g = phoenix_burst_request.colour.b = (part * -128 >> 12) + 128;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    for (i = 0; i < BURST_LIGHTS; i++) {
        SetPhoenixSpriteMatrix(&phoenix_burst_lights[i].place, growth * phoenix_burst_lights[i].size >> 12, 0);
        battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&phoenix_burst_request, battle_frame->depths, 12, battle_packet_pointer);
        if (!battle_paused) {
            phoenix_burst_lights[i].place.vx += phoenix_burst_lights[i].step.vx;
            phoenix_burst_lights[i].place.vy += phoenix_burst_lights[i].step.vy;
            phoenix_burst_lights[i].place.vz += phoenix_burst_lights[i].step.vz;
            phoenix_burst_lights[i].step.vx = phoenix_burst_lights[i].step.vx * 0xF00 >> 12;
            phoenix_burst_lights[i].step.vy = phoenix_burst_lights[i].step.vy * 0xF00 >> 12;
            phoenix_burst_lights[i].step.vz = phoenix_burst_lights[i].step.vz * 0xF00 >> 12;
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}
