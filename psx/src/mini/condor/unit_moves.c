/* How the units of the battle move on: their animation, the time they fade, healing, fighting and the way over the
 * ground. */
#include "fort_battle.h"

#define FIELD_SLOTS 40
#define HEALED_NUMBER 0x8001
#define ENEMY_FAR 88
#define HEAL_AMOUNT (*(u16 *)(FORT_DATA + 28))

#define SET_COLOURS(p, r, g, b) \
    (p)->r0 = (r), (p)->g0 = (g), (p)->b0 = (b), \
    (p)->r1 = (r), (p)->g1 = (g), (p)->b1 = (b), \
    (p)->r2 = (r), (p)->g2 = (g), (p)->b2 = (b)

/* A shaded model and the number of its faces. */
typedef struct {
    FortShadedFace *faces;
    s16 count;
    s16 pad;
} FortShadedList;                    /* 0x08 */

extern FortShadedList fort_shaded_lists;

/*
 * @routine condor 800B2CD8 CanFortUnitFight
 * WHAT IT DOES: Tells whether a unit is one that fights man against man.
 * HOW: By its role. A unit that stands and shoots does not.
 * Entry: the unit. Exit: 1 or 0.
 */
__inline__ s16 CanFortUnitFight(FortUnit *unit)
{
    s16 can;

    can = 0;
    switch (unit->role) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        can = 1;
        break;
    }
    return can;
}

/*
 * @routine condor 800B2D18 ColourFadingFortUnit
 * WHAT IT DOES: Darkens the model of the unit that fades.
 * HOW: All corners of the shaded model get a red as bright as the time that is left, for the buffer that is filled now.
 * Entry: the unit. Exit: nothing.
 */
void ColourFadingFortUnit(FortUnit *unit)
{
    FortShadedFace *face;
    s32 count;
    s32 i;

    face = fort_shaded_lists.faces;
    count = fort_shaded_lists.count;
    for (i = 0; i < count; i++) {
        SET_COLOURS(&face->polys[fort_draw_buffer], unit->fadeTime, 0, 0);
        face++;
    }
}

/*
 * @routine condor 800B2E78 AnimateFortUnits
 * WHAT IT DOES: Moves the animation of all units on.
 * HOW: Goes through the slots of both sides.
 * Entry: nothing. Exit: nothing.
 */
void AnimateFortUnits(void)
{
    s32 i;
    FortUnit *unit;

    unit = fort_units;
    for (i = 0; i < FIELD_SLOTS; i++) {
        if (unit->flags) {
            AnimateFortUnit(unit);
        }
        unit++;
    }
}

/*
 * @routine condor 800B2ED0 UpdateFortUnits
 * WHAT IT DOES: Moves all units on by one frame.
 * HOW: One fallen unit fades at a time. The others count down to their next move, or fight when they have met an
 *      opponent. The enemy that has come furthest gives the bar of the enemy's advance, and the sound of the warning ends
 *      when it falls back. The own unit furthest down, with what it sees, says how far new units can be placed. When the
 *      enemy's leader has faded the battle has its outcome.
 * Entry: nothing. Exit: fort_enemy_advance and fort_place_limit.
 */
s32 UpdateFortUnits(void)
{
    s32 nearest;
    s32 limit;
    s32 slot;
    FortUnit *unit;
    s16 reach;
    s16 before;

    nearest = 1024;
    limit = 480;
    unit = fort_units;
    for (slot = 0; slot < FIELD_SLOTS; slot++) {
        if (unit->flags) {
            if (!unit->fadeTime && unit->flags & 0x10) {
                CountFortUnitStun(unit);
            }
            if (unit->fadeTime) {
                if (!fort_unit_fading) {
                    if (unit->fadeTime == 255) {
                        unit->fadeTime = 80;
                        PlayFortSoundAt(22, 3, unit->x);
                        SetFortShadedModel(unit, 0);
                        fort_unit_fading = 1;
                        fading_fort_unit = slot;
                    }
                } else if (fading_fort_unit == slot) {
                    if (unit->fadeTime != 255) {
                        unit->fadeTime -= 2;
                        if (!unit->fadeTime) {
                            unit->fadeTime = 0;
                            unit->flags = 0;
                            fort_unit_fading = 0;
                            fading_fort_unit = -1;
                            if (unit->kind == FIRST_ENEMY_KIND && !fort_outcome) {
                                fort_outcome = ENEMY_LEADER_FELL;
                            }
                        } else {
                            ColourFadingFortUnit(unit);
                        }
                    } else {
                        unit->fadeTime = 60;
                    }
                }
            } else {
                if (unit->kind >= FIRST_ENEMY_KIND) {
                    if (nearest >= unit->y) {
                        nearest = unit->y;
                    }
                } else {
                    reach = unit->y + unit->sight * 16;
                    if (limit <= reach) {
                        limit = reach;
                    }
                }
                if (!(unit->flags & 4)) {
                    if (fort_cursor_mode <= CURSOR_CHOOSES && !fort_paused) {
                        unit->waitTime -= fort_speed;
                        if (!unit->waitTime || unit->waitTime >= 0xFF00) {
                            unit->waitTime = unit->moveDelay;
                            MoveFortUnitOn(unit, slot);
                        }
                    }
                } else if (fort_cursor_mode <= CURSOR_CHOOSES && !fort_notice && CanFortUnitFight(unit)) {
                    FightFortOpponent(unit, slot);
                }
                AnimateFortUnit(unit);
            }
        }
        unit++;
    }
    before = fort_enemy_advance;
    if (nearest <= 448) {
        fort_enemy_advance = 96;
    } else {
        fort_enemy_advance = 96 - (nearest - 448) / 6;
    }
    if (fort_enemy_advance < ENEMY_FAR && before >= ENEMY_FAR) {
        PlayFortSound(0, 1);
    }
    fort_place_limit = limit;
    if (fort_place_limit >= 928) {
        fort_place_limit = 928;
    }
}

/*
 * @routine condor 800B32C0 CountFortUnitStun
 * WHAT IT DOES: Counts down the time a unit cannot move after it was hit.
 * HOW: When it is over the mark goes, and the unit walks again unless it is in a fight.
 * Entry: the unit. Exit: nothing.
 */
void CountFortUnitStun(FortUnit *unit)
{
    if (unit->stunTime) {
        unit->stunTime--;
        if (!unit->stunTime) {
            unit->flags &= 0xEF;
            if (unit->action != 2) {
                unit->action = 1;
                StartFortAnimation(unit);
            }
        }
    }
}

/* The first damage number that is free, or 255. */
extern __inline__ s16 FindFreeDamageNumber(void)
{
    s32 i;

    for (i = 0; i < DAMAGE_NUMBERS; i++) {
        if (!damage_numbers[i].frame) {
            return i;
        }
    }
    return 255;
}

/*
 * @routine condor 800B332C HealFortUnit
 * WHAT IT DOES: Gives a unit health back.
 * HOW: The amount is one number of the data file for all units. It rises from the unit in the colour for healing, and the
 *      sound for it plays. The health does not get above the full one.
 * Entry: the unit. Exit: nothing.
 */
void HealFortUnit(FortUnit *unit)
{
    s16 amount;
    s16 health;
    s16 number;

    unit->flags &= 0xBF;
    amount = HEAL_AMOUNT;
    number = FindFreeDamageNumber();
    if (number != 255) {
        damage_numbers[number].frame = HEALED_NUMBER;
        damage_numbers[number].amount = amount;
        damage_numbers[number].x = unit->x;
        damage_numbers[number].y = unit->y;
        SetDamageNumber(number, amount);
    }
    PlayFortSound(1, 4);
    health = unit->health;
    health += amount;
    if (health >= unit->fullHealth) {
        health = unit->fullHealth;
        unit->flags &= 0xBF;
    }
    unit->health = health;
    if (chosen_fort_unit != -1) {
        UpdateFortUnitHealth();
    }
}

/*
 * @routine condor 800B3494 MoveFortUnitOn
 * WHAT IT DOES: Lets a unit make its next move.
 * HOW: A unit that is being healed gets its health first and does nothing else, and neither does one that was just hit.
 * Entry: the unit and its slot. Exit: nothing.
 */
void MoveFortUnitOn(FortUnit *unit, s32 slot)
{
    s16 flags;

    flags = unit->flags;
    if (flags & 0x40) {
        HealFortUnit(unit);
    }
    if (!(flags & 0x50)) {
        RunFortUnitRole(unit, slot);
    }
}

/*
 * @routine condor 800B34F8 FightFortOpponent
 * WHAT IT DOES: Lets a unit fight with its opponent.
 * HOW: While the two touch, the unit starts a blow when the other has none running, and goes through its steps while the
 *      battle runs. When they no longer touch, the fight is over. An enemy then takes up its route one point earlier.
 * Entry: the unit and its slot. Exit: nothing.
 */
void FightFortOpponent(FortUnit *unit, s32 slot)
{
    s16 result;
    s16 falls;

    result = TouchesFortUnit(unit, unit->opponent);
    if (result != -1) {
        if (!unit->hitStep) {
            if (!fort_units[fort_units[slot].opponent].hitStep) {
                unit->hitStep = 1;
            }
        } else if (!fort_state) {
            result = RunFortHit(slot, fort_units[slot].opponent);
            if (result == 1) {
                unit->hitStep = 0;
                unit->hitValue = 120;
            }
            if (result == 2) {
                falls++;
            }
        }
    } else {
        unit->flags = 1;
        unit->opponent = 255;
        unit->hitStep = 0;
        unit->hitValue = 0;
        unit->clearedWithHit = 0;
        if (unit->kind < FIRST_ENEMY_KIND) {
            unit->heading = 0;
        } else {
            if (unit->routePoint & 0xFF) {
                unit->routePoint--;
            }
            TakeNextFortRoutePoint(unit);
        }
    }
}

/*
 * @routine condor 800B3644 AnimateFortUnit
 * WHAT IT DOES: Moves the animation of a unit on by one frame.
 * HOW: When the time of a pose is over the next word of the animation is taken. A word with bit 7 has no pose: it lets a
 *      value swing up and down between 0 and 511 in steps of 16, with bit 9 for the way down.
 * Entry: the unit. Exit: nothing. The turn it is drawn with is the one it has.
 */
s32 AnimateFortUnit(FortUnit *unit)
{
    u16 swing;
    u16 word;

    swing = unit->swing & 0x1FF;
    if (unit->poseTime != 255) {
        if (!unit->poseTime) {
            word = TakeFortPose(unit);
            if (word & 0x80) {
                if (!(unit->swing & 0x200)) {
                    swing += 16;
                    unit->swing = swing;
                    if (swing >= 511) {
                        unit->swing = 0x3FF;
                    }
                } else {
                    swing -= 16;
                    unit->swing = swing | 0x200;
                    if (swing >= 0xFF00) {
                        unit->swing = 0;
                    }
                }
            }
        } else {
            unit->poseTime--;
        }
    }
    if (unit->kind < FIRST_ENEMY_KIND) {
        unit->turnY = unit->heading;
    } else {
        unit->turnY = unit->heading;
    }
}

/*
 * @routine condor 800B37B8 TurnFortUnitToGoal
 * WHAT IT DOES: Turns a unit to where it goes.
 * HOW: An enemy goes one point back on its route and takes it again. An own unit gets the step to its target and the
 *      angle of that step.
 * Entry: the unit. Exit: nothing.
 */
void TurnFortUnitToGoal(FortUnit *unit)
{
    if (unit->kind >= FIRST_ENEMY_KIND) {
        if (unit->routePoint & 0xFF) {
            unit->routePoint--;
        }
        TakeNextFortRoutePoint(unit);
    } else {
        unit->stepX = 0;
        unit->stepY = 0;
        unit->stepZ = 0;
        if (unit->targetX | unit->targetY) {
            SetFortStep(unit->x, unit->y, unit->targetX, unit->targetY);
            unit->stepX = fort_step_x;
            unit->stepY = fort_step_y;
        }
        unit->heading = GetFortStepAngle((FortStep *)&unit->stepX);
    }
    unit->flags &= 0xF7;
}

/*
 * @routine condor 800B3A48 RunFortUnitRole
 * WHAT IT DOES: Lets a unit do what its role asks for.
 * HOW: Keeps the unit's place first, so that a step that ends beside the ground can be taken back. A unit that fights
 *      only loses its mark for the fighting.
 * Entry: the unit and its slot. Exit: its place before the step stands in the fort_kept globals.
 */
void RunFortUnitRole(FortUnit *unit, s32 slot)
{
    VECTOR unused;

    fort_kept_step_rest_x = unit->restX;
    fort_kept_step_rest_y = unit->restY;
    fort_kept_unit_place.x = unit->x;
    fort_kept_unit_place.y = unit->y;
    fort_kept_unit_place.z = unit->z;
    fort_kept_model_place.x = unit->place.vx;
    fort_kept_model_place.y = unit->place.vy;
    fort_kept_model_place.z = unit->place.vz;
    if (unit->opponent == 255) {
        switch (unit->role) {
        case 0:
            break;
        case 1:
            RunFortFighter(unit);
            break;
        case 2:
            RunFortArcher(unit);
            break;
        case 3:
        case 4:
            RunFortShooter(unit);
            break;
        case 5:
            RunFortHealer(unit);
            break;
        case 6:
            RunFortWorker(unit);
            break;
        case 7:
            RunFortEnemy(unit);
            break;
        }
    } else {
        unit->actionFlags &= 0xFD;
    }
}

/* Puts a unit back to the place that was kept. */
extern __inline__ void RestoreFortPlacement(FortUnit *unit)
{
    unit->restX = fort_kept_step_rest_x;
    unit->restY = fort_kept_step_rest_y;
    unit->x = fort_kept_unit_place.x;
    unit->y = fort_kept_unit_place.y;
    unit->z = fort_kept_unit_place.z;
    unit->place.vx = fort_kept_model_place.x;
    unit->place.vy = fort_kept_model_place.y;
    unit->place.vz = fort_kept_model_place.z;
}

/* Gives a unit the tilt of the piece of ground it stands on. */
extern __inline__ void TiltFortUnit(FortUnit *unit)
{
    FortGroundPiece *piece;

    piece = &fort_ground[unit->ground];
    unit->tilt.vx = piece->pitch;
    unit->tilt.vz = piece->roll;
    unit->place.vz = fort_camera_distance;
}

/* Takes two steps from the kept place with another angle and gives the piece of ground the unit then stands on. */
extern __inline__ s16 TryFortAngle(FortUnit *unit, s16 turn)
{
    RestoreFortPlacement(unit);
    SetFortStepFromAngle((unit->heading + turn) & 0xFFF);
    unit->stepX = fort_step_x;
    unit->stepY = fort_step_y;
    StepFortUnit(unit);
    StepFortUnit(unit);
    return FindFortGroundBeside(unit);
}

/*
 * @routine condor 800B3B84 FindOtherFortWay
 * WHAT IT DOES: Finds another way for a unit that has no ground in front of it.
 * HOW: Tries angles to both sides, each time further away: 128, 1056 and 1824 of 4096.
 * Entry: the unit. Exit: the piece of ground it can go to, 0 when there is none.
 */
s16 FindOtherFortWay(FortUnit *unit)
{
    s16 ground;

    ground = TryFortAngle(unit, -128);
    if (ground != -1) {
        return ground;
    }
    ground = TryFortAngle(unit, 128);
    if (ground != -1) {
        return ground;
    }
    ground = TryFortAngle(unit, -0x420);
    if (ground != -1) {
        return ground;
    }
    ground = TryFortAngle(unit, 0x420);
    if (ground != -1) {
        return ground;
    }
    ground = TryFortAngle(unit, -0x720);
    if (ground != -1) {
        return ground;
    }
    ground = TryFortAngle(unit, 0x720);
    if (ground != -1) {
        return ground;
    }
    return 0;
}

/*
 * @routine condor 800B4060 PassFortGroundEdge
 * WHAT IT DOES: Takes a unit over a gap in the ground or along its edge.
 * HOW: If there is ground two steps ahead the unit belongs to it at once and takes one step. If not, it goes along the
 *      edge or finds another angle, and stays where it was when neither helps.
 * Entry: the unit. Exit: nothing.
 */
void PassFortGroundEdge(FortUnit *unit)
{
    s16 ground;

    StepFortUnit(unit);
    StepFortUnit(unit);
    ground = FindFortGroundBeside(unit);
    if (ground != -1) {
        unit->ground = ground;
        TiltFortUnit(unit);
        RestoreFortPlacement(unit);
        StepFortUnit(unit);
    } else {
        unit->flags |= 0x20;
        RestoreFortPlacement(unit);
        ground = WalkAlongGroundEdge(unit);
        if (!ground) {
            ground = FindOtherFortWay(unit);
        }
        if (!ground) {
            RestoreFortPlacement(unit);
        } else {
            StepFortUnit(unit);
        }
    }
}

/* Gives a piece's number back when the unit stands on it, and -1 when not. */
extern __inline__ s16 CheckFortGround(FortUnit *unit, s16 number)
{
    FortGroundPiece *piece;
    s16 x;
    s16 y;
    s16 right;
    s16 down;

    x = unit->place.vx;
    y = unit->place.vy;
    right = x + 0x4000;
    down = y + 0x4000;
    piece = &fort_ground[number];
    if (right < piece->left) {
        return -1;
    }
    if (right > piece->right) {
        return -1;
    }
    if (down < piece->top) {
        return -1;
    }
    if (down > piece->bottom) {
        return -1;
    }
    if (IsOutsideFortGround(piece, x, y)) {
        return -1;
    }
    return number;
}

/*
 * @routine condor 800B42AC CheckFortUnitGround
 * WHAT IT DOES: Sees to the ground under a unit that has just moved, and to its arrival.
 * HOW: When it has left its piece the next one is looked for. A unit that went along an edge turns to its goal again
 *      as soon as it stands on its piece. When there is no way left in either direction the unit has arrived: an enemy
 *      takes the next point of its route, an own unit stops and a notice tells it.
 * Entry: the unit. Exit: nothing.
 */
void CheckFortUnitGround(FortUnit *unit)
{
    s16 ground;

    ground = CheckFortGround(unit, unit->ground);
    if (unit->flags & 0x20) {
        if (ground != unit->ground) {
            ground = FindFortGroundBeside(unit);
            if (ground != -1) {
                unit->ground = ground;
                TiltFortUnit(unit);
            } else {
                PassFortGroundEdge(unit);
            }
        } else {
            TurnFortUnitToGoal(unit);
            StepFortUnit(unit);
            ground = FindFortGroundBeside(unit);
            if (ground != -1) {
                unit->ground = ground;
                TiltFortUnit(unit);
                unit->flags &= 0xDF;
            } else {
                PassFortGroundEdge(unit);
            }
        }
    } else if (ground != unit->ground) {
        ground = FindFortGroundBeside(unit);
        if (ground != -1) {
            unit->ground = ground;
            TiltFortUnit(unit);
        } else {
            PassFortGroundEdge(unit);
        }
    }
    if (unit->targetX == unit->x) {
        unit->stepX = 0;
    }
    if (unit->targetY == unit->y) {
        unit->stepY = 0;
    }
    if (!(unit->stepX | unit->stepY)) {
        unit->targetX = unit->targetY = 0;
        if (unit->kind >= FIRST_ENEMY_KIND) {
            TakeNextFortRoutePoint(unit);
        } else {
            unit->task = 0;
            unit->actionFlags &= 0xFE;
            unit->stepX = 0;
            unit->stepY = 0;
            unit->stepZ = 0;
            if (chosen_fort_unit == -1) {
                chosen_fort_unit = unit - fort_units;
                UpdateFortUnitHealth();
                chosen_fort_unit = -1;
            }
            ShowFortNotice(3, unit - fort_units);
        }
    }
}

/*
 * @routine condor 800B46D4 StepWalkingFortUnit
 * WHAT IT DOES: Lets a unit that walks take one step.
 * HOW: The step, then the ground.
 * Entry: the unit. Exit: nothing.
 */
void StepWalkingFortUnit(FortUnit *unit)
{
    if (unit->stepX | unit->stepY) {
        StepFortUnit(unit);
        CheckFortUnitGround(unit);
    }
}

/*
 * @routine condor 800B4720 StepFortUnit
 * WHAT IT DOES: Moves a unit or a shot by its step.
 * HOW: The step is in 256ths. What is left over is kept in a byte for each direction. The place on the map and the place
 *      of the model move together.
 * Entry: the unit. Exit: nothing.
 */
void StepFortUnit(FortUnit *unit)
{
    u16 moved;

    moved = unit->restX & 0xFF;
    moved += unit->stepX;
    unit->restX = moved;
    moved = moved >> 8;
    if (moved) {
        if (moved >= 128) {
            moved |= 0xFF00;
        }
        unit->x += moved;
        unit->place.vx += moved;
    }
    moved = unit->restY & 0xFF;
    moved += unit->stepY;
    unit->restY = moved;
    moved = moved >> 8;
    if (moved) {
        if (moved >= 128) {
            moved |= 0xFF00;
        }
        unit->y += moved;
        unit->place.vy += moved;
    }
}

/*
 * @routine condor 800B47C8 MeetFortOpponent
 * WHAT IT DOES: Lets a unit meet one of the other side.
 * HOW: When the two touch, each that can fight turns to the other, stops for the fight and takes the other for its
 *      opponent if it has none. The target cursor goes to the own unit, and a notice tells the fight unless one of the two
 *      was in one already.
 * Entry: the unit and its slot. Exit: nothing.
 */
void MeetFortOpponent(FortUnit *unit, s32 slot)
{
    s16 found;
    s16 known;
    FortUnit *other;

    found = -1;
    if (unit->kind < FIRST_ENEMY_KIND) {
        if (CanFortUnitFight(unit)) {
            found = FindFortUnitsNear(unit, 20, 40);
        }
    } else {
        found = FindFortUnitsNear(unit, 0, 20);
    }
    if (found != -1) {
        other = &fort_units[found];
        known = (unit->flags | other->flags) & 4;
        if (CanFortUnitFight(unit)) {
            unit->flags |= 4;
            SetFortStep(unit->x, unit->y, other->x, other->y);
            unit->stepX = fort_step_x;
            unit->stepY = fort_step_y;
            unit->heading = GetFortStepAngle((FortStep *)&unit->stepX);
            if (unit->opponent == 255) {
                unit->opponent = found;
            }
        }
        if (CanFortUnitFight(other)) {
            other->flags |= 4;
            SetFortStep(other->x, other->y, unit->x, unit->y);
            other->stepX = fort_step_x;
            other->stepY = fort_step_y;
            other->heading = GetFortStepAngle((FortStep *)&other->stepX);
            if (other->opponent == 255) {
                other->opponent = slot;
            }
        }
        if (unit->kind < FIRST_ENEMY_KIND) {
            fort_target.x = unit->x;
            fort_target.y = unit->y;
            fort_fight_unit = slot;
            found = unit - fort_units;
        } else {
            fort_target.x = other->x;
            fort_target.y = other->y;
            fort_fight_unit = found;
            found = other - fort_units;
        }
        if (!known) {
            ShowFortNotice(0, found);
        }
    }
}
