/* The smoke the reaper comes out of and goes into. Its puffs lie in a ring of 144 places; a task draws four of them. */
#include "death.h"

#define PUFF_PICTURES 11
#define PUFF_SIZE 0x12AA

/*
 * @routine m_death 801B1F14 DrawDeathSmokeSpreading
 * WHAT IT DOES: Draws four puffs that spread out from the reaper.
 * HOW: In each frame a puff goes away from the reaper's place by the 32nd part of its distance. It shows eleven pictures.
 * Entry: nothing; the running task holds the frame and the first puff. Exit: the packet pointer moves on.
 */
void DrawDeathSmokeSpreading(void)
{
    VECTOR way;
    ShownEffectTask *task;
    MATRIX *matrix;
    DR_MODE *packet;
    s32 speed;
    s32 n;
    s32 i;

    task = RUNNING_TASK;
    death_spreading_request.frame = task->frame;
    n = task->valueD;
    for (i = 0; i < 4; i++) {
        if (!battle_paused) {
            way.vx = death_puffs[n].vx - death_reaper_place.vx;
            way.vy = death_puffs[n].vy - death_reaper_place.vy;
            way.vz = death_puffs[n].vz - death_reaper_place.vz;
            speed = VectorNormal(&way, &way);
            speed = SquareRoot0(speed) >> 5;
            death_puffs[n].vx += speed * way.vx >> 12;
            death_puffs[n].vy += speed * way.vy >> 12;
            death_puffs[n].vz += speed * way.vz >> 12;
        }
        matrix = PlaceScaledBillboard(&death_puffs[n], death_puffs[n].pad, 0);
        if (matrix->t[2] > 0) {
            packet = death_packet_pointer;
            SetDrawMode(packet, 0, 1, 32, 0);
            addPrim(&battle_frame->depths[matrix->t[2] >> 4], packet);
            packet++;
            death_packet_pointer = packet;
        }
        death_packet_pointer = DrawEffectSpriteFrame(&death_spreading_request, battle_frame->depths, 12, death_packet_pointer);
        n++;
        if (n >= PUFFS) {
            n = 0;
        }
    }
    if (task->frame >= PUFF_PICTURES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_death 801B2228 DrawDeathSmokeSinking
 * WHAT IT DOES: Draws one puff that circles down round the reaper and grows dark.
 * HOW: Its place is on a circle round the task's place. In each frame it sinks, goes round, moves outwards and grows a little; its colour goes from
 *      48 down by 4. It shows eleven pictures.
 * Entry: nothing; the running task holds place, angle, size and distance with their steps. Exit: the packet pointer moves on.
 */
void DrawDeathSmokeSinking(void)
{
    SVECTOR turn;
    SVECTOR place;
    MATRIX matrix;
    ShownEffectTask *task;
    MATRIX *drawn;
    DR_MODE *packet;

    task = RUNNING_TASK;
    death_sinking_request.frame = task->frame;
    death_sinking_request.colour.r = death_sinking_request.colour.g = death_sinking_request.colour.b = 48 - task->frame * 4;
    turn.vx = 0;
    turn.vy = task->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    place.vx = task->valueB;
    place.vy = 0;
    place.vz = 0;
    ApplyMatrixSV(&matrix, &place, &place);
    place.vx += task->place.vx;
    place.vy += task->place.vy;
    place.vz += task->place.vz;
    drawn = PlaceScaledBillboard(&place, task->stepZ, 0);
    if (drawn->t[2] > 0) {
        packet = death_packet_pointer;
        SetDrawMode(packet, 0, 1, 32, 0);
        addPrim(&battle_frame->depths[drawn->t[2] >> 4], packet);
        packet++;
        death_packet_pointer = packet;
    }
    death_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&death_sinking_request, battle_frame->depths, 12, death_packet_pointer);
    if (task->frame >= PUFF_PICTURES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vy += task->valueC;
        task->stepX -= task->stepY;
        task->stepZ += task->stepZ >> 8;
        task->valueB += task->stepC;
        task->frame++;
    }
}

/*
 * @routine m_death 801B2478 DrawDeathSmokeGathering
 * WHAT IT DOES: Draws four puffs that gather at the reaper's place.
 * HOW: As DrawDeathSmokeSpreading, but towards the place, by the 64th part of the distance in each frame.
 * Entry: nothing; the running task holds the frame and the first puff. Exit: the packet pointer moves on.
 */
void DrawDeathSmokeGathering(void)
{
    VECTOR way;
    ShownEffectTask *task;
    MATRIX *matrix;
    DR_MODE *packet;
    s32 speed;
    s32 n;
    s32 i;

    task = RUNNING_TASK;
    death_gathering_request.frame = task->frame;
    n = task->valueD;
    for (i = 0; i < 4; i++) {
        if (!battle_paused) {
            way.vx = death_reaper_place.vx - death_puffs[n].vx;
            way.vy = death_reaper_place.vy - death_puffs[n].vy;
            way.vz = death_reaper_place.vz - death_puffs[n].vz;
            speed = VectorNormal(&way, &way);
            speed = SquareRoot0(speed) >> 6;
            death_puffs[n].vx += speed * way.vx >> 12;
            death_puffs[n].vy += speed * way.vy >> 12;
            death_puffs[n].vz += speed * way.vz >> 12;
        }
        matrix = PlaceScaledBillboard(&death_puffs[n], death_puffs[n].pad, 0);
        if (matrix->t[2] > 0) {
            packet = death_packet_pointer;
            SetDrawMode(packet, 0, 1, 32, 0);
            addPrim(&battle_frame->depths[matrix->t[2] >> 4], packet);
            packet++;
            death_packet_pointer = packet;
        }
        death_packet_pointer = DrawEffectSpriteFrame(&death_gathering_request, battle_frame->depths, 12, death_packet_pointer);
        n++;
        if (n >= PUFFS) {
            n = 0;
        }
    }
    if (task->frame >= PUFF_PICTURES) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_death 801B278C RunDeathSmoke
 * WHAT IT DOES: Runs the smoke and the dark of the magic, and lets the reaper come in frame 30.
 * HOW: Frames 1 to 16 start puffs high up that gather, frames 6 to 26 puffs that circle down, and frames 21 to 95 puffs at the reaper's place that
 *      spread out, one more in each frame up to five. The stage goes half dark in ten frames and comes back from frame 95 on. It ends in
 *      frame 103.
 * Entry: nothing; the running task holds the reaper's place, its angle, and 1 in valueD against several targets. Exit: nothing.
 */
void RunDeathSmoke(void)
{
    ShownEffectTask *task;
    MovingEffectTask *puff;
    ShownEffectTask *started;
    s32 size;
    s32 n;
    s32 i;
    s32 scale;
    s16 fade;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 30) {
            started = START_TASK(task->valueD ? RunDeathReaperOnAll : RunDeathReaperOnOne);
            started->place = task->place;
            started->stepX = task->stepX;
        }
        if (task->frame >= 1 && task->frame <= 16) {
            n = death_next_puff;
            effect_tasks[StartEffectTask(DrawDeathSmokeGathering)].valueD = n;
            scale = PUFF_SIZE;
            for (i = 0; i < 4; i++) {
                size = rand() % 0x1000 + 0x800;
                death_puffs[n].vx = task->place.vx + rand() % 1800 - 900;
                death_puffs[n].vy = task->place.vy - 2650;
                death_puffs[n].vz = task->place.vz + rand() % 1800 - 900;
                death_puffs[n].pad = scale * size >> 12;
                n++;
                if (n >= PUFFS) {
                    n = 0;
                }
            }
            death_next_puff = n;
        }
        if (task->frame >= 6 && task->frame <= 26) {
            scale = PUFF_SIZE;
            for (i = 0; i < 5; i++) {
                size = rand() % 0x800 + 0x700;
                started = START_TASK(DrawDeathSmokeSinking);
                started->place = task->place;
                started->place.vy -= 2550;
                started->stepX = (death_next_puff + i & 0xFFF) * 64;
                started->stepY = rand() % 28 + 32;
                started->stepZ = scale * size >> 12;
                started->valueB = rand() % 30 + 28;
                started->valueC = rand() % 60 + 220;
                started->stepC = rand() % 15 + 20;
            }
        }
        if (task->frame >= 21 && task->frame <= 95) {
            n = death_next_puff;
            effect_tasks[StartEffectTask(DrawDeathSmokeSpreading)].valueD = n;
            scale = PUFF_SIZE;
            task->valueB++;
            if (task->valueB >= 5) {
                task->valueB = 5;
            }
            for (i = 0; i < task->valueB; i++) {
                size = rand() % 0xC00 + 0x700;
                death_puffs[n].vx = task->place.vx + rand() % 1100 - 550;
                death_puffs[n].vy = task->place.vy;
                death_puffs[n].vz = task->place.vz + rand() % 1100 - 550;
                death_puffs[n].pad = scale * size >> 12;
                n++;
                if (n >= PUFFS) {
                    n = 0;
                }
            }
            death_next_puff = n;
        }
        if (task->frame < 10) {
            STAGE_FADE->red = STAGE_FADE->green = STAGE_FADE->blue = 0;
            fade = task->frame * 204;
        } else if (task->frame >= 95) {
            fade = 0x800 - (task->frame - 95) * 256;
            if (fade < 0) {
                fade = 0;
            }
        } else {
            fade = 0x800;
        }
        if (task->frame >= 103) {
            fade = 0;
            task->state = -1;
        }
        STAGE_FADE->level = fade;
        task->frame++;
    }
}
