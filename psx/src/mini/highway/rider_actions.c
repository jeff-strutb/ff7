/* The riders of the motorcycle chase: how they stand on the road, how they are drawn, how they push and hit each other
 * and how the enemies steer. */
#include "ff7.h"
/* highway.h says that the drawer takes a short order, but the callers here do not cut it. */
#define DrawChaseObject DrawObjectAtOrder
/* And the four numbers from burst_first_models on are one array. */
#define burst_first_models FirstModelOfRider
#include "highway.h"
#undef DrawChaseObject
#undef burst_first_models
#include "chase_more.h"

extern void DrawChaseObject();
extern s32 burst_first_models[];

#define NO_ANGLE 0xFFFF

#define SQUARE_DISTANCE(a, b) \
    (((a).vx - (b).vx) * ((a).vx - (b).vx) + ((a).vy - (b).vy) * ((a).vy - (b).vy) + ((a).vz - (b).vz) * ((a).vz - (b).vz))

/* A frame's move from the speeds, which lose a fifth each time. */
#define PUSH_RIDER(state, power) \
    (state)->sideSpeed += rcos((state)->pushB) * (power) >> 12; \
    (state)->aheadSpeed += rsin((state)->pushB) * (power) >> 11; \
    (state)->sideSpeed = (state)->sideSpeed * 8 / 10; \
    (state)->aheadSpeed = (state)->aheadSpeed * 8 / 10; \
    (state)->side += (state)->sideSpeed; \
    (state)->ahead += (state)->aheadSpeed

/*
 * @routine highway 800A8ADC MoveHighwayEnemy
 * WHAT IT DOES: moves an enemy.
 * HOW: steers it and then keeps it behind its furthest place ahead.
 * Entry: number = the rider, 2 to 4. Exit: its state.
 */
void MoveHighwayEnemy(s32 number)
{
    s32 unused[18];
    RiderState *state;

    state = &riders[number].state;
    if (state->mode != RIDER_ABSENT) {
        SteerHighwayEnemy(number);
        if (state->ahead > state->aheadMost) {
            state->ahead = state->aheadMost;
        }
    }
}

/*
 * @routine highway 800A8B48 PoseHighwayActors
 * WHAT IT DOES: puts all riders that are there in their places and chooses their animations.
 * HOW: one after another.
 * Entry: nothing. Exit: the riders' objects and animations.
 */
void PoseHighwayActors(void)
{
    if (riders[0].state.mode != RIDER_ABSENT) {
        PoseHighwayActor(0);
    }
    if (riders[1].state.mode != RIDER_ABSENT) {
        PoseHighwayActor(1);
    }
    if (riders[2].state.mode != RIDER_ABSENT) {
        PoseHighwayActor(2);
    }
    if (riders[3].state.mode != RIDER_ABSENT) {
        PoseHighwayActor(3);
    }
    if (riders[4].state.mode != RIDER_ABSENT) {
        PoseHighwayActor(4);
    }
    if (riders[5].state.mode != RIDER_ABSENT) {
        PoseHighwayActor(5);
    }
}

/*
 * @routine highway 800A8C0C PoseHighwayActor
 * WHAT IT DOES: puts a rider in its place on the road, turns it and chooses its animations. The player's sword hits
 *      here, and an enemy that has fallen is taken away here.
 * HOW: the place and the turn of the road there come from the ring of road pieces. The player leans with the pad. In
 *      the middle of a swing every enemy that is near enough and on the right side is hit for 50. The truck and the
 *      enemies turn towards the road a little ahead, and the difference chooses the frame of the animation that shows
 *      it. A blow, a fall or the end of the player's fall each choose an animation of their own. A falling enemy
 *      leaves an effect in every frame.
 * Entry: number = the rider. Exit: its first object, its animations, sounds, blows.
 */
void PoseHighwayActor(s32 number)
{
    VECTOR pos;
    VECTOR laterPos;
    SVECTOR turn;
    SVECTOR laterTurn;
    u8 hit[20];
    RiderState *state;
    Object *object;
    MATRIX *matrix;
    Effect *effect;
    s32 i;
    s32 angle;
    u8 near;
    s32 frame;
    u8 strikes;
    u8 anyHit;
    s16 lean;

    state = &riders[number].state;
    object = riders[number].parts[0];
    matrix = &object->matrix;
    switch (state->kind) {
    case KIND_PLAYER:
        state->motionOn = 0;
        FindRoadPlaceAndTurn((state->ahead >> 8) + riders_place, state->side >> 8, &pos, &turn);
        if (chase_pad_held & PAD_RIGHT && state->turn < 0x200) {
            state->turn += state->power;
        }
        if (chase_pad_held & PAD_LEFT && state->turn > -0x200) {
            state->turn -= state->power;
        }
        if (!chase_pad_direction) {
            if (state->turn > state->aim) {
                state->turn -= state->aim;
            }
            if (state->turn < -state->aim) {
                state->turn += state->aim;
            }
            if (state->turn > -state->aim && state->turn < state->aim) {
                state->turn = 0;
            }
        }
        if (state->swing) {
            state->motionOn = 1;
            if (state->swing > 0) {
                state->swing--;
                state->motionNumber = 2;
                state->motionFrame = 29 - state->swing;
            }
            if (state->swing < 0) {
                state->swing++;
                state->motionNumber = 3;
                state->motionFrame = state->swing + 29;
            }
            strikes = 0;
            if (state->swing < -10 && state->swing > -23) {
                strikes = 1;
            }
            if (state->swing > 10 && state->swing < 20) {
                strikes = 1;
            }
            if (strikes) {
                anyHit = 0;
                hit[2] = 0;
                hit[3] = 0;
                hit[4] = 0;
                SetHighwaySoundVolume(motorcycle_volume, 2);
                PlayHighwaySound(5, 2, 14);
                SetHighwaySoundPitch(0, 2);
                for (i = 2; i < RIDERS; i++) {
                    if (riders[i].state.mode == RIDER_RIDES || riders[i].state.mode == RIDER_HURT) {
                        if (DistanceToHighwayActor(&riders[0], &riders[i]) < 160) {
                            angle = AngleToHighwayActor(&riders[0], &riders[i]);
                            if (angle < 0) {
                                angle += 0x1000;
                            }
                            near = 0;
                            if (state->swing < 0) {
                                if (angle > 0 && angle < 900) {
                                    near = 1;
                                }
                                if (angle > 0xE70 && angle < 0x1000) {
                                    near = 1;
                                }
                            }
                            if (state->swing > 0 && (angle > 0x47C && angle < 0x990)) {
                                near = 1;
                            }
                            if (near == 1) {
                                hit[i] = 1;
                                anyHit = 1;
                            }
                        }
                    }
                }
                if (anyHit == 1) {
                    SetHighwaySoundVolume(motorcycle_volume, 2);
                    PlayHighwaySound(18, 2, -30);
                    SetHighwaySoundPitch(0, 2);
                    for (i = 2; i <= 4; i++) {
                        if (hit[i] == 1) {
                            HitHighwayActor(i, 50);
                        }
                    }
                }
            }
        }
        if (!state->fallFrames) {
            lean = state->turn;
            if (rand() % 10 == 0) {
                state->push = 1;
            }
            if (rand() % 30 == 0) {
                if (!state->BURST_FRAMES) {
                    PlayHighwaySound(301, 2, 0);
                }
                state->BURST_FRAMES = 3;
            }
        } else {
            lean = 0;
            if (state->fallFrames > 1) {
                state->fallFrames--;
            }
            state->motionOn = 1;
            state->otherOn = 1;
            state->motionNumber = 6;
            state->motionFrame = 73 - state->fallFrames;
            state->otherNumber = 1;
            state->otherFrame = 73 - state->fallFrames;
        }
        turn.vz += lean;
        if (lean > -50 && lean < 50) {
            lean = 0;
        }
        frame = (lean >> 4) + (state->tilt >> 10) + 18;
        if (frame < 1) {
            frame = 1;
        } else if (frame > 36) {
            frame = 36;
        }
        if (lean && !state->otherOn && !state->swing) {
            state->motionOn = 1;
            state->motionNumber = 1;
            state->motionFrame = frame;
        }
        matrix->t[0] = pos.vx;
        matrix->t[1] = pos.vy;
        matrix->t[2] = pos.vz;
        RotMatrixYXZ(&turn, matrix);
        break;
    case KIND_TRUCK:
        FindRoadPlaceAndTurn((state->ahead >> 8) + riders_place, state->side >> 8, &pos, &turn);
        FindRoadPlaceAndTurn((state->ahead >> 8) + riders_place + 0xFA0, state->side >> 8, &laterPos, &laterTurn);
        if (state->mode == RIDER_HURT) {
            if (--state->hurtFrames == -1) {
                state->mode = RIDER_RIDES;
            }
            state->otherOn = 1;
            state->otherNumber = 3;
            state->otherFrame = 18 - state->hurtFrames;
        }
        if (state->pushB > 1) {
            if (state->pushB > 2) {
                state->pushB--;
            }
            state->otherOn = 1;
            state->motionOn = 1;
            state->otherNumber = 2;
            state->motionNumber = 1;
            state->otherFrame = 49 - state->pushB;
            state->motionFrame = 49 - state->pushB;
        }
        lean = laterTurn.vy - turn.vy;
        if (lean > 0x800) {
            lean -= 0x1000;
        }
        if (lean < -0x800) {
            lean += 0x1000;
        }
        if (lean < -10 || lean > 10) {
            frame = -(lean >> 4) + 10;
            if (frame < 1) {
                frame = 1;
            }
            if (frame > 18) {
                frame = 18;
            }
            state->otherOn = 1;
            state->otherNumber = 1;
            state->otherFrame = frame;
        }
        turn.vz += -lean >> 1;
        matrix->t[0] = pos.vx;
        matrix->t[1] = pos.vy;
        matrix->t[2] = pos.vz;
        RotMatrixYXZ(&turn, matrix);
        break;
    case KIND_BOSS:
        FindRoadPlaceAndTurn((state->ahead >> 8) + riders_place, state->side >> 8, &pos, &turn);
        matrix->t[0] = pos.vx;
        matrix->t[1] = pos.vy;
        matrix->t[2] = pos.vz;
        RotMatrixYXZ(&turn, matrix);
        break;
    case KIND_ENEMY:
        FindRoadPlaceAndTurn((state->ahead >> 8) + riders_place + 0xFA0, state->side >> 8, &laterPos, &laterTurn);
        FindRoadPlaceAndTurn((state->ahead >> 8) + riders_place, state->side >> 8, &pos, &turn);
        lean = (laterTurn.vy - turn.vy) >> 1;
        if (lean > 0x800) {
            lean -= 0x1000;
        }
        if (lean < -0x800) {
            lean += 0x1000;
        }
        turn.vz += lean << 1;
        frame = (lean >> 4) + 9;
        if (frame < 1) {
            frame = 1;
        }
        if (frame > 17) {
            frame = 17;
        }
        if (lean && !state->motionOn) {
            state->motionOn = 1;
            state->motionNumber = 1;
            state->motionFrame = frame;
        }
        if (state->mode == RIDER_HURT) {
            if (--state->swing == -1) {
                state->mode = RIDER_RIDES;
            }
            state->motionOn = 1;
            state->motionNumber = 2;
            state->motionFrame = 28 - state->swing;
            state->otherOn = 1;
            state->otherNumber = 1;
            state->otherFrame = 28 - state->swing;
        }
        if (state->mode == RIDER_FALLS) {
            if (--state->fallFrames == -1) {
                TakeRiderAway(number);
            }
            state->motionOn = 1;
            state->motionNumber = state->FALL_SORT + 3;
            state->motionFrame = 59 - state->fallFrames;
            state->otherOn = 1;
            state->otherNumber = state->FALL_SORT + 2;
            state->otherFrame = 59 - state->fallFrames;
            state->turn += 0x200;
            state->ahead -= state->turn;
            effect = StartHighwayEffect(pos.vx, pos.vy, pos.vz, 2, 170);
            effect->turn.vx = turn.vx;
            effect->turn.vy = turn.vy;
            effect->turn.vz = turn.vz;
        }
        matrix->t[0] = pos.vx;
        matrix->t[1] = pos.vy;
        matrix->t[2] = pos.vz;
        RotMatrixYXZ(&turn, matrix);
        break;
    }
}

/*
 * @routine highway 800A9658 DrawHighwayActors
 * WHAT IT DOES: draws all riders that are there.
 * HOW: one after another.
 * Entry: chase_frame = the frame. Exit: its drawing order.
 */
void DrawHighwayActors(void)
{
    if (riders[0].state.mode != RIDER_ABSENT) {
        DrawHighwayActor(0);
    }
    if (riders[1].state.mode != RIDER_ABSENT) {
        DrawHighwayActor(1);
    }
    if (riders[2].state.mode != RIDER_ABSENT) {
        DrawHighwayActor(2);
    }
    if (riders[3].state.mode != RIDER_ABSENT) {
        DrawHighwayActor(3);
    }
    if (riders[4].state.mode != RIDER_ABSENT) {
        DrawHighwayActor(4);
    }
    if (riders[5].state.mode != RIDER_ABSENT) {
        DrawHighwayActor(5);
    }
}

/*
 * @routine highway 800A971C DrawHighwayActor
 * WHAT IT DOES: draws a rider's wheels and other parts, and steps the two animated models, the man and his vehicle.
 * HOW: a model whose animation was chosen in this frame takes that one and its frame; else it goes on with animation 0
 *      from the start again after its last frame. The matrix that puts it into the picture goes into its entry, and it
 *      is marked to be drawn if it is in the picture. The second one is tested by the place of the first.
 * Entry: number = the rider. Exit: chase_rider_poses and the marks in motions.
 */
void DrawHighwayActor(s32 number)
{
    s32 unused[8];
    RiderState *state;
    Pose *pose;
    Pose *otherPose;
    s32 motion;
    s32 otherMotion;
    s32 i;

    state = &riders[number].state;
    otherMotion = state->otherMotion;
    motion = state->motion;
    otherPose = &chase_rider_poses[otherMotion];
    pose = &chase_rider_poses[motion];
    for (i = 1; i < state->count; i++) {
        DrawChaseObject(chase_frame, riders[number].parts[i], state->level[i - 1] + rider_order_shift, 0);
    }
    if (motion != NO_MOTION) {
        if (!state->otherOn) {
            pose->frame++;
            pose->animation = 0;
            pose->frame %= pose->lengths[0];
        } else {
            pose->animation = state->otherNumber;
            pose->frame = state->otherFrame;
            state->otherOn = 0;
        }
        PlaceChaseObjectInView(chase_frame, riders[number].parts[0], &chase_rider_poses[motion].matrix);
        if (IsNearChaseView((VECTOR *)chase_rider_poses[motion].matrix.t, chase_models[129]->size)) {
            motions[motion].inUse = 1;
        } else {
            motions[motion].inUse = 0;
        }
    }
    if (otherMotion != NO_MOTION) {
        if (!state->motionOn) {
            otherPose->frame++;
            otherPose->animation = 0;
            otherPose->frame %= otherPose->lengths[0];
        } else {
            otherPose->animation = state->motionNumber;
            otherPose->frame = state->motionFrame;
            state->motionOn = 0;
        }
        PlaceChaseObjectInView(chase_frame, riders[number].parts[0], &chase_rider_poses[otherMotion].matrix);
        if (IsNearChaseView((VECTOR *)chase_rider_poses[motion].matrix.t, chase_models[129]->size)) {
            motions[otherMotion].inUse = 1;
        } else {
            motions[otherMotion].inUse = 0;
        }
    }
}

/*
 * @routine highway 800A9A9C DrawHighwayBursts
 * WHAT IT DOES: draws the flames and dust of all riders that are there.
 * HOW: one after another.
 * Entry: chase_frame = the frame. Exit: its drawing order.
 */
void DrawHighwayBursts(void)
{
    if (riders[0].state.mode != RIDER_ABSENT) {
        DrawHighwayActorBursts(0);
    }
    if (riders[1].state.mode != RIDER_ABSENT) {
        DrawHighwayActorBursts(1);
    }
    if (riders[2].state.mode != RIDER_ABSENT) {
        DrawHighwayActorBursts(2);
    }
    if (riders[3].state.mode != RIDER_ABSENT) {
        DrawHighwayActorBursts(3);
    }
    if (riders[4].state.mode != RIDER_ABSENT) {
        DrawHighwayActorBursts(4);
    }
    if (riders[5].state.mode != RIDER_ABSENT) {
        DrawHighwayActorBursts(5);
    }
}

/*
 * @routine highway 800A9B60 DrawHighwayActorBursts
 * WHAT IT DOES: draws a rider's bursts: models that stand only for a few frames.
 * HOW: a burst has a counter of its frames, which also chooses the model. The player's second one is on for a single
 *      frame and takes three models in turn.
 * Entry: number = the rider. Exit: the counters, the drawing order.
 */
void DrawHighwayActorBursts(s32 number)
{
    RiderState *state;

    state = &riders[number].state;
    switch (state->kind) {
    case KIND_PLAYER:
        if (state->BURST_FRAMES) {
            state->BURST_FRAMES--;
            riders[number].parts[3]->model = chase_models[burst_first_models[0] - state->BURST_FRAMES];
            DrawChaseObject(chase_frame, riders[number].parts[3], state->level[2] + rider_order_shift, 0);
        }
        if (state->push) {
            state->push = 0;
            state->pushA++;
            state->pushA %= 3;
            riders[number].parts[2]->model = chase_models[burst_first_models[1] + state->pushA];
            DrawChaseObject(chase_frame, riders[number].parts[2], state->level[1] + rider_order_shift, 0);
        }
        break;
    case KIND_ENEMY:
        if (state->BURST_FRAMES) {
            state->BURST_FRAMES--;
            riders[number].parts[2]->model = chase_models[burst_first_models[2] - state->BURST_FRAMES];
            DrawChaseObject(chase_frame, riders[number].parts[2], state->level[1] + rider_order_shift, 0);
        }
        break;
    case KIND_BOSS:
        if (state->tilt) {
            state->tilt--;
            riders[number].parts[1]->model = chase_models[burst_first_models[3] - state->tilt];
            DrawChaseObject(chase_frame, riders[number].parts[1], state->level[1] + rider_order_shift, 0);
        }
        break;
    }
}

/*
 * @routine highway 800A9DE8 AngleToHighwayActor
 * WHAT IT DOES: the direction from one rider to another.
 * HOW: by their places on the road, not in the world. The compiler also puts it into the routines below that use it.
 * Entry: the two riders. Exit: the angle, 0x1000 a full turn.
 */
__inline__ s32 AngleToHighwayActor(Rider *from, Rider *to)
{
    s32 toSide;
    s32 toAhead;
    s32 fromAhead;
    s32 fromSide;

    toSide = to->state.side;
    toAhead = to->state.ahead;
    fromAhead = from->state.ahead;
    fromSide = from->state.side;
    return ratan2(toAhead - fromAhead, toSide - fromSide);
}

/*
 * @routine highway 800A9E1C DistanceToHighwayActor
 * WHAT IT DOES: how far two riders are apart.
 * HOW: by the places of their first objects in the world. The compiler also puts it into the routine that steers the
 *      enemies.
 * Entry: the two riders. Exit: the distance.
 */
__inline__ s32 DistanceToHighwayActor(Rider *from, Rider *to)
{
    Object *there;
    Object *here;
    s32 x;
    s32 y;
    s32 z;

    there = to->parts[0];
    here = from->parts[0];
    x = there->matrix.t[0] - here->matrix.t[0];
    y = there->matrix.t[1] - here->matrix.t[1];
    z = there->matrix.t[2] - here->matrix.t[2];
    return SquareRoot0(x * x + y * y + z * z);
}

/*
 * @routine highway 800A9E88 PlaceHighwayCircles
 * WHAT IT DOES: gives the two points round which a rider takes up room, one behind and one in front.
 * HOW: the two distances are turned with the rider's object and added to its place. The size is made of two variables
 *      that are never set; nothing uses it.
 * Entry: number = the rider. Exit: rear, front, size.
 */
void PlaceHighwayCircles(s16 number, SVECTOR *rear, SVECTOR *front, s16 *size)
{
    SVECTOR rearPlace;
    SVECTOR frontPlace;
    s32 back;
    s32 ahead;
    s32 unset;
    s32 alsoUnset;

    back = riders[number].state.back;
    ahead = riders[number].state.front;
    rearPlace.vx = 0;
    rearPlace.vy = 0;
    rearPlace.vz = back;
    frontPlace.vx = 0;
    frontPlace.vy = 0;
    frontPlace.vz = ahead;
    *size = abs(unset - alsoUnset) >> 2;
    ApplyMatrixSV(&riders[number].parts[0]->matrix, &rearPlace, rear);
    ApplyMatrixSV(&riders[number].parts[0]->matrix, &frontPlace, front);
    rear->vx += riders[number].parts[0]->matrix.t[0];
    rear->vy += riders[number].parts[0]->matrix.t[1];
    rear->vz += riders[number].parts[0]->matrix.t[2];
    front->vx += riders[number].parts[0]->matrix.t[0];
    front->vy += riders[number].parts[0]->matrix.t[1];
    front->vz += riders[number].parts[0]->matrix.t[2];
}

/*
 * @routine highway 800AA03C CollideHighwayActors
 * WHAT IT DOES: finds the riders that touch each other and lets them bump.
 * HOW: each rider is two circles, one behind the other. For each pair of riders the four pairs of circles are tried in
 *      turn, and the first two that meet give the direction, less the turn of the road there.
 * Entry: nothing. Exit: the riders that bump.
 */
void CollideHighwayActors(void)
{
    VECTOR pos;
    SVECTOR turn;
    SVECTOR rear;
    SVECTOR front;
    SVECTOR otherRear;
    SVECTOR otherFront;
    s16 size;
    s16 otherSize;
    s16 most;
    s16 i;
    s16 j;
    RiderState *state;
    RiderState *other;
    s32 reach;
    s32 angle;

    most = RIDERS;
    for (i = 0; i < most; i++) {
        state = &riders[i].state;
        if (state->mode != RIDER_ABSENT) {
            PlaceHighwayCircles(i, &rear, &front, &size);
            for (j = i + 1; j < most; j++) {
                other = &riders[j].state;
                if (other->mode != RIDER_ABSENT) {
                    PlaceHighwayCircles(j, &otherRear, &otherFront, &otherSize);
                    FindRoadPlaceAndTurn(riders_place + other->ahead, other->side, &pos, &turn);
                    angle = NO_ANGLE;
                    reach = state->leftWidth + other->leftWidth + state->lean + other->lean;
                    if (SquareRoot0(SQUARE_DISTANCE(otherRear, rear)) < reach) {
                        angle = ratan2(otherRear.vz - rear.vz, otherRear.vx - rear.vx) - 0x800 + turn.vy;
                    }
                    if (angle == NO_ANGLE) {
                        reach = state->rightWidth + other->leftWidth + state->lean + other->lean;
                        if (SquareRoot0(SQUARE_DISTANCE(otherRear, front)) < reach) {
                            angle = ratan2(otherRear.vz - front.vz, otherRear.vx - front.vx) - 0x800 + turn.vy;
                        }
                    }
                    if (angle == NO_ANGLE) {
                        reach = state->leftWidth + other->rightWidth + state->lean + other->lean;
                        if (SquareRoot0(SQUARE_DISTANCE(otherFront, rear)) < reach) {
                            angle = ratan2(otherFront.vz - rear.vz, otherFront.vx - rear.vx) - 0x800 + turn.vy;
                        }
                    }
                    if (angle == NO_ANGLE) {
                        reach = state->rightWidth + other->rightWidth + state->lean + other->lean;
                        if (SquareRoot0(SQUARE_DISTANCE(otherFront, front)) < reach) {
                            angle = ratan2(otherFront.vz - front.vz, otherFront.vx - front.vx) - 0x800 + turn.vy;
                        }
                    }
                    if (angle != NO_ANGLE) {
                        BumpHighwayActors(i, j, angle);
                    }
                }
            }
        }
    }
}

/*
 * @routine highway 800AA438 BumpHighwayActors
 * WHAT IT DOES: lets two riders bump: both are pushed apart, and what the blow does to them.
 * HOW: a noise unless it is the player and the truck. The push is 5000 in the direction between them; the player gets
 *      half of it, and one who bumps into the boss gets it twice while the boss stays. An enemy that falls hits the
 *      other for 15. Whoever bumps into the truck, except the player, hurts the party on it. The player loses 64 by an
 *      enemy and hits it for 1. The boss hits for 20.
 * Entry: first and second = the riders, first the smaller number; angle = the direction. Exit: their states.
 */
void BumpHighwayActors(s16 first, s16 second, s32 angle)
{
    s32 isLoud;
    s32 aheadPush;
    s32 sidePush;

    isLoud = 0;
    if (first == 0 && second != 1) {
        isLoud = 1;
    }
    if (first == 1 && second != 1) {
        isLoud = 1;
    }
    if (isLoud == 1) {
        PlayHighwaySound(145, 2, 5);
        SetHighwaySoundVolume(111, 2);
        SetHighwaySoundPitch(0, 2);
    }
    angle %= 0x1000;
    if (angle < 0) {
        angle += 0x1000;
    }
    aheadPush = rsin(angle) * 5000 >> 11;
    sidePush = rcos(angle) * 5000 >> 12;
    if (first) {
        riders[first].state.sideSpeed = sidePush;
        riders[first].state.aheadSpeed = aheadPush;
    } else {
        riders[first].state.sideSpeed = sidePush >> 1;
        riders[first].state.aheadSpeed = aheadPush >> 1;
    }
    riders[second].state.sideSpeed = -sidePush;
    riders[second].state.aheadSpeed = -aheadPush;
    if (first > 1 && second == 5) {
        riders[first].state.sideSpeed = sidePush * 2;
        riders[first].state.aheadSpeed = aheadPush * 2;
        riders[second].state.sideSpeed = 0;
        riders[second].state.aheadSpeed = 0;
    }
    if (riders[second].state.mode == RIDER_FALLS && riders[first].state.mode != RIDER_FALLS && first > 1 &&
        second > 1) {
        HitHighwayActor(first, 15);
    }
    if (riders[first].state.mode == RIDER_FALLS && riders[second].state.mode != RIDER_FALLS && first > 1 &&
        second > 1) {
        HitHighwayActor(second, 15);
    }
    if (first == 1 && second) {
        HitHighwayTruck(second, angle);
    }
    if (!first) {
        if (second != 1) {
            HurtHighwayParty(0, 64);
        }
        if (riders[second].state.mode != RIDER_FALLS && second != 1) {
            HitHighwayActor(second, 1);
        }
    }
    if (second == 5) {
        HitHighwayActor(first, 20);
    }
}

/*
 * @routine highway 800AA7FC HitHighwayActor
 * WHAT IT DOES: hits a rider.
 * HOW: the player takes nothing here and the truck is only jolted. An enemy with strength left loses it, turns red and
 *      is hurt for 28 frames. One that has none left falls in one of three ways and gives 500 points; when more than one
 *      enemy was there and the camera is of kind 1, it then follows a path of the fall.
 * Entry: number = the rider, damage = what it loses. Exit: its state, chase_score, enemies_come.
 */
void HitHighwayActor(s32 number, s32 damage)
{
    RiderState *state;
    s32 angle;

    state = &riders[number].state;
    switch (state->kind) {
    case KIND_PLAYER:
        break;
    case KIND_TRUCK:
        angle = AngleToHighwayActor(&riders[number], &riders[1]);
        state->mode = RIDER_HURT;
        state->hurtFrames = 18;
        break;
    case KIND_ENEMY:
        if (state->strength <= 0) {
            chase_score += 500;
            PlayHighwaySound(312, 1, 10);
            state->mode = RIDER_FALLS;
            state->FALL_SORT = rand() % 3;
            state->fallFrames = 59;
            state->turn = 0;
            state->count--;
            if (enemies_come != 1 && chase_camera_kind == 1) {
                StartHighwayCameraPath(rand() % 2 + 3, 4, 40000);
            }
            enemies_come--;
        } else {
            state->strength -= damage;
            state->mode = RIDER_HURT;
            state->swing = 28;
            if (riders[number].state.otherMotion != NO_MOTION) {
                chase_rider_poses[riders[number].state.otherMotion].flash = 255;
            }
        }
        break;
    }
}

/*
 * @routine highway 800AA9E4 HitHighwayTruck
 * WHAT IT DOES: a rider has bumped into the truck: one of the party on it is hurt, and 50 points are lost.
 * HOW: the quarter from which the blow comes chooses whose strength goes down by 400. The truck turns red.
 * Entry: number = the rider, not used; angle = the direction. Exit: the gauges, chase_score.
 */
void HitHighwayTruck(s32 number, s32 angle)
{
    if (chase_score) {
        chase_score -= 50;
    }
    angle += 0x800;
    angle %= 0x1000;
    if (angle >= 0 && angle < 0x400) {
        HurtHighwayParty(2, 400);
    }
    if (angle >= 0x400 && angle < 0x800) {
        HurtHighwayParty(3, 400);
    }
    if (angle >= 0x800 && angle < 0xC00) {
        HurtHighwayParty(1, 400);
    }
    if (angle >= 0xC00 && angle < 0x1000) {
        HurtHighwayParty(4, 400);
    }
    chase_rider_poses[riders[1].state.motion].flash = 255;
}

/*
 * @routine highway 800AAACC SendChaseRiderOnPath
 * WHAT IT DOES: sends a rider along a path of the path file.
 * HOW: the path begins at 0 and ends with its last point.
 * Entry: number = the rider, path = the path's number. Exit: its state.
 */
void SendChaseRiderOnPath(s32 number, u8 path)
{
    RiderState *state;

    state = &riders[number].state;
    FindHighwayPath(path);
    state->onPath = 1;
    state->pathPlace = 0;
    state->path = found_path;
    state->pathEnd = ((found_path_points - 1) << 16) - 1;
}

/*
 * @routine highway 800AAB3C SteerHighwayEnemy
 * WHAT IT DOES: steers an enemy.
 * HOW: one that leaves goes back as fast as it can and is taken away far behind. The others go by their sort. 10 makes
 *      for the truck and backs away from the player while he swings his sword near it. 11 makes for the truck, more
 *      slowly. 12 does too, but at times it circles the player for up to 89 frames. One that is hurt does not steer, and
 *      one that is too far behind goes ahead.
 * Entry: number = the rider, 2 to 4. Exit: its state.
 */
void SteerHighwayEnemy(s32 number)
{
    RiderState *state;
    s32 power;
    s32 toTruck;
    s32 toPlayer;
    s32 truckDistance;
    s32 playerDistance;

    state = &riders[number].state;
    if (state->IS_LEAVING) {
        power = 4000;
        state->pushB = 0xC00;
        PUSH_RIDER(state, power);
        if (state->ahead < -5000) {
            TakeRiderAway(number);
        }
    } else {
        switch (state->sort) {
        case 10:
            power = 1000;
            if (state->mode == RIDER_HURT) {
                power = 0;
            }
            toTruck = AngleToHighwayActor(&riders[number], &riders[1]);
            toPlayer = AngleToHighwayActor(&riders[number], &riders[0]);
            truckDistance = DistanceToHighwayActor(&riders[number], &riders[1]);
            playerDistance = DistanceToHighwayActor(&riders[number], &riders[0]);
            switch (enemies_come) {
            case 1:
                power = 1000;
                state->pushB = toTruck;
            case 2:
                power = 1000;
                state->pushB = toTruck;
            case 3:
                power = 1000;
                state->pushB = toTruck;
            }
            if (playerDistance < 500 && riders[0].state.swing) {
                power = 1300;
                state->pushB = toPlayer + 0x800;
            }
            if (state->aheadLeast > state->ahead) {
                power = 2000;
                state->pushB = 0x400;
            }
            PUSH_RIDER(state, power);
            break;
        case 11:
            power = 800;
            if (state->mode == RIDER_HURT) {
                power = 0;
            }
            state->pushB = AngleToHighwayActor(&riders[number], &riders[1]);
            if (state->aheadLeast > state->ahead) {
                power = 2000;
                state->pushB = 0x400;
            }
            PUSH_RIDER(state, power);
            break;
        case 12:
            power = 800;
            if (state->mode == RIDER_HURT) {
                power = 0;
            }
            toTruck = AngleToHighwayActor(&riders[number], &riders[1]);
            toPlayer = AngleToHighwayActor(&riders[number], &riders[0]);
            if (!state->CIRCLE_FRAMES && rand() % 100 == 0) {
                state->CIRCLE_FRAMES = rand() % 90;
            }
            if (!state->CIRCLE_FRAMES) {
                state->pushB = toTruck;
            } else {
                state->pushB = toPlayer + 0x200;
                state->CIRCLE_FRAMES--;
            }
            if (state->aheadLeast > state->ahead) {
                power = 2000;
                state->pushB = 0x400;
            }
            PUSH_RIDER(state, power);
            break;
        }
        if (state->ahead > state->aheadMost) {
            state->ahead = state->aheadMost;
        }
    }
}
