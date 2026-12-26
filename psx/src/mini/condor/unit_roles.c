/* What the units do by their roles: walk and fight, shoot from a place, shoot on the way, heal, roll rocks, attack. */
#include "fort_battle.h"

/* What a unit is doing, unk02. */
enum { UNIT_STANDS = 0, UNIT_WALKS = 1, UNIT_SHOOTS = 2, UNIT_FOLLOWS = 3, UNIT_HEALS = 4, UNIT_GOES_TO_HEAL = 5,
       UNIT_DROPS_ROCK = 10 };

s16 ShootFortArrow(FortUnit *unit, s32 slot);

/* Takes a step and looks for an opponent. */
extern __inline__ void WalkFortUnit(FortUnit *unit)
{
    s32 slot;

    slot = unit - fort_units;
    if (unit->targetX | unit->targetY) {
        StepWalkingFortUnit(unit);
    }
    if (CanFortUnitFight(unit)) {
        MeetFortOpponent(unit, slot);
    }
}

/* Sends a unit after its target. Gives the target's slot, -1 without one, LOST_TARGET when it is gone. */
extern __inline__ s16 FollowFortTarget(FortUnit *unit)
{
    s16 target;

    target = unit->targetSlot;
    if (target != -1 && (unit->task == UNIT_FOLLOWS || unit->task == UNIT_GOES_TO_HEAL)) {
        if (fort_units[target].flags) {
            fort_target.x = fort_units[target].x;
            fort_target.y = fort_units[target].y;
            SendFortUnitToTarget(unit);
            return target;
        }
        unit->flags = 1;
        unit->task = UNIT_STANDS;
        unit->actionFlags = 0;
        unit->targetX = 0;
        unit->targetY = 0;
        unit->hitStep = 0;
        unit->hitValue = 0;
        unit->pauseLeft = 0;
        unit->opponent = 255;
        unit->targetSlot = 255;
        return LOST_TARGET;
    }
    return -1;
}

/* Looks for an own unit in the sight of an enemy, every eighth time. Each enemy has its own turn. */
extern __inline__ s16 FindFortUnitInSight(FortUnit *unit)
{
    FortUnit looker;
    s16 found;

    if (!unit->pauseLeft) {
        unit->pauseLeft = (unit - fort_units + 20) & 7;
        if (unit->opponent == 255) {
            looker.x = unit->x;
            looker.y = unit->y - unit->sight * 4;
            looker.z = unit->z;
            looker.width = looker.height = unit->sight * 16;
            found = FindFortUnitsInArea(&looker, 0, 20);
            if (found != -1) {
                return found;
            }
        }
    } else {
        unit->pauseLeft--;
    }
    return -1;
}

/* Lists the units of the kind an enemy is strong against. Gives their number, -1 when there is none. */
extern __inline__ s16 ListFortPrey(FortUnit *unit, FoundFortUnit *found, s16 count)
{
    s16 prey;
    s16 i;
    s16 listed;
    FoundFortUnit *entry;
    FortUnit *candidate;

    if (!count) {
        return -1;
    }
    fort_prey_count = 0;
    listed = -1;
    entry = found;
    switch (unit->kind) {
    case 17:
        prey = 3;
        break;
    case 18:
        prey = 4;
        break;
    case 19:
        prey = 2;
        break;
    default:
        prey = 0;
        break;
    }
    for (i = 0; i < count; i++) {
        candidate = entry->unit;
        if (candidate->kind == prey) {
            fort_prey[fort_prey_count].unit = candidate;
            fort_prey[fort_prey_count].slot = prey;
            fort_prey_count++;
            listed = fort_prey_count;
        }
        entry++;
    }
    return listed;
}

/* The slot of the unit that has lost most health, -1 when none has. */
extern __inline__ s16 FindWeakestFortUnit(FoundFortUnit *found, s16 count)
{
    s16 lost;
    s16 i;
    s16 most;
    s16 weakest;
    FoundFortUnit *entry;
    FortUnit *candidate;

    if (!count) {
        return -1;
    }
    fort_hurt_unit_count = 0;
    weakest = -1;
    most = 0;
    entry = found;
    for (i = 0; i < count; i++) {
        candidate = entry->unit;
        lost = candidate->fullHealth - candidate->health;
        if (lost) {
            fort_hurt_units[fort_hurt_unit_count].unit = candidate;
            fort_hurt_units[fort_hurt_unit_count].slot = entry->slot;
            fort_hurt_unit_count++;
            if (most <= lost) {
                most = lost;
                weakest = entry->slot;
            }
        }
        entry++;
    }
    return weakest;
}

/*
 * @routine condor 800B4EFC FindFortEnemyTarget
 * WHAT IT DOES: Chooses the own unit an enemy goes for.
 * HOW: By the way the enemy attacks. Way 1 takes the first one in sight, 2 the one that has lost most health, 3 the same
 *      among the units it is strong against. Way 4 keeps to its route and only meets what is in its way; as the last
 *      enemy it changes to another route.
 * Entry: the enemy. Exit: the slot, -1 for none.
 */
s16 FindFortEnemyTarget(FortUnit *unit)
{
    s16 choice;
    s16 target;

    switch (unit->attackWay) {
    case 1:
        target = FindFortUnitInSight(unit);
        break;
    case 2:
        target = FindFortUnitInSight(unit);
        if (target != -1) {
            choice = FindWeakestFortUnit(found_fort_units, found_fort_unit_count);
            if (choice != -1) {
                target = choice;
            }
        }
        break;
    case 3:
        target = FindFortUnitInSight(unit);
        if (target != -1) {
            choice = ListFortPrey(unit, found_fort_units, found_fort_unit_count);
            if (choice != -1) {
                choice = FindWeakestFortUnit(fort_prey, fort_prey_count);
                if (choice != -1) {
                    target = choice;
                }
            } else {
                choice = FindWeakestFortUnit(found_fort_units, found_fort_unit_count);
                if (choice != -1) {
                    target = choice;
                }
            }
        }
        break;
    case 4:
        if (fort_enemy_count == 1) {
            unit->attackWay = 0;
            unit->actionFlags = 1;
            unit->task = UNIT_WALKS;
            choice = unit->routePoint >> 8 & 0xF;
            unit->targetSlot = 255;
            unit->opponent = 255;
            if (choice == 6) {
                choice = 0x202;
            } else {
                choice = 0xA02;
            }
            unit->routePoint = choice;
            TakeNextFortRoutePoint(unit);
            target = -1;
        } else {
            MeetFortOpponent(unit, unit - fort_units);
            target = FindFortUnitInSight(unit);
        }
        break;
    default:
        target = -1;
        break;
    }
    return target;
}

/* Takes the route up again one point earlier, or at the next one when that lies behind the enemy. */
extern __inline__ void ReturnToFortRoute(FortUnit *unit)
{
    if (unit->routePoint & 0xFF) {
        unit->routePoint--;
    }
    TakeNextFortRoutePoint(unit);
    if (unit->targetY >= unit->y) {
        TakeNextFortRoutePoint(unit);
    }
}

/*
 * @routine condor 800B5678 RunFortEnemy
 * WHAT IT DOES: Lets an enemy act.
 * HOW: It walks on its route and looks for an own unit to go for. When it goes along an edge or its target is gone it
 *      goes back to the route. One that shoots tries that first. The battle is lost when it stands on one of the four
 *      pieces of ground at the fort.
 * Entry: the enemy. Exit: 0.
 */
s16 RunFortEnemy(FortUnit *unit)
{
    s16 changed;
    s16 target;

    if (unit->kind == 19 && TryFortArrow(unit) == 1) {
        return 0;
    }
    changed = 0;
    switch (unit->task) {
    case UNIT_STANDS:
        unit->task = UNIT_WALKS;
        unit->actionFlags = 1;
        if (unit->action) {
            unit->action = 0;
            unit->actionFlags = 0;
            changed++;
        }
        break;
    case UNIT_WALKS:
        if (!unit->searchDelay) {
            target = FindFortEnemyTarget(unit);
        } else {
            unit->searchDelay--;
            target = -1;
        }
        if (target == -1) {
            if (unit->action != 1) {
                unit->action = 1;
                unit->actionFlags |= 1;
                changed++;
            }
        } else {
            unit->targetSlot = target;
            unit->actionFlags |= 2;
            unit->task = UNIT_FOLLOWS;
            fort_target.x = fort_units[target].x;
            fort_target.y = fort_units[target].y;
            SendFortUnitToTarget(unit);
        }
        break;
    case UNIT_SHOOTS:
        unit->actionFlags = 2;
        break;
    case UNIT_FOLLOWS:
        if (unit->flags & 0x20) {
            if (unit->targetSlot != 255) {
                unit->targetSlot = 255;
                unit->searchDelay = unit->moveDelay;
                unit->task = UNIT_WALKS;
                ReturnToFortRoute(unit);
            }
        } else if (FollowFortTarget(unit) == LOST_TARGET) {
            ReturnToFortRoute(unit);
        }
        break;
    }
    if (changed) {
        StartFortAnimation(unit);
    }
    WalkFortUnit(unit);
    if (unit->ground >= 204 && unit->ground <= 207 && !fort_outcome) {
        fort_outcome = ENEMY_REACHED_FORT;
    }
    return 0;
}

/*
 * @routine condor 800B5A50 RunFortShooter
 * WHAT IT DOES: Lets a unit act that shoots from its place.
 * HOW: It aims, fires and waits until its shot has landed, then loads again. The times between come from the kind.
 * Entry: the unit. Exit: nothing.
 */
void RunFortShooter(FortUnit *unit)
{
    s16 shot;
    u16 changed;

    changed = 0;
    switch (unit->task) {
    case 0:
        if (unit->pauseLeft) {
            unit->pauseLeft--;
        } else {
            unit->task = 2;
            unit->action = 2;
            unit->actionFlags |= 2;
            changed++;
        }
        break;
    case 2:
        if (unit->poseTime == 255) {
            if (!unit->hitValue) {
                shot = CreateFortShot(unit, 24);
                if (shot != -1) {
                    unit->hitValue = shot;
                }
            } else if (!fort_units[unit->hitValue].flags) {
                unit->task = 4;
                unit->action = 5;
                unit->hitValue = 0;
                unit->pauseLeft = unit->restTime;
                unit->actionFlags &= 0xFD;
                changed++;
            }
        }
        break;
    case 4:
        if (unit->pauseLeft) {
            unit->pauseLeft--;
        } else {
            unit->pauseLeft = unit->aimTime;
            unit->task = 0;
            unit->action = 0;
            unit->hitValue = 0;
            changed++;
        }
        break;
    }
    if (changed) {
        StartFortAnimation(unit);
    }
}

/*
 * @routine condor 800B5BDC ChooseFortUnitAnimation
 * WHAT IT DOES: Starts the animation that belongs to what a unit is doing, and keeps it after its target.
 * HOW: Standing, walking, going after a unit, healing and going to heal each have one. It starts when the unit does not
 *      show it yet.
 * Entry: the unit. Exit: nothing.
 */
void ChooseFortUnitAnimation(FortUnit *unit)
{
    s16 changed;

    changed = 0;
    switch (unit->task) {
    case UNIT_STANDS:
        if (unit->action) {
            unit->action = 0;
            unit->actionFlags = 0;
            changed++;
            unit->opponent = 255;
            unit->stepX = unit->stepY = 0;
            unit->targetX = unit->targetY = 0;
        }
        break;
    case UNIT_WALKS:
        if (unit->action != 1) {
            unit->action = 1;
            unit->actionFlags |= 1;
            changed++;
        }
        break;
    case UNIT_FOLLOWS:
        if (unit->action != 1) {
            unit->action = 1;
            unit->actionFlags |= 1;
            changed++;
        }
        FollowFortTarget(unit);
        break;
    case UNIT_HEALS:
        if (unit->action != 6) {
            unit->action = 6;
            unit->actionFlags |= 4;
            changed++;
        }
        break;
    case UNIT_GOES_TO_HEAL:
        if (unit->action != 1) {
            unit->action = 1;
            unit->actionFlags |= 1;
            changed++;
        }
        FollowFortTarget(unit);
        break;
    }
    if (changed) {
        StartFortAnimation(unit);
    }
}

/*
 * @routine condor 800B5E38 RunFortFighter
 * WHAT IT DOES: Lets a unit act that walks and fights.
 * HOW: Its animation, then its step.
 * Entry: the unit. Exit: nothing.
 */
void RunFortFighter(FortUnit *unit)
{
    ChooseFortUnitAnimation(unit);
    WalkFortUnit(unit);
}

/*
 * @routine condor 800B5EF4 ShootFortArrow
 * WHAT IT DOES: Shoots at another unit.
 * HOW: Makes the shot, turns the unit to its target and gives the shot the same way. The unit stands still.
 * Entry: the unit and the slot of its target. Exit: 1, or 0 when there is no room for a shot.
 */
s16 ShootFortArrow(FortUnit *unit, s32 slot)
{
    s16 shot;
    FortUnit *target;

    shot = CreateFortShot(unit, 24);
    if (shot != -1) {
        unit->hitValue = shot;
        target = &fort_units[slot];
        SetFortStep(unit->x, unit->y, target->x, target->y);
        unit->stepX = fort_step_x;
        unit->stepY = fort_step_y;
        unit->heading = GetFortStepAngle((FortStep *)&unit->stepX);
        fort_units[shot].stepX = fort_step_x;
        fort_units[shot].stepY = fort_step_y;
        fort_units[shot].tilt.vx = 0x400;
        fort_units[shot].tilt.vy = unit->heading;
        unit->stepX = unit->stepY = 0;
        unit->targetX = unit->targetY = 0;
        return 1;
    }
    return 0;
}

/*
 * @routine condor 800B61F4 ShootAtFortTarget
 * WHAT IT DOES: Shoots at the unit that was ordered as the target, if it is in reach.
 * HOW: Lists the other side's units in a square round the shooter and looks for the target among them.
 * Entry: the unit. Exit: 1 when it shot, else 0 and it tries again after its pause.
 */
s16 ShootAtFortTarget(FortUnit *unit)
{
    FortUnit looker;
    s16 i;
    FortUnit *found;

    looker.x = unit->x;
    looker.y = unit->y;
    looker.z = unit->z;
    looker.width = looker.height = unit->reach;
    if (unit - fort_units < 20) {
        FindFortUnitsInArea(&looker, 20, 40);
    } else {
        FindFortUnitsInArea(&looker, 0, 20);
    }
    if (found_fort_unit_count) {
        for (i = 0; i < found_fort_unit_count; i++) {
            found = found_fort_units[i].unit;
            if (found == &fort_units[unit->targetSlot] && ShootFortArrow(unit, unit->targetSlot) == 1) {
                unit->actionFlags |= 0x80;
                unit->pauseLeft = unit->restTime;
                unit->action = 2;
                StartFortAnimation(unit);
                return 1;
            }
        }
    }
    unit->pauseLeft = unit->aimTime;
    return 0;
}

/*
 * @routine condor 800B636C ShootAtFortUnitInReach
 * WHAT IT DOES: Shoots at the first unit of the other side that is in reach.
 * HOW: Lists them as the routine before does.
 * Entry: the unit. Exit: 1 when it shot, else 0 and it tries again after its pause.
 */
s16 ShootAtFortUnitInReach(FortUnit *unit)
{
    FortUnit looker;
    s16 i;
    FortUnit *found;

    looker.x = unit->x;
    looker.y = unit->y;
    looker.z = unit->z;
    looker.width = looker.height = unit->reach;
    if (unit - fort_units < 20) {
        FindFortUnitsInArea(&looker, 20, 40);
    } else {
        FindFortUnitsInArea(&looker, 0, 20);
    }
    if (found_fort_unit_count) {
        for (i = 0; i < found_fort_unit_count; i++) {
            found = found_fort_units[i].unit;
            if (ShootFortArrow(unit, found - fort_units) == 1) {
                unit->actionFlags |= 0x80;
                unit->pauseLeft = unit->restTime;
                unit->action = 2;
                StartFortAnimation(unit);
                return 1;
            }
        }
    }
    unit->pauseLeft = unit->aimTime;
    return 0;
}

/*
 * @routine condor 800B64EC TryFortArrow
 * WHAT IT DOES: Lets a unit shoot that can also walk.
 * HOW: After a shot it stands for its pause and turns to its way again. With a target it shoots only at that and walks to
 *      it while it is too far away. Without one it shoots at anyone in reach, an own unit only while it stands.
 * Entry: the unit. Exit: 1 while it is busy with a shot, else 0.
 */
s16 TryFortArrow(FortUnit *unit)
{
    s16 busy;

    busy = 0;
    if (unit->actionFlags & 0x80) {
        if (unit->pauseLeft) {
            unit->pauseLeft--;
        } else {
            unit->actionFlags &= 0x7F;
            TurnFortUnitToGoal(unit);
        }
        busy++;
    } else if (unit->targetSlot != 255) {
        if (unit->pauseLeft) {
            unit->pauseLeft--;
        } else if (!ShootAtFortTarget(unit)) {
            unit->targetX = fort_units[unit->targetSlot].x;
            unit->targetY = fort_units[unit->targetSlot].y;
            TurnFortUnitToGoal(unit);
        } else {
            busy++;
        }
    } else if (unit->pauseLeft) {
        unit->pauseLeft--;
    } else if (unit - fort_units < 20) {
        if (!unit->task && ShootAtFortUnitInReach(unit) == 1) {
            busy++;
        }
    } else if (ShootAtFortUnitInReach(unit) == 1) {
        busy++;
    }
    return busy;
}

/*
 * @routine condor 800B6688 RunFortArcher
 * WHAT IT DOES: Lets a unit act that shoots and walks.
 * HOW: It walks when it is not busy with a shot.
 * Entry: the unit. Exit: nothing.
 */
void RunFortArcher(FortUnit *unit)
{
    if (!TryFortArrow(unit)) {
        ChooseFortUnitAnimation(unit);
        WalkFortUnit(unit);
    }
}

/*
 * @routine condor 800B6758 HealFortTarget
 * WHAT IT DOES: Heals the unit that was ordered as the target.
 * HOW: When the two touch, the healer stops, marks the other for the healing and waits for a time that depends on its
 *      kind. It stops healing when the other has its full health or is gone.
 * Entry: the healer. Exit: nothing.
 */
void HealFortTarget(FortUnit *unit)
{
    s16 healed;
    s16 i;
    FortUnit *found;

    if (unit->actionFlags & 4) {
        if (!fort_units[unit->targetSlot].flags) {
            unit->actionFlags = 0;
            unit->stepX = unit->stepY = 0;
            unit->targetX = unit->targetY = 0;
            found_fort_unit_count = 0;
        }
        FindFortUnitsNear(unit, 0, 19);
        healed = 0;
        if (found_fort_unit_count) {
            for (i = 0; i < found_fort_unit_count; i++) {
                found = found_fort_units[i].unit;
                if (found == &fort_units[unit->targetSlot]) {
                    unit->actionFlags &= 0xFE;
                    unit->task = UNIT_HEALS;
                    unit->stepX = unit->stepY = 0;
                    unit->targetX = unit->targetY = 0;
                    if (found->health < found->fullHealth) {
                        found->flags |= 0x40;
                        unit->waitTime = unit->restTime * unit->moveDelay;
                        healed++;
                    } else {
                        unit->actionFlags = 0;
                    }
                }
            }
        }
        if (!healed && !(unit->actionFlags & 1)) {
            unit->actionFlags = 0;
            unit->task = UNIT_STANDS;
            StartFortAnimation(unit);
        }
    }
}

/*
 * @routine condor 800B6900 RunFortHealer
 * WHAT IT DOES: Lets a healer act.
 * HOW: The healing first, then its animation and its step.
 * Entry: the unit. Exit: nothing.
 */
void RunFortHealer(FortUnit *unit)
{
    HealFortTarget(unit);
    ChooseFortUnitAnimation(unit);
    WalkFortUnit(unit);
}

/*
 * @routine condor 800B69C4 RunFortWorker
 * WHAT IT DOES: Lets a worker act.
 * HOW: When it is told to drop its rock it goes through the animation for it and then makes a unit of kind 11, which
 *      remembers who dropped it. Else it walks and fights as others do.
 * Entry: the unit. Exit: nothing.
 */
void RunFortWorker(FortUnit *unit)
{
    s16 rock;

    if (unit->task == UNIT_DROPS_ROCK) {
        if (unit->action != 6) {
            unit->action = 6;
            StartFortAnimation(unit);
        } else if (unit->poseTime == 255) {
            unit->action = 0;
            StartFortAnimation(unit);
            unit->task = UNIT_STANDS;
            rock = CreateFortShot(unit, 11);
            if (rock != -1) {
                unit->routePoint = 128;
                fort_units[rock].tilt.vx = 384;
                fort_units[rock].opponent = unit - fort_units;
            }
        }
    } else {
        ChooseFortUnitAnimation(unit);
        WalkFortUnit(unit);
    }
}
