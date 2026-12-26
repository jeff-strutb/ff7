/* A target of Aire Tam Storm that is thrown into the air. */
/* @build old late */
#include "aire_tam.h"

#define ON_ITS_BACK 0x800
#define LAST_FRAME 30

/*
 * @routine m_wep4 801B0074 GetAireTamActorHeights
 * WHAT IT DOES: Finds the highest and the lowest body part of an actor.
 * HOW: Goes through all body parts and compares their places along y. The caller does not use the result.
 * Entry: the actor and two numbers to fill. Exit: the y of the highest part and the y of the lowest.
 */
void GetAireTamActorHeights(s16 actor, s16 *highestY, s16 *lowestY)
{
    SVECTOR place;
    s32 highest;
    s32 lowest;
    s32 part;

    highest = 0x7FFF;
    lowest = -0x8000;
    for (part = 0; part < actor_bodies[actor].partCount; part++) {
        GetActorBonePosition(actor, part, &place);
        if (place.vy < highest) {
            highest = place.vy;
        }
        if (place.vy > lowest) {
            lowest = place.vy;
        }
    }
    *highestY = highest;
    *lowestY = lowest;
}

/*
 * @routine m_wep4 801B0178 RunAireTamThrownTarget
 * WHAT IT DOES: Throws one target into the air, lets it fall on its back and puts it back.
 * HOW: On the first frame it keeps the place, the turn and the flags of the actor, takes away its cursor and shadow and picks random speeds. Then the
 *      actor flies up, slows down and falls while it tumbles about its middle. When it is back at its first height it lies upside down with a random
 *      turn and shows its hit. After 30 frames place, turn and flags are set back. It halts while the battle is paused.
 * Entry: nothing; the running task holds the target. Exit: the actor's record is changed.
 */
void RunAireTamThrownTarget(void)
{
    SVECTOR middle;
    SVECTOR turned;
    SVECTOR newPlace;
    MATRIX matrix;
    MovingEffectTask *flight;
    s32 target;

    if (!battle_paused) {
        flight = &effect_tasks[current_effect_task];
        target = flight->target;
        if (flight->frame == 0) {
            aire_tam_kept_places[target] = actor_bodies[target].parts[0].place;
            aire_tam_kept_turns[target] = actor_bodies[target].parts[0].turn;
            aire_tam_kept_flags[target] = actor_bodies[target].displayFlags;
            actor_bodies[target].displayFlags |= HIDE_CURSOR | HIDE_SHADOW;
            GetAireTamActorHeights(target, &flight->step.vx, &middle.vx);
            GetActorBonePosition(target, battleModels[target].centerPart, &flight->place);
            flight->valueC = rand() % 180 + 168;
            flight->stepC = rand() % 208 + 150;
            flight->valueD = -(rand() % 200 + 550);
            flight->stepD = rand() % 14 + 34;
            flight->step.pad = aire_tam_kept_places[target].vy;
            flight->frame++;
        } else {
            flight->step.pad += flight->valueD;
            flight->valueD += flight->stepD;
            flight->stepD += flight->stepD >> 4;
            actor_bodies[target].parts[0].turn.vx += flight->valueC;
            actor_bodies[target].parts[0].turn.vz += flight->stepC;
            RotMatrixYXZ(&actor_bodies[target].parts->turn, &matrix);
            middle.vx = flight->place.vx - aire_tam_kept_places[target].vx;
            middle.vy = flight->place.vy - aire_tam_kept_places[target].vy;
            middle.vz = flight->place.vz - aire_tam_kept_places[target].vz;
            ApplyMatrixSV(&matrix, &middle, &turned);
            newPlace.vx = aire_tam_kept_places[target].vx + middle.vx - turned.vx;
            newPlace.vy = flight->step.pad + (aire_tam_kept_places[target].vy + middle.vy - turned.vy) - flight->place.vy;
            newPlace.vz = aire_tam_kept_places[target].vz + middle.vz - turned.vz;
            if (flight->step.pad < aire_tam_kept_places[target].vy) {
                if (flight->valueC != 0) {
                    actor_bodies[target].parts[0].place = newPlace;
                }
            } else if (flight->valueC != 0 && flight->stepC != 0) {
                actor_bodies[target].parts[0].place = aire_tam_kept_places[target];
                actor_bodies[target].parts[0].place.vy = flight->place.vy;
                actor_bodies[target].parts[0].turn.vx = ON_ITS_BACK;
                actor_bodies[target].parts[0].turn.vy = (flight->valueC + flight->stepC) << 2;
                actor_bodies[target].parts[0].turn.vz = 0;
                flight->valueC = flight->stepC = 0;
                ShowTargetHit(target);
            }
            if (flight->frame >= LAST_FRAME) {
                actor_bodies[target].parts[0].place = aire_tam_kept_places[target];
                actor_bodies[target].parts[0].turn = aire_tam_kept_turns[target];
                if (!(aire_tam_kept_flags[target] & HIDE_CURSOR)) {
                    actor_bodies[target].displayFlags &= 0xFF - HIDE_CURSOR;
                }
                if (!(aire_tam_kept_flags[target] & HIDE_SHADOW)) {
                    actor_bodies[target].displayFlags &= 0xFF - HIDE_SHADOW;
                }
                flight->state = -1;
            }
            flight->frame++;
        }
    }
}
