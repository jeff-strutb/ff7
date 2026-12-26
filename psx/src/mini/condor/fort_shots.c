/* Shots, explosions and the markers of direction and range. */
#include "fort_battle.h"

#define EXPLOSIONS 8
#define EXPLOSION_STEPS 10
#define EXPLOSION_REACH 32

/* The columns of the table of an explosion's steps. */
#define STEP_LOOK 0
#define STEP_TIME 1
#define STEP_PICTURE 2

/* A sound from the middle on one of the channels. Sound 0 ends the one that plays. */
extern __inline__ void PlayShotSound(s16 id, s16 channel)
{
    FORT_SOUND.command = channel + 39;
    FORT_SOUND.values[0] = 64;
    FORT_SOUND.values[1] = id;
    RunSoundCommand();
}

/* The same from the side where x lies. */
extern __inline__ void PlayShotSoundAt(s16 id, s16 channel, s16 x)
{
    FORT_SOUND.command = channel + 39;
    FORT_SOUND.values[0] = (x & 0x1FF) >> 2;
    FORT_SOUND.values[1] = id;
    RunSoundCommand();
}

/* Ends the sound of a channel and starts another from the side where x lies. */
extern __inline__ void RestartShotSoundAt(s16 id, s16 channel, s16 x)
{
    FORT_SOUND.command = channel + 39;
    FORT_SOUND.values[0] = 64;
    FORT_SOUND.values[1] = 0;
    RunSoundCommand();
    sound_command = channel + 39;
    sound_first_value = (x & 0x1FF) >> 2;
    sound_second_value = id;
    RunSoundCommand();
}

/*
 * @routine condor 800AF98C UpdateFortExplosion
 * WHAT IT DOES: Draws an explosion on the map and moves it on by one frame.
 * HOW: A table holds the look, the time and the picture of each step. Look 0 covers the map, 1 is added to it and 4 is
 *      added by a quarter. When the last step begins, the units near the place are hit by a unit made up for that.
 * Entry: the packet and the explosion. Exit: nothing.
 */
void UpdateFortExplosion(POLY_FT4 *poly, FortExplosion *explosion)
{
    FortUnit blast;
    s16 steps[12 * 3] = {
        4, 1, 0,   0, 1, 0,   0, 1, 0,   0, 2, 1,   4, 2, 2,   4, 2, 3,
        4, 4, 4,   4, 6, 5,   4, 6, 6,   4, 3, 7,   4, 2, 7,   4, 1, 7
    };
    s16 look;

    if (explosion->frame >= 64) {
        explosion->frame = 255;
        explosion->frameTime = 0;
    } else if (explosion->frame <= EXPLOSION_STEPS) {
        if (!explosion->frameTime) {
            explosion->frame++;
            explosion->frameTime = steps[explosion->frame * 3 + STEP_TIME] - 1;
            explosion->picture = steps[explosion->frame * 3 + STEP_PICTURE];
            poly->clut = GetClut(832, 243);
        } else {
            explosion->frameTime--;
        }
        look = steps[explosion->frame * 3 + STEP_LOOK];
        if (look == 0) {
            SetSemiTrans(poly, 0);
        }
        if (look == 1) {
            SetSemiTrans(poly, 1);
            poly->tpage = GetTPage(0, 1, 832, 0);
        }
        if (look == 4) {
            SetSemiTrans(poly, 1);
            poly->tpage = GetTPage(0, 3, 832, 0);
        }
        poly->u0 = (explosion->picture & 3) * 64;
        poly->v0 = (explosion->picture & 4) * 8 + 64;
        poly->u1 = (explosion->picture & 3) * 64 + 63;
        poly->v1 = (explosion->picture & 4) * 8 + 64;
        poly->u2 = (explosion->picture & 3) * 64;
        poly->v2 = (explosion->picture & 4) * 8 + 95;
        poly->u3 = (explosion->picture & 3) * 64 + 63;
        poly->v3 = (explosion->picture & 4) * 8 + 95;
        poly->x0 = explosion->x + 128;
        poly->y0 = explosion->y + 104;
        poly->x1 = explosion->x + 192;
        poly->y1 = explosion->y + 104;
        poly->x2 = explosion->x + 128;
        poly->y2 = explosion->y + 136;
        poly->x3 = explosion->x + 192;
        poly->y3 = explosion->y + 136;
        AddPrim(fort_current_buffer->ot, poly);
    } else {
        explosion->frame++;
    }
    if (explosion->frame == EXPLOSION_STEPS) {
        blast.x = explosion->x + 256;
        blast.y = explosion->y + 528;
        blast.z = explosion->z;
        blast.height = blast.width = EXPLOSION_REACH;
        blast.attack = explosion->attack;
        blast.attackKind = explosion->attackKind;
        HitFortEnemies(&blast);
    }
}

/*
 * @routine condor 800AFD74 StartFortExplosion
 * WHAT IT DOES: Starts an explosion where a shot is.
 * HOW: Takes the first of the eight places that is free, with the shot's place, attack and kind, and plays the sound.
 * Entry: the shot. Exit: 1, or 0 when all places are taken.
 */
s16 StartFortExplosion(FortUnit *unit)
{
    s16 i;
    FortExplosion *explosion;

    explosion = fort_explosions;
    for (i = 0; i < EXPLOSIONS; i++) {
        if (explosion->frame == 255) {
            RestartFortSoundAt(15, 2, unit->x);
            fort_explosions[i].frame = 0;
            fort_explosions[i].x = unit->place.vx;
            fort_explosions[i].y = unit->place.vy;
            fort_explosions[i].z = unit->place.vz;
            fort_explosions[i].attack = unit->attack;
            fort_explosions[i].attackKind = unit->attackKind;
            return 1;
        }
        explosion++;
    }
    return 0;
}

/*
 * @routine condor 800AFED4 MoveFortShot
 * WHAT IT DOES: Moves a shot on by one step.
 * HOW: The pose says what kind of shot it is. Poses 0 and 1 roll over the ground, hit what is near and end when their
 *      time, kept in the health, is over. Poses 2 and 3 fly in an arc and explode at their goal. Poses 4 and 5 go
 *      straight on, three steps at a time, and end soon after they hit.
 * Entry: the shot. Exit: nothing.
 */
s32 MoveFortShot(FortUnit *shot)
{
    s16 landed;
    s16 value;

    StepFortUnit(shot);
    switch (shot->pose) {
    case 0:
    case 1:
        shot->tilt.vx += 128;
        HitFortEnemies(shot);
        break;
    case 2:
    case 3:
        shot->tilt.vx += 512;
        value = shot->fallSpeed >> 8;
        shot->place.vy += value;
        shot->fallSpeed += 20;
        break;
    case 4:
    case 5:
        StepFortUnit(shot);
        StepFortUnit(shot);
        shot->tilt.vx = 512;
        if (shot->health > 3) {
            if (shot->attackKind == 4) {
                value = HitFortEnemies(shot);
            } else {
                value = HitFortAlly(shot);
            }
            if (value) {
                shot->health = 2;
            }
        }
        shot->health--;
        if (!shot->health) {
            shot->flags = 0;
        }
        break;
    }
    switch (shot->pose) {
    case 0:
    case 1:
        shot->health--;
        if (!shot->health) {
            shot->flags = 0;
            shot->fadeTime = 0;
            PlayShotSound(0, 2);
        }
        break;
    case 2:
    case 3:
        landed = 0;
        if (shot->targetY < shot->place.vy + 512) {
            landed++;
        } else {
            if (shot->targetX == shot->x) {
                shot->stepX = 0;
            }
            if (shot->targetY == shot->y) {
                shot->stepY = 0;
            }
            if (!(shot->stepX | shot->stepY)) {
                landed++;
            }
        }
        if (landed) {
            shot->flags = 0;
            shot->fadeTime = 0;
            value = StartFortExplosion(shot);
        }
        break;
    }
}

/* Moves the picture of a blow on, and the rock of the worker, which explodes when it touches an enemy. */
extern __inline__ void UpdateFortEffect(FortUnit *effect)
{
    FortUnit *owner;
    FortUnit *worker;
    s16 found;

    if (effect->action == 7) {
        owner = &fort_units[effect->attackKind];
        if (owner->fadeTime) {
            effect->flags = 0;
        }
        if (owner->action != 2) {
            effect->flags = 0;
        }
    }
    if (effect->kind == 11) {
        found = FindFortUnitsNear(effect, 20, 40);
        if (found != -1) {
            effect->flags = 0;
            effect->fadeTime = 0;
            found = StartFortExplosion(effect);
            worker = &fort_units[effect->opponent];
            if (worker->flags && worker->kind == 13) {
                worker->routePoint &= 0x7F;
            }
        }
    }
    AnimateFortUnit(effect);
    if (effect->poseTime == 255) {
        effect->flags = 0;
        effect->fadeTime = 0;
    }
}

/*
 * @routine condor 800B00F4 UpdateFortEffects
 * WHAT IT DOES: Moves all shots and pictures of blows on.
 * HOW: Goes through the slots behind the units while the battle runs. Each has its own time from one step to the next.
 * Entry: nothing. Exit: nothing.
 */
s32 UpdateFortEffects(void)
{
    s16 i;
    FortUnit *shot;

    if (fort_cursor_mode <= CURSOR_CHOOSES && !fort_paused && fort_state != FORT_HIRES) {
        shot = &fort_units[FIRST_SHOT_SLOT];
        for (i = FIRST_SHOT_SLOT; i < UNIT_SLOTS; i++) {
            if (shot->flags) {
                shot->waitTime--;
                if (!shot->waitTime) {
                    shot->waitTime = shot->moveDelay;
                    if (shot->kind == 24) {
                        MoveFortShot(shot);
                    } else {
                        UpdateFortEffect(shot);
                    }
                }
            }
            shot++;
        }
    }
}

/*
 * @routine condor 800B02E0 SetFortWayFromAngle
 * WHAT IT DOES: Turns an angle and a length into a way on the map.
 * HOW: The sine and cosine come from the part of the angle below a quarter turn. The quarter then says which of them is
 *      x and which is y, and their signs.
 * Entry: the angle, 4096 to a turn, and the length. Exit: the way in fort_step_x and fort_step_y.
 */
__inline__ void SetFortWayFromAngle(s16 angle, s16 radius)
{
    s32 across;
    s32 along;

    across = rsin(angle & 0x3FF) * radius >> 12;
    along = rcos(angle & 0x3FF) * radius >> 12;
    switch (angle & 0xC00) {
    case 0:
        fort_step_x = -across;
        fort_step_y = along;
        break;
    case 0x400:
        fort_step_x = -along;
        fort_step_y = -across;
        break;
    case 0x800:
        fort_step_x = across;
        fort_step_y = -along;
        break;
    case 0xC00:
        fort_step_x = along;
        fort_step_y = across;
        break;
    default:
        fort_step_x = across;
        fort_step_y = along;
        break;
    }
}

/*
 * @routine condor 800B0404 SetFortShotForm
 * WHAT IT DOES: Gives a new shot the form that belongs to the one who fires it, and plays its sound.
 * HOW: Kinds 4 and 19 shoot a small arrow, 5 one rock, 6 three beside each other, 7 and 8 the shots that fly in an arc.
 *      The two rocks at the sides are made from the middle one, whose kind is 24.
 * Entry: the one who fires and the shot. Exit: nothing.
 */
void SetFortShotForm(FortUnit *shooter, FortUnit *shot)
{
    switch (shooter->kind) {
    case 4:
    case 19:
        shot->pose = 4;
        shot->width = shot->height = 2;
        shot->y -= 16;
        shot->place.vy -= 16;
        RestartShotSoundAt(228, 3, shot->x);
        break;
    case 5:
        shot->pose = 0;
        PlayShotSoundAt(243, 2, shot->x);
        break;
    case 6:
        shot->pose = 0;
        CreateFortShot(shot, 0);
        CreateFortShot(shot, 1);
        PlayShotSoundAt(230, 2, shot->x);
        break;
    case 7:
        shot->pose = 2;
        shot->y -= 40;
        shot->place.vy -= 40;
        PlayShotSoundAt(231, 2, shot->x);
        break;
    case 8:
        shot->pose = 3;
        shot->y -= 40;
        shot->place.vy -= 40;
        PlayShotSoundAt(231, 2, shot->x);
        break;
    case 24:
        if (!shot->pose) {
            shot->x -= 16;
            shot->place.vx -= 16;
        } else {
            shot->x += 16;
            shot->place.vx += 16;
        }
        shot->pose = 0;
        break;
    }
}

/*
 * @routine condor 800B0604 CreateFortShot
 * WHAT IT DOES: Makes a shot at the place of the unit that fires it.
 * HOW: Takes a free slot behind the units and lets the ordinary routine make a unit there. The shot then gets the place,
 *      the turn and the attack of the one who fires, its form and its goal. The goal lies 100 steps ahead, or as far as
 *      the unit reaches for the shots that fly in an arc. These start upwards so that they are down again at the goal.
 * Entry: the unit; the kind of the shot, or 0 and 1 for the rocks beside a rock. Exit: its slot, -1 when none is free.
 */
s16 CreateFortShot(FortUnit *shooter, s16 which)
{
    FortUnit *shot;
    FortPlace place;
    u16 slot;
    s16 span;
    s16 fall;
    s16 number;

    slot = FindFreeFortUnit(FIRST_SHOT_SLOT, SHOT_SLOTS_END);
    if (slot != NO_FREE_SLOT) {
        if (which <= 1) {
            number = 24;
        } else {
            number = which;
        }
        shot = &fort_units[slot];
        new_fort_unit->kind = number;
        new_fort_unit->time = new_fort_unit->route = 0;
        new_fort_unit->x = new_fort_unit->y = 0;
        place.x = new_fort_unit->x;
        place.y = new_fort_unit->y;
        CreateFortUnit(shot, new_fort_unit, slot, &place);
        shot->x = shooter->x;
        shot->y = shooter->y;
        shot->z = shooter->z;
        shot->place.vx = shooter->place.vx;
        shot->place.vy = shooter->place.vy;
        shot->place.vz = shooter->place.vz;
        shot->heading = shooter->heading;
        shot->z -= 20;
        shot->place.vz -= 20;
        shot->attack = shooter->attack;
        shot->waitTime = 1;
        shot->moveDelay = 1;
        shot->attackKind = shooter->kind;
        if (which <= 24) {
            if (which <= 1) {
                shot->pose = which;
                shot->health = shooter->health;
                shot->attackKind = shooter->attackKind;
            } else {
                shot->health = shooter->reach;
            }
            SetFortShotForm(shooter, shot);
            TakeFortPose(shot);
        }
        shot->fullHealth = shot->health;
        switch (shot->pose) {
        case 2:
        case 3:
            SetFortWayFromAngle(shot->heading, shooter->reach);
            break;
        default:
            SetFortWayFromAngle(shot->heading, 100);
            break;
        }
        shot->targetX = shot->x + fort_step_x;
        shot->targetY = shot->y + fort_step_y;
        SetFortStep(shot->x, shot->y, shot->targetX, shot->targetY);
        shot->stepX = fort_step_x;
        shot->stepY = fort_step_y;
        switch (shot->pose) {
        case 2:
        case 3:
            if (shot->stepX == 256) {
                span = shot->x - shot->targetX;
            } else {
                span = shot->y - shot->targetY;
            }
            if (span < 0) {
                span = -span;
            }
            fall = 0;
            for (number = 0; number < span / 2; number++) {
                fall += 20;
            }
            shot->fallSpeed = span * 2 - fall;
            break;
        }
        return slot;
    }
    return -1;
}

/* Takes the three markers off the map. */
extern __inline__ void HideFortMarkers(void)
{
    FortUnit *marker;

    marker = &fort_units[WAY_MARKER_SLOT];
    marker->place.vx = 0x400;
    marker->x = 0x400;
    marker->tilt.vx = 0;
    marker->tilt.vy = 0;
    marker->tilt.vz = 0;
    marker = &fort_units[FIRST_MARKER_SLOT];
    marker->place.vx = 0x400;
    marker->x = 0x400;
    marker->tilt.vx = 0;
    marker->tilt.vy = 0;
    marker->tilt.vz = 0;
    marker = &fort_units[SECOND_MARKER_SLOT];
    marker->place.vx = 0x400;
    marker->x = 0x400;
    marker->tilt.vx = 0;
    marker->tilt.vy = 0;
    marker->tilt.vz = 0;
}

/*
 * @routine condor 800B0D50 PlaceFortMarkers
 * WHAT IT DOES: Puts the markers of direction and range at the chosen unit.
 * HOW: The first marker stands over the unit and points where it goes. While a unit is aimed, a second one shows its
 *      line of fire, or a third one lies where the shots that fly in an arc come down. The size of these two depends on
 *      the kind of the unit. Without a chosen unit all markers go off the map.
 * Entry: nothing. Exit: nothing.
 */
void PlaceFortMarkers(void)
{
    FortUnit *unit;
    FortUnit *marker;

    if (chosen_fort_unit != -1) {
        marker = &fort_units[WAY_MARKER_SLOT];
        unit = &fort_units[chosen_fort_unit];
        marker->x = unit->x;
        marker->y = unit->y;
        marker->z = unit->z;
        marker->place.vx = unit->place.vx;
        marker->place.vy = unit->place.vy;
        marker->place.vz = unit->place.vz;
        marker->heading = unit->heading;
        marker->z -= 10;
        marker->place.vz -= 10;
        marker->place.vy -= fort_marker_heights[unit->kind];
        marker->tilt.vx = 0;
        marker->tilt.vy = 0;
        marker->tilt.vz = marker->heading;
        marker->turnY = 0;
        if (!fort_state) {
            SetFortWayFromAngle(marker->heading, 100);
            marker->targetX = marker->x + fort_step_x;
            marker->targetY = marker->y + fort_step_y;
            SetFortStep(marker->x, marker->y, marker->targetX, marker->targetY);
            marker->stepX = fort_step_x;
            marker->stepY = fort_step_y;
        }
    } else {
        HideFortMarkers();
    }
    if (fort_state == FORT_AIMS_NEW_UNIT || fort_state == FORT_AIMS_UNIT) {
        unit = &fort_units[chosen_fort_unit];
        switch (unit->kind) {
        case 5:
            marker = &fort_units[FIRST_MARKER_SLOT];
            marker->pose = 0;
            SetFortShadedModel(marker, 1);
            marker->scale.vz = fort_camera_distance / fort_model_divisor;
            break;
        case 6:
            marker = &fort_units[FIRST_MARKER_SLOT];
            marker->pose = 0;
            SetFortShadedModel(marker, 1);
            marker->scale.vz = fort_camera_distance / fort_model_divisor * 100 / 75;
            break;
        case 7:
            marker = &fort_units[SECOND_MARKER_SLOT];
            marker->pose = 1;
            SetFortShadedModel(marker, 2);
            break;
        default:
            marker = &fort_units[SECOND_MARKER_SLOT];
            marker->pose = 1;
            SetFortShadedModel(marker, 2);
            break;
        }
        marker->x = unit->x;
        marker->y = unit->y;
        marker->z = unit->z;
        marker->place.vx = unit->place.vx;
        marker->place.vy = unit->place.vy;
        marker->place.vz = unit->place.vz;
        marker->heading = unit->heading;
        marker->z -= 10;
        marker->place.vz -= 10;
        marker->tilt.vx = 0x400;
        marker->tilt.vy = 0;
        marker->tilt.vz = 0;
        marker->turnY = 0;
        if (marker - fort_units == FIRST_MARKER_SLOT) {
            marker->tilt.vy = unit->heading;
        } else {
            SetFortWayFromAngle(unit->turnY, fort_aim_range);
            marker->place.vx = unit->place.vx + fort_step_x;
            marker->place.vy = unit->place.vy + fort_step_y - 40;
            if (unit->kind == 8) {
                marker->scale.vx = fort_camera_distance / fort_model_divisor * 2;
            } else {
                marker->scale.vx = fort_camera_distance / fort_model_divisor;
            }
        }
    }
}

/*
 * @routine condor 800B1620 CreateFortMarkers
 * WHAT IT DOES: Makes the three markers of direction and range.
 * HOW: They are units of kinds 26 and 27 in the last slots. All of them start off the map.
 * Entry: nothing. Exit: nothing.
 */
void CreateFortMarkers(void)
{
    FortPlace place;
    FortUnit *marker;

    new_fort_unit->time = new_fort_unit->route = 0;
    new_fort_unit->x = new_fort_unit->y = 0;
    place.x = place.y = place.z = 0;
    marker = &fort_units[WAY_MARKER_SLOT];
    new_fort_unit->kind = 26;
    CreateFortUnit(marker, new_fort_unit, WAY_MARKER_SLOT, &place);
    marker = &fort_units[FIRST_MARKER_SLOT];
    new_fort_unit->kind = 27;
    CreateFortUnit(marker, new_fort_unit, FIRST_MARKER_SLOT, &place);
    marker->pose = 0;
    SetFortShadedModel(marker, 1);
    marker = &fort_units[SECOND_MARKER_SLOT];
    new_fort_unit->kind = 27;
    CreateFortUnit(marker, new_fort_unit, SECOND_MARKER_SLOT, &place);
    marker->pose = 1;
    SetFortShadedModel(marker, 2);
    HideFortMarkers();
}

/*
 * @routine condor 800B17A0 CreateFortEffect
 * WHAT IT DOES: Puts the picture of a blow at the place of a unit.
 * HOW: Takes a free slot behind the units and gives what is made there the place and the turn of the unit.
 * Entry: the unit and the kind of the picture. Exit: its slot, -1 when none is free.
 */
s16 CreateFortEffect(FortUnit *unit, s16 kind)
{
    FortUnit *effect;
    FortPlace place;
    u16 slot;

    slot = FindFreeFortUnit(FIRST_SHOT_SLOT, SHOT_SLOTS_END);
    if (slot != NO_FREE_SLOT) {
        effect = &fort_units[slot];
        new_fort_unit->kind = kind;
        new_fort_unit->time = new_fort_unit->route = 0;
        new_fort_unit->x = new_fort_unit->y = 0;
        place.x = new_fort_unit->x;
        place.y = new_fort_unit->y;
        CreateFortUnit(effect, new_fort_unit, slot, &place);
        effect->x = unit->x;
        effect->y = unit->y;
        effect->z = unit->z;
        effect->place.vx = unit->place.vx;
        effect->place.vy = unit->place.vy;
        effect->place.vz = unit->place.vz;
        effect->heading = unit->heading;
        return slot;
    }
    return -1;
}
