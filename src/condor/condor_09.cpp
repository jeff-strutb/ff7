#include "game.h"

/* WHAT IT DOES: Moves on and draws all explosions.
 * HOW: Goes through the 8 places. The stone of a catapult, kind 7, has an explosion of its own;
 *      all others share one.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00604940 ff7 UpdateFortExplosions */
void UpdateFortExplosions(void)
{
    s16 index;
    FortExplosion *blast;

    blast = (FortExplosion *)&fortExplosions[0].x;
    for (index = 0; index < 8; index++) {
        if (blast->frame != 255) {
            if (blast->attackKind == 7) {
                DrawFortStoneBlast(blast, index);
            } else {
                DrawFortFireBlast(blast, index);
            }
        }
        blast++;
    }
}

/* WHAT IT DOES: Runs and draws one frame of an explosion and does its damage.
 * HOW: A table gives how it is blended, how long it lasts and which of eight pictures it is, in
 *      rows of three numbers. Blending 1 takes the sheet 9, blending 4 the sheet 10, and no
 *      blending the sheet 0. In frame 12, after the last picture, it hits the enemies within 64
 *      to the sides and 32 up and down. The place is freed when the count has reached 64.
 * Entry: the explosion and its number.
 * Exit: nothing. */
/* @implements 0x006049B9 ff7 DrawFortFireBlast */
void DrawFortFireBlast(FortExplosion *explosion, int index)
{
    SpritePaletteChoice *pictureUsed;
    s16 frameTable[2];
    s16 tableB[2];
    s16 pairC[2];
    s16 ownTableD[2];
    s16 tableE[2];
    s16 tableFUsed[2];
    s16 tableGRoom[2];
    s16 curTableH[2];
    s16 thisTableI[2];
    s16 tableJ[2];
    s16 pairK[2];
    s16 ownTableL[2];
    s16 tableM[2];
    s16 tableNStore[2];
    s16 tableOHeld[2];
    s16 oneTableP[2];
    s16 tableQHeld[2];
    s16 tableRHere[2];
    s16 blendKind;
    int blastMemory[30];
    FortUnit *blast;

    frameTable[0] = 4;
    frameTable[1] = 1;
    tableB[0] = 0;
    tableB[1] = 1;
    pairC[0] = 1;
    pairC[1] = 0;
    ownTableD[0] = 0;
    ownTableD[1] = 1;
    tableE[0] = 0;
    tableE[1] = 0;
    tableFUsed[0] = 2;
    tableFUsed[1] = 1;
    tableGRoom[0] = 0;
    tableGRoom[1] = 2;
    curTableH[0] = 2;
    curTableH[1] = 0;
    thisTableI[0] = 2;
    thisTableI[1] = 3;
    tableJ[0] = 0;
    tableJ[1] = 4;
    pairK[0] = 4;
    pairK[1] = 0;
    ownTableL[0] = 6;
    ownTableL[1] = 5;
    tableM[0] = 0;
    tableM[1] = 6;
    tableNStore[0] = 6;
    tableNStore[1] = 1;
    tableOHeld[0] = 6;
    tableOHeld[1] = 7;
    oneTableP[0] = 4;
    oneTableP[1] = 6;
    tableQHeld[0] = 7;
    tableQHeld[1] = 4;
    tableRHere[0] = 1;
    tableRHere[1] = 7;
    if (explosion->frame >= 64) {
        explosion->frame = 255;
        explosion->frameTime = 0;
    } else if (explosion->frame <= 10) {
        fortBlastPictures[index].palette = 0;
        if (!explosion->frameTime) {
            explosion->frame++;
            explosion->frameTime = frameTable[explosion->frame * 3 + 1] - 1;
            explosion->cell = tableB[explosion->frame * 3];
            fortBlastPictures[index].paletteX = 832;
            fortBlastPictures[index].paletteY = 241;
            fortBlastPictures[index].palette = 0;
        } else {
            explosion->frameTime--;
        }
        blendKind = frameTable[explosion->frame * 3];
        if (!blendKind) {
            fortBlastPictures[index].isBlended = 0;
        }
        fortBlastPictures[index].sheet = 0;
        if (blendKind == 1) {
            fortBlastPictures[index].isBlended = 1;
            fortBlastPictures[index].unusedValue = 0;
            fortBlastPictures[index].blendMode = 1;
            fortBlastPictures[index].sheet = 9;
        }
        if (blendKind == 4) {
            fortBlastPictures[index].isBlended = 1;
            fortBlastPictures[index].unusedValue = 0;
            fortBlastPictures[index].blendMode = 3;
            fortBlastPictures[index].sheet = 10;
        }
        fortBlastPictures[index].sourceX = (explosion->cell & 3) * 64;
        fortBlastPictures[index].sourceY = (explosion->cell & 4) * 8;
        fortBlastPictures[index].screenX = explosion->x + 384 - drawnFortViewX - 160;
        fortBlastPictures[index].screenY = explosion->y + 616 - drawnFortViewY - 104;
        fortBlastPictures[index].width = 64;
        fortBlastPictures[index].height = 32;
        pictureUsed = AddTexturedRect(condorOriginX + fortBlastPictures[index].screenX * condorScale, condorOriginY + fortBlastPictures[index].screenY * condorScale + condorTopMargin, fortBlastPictures[index].width * condorScale, fortBlastPictures[index].height * condorScale, fortBlastPictures[index].sourceX, fortBlastPictures[index].sourceY, fortBlastPictures[index].width, fortBlastPictures[index].height, fortBlastPictures[index].palette, 0x3e4ccccd, 0x3f000000, fortSheets[fortBlastPictures[index].sheet].graphic);
        fortSheets[fortBlastPictures[index].sheet].isUsed = 1;
    } else {
        explosion->frame++;
    }
    if (explosion->frame == 12) {
        blast = (FortUnit *)blastMemory;
        blast->x = explosion->x + 256;
        blast->y = explosion->y + 528;
        blast->depth = explosion->depth;
        blast->width = 64;
        blast->height = 32;
        blast->attack = explosion->attack;
        blast->attackKind = explosion->attackKind;
        HitFortEnemies(blast);
    }
}

/* WHAT IT DOES: Hits the enemies a shot or an explosion touches.
 * HOW: An arrow hits only the first one it finds. Everything else hits all that are not already
 *      shaken by a hit. A unit that is hit stands still for 40 frames.
 * Entry: the shot, or an area with the strength and the kind.
 * Exit: 1 when an arrow has hit, else 0. */
/* @implements 0x00604ED7 ff7 HitFortEnemies */
s16 HitFortEnemies(FortUnit *shot)
{
    s16 index;
    FortUnit *victim;

    index = FindFortUnitsNear(shot, 20, 40);
    if (foundFortUnitCount) {
        for (index = 0; index < foundFortUnitCount; index++) {
            victim = foundFortUnits[index].unit;
            switch (shot->pose) {
            case 4:
            case 5:
                victim->flags = victim->flags | 0x10;
                if (!victim->stunTime) {
                    victim->stunTime = 40;
                }
                victim->waitTime = 0;
                victim->hitValue = GetFortDamage(shot, victim);
                HurtFortUnit(victim);
                return 1;
            }
            if (!(victim->flags & 0x10) && !victim->stunTime) {
                victim->flags = victim->flags | 0x10;
                victim->stunTime = 40;
                victim->waitTime = 0;
                victim->hitValue = GetFortDamage(shot, victim);
                HurtFortUnit(victim);
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Takes the damage of a shot from the health of a unit.
 * HOW: Starts the animation of being hit and shows the damage as a number. The test whether
 *      that animation runs already is always true, so it starts anew each time. When no health
 *      is left, the unit begins to fade and its side has one unit less; else the sound of the
 *      hit is played.
 * Entry: the unit, with the damage in it.
 * Exit: nothing. */
/* @implements 0x00605011 ff7 HurtFortUnit */
void HurtFortUnit(FortUnit *unit)
{
    s16 damage;
    s16 theHealthLeft;
    s16 numberSlot;

    damage = unit->hitValue;
    if (unit->action != 2 || unit->action != 3) {
        unit->action = 3;
        numberSlot = StartFortAnimation(unit);
    }
    numberSlot = FindFreeDamageNumber();
    if (numberSlot != 255) {
        damageNumbers[numberSlot].frame = 1;
        damageNumbers[numberSlot].amount = damage;
        damageNumbers[numberSlot].x = unit->x;
        damageNumbers[numberSlot].y = unit->y;
        SetDamageNumber(numberSlot, damage);
    }
    theHealthLeft = unit->health;
    theHealthLeft -= damage;
    if (theHealthLeft < 0) {
        theHealthLeft = 0;
    }
    unit->health = theHealthLeft;
    if (chosenFortUnit != -1) {
        UpdateFortUnitHealth();
    }
    if (!theHealthLeft) {
        if (!unit->fadeTime) {
            unit->fadeTime = 255;
            if (unit->kind < 16) {
                fortAllyCount--;
            } else {
                fortEnemyCount--;
            }
            UpdateFortUnitCounts();
        }
    } else {
        RestartFortSoundAt(225, 3, unit->x);
    }
}

/* WHAT IT DOES: Runs and draws one frame of the explosion of a stone and does its damage.
 * HOW: Works like the other explosion with a table and pictures of its own, and is drawn 6
 *      higher. The pictures of the sheet 10 are darkened to a grey of 32. In frame 10 it hits
 *      the enemies within 32 to the sides and up and down.
 * Entry: the explosion and its number.
 * Exit: nothing. */
/* @implements 0x00605170 ff7 DrawFortStoneBlast */
void DrawFortStoneBlast(FortExplosion *explosion, int index)
{
    SpritePaletteChoice *pictureUsed;
    s16 frameTable[2];
    s16 tableB[2];
    s16 pairC[2];
    s16 ownTableD[2];
    s16 tableE[2];
    s16 tableFUsed[2];
    s16 tableGRoom[2];
    s16 curTableH[2];
    s16 thisTableI[2];
    s16 tableJ[2];
    s16 pairK[2];
    s16 ownTableL[2];
    s16 tableM[2];
    s16 tableNStore[2];
    s16 tableOHeld[2];
    s16 oneTableP[2];
    s16 tableQHeld[2];
    s16 tableRHere[2];
    s16 blendKind;
    int blastMemory[30];
    FortUnit *blast;

    frameTable[0] = 4;
    frameTable[1] = 1;
    tableB[0] = 0;
    tableB[1] = 0;
    pairC[0] = 1;
    pairC[1] = 0;
    ownTableD[0] = 0;
    ownTableD[1] = 1;
    tableE[0] = 0;
    tableE[1] = 0;
    tableFUsed[0] = 2;
    tableFUsed[1] = 1;
    tableGRoom[0] = 4;
    tableGRoom[1] = 2;
    curTableH[0] = 2;
    curTableH[1] = 4;
    thisTableI[0] = 2;
    thisTableI[1] = 3;
    tableJ[0] = 4;
    tableJ[1] = 4;
    pairK[0] = 4;
    pairK[1] = 4;
    ownTableL[0] = 6;
    ownTableL[1] = 5;
    tableM[0] = 4;
    tableM[1] = 6;
    tableNStore[0] = 6;
    tableNStore[1] = 4;
    tableOHeld[0] = 3;
    tableOHeld[1] = 7;
    oneTableP[0] = 4;
    oneTableP[1] = 2;
    tableQHeld[0] = 7;
    tableQHeld[1] = 4;
    tableRHere[0] = 1;
    tableRHere[1] = 7;
    if (explosion->frame >= 64) {
        explosion->frame = 255;
        explosion->frameTime = 0;
    } else if (explosion->frame <= 10) {
        if (!explosion->frameTime) {
            explosion->frame++;
            explosion->frameTime = frameTable[explosion->frame * 3 + 1] - 1;
            explosion->cell = tableB[explosion->frame * 3];
            fortBlastPictures[index].paletteX = 832;
            fortBlastPictures[index].paletteY = 241;
            fortBlastPictures[index].palette = 0;
        } else {
            explosion->frameTime--;
        }
        blendKind = frameTable[explosion->frame * 3];
        if (!blendKind) {
            fortBlastPictures[index].isBlended = 0;
        }
        fortBlastPictures[index].sheet = 0;
        if (blendKind == 1) {
            fortBlastPictures[index].isBlended = 1;
            fortBlastPictures[index].unusedValue = 0;
            fortBlastPictures[index].blendMode = 1;
            fortBlastPictures[index].sheet = 9;
        }
        if (blendKind == 4) {
            fortBlastPictures[index].isBlended = 1;
            fortBlastPictures[index].unusedValue = 0;
            fortBlastPictures[index].blendMode = 3;
            fortBlastPictures[index].sheet = 10;
        }
        fortBlastPictures[index].sourceX = (explosion->cell & 3) * 64;
        fortBlastPictures[index].sourceY = (explosion->cell & 4) * 8 + 64;
        fortBlastPictures[index].screenX = explosion->x + 384 - drawnFortViewX - 160;
        fortBlastPictures[index].screenY = explosion->y + 616 - drawnFortViewY - 110;
        fortBlastPictures[index].width = 64;
        fortBlastPictures[index].height = 32;
        pictureUsed = AddTexturedRect(fortBlastPictures[index].screenX * condorScale + condorOriginX, fortBlastPictures[index].screenY * condorScale + condorOriginY + condorTopMargin, fortBlastPictures[index].width * condorScale, fortBlastPictures[index].height * condorScale, fortBlastPictures[index].sourceX, fortBlastPictures[index].sourceY, fortBlastPictures[index].width, fortBlastPictures[index].height, fortBlastPictures[index].palette, 0x3e4ccccd, 0x3f000000, fortSheets[fortBlastPictures[index].sheet].graphic);
        if (fortBlastPictures[index].blendMode == 3) {
            for (blendKind = 0; blendKind < 4; blendKind++) {
                *(u8 *)((char *)pictureUsed + blendKind * 4 + 94) = 32;
                *(u8 *)((char *)pictureUsed + blendKind * 4 + 93) = 32;
                *(u8 *)((char *)pictureUsed + blendKind * 4 + 92) = 32;
                *(u8 *)((char *)pictureUsed + blendKind * 4 + 95) = 255;
            }
        }
        fortSheets[fortBlastPictures[index].sheet].isUsed = 1;
    } else {
        explosion->frame++;
    }
    if (explosion->frame == 10) {
        blast = (FortUnit *)blastMemory;
        blast->x = explosion->x + 256;
        blast->y = explosion->y + 528;
        blast->depth = explosion->depth;
        blast->width = 32;
        blast->height = 32;
        blast->attack = explosion->attack;
        blast->attackKind = explosion->attackKind;
        HitFortEnemies(blast);
    }
}

/* WHAT IT DOES: Moves on the shots, the mines and the figures of the blows.
 * HOW: Does so only while the battle runs. Each has a waiting time between two moves, which the
 *      speed of the battle does not change.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006056E9 ff7 UpdateFortShots */
void UpdateFortShots(void)
{
    s16 slot;
    FortUnit *shot;

    if (fortCursorMode <= 1 && (!fortPaused && fortState != 7)) {
        shot = (FortUnit *)fortShotUnits;
        for (slot = 40; slot < 70; slot++) {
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
            *(int *)&shot += 120;
        }
    }
}

/* WHAT IT DOES: Moves a shot by one turn and lets it hit.
 * HOW: Poses 0 and 1 are stones that roll and hit whatever they touch until their time is over.
 *      Poses 2 and 3 fly in an arc: their speed downwards grows by 20 in each turn, and they
 *      burst when they are down at their goal. Poses 4 and 5 are arrows with three steps in a
 *      turn; they hit one unit and vanish a moment later. The shots of kind 4 hit enemies,
 *      those of others the units of the player.
 * Entry: the shot.
 * Exit: nothing. */
/* @implements 0x006057AF ff7 MoveFortShot */
void MoveFortShot(FortUnit *shot)
{
    s16 landed;
    s16 fallStep;

    StepFortUnit(shot);
    switch (shot->pose) {
    case 0:
    case 1:
        shot->pitch += 128;
        HitFortEnemies(shot);
        break;
    case 2:
    case 3:
        shot->pitch += 512;
        fallStep = shot->priceOrFallSpeed >> 8;
        shot->viewY += fallStep;
        shot->priceOrFallSpeed += 20;
        break;
    case 4:
    case 5:
        StepFortUnit(shot);
        StepFortUnit(shot);
        shot->pitch = 512;
        if (shot->health > 3) {
            if (shot->attackKind == 4) {
                fallStep = HitFortEnemies(shot);
            } else {
                fallStep = HitFortAlly(shot);
            }
            if (fallStep) {
                shot->health = 2;
            }
        }
        shot->health--;
        if (!shot->health) {
            shot->flags = 0;
        }
    }
    switch (shot->pose) {
    case 0:
    case 1:
        shot->health--;
        if (!shot->health) {
            shot->flags = 0;
            shot->fadeTime = 0;
            PlayFortSound(0, 2);
        }
        break;
    case 2:
    case 3:
        landed = 0;
        if (shot->targetY < shot->viewY + 512) {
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
            fallStep = StartFortExplosion(shot);
        }
    }
}

/* WHAT IT DOES: Hits a unit of the player with the arrow of an enemy.
 * HOW: Takes the first one it touches that is not already shaken by a hit. The unit stands
 *      still for 40 frames.
 * Entry: the shot.
 * Exit: 1 when it has hit, else 0. */
/* @implements 0x00605A11 ff7 HitFortAlly */
s16 HitFortAlly(FortUnit *shot)
{
    s16 index;
    FortUnit *victim;

    index = FindFortUnitsNear(shot, 0, 20);
    if (foundFortUnitCount) {
        for (index = 0; index < foundFortUnitCount; index++) {
            victim = foundFortUnits[index].unit;
            if (!(victim->flags & 0x10)) {
                victim->flags = victim->flags | 0x10;
                if (!victim->stunTime) {
                    victim->stunTime = 40;
                }
                victim->waitTime = 0;
                victim->hitValue = GetFortDamage(shot, victim);
                HurtFortUnit(victim);
                return 1;
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Starts an explosion at the place of a shot or a mine.
 * HOW: Takes the first free one of 8 places and hands over the place, the strength and the
 *      kind.
 * Entry: the shot or the mine.
 * Exit: 1, or 0 when all places are in use. */
/* @implements 0x00605ADE ff7 StartFortExplosion */
s16 StartFortExplosion(FortUnit *source)
{
    s16 index;
    FortExplosion *blast;

    blast = (FortExplosion *)&fortExplosions[0].x;
    for (index = 0; index < 8; index++) {
        if (blast->frame == 255) {
            RestartFortSoundAt(15, 2, source->x);
            fortExplosions[index].frame = 0;
            fortExplosions[index].x = source->viewX;
            fortExplosions[index].y = source->viewY;
            fortExplosions[index].depth = source->viewZ;
            fortExplosions[index].attack = source->attack;
            fortExplosions[index].attackKind = source->attackKind;
            return 1;
        }
        *(int *)&blast += 16;
    }
    return 0;
}

/* WHAT IT DOES: Moves on a mine or the figure that belongs to a blow.
 * HOW: The figure vanishes when the unit it belongs to is not striking any more or fades. A
 *      mine bursts when an enemy touches it; the worker that laid it can then lay another. Both
 *      go when their animation is at its end.
 * Entry: the mine or the figure.
 * Exit: nothing. */
/* @implements 0x00605BC1 ff7 UpdateFortEffect */
void UpdateFortEffect(FortUnit *effect)
{
    FortUnit *owner;
    s16 touchedSlot;
    FortUnit *worker;

    if (effect->action == 7) {
        owner = &fortUnits[effect->attackKind];
        if (owner->fadeTime) {
            effect->flags = 0;
        }
        if (owner->action != 2) {
            effect->flags = 0;
        }
    }
    if (effect->kind == 11) {
        touchedSlot = FindFortUnitsNear(effect, 20, 40);
        if (touchedSlot != -1) {
            effect->flags = 0;
            effect->fadeTime = 0;
            touchedSlot = StartFortExplosion(effect);
            worker = &fortUnits[effect->opponent];
            if (worker->flags && worker->kind == 13) {
                worker->routeStep = worker->routeStep & 0x7f;
            }
        }
    }
    AnimateFortUnit(effect);
    if (effect->poseTime == 255) {
        effect->flags = 0;
        effect->fadeTime = 0;
    }
}

/* WHAT IT DOES: Works out the way that leads in an angle for a given length.
 * HOW: Uses sine and cosine of the angle in its quarter. An angle of 0 leads down the map and
 *      1024 to the left. The result goes to the globals that hold the step in other places.
 * Entry: the angle, 4096 for a full turn, and the length.
 * Exit: nothing; fortStepX and fortStepY hold the way. */
/* @implements 0x00605CC9 ff7 SetFortWayFromAngle */
void SetFortWayFromAngle(s16 angle, s16 length)
{
    int sinePart;
    int thisCosinePart;

    sinePart = PsxSin(angle & 0x3ff) * length >> 12;
    thisCosinePart = PsxCos(angle & 0x3ff) * length >> 12;
    switch (angle & 0xc00) {
    case 0:
        fortStepX = -sinePart;
        fortStepY = thisCosinePart;
        break;
    case 0x400:
        fortStepX = -thisCosinePart;
        fortStepY = -sinePart;
        break;
    case 0x800:
        fortStepX = sinePart;
        fortStepY = -thisCosinePart;
        break;
    case 0xc00:
        fortStepX = thisCosinePart;
        fortStepY = sinePart;
        break;
    default:
        fortStepX = sinePart;
        fortStepY = thisCosinePart;
    }
}

/* WHAT IT DOES: Makes the shot of a unit.
 * HOW: Takes a free slot from 40 to 68 and gives the shot the place, depth, angle and strength
 *      of the unit. It then gets its form by the kind of the unit, and its goal: for shots that
 *      fly in an arc the range of the unit, for all others a point 100 away. A shot that flies
 *      in an arc starts upwards with a speed that suits its way.
 * Entry: the unit that shoots, and the kind of the shot. 0 and 1 stand for the two stones
 *        beside the first one of a unit that throws three; there the first stone is given
 *        instead of the unit.
 * Exit: the slot of the shot, or 0xFFFF when none is free. */
/* @implements 0x00605DB3 ff7 CreateFortShot */
u16 CreateFortShot(FortShotUnit *shooter, s16 shotKind)
{
    s16 place[4];
    s16 theWayLength;
    u16 slot;
    s16 speedSum;
    s16 kindUsed;
    FortUnit *shot;

    slot = FindFreeFortSlot(40, 69);
    if (slot != 0xffff) {
        if (shotKind <= 1) {
            kindUsed = 24;
        } else {
            kindUsed = shotKind;
        }
        shot = &fortUnits[slot];
        newFortUnit->kind = kindUsed;
        newFortUnit->arrivalTime = 0;
        newFortUnit->route = 0;
        newFortUnit->cellY = 0;
        newFortUnit->cellX = 0;
        place[0] = newFortUnit->cellX;
        place[1] = newFortUnit->cellY;
        CreateFortUnit(shot, newFortUnit, slot, (FortStartPlace *)place);
        shot->x = shooter->x;
        shot->y = shooter->y;
        shot->depth = shooter->depth;
        shot->viewX = shooter->viewX;
        shot->viewY = shooter->viewY;
        shot->viewZ = shooter->viewZ;
        shot->facing = shooter->facing;
        shot->depth -= 20;
        shot->viewZ -= 20;
        shot->attack = shooter->attack;
        shot->waitTime = 1;
        shot->moveDelay = 1;
        shot->attackKind = shooter->kind;
        if (shotKind <= 24) {
            if (shotKind <= 1) {
                shot->pose = shotKind;
                shot->health = shooter->health;
                shot->attackKind = shooter->attackKind;
            } else {
                shot->health = shooter->range;
            }
            SetFortShotForm((FortShooterKind *)shooter, (FortShotUnit *)shot);
            NextFortAnimationStep(shot);
        }
        shot->fullHealth = shot->health;
        switch (shot->pose) {
        case 2:
        case 3:
            SetFortWayFromAngle(shot->facing, shooter->range);
            break;
        default:
            SetFortWayFromAngle(shot->facing, 100);
        }
        shot->targetX = shot->x + fortStepX;
        shot->targetY = shot->y + fortStepY;
        SetFortStep(shot->x, shot->y, shot->targetX, shot->targetY);
        shot->stepX = fortStepX;
        shot->stepY = fortStepY;
        switch (shot->pose) {
        case 2:
        case 3:
            if (shot->stepX == 256) {
                theWayLength = shot->x - shot->targetX;
            } else {
                theWayLength = shot->y - shot->targetY;
            }
            if (theWayLength < 0) {
                theWayLength = -theWayLength;
            }
            speedSum = 0;
            for (kindUsed = 0; kindUsed < theWayLength / 2; kindUsed++) {
                speedSum += 20;
            }
            shot->priceOrFallSpeed = -speedSum + theWayLength * 2;
        }
        return slot;
    }
    return 0xffff;
}

/* WHAT IT DOES: Gives a shot its form, its starting height and its sound by the kind of the
 *      unit that shoots.
 * HOW: Kinds 4 and 19 shoot arrows, 5 a stone, 6 three stones, of which it makes the other two
 *      here, 7 a large stone and 8 fire. Kind 24 is the first of three stones; its two
 *      neighbours start 16 to the left and to the right.
 * Entry: the unit that shoots and the shot.
 * Exit: nothing. */
/* @implements 0x0060610D ff7 SetFortShotForm */
void SetFortShotForm(FortShooterKind *shooter, FortShotUnit *shot)
{
    switch (shooter->kind) {
    case 4:
    case 19:
        shot->pose = 4;
        shot->y -= 16;
        shot->viewY -= 16;
        shot->height = 2;
        shot->width = 2;
        RestartFortSoundAt(228, 3, shot->x);
        break;
    case 5:
        shot->pose = 0;
        PlayFortSoundAt(243, 2, shot->x);
        break;
    case 6:
        shot->pose = 0;
        CreateFortShot(shot, 0);
        CreateFortShot(shot, 1);
        PlayFortSoundAt(230, 2, shot->x);
        break;
    case 7:
        shot->pose = 2;
        shot->y -= 40;
        shot->viewY -= 40;
        PlayFortSoundAt(231, 2, shot->x);
        break;
    case 8:
        shot->pose = 3;
        shot->y -= 40;
        shot->viewY -= 40;
        PlayFortSoundAt(231, 2, shot->x);
        break;
    case 24:
        if (!shot->pose) {
            shot->x -= 16;
            shot->viewX -= 16;
        } else {
            shot->x += 16;
            shot->viewX += 16;
        }
        shot->pose = 0;
    }
}

/* WHAT IT DOES: Puts the three markers of the chosen unit out of sight.
 * HOW: Moves them 1024 to the right.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060631A ff7 HideFortMarkers */
void HideFortMarkers(void)
{
    FortUnit *marker;

    marker = (FortUnit *)fortArrowMarker;
    marker->viewX = 0x400;
    marker->x = 0x400;
    marker->pitch = 0;
    marker->yaw = 0;
    marker->roll = 0;
    marker = (FortUnit *)fortAreaMarker;
    marker->viewX = 0x400;
    marker->x = 0x400;
    marker->pitch = 0;
    marker->yaw = 0;
    marker->roll = 0;
    marker = (FortUnit *)fortLandingMarker;
    marker->viewX = 0x400;
    marker->x = 0x400;
    marker->pitch = 0;
    marker->yaw = 0;
    marker->roll = 0;
}

/* WHAT IT DOES: Puts the markers to the chosen unit.
 * HOW: The arrow stands over the unit at a height that belongs to its kind. While a unit is
 *      aimed, the area it reaches is shown as well: for units that throw stones an area that
 *      starts at the unit and turns with it, 100/75 as large for the one with three stones, and
 *      for all others the place where the shot comes down, twice as wide for fire. With no unit
 *      chosen all markers are hidden.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006063BE ff7 PlaceFortMarkers */
void PlaceFortMarkers(void)
{
    FortUnit *unit;
    FortUnit *theMarker;

    if (chosenFortUnit != -1) {
        theMarker = (FortUnit *)fortArrowMarker;
        unit = &fortUnits[chosenFortUnit];
        theMarker->x = unit->x;
        theMarker->y = unit->y;
        theMarker->depth = unit->depth;
        theMarker->viewX = unit->viewX;
        theMarker->viewY = unit->viewY;
        theMarker->viewZ = unit->viewZ;
        theMarker->facing = *(s16 *)&unit->facing;
        theMarker->depth -= 10;
        theMarker->viewZ -= 10;
        theMarker->viewY -= fortArrowHeights[unit->kind];
        theMarker->pitch = 0;
        theMarker->yaw = 0;
        theMarker->roll = *(s16 *)&theMarker->facing;
        theMarker->drawnFacing = 0;
        if (!fortState) {
            SetFortWayFromAngle(*(s16 *)&theMarker->facing, 100);
            theMarker->targetX = theMarker->x + fortStepX;
            theMarker->targetY = theMarker->y + fortStepY;
            SetFortStep(theMarker->x, theMarker->y, theMarker->targetX, theMarker->targetY);
            theMarker->stepX = fortStepX;
            theMarker->stepY = fortStepY;
        }
    } else {
        HideFortMarkers();
    }
    if (fortState == 8 || fortState == 16) {
        unit = &fortUnits[chosenFortUnit];
        switch (unit->kind) {
        case 5:
            theMarker = (FortUnit *)fortAreaMarker;
            theMarker->pose = 0;
            DoNothingForFortMarker((int)theMarker, 1);
            theMarker->scaleZ = fortCameraDistance / fortModelDivisor;
            break;
        case 6:
            theMarker = (FortUnit *)fortAreaMarker;
            theMarker->pose = 0;
            DoNothingForFortMarker((int)theMarker, 1);
            theMarker->scaleZ = fortCameraDistance / fortModelDivisor * 100 / 75;
            break;
        case 7:
            theMarker = (FortUnit *)fortLandingMarker;
            theMarker->pose = 1;
            DoNothingForFortMarker((int)theMarker, 2);
            break;
        default:
            theMarker = (FortUnit *)fortLandingMarker;
            theMarker->pose = 1;
            DoNothingForFortMarker((int)theMarker, 2);
        }
        theMarker->x = unit->x;
        theMarker->y = unit->y;
        theMarker->depth = unit->depth;
        theMarker->viewX = unit->viewX;
        theMarker->viewY = unit->viewY;
        theMarker->viewZ = unit->viewZ;
        theMarker->facing = *(s16 *)&unit->facing;
        theMarker->depth -= 10;
        theMarker->viewZ -= 10;
        theMarker->pitch = 0x400;
        theMarker->yaw = 0;
        theMarker->roll = 0;
        theMarker->drawnFacing = 0;
        if (((int)theMarker - (int)&fortUnits[0].flags) / 120 == 68) {
            theMarker->yaw = *(s16 *)&unit->facing;
        } else {
            SetFortWayFromAngle(unit->drawnFacing, fortAimRange);
            theMarker->viewX = unit->viewX + fortStepX;
            theMarker->viewY = unit->viewY + fortStepY + (-40);
            if (unit->kind == 8) {
                theMarker->scaleX = fortCameraDistance / fortModelDivisor * 2;
            } else {
                theMarker->scaleX = fortCameraDistance / fortModelDivisor;
            }
        }
    }
}

/* WHAT IT DOES: Makes the three markers of the chosen unit and hides them.
 * HOW: The arrow has kind 26 and slot 69; the two areas have kind 27 with the poses 0 and 1 and
 *      the slots 68 and 67.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006067AE ff7 CreateFortMarkers */
void CreateFortMarkers(void)
{
    s16 thePlace[2];
    s16 zero;
    FortUnit *marker;

    newFortUnit->arrivalTime = 0;
    newFortUnit->route = 0;
    newFortUnit->cellY = 0;
    newFortUnit->cellX = 0;
    zero = 0;
    thePlace[1] = zero;
    thePlace[0] = thePlace[1];
    marker = (FortUnit *)fortArrowMarker;
    newFortUnit->kind = 26;
    CreateFortUnit(marker, newFortUnit, 69, (FortStartPlace *)thePlace);
    marker = (FortUnit *)fortAreaMarker;
    newFortUnit->kind = 27;
    CreateFortUnit(marker, newFortUnit, 68, (FortStartPlace *)thePlace);
    marker->pose = 0;
    DoNothingForFortMarker((int)marker, 1);
    marker = (FortUnit *)fortLandingMarker;
    newFortUnit->kind = 27;
    CreateFortUnit(marker, newFortUnit, 67, (FortStartPlace *)thePlace);
    marker->pose = 1;
    DoNothingForFortMarker((int)marker, 2);
    HideFortMarkers();
}

/* WHAT IT DOES: Makes a mine or a figure for a blow at the place of a unit.
 * HOW: Takes a free slot from 40 to 68 and copies place, depth and angle of the unit.
 * Entry: the unit and the kind of the figure.
 * Exit: the slot, or 0xFFFF when none is free. */
/* @implements 0x0060689D ff7 CreateFortEffect */
u16 CreateFortEffect(FortUnit *unit, s16 effectKind)
{
    s16 place[4];
    u16 slot;
    FortUnit *oneEffect;

    slot = FindFreeFortSlot(40, 69);
    if (slot != 0xffff) {
        oneEffect = &fortUnits[slot];
        newFortUnit->kind = effectKind;
        newFortUnit->arrivalTime = 0;
        newFortUnit->route = 0;
        newFortUnit->cellY = 0;
        newFortUnit->cellX = 0;
        place[0] = newFortUnit->cellX;
        place[1] = newFortUnit->cellY;
        CreateFortUnit(oneEffect, newFortUnit, slot, (FortStartPlace *)place);
        oneEffect->x = unit->x;
        oneEffect->y = unit->y;
        oneEffect->depth = unit->depth;
        oneEffect->viewX = unit->viewX;
        oneEffect->viewY = unit->viewY;
        oneEffect->viewZ = unit->viewZ;
        oneEffect->facing = unit->facing;
        return slot;
    }
    return 0xffff;
}
