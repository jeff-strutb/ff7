#include "game.h"

/* WHAT IT DOES: Gets the record for the sound commands of the fort battle ready.
 * HOW: Sets the pointer to it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB270 ff7 InitFortSound */
void InitFortSound(void)
{
    fortSoundCommand = (FortSoundCommand *)fortSoundRecord;
}

/* WHAT IT DOES: Gives the number of the music for a part of the fort battle.
 * HOW: 10, the victory, is music 59; 11 and 12, the two defeats, are 10 and 7; 20 is 54;
 *      anything else is 80.
 * Entry: the part.
 * Exit: the number of the music. */
/* @implements 0x005FB27F ff7 GetFortMusicNumber */
int GetFortMusicNumber(s16 part)
{
    int unused[2];

    switch (part) {
    case 10:
        return 59;
        break;
    case 11:
        return 10;
        break;
    case 12:
        return 7;
        break;
    case 20:
        return 54;
        break;
    default:
        return 80;
    }
}

/* WHAT IT DOES: Stops the music.
 * HOW: Runs the sound command 240.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB2F1 ff7 StopFortMusic */
void StopFortMusic(void)
{
    fortSoundCommand->command = 240;
    RunSoundCommand(fortSoundCommand->command, fortSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Starts a piece of music by its number.
 * HOW: Runs the sound command 16. Nothing calls it.
 * Entry: the number of the music.
 * Exit: nothing. */
/* @implements 0x005FB329 ff7 PlayFortMusicNumber */
void PlayFortMusicNumber(s16 musicNumber)
{
    fortSoundCommand->command = 16;
    fortSoundCommand->firstValue = musicNumber;
    RunSoundCommand(fortSoundCommand->command, fortSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Starts the music for a part of the fort battle.
 * HOW: Looks the number up and runs the sound command 16.
 * Entry: the part.
 * Exit: nothing. */
/* @implements 0x005FB36E ff7 PlayFortMusic */
void PlayFortMusic(s16 part)
{
    int musicNumber;

    musicNumber = GetFortMusicNumber(part);
    fortSoundCommand->command = 16;
    fortSoundCommand->firstValue = musicNumber;
    RunSoundCommand(fortSoundCommand->command, fortSoundCommand->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Plays a sound effect on one of the channels.
 * HOW: Runs the sound command 39 plus the channel with the sound in the middle. Effect 0
 *      silences the channel.
 * Entry: the number of the effect and the channel, 1 to 4.
 * Exit: nothing. */
/* @implements 0x005FB3C6 ff7 PlayFortSound */
void PlayFortSound(s16 effect, s16 channel)
{
    fortSoundCommand->command = channel + 39;
    fortSoundCommand->firstValue = 64;
    fortSoundCommand->secondValue = effect;
    RunSoundCommand(fortSoundCommand->command, fortSoundCommand->firstValue, fortSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Stops a channel and plays a sound effect on it.
 * HOW: Plays effect 0 first. Nothing calls it.
 * Entry: the number of the effect and the channel.
 * Exit: nothing. */
/* @implements 0x005FB426 ff7 RestartFortSound */
void RestartFortSound(s16 effect, s16 channel)
{
    PlayFortSound(0, channel);
    PlayFortSound(effect, channel);
}

/* WHAT IT DOES: Plays a sound effect with the balance that suits a place on the map.
 * HOW: Runs the sound command 39 plus the channel. The balance is a quarter of the place from
 *      the left, of which only 0 to 511 count.
 * Entry: the number of the effect, the channel and the place on the map from the left.
 * Exit: nothing. */
/* @implements 0x005FB44C ff7 PlayFortSoundAt */
void PlayFortSoundAt(s16 effect, s16 channel, s16 mapX)
{
    fortSoundCommand->command = channel + 39;
    fortSoundCommand->firstValue = (mapX & 0x1ff) >> 2;
    fortSoundCommand->secondValue = effect;
    RunSoundCommand(fortSoundCommand->command, fortSoundCommand->firstValue, fortSoundCommand->secondValue, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Stops a channel and plays a sound effect on it that suits a place on the map.
 * HOW: Plays effect 0 first.
 * Entry: the number of the effect, the channel and the place on the map from the left.
 * Exit: nothing. */
/* @implements 0x005FB4B4 ff7 RestartFortSoundAt */
void RestartFortSoundAt(s16 effect, s16 channel, s16 mapX)
{
    PlayFortSound(0, channel);
    PlayFortSoundAt(effect, channel, mapX);
}

/* WHAT IT DOES: Loads the sound effects of the fort battle.
 * HOW: Loads the 14 effects of a list.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB4DF ff7 LoadFortSounds */
void LoadFortSounds(void)
{
    u16 entry;

    for (entry = 0; entry < 14; entry++) {
        LoadSoundEffect(fortSoundList[entry], 0);
    }
}

/* WHAT IT DOES: Frees the sound effects of the fort battle.
 * HOW: Frees the 14 effects of the list for all channels.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB526 ff7 UnloadFortSounds */
void UnloadFortSounds(void)
{
    u16 entry;

    for (entry = 0; entry < 14; entry++) {
        UnloadSoundEffect(fortSoundList[entry], 15);
    }
}

/* WHAT IT DOES: Moves a unit of the opened list on towards its place.
 * HOW: Does eight steps. In each it adds the step to the place in both directions, with
 *      fractions of 1/256, until the place is reached; then the step becomes 0.
 * Entry: the entry of the list.
 * Exit: nothing; the place and the steps of the entry are changed. */
/* @implements 0x005FB56D ff7 MoveFortListEntry */
void MoveFortListEntry(FortListEntry *entry)
{
    u16 pass;
    u16 sum;

    for (pass = 0; pass < 8; pass++) {
        if (entry->viewX == entry->targetX) {
            entry->stepX = 0;
        } else {
            sum = entry->fractionX & 0xff;
            sum += entry->stepX;
            entry->fractionX = sum;
            sum = sum >> 8;
            if (sum) {
                if (sum >= 128) {
                    sum |= 0xff00;
                }
                entry->viewX += sum;
            }
        }
        if (entry->viewY == entry->targetY) {
            entry->stepY = 0;
        } else {
            sum = entry->fractionY & 0xff;
            sum += entry->stepY;
            entry->fractionY = sum;
            sum = sum >> 8;
            if (sum) {
                if (sum >= 128) {
                    sum |= 0xff00;
                }
                entry->viewY += sum;
            }
        }
    }
}

/* WHAT IT DOES: Is called in the state in which the list of units is open and does nothing.
 * HOW: The body is empty; the list runs in a loop of its own.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB6BF ff7 WaitInFortList */
void WaitInFortList(void)
{
}

/* WHAT IT DOES: Runs one frame of the list of units that stand at one place.
 * HOW: The steps are kept in fortPaused. In 1 the units move apart into rows. In 2 the player
 *      goes left or right through them and chooses or goes back. In 3 the units move back to
 *      where they stood. Then the choice is taken over: as the unit for an order, which opens
 *      the menu of orders, or as the target of an order.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FB6C4 ff7 UpdateFortUnitList */
void UpdateFortUnitList(void)
{
    s16 stillMoving;
    s16 index;
    FortListEntry *entry;
    FortListUnit *unit;

    switch (fortPaused) {
    case 1:
        entry = (FortListEntry *)fortUnitList;
        stillMoving = fortListCount;
        for (index = 0; index < fortListCount; index++) {
            if (!(entry->stepX | entry->stepY)) {
                stillMoving--;
            } else {
                MoveFortListEntry(entry);
                unit = (FortListUnit *)entry->unit;
                unit->viewX = entry->viewX;
                unit->viewY = entry->viewY;
            }
            entry++;
        }
        if (!stillMoving) {
            fortPaused = 2;
        }
        break;
    case 2:
        if (fortButtonsRepeated & 0x2000) {
            PlayFortSound(1, 4);
            fortListChoice++;
            if (fortListChoice >= fortListCount) {
                fortListChoice = 0;
            }
            entry = (FortListEntry *)(fortListChoice * 44 + (int)fortUnitList);
            chosenFortUnit = (entry->unit - (int)&fortUnits[0].flags) / 120;
            SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
            UpdateFortUnitHealth();
        }
        if (fortButtonsRepeated & 0x8000) {
            PlayFortSound(1, 4);
            fortListChoice--;
            if (fortListChoice < 0) {
                fortListChoice = fortListCount - 1;
            }
            entry = (FortListEntry *)(fortListChoice * 44 + (int)fortUnitList);
            chosenFortUnit = (entry->unit - (int)&fortUnits[0].flags) / 120;
            SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
            UpdateFortUnitHealth();
        }
        if (fortButtonsPressed & 0x60) {
            if (fortButtonsPressed & 0x20) {
                fortListAnswer = 1;
                PlayFortSound(1, 4);
            } else {
                fortListAnswer = 2;
                PlayFortSound(4, 4);
            }
            entry = (FortListEntry *)fortUnitList;
            for (index = 0; index < fortListCount; index++) {
                unit = (FortListUnit *)entry->unit;
                SetFortStep(unit->viewX, unit->viewY, entry->homeX, entry->homeY);
                entry->stepX = fortStepX;
                entry->stepY = fortStepY;
                entry->fractionY = 0;
                entry->fractionX = 0;
                entry->targetX = entry->homeX;
                entry->targetY = entry->homeY;
                entry->targetZ = entry->homeZ;
                unit->viewZ = entry->homeZ;
                entry++;
            }
            fortPaused = 3;
        } else {
            entry = (FortListEntry *)fortUnitList;
            for (index = 0; index < fortListCount; index++) {
                unit = (FortListUnit *)entry->unit;
                entry++;
            }
        }
        break;
    case 3:
        entry = (FortListEntry *)fortUnitList;
        stillMoving = fortListCount;
        for (index = 0; index < fortListCount; index++) {
            if (!(entry->stepX | entry->stepY)) {
                stillMoving--;
            } else {
                MoveFortListEntry(entry);
                unit = (FortListUnit *)entry->unit;
                unit->viewX = entry->viewX;
                unit->viewY = entry->viewY;
            }
            entry++;
        }
        if (!stillMoving) {
            entry = (FortListEntry *)fortUnitList;
            for (index = 0; index < fortListCount; index++) {
                unit = (FortListUnit *)entry->unit;
                unit->viewX = entry->homeX;
                unit->viewY = entry->homeY;
                unit->viewZ = entry->homeZ;
                unit->yaw = entry->keptYaw;
                unit->facing = entry->keptFacing;
                entry++;
            }
            if (fortListAnswer == 1) {
                chosenFortUnit = fortListSlots[fortListChoice].slot;
            } else {
                chosenFortUnit = fortKeptUnit;
            }
            SetFortUnitTitle(fortUnits[chosenFortUnit].kind, chosenFortUnit);
            UpdateFortUnitHealth();
            fortState = 0;
            fortPaused = 0;
            if (fortCursorMode == 1) {
                if (fortListAnswer == 1) {
                    if (fortUnits[chosenFortUnit].kind < 16) {
                        OpenFortOrders();
                    } else {
                        BrightenFort();
                    }
                } else {
                    BrightenFort();
                }
            }
            if (fortCursorMode == 3) {
                if (fortListAnswer == 1) {
                    fortTargetUnit = chosenFortUnit;
                }
                chosenFortUnit = fortKeptUnit;
            }
            fortListClosed++;
        }
    }
}

/* WHAT IT DOES: Waits while the help is shown and ends it.
 * HOW: The button that opened the help closes it as well. The view goes back to where it was.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FBC4F ff7 RunFortHelp */
void RunFortHelp(void)
{
    fortPaused = 1;
    if (IsFortHelpPressed()) {
        PlayFortSound(1, 4);
        fortViewX = fortKeptViewX;
        fortViewY = fortKeptViewY;
        fortState = 0;
        fortPaused = 0;
    }
}

/* WHAT IT DOES: Does the steps of one blow of a unit against another.
 * HOW: Step 1 starts the animation of the blow, its sound and a figure that belongs to it. Step
 *      2 waits for its end. Step 3 shows the damage and starts the animation of the unit that
 *      is hit, unless that one is striking or being hit already. Step 4 waits for that. Step 5
 *      takes the damage from the health, and when none is left the unit begins to fade and its
 *      side has one unit less. When an enemy falls, a notice tells of it. The damage is worked
 *      out twice, for the number and for the health.
 * Entry: the slot of the unit that strikes and of the unit that is hit.
 * Exit: 0 while it goes on, 1 when it is done, 2 when the other unit falls. */
/* @implements 0x005FBC9F ff7 RunFortHit */
s16 RunFortHit(int attackerSlot, int victimSlot)
{
    s16 damage;
    FortUnit *victim;
    s16 stepOrHealth;
    s16 new_slot_word;
    s16 numberSlot;
    FortUnit *runningEffect;
    FortUnit *striker;
    s16 animationHeld;
    FortUnit *effectNow;

    striker = &fortUnits[attackerSlot];
    victim = &fortUnits[victimSlot];
    stepOrHealth = striker->hitStep;
    switch (stepOrHealth) {
    case 1:
        striker->action = 2;
        striker->actionFlags = striker->actionFlags | 2;
        animationHeld = StartFortAnimation(striker);
        striker->hitStep = 2;
        PlayFortHitSound(striker);
        striker->effectSlot = 255;
        new_slot_word = CreateFortEffect(striker, striker->kind);
        if (new_slot_word != -1) {
            striker->effectSlot = new_slot_word;
            effectNow = &fortUnits[new_slot_word];
            effectNow->action = 7;
            effectNow->moveDelay = 1;
            effectNow->waitTime = 1;
            effectNow->attackKind = attackerSlot;
            animationHeld = StartFortAnimation(effectNow);
            if (!animationHeld) {
                effectNow->flags = 0;
            }
        }
        break;
    case 2:
        if (striker->poseTime == 255) {
            striker->action = 0;
            animationHeld = StartFortAnimation(striker);
            striker->hitStep = 3;
            if (fortState == 5 && striker->effectSlot != 255) {
                runningEffect = &fortUnits[striker->effectSlot];
                runningEffect->flags = 0;
            }
        } else if (fortState == 5 && striker->effectSlot != 255) {
            runningEffect = &fortUnits[striker->effectSlot];
            if (runningEffect->flags) {
                AnimateFortUnit(runningEffect);
            }
        }
        break;
    case 3:
        numberSlot = FindFreeDamageNumber();
        if (numberSlot == 255) {
        } else {
            damageNumbers[numberSlot].frame = 1;
            damageNumbers[numberSlot].amount = GetFortDamage(striker, victim);
            damageNumbers[numberSlot].x = victim->x;
            damageNumbers[numberSlot].y = victim->y;
            SetDamageNumber(numberSlot, damageNumbers[numberSlot].amount);
        }
        victim->actionFlags = victim->actionFlags | 2;
        if (victim->action == 2 || victim->action == 3) {
            striker->hitStep = 5;
        } else {
            victim->action = 3;
            animationHeld = StartFortAnimation(victim);
            striker->hitStep = 4;
        }
        break;
    case 4:
        if (victim->poseTime == 255 || victim->action != 3) {
            if (victim->action != 2 && victim->action != 3) {
                victim->action = 0;
                animationHeld = StartFortAnimation(victim);
            }
            striker->hitStep = 5;
        }
        break;
    case 5:
        striker->hitStep = 0;
        striker->hitValue = 120;
        striker->action = 0;
        animationHeld = StartFortAnimation(striker);
        stepOrHealth = victim->health;
        damage = GetFortDamage(striker, victim);
        stepOrHealth -= damage;
        if (stepOrHealth < 0) {
            stepOrHealth = 0;
        }
        victim->health = stepOrHealth;
        if (chosenFortUnit != -1) {
            UpdateFortUnitHealth();
        }
        if (!stepOrHealth) {
            if (victim->kind >= 16) {
                if (chosenFortUnit == -1) {
                    chosenFortUnit = ((int)striker - (int)&fortUnits[0].flags) / 120;
                    UpdateFortUnitHealth();
                    chosenFortUnit = 0xffff;
                }
                ShowFortNotice(10, ((int)striker - (int)&fortUnits[0].flags) / 120);
            }
            if ((int)victim == striker->opponent * 120 + (int)&fortUnits[0].flags) {
                striker->opponent = 255;
                striker->targetY = 0;
                striker->targetX = 0;
                striker->stepY = 0;
                striker->stepX = 0;
                striker->actionFlags = striker->actionFlags & 0xfc;
            }
            if (!victim->fadeTime) {
                victim->fadeTime = 255;
                if (victim->kind < 16) {
                    fortAllyCount--;
                } else {
                    fortEnemyCount--;
                }
                UpdateFortUnitCounts();
            }
            return 2;
        }
        if (victim->action != 2 && victim->action != 3) {
            victim->action = 0;
            animationHeld = StartFortAnimation(victim);
        }
        return 1;
    }
    return 0;
}

/* WHAT IT DOES: Plays the sound of the blow of a unit.
 * HOW: Kinds 4, 12, 13, 17, 18 and 19 have sounds of their own, all others share one.
 * Entry: the unit that strikes.
 * Exit: nothing. */
/* @implements 0x005FC162 ff7 PlayFortHitSound */
void PlayFortHitSound(FortUnit *unit)
{
    switch (unit->kind) {
    case 19:
        RestartFortSoundAt(227, 3, unit->x);
        break;
    case 4:
        RestartFortSoundAt(228, 3, unit->x);
        break;
    case 12:
    case 13:
    case 18:
        RestartFortSoundAt(225, 3, unit->x);
        break;
    case 17:
        RestartFortSoundAt(232, 3, unit->x);
        break;
    default:
        RestartFortSoundAt(226, 3, unit->x);
    }
}

/* WHAT IT DOES: Ends the showing of a fight and gives the control back to the player.
 * HOW: Clears the steps of both units and lets the battle go on. Unless the notice was left
 *      with the other button, the menu of orders opens for the unit that fought, when it still
 *      stands and is one that fights. Else the player chooses a unit again.
 * Entry: the slots of the two units.
 * Exit: nothing. */
/* @implements 0x005FC23A ff7 EndFortFight */
void EndFortFight(int firstSlot, int secondSlot)
{
    fortState = 0;
    fortPaused = 0;
    fortUnits[firstSlot].hitStep = 0;
    fortUnits[secondSlot].hitStep = 0;
    if (!fortSkipFight) {
        chosenFortUnit = fortFightUnit;
        if (fortUnits[chosenFortUnit].flags && !fortUnits[chosenFortUnit].fadeTime) {
            fortCursorMoved = 0;
            if (CanFortUnitFight(&fortUnits[fortFightUnit])) {
                OpenFortOrders();
            } else {
                BrightenFort();
            }
        } else {
            BrightenFort();
        }
    } else {
        fortCursorMode = 1;
        chosenFortUnit = 0xffff;
        BrightenFort();
    }
    fortSkipFight = 0;
}

/* WHAT IT DOES: Starts the gliding of the cursor from one place to another.
 * HOW: It begins with one step in a frame and may reach 16.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FC30F ff7 StartFortCursorGlide */
void StartFortCursorGlide(void)
{
    glideSpeed = 1;
    glideTopSpeed = 16;
}

/* WHAT IT DOES: Moves the gliding cursor on by one step.
 * HOW: Adds the step in both directions, with fractions of 1/256. Each time a whole place is
 *      reached the cursor moves that way and the way that is left gets one shorter. When
 *      nothing is left in both directions the state becomes 0.
 * Entry: nothing.
 * Exit: nothing; the state is 0 at the end. */
/* @implements 0x005FC326 ff7 StepFortCursorGlide */
void StepFortCursorGlide(void)
{
    glideDirections = 0;
    glideSumX += glideStepX;
    glideSumY += glideStepY;
    if (!glideStepX) {
        glideLeftX = 0;
    } else if (glideSumX & 0xff00) {
        if (glideGoesLeft) {
            glideDirections |= 0x8000;
        } else {
            glideDirections |= 0x2000;
        }
        if (glideLeftX) {
            glideLeftX--;
        } else {
            glideSumX = 0;
            glideStepX = glideSumX;
        }
    }
    if (!glideStepY) {
        glideLeftY = 0;
    } else if (glideSumY & 0xff00) {
        if (glideGoesUp) {
            glideDirections |= 0x1000;
        } else {
            glideDirections |= 0x4000;
        }
        if (glideLeftY) {
            glideLeftY--;
        } else {
            glideSumY = 0;
            glideStepY = glideSumY;
        }
    }
    glideSumX &= 0xff;
    glideSumY &= 0xff;
    MoveFortCursor(glideDirections);
    if (!(u16)(glideLeftX | glideLeftY)) {
        fortState = 0;
    }
}

/* WHAT IT DOES: Works out the step per frame that leads from one place to another.
 * HOW: The direction with the longer way gets the step 256, a whole place; the other gets its
 *      part of that, but at least 1. The lengths of the way and the signs are kept as well.
 * Entry: the place to start from and the place to go to.
 * Exit: nothing; fortStepX and fortStepY are set. */
/* @implements 0x005FC49B ff7 SetFortStep */
void SetFortStep(int fromX, int fromY, int toX, int toY)
{
    int scaledWay;

    glideSumY = 0;
    glideSumX = glideSumY;
    glideGoesUp = 0;
    glideGoesLeft = glideGoesUp;
    glideLeftX = toX - fromX;
    if (glideLeftX < 0) {
        glideGoesLeft = 1;
        glideLeftX = -glideLeftX;
    }
    glideLeftY = toY - fromY;
    if (glideLeftY < 0) {
        glideGoesUp = 1;
        glideLeftY = -glideLeftY;
    }
    if (glideLeftX >= glideLeftY) {
        fortStepX = 256;
        scaledWay = glideLeftY * 256;
        if (!scaledWay) {
            fortStepY = 1;
        } else {
            fortStepY = scaledWay / glideLeftX;
        }
        if (!fortStepY) {
            fortStepY = 1;
        }
    } else {
        fortStepY = 256;
        scaledWay = glideLeftX * 256;
        if (!scaledWay) {
            fortStepX = 1;
        } else {
            fortStepX = scaledWay / glideLeftY;
        }
        if (!fortStepX) {
            fortStepX = 1;
        }
    }
    if (glideGoesLeft) {
        fortStepX = -fortStepX;
    }
    if (glideGoesUp) {
        fortStepY = -fortStepY;
    }
}

/* WHAT IT DOES: Gives the angle of a step.
 * HOW: One of both parts is always 256. The signs give the quarter and the parts the place in
 *      it, without any sine. A full turn is 4096; 0 looks down the map and 1024 to the left.
 * Entry: the step in both directions.
 * Exit: the angle. */
/* @implements 0x005FC5F4 ff7 GetFortStepAngle */
s16 GetFortStepAngle(FortStep *step)
{
    s16 angle;
    s16 theStepDown;
    s16 stepAcross;
    s16 upBit;

    upBit = 0;
    angle = upBit;
    stepAcross = step->x;
    if (stepAcross < 0) {
        stepAcross = -stepAcross;
        angle++;
    }
    theStepDown = step->y;
    if (theStepDown < 0) {
        theStepDown = -theStepDown;
        upBit = 2;
    }
    switch ((u32)(angle | upBit)) {
    case 0:
        if (stepAcross == 256) {
            angle = theStepDown * 2 + 0xc00;
        } else {
            angle = 0x1000 - stepAcross * 2;
        }
        break;
    case 1:
        if (theStepDown == 256) {
            angle = stepAcross * 2;
        } else {
            angle = 0x400 - theStepDown * 2;
        }
        break;
    case 2:
        if (theStepDown == 256) {
            angle = stepAcross * 2 + 0x800;
        } else {
            angle = 0xc00 - theStepDown * 2;
        }
        break;
    case 3:
        if (stepAcross == 256) {
            angle = theStepDown * 2 + 0x400;
        } else {
            angle = 0x800 - stepAcross * 2;
        }
        break;
    default:
        angle = 0;
    }
    return angle;
}

/* WHAT IT DOES: Works out the step per frame that goes in an angle.
 * HOW: Each eighth of the turn has one part at 256 while the other changes evenly.
 * Entry: the angle; a full turn is 4096.
 * Exit: nothing; fortStepX and fortStepY are set. */
/* @implements 0x005FC74E ff7 SetFortStepFromAngle */
void SetFortStepFromAngle(s16 angle)
{
    s16 part;

    part = (angle & 0x1ff) >> 1;
    switch (angle & 0xe00) {
    case 0:
        fortStepX = -part;
        fortStepY = 256;
        break;
    case 512:
        fortStepX = -256;
        fortStepY = 255 - part;
        break;
    case 0x400:
        fortStepX = -256;
        fortStepY = -part;
        break;
    case 0x600:
        fortStepX = -(255 - part);
        fortStepY = -256;
        break;
    case 0x800:
        fortStepX = part;
        fortStepY = -256;
        break;
    case 0xa00:
        fortStepX = 256;
        fortStepY = -(255 - part);
        break;
    case 0xc00:
        fortStepX = 256;
        fortStepY = part;
        break;
    case 0xe00:
        fortStepX = 255 - part;
        fortStepY = 256;
    }
}

/* WHAT IT DOES: Runs the state the fort battle is in.
 * HOW: Calls the function of the state, 1 to 17: fights, gliding cursor, ring of units, aiming,
 *      pause, question, endings, help and notices.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FC8DF ff7 RunFortState */
void RunFortState(void)
{
    switch (fortState) {
    case 1:
        EndFortState();
        break;
    case 2:
        GlideFortCursorToNotice();
        break;
    case 3:
        GlideFortCursorHome();
        break;
    case 4:
        RunFortOpening();
        break;
    case 5:
        RunFirstFortBlow();
        break;
    case 6:
        RunSecondFortBlow();
        break;
    case 7:
        RunHireWheel();
        break;
    case 8:
        AimNewFortUnit();
        break;
    case 9:
        RunFortPause();
        break;
    case 10:
        RunFortStartQuestion();
        break;
    case 11:
        RunFortDefeat();
        break;
    case 12:
        RunFortVictory();
        break;
    case 13:
        GlideFortCursor();
        break;
    case 14:
        RunFortHelp();
        break;
    case 15:
        WaitInFortList();
        break;
    case 16:
        AimFortUnit();
        break;
    case 17:
        SlideFortNotice();
    }
}

/* WHAT IT DOES: Lets the window of a notice slide in from above.
 * HOW: Moves it 4 lines in a frame down to its place and then sets the state to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FC9C1 ff7 SlideFortNotice */
void SlideFortNotice(void)
{
    fortMessageY += 4;
    if (fortMessageY >= fortMessageStop) {
        fortMessageY = fortMessageStop;
        fortState = 0;
    }
}

/* WHAT IT DOES: Shows the message of a battle that is won.
 * HOW: The window slides down to line 64. After 360 frames the end of the battle is asked for.
 *      No button ends it earlier.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FC9FE ff7 RunFortVictory */
void RunFortVictory(void)
{
    if (fortStateTime < 360) {
        fortStateTime++;
        fortMessageY++;
        if (fortMessageY >= 64) {
            fortMessageY = 64;
        }
    } else {
        fortRequest = 5;
    }
}

/* WHAT IT DOES: Shows the message of a battle that is lost.
 * HOW: The window slides down to line 64. The end is asked for after 600 frames, or when the
 *      button to confirm or to cancel is pressed once the window is in place.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FCA56 ff7 RunFortDefeat */
void RunFortDefeat(void)
{
    s16 isFinished;

    isFinished = 0;
    isFinished = 0;
    fortStateTime++;
    if (fortStateTime > 600) {
        isFinished++;
    }
    fortMessageY++;
    if (fortMessageY >= 64) {
        fortMessageY = 64;
        if (fortButtonsPressed & 0x60) {
            isFinished++;
        }
    }
    if (isFinished) {
        fortRequest = 4;
    }
}

/* WHAT IT DOES: Runs the pause, in which the player can look around the map.
 * HOW: The view moves 4 steps in a frame, or 8 when the square button is pressed. Start ends
 *      the pause and puts the cursor back to its place in the view. Two leftovers of testing
 *      are here: triangle changes between the placing of units and the battle, and cancel goes
 *      to the next battle number. The starting anew that belongs to a changed number is held
 *      back by the flag of the pause.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FCAE5 ff7 RunFortPause */
void RunFortPause(void)
{
    fortPaused = 1;
    if (fortButtonsHeld & 0xf000) {
        ScrollFortView(fortButtonsHeld);
        ScrollFortView(fortButtonsHeld);
        ScrollFortView(fortButtonsHeld);
        ScrollFortView(fortButtonsHeld);
        if (fortButtonsHeld & 0x80) {
            ScrollFortView(fortButtonsHeld);
            ScrollFortView(fortButtonsHeld);
            ScrollFortView(fortButtonsHeld);
            ScrollFortView(fortButtonsHeld);
        }
    }
    if (fortButtonsPressed & 0x800) {
        PlayFortSound(1, 4);
        if (fortBattleNumber != fortKeptBattleNumber && !fortPauseFlag) {
            fortRequest = 1;
        } else {
            fortState = 0;
            fortPaused = 0;
            if (fortPauseFlag) {
                fortPauseFlag = 0;
            } else {
                fortPauseFlag = 1;
            }
            lastFortFade = fortKeptFade;
            if (lastFortFade == 1) {
                BrightenFort();
            } else {
                DimFort();
            }
            BrightenFort();
            UpdateFortUnitCounts();
            DropFortChoice();
            fortCursorMoved = 1;
            fortCursorX = fortKeptCursorX + fortViewX;
            fortCursorY = fortKeptCursorY + fortViewY;
        }
    }
    if (fortButtonsPressed & 0x10) {
        PlayFortSound(1, 4);
        fortRequest = 2;
    }
    if (fortButtonsPressed & 0x40) {
        PlayFortSound(1, 4);
        fortBattleNumber++;
        if (fortBattleNumber >= 7) {
            fortBattleNumber = 0;
        }
        UpdateFortUnitCounts();
    }
}

/* WHAT IT DOES: Runs the question whether all units are placed and the battle can start.
 * HOW: Up and down move the hand between the two answers. The first asks for the start of the
 *      battle, the second or cancel goes back.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FCCDD ff7 RunFortStartQuestion */
void RunFortStartQuestion(void)
{
    if (fortButtonsPressed & 0x20) {
        if (!fortHandOffsetY) {
            PlayFortSound(1, 4);
            fortRequest = 3;
        } else {
            CancelFortStartQuestion();
        }
    }
    if (fortButtonsPressed & 0x40) {
        CancelFortStartQuestion();
    }
    if (fortButtonsPressed & 0x1000) {
        PlayFortSound(1, 4);
        fortHandOffsetY -= 16;
        if (fortHandOffsetY < 0) {
            fortHandOffsetY = 16;
        }
    }
    if (fortButtonsPressed & 0x4000) {
        PlayFortSound(1, 4);
        fortHandOffsetY += 16;
        if (fortHandOffsetY > 16) {
            fortHandOffsetY = 0;
        }
    }
    fortHandY = fortViewY + fortHandOffsetY + 76;
}

/* WHAT IT DOES: Goes back to the placing of units from the question.
 * HOW: Plays the sound for cancelling, brightens the map and shows message 12 again.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FCDC3 ff7 CancelFortStartQuestion */
void CancelFortStartQuestion(void)
{
    PlayFortSound(4, 4);
    fortState = 0;
    fortPaused = 0;
    BrightenFort();
    SetFortMessage(12);
}

/* WHAT IT DOES: Ends the state 1 of the fort battle at once.
 * HOW: Sets the state to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FCDF6 ff7 EndFortState */
void EndFortState(void)
{
    fortState = 0;
}

/* WHAT IT DOES: Lets the cursor glide to the unit of a notice, or back after an order was
 *      cancelled.
 * HOW: The cursor gets faster by one step in each frame, up to 16. When it is there, the unit
 *      is chosen. After a notice of a fight the fight is shown; after another notice the menu
 *      of orders opens. Without a notice the unit below the cursor gets its menu again.
 * Entry: nothing.
 * Exit: always 0. */
/* @implements 0x005FCE05 ff7 GlideFortCursorToNotice */
int GlideFortCursorToNotice(void)
{
    int stepIndex;

    if (glideSpeed < glideTopSpeed) {
        glideSpeed++;
    } else {
        glideSpeed = glideTopSpeed;
    }
    for (stepIndex = 0; stepIndex < glideSpeed; stepIndex++) {
        StepFortCursorGlide();
        if (!fortState) {
            chosenFortUnit = fortNoticeUnit;
            ListFortOrders();
            UpdateFortUnitHealth();
            if (!fortNotice) {
                chosenFortUnit = 0xffff;
                fortCursorMoved = 1;
                chosenFortUnit = FindFortUnitsAt((FortCursor *)&fortCursorX);
                OpenFortOrders();
            } else if (fortNotice == 1) {
                fortState = 5;
                fortUnits[fortFightUnit].hitStep = 1;
                fortCursorMode = 1;
            } else {
                fortState = 0;
                fortNotice = 0;
                fortPaused = 0;
                fortCursorMode = 2;
            }
            return 0;
        }
    }
    return 0;
}

/* WHAT IT DOES: Lets the target cursor glide back to the unit after an order was given.
 * HOW: First the mark for the order moves up and down a little while its time runs. Then the
 *      cursor glides, faster by one step in each frame, up to 16. The order to stand still, 4,
 *      needs no gliding. At the end the battle goes on.
 * Entry: nothing.
 * Exit: always 0. */
/* @implements 0x005FCF24 ff7 GlideFortCursorHome */
int GlideFortCursorHome(void)
{
    int stepIndex;

    if (fortOrderMarkTime) {
        fortOrderMarkX = 0xfff8;
        fortOrderMarkY = -32 - fortOrderMarkTime / 4 % 3;
    } else {
        if (glideSpeed < glideTopSpeed) {
            glideSpeed++;
        } else {
            glideSpeed = glideTopSpeed;
        }
        for (stepIndex = 0; stepIndex < glideSpeed; stepIndex++) {
            if (fortOrder == 4) {
                fortState = 0;
            } else {
                StepFortCursorGlide();
            }
            if (!fortState) {
                BrightenFort();
                fortPaused = 0;
                chosenFortUnit = 0xffff;
                fortCursorMoved = 1;
                chosenFortUnit = FindFortUnitsAt((FortCursor *)&fortCursorX);
                UpdateFortUnitHealth();
                return 0;
            }
        }
    }
    return 0;
}

/* WHAT IT DOES: Lets the cursor glide on, faster by one step in each frame, up to 16.
 * HOW: The state ends when the cursor is there. Nothing sets this state, 13.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FD023 ff7 GlideFortCursor */
void GlideFortCursor(void)
{
    int stepIndex;

    if (glideSpeed < glideTopSpeed) {
        glideSpeed++;
    } else {
        glideSpeed = glideTopSpeed;
    }
    for (stepIndex = 0; stepIndex < glideSpeed; stepIndex++) {
        StepFortCursorGlide();
    }
}

/* WHAT IT DOES: Runs the opening of the battle: the map gets bright and the view moves down
 *      over it.
 * HOW: Three steps: the brightness grows faster and faster up to 128; the message window slides
 *      away upwards, but not while units are placed; then the cursor moves down three steps in
 *      a frame until the view is at 328.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FD082 ff7 RunFortOpening */
void RunFortOpening(void)
{
    fortPaused = 1;
    if (!fortStateTime) {
        if (fortBrightness < 128) {
            fortBrightness += fortOpeningStep;
            fortOpeningStep += 2;
            if (fortBrightness > 128) {
                fortBrightness = 128;
            }
        } else {
            fortBrightness = 128;
            BrightenFort();
            fortStateTime++;
        }
    } else if (fortStateTime == 1) {
        if (fortPhase == 1) {
            fortStateTime++;
        } else {
            fortMessageY -= 2;
            if (fortMessageY == -24) {
                fortStateTime++;
            }
        }
    } else {
        MoveFortCursorPlace(0x4000, (FortCursor *)&fortCursorX);
        MoveFortCursorPlace(0x4000, (FortCursor *)&fortCursorX);
        MoveFortCursorPlace(0x4000, (FortCursor *)&fortCursorX);
        if (fortViewY >= 328) {
            fortState = 0;
            fortPaused = 0;
        }
    }
}

/* WHAT IT DOES: Shows the blow of the player's unit in a fight that was looked at.
 * HOW: Runs the blow of the unit against the enemy it fights with. When it is done the enemy
 *      strikes back; when the enemy falls the fight ends. A unit that does not fight leaves its
 *      turn out.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FD1B5 ff7 RunFirstFortBlow */
void RunFirstFortBlow(void)
{
    s16 resultKept;
    int attackerSlot;
    int victimSlot;

    fortNotice = 0;
    attackerSlot = fortFightUnit;
    victimSlot = fortUnits[fortFightUnit].opponent;
    if (CanFortUnitFight(&fortUnits[attackerSlot])) {
        resultKept = RunFortHit(attackerSlot, victimSlot);
    } else {
        resultKept = 1;
    }
    if (resultKept == 2) {
        EndFortFight(attackerSlot, victimSlot);
    }
    if (resultKept == 1) {
        fortState = 6;
        fortUnits[fortUnits[fortFightUnit].opponent].hitStep = 1;
    }
}

/* WHAT IT DOES: Shows the blow of the enemy in a fight that was looked at.
 * HOW: Runs the blow against the player's unit and ends the fight after it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x005FD266 ff7 RunSecondFortBlow */
void RunSecondFortBlow(void)
{
    s16 resultKept;
    int attackerSlot;
    int victimSlot;

    victimSlot = fortFightUnit;
    attackerSlot = fortUnits[fortFightUnit].opponent;
    if (CanFortUnitFight(&fortUnits[fortFightUnit])) {
        resultKept = RunFortHit(attackerSlot, victimSlot);
        if (resultKept == 2) {
            EndFortFight(attackerSlot, victimSlot);
        }
        if (resultKept == 1) {
            EndFortFight(attackerSlot, victimSlot);
        }
    } else {
        EndFortFight(attackerSlot, victimSlot);
    }
}
