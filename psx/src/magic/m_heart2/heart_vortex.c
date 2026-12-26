/* The second part of the second heart card, an attack of an enemy that throws a playing card: a vortex on the ground swallows the targets. */
#include "../m_hado/attack_effects.h"

#define LARGEST_BODY 1900
#define TURNING_COLOURS 15

extern u16 vortex_colours[];
extern SpriteFrameRequest vortex_upper_request;
extern SpriteFrameRequest vortex_lower_request;
extern MATRIX vortex_matrix;
extern RECT vortex_palette_area;
extern SpriteRectRequest vortex_light_request;
extern SVECTOR vortex_column_turn;
extern VECTOR vortex_column_scale;
extern ModelDrawRequest vortex_column_request;
extern void *vortex_packet_pointer;
extern s32 vortex_targets;
extern s32 vortex_target;
extern s32 vortex_attacker;
extern s32 vortex_size;
extern s32 vortex_reach;
extern s32 vortex_column_size;
extern s32 vortex_smallest_light;
extern s32 vortex_largest_light;
extern u16 vortex_palettes[][16];
extern SVECTOR vortex_middle;

extern void PullTargetIntoHeartVortex(void);

/*
 * @routine m_heart2 801B0F9C DrawHeartVortex
 * WHAT IT DOES: Draws the vortex on the ground.
 * HOW: Two sprites laid flat by a matrix that is written by hand. The palettes with the turning colours are put into video memory one after the
 *      other, one a frame, so that it seems to spin. Opens for 20 frames, stays 40 and closes in 10.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawHeartVortex(void)
{
    MATRIX screen;
    MovingEffectTask *task;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 20) {
        size = vortex_size * frame / 20;
    } else {
        frame -= 20;
        if (frame < 40) {
            size = vortex_size;
        } else {
            frame -= 40;
            if (frame < 10) {
                size = vortex_size + (0 - vortex_size) * frame / 10;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    vortex_matrix.m[0][0] = vortex_matrix.m[2][1] = size;
    vortex_matrix.m[1][2] = -size;
    vortex_matrix.t[0] = task->place.vx;
    vortex_matrix.t[1] = 0;
    vortex_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &vortex_matrix, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    vortex_packet_pointer = DrawEffectSpriteFrame(&vortex_lower_request, battle_frame->depths, 12, vortex_packet_pointer);
    vortex_packet_pointer = DrawEffectSpriteFrame(&vortex_upper_request, battle_frame->depths, 12, vortex_packet_pointer);
    ImageQueueLoad(&vortex_palette_area, vortex_palettes[task->frame % TURNING_COLOURS]);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_heart2 801B11C4 DrawHeartVortexLight
 * WHAT IT DOES: Moves and draws a light that is drawn into the vortex.
 * HOW: Goes straight to the middle in 32 frames, but is shown higher by half a sine wave, up to 1000, so that it flies in a bow.
 * Entry: nothing; in the running task valueC is the size. Exit: the packet pointer moves on.
 */
void DrawHeartVortexLight(void)
{
    SVECTOR shown;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 2) {
        vortex_light_request.colour.r = vortex_light_request.colour.g = vortex_light_request.colour.b = frame * 64;
    } else {
        frame -= 2;
        if (frame < 30) {
            vortex_light_request.colour.r = vortex_light_request.colour.g = vortex_light_request.colour.b = 128;
        } else {
            task->state = -1;
            return;
        }
    }
    shown.vx = task->place.vx;
    shown.vy = task->place.vy - (rsin(task->frame * 64) * 1000 >> 12);
    shown.vz = task->place.vz;
    PlaceScaledBillboard(&shown, task->valueC, 0);
    vortex_packet_pointer = DrawEffectSprite(&vortex_light_request, battle_frame->depths, 12, vortex_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
}

/*
 * @routine m_heart2 801B1318 DrawHeartVortexColumn
 * WHAT IT DOES: Draws the model that stands on the vortex.
 * HOW: Gets wider for 20 frames, stays 30 and gets dark in 10; its height stays the same. Turns by 32 a frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawHeartVortexColumn(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 20) {
        vortex_column_scale.vx = vortex_column_scale.vz = vortex_column_size * frame / 20;
        vortex_column_request.fade = 128;
    } else {
        frame -= 20;
        if (frame < 30) {
            vortex_column_scale.vx = vortex_column_scale.vz = vortex_column_size;
            vortex_column_request.fade = 128;
        } else {
            frame -= 30;
            if (frame < 10) {
                vortex_column_scale.vx = vortex_column_scale.vz = vortex_column_size;
                vortex_column_request.fade = frame * -128 / 10 + 128;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    vortex_column_turn.vy = task->frame * 32;
    RotMatrixYXZ(&vortex_column_turn, &world);
    ScaleMatrix(&world, &vortex_column_scale);
    world.t[0] = task->place.vx;
    world.t[1] = 0;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    vortex_packet_pointer = DrawEffectModel(&vortex_column_request, battle_frame->depths, 12, vortex_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_heart2 801B17A0 RunHeartVortex
 * WHAT IT DOES: Runs the vortex frame by frame.
 * HOW: Frame 0 opens the vortex, frame 2 the model that turns on it. For 30 frames three lights a frame start at random places around it and are
 *      drawn in within 32 frames. In frame 20 every target that the action hits is drawn in too; for the others the battle is told at once. The
 *      task ends at 30.
 * Entry: nothing; the targets and the sizes are kept in globals. Exit: nothing.
 */
void RunHeartVortex(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawHeartVortex)];
            piece->place = vortex_middle;
        }
        if (task->frame >= 0 && task->frame < 30) {
            for (i = 0; i < 3; i++) {
                piece = &effect_tasks[StartEffectTask(DrawHeartVortexLight)];
                piece->place.vx = vortex_middle.vx + rand() % (vortex_reach * 2) - vortex_reach;
                piece->place.vy = -rand() % vortex_reach;
                piece->place.vz = vortex_middle.vz + rand() % (vortex_reach * 2) - vortex_reach;
                piece->step.vx = (vortex_middle.vx - piece->place.vx) / 32;
                piece->step.vy = -piece->place.vy / 32;
                piece->step.vz = (vortex_middle.vz - piece->place.vz) / 32;
                piece->valueC = vortex_smallest_light + rand() % (vortex_largest_light - vortex_smallest_light);
            }
        }
        if (task->frame == 2) {
            piece = &effect_tasks[StartEffectTask(DrawHeartVortexColumn)];
            piece->place = vortex_middle;
            piece->place.vy = 0;
        }
        if (task->frame == 20) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & vortex_targets) {
                    if (hitTargetMask & 1 << i) {
                        piece = &effect_tasks[StartEffectTask(PullTargetIntoHeartVortex)];
                        piece->place = battleModels[i].place;
                        piece->valueC = battleModels[i].scale;
                        piece->stepC = i;
                        piece->step.vx = (vortex_middle.vx - piece->place.vx) / 30;
                        piece->step.vy = (vortex_middle.vy - piece->place.vy) / 30;
                        piece->step.vz = (vortex_middle.vz - piece->place.vz) / 30;
                    } else {
                        ShowTargetHit(i);
                    }
                }
            }
        }
        if (task->frame == 30) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_heart2 801B1C60 OpenHeartVortex
 * WHAT IT DOES: Prepares the turning colours of the vortex and starts its task and its sound.
 * HOW: Reads 15 colours of a palette in the loaded textures and writes 15 palettes, in each of which they stand one place further round; the
 *      first colour is always clear. The vortex lies at the middle of the targets.
 * Entry: the target, the attacker; neither is used. Exit: the palettes, the middle.
 */
void OpenHeartVortex(s32 target, s32 attacker)
{
    u16 *colours;
    u16 colour;
    s32 i;
    s32 k;

    GetTargetsCentre(vortex_targets, &vortex_middle);
    colours = vortex_colours;
    for (i = 0; i < TURNING_COLOURS; i++) {
        colour = *colours++;
        vortex_palettes[i][0] = 0;
        for (k = 0; k < TURNING_COLOURS; k++) {
            vortex_palettes[k][(k + i) % TURNING_COLOURS + 1] = colour;
        }
    }
    StartEffectTask(RunHeartVortex);
    PlayEffectSound(32, GetTargetsSoundPan(vortex_targets), 79);
}

/*
 * @routine m_heart2 801B1D54 AwaitHeartVortexEnd
 * WHAT IT DOES: Waits until the card has hit, works out the sizes of the vortex and starts it.
 * HOW: In frame 90 the size of the target's body and 224 more, but not over 1900, gives the size of the vortex, the space it draws lights from,
 *      the size of the lights and that of the model on it. Then the task ends.
 * Entry: nothing; the target is kept in a global. Exit: the sizes.
 */
void AwaitHeartVortexEnd(void)
{
    MovingEffectTask *task;
    s32 body;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 90) {
            body = battleModels[vortex_target].bodyRadius + 224;
            if (body > LARGEST_BODY) {
                body = LARGEST_BODY;
            }
            vortex_size = (body << 12) / 560;
            vortex_reach = body * 5000 / 1295;
            vortex_column_size = vortex_size * 0x3000 / 0x2500;
            vortex_smallest_light = vortex_size * 0x500 / 0x2500;
            vortex_largest_light = vortex_size * 0x1200 / 0x2500;
            OpenHeartVortex(vortex_target, vortex_attacker);
            task->state = -1;
        }
        task->frame++;
    }
}
