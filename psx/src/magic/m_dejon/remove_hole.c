/* The spell Remove: a hole opens in the ground under the enemies, lights are drawn into it, and it swallows those the spell hits. */
#include "../m_hado/attack_effects.h"

#define TURNING_COLOURS 15
#define HOLE_SIZE 0x2500
#define VORTEX_SIZE 0x3000
#define PULL_FRAMES 30
#define LIGHT_FRAMES 27

extern u8 remove_textures[];
extern u16 remove_hole_colours[];
extern SpriteFrameRequest remove_hole_top_request;
extern SpriteFrameRequest remove_hole_request;
extern MATRIX remove_hole_matrix;
extern RECT remove_palette_area;
extern SpriteRectRequest remove_spark_request;
extern SVECTOR remove_vortex_turn;
extern VECTOR remove_vortex_scale;
extern ModelDrawRequest remove_vortex_request;
extern u16 remove_hole_palettes[][16];
extern s32 remove_targets;
extern SVECTOR remove_place;
extern void *remove_packet_pointer;

extern void EndActorSpecialLook(u8 actor);
extern void RemovePacketBufferTask(void);

/*
 * @routine m_dejon 801B0020 DrawRemoveHole
 * WHAT IT DOES: Draws the hole in the ground.
 * HOW: Two sprites laid flat by a matrix that is written by hand. The palettes with the turning colours are put into video memory one after the
 *      other, one a frame, so that the hole seems to spin. It opens for 20 frames, stays 40 and closes in 10.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawRemoveHole(void)
{
    MATRIX screen;
    MovingEffectTask *task;
    s32 frame;
    s32 size;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 20) {
        size = frame * HOLE_SIZE / 20;
    } else {
        frame -= 20;
        if (frame < 40) {
            size = HOLE_SIZE;
        } else {
            frame -= 40;
            if (frame < 10) {
                size = frame * -HOLE_SIZE / 10 + HOLE_SIZE;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    remove_hole_matrix.m[0][0] = remove_hole_matrix.m[2][1] = size;
    remove_hole_matrix.m[1][2] = -size;
    remove_hole_matrix.t[0] = task->place.vx;
    remove_hole_matrix.t[1] = 0;
    remove_hole_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &remove_hole_matrix, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    remove_packet_pointer = DrawEffectSpriteFrame(&remove_hole_request, battle_frame->depths, 12, remove_packet_pointer);
    remove_packet_pointer = DrawEffectSpriteFrame(&remove_hole_top_request, battle_frame->depths, 12, remove_packet_pointer);
    ImageQueueLoad(&remove_palette_area, remove_hole_palettes[task->frame % TURNING_COLOURS]);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_dejon 801B0238 DrawRemoveSpark
 * WHAT IT DOES: Moves and draws a light that is drawn into the hole.
 * HOW: Goes straight to the middle in 27 frames, but is shown higher by half a sine wave, up to 1000, so that it flies in a bow.
 * Entry: nothing; in the running task valueC is the size. Exit: the packet pointer moves on.
 */
void DrawRemoveSpark(void)
{
    SVECTOR shown;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 2) {
        remove_spark_request.colour.r = remove_spark_request.colour.g = remove_spark_request.colour.b = frame * 64;
    } else {
        frame -= 2;
        if (frame < 25) {
            remove_spark_request.colour.r = remove_spark_request.colour.g = remove_spark_request.colour.b = 128;
        } else {
            task->state = -1;
            return;
        }
    }
    shown.vx = task->place.vx;
    shown.vy = task->place.vy - (rsin(task->frame * 2048 / LIGHT_FRAMES) * 1000 >> 12);
    shown.vz = task->place.vz;
    PlaceScaledBillboard(&shown, task->valueC, 0);
    remove_packet_pointer = DrawEffectSprite(&remove_spark_request, battle_frame->depths, 12, remove_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
    }
}

/*
 * @routine m_dejon 801B03A4 DrawRemoveVortex
 * WHAT IT DOES: Draws the vortex, the model that stands on the hole.
 * HOW: Gets wider for 20 frames, stays 30 and fades from 128 to 0 in 10; its height stays the same. Turns by 32 a frame.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawRemoveVortex(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 20) {
        remove_vortex_scale.vx = remove_vortex_scale.vz = frame * VORTEX_SIZE / 20;
        remove_vortex_request.fade = 128;
    } else {
        frame -= 20;
        if (frame < 30) {
            remove_vortex_scale.vx = remove_vortex_scale.vz = VORTEX_SIZE;
            remove_vortex_request.fade = 128;
        } else {
            frame -= 30;
            if (frame < 10) {
                remove_vortex_scale.vx = remove_vortex_scale.vz = VORTEX_SIZE;
                remove_vortex_request.fade = frame * -128 / 10 + 128;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    remove_vortex_turn.vy = task->frame * 32;
    RotMatrixYXZ(&remove_vortex_turn, &world);
    ScaleMatrix(&world, &remove_vortex_scale);
    world.t[0] = task->place.vx;
    world.t[1] = 0;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    remove_packet_pointer = DrawEffectModel(&remove_vortex_request, battle_frame->depths, 12, remove_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_dejon 801B0590 PullActorIntoHole
 * WHAT IT DOES: Draws one actor into the hole.
 * HOW: Over 30 frames the actor gets smaller down to nothing and moves on by the step. Then its place and size are put back and its special
 *      look ends.
 * Entry: nothing; the running task holds the first place, the step, the first size in valueC and the actor in stepC. Exit: the actor's record.
 */
void PullActorIntoHole(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    if (battle_paused) {
        return;
    }
    frame = task->frame;
    if (frame < PULL_FRAMES) {
        battleModels[task->stepC].scale = task->valueC + (0 - task->valueC) * frame / PULL_FRAMES;
    } else {
        battleModels[task->stepC].place = task->place;
        battleModels[task->stepC].scale = task->valueC;
        EndActorSpecialLook(task->stepC);
        task->state = -1;
        return;
    }
    battleModels[task->stepC].place.vx += task->step.vx;
    battleModels[task->stepC].place.vy += task->step.vy;
    battleModels[task->stepC].place.vz += task->step.vz;
    task->frame++;
}

/*
 * @routine m_dejon 801B0818 RunRemove
 * WHAT IT DOES: Runs Remove frame by frame.
 * HOW: Frame 0 opens the hole, frame 2 the vortex on it. For 30 frames three lights a frame start at random places around it and are drawn in
 *      within 27 frames. In frame 20 every target that the action hits is drawn in too. The task ends at 30.
 * Entry: nothing; the targets and their middle are kept in globals. Exit: nothing.
 */
void RunRemove(void)
{
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawRemoveHole)];
            piece->place = remove_place;
        }
        if (task->frame >= 0 && task->frame < 30) {
            for (i = 0; i < 3; i++) {
                piece = &effect_tasks[StartEffectTask(DrawRemoveSpark)];
                piece->place.vx = remove_place.vx + rand() % 10000 - 5000;
                piece->place.vy = -rand() % 5000;
                piece->place.vz = remove_place.vz + rand() % 10000 - 5000;
                piece->step.vx = (remove_place.vx - piece->place.vx) / LIGHT_FRAMES;
                piece->step.vy = -piece->place.vy / LIGHT_FRAMES;
                piece->step.vz = (remove_place.vz - piece->place.vz) / LIGHT_FRAMES;
                piece->valueC = rand() % 0xD00 + 0x500;
            }
        }
        if (task->frame == 2) {
            piece = &effect_tasks[StartEffectTask(DrawRemoveVortex)];
            piece->place = remove_place;
            piece->place.vy = 0;
        }
        if (task->frame == 20) {
            for (i = 0; i < ACTORS; i++) {
                if (remove_targets & 1 << i && hitTargetMask & 1 << i) {
                    piece = &effect_tasks[StartEffectTask(PullActorIntoHole)];
                    piece->place = battleModels[i].place;
                    piece->valueC = battleModels[i].scale;
                    piece->stepC = i;
                    piece->step.vx = (remove_place.vx - piece->place.vx) / PULL_FRAMES;
                    piece->step.vy = (remove_place.vy - piece->place.vy) / PULL_FRAMES;
                    piece->step.vz = (remove_place.vz - piece->place.vz) / PULL_FRAMES;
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
 * @routine m_dejon 801B0D0C StartRemove
 * WHAT IT DOES: Starts the spell Remove.
 * HOW: Reads 15 colours of a palette in the textures and writes 15 palettes, in each of which they stand one place further round; the first
 *      colour is always clear. The hole lies at the middle of the targets. Loads the textures and starts the task and the sound.
 * Entry: the targets as bits. Exit: the targets, their middle, the palettes.
 */
void StartRemove(s32 targets)
{
    u16 *colours;
    u16 colour;
    s32 i;
    s32 k;

    StartEffectTask(RemovePacketBufferTask);
    remove_targets = targets;
    GetTargetsCentre(targets, &remove_place);
    colours = remove_hole_colours;
    for (i = 0; i < TURNING_COLOURS; i++) {
        colour = *colours++;
        remove_hole_palettes[i][0] = 0;
        for (k = 0; k < TURNING_COLOURS; k++) {
            remove_hole_palettes[k][(k + i) % TURNING_COLOURS + 1] = colour;
        }
    }
    EffectTexturesLoad(remove_textures, 0, 0, 0);
    StartEffectTask(RunRemove);
    PlayEffectSound(32, 64, 79);
}
