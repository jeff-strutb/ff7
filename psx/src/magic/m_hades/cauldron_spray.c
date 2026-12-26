/* The spray that shoots out of the summon Hades' cauldron. */
#include "hades.h"

#define SPRAY_FRAMES 29
#define SPRITE_KIND 0x2E000000          /* over the three bytes of a sprite's colour */

extern SpriteFrameRequest spray_sprite;
extern MATRIX spray_matrix;

/*
 * @routine m_hades 801B8D48 RunHadesCauldronSpray
 * WHAT IT DOES: A task that sprays drops out of the cauldron.
 * HOW: Draws all drops in Hades' own space and moves them up, out and down again; they grow, go from red to blue and back,
 *      and are gone after 23 frames. New ones, ten or more in a frame, begin on a circle.
 * Entry: nothing; the running task. Exit: the task ends after 29 frames.
 */
void RunHadesCauldronSpray(void)
{
    MATRIX view;
    ShownEffectTask *task;
    HadesSpray *set;
    s32 i;
    s32 free;
    s32 count;
    s32 scale;
    s32 angle;                  /* at the end a size by chance */
    s32 length;                 /* a distance, a speed, then a time */

    task = RUNNING_TASK;
    set = particles->spray;
    for (i = 0; i < SPRAY_DROPS; i++) {
        if (set[i].active) {
            spray_sprite.frame = set[i].frame & 0xF;
            spray_sprite.colour = *(u32 *)&set[i].red | SPRITE_KIND;
            spray_matrix.m[0][0] = spray_matrix.m[1][1] = spray_matrix.m[2][2] = set[i].size;
            spray_matrix.t[0] = set[i].x;
            spray_matrix.t[1] = set[i].y;
            spray_matrix.t[2] = set[i].z;
            CompMatrix(&hades_view, &spray_matrix, &view);
            SetRotMatrix(&spray_matrix);
            SetTransMatrix(&view);
            battle_packet_pointer = DrawEffectSpriteFrame(&spray_sprite, battle_frame->depths, 12, battle_packet_pointer);
            if (!battle_paused) {
                set[i].x += set[i].stepX;
                set[i].y += set[i].stepY;
                set[i].z += set[i].stepZ;
                set[i].stepX -= set[i].stepX >> 6;
                set[i].stepZ -= set[i].stepZ >> 6;
                set[i].size += set[i].growth;
                set[i].stepY += set[i].fall;
                set[i].fall -= set[i].fall >> 4;
                if (set[i].toBlue) {
                    set[i].red -= set[i].shadeStep;
                    set[i].blue += set[i].shadeStep;
                    if (set[i].red < 0) {
                        set[i].red = 0;
                        set[i].toBlue ^= 1;
                    }
                } else {
                    set[i].red += set[i].shadeStep;
                    set[i].blue -= set[i].shadeStep;
                    if (set[i].blue < 0) {
                        set[i].blue = 0;
                        set[i].toBlue ^= 1;
                    }
                }
                if (set[i].frame >= 23) {
                    set[i].active = 0;
                }
                set[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= SPRAY_FRAMES) {
            task->state = -1;
        }
        if (task->frame < SPRAY_FRAMES) {
            scale = 0x1B80 * SUMMON_SCALE >> 12;
            count = (59 - task->frame) / 6 + rand() % 6;
            if (count < 10) {
                count = 10;
            }
            for (i = 0; i < count; i++) {
                for (free = 0; free < SPRAY_DROPS; free++) {
                    if (!set[free].active) {
                        break;
                    }
                }
                if (free >= SPRAY_DROPS) {
                    break;
                }
                set[free].active = 1;
                set[free].frame = 0;
                angle = rand() % 4096;
                length = rand() % 400 + 60;
                set[free].x = rcos(angle) * length >> 12;
                set[free].y = -(rand() % 110 + 35);
                set[free].z = -(rsin(angle) * length >> 12);
                set[free].growth = rand() % 16 + 32;
                length = rand() % 80 + 115;
                set[free].stepX = rcos(angle) * length >> 12;
                set[free].stepY = -(rand() % 150 + 400);
                set[free].stepZ = -(rsin(angle) * length >> 12);
                set[free].fall = rand() % 14 + 28;
                length = rand() % 6 + 6;
                set[free].red = 128;
                set[free].blue = 0;
                set[free].shadeStep = 128 / length;
                set[free].toBlue = 0;
                angle = rand() % 2816 + 0x800;
                set[free].size = scale * angle >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B98BC StartHadesCauldronSpray
 * WHAT IT DOES: A task that starts the spray after two frames.
 * HOW: Empties the places of all drops.
 * Entry: nothing; the running task. Exit: the task ends with that start.
 */
void StartHadesCauldronSpray(void)
{
    ShownEffectTask *task;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 2) {
            StartEffectTask(RunHadesCauldronSpray);
            for (i = 0; i < SPRAY_DROPS; i++) {
                particles->spray[i].active = 0;
            }
            task->state = -1;
        }
        task->frame++;
    }
}
