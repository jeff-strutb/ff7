/* The riders of the motorcycle chase: how they come and go and how they move. */
#include "ff7.h"
#include "highway.h"

/* the mode is the first word of a rider's state and is written as a plain word */
#define SET_MODE(state, value) (*(s32 *)(state) = (value))

/*
 * @routine highway 800A7050 StartHighwayActors
 * WHAT IT DOES: sets up the six riders for the start of the chase.
 * HOW: clears all of them, then makes the player, the truck and the boss. Enemies come after 120 frames.
 * Entry: nothing. Exit: riders.
 */
void StartHighwayActors(void)
{
    enemy_wait = 120;
    burst_first_models = 142;
    player_smoke_first_model = 149;
    enemy_burst_model = 148;
    enemies_come = 0;
    boss_fire_model = 177;
    ClearHighwayActor(0);
    ClearHighwayActor(1);
    ClearHighwayActor(2);
    ClearHighwayActor(3);
    ClearHighwayActor(4);
    ClearHighwayActor(5);
    MakeHighwayActors();
}

/*
 * @routine highway 800A70E4 RunHighwayActors
 * WHAT IT DOES: does a frame's work on the riders.
 * HOW: new enemies, moves, blows, limits of the road, animation and drawing, one routine after another.
 * Entry: place = the chase's place on the road, frame = the frame that is being made. Exit: the riders.
 */
void RunHighwayActors(s32 place, Frame *frame)
{
    riders_frame = frame;
    riders_place = place;
    SpawnHighwayEnemies();
    MoveHighwayActors();
    PoseHighwayActors();
    LimitHighwayActors();
    DrawHighwayActors();
    DrawHighwayBursts();
    DrawRiderModels();
    CollideHighwayActors();
}

/*
 * @routine highway 800A714C ClearHighwayActor
 * WHAT IT DOES: clears a rider.
 * HOW: place, angles and state to 0; it is absent. The compiler also puts it into the two routines below that use it.
 * Entry: number = the rider. Exit: the rider.
 */
__inline__ void ClearHighwayActor(s32 number)
{
    s32 i;
    s32 *word;

    word = (s32 *)&riders[number].state;
    riders[number].pos.vx = 0;
    riders[number].pos.vy = 0;
    riders[number].pos.vz = 0;
    riders[number].turn.vx = 0;
    riders[number].turn.vy = 0;
    riders[number].turn.vz = 0;
    for (i = 79; i >= 0; i--) {
        word[i] = 0;
    }
    word[0] = RIDER_ABSENT;
}

/*
 * @routine highway 800A71E8 MakeHighwayActors
 * WHAT IT DOES: makes the player on his motorcycle, the truck he guards and the boss, who is still absent.
 * HOW: for each one its limits on the road, its size, its power and its objects: an empty one that carries the others.
 *      In the arcade the truck has other motions.
 * Entry: chase_in_arcade = the kind of chase. Exit: riders 0, 1 and 5.
 */
void MakeHighwayActors(void)
{
    RiderState *state;

    ClearHighwayActor(0);
    state = &riders[0].state;
    SET_MODE(state, RIDER_RIDES);
    state->kind = KIND_PLAYER;
    state->partCount = 4;
    state->count = 2;
    state->motion = 1;
    state->otherMotion = 0;
    state->side = 0;
    state->ahead = 0x3E800;
    state->aheadMost = 0xDAC00;
    state->aheadLeast = 0x1F400;
    state->clearedWhenMade = 0;
    state->level[0] = 70;
    state->level[1] = 70;
    state->level[2] = 70;
    state->setWhenMade = 1;
    state->back = 20;
    state->front = 100;
    state->leftWidth = 36;
    state->rightWidth = 36;
    state->power = 48;
    state->aim = 48;
    riders[0].parts[0] = MakeChaseObject(97, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
    riders[0].parts[1] = MakeChaseObject(155, 0, 0, 1, riders[0].parts[0], 0, -10, 85, 0, 0, 0);
    riders[0].parts[2] = MakeChaseObject(149, 0, 0, 1, riders[0].parts[0], -80, 0, -40, 0, 0, 0);
    riders[0].parts[3] = MakeChaseObject(97, 0, 0, 1, riders[0].parts[0], 0, 0, 0, 0, 0, 0);
    ClearHighwayActor(1);
    state = &riders[1].state;
    SET_MODE(state, RIDER_RIDES);
    state->kind = KIND_TRUCK;
    state->partCount = 3;
    state->count = 3;
    if (chase_in_arcade == 0) {
        state->motion = 2;
        state->otherMotion = 13;
    } else {
        state->motion = 17;
        state->otherMotion = 19;
    }
    state->side = 0;
    state->ahead = 0x9C400;
    state->aheadMost = 0x9C400;
    state->aheadLeast = 0x5DC00;
    state->clearedWhenMade = 0;
    state->level[0] = 70;
    state->level[1] = 75;
    state->setWhenMade = 1;
    state->chance = 0x800;
    state->power = 500;
    state->back = -30;
    state->front = 100;
    state->leftWidth = 75;
    state->rightWidth = 75;
    riders[1].parts[0] = MakeChaseObject(97, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
    riders[1].parts[1] = MakeChaseObject(153, 0, 0, 1, riders[1].parts[0], 0, 0, 0, 0, 0, 0);
    riders[1].parts[2] = MakeChaseObject(154, 0, 0, 1, riders[1].parts[0], 0, 3, -6, 0, 0, 0);
    ClearHighwayActor(5);
    state = &riders[5].state;
    SET_MODE(state, RIDER_ABSENT);
    state->kind = KIND_BOSS;
    state->partCount = 2;
    state->count = 1;
    state->motion = 12;
    state->otherMotion = 19;
    state->side = 0x3E800;
    state->ahead = -7000;
    state->aheadMost = 0x5DC00;
    state->aheadLeast = 0x1F400;
    state->clearedWhenMade = 0;
    state->level[0] = 70;
    state->level[1] = 70;
    state->setWhenMade = 1;
    state->back = -80;
    state->front = 75;
    state->leftWidth = 132;
    state->rightWidth = 240;
    state->chance = 0x100;
    state->aim = 0x1000;
    state->power = 250;
    state->longestPush = 30;
    state->strength = 9999;
    state->fullStrength = 9999;
    riders[5].parts[0] = MakeChaseObject(97, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
    riders[5].parts[1] = MakeChaseObject(97, 0, 0, 1, riders[5].parts[0], 0, 0, 0, 0, 0, 0);
}

/*
 * @routine highway 800A780C MakeHighwayEnemy
 * WHAT IT DOES: makes an enemy on a motorcycle.
 * HOW: limits, size and power are the same for all three; they start far behind, on the left, in the middle or on the
 *      right.
 * Entry: number = the rider, 2 to 4. Exit: the rider, still absent; enemies_come is one more.
 */
void MakeHighwayEnemy(s32 number)
{
    RiderState *state;

    state = &riders[number].state;
    state->kind = KIND_ENEMY;
    state->partCount = 3;
    state->count = 2;
    state->aheadMost = 0xBB800;
    state->aheadLeast = 0x1F400;
    state->clearedWhenMade = 0;
    state->level[0] = 70;
    state->level[1] = 70;
    state->setWhenMade = 1;
    state->back = 20;
    state->front = 100;
    state->leftWidth = 36;
    state->rightWidth = 36;
    state->chance = 0x400;
    state->aim = 0x400;
    state->power = 450;
    state->longestPush = 20;
    enemies_come++;
    SET_MODE(state, RIDER_ABSENT);
    riders[number].parts[0] = MakeChaseObject(97, 0, 0, 1, &chase_root_object, 0, 0, 0, 0, 0, 0);
    riders[number].parts[1] = MakeChaseObject(155, 0, 0, 1, riders[number].parts[0], 0, 0, 120, 0, 0, 0);
    riders[number].parts[2] = MakeChaseObject(148, 0, 0, 1, riders[number].parts[0], 0, 0, 0, 0, 0, 0);
    switch (number) {
    case 2:
        state->side = -0xC800;
        state->ahead = -0xBB800;
        break;
    case 3:
        state->side = 0;
        state->ahead = -0xBB800;
        break;
    case 4:
        state->side = 0xC800;
        state->ahead = -0xBB800;
        break;
    }
}

/*
 * @routine highway 800A7A48 DoNothingForRiders
 * WHAT IT DOES: nothing. Nothing is known to call it.
 * HOW: it is empty.
 * Entry: nothing. Exit: nothing.
 */
void DoNothingForRiders(void)
{
}

/*
 * @routine highway 800A7A50 LimitHighwayActors
 * WHAT IT DOES: keeps all riders on the road.
 * HOW: the player and the truck always, the others if they are there.
 * Entry: nothing. Exit: the riders' places.
 */
void LimitHighwayActors(void)
{
    LimitHighwayActor(0);
    LimitHighwayActor(1);
    if (riders[2].state.mode != RIDER_ABSENT) {
        LimitHighwayActor(2);
    }
    if (riders[3].state.mode != RIDER_ABSENT) {
        LimitHighwayActor(3);
    }
    if (riders[4].state.mode != RIDER_ABSENT) {
        LimitHighwayActor(4);
    }
    if (riders[5].state.mode != RIDER_ABSENT) {
        LimitHighwayActor(5);
    }
}

/*
 * @routine highway 800A7AF0 LimitHighwayActor
 * WHAT IT DOES: keeps a rider between the walls, and the player also between his furthest places ahead and behind.
 * HOW: the limit is half the width of the road where the rider is, less 0x60; the boss needs 0x78 more.
 * Entry: number = the rider. Exit: its place.
 */
void LimitHighwayActor(s32 number)
{
    s32 unused[8];
    RiderState *state;
    s32 n;
    s32 limit;

    state = &riders[number].state;
    n = (((state->ahead >> 8) + chase_place) >> 8) % ROAD_PIECES;
    limit = ((road_pieces[n].width >> 1) - 0x60) << 8;
    if (number != 5) {
        if (state->side > limit) {
            state->side = limit;
        }
        if (state->side < -limit) {
            state->side = -limit;
        }
    } else {
        if (state->side > limit - 0x7800) {
            state->side = limit - 0x7800;
        }
        if (state->side < -limit + 0x7800) {
            state->side = -limit + 0x7800;
        }
    }
    if (number == 0) {
        if (state->ahead > state->aheadMost) {
            state->ahead = state->aheadMost;
        }
        if (state->ahead < state->aheadLeast) {
            state->ahead = state->aheadLeast;
        }
    }
}

/*
 * @routine highway 800A7C34 SpawnHighwayEnemies
 * WHAT IT DOES: lets new enemies come.
 * HOW: after the first wait each absent one has a chance of 1 in 60 in every frame.
 * Entry: enemies_stopped = no more come, enemy_wait = the wait. Exit: riders 2 to 4, the wait is one less.
 */
void SpawnHighwayEnemies(void)
{
    if (!enemies_stopped && !enemy_wait) {
        if (rand() % 60 == 0 && riders[2].state.mode == RIDER_ABSENT) {
            StartHighwayEnemy(2);
        }
        if (rand() % 60 == 0 && riders[3].state.mode == RIDER_ABSENT) {
            StartHighwayEnemy(3);
        }
        if (rand() % 60 == 0 && riders[4].state.mode == RIDER_ABSENT) {
            StartHighwayEnemy(4);
        }
    }
    if (enemy_wait) {
        enemy_wait--;
    }
}

/*
 * @routine highway 800A7DA0 StartHighwayEnemy
 * WHAT IT DOES: lets an enemy come, one of three sorts by chance.
 * HOW: the sorts differ in strength, 5, 60 or 30, and in their motions.
 * Entry: number = the rider, 2 to 4. Exit: it rides.
 */
void StartHighwayEnemy(s32 number)
{
    RiderState *state;
    s32 sort;
    s32 motion;

    ClearHighwayActor(number);
    MakeHighwayEnemy(number);
    state = &riders[number].state;
    sort = rand() % 3;
    switch (sort) {
    case 0:
        motion = number + 1;
        state->strength = 5;
        state->fullStrength = 5;
        break;
    case 1:
        motion = number + 7;
        state->strength = 60;
        state->fullStrength = 60;
        break;
    case 2:
        motion = number + 12;
        state->strength = 30;
        state->fullStrength = 30;
        break;
    default:
        motion = number + 1;
        state->strength = 40;
        state->fullStrength = 40;
        break;
    }
    state = &riders[number].state;
    state->mode = RIDER_RIDES;
    state->motion = motion;
    state->otherMotion = number + 4;
    state->sort = sort + 10;
}

/*
 * @routine highway 800A7F48 RemoveHighwayActor
 * WHAT IT DOES: takes a rider away. Nothing is known to call it.
 * HOW: frees its two motions and gives its objects back.
 * Entry: number = the rider. Exit: it is absent.
 */
void RemoveHighwayActor(s32 number)
{
    RiderState *state;
    s32 i;

    state = &riders[number].state;
    motions[state->motion].inUse = 0;
    motions[state->otherMotion].inUse = 0;
    state->mode = RIDER_ABSENT;
    for (i = 0; i < state->partCount; i++) {
        RemoveChaseObject(riders[number].parts[i]);
    }
}

/*
 * @routine highway 800A8010 MoveHighwayActors
 * WHAT IT DOES: moves all riders that are there.
 * HOW: player, truck and boss by one routine, the enemies by another.
 * Entry: nothing. Exit: the riders' places.
 */
void MoveHighwayActors(void)
{
    if (riders[0].state.mode != RIDER_ABSENT) {
        MoveHighwayActor(0);
    }
    if (riders[1].state.mode != RIDER_ABSENT) {
        MoveHighwayActor(1);
    }
    if (riders[5].state.mode != RIDER_ABSENT) {
        MoveHighwayActor(5);
    }
    if (riders[2].state.mode != RIDER_ABSENT) {
        MoveHighwayEnemy(2);
    }
    if (riders[3].state.mode != RIDER_ABSENT) {
        MoveHighwayEnemy(3);
    }
    if (riders[4].state.mode != RIDER_ABSENT) {
        MoveHighwayEnemy(4);
    }
}

/*
 * @routine highway 800A80D4 MoveHighwayActor
 * WHAT IT DOES: moves the player, the truck or the boss.
 * HOW: speeds lose a fifth in every frame. The player's speed grows in the pad's direction, and he leans into it; his
 *      swing starts here. When he leaves the chase he is led to the middle. The truck and the boss are pushed for some
 *      frames in a direction that chance gives, the boss at times towards the truck, and always back when they come to
 *      their limits. A truck that was hit has no power. A rider on a path, after a blow, follows it from where it began;
 *      the player's path costs him one of the two parts of his motorcycle's picture, and the truck then stops for 49
 *      frames.
 * Entry: number = the rider, 0, 1 or 5. Exit: its state.
 */
void MoveHighwayActor(s32 number)
{
    RiderState *state;
    s32 angle;
    VECTOR now;
    VECTOR later;

    state = &riders[number].state;
    switch (state->kind) {
    case KIND_PLAYER:
        if (!state->onPath) {
            if (!state->swing) {
                if (player_swing == 1) {
                    state->swing = 29;
                }
                if (player_swing == 2) {
                    state->swing = -29;
                }
            }
            if (chase_pad_direction == 1) {
                angle = 0xA00;
            }
            if (chase_pad_direction == 2) {
                angle = 0xC00;
            }
            if (chase_pad_direction == 3) {
                angle = 0xE00;
            }
            if (chase_pad_direction == 4) {
                angle = 0x800;
            }
            if (chase_pad_direction == 6) {
                angle = 0;
            }
            if (chase_pad_direction == 7) {
                angle = 0x600;
            }
            if (chase_pad_direction == 8) {
                angle = 0x400;
            }
            if (chase_pad_direction == 9) {
                angle = 0x200;
            }
            if (state->mode == RIDER_LEAVES) {
                player_out_of_control = 1;
                if (state->side > 0xB400) {
                    chase_pad_direction = 4;
                    angle = 0x800;
                }
                if (state->side < 0xA500) {
                    chase_pad_direction = 6;
                    angle = 0;
                }
            }
            if (chase_pad_direction) {
                state->sideSpeed += rcos(angle) * 1624 >> 12;
                state->aheadSpeed += rsin(angle) * 1624 >> 11;
            }
            state->sideSpeed = state->sideSpeed * 8 / 10;
            state->aheadSpeed = state->aheadSpeed * 8 / 10;
            state->side += state->sideSpeed;
            state->ahead += state->aheadSpeed;
            if (!chase_pad_direction) {
                if (state->tilt > 0x3FF) {
                    state->tilt -= 0xC00;
                }
                if (state->tilt < -0x3FF) {
                    state->tilt += 0xC00;
                }
                if (state->tilt > -0x400 && state->tilt < 0x400) {
                    state->tilt = 0;
                }
            } else {
                state->tilt += rcos(angle) >> 1;
                if (state->tilt > 0x4400) {
                    state->tilt = 0x4400;
                }
                if (state->tilt < -0x4400) {
                    state->tilt = -0x4400;
                }
                state->lean = abs(state->tilt >> 9);
            }
        } else {
            HighwayPathPoint(state->pathPlace, state->path, &now, 1);
            HighwayPathPoint(state->pathPlace + 0x80000, state->path, &later, 1);
            if (state->lastX < now.vx) {
                state->turn += state->power * 2;
            }
            if (state->lastX > now.vx) {
                state->turn -= state->power * 2;
            }
            if (state->turn > 0x200) {
                state->turn = 0x200;
            }
            if (state->turn < -0x200) {
                state->turn = -0x200;
            }
            state->side = now.vx * 128 + state->baseSide;
            state->ahead = now.vz * 128 + state->baseAhead;
            state->lastX = now.vx;
            state->pathPlace += 0x10000;
            if (state->pathPlace > state->pathEnd) {
                state->onPath = 0;
                state->mode = RIDER_RIDES;
                riders[0].state.count--;
                riders[0].state.fallFrames = 73;
                riders[1].state.pushB = 49;
            }
        }
        break;
    case KIND_TRUCK:
        if (!state->onPath) {
            if (state->pushB) {
                state->power = 0;
            }
            if (state->ahead > state->aheadMost) {
                state->push = 1;
                state->pushA = 0xC00;
            }
            if (state->ahead < state->aheadLeast) {
                state->push = 1;
                state->pushA = 0x400;
            }
            if (!state->push) {
                if (rand() % 0x1000 < state->chance) {
                    state->push = 10;
                    state->pushA = rand() % 0x1000;
                    state->sideSpeed = state->sideSpeed * 8 / 10;
                    state->aheadSpeed = state->aheadSpeed * 8 / 10;
                }
            } else {
                state->push--;
                state->sideSpeed += rcos(state->pushA) * state->power >> 12;
                state->aheadSpeed += rsin(state->pushA) * state->power >> 11;
                state->side += state->sideSpeed;
                state->ahead += state->aheadSpeed;
                state->sideSpeed = state->sideSpeed * 8 / 10;
                state->aheadSpeed = state->aheadSpeed * 8 / 10;
                state->baseSide = state->side;
                state->baseAhead = state->ahead;
            }
        } else if (state->onPath == 1) {
            HighwayPathPoint(state->pathPlace, state->path, &now, 1);
            state->side = now.vx * 128 + state->baseSide;
            state->ahead = now.vz * 128 + state->baseAhead;
            state->pathPlace += 0x10000;
            if (state->pathPlace > state->pathEnd) {
                state->onPath = 2;
            }
        }
        break;
    case KIND_BOSS:
        if (!state->onPath) {
            if (rand() % 30 == 0) {
                if (!state->tilt) {
                    PlayHighwaySound(301, 2, 0);
                }
                state->tilt = 3;
            }
            if (state->ahead > state->aheadMost) {
                state->pushA = 1;
                state->pushB = 0xC00;
            }
            if (state->ahead < state->aheadLeast) {
                state->pushA = 1;
                state->pushB = 0x400;
            }
            if (!state->pushA) {
                if (rand() % 0x1000 < state->chance) {
                    if (rand() % 0x1000 < state->aim) {
                        state->pushB = AngleToHighwayActor(&riders[number], &riders[1]);
                    } else {
                        state->pushB = rand() % 0x1000;
                    }
                    state->pushA = rand() % (state->longestPush + 1);
                }
            } else {
                state->pushA--;
                state->sideSpeed += rcos(state->pushB) * state->power >> 12;
                state->aheadSpeed += rsin(state->pushB) * state->power >> 11;
            }
            state->sideSpeed = state->sideSpeed * 8 / 10;
            state->aheadSpeed = state->aheadSpeed * 8 / 10;
            state->side += state->sideSpeed;
            state->ahead += state->aheadSpeed;
            state->baseSide = state->side;
            state->baseAhead = state->ahead;
        } else {
            if (state->onPath == 1) {
                HighwayPathPoint(state->pathPlace, state->path, &now, 1);
                state->side = now.vx * 128 + state->baseSide;
                state->ahead = now.vz * 128 + state->baseAhead;
                state->pathPlace += 0x10000;
                if (state->pathPlace > state->pathEnd) {
                    state->onPath = 2;
                }
            }
            if (state->damage) {
                state->otherOn = 1;
                state->otherNumber = 0;
                state->otherFrame = (state->damage >> 2) % 11;
            }
        }
        break;
    }
}
