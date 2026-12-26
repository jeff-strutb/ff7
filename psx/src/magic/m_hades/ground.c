/* The ground that opens for the summon Hades and the dust at its edge. */
#include "hades.h"

/* How far the battle's camera is moved at this moment. */
typedef struct {
    s16 y;                      /* 0: up or down */
} CameraShake;

extern SpriteFrameRequest ground_dust_sprite;
extern MATRIX ground_dust_matrix;
extern CameraShake cameraShakeY;

/*
 * @routine m_hades 801B5310 RunHadesGroundDust
 * WHAT IT DOES: A task that throws up dust along the edge of the growing ground.
 * HOW: Draws all clouds of its set and moves them outwards; they slow down, grow and are gone after 15 frames. For 54 frames
 *      it starts new ones on a circle as wide as the ground, one more in each frame up to 25.
 * Entry: nothing; the running task holds the middle (place), the speed (stepY) and what is added to it (valueB), how many
 *        clouds come in a frame (valueD) and which set of dust is its own (valueE). Exit: the task ends after 72 frames.
 */
void RunHadesGroundDust(void)
{
    MATRIX view;
    ShownEffectTask *task;
    HadesDust *set;
    s32 i;
    s32 free;
    s32 angle;                  /* at the end a size by chance */
    s32 length;                 /* a distance, then a speed */
    s32 scale;

    task = RUNNING_TASK;
    set = particles->early.dust[task->valueE];
    for (i = 0; i < DUST_CLOUDS; i++) {
        if (set[i].active) {
            ground_dust_sprite.frame = set[i].frame | 0x8000;
            ground_dust_sprite.palette = 64;
            ground_dust_matrix.m[0][0] = ground_dust_matrix.m[1][1] = ground_dust_matrix.m[2][2] = set[i].size;
            ground_dust_matrix.t[0] = set[i].x;
            ground_dust_matrix.t[1] = set[i].y;
            ground_dust_matrix.t[2] = set[i].z;
            CompMatrix(&summon_view, &ground_dust_matrix, &view);
            SetRotMatrix(&ground_dust_matrix);
            SetTransMatrix(&view);
            battle_packet_pointer = DrawEffectSpriteFrame(&ground_dust_sprite, battle_frame->depths, 12, battle_packet_pointer);
            if (!battle_paused) {
                set[i].x += set[i].stepX;
                set[i].z += set[i].stepZ;
                set[i].stepX -= set[i].stepX >> 3;
                set[i].stepZ -= set[i].stepZ >> 3;
                set[i].size += 16;
                if (set[i].frame >= 15) {
                    set[i].active = 0;
                }
                set[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 72) {
            task->state = -1;
        }
        if (task->frame < 54) {
            scale = 6400;
            if (task->valueD > 24) {
                task->valueD = 24;
            }
            task->valueD++;
            for (i = 0; i < task->valueD; i++) {
                for (free = 0; free < DUST_CLOUDS; free++) {
                    if (!set[free].active) {
                        break;
                    }
                }
                if (free >= DUST_CLOUDS) {
                    break;
                }
                set[free].active = 1;
                set[free].frame = 0;
                angle = rand() % 4096;
                length = rand() % 240 + ground_radius;
                set[free].x = task->place.vx + (rcos(angle) * length >> 12);
                set[free].y = task->place.vy - rand() % 40;
                set[free].z = task->place.vz - (rsin(angle) * length >> 12);
                length = task->stepY + 190 + rand() % 95;
                set[free].stepX = rcos(angle) * length >> 12;
                set[free].stepZ = -(rsin(angle) * length >> 12);
                angle = rand() % 3328 + 0x600;
                set[free].size = scale * angle >> 12;
            }
            task->stepY += task->valueB;
            if (task->stepY < 0) {
                task->stepY = 0;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B5790 RunHadesGround
 * WHAT IT DOES: A task that draws the ground, which spreads out, shakes, turns and rises.
 * HOW: The ground has a matrix of its own, on which the flames, pillars and lights stand too; only the copy it is drawn with is made
 *      larger. The width of the dust's circle follows a width that is counted apart from the limit the mesh is cut at. The
 *      phases last 2, 12, 8, 32, 34 and 99 frames; from the third to the fifth the camera shakes in every other frame.
 * Entry: nothing; the running task holds the width (stepX) with its step (valueB), the angle (stepY) with its step (stepZ),
 *        the limit (valueC) with its step (stepC) and the height (valueD) with its step (stepD). Exit: the task ends
 *        with the summon.
 */
void RunHadesGround(void)
{
    SVECTOR turn;
    MATRIX placed;
    VECTOR scale;
    ShownEffectTask *task;
    HadesWork *work;
    s32 frame;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = task->stepY + 100;
    turn.vz = 0;
    RotMatrix(&turn, &ground_matrix);
    placed = ground_matrix;
    placed.t[0] = placed.t[1] = placed.t[2] = 0;
    scale.vx = scale.vz = 0x2000;
    scale.vy = task->valueD;
    ScaleMatrix(&placed, &scale);
    CompMatrix(&summon_view, &ground_matrix, &ground_view);
    CompMatrix(&summon_view, &placed, &placed);
    SetRotMatrix(&placed);
    SetTransMatrix(&placed);
    work = FAST_WORK;
    work->model = ground_mesh;
    work->shift = 12;
    work->order = battle_frame->depths;
    work->packet = battle_packet_pointer;
    battle_packet_pointer = DrawHadesGround(work, task->valueC);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 2) {
            task->stepX += task->valueB;
            ground_radius = task->stepX / 3 * 2 - 100;
        } else if ((frame -= 2) < 12) {
            task->valueC += task->stepC;
            task->stepX += task->valueB;
            ground_radius = task->stepX / 3 * 2 - 100;
        } else if ((frame -= 12) < 8) {
            task->valueC = 1550;
            cameraShakeY.y = (task->frame & 1) * 35;
            ground_radius = task->stepX / 3 * 2 - 100;
        } else if ((frame -= 8) < 32) {
            task->stepY += task->stepZ;
            task->stepZ -= task->stepZ >> 3;
            ground_matrix.t[1] = -(frame * 12);
            task->valueD += task->stepD;
            cameraShakeY.y = (task->frame & 1) * 70;
        } else if ((frame -= 32) < 34) {
            cameraShakeY.y = (task->frame & 1) * 70;
        } else if ((frame -= 34) < 99) {
            cameraShakeY.y = 0;
        } else if (summon_over < 0) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B5B00 StartHadesGround
 * WHAT IT DOES: A task that starts the ground and its dust after six frames.
 * HOW: Gives both their widths and speeds and empties the first set of dust.
 * Entry: nothing; the running task. Exit: the task ends with that start.
 */
void StartHadesGround(void)
{
    ShownEffectTask *task;
    ShownEffectTask *part;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 6) {
            part = START_TASK(RunHadesGround);
            part->valueB = 250;
            part->stepZ = 76;
            part->stepC = 120;
            part->stepX = 0;
            part->stepY = 0;
            part->valueD = 0;
            part->valueC = 0;
            part->stepD = 157;
            part = START_TASK(RunHadesGroundDust);
            part->place.vx = part->place.vz = 0;
            part->place.vy = -110;
            part->stepY = 190;
            part->valueB = -8;
            part->valueD = 4;
            part->valueE = 0;
            for (i = 0; i < DUST_CLOUDS; i++) {
                particles->early.dust[0][i].active = 0;
            }
            task->state = -1;
        }
        task->frame++;
    }
}
