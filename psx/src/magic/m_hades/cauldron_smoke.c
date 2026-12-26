/* The smoke that boils over the edge of the summon Hades' cauldron, and the moment Hades himself is there. */
#include "hades.h"

#define SMOKE_COLOURS 16

extern u32 smoke_colours[SMOKE_COLOURS];
extern SpriteFrameRequest smoke_request;
extern MATRIX smoke_matrix;
extern RECT cauldron_palette_place;

extern void ImageQueueLoad(RECT *place, u16 *colours);

/*
 * @routine m_hades 801B7A70 RunHadesCauldronSmoke
 * WHAT IT DOES: A task that lets smoke rise from the cauldron, and gives the palette there new colours.
 * HOW: Draws all clouds in Hades' own space and moves them out and up; they fall back faster and faster for five frames, get smaller and are gone
 *      after 15 frames or once they have no size. Each frame starts six to eleven new ones on a circle. The palette goes round 15 prepared ones.
 * Entry: nothing; the running task. Exit: the task ends with the summon.
 */
void RunHadesCauldronSmoke(void)
{
    MATRIX view;
    ShownEffectTask *task;
    HadesDust *set;
    s32 i;
    s32 free;
    s32 count;
    s32 scale;
    s32 angle;                  /* at the end a size by chance */
    s32 length;                 /* a distance, then a speed */

    task = RUNNING_TASK;
    set = particles->smoke;
    for (i = 0; i < CAULDRON_CLOUDS; i++) {
        if (set[i].active) {
            smoke_request.frame = set[i].frame;
            smoke_request.colour = smoke_colours[set[i].colour];
            smoke_matrix.m[0][0] = smoke_matrix.m[1][1] = smoke_matrix.m[2][2] = set[i].size;
            smoke_matrix.t[0] = set[i].x;
            smoke_matrix.t[1] = set[i].y;
            smoke_matrix.t[2] = set[i].z;
            CompMatrix(&hades_view, &smoke_matrix, &view);
            SetRotMatrix(&smoke_matrix);
            SetTransMatrix(&view);
            battle_packet_pointer = DrawEffectSpriteFrame(&smoke_request, battle_frame->depths, 12, battle_packet_pointer);
            if (!battle_paused) {
                set[i].x += set[i].stepX;
                set[i].y += set[i].stepY;
                set[i].z += set[i].stepZ;
                set[i].stepX -= set[i].stepX >> 4;
                set[i].stepZ -= set[i].stepZ >> 4;
                set[i].size -= set[i].shrink;
                set[i].stepY += set[i].fall;
                if (set[i].frame < 5) {
                    set[i].fall++;
                }
                if (set[i].frame >= 15 || set[i].size < 0) {
                    set[i].active = 0;
                }
                set[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        ImageQueueLoad(&cauldron_palette_place, cauldron_palettes[task->frame % 15]);
        if (summon_over < 0) {
            task->state = -1;
        }
        scale = 0x1040 * SUMMON_SCALE >> 12;
        count = rand() % 6 + 6;
        for (i = 0; i < count; i++) {
            for (free = 0; free < CAULDRON_CLOUDS; free++) {
                if (!set[free].active) {
                    break;
                }
            }
            if (free >= CAULDRON_CLOUDS) {
                break;
            }
            set[free].active = 1;
            set[free].frame = 0;
            angle = rand() % 4096;
            length = rand() % 90 + 180;
            set[free].x = rcos(angle) * length >> 12;
            set[free].y = -(rand() % 30 + 28);
            set[free].z = -(rsin(angle) * length >> 12);
            set[free].shrink = rand() % 16 + 8;
            length = rand() % 26 + 55;
            set[free].stepX = rcos(angle) * length >> 12;
            set[free].stepY = -(rand() % 12 + 24);
            set[free].stepZ = -(rsin(angle) * length >> 12);
            set[free].fall = rand() % 6 + 4;
            set[free].colour = rand() % SMOKE_COLOURS;
            angle = rand() % 1664 + 0x840;
            set[free].size = scale * angle >> 12;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801B8014 StartHadesCauldronSmoke
 * WHAT IT DOES: A task that starts the cauldron's smoke in the frame after Hades appears.
 * HOW: Empties the smoke's places. It does not wait while the game is paused.
 * Entry: nothing; the running task. Exit: the task ends at once.
 */
void StartHadesCauldronSmoke(void)
{
    s32 i;

    RUNNING_TASK->state = -1;
    StartEffectTask(RunHadesCauldronSmoke);
    for (i = 0; i < CAULDRON_CLOUDS; i++) {
        particles->smoke[i].active = 0;
    }
}

/*
 * @routine m_hades 801B8084 ShowHades
 * WHAT IT DOES: A task that makes Hades appear after 26 frames.
 * HOW: Tells the battle where the summon's actor stands and which way it looks, makes it a little smaller and has the
 *      cauldron's smoke start.
 * Entry: nothing; the running task. Exit: the task ends with that.
 */
void ShowHades(void)
{
    ShownEffectTask *task;
    EffectMessage *message;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 26) {
            message = NewEffectMessage(1);
            message->x = 0;
            message->y = -440;
            message->z = summon_space.t[2] + (!summon_turn.vy ? 875 : -875);
            message->angle = summon_turn.vy;
            battleModels[SUMMON_ACTOR].scale = SUMMON_SCALE;
            StartEffectTask(StartHadesCauldronSmoke);
            task->state = -1;
        }
        task->frame++;
    }
}
