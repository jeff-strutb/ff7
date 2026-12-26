/* Moving the actors on the slope of the story's snowboard game, listing them to be drawn, and hits against them. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte.h"
#include "story_pieces.h"

extern s32 abs(s32 value);

/* What moving the actors keeps in the fast RAM. It lies over the values of the slope's drawing and takes the place of
 * the rider's piece and the camera's matrix from them. */
typedef struct {
    s16 unk00;
    u8 isMoving;
    u8 unk03;
    s32 unk04[5];
    Place origin;               /* place of the piece the rider is on */
    s16 piece;                  /* number of that piece in the course */
    s16 unk26;
    s32 unk28[7];
    MATRIX screen;              /* the actor's matrix */
    MATRIX unk64;
    MATRIX view;
    s32 unkA4[126];
    VECTOR rider;               /* the rider's place in pixels */
} ActorWork;

/*
 * @routine snobo 800BC58C ClearStoryActors
 * WHAT IT DOES: Takes all actors off the slope, for a new race.
 * HOW: Goes through the 32 entries and clears only the mark that an entry is in use; the rest of it stays. The next
 *      search for a free entry begins at the first one.
 * Entry: nothing. Exit: the 32 actors are free.
 */
s32 ClearStoryActors(void)
{
    StoryActor *actor;
    s32 count;

    count = 32;
    for (actor = story_actors; --count != -1; actor++) {
        actor->isUsed = 0;
    }
    story_actor_slot = 0;
}

/*
 * @routine snobo 800BC5BC MoveStoryActors
 * WHAT IT DOES: Moves the actors on the slope, lists them to be drawn, and finds out whether the rider hits one.
 * HOW: An actor behind the rider's piece is taken out. Its routine runs while the race goes on. The matrix of its
 *      turns is kept until its routine asks for a new one. With an odd number of fade frames it is neither drawn nor
 *      hit. Only what stands on the rider's own piece can be hit, by a circle and a height. A rider in step 10, 12
 *      or 14 has eight frames before he is hit again. He is put back to where he was. How fast he was and whether he
 *      came from above choose the step he gets. 128 stands for step 8 or, when he was slow or in step 11, step 12.
 *      Step 8 becomes 9 on the other half of the slope and takes half of his movement. Without a step he just stops.
 * Entry: the values of the slope's drawing. Exit: slope_things is longer, and the rider may have a new step.
 */
s32 MoveStoryActors(SlopeWork *slope)
{
    ActorWork *work;
    StoryActor *actor;
    VECTOR *rider;
    s32 i;

    work = (ActorWork *)slope;
    work->piece = piece_in_course;
    work->isMoving = is_race_moving;
    rider = &work->rider;
    rider->vx = story_rider.place.vx >> 12;
    rider->vy = story_rider.place.vy >> 12;
    rider->vz = story_rider.place.vz >> 12;
    for (i = 0, actor = story_actors; i < 32; i++, actor++) {
        SlopeThing *thing;
        s32 value;              /* a shift, then a height, then a distance */
        s32 number;             /* a count, then a height, a distance and the new step */
        s32 radius;
        s32 way;

        if (actor->isUsed == 0) {
            continue;
        }
        if (actor->piece < work->piece) {
            actor->isUsed = 0;
            story_actor_slot = i;
            continue;
        }
        if (work->isMoving != 0 && actor->look.move != NULL) {
            actor->look.move(actor);
            if (actor->isUsed == 0) {
                continue;
            }
        }
        if (actor->fadeFrames & 1) {
            continue;
        }
        if (actor->look.turn.pad == 0) {
            RotMatrixYXZ(&actor->look.turn, &work->screen);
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
        gte_SetRot(&work->view);
        TURN_MATRIX(&work->screen, &work->screen);
        gte_SetTrans(&work->view);
        gte_LoadLongV0(work->screen.t);
        gte_rt();
        gte_StoreLong(work->screen.t);
        thing = &slope_things[slope_thing_count++];
        thing->screen = work->screen;
        thing->kind = 0;
        thing->model = actor->look.model;
        thing->drawMode = actor->look.drawMode;
        thing->drawValue = actor->look.drawValue;
        if (actor->look.secondModel != 0) {
            SlopeThing *second = &slope_things[slope_thing_count++];

            second->kind = 2;
            second->model = actor->look.secondModel;
            second->drawMode = actor->look.drawMode;
            second->drawValue = actor->look.drawValue;
        }
        if (actor->look.radius == 0) {
            continue;
        }
        if (actor->piece != work->piece) {
            continue;
        }
        switch ((u8)story_rider.step) {
        case 10:
        case 12:
        case 14:
            if (story_rider.stepAge < 8) {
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
        if (story_rider.speed > 256) {
            way += 2;
            actor->hitFlags |= 2;
            actor->hitVelocityX = story_rider.velocity.x;
            actor->hitVelocityZ = story_rider.velocity.z;
        }
        if (actor->look.hitSteps[way] != 0) {
            number = actor->look.hitSteps[way];
            if (number == 128) {
                if ((u8)story_rider.step == 11) {
                    number = 12;
                } else {
                    number = story_rider.speed > 640 ? 8 : 12;
                }
            }
            if (number == 8) {
                if ((s16)(face_number % 12) >= 6) {
                    number++;
                }
                story_rider.velocity.x -= story_rider.velocity.x >> 1;
                story_rider.velocity.z -= story_rider.velocity.z >> 1;
            }
            story_rider.step = number;
        } else {
            story_rider.velocity.x = story_rider.velocity.z = 0;
        }
    }
}
