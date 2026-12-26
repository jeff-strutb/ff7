/* The electric sparks on both sides of Emerald Weapon in Aire Tam Storm, and the smoke. */
/* @build old late */
#include "aire_tam.h"

#define FULL_SIZE 6400                  /* a new particle gets a random part of it */

/*
 * @routine m_wep4 801B164C RunAireTamMinusSparks
 * WHAT IT DOES: Runs the electric sparks on the side of negative x.
 * HOW: Draws the sparks that are in use, moves them, slows them by an eighth a frame and frees them after 8 pictures. From frame 32 to 111 two new
 *      ones a frame start at the ninth body part of the attacker and two at the eleventh, at random places around them, and fly toward negative x and
 *      down. All stand at the depth of the attacker: the random depth is written to the place, which is then replaced, and not to the shift it is
 *      worked out from. It ends after frame 118. While the battle is paused the sparks are drawn but do not move.
 * Entry: nothing; the running task holds the number of its list. Exit: the packet pointer moves on.
 */
void RunAireTamMinusSparks(void)
{
    SVECTOR first;
    SVECTOR second;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;
    StormParticle *particles;
    s32 i;
    s32 slot;
    s32 count;
    s32 size;
    s32 factor;
    s32 shift;

    task = &effect_tasks[current_effect_task];
    particles = aire_tam_particles[task->target];
    GetActorBonePosition(aire_tam_user, 8, &first);
    GetActorBonePosition(aire_tam_user, 10, &second);
    turn.vx = 0;
    turn.vy = 0x800;
    turn.vz = 0;
    for (i = 0; i < PARTICLES; i++) {
        if (particles[i].inUse) {
            aire_tam_minus_spark_request.frame = particles[i].frame;
            shift = particles[i].step.vz;
            if (shift & 1) {
                particles[i].place.vz = aire_tam_user_place.vz + shift;
            } else {
                particles[i].place.vz = aire_tam_user_place.vz - shift;
            }
            RotMatrix(&turn, &matrix);
            scale.vx = scale.vy = scale.vz = particles[i].size;
            ScaleMatrix(&matrix, &scale);
            PlaceBillboard(&particles[i].place, -(particles[i].size >> 3), &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            aire_tam_packet_pointer = DrawEffectSpriteFrame(&aire_tam_minus_spark_request, battle_frame->depths, 12, aire_tam_packet_pointer);
            if (!battle_paused) {
                particles[i].place.vx += particles[i].step.vx;
                particles[i].place.vy += particles[i].step.vy;
                particles[i].step.vx -= particles[i].step.vx >> 3;
                particles[i].step.vy -= particles[i].step.vy >> 3;
                if (particles[i].frame >= 7) {
                    particles[i].inUse = 0;
                }
                particles[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 118) {
            task->state = -1;
        }
        if (task->frame >= 32 && task->frame <= 111) {
            size = FULL_SIZE;
            count = task->frame >> 4;
            if (count == 0) {
                count = 1;
            }
            if (count >= 2) {
                count = 2;
            }
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < PARTICLES; slot++) {
                    if (!particles[slot].inUse) {
                        break;
                    }
                }
                if (slot >= PARTICLES) {
                    break;
                }
                particles[slot].inUse = 1;
                particles[slot].frame = 0;
                particles[slot].place.vx = first.vx - (rand() % 1100 - 700);
                particles[slot].place.vy = first.vy + (rand() % 1400 - 900);
                particles[slot].place.vz = rand() % 1000 + 700;
                particles[slot].step.vx = -(rand() % 55 + 30);
                particles[slot].step.vy = rand() % 40 + 28;
                factor = rand() % 0xB00 + 0xB00;
                particles[slot].size = size * factor >> 12;
            }
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < PARTICLES; slot++) {
                    if (!particles[slot].inUse) {
                        break;
                    }
                }
                if (slot >= PARTICLES) {
                    break;
                }
                particles[slot].inUse = 1;
                particles[slot].frame = 0;
                particles[slot].place.vx = second.vx - (rand() % 2100 - 1300) + 700;
                particles[slot].place.vy = second.vy + (rand() % 1200 - 600);
                particles[slot].place.vz = rand() % 900 + 700;
                particles[slot].step.vx = -(rand() % 105 + 60);
                particles[slot].step.vy = rand() % 40 + 28;
                factor = rand() % 0x800 + 0xA00;
                particles[slot].size = size * factor >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_wep4 801B1CE0 RunAireTamPlusSparks
 * WHAT IT DOES: Runs the electric sparks on the side of positive x.
 * HOW: Draws the sparks that are in use, moves them, slows them by an eighth a frame and frees them after 8 pictures. From frame 32 to 111 two new
 *      ones a frame start at the 22nd body part of the attacker and two at the 24th, at random places around them, and fly toward positive x and
 *      down. All stand at the depth of the attacker: the random depth is written to the place, which is then replaced, and not to the shift it is
 *      worked out from. It ends after frame 118. While the battle is paused the sparks are drawn but do not move.
 * Entry: nothing; the running task holds the number of its list. Exit: the packet pointer moves on.
 */
void RunAireTamPlusSparks(void)
{
    SVECTOR first;
    SVECTOR second;
    MovingEffectTask *task;
    StormParticle *particles;
    s32 i;
    s32 slot;
    s32 count;
    s32 size;
    s32 factor;
    s32 shift;

    task = &effect_tasks[current_effect_task];
    particles = aire_tam_particles[task->target];
    GetActorBonePosition(aire_tam_user, 21, &first);
    GetActorBonePosition(aire_tam_user, 23, &second);
    for (i = 0; i < PARTICLES; i++) {
        if (particles[i].inUse) {
            aire_tam_plus_spark_request.frame = particles[i].frame;
            shift = particles[i].step.vz;
            if (shift & 1) {
                particles[i].place.vz = aire_tam_user_place.vz + shift;
            } else {
                particles[i].place.vz = aire_tam_user_place.vz - shift;
            }
            PlaceScaledBillboard(&particles[i].place, particles[i].size, -(particles[i].size >> 3));
            aire_tam_packet_pointer = DrawEffectSpriteFrame(&aire_tam_plus_spark_request, battle_frame->depths, 12, aire_tam_packet_pointer);
            if (!battle_paused) {
                particles[i].place.vx += particles[i].step.vx;
                particles[i].place.vy += particles[i].step.vy;
                particles[i].step.vx -= particles[i].step.vx >> 3;
                particles[i].step.vy -= particles[i].step.vy >> 3;
                if (particles[i].frame >= 7) {
                    particles[i].inUse = 0;
                }
                particles[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 118) {
            task->state = -1;
        }
        if (task->frame >= 32 && task->frame <= 111) {
            size = FULL_SIZE;
            count = task->frame >> 4;
            if (count == 0) {
                count = 1;
            }
            if (count >= 2) {
                count = 2;
            }
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < PARTICLES; slot++) {
                    if (!particles[slot].inUse) {
                        break;
                    }
                }
                if (slot >= PARTICLES) {
                    break;
                }
                particles[slot].inUse = 1;
                particles[slot].frame = 0;
                particles[slot].place.vx = first.vx + (rand() % 1100 - 700);
                particles[slot].place.vy = first.vy + (rand() % 1400 - 900);
                particles[slot].place.vz = rand() % 1000 + 700;
                particles[slot].step.vx = rand() % 55 + 30;
                particles[slot].step.vy = rand() % 40 + 28;
                factor = rand() % 0xB00 + 0xB00;
                particles[slot].size = size * factor >> 12;
            }
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < PARTICLES; slot++) {
                    if (!particles[slot].inUse) {
                        break;
                    }
                }
                if (slot >= PARTICLES) {
                    break;
                }
                particles[slot].inUse = 1;
                particles[slot].frame = 0;
                particles[slot].place.vx = second.vx + rand() % 2100 - 2000;
                particles[slot].place.vy = second.vy + (rand() % 1200 - 600);
                particles[slot].place.vz = rand() % 900 + 700;
                particles[slot].step.vx = rand() % 105 + 60;
                particles[slot].step.vy = rand() % 40 + 28;
                factor = rand() % 0x800 + 0xA00;
                particles[slot].size = size * factor >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_wep4 801B2320 RunAireTamSmoke
 * WHAT IT DOES: Runs the smoke that comes out on both sides.
 * HOW: Draws the puffs that are in use, moves them, slows them by a sixteenth a frame and frees them after 16 pictures. From frame 1 to 76 one to
 *      three new puffs a frame start on each side, 400 to 3000 units from the middle of the stage and 400 above the middle of the attacker, and fly
 *      outward and down. It ends after frame 91. While the battle is paused the puffs are drawn but do not move.
 * Entry: nothing; the running task holds the number of its list. Exit: the packet pointer moves on.
 */
void RunAireTamSmoke(void)
{
    MovingEffectTask *task;
    StormParticle *particles;
    s32 i;
    s32 slot;
    s32 count;
    s32 size;
    s32 factor;

    task = &effect_tasks[current_effect_task];
    particles = aire_tam_particles[task->target];
    for (i = 0; i < PARTICLES; i++) {
        if (particles[i].inUse) {
            aire_tam_smoke_request.frame = particles[i].frame;
            PlaceScaledBillboard(&particles[i].place, particles[i].size, -(particles[i].size >> 3));
            aire_tam_packet_pointer = DrawEffectSpriteFrame(&aire_tam_smoke_request, battle_frame->depths, 12, aire_tam_packet_pointer);
            if (!battle_paused) {
                particles[i].place.vx += particles[i].step.vx;
                particles[i].place.vy += particles[i].step.vy;
                particles[i].place.vz += particles[i].step.vz;
                particles[i].step.vx -= particles[i].step.vx >> 4;
                particles[i].step.vy -= particles[i].step.vy >> 4;
                particles[i].step.vz -= particles[i].step.vz >> 4;
                if (particles[i].frame >= 15) {
                    particles[i].inUse = 0;
                }
                particles[i].frame++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= 91) {
            task->state = -1;
        }
        if (task->frame >= 1 && task->frame <= 76) {
            size = FULL_SIZE;
            count = task->frame >> 3;
            if (count == 0) {
                count = 1;
            }
            if (count >= 3) {
                count = 3;
            }
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < PARTICLES; slot++) {
                    if (!particles[slot].inUse) {
                        break;
                    }
                }
                if (slot >= PARTICLES) {
                    break;
                }
                particles[slot].inUse = 1;
                particles[slot].frame = 0;
                particles[slot].place.vx = rand() % 2600 + 400;
                particles[slot].place.vy = aire_tam_user_place.vy - 400;
                particles[slot].place.vz = aire_tam_user_place.vz + (rand() % 300 - 150);
                particles[slot].step.vx = rand() % 55 + 30;
                particles[slot].step.vy = rand() % 80 + 160;
                particles[slot].step.vz = -(rand() % 60 + 20);
                factor = rand() % 0x800 + 0xB00;
                particles[slot].size = size * factor >> 12;
            }
            for (i = 0; i < count; i++) {
                for (slot = 0; slot < PARTICLES; slot++) {
                    if (!particles[slot].inUse) {
                        break;
                    }
                }
                if (slot >= PARTICLES) {
                    break;
                }
                particles[slot].inUse = 1;
                particles[slot].frame = 0;
                particles[slot].place.vx = -(rand() % 2600 + 400);
                particles[slot].place.vy = aire_tam_user_place.vy - 400;
                particles[slot].place.vz = aire_tam_user_place.vz - (rand() % 300 - 150);
                particles[slot].step.vx = -(rand() % 55 + 30);
                particles[slot].step.vy = rand() % 80 + 160;
                particles[slot].step.vz = rand() % 60 + 20;
                factor = rand() % 0x800 + 0xB00;
                particles[slot].size = size * factor >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_wep4 801B2918 AireTamUnusedPuffDraw
 * WHAT IT DOES: Moves and draws one sprite that slows down.
 * HOW: The sprite faces the camera. It loses a sixteenth of its speed each frame and ends after 15 frames. While the battle is paused it is drawn but
 *      does not move. Nothing known starts it.
 * Entry: nothing; the running task is the sprite, valueC its size. Exit: the packet pointer moves on.
 */
void AireTamUnusedPuffDraw(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    aire_tam_unused_puff_request.frame = puff->frame;
    PlaceScaledBillboard(&puff->place, puff->valueC, -(puff->valueC >> 3));
    aire_tam_packet_pointer = DrawEffectSpriteFrame(&aire_tam_unused_puff_request, battle_frame->depths, 12, aire_tam_packet_pointer);
    if (puff->frame >= 15) {
        puff->state = -1;
    }
    if (!battle_paused) {
        puff->place.vx += puff->step.vx;
        puff->place.vy += puff->step.vy;
        puff->place.vz += puff->step.vz;
        puff->step.vx -= puff->step.vx >> 4;
        puff->step.vy -= puff->step.vy >> 4;
        puff->step.vz -= puff->step.vz >> 4;
        puff->frame++;
    }
}
