/* Moving the actors on the slope in the snowboard game of the Gold Saucer, listing them to be drawn, and hits against
 * them. */
#include "ff7.h"
#include "gte.h"
#include "slope_actors.h"
#include "../snobo/snobo_gte.h"
#include "../snobo/snobo_gte_by_one.h"

/* Three more macros with a statement for each instruction. */
#define gte_LoadLongV0ByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STEP("lhu $14,4($12)"); \
    GTE_STEP("lhu $13,0($12)"); \
    GTE_STEP("sll $14,$14,16"); \
    GTE_STEP("or $13,$13,$14"); \
    GTE_STEP("mtc2 $13,$0"); \
    GTE_STEP("lwc2 $1,8($12)"); \
}
#define gte_StoreLongByOne(r) { \
    __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15"); \
    GTE_STORE("swc2 $9,0($12)"); \
    GTE_STORE("swc2 $10,4($12)"); \
    GTE_STORE("swc2 $11,8($12)"); \
}
#undef gte_rt
#undef gte_rtir
#define gte_rt() { GTE_STEP("nop"); GTE_STEP("nop"); GTE_STEP("cop2 0x0480012"); }
#define gte_rtir() { GTE_STEP("nop"); GTE_STEP("nop"); GTE_STEP("cop2 0x049E012"); }

/*
 * @routine snobo2 800B3B14 ClearSlopePieces
 * WHAT IT DOES: Forgets which pieces of the course were drawn, for a new race.
 * HOW: Clears a byte for each piece, a word at a time.
 * Entry: nothing. Exit: saucer_pieces_reached and saucer_hit_piece are cleared.
 */
s32 ClearSlopePieces(void)
{
    s32 count;
    s32 *reached;

    count = 160;
    reached = (s32 *)saucer_pieces_reached;
    while (--count != -1) {
        *reached++ = 0;
    }
    saucer_hit_piece = 0;
}

/*
 * @routine snobo2 800B3BB4 ClearSlopeActors
 * WHAT IT DOES: Takes all actors off the slope, for a new race.
 * HOW: Marks each of them as free; the rest of their records stays. The search for a free one begins at the first
 *      again.
 * Entry: nothing. Exit: the 32 actors are free.
 */
s32 ClearSlopeActors(void)
{
    StoryActor *actor;
    s32 count;

    count = 32;
    for (actor = saucer_actors; --count != -1; actor++) {
        actor->isUsed = 0;
    }
    saucer_actor_slot = 0;
    cleared_with_saucer_actors = 0;
}

/*
 * @routine snobo2 800B3BEC MoveSlopeActors
 * WHAT IT DOES: Moves the actors on the slope, lists them to be drawn, and finds out whether the rider hits one.
 * HOW: An actor behind the rider's piece is taken out, unless it is to stay. Its routine runs while the race goes on. The
 *      matrix of its turns is kept until its routine asks for a new one. With an odd number of fade frames it is neither
 *      drawn nor hit. Only what stands on the rider's own piece can be hit, or what stays, by a circle and a height. A
 *      rider in step 10, 12 or 14 has eight frames before he is hit again. He is put back to where he was. How fast he
 *      was and whether he came from above choose the step he gets. 128 stands for step 8 or, when he was slow or in steps
 *      11 to 15, step 12. 129 is step 12 with a quarter of his movement. Step 8 becomes 9 on the other half of the slope
 *      and takes half of his movement. Without a step he just stops.
 * Entry: the values of the slope's drawing. Exit: saucer_slope_things is longer, and the rider may have a new step.
 */
s32 MoveSlopeActors(SlopeWork *slope)
{
    ActorWork *work;
    StoryActor *actor;
    VECTOR *rider;
    s32 i;

    work = (ActorWork *)slope;
    work->piece = saucer_piece_in_course;
    work->isMoving = saucer_is_race_moving;
    rider = &work->rider;
    rider->vx = saucer_rider.place.vx >> 12;
    rider->vy = saucer_rider.place.vy >> 12;
    rider->vz = saucer_rider.place.vz >> 12;
    for (i = 0, actor = saucer_actors; i < 32; i++, actor++) {
        SlopeThing *thing;
        s32 value;              /* a shift, then a height, then a distance */
        s32 number;             /* a count, then a height, a distance and the new step */
        s32 radius;
        s32 way;

        if (actor->isUsed == 0) {
            continue;
        }
        if (!(actor->isUsed & 2) && actor->piece < work->piece) {
            actor->isUsed = 0;
            saucer_actor_slot = i;
            continue;
        }
        if (work->isMoving != 0 && actor->look.move != NULL) {
            ((void (*)(StoryActor *actor, ActorWork *work))actor->look.move)(actor, work);
            if (actor->isUsed == 0) {
                continue;
            }
        }
        if (actor->fadeFrames & 1) {
            continue;
        }
        if (actor->look.turn.pad == 0) {
            RotMatrix(&actor->look.turn, &work->screen);
            value = actor->look.scaleShift;
            if (value != 0) {
                s16 *entry = &work->screen.m[0][0];

                number = 9;
                while (--number != -1) {
                    *entry <<= value;
                    entry++;
                }
            }
            actor->turnMatrix = work->screen;
            actor->look.turn.pad = 1;
        } else {
            work->screen = actor->turnMatrix;
        }
        work->screen.t[0] = (actor->look.place.x >> 12) - work->origin.x;
        work->screen.t[1] = (actor->look.place.y >> 12) - work->origin.y;
        work->screen.t[2] = (actor->look.place.z >> 12) - work->origin.z;
        gte_SetRotByOne(&work->view);
        TURN_MATRIX_BY_ONE(&work->screen, &work->screen);
        gte_SetTransByOne(&work->view);
        gte_LoadLongV0ByOne(work->screen.t);
        gte_rt();
        gte_StoreLongByOne(work->screen.t);
        if (actor->look.model != 0) {
            thing = &saucer_slope_things[saucer_slope_thing_count++];
            thing->screen = work->screen;
            thing->kind = 0;
            thing->model = actor->look.model;
            thing->drawMode = actor->look.drawMode;
            thing->drawValue = actor->look.drawValue;
            if (actor->look.secondModel != 0) {
                SlopeThing *second = &saucer_slope_things[saucer_slope_thing_count++];

                second->kind = 2;
                second->model = actor->look.secondModel;
                second->drawMode = actor->look.drawMode;
                second->drawValue = actor->look.drawValue;
            }
        }
        if (actor->look.radius == 0) {
            continue;
        }
        if (!(actor->isUsed & 2) && actor->piece != work->piece) {
            continue;
        }
        switch ((u8)saucer_rider.step) {
        case 10:
        case 12:
        case 14:
            if (saucer_rider.stepAge < 8) {
                continue;
            }
        }
        value = actor->look.place.y >> 12;
        number = value - actor->look.height;
        if (rider->vy < number) {
            continue;
        }
        number = value + 256;
        if (rider->vy > number) {
            continue;
        }
        number = value - actor->look.lowHeight;
        way = rider->vy < number;
        radius = actor->look.radius;
        number = abs(rider->vx - (actor->look.place.x >> 12));
        if (number > radius) {
            continue;
        }
        value = abs(rider->vz - (actor->look.place.z >> 12));
        if (value > radius) {
            continue;
        }
        number = SquareRoot0(number * number + value * value);
        if (number > radius) {
            continue;
        }
        actor->hitFlags |= 1;
        if (actor->look.hitSteps[0] == 255) {
            continue;
        }
        RestoreRiderPlace();
        if (saucer_rider.speed > 256) {
            way += 2;
            actor->hitFlags |= 2;
            actor->hitVelocityX = saucer_rider.velocity.x;
            actor->hitVelocityZ = saucer_rider.velocity.z;
        }
        if (actor->look.hitSteps[way] != 0) {
            number = actor->look.hitSteps[way];
            if (number == 128) {
                if ((u8)saucer_rider.step >= 11 && (u8)saucer_rider.step <= 15) {
                    number = 12;
                } else {
                    number = saucer_rider.speed > 640 ? 8 : 12;
                }
            } else if (number == 129) {
                number = 12;
                saucer_rider.velocity.x >>= 2;
                saucer_rider.velocity.z >>= 2;
            }
            if (number == 8) {
                if ((s16)(saucer_face_number % 12) >= 6) {
                    number++;
                }
                saucer_rider.velocity.x -= saucer_rider.velocity.x >> 1;
                saucer_rider.velocity.z -= saucer_rider.velocity.z >> 1;
            }
            saucer_rider.step = number;
        } else {
            saucer_rider.velocity.x = saucer_rider.velocity.z = 0;
        }
    }
}
