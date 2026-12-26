/* The four pillars that rise out of the ground of the summon Hades, and the dust at their feet. */
#include "hades.h"

#define PILLARS 4
#define PILLAR_WIDTH 320                /* of the mesh */
#define PILLAR_HEIGHT 2805              /* of the mesh */

extern SpriteFrameRequest pillar_dust_sprite;
extern MATRIX pillar_dust_matrix;
extern s32 pillar_widths[PILLARS];
extern s32 pillar_heights[PILLARS];
extern s32 pillar_angles[PILLARS];
extern s32 pillar_rising_frames[PILLARS];
extern s32 pillar_x[PILLARS];
extern s32 pillar_z[PILLARS];
extern s32 pillar_starts[PILLARS];
extern s32 pillar_y[PILLARS];
/*
 * @routine m_hades 801B5C1C RunHadesPillarDust
 * WHAT IT DOES: A task that throws up dust round the foot of a rising pillar.
 * HOW: As for the ground's dust, but the clouds get smaller, the circle keeps its width, and new ones, up to six in a
 *      frame, start for 20 frames only.
 * Entry: nothing; the running task holds the middle (place), the speed (stepY) and what is added to it (valueB), how many
 *        clouds come in a frame (valueD) and which set of dust is its own (valueE). Exit: the task ends after 36 frames.
 */
void RunHadesPillarDust(void)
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
            pillar_dust_sprite.frame = set[i].frame | 0x8000;
            pillar_dust_sprite.palette = 64;
            pillar_dust_matrix.m[0][0] = pillar_dust_matrix.m[1][1] = pillar_dust_matrix.m[2][2] = set[i].size;
            pillar_dust_matrix.t[0] = set[i].x;
            pillar_dust_matrix.t[1] = set[i].y;
            pillar_dust_matrix.t[2] = set[i].z;
            CompMatrix(&summon_view, &pillar_dust_matrix, &view);
            SetRotMatrix(&pillar_dust_matrix);
            SetTransMatrix(&view);
            battle_packet_pointer = DrawEffectSpriteFrame(&pillar_dust_sprite, battle_frame->depths, 12, battle_packet_pointer);
            if (!battle_paused) {
                set[i].x += set[i].stepX;
                set[i].z += set[i].stepZ;
                set[i].stepX -= set[i].stepX >> 3;
                set[i].stepZ -= set[i].stepZ >> 3;
                set[i].size -= 8;
                if (set[i].frame >= 15) {
                    set[i].active = 0;
                }
                set[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 36) {
            task->state = -1;
        }
        if (task->frame < 20) {
            scale = 6400;
            if (task->valueD > 5) {
                task->valueD = 5;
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
                length = rand() % 90 + 180;
                set[free].x = task->place.vx + (rcos(angle) * length >> 12);
                set[free].y = task->place.vy - rand() % 30;
                set[free].z = task->place.vz - (rsin(angle) * length >> 12);
                length = task->stepY + 110 + rand() % 55;
                set[free].stepX = rcos(angle) * length >> 12;
                set[free].stepZ = -(rsin(angle) * length >> 12);
                angle = rand() % 2944 + 0x580;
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
 * @routine m_hades 801B60A0 RunHadesPillar
 * WHAT IT DOES: A task that draws one pillar and lets it rise out of the ground.
 * HOW: The pillar goes up to the ground's height, slower and slower, while the limit it is cut at goes down its mesh, so
 *      nothing shows below the ground. The mesh is brought to the pillar's own width and height.
 * Entry: nothing; the running task holds the place with its step (stepY), the limit (valueD) with its step (stepD), which
 *        pillar it is (valueE) and for how many frames it rises (valueF). Exit: the task ends with the summon.
 */
void RunHadesPillar(void)
{
    SVECTOR turn;
    MATRIX view;
    VECTOR scale;
    ShownEffectTask *task;
    HadesWork *work;
    s32 which;

    task = RUNNING_TASK;
    which = task->valueE;
    turn.vx = 0;
    turn.vy = pillar_angles[which];
    turn.vz = 0;
    RotMatrix(&turn, &view);
    view.t[0] = task->place.vx;
    view.t[1] = task->place.vy;
    view.t[2] = task->place.vz;
    scale.vx = scale.vz = (pillar_widths[which] << 12) / PILLAR_WIDTH;
    scale.vy = (pillar_heights[which] << 12) / PILLAR_HEIGHT;
    ScaleMatrix(&view, &scale);
    CompMatrix(&summon_view, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    work = FAST_WORK;
    work->model = pillar_mesh;
    work->shift = 12;
    work->order = battle_frame->depths;
    work->packet = battle_packet_pointer;
    battle_packet_pointer = DrawHadesPillar(work, task->valueD);
    if (summon_over < 0) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < task->valueF) {
            task->place.vy += task->stepY;
            task->stepY -= task->stepY >> 3;
            if (task->place.vy < 0) {
                task->place.vy = 0;
            }
            task->valueD += task->stepD;
            task->stepD -= task->stepD >> 3;
            if (task->valueD > 0) {
                task->valueD = 0;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B62E0 StartHadesPillars
 * WHAT IT DOES: A task that starts the four pillars, each at its own time, and the dust at their feet.
 * HOW: A pillar begins a seventh of its way per frame and all cut away. Its dust uses the set after the ground's and those of the
 *      pillars before it.
 * Entry: nothing; the running task. Exit: the task ends with the start of the last pillar.
 */
void StartHadesPillars(void)
{
    ShownEffectTask *task;
    ShownEffectTask *pillar;
    ShownEffectTask *dust;
    s32 i;
    s32 j;

    if (!battle_paused) {
        task = RUNNING_TASK;
        for (i = 0; i < PILLARS; i++) {
            if (task->frame == pillar_starts[i]) {
                pillar = START_TASK(RunHadesPillar);
                pillar->place.vx = pillar_x[i];
                pillar->place.vy = pillar_y[i];
                pillar->place.vz = pillar_z[i];
                pillar->stepY = -(pillar->place.vy / 7);
                pillar->valueD = -PILLAR_HEIGHT;
                pillar->stepD = 400;
                pillar->valueE = i;
                pillar->valueF = pillar_rising_frames[i];
                dust = START_TASK(RunHadesPillarDust);
                dust->place = pillar->place;
                dust->place.vy = -70;
                dust->stepY = 110;
                dust->valueB = -8;
                dust->valueD = 2;
                dust->valueE = i + 1;
                for (j = 0; j < DUST_CLOUDS; j++) {
                    particles->early.dust[i + 1][j].active = 0;
                }
            }
        }
        if (task->frame >= pillar_starts[3]) {
            task->state = -1;
        }
        task->frame++;
    }
}
