#include "game.h"

/* WHAT IT DOES: Gives the segment at which the racers begin the final spurt.
 * HOW: 990 on the long course, 800 on the short one.
 * Entry: nonzero for the short course.
 * Exit: the segment. */
/* @implements 0x007684F0 ff7 GetSpurtSegment */
int GetSpurtSegment(int shortCourse)
{
    if (!shortCourse) {
        return 990;
    }
    return 800;
}

/* WHAT IT DOES: Draws up the six racers: their abilities, lanes, places on the starting line,
 *      names and the colours of the riders.
 * HOW: Mixes the six starting lanes. The player's chocobo takes its abilities from the saved
 *      variables, the others get speeds by the class of the race with a random part, and
 *      intelligence 50 or 100. The intelligence decides which of the four lanes given for a
 *      segment a racer aims at and how far it can move to the side. Green chocobos are slowed
 *      only by ground 1, blue ones only by ground 2, black and gold ones by none, all others by
 *      both. All start in segment 10. Teioh is a copy of the player's chocobo with a quarter
 *      more stamina, a tenth more speed, 100 in acceleration and intelligence, and no slow
 *      ground. The others get names out of 45 and one of four riding styles, which gives the
 *      rider its colour. The first heading is taken between segments 2048 and 2049, which the
 *      course does not have, but it is replaced at once.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00768507 ff7 SetUpRacers */
void SetUpRacers(void)
{
    RiderModelColour *curRiderModel;
    int ownNotUsed[3];
    int letterKept;
    int spareUsed[2];
    u8 *name_letters;
    int notUsed;
    int theKeptTargetXY;
    int keptTargetZ;
    int placeXY;
    int placeZ;
    int swapLane;
    int secondPickValue;
    int firstPickUsed;
    int ownRightShare;
    int nameSwap;
    int oneName;
    s16 racerHere;
    int nameIndexNow;
    int secondName;
    ChocoboRacer *current;
    int curAheadX;
    int ownAheadY;
    int ownAheadZ;
    int unused;
    GraphicsState *graphicsHere;
    int nameOrder[45];
    float addedBlueNow;
    float curAddedGreen;
    float addedRed;
    int alpha;

    graphicsHere = GetGraphicsState();
    for (racerHere = 0; racerHere < 6; racerHere++) {
        current = &chocoboRacers[racerHere];
        current->lane = racerHere * 224 / 6 + 16;
    }
    for (racerHere = 0; racerHere < 40; racerHere++) {
        firstPickUsed = rand() % 6;
        secondPickValue = rand() % 6;
        swapLane = chocoboRacers[firstPickUsed].lane;
        chocoboRacers[firstPickUsed].lane = chocoboRacers[secondPickValue].lane;
        chocoboRacers[secondPickValue].lane = swapLane;
    }
    for (racerHere = 0; racerHere < 6; racerHere++) {
        current = &chocoboRacers[racerHere];
        if (playerInRace && !racerHere) {
            current->sprintSpeed = raceSprintSpeedLow + raceSprintSpeedHigh * 256;
            current->runSpeed = raceRunSpeedLow + raceRunSpeedHigh * 256;
            current->acceleration = raceAcceleration;
            current->cooperation = raceCooperation;
            current->ridingStyle = rand() % 4;
            current->maxStamina = raceStaminaLow + raceStaminaHigh * 256;
            current->stamina = current->maxStamina;
            current->ridesItself = 1;
            current->personality = racePersonality;
            current->cleverness = current->intelligence / 10;
            switch (raceChocoboKind) {
            case 1:
                current->slowTerrain = 1;
                break;
            case 2:
                current->slowTerrain = 2;
                break;
            case 3:
            case 4:
                current->slowTerrain = 0;
                break;
            default:
                current->slowTerrain = 3;
            }
            current->intelligence = raceIntelligence;
        } else {
            current->sprintSpeed = racerClassSpeeds[raceClassChosen].sprintBase + rand() % racerClassSpeeds[raceClassChosen].sprintRange;
            current->runSpeed = racerClassSpeeds[raceClassChosen].runBase + rand() % racerClassSpeeds[raceClassChosen].runRange;
            current->acceleration = 50;
            current->cooperation = 100;
            current->ridingStyle = rand() % 4;
            current->maxStamina = racerClassSpeeds[raceClassChosen].sprintBase + rand() % 300;
            current->stamina = current->maxStamina;
            current->ridesItself = 1;
            current->personality = rand() & 7 ? 0 : 2;
            current->cleverness = current->intelligence / 10;
            current->slowTerrain = 3;
            current->intelligence = (rand() & 1) * 50 + 50;
        }
        if (current->intelligence < 40) {
            current->lineChoice = 3;
            current->sideStep = (40 - current->intelligence) / 10;
        } else if (current->intelligence < 60) {
            current->lineChoice = 2;
            current->sideStep = (60 - current->intelligence) / 5;
        } else if (current->intelligence < 80) {
            current->lineChoice = 1;
            current->sideStep = (80 - current->intelligence) / 5;
        } else {
            current->lineChoice = 0;
            current->sideStep = (110 - current->intelligence) / 5;
        }
        current->cleverness = current->intelligence / 8;
        current->spurtSegment = raceCourse->spurtSegment;
        current->rank = racerHere;
        current->speed = current->runSpeed / 2;
        current->cruisingSpeed = current->runSpeed;
        current->segment = 10;
        current->nextSegment = 11;
        current->stuckTime = 0;
        current->canSpurt = 0xffff;
        current->quickStart = 0;
        current->unusedFlag = 0;
        current->traitFlag7 = 0;
        current->steadyPace = 0;
        ownRightShare = 256 - current->lane;
        current->startLane = current->lane;
        current->x = (courseSegments[current->segment].leftX * current->lane + courseSegments[current->segment].rightX * ownRightShare) / 256;
        current->y = (courseSegments[current->segment].leftY * current->lane + courseSegments[current->segment].rightY * ownRightShare) / 256;
        current->z = (courseSegments[current->segment].leftZ * current->lane + courseSegments[current->segment].rightZ * ownRightShare) / 256;
        current->startX = current->x;
        current->startY = current->y;
        current->startZ = current->z;
        current->targetX = (courseSegments[current->nextSegment].leftX * current->lane + courseSegments[current->nextSegment].rightX * ownRightShare) / 256;
        current->targetY = (courseSegments[current->nextSegment].leftY * current->lane + courseSegments[current->nextSegment].rightY * ownRightShare) / 256;
        current->targetZ = (courseSegments[current->nextSegment].leftZ * current->lane + courseSegments[current->nextSegment].rightZ * ownRightShare) / 256;
        current->angleX = 0;
        current->heading = 0;
        current->angleZ = 0;
        current->targetAngleX = 0;
        current->targetHeading = 0;
        current->targetAngleZ = 0;
        current->heading = GetSegmentAngle(courseSegments + 2048, courseSegments + 2049);
        current->place = 0;
        current->animationTime = 0;
        current->animationStep = current->speed / racerStepDivisor;
        current->finished = 0;
        current->animation = 0;
        curAheadX = current->targetX - current->x;
        ownAheadY = current->targetY - current->y;
        ownAheadZ = current->targetZ - current->z;
        PsxVectorNormal((EffectScratchWork *)&curAheadX, (EffectScratchWork *)&curAheadX);
        current->targetHeading = GetRaceDirectionAngle(curAheadX, ownAheadZ);
        current->heading = current->targetHeading;
    }
    if (raceAgainstTeioh) {
        placeXY = teiohPlaceXY;
        placeZ = teiohPlaceZ;
        theKeptTargetXY = teiohTargetXY;
        keptTargetZ = teiohTargetZ;
        *(Block164 *)secondRacer = *(Block164 *)chocoboRacers;
        teiohPlaceXY = placeXY;
        teiohPlaceZ = placeZ;
        teiohStartXY = placeXY;
        teiohStartZ = placeZ;
        teiohTargetXY = theKeptTargetXY;
        teiohTargetZ = keptTargetZ;
        teiohMaxStamina += teiohMaxStamina / 4;
        teiohStamina += teiohStamina / 4;
        teiohRunSpeed += teiohRunSpeed / 10;
        teiohSprintSpeed += teiohSprintSpeed / 10;
        teiohAcceleration = 100;
        teiohIntelligence = 100;
        teiohRiderModel = 2;
        teiohRidingStyle = 3;
        teiohSlowTerrain = 0;
        teiohRiderModel = 9;
        teiohChocoboModel = 1;
    }
    for (nameIndexNow = 0; nameIndexNow < 45; nameIndexNow++) {
        nameOrder[nameIndexNow] = nameIndexNow;
    }
    for (nameIndexNow = 0; nameIndexNow < 200; nameIndexNow++) {
        oneName = rand() % 45;
        secondName = rand() % 45;
        nameSwap = nameOrder[oneName];
        nameOrder[oneName] = nameOrder[secondName];
        nameOrder[secondName] = nameSwap;
    }
    for (racerHere = 0; racerHere < 6; racerHere++) {
        if (raceAgainstTeioh && racerHere == 1) {
            for (letterKept = 0; letterKept < 8; letterKept++) {
                *(u8 *)((char *)chocoboRacers + racerHere * 164 + letterKept + 136) = teiohName[letterKept];
            }
        } else {
            name_letters = (u8 *)(nameOrder[racerHere] * 7 + (int)racerNames);
            for (letterKept = 0; letterKept < 6; letterKept++) {
                *(u8 *)((char *)chocoboRacers + racerHere * 164 + letterKept + 136) = *name_letters;
                name_letters++;
            }
            *(u8 *)((char *)chocoboRacers + racerHere * 164 + letterKept + 136) = 255;
            if (playerInRace && racerHere) {
                GiveRacerTraits(racerHere, 0, 0);
            }
        }
    }
    if (playerInRace) {
        *(int *)((char *)chocoboRacers + 136) = *(int *)chocoboName;
        chocoboRacers[0].nameEnd = chocoboNameEnd;
        chocoboRacers[0].nameStop = 255;
    }
    for (racerHere = 0; racerHere < 6; racerHere++) {
        current = &chocoboRacers[racerHere];
        curRiderModel = (RiderModelColour *)((int)raceModels + current->riderModel * 60);
        if (raceAgainstTeioh && racerHere == 1) {
            continue;
        }
        if (playerInRace && !racerHere) {
            continue;
        }
        switch (current->ridingStyle) {
        case 0:
            curRiderModel->blue = 0;
            curRiderModel->green = 0;
            curRiderModel->red = 0;
            addedRed = (float)curRiderModel->red / 256.0f;
            curAddedGreen = (float)curRiderModel->green / 256.0f;
            addedBlueNow = (float)curRiderModel->blue / 256.0f;
            alpha = 0x3f800000;
            AddSkeletonColour((int)&addedBlueNow, curRiderModel->animatedModel->skeleton, (int)graphicsHere);
            break;
        case 1:
            curRiderModel->red = 64;
            curRiderModel->green = 64;
            curRiderModel->blue = 0;
            addedRed = (float)curRiderModel->red / 256.0f;
            curAddedGreen = (float)curRiderModel->green / 256.0f;
            addedBlueNow = (float)curRiderModel->blue / 256.0f;
            alpha = 0x3f800000;
            AddSkeletonColour((int)&addedBlueNow, curRiderModel->animatedModel->skeleton, (int)graphicsHere);
            break;
        case 2:
            curRiderModel->red = 64;
            curRiderModel->green = 16;
            curRiderModel->blue = 0;
            addedRed = (float)curRiderModel->red / 256.0f;
            curAddedGreen = (float)curRiderModel->green / 256.0f;
            addedBlueNow = (float)curRiderModel->blue / 256.0f;
            alpha = 0x3f800000;
            AddSkeletonColour((int)&addedBlueNow, curRiderModel->animatedModel->skeleton, (int)graphicsHere);
            break;
        case 3:
            curRiderModel->red = 0;
            curRiderModel->green = 16;
            curRiderModel->blue = 64;
            addedRed = (float)curRiderModel->red / 256.0f;
            curAddedGreen = (float)curRiderModel->green / 256.0f;
            addedBlueNow = (float)curRiderModel->blue / 256.0f;
            alpha = 0x3f800000;
            AddSkeletonColour((int)&addedBlueNow, curRiderModel->animatedModel->skeleton, (int)graphicsHere);
        }
    }
}

/* WHAT IT DOES: Gives a racer two traits.
 * HOW: Applies one after the other. The race only ever asks for trait 0 twice, which changes
 *      nothing.
 * Entry: the number of the racer and the numbers of the traits.
 * Exit: nothing. */
/* @implements 0x00769637 ff7 GiveRacerTraits */
void GiveRacerTraits(int racer, int firstTrait, int secondTrait)
{
    ApplyRacerTrait(racer, firstTrait);
    ApplyRacerTrait(racer, secondTrait);
}

/* WHAT IT DOES: Changes the abilities of a racer by one trait.
 * HOW: 1 and 3 move the start of the final spurt by 20 segments; 2 more than doubles the
 *      stamina and 8 halves it; 4 sets personality 2; 5 forbids the spurt; 6 gives full
 *      intelligence and riding style 3; 7 sets a mark that nothing reads; 9 and 10 take ground
 *      1 or 2 off the slow ground; 11 gives a quick start and halves the stamina in one case of
 *      two; 12 keeps the pace steady; 13 makes the racer aim at the worst lane.
 * Entry: the number of the racer and of the trait.
 * Exit: nothing. */
/* @implements 0x0076965C ff7 ApplyRacerTrait */
void ApplyRacerTrait(int racer, int trait)
{
    ChocoboRacer *current;

    current = &chocoboRacers[racer];
    switch (trait) {
    case 1:
        current->spurtSegment = raceCourse->spurtSegment + 20;
        break;
    case 2:
        current->maxStamina += current->maxStamina * 4 / 3;
        current->stamina = current->maxStamina;
        break;
    case 3:
        current->spurtSegment = raceCourse->spurtSegment - 20;
        break;
    case 4:
        current->personality = 2;
        break;
    case 5:
        current->canSpurt = 0;
        break;
    case 6:
        current->intelligence = 100;
        current->lineChoice = 0;
        current->ridingStyle = 3;
        break;
    case 7:
        current->traitFlag7 = 0xffff;
        break;
    case 8:
        current->maxStamina /= 2;
        current->stamina = current->maxStamina;
        break;
    case 9:
        current->slowTerrain &= 2;
        break;
    case 10:
        current->slowTerrain &= 1;
        break;
    case 11:
        current->quickStart = 0xffff;
        if (rand() & 1) {
            current->maxStamina /= 2;
        }
        break;
    case 12:
        current->steadyPace = 0xffff;
        break;
    case 13:
        current->lineChoice = 3;
    }
}

/* WHAT IT DOES: Works out the present order of the racers and moves all of them and the
 *      camera's racer.
 * HOW: Sorts the racers by the segment they have reached. The number of the last one is read
 *      one entry past a list of five, which is the sixth entry.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00769818 ff7 MoveRacers */
void MoveRacers(void)
{
    int swap;
    int segments[6];
    int inner;
    int racer;
    int racerOrder[5];
    int lastPlaced;

    for (racer = 0; racer < 6; racer++) {
        segments[racer] = chocoboRacers[racer].segment;
        racerOrder[racer] = racer;
    }
    for (racer = 0; racer < 6; racer++) {
        for (inner = racer; inner < 6; inner++) {
            if (segments[racer] < segments[inner]) {
                swap = segments[racer];
                segments[racer] = segments[inner];
                segments[inner] = swap;
                swap = racerOrder[racer];
                racerOrder[racer] = racerOrder[inner];
                racerOrder[inner] = swap;
            }
        }
    }
    for (racer = 0; racer < 6; racer++) {
        chocoboRacers[racerOrder[racer]].rank = racer;
    }
    lastRacer = lastPlaced;
    for (racer = 0; racer < 6; racer++) {
        MoveRacer(racer);
    }
    if (playerInRace) {
        MoveCameraRacer(1);
    } else {
        MoveCameraRacer(0);
    }
}

/* WHAT IT DOES: Moves one racer for a frame, chooses its animation, and pushes it off the
 *      racers it touches.
 * HOW: Before the start it shows the waiting animation. After the finish the animation depends
 *      on the place: win for the first, lose for the last; Teioh has rules of its own. The
 *      animation goes on with the speed. When another racer is nearer than 150, both are pushed
 *      apart by a share of their speeds and this one loses an eighth of its speed, not going
 *      under 100. The first racer makes a noise at a bump, but only once in 30 frames, louder
 *      the nearer it is. At last the racer is brought to the screen; when it can be seen,
 *      chocobo and rider get its place and turn. Each empty if (0) is a test the compiler left
 *      out: no code of it is left, only a gap in the order the registers are used.
 * Entry: the number of the racer.
 * Exit: nothing. */
/* @implements 0x00769964 ff7 MoveRacer */
void MoveRacer(s16 racer)
{
    int bumpVolume;
    int ownDivisor;
    int pushAngle;
    int directionX;
    int ownAwayY;
    int myAwayZ;
    int notUsed;
    ChocoboRacer *otherKept;
    int otherDivisor;
    RacingRiderModel *rider;
    s16 screenPlace[4];
    int gapZ;
    RacingChocoboModel *chocobo;
    int otherIndexLocal;
    int distance;
    int depth;
    int theFlag;
    ChocoboRacer *ownCurrent;
    int ownFogFactor;

    ownCurrent = &chocoboRacers[racer];
    if (!raceStarted) {
        ownCurrent->animation = 3;
        ownCurrent->animationStep = 256;
        ownCurrent->speed = 10;
    } else if (ownCurrent->speed) {
        RunRacer(racer);
        ownCurrent->animationStep = ownCurrent->speed / racerStepDivisor;
    } else {
        raceStillCount++;
        if (raceAgainstTeioh && ownCurrent->chocoboModel == 1) {
            switch (ownCurrent->place) {
            case 1:
                ownCurrent->animation = 2;
                break;
            case 2:
                ownCurrent->animation = 3;
                break;
            default:
                ownCurrent->animation = 4;
            }
        } else {
            switch (ownCurrent->place) {
            case 1:
                ownCurrent->animation = 2;
                break;
            case 6:
                ownCurrent->animation = 4;
                break;
            default:
                ownCurrent->animation = 3;
            }
        }
        ownCurrent->animationStep = 256;
    }
    ownCurrent->animationTime += ownCurrent->animationStep;
    ownCurrent->animationTotal += ownCurrent->animationStep;
    chocobo = (RacingChocoboModel *)((int)raceModels + ownCurrent->chocoboModel * 60);
    rider = (RacingRiderModel *)((int)raceModels + ownCurrent->riderModel * 60);
    if (ownCurrent->animationTime >> 8 >= racerAnimationLengths[ownCurrent->animation]) {
        if (ownCurrent->lastAnimation != ownCurrent->animation) {
            ownCurrent->lastAnimation = ownCurrent->animation;
            ownCurrent->animationTime = 0;
        } else {
            ownCurrent->animationTime &= 0xff;
        }
    }
    for (otherIndexLocal = 0; otherIndexLocal < 6; otherIndexLocal++) {
        if (otherIndexLocal == racer) {
            continue;
        }
        otherKept = &chocoboRacers[otherIndexLocal];
        distance = ownCurrent->x - otherKept->x;
        gapZ = ownCurrent->z - otherKept->z;
        distance = PsxSquareRoot0(distance * distance + gapZ * gapZ);
        if (distance < 150) {
            if (otherKept->finished) {
                otherKept->speed = ownCurrent->speed;
                ownCurrent->speed = 10;
            }
            if (!otherKept->speed || !ownCurrent->speed) {
                continue;
            }
            directionX = ownCurrent->x - otherKept->x;
            ownAwayY = 0;
            myAwayZ = ownCurrent->z - otherKept->z;
            ownDivisor = 0x80000 / otherKept->speed;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            otherDivisor = 0x80000 / ownCurrent->speed;
            pushAngle = GetRaceDirectionAngle(directionX, myAwayZ);
            if (!ownCurrent->chocoboModel && ownCurrent->bumpWait < 0) {
                ownCurrent->bumpWait = 30;
                bumpVolume = 127 - (racerDepths[racer] >> 5);
                raceSound->command = 163;
                raceSound->value1 = bumpVolume;
                RunSoundCommand(raceSound->command, raceSound->value1, 0, 0, 0, 0, 0, 0, 0);
                raceSound->command = 43;
                raceSound->value1 = ownCurrent->lane / 2;
                raceSound->value2 = (rand() & 1) + 276;
                RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, 0, 0, 0, 0, 0, 0);
            }
            if (ownDivisor) {
                ownCurrent->x += PsxSin(pushAngle) / ownDivisor;
                ownCurrent->z += -PsxCos(pushAngle) / ownDivisor;
                ownCurrent->speed -= ownCurrent->speed / 8;
                if (ownCurrent->speed < 100) {
                    ownCurrent->speed = 100;
                }
            }
            if (otherDivisor) {
                otherKept->x -= PsxSin(pushAngle) / otherDivisor;
                otherKept->z -= -PsxCos(pushAngle) / otherDivisor;
            }
        }
        if (ownCurrent->personality == 2 && distance < 170) {
            rand();
            if (0) {
                ownCurrent->sprintTime = 4;
            }
        }
    }
    racersInView[racer] = 0;
    depth = PsxRotTransPers((EffectScratchVector *)((int)ownCurrent + 16), (EffectScratchVector *)screenPlace, &ownFogFactor, &theFlag);
    if (depth < 0x898 && (screenPlace[0] > -20 && (screenPlace[0] < 350 && (screenPlace[1] > 0 && screenPlace[1] < 320)))) {
        rider->turnedAround = 0;
        chocobo->turnedAround = 0;
        chocobo->angleY = 256 - (ownCurrent->heading >> 4);
        rider->angleY = chocobo->angleY;
        chocobo->x = ownCurrent->x;
        rider->x = chocobo->x;
        chocobo->y = ownCurrent->y;
        rider->y = chocobo->y;
        chocobo->z = ownCurrent->z;
        rider->z = chocobo->z;
        racersInView[racer] = 1;
        racerDepths[racer] = depth;
    }
}

/* WHAT IT DOES: Runs a racer along the course for a frame: its pace, its lane, its stamina and
 *      its place.
 * HOW: Behind the finish it slows down to a stop. When the racer has passed into another
 *      segment, found by the side of the line across the course it is on, the riding is worked
 *      out anew. The game rides by one of four styles and thinks about it now and then only: 0
 *      keeps to its own speed (it compares places with the first racer where it seems to mean
 *      segments), 1 sprints when it is last, 2 runs hard and sprints early until a third of its
 *      stamina is left, 3 is like 0 but drifts back to its starting lane near the finish; all
 *      but 2 sprint near the finish. The player asks for faster, slower or a sprint and steers
 *      to the side, and the chocobo obeys as often as its cooperation says. One of low
 *      cooperation may swerve and lose stamina and speed when a button is held. A sprint costs
 *      a 300th of the stamina each time, and running faster than its own speed costs some too.
 *      The game aims at the lane given for the racer's intelligence and turns aside for others.
 *      The lane stays between 48 and 216. A tired racer loses a quarter of its speed, the last
 *      one gains an eighth, the three in front are held back before the final spurt unless they
 *      sprint, and bad ground slows by a quarter or more. Marks in the segment start camera
 *      settings and models. A racer that stays more than 15 frames in a segment is put two
 *      segments ahead. Past the last ten segments the racer gets its place and turns to where
 *      it started; the music changes for the first racer, or for the player's place. Then the
 *      racer turns a quarter of the way to its direction and moves, and its height is taken
 *      from the plane of the course.
 * Entry: the number of the racer.
 * Exit: nothing. */
/* @implements 0x00769F88 ff7 RunRacer */
void RunRacer(s16 racer)
{
    int target;
    int rightShareHere;
    int directionX;
    int forwardY;
    int myForwardZ;
    int unusedWord;
    int nextX;
    int theAheadY;
    int aheadZ;
    int notUsed;
    int place;
    int otherIndex;
    int jumpXKept;
    int resetYHere;
    int resetZVar;
    int theUnused;
    int leftOverShareHere;
    s16 mark;
    CourseRightEdge *right;
    int normalXHeld;
    int normalY;
    int curNormalZ;
    int unused;
    CourseLeftEdge *leftEdgeHere;
    int distance;
    int lastSegment;
    int curStep;
    int valueWord;
    ChocoboRacer *ownCurrent;
    int fromLeftXUsed;
    int fromLeftY;
    int ownFromLeftZ;
    int unusedNow;
    int thisAcrossX;
    int lineYUsed;
    int lineZ;
    int spareVar;

    ownCurrent = &chocoboRacers[racer];
    if (ownCurrent->finished) {
        ownCurrent->speed -= (ownCurrent->place + 1) * 80 + ownCurrent->speed / 64;
        if (ownCurrent->speed < 100) {
            ownCurrent->speed = 0;
        } else {
            ownCurrent->animation = 0;
            ownCurrent->sprintTime = 0;
            if (ownCurrent->personality == 2) {
                ownCurrent->animationTime = 0;
                ownCurrent->animation = 1;
                ownCurrent->speed -= 50;
            }
        }
    }
    curStep = ownCurrent->speed;
    leftEdgeHere = (CourseLeftEdge *)((int)courseSegments + ownCurrent->nextSegment * 24);
    right = (CourseRightEdge *)((int)courseSegments + ownCurrent->nextSegment * 24 + 8);
    thisAcrossX = right->x - leftEdgeHere->x;
    lineYUsed = 0;
    lineZ = right->z - leftEdgeHere->z;
    fromLeftXUsed = ownCurrent->x - leftEdgeHere->x;
    fromLeftY = 0;
    ownFromLeftZ = ownCurrent->z - leftEdgeHere->z;
    PsxOuterProduct12((ScaleWork *)&thisAcrossX, (ScaleWork *)&fromLeftXUsed, (EffectScratchWork *)&thisAcrossX);
    if (lineYUsed >= 0) {
        ownCurrent->stuckTime = 0;
        lastSegment = ownCurrent->segment + 20;
        for (valueWord = ownCurrent->segment - 5; valueWord < lastSegment; valueWord++) {
            distance = (valueWord + courseSegmentCount) % courseSegmentCount;
            leftEdgeHere = (CourseLeftEdge *)((int)courseSegments + distance * 24);
            right = (CourseRightEdge *)((int)courseSegments + distance * 24 + 8);
            thisAcrossX = right->x - leftEdgeHere->x;
            lineYUsed = 0;
            lineZ = right->z - leftEdgeHere->z;
            fromLeftXUsed = ownCurrent->x - leftEdgeHere->x;
            fromLeftY = 0;
            ownFromLeftZ = ownCurrent->z - leftEdgeHere->z;
            PsxOuterProduct12((ScaleWork *)&thisAcrossX, (ScaleWork *)&fromLeftXUsed, (EffectScratchWork *)&thisAcrossX);
            if (lineYUsed < 0) {
                break;
            }
        }
        ownCurrent->segment = ownCurrent->nextSegment;
        ownCurrent->nextSegment = distance + courseSegmentCount;
        ownCurrent->nextSegment = ownCurrent->nextSegment % courseSegmentCount;
        if (racer || (!playerInRace || ownCurrent->ridesItself)) {
            if (rand() < 0x1388) {
                switch (ownCurrent->ridingStyle) {
                case 3:
                    if (ownCurrent->spurtSegment < ownCurrent->segment) {
                        ownCurrent->lane = (ownCurrent->lane * 7 + ownCurrent->startLane) / 8;
                    }
                case 0:
                    for (valueWord = 0; valueWord < 6; valueWord++) {
                        if (!chocoboRacers[valueWord].rank) {
                            break;
                        }
                    }
                    if (valueWord != racer) {
                        if (chocoboRacers[valueWord].rank - ownCurrent->rank > 30) {
                            ownCurrent->speedOrder = 10;
                        } else if (ownCurrent->cruisingSpeed > ownCurrent->runSpeed * 5 / 4) {
                            ownCurrent->speedOrder = 0xfffb;
                        } else if (ownCurrent->cruisingSpeed < ownCurrent->runSpeed) {
                            ownCurrent->speedOrder = 3;
                        } else {
                            ownCurrent->speedOrder = 0;
                        }
                    }
                    break;
                case 1:
                    if (lastRacer == racer) {
                        if (!ownCurrent->sprintTime) {
                            ownCurrent->sprintTime = rand() & 0x28;
                        }
                    } else if (ownCurrent->cruisingSpeed > ownCurrent->runSpeed * 5 / 4) {
                        ownCurrent->speedOrder = 0xfffb;
                    } else if (ownCurrent->cruisingSpeed < ownCurrent->runSpeed * 9 / 10) {
                        ownCurrent->speedOrder = 3;
                    } else {
                        ownCurrent->speedOrder = 0;
                    }
                    break;
                case 2:
                    if (ownCurrent->stamina > ownCurrent->maxStamina / 3) {
                        ownCurrent->speedOrder = 20;
                        if (ownCurrent->spurtSegment > ownCurrent->segment && ownCurrent->canSpurt) {
                            ownCurrent->sprintTime = 10;
                        }
                    } else if (ownCurrent->cruisingSpeed > ownCurrent->runSpeed * 10 / 9) {
                        ownCurrent->speedOrder = 0xfff6;
                    } else {
                        ownCurrent->speedOrder = 2;
                    }
                }
                if (ownCurrent->spurtSegment < ownCurrent->segment && ownCurrent->ridingStyle != 2) {
                    if (ownCurrent->canSpurt) {
                        ownCurrent->sprintTime = 50;
                    }
                    if (ownCurrent->sprintTime) {
                        raceSpurtBegun = -1;
                    }
                    ownCurrent->lane = (ownCurrent->lane * 7 + ownCurrent->startLane) / 8;
                }
            }
            ownCurrent->averageLane = (ownCurrent->averageLane + ownCurrent->lane) / 2;
        } else {
            if (ownCurrent->spurtSegment < ownCurrent->segment && ownCurrent->sprintTime) {
                raceSpurtBegun = -1;
            }
            if (ownCurrent->stamina > 0 && !ownCurrent->finished) {
                if (raceButtons & 0x80) {
                    ownCurrent->speedOrder = 2;
                }
                if (raceButtons & 0x40) {
                    ownCurrent->speedOrder = 0xfffe;
                }
                if (raceButtons & 0x20 && ownCurrent->stamina > 0) {
                    ownCurrent->sprintTime = 2;
                }
            }
        }
        if ((rand() & 0x3f) < ownCurrent->cooperation && !ownCurrent->sprintTime) {
            ownCurrent->cruisingSpeed += ownCurrent->cruisingSpeed * ownCurrent->speedOrder / 100;
            valueWord = ownCurrent->runSpeed * 5 / 4;
            if (ownCurrent->cruisingSpeed > valueWord) {
                ownCurrent->cruisingSpeed = valueWord;
            }
            if (ownCurrent->stamina < 0) {
                ownCurrent->cruisingSpeed = ownCurrent->runSpeed;
            }
            if (ownCurrent->cruisingSpeed > ownCurrent->runSpeed) {
                ownCurrent->stamina -= (ownCurrent->cruisingSpeed - ownCurrent->runSpeed) / 128;
            }
            if (ownCurrent->speedOrder > 0) {
                ownCurrent->speedOrder--;
            } else if (ownCurrent->speedOrder < 0) {
                ownCurrent->speedOrder++;
            }
        }
        if (ownCurrent->sprintTime) {
            ownCurrent->sprintTime--;
            if (ownCurrent->sprintTime < 0) {
                ownCurrent->sprintTime = 0;
            }
            ownCurrent->stamina -= ownCurrent->maxStamina / 300;
            if (ownCurrent->stamina <= 0) {
                ownCurrent->sprintTime = 0;
                ownCurrent->stamina = 0;
            }
            if (!ownCurrent->sprintTime) {
                ownCurrent->animation = 0;
            } else {
                ownCurrent->animation = 1;
            }
            if (ownCurrent->quickStart && raceRunFrames < 150) {
                ownCurrent->paceSpeed = 0x157c;
            } else {
                ownCurrent->paceSpeed = ownCurrent->sprintSpeed;
            }
        } else if (ownCurrent->steadyPace) {
            ownCurrent->paceSpeed = ownCurrent->runSpeed;
        } else {
            ownCurrent->paceSpeed += (ownCurrent->cruisingSpeed - ownCurrent->paceSpeed) * ownCurrent->acceleration / 100;
        }
        if (ownCurrent->rank > 1 && ownCurrent->personality == 1) {
            ownCurrent->paceSpeed = ownCurrent->paceSpeed * 9 / 10;
        }
        if (!ownCurrent->ridesItself && playerInRace) {
            if ((rand() & 0x3f) < ownCurrent->cooperation) {
                if (raceButtons & 0x8000) {
                    ownCurrent->lane += ownCurrent->sideStep + ownCurrent->cooperation / 32;
                }
                if (raceButtons & 0x2000) {
                    ownCurrent->lane -= ownCurrent->sideStep + ownCurrent->cooperation / 32;
                }
            }
            if (raceButtons & 0xffff && ownCurrent->cooperation < (rand() & 0x1f)) {
                valueWord = 25 - ownCurrent->cooperation / 2;
                ownCurrent->lane += ((rand() & 3) - 1) * valueWord;
                if (ownCurrent->stamina > 0 && !(rand() & 7)) {
                    ownCurrent->stamina -= ownCurrent->maxStamina / 500;
                    if (ownCurrent->personality == 2) {
                        ownCurrent->sprintTime = 10;
                    } else {
                        ownCurrent->speed -= ownCurrent->speed / 4;
                    }
                }
            }
        } else {
            valueWord = *(u8 *)((char *)raceCourse->lanes + ownCurrent->segment * 8 + ownCurrent->lineChoice);
            valueWord -= ownCurrent->lane;
            if (valueWord < 0) {
                if (-valueWord > ownCurrent->sideStep) {
                    valueWord = -ownCurrent->sideStep + ownCurrent->laneBias;
                }
            } else if (valueWord > ownCurrent->sideStep) {
                valueWord = ownCurrent->sideStep + ownCurrent->laneBias;
            }
            for (lastSegment = 0; lastSegment < 6; lastSegment++) {
                if (lastSegment == racer) {
                    continue;
                }
                distance = ownCurrent->segment - chocoboRacers[lastSegment].segment;
                distance = distance < 0 ? -distance : distance;
                if (distance < 20) {
                    distance = ownCurrent->lane - chocoboRacers[lastSegment].lane;
                    distance = distance < 0 ? -distance : distance;
                    if ((distance < 16 && !(rand() & 0x1f)) || ownCurrent->finished) {
                        valueWord += ((rand() & 7) - 3) * 16;
                    }
                }
            }
            ownCurrent->lane += valueWord;
        }
        if (!ownCurrent->finished) {
            ownCurrent->speed = *(s8 *)((char *)raceCourse->lanes + ownCurrent->segment * 8 + ownCurrent->lineChoice + 4) * ownCurrent->paceSpeed / 0x400 + ownCurrent->paceSpeed;
            if (ownCurrent->stamina <= 5) {
                ownCurrent->speed = ownCurrent->speed - ownCurrent->speed / 4;
                ownCurrent->animation = 5;
            } else if (lastRacer == racer) {
                ownCurrent->speed += ownCurrent->speed / 8;
            }
        }
        if (!ownCurrent->sprintTime && ownCurrent->rank < 3) {
            if (ownCurrent->ridingStyle != 2) {
                if (ownCurrent->segment < ownCurrent->spurtSegment) {
                    ownCurrent->speed -= ownCurrent->speed / (ownCurrent->rank + 7);
                }
            } else if (ownCurrent->segment < ownCurrent->spurtSegment) {
                ownCurrent->speed -= ownCurrent->speed / (ownCurrent->rank + 8);
            }
        }
        valueWord = ownCurrent->slowTerrain & courseSegments[ownCurrent->segment].terrain;
        if (valueWord) {
            ownCurrent->speed -= ownCurrent->speed * valueWord / 4;
        }
        if (ownCurrent->lane > 216) {
            ownCurrent->lane = 216;
        } else if (ownCurrent->lane < 48) {
            ownCurrent->lane = 48;
        }
        rightShareHere = 256 - ownCurrent->lane;
        target = ownCurrent->nextSegment;
        ownCurrent->targetX = (courseSegments[target].leftX * ownCurrent->lane + courseSegments[target].rightX * rightShareHere) / 256;
        ownCurrent->targetY = (courseSegments[target].leftY * ownCurrent->lane + courseSegments[target].rightY * rightShareHere) / 256;
        ownCurrent->targetZ = (courseSegments[target].leftZ * ownCurrent->lane + courseSegments[target].rightZ * rightShareHere) / 256;
        target = (ownCurrent->nextSegment + 1) % courseSegmentCount;
        nextX = (courseSegments[target].leftX * ownCurrent->lane + courseSegments[target].rightX * rightShareHere) / 256;
        theAheadY = (courseSegments[target].leftY * ownCurrent->lane + courseSegments[target].rightY * rightShareHere) / 256;
        aheadZ = (courseSegments[target].leftZ * ownCurrent->lane + courseSegments[target].rightZ * rightShareHere) / 256;
        directionX = nextX - ownCurrent->x;
        forwardY = 0;
        myForwardZ = aheadZ - ownCurrent->z;
        PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        ownCurrent->targetHeading = GetRaceDirectionAngle(directionX, myForwardZ);
        mark = courseSegments[ownCurrent->segment].cameraMark;
        if (mark) {
            StartRaceCamera(mark, racer);
            courseSegments[ownCurrent->segment - 1].cameraMark = 0;
            courseSegments[ownCurrent->segment].cameraMark = 0;
            courseSegments[ownCurrent->segment + 1].cameraMark = 0;
        }
        mark = courseSegments[ownCurrent->segment].modelMark;
        if (mark) {
            StartCourseModel(mark);
        }
    } else {
        leftOverShareHere = 256 - ownCurrent->lane;
        ownCurrent->stuckTime++;
        if (ownCurrent->stuckTime > 15 && (raceStarted && !ownCurrent->finished)) {
            ownCurrent->segment += 2;
            ownCurrent->nextSegment += 2;
            ownCurrent->x = (courseSegments[ownCurrent->segment].leftX * ownCurrent->lane + courseSegments[ownCurrent->segment].rightX * leftOverShareHere) / 256;
            ownCurrent->y = (courseSegments[ownCurrent->segment].leftY * ownCurrent->lane + courseSegments[ownCurrent->segment].rightY * leftOverShareHere) / 256;
            ownCurrent->z = (courseSegments[ownCurrent->segment].leftZ * ownCurrent->lane + courseSegments[ownCurrent->segment].rightZ * leftOverShareHere) / 256;
            ownCurrent->targetX = (courseSegments[ownCurrent->nextSegment].leftX * ownCurrent->lane + courseSegments[ownCurrent->nextSegment].rightX * leftOverShareHere) / 256;
            ownCurrent->targetY = (courseSegments[ownCurrent->nextSegment].leftY * ownCurrent->lane + courseSegments[ownCurrent->nextSegment].rightY * leftOverShareHere) / 256;
            ownCurrent->targetZ = (courseSegments[ownCurrent->nextSegment].leftZ * ownCurrent->lane + courseSegments[ownCurrent->nextSegment].rightZ * leftOverShareHere) / 256;
            ownCurrent->cruisingSpeed = ownCurrent->runSpeed;
            ownCurrent->paceSpeed = ownCurrent->cruisingSpeed;
            ownCurrent->speed = ownCurrent->paceSpeed;
            ownCurrent->stuckTime = 0;
            jumpXKept = ownCurrent->targetX - ownCurrent->x;
            resetYHere = 0;
            resetZVar = ownCurrent->targetZ - ownCurrent->z;
            PsxVectorNormal((EffectScratchWork *)&jumpXKept, (EffectScratchWork *)&jumpXKept);
            ownCurrent->targetHeading = GetRaceDirectionAngle(jumpXKept, resetZVar);
            ownCurrent->heading = ownCurrent->targetHeading;
        }
    }
    if (ownCurrent->segment > courseSegmentCount - 10 && !ownCurrent->finished) {
        ownCurrent->finished = 0xffff;
        ownCurrent->targetX = ownCurrent->startX;
        ownCurrent->targetY = ownCurrent->startY;
        ownCurrent->targetZ = ownCurrent->startZ;
        place = 1;
        for (otherIndex = 0; otherIndex < 6; otherIndex++) {
            if (chocoboRacers[otherIndex].place >= place) {
                place = chocoboRacers[otherIndex].place + 1;
            }
        }
        ownCurrent->place = place;
        if (place == 1) {
            raceWinner = racer;
            if (!playerInRace) {
                raceSound->command = 16;
                raceSound->value1 = 59;
                RunSoundCommand(raceSound->command, raceSound->value1, 0, 0, 0, 0, 0, 0, 0);
            }
        }
        if (place == 2) {
            raceDecided = -1;
        }
        if (playerInRace && !racer) {
            if (chocoboRacers[0].place == 1) {
                raceSound->value1 = 59;
            } else {
                raceSound->value1 = 60;
            }
            raceSound->command = 16;
            RunSoundCommand(raceSound->command, raceSound->value1, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    if (ownCurrent->heading - ownCurrent->targetHeading > 0xbb8) {
        ownCurrent->heading -= 0x1000;
    }
    if (ownCurrent->heading - ownCurrent->targetHeading < -0xbb8) {
        ownCurrent->heading += 0x1000;
    }
    ownCurrent->heading = (ownCurrent->heading * 3 + ownCurrent->targetHeading) / 4;
    if (curStep) {
        ownCurrent->restX += PsxSin(ownCurrent->heading) * curStep / 64;
        ownCurrent->restZ += -PsxCos(ownCurrent->heading) * curStep / 64;
        ownCurrent->x += ownCurrent->restX / 0x1000;
        ownCurrent->z += ownCurrent->restZ / 0x1000;
        ownCurrent->restX &= ~0x7ffff000;
        ownCurrent->restZ &= ~0x7ffff000;
    }
    thisAcrossX = courseSegments[ownCurrent->nextSegment].rightX - courseSegments[ownCurrent->nextSegment].leftX;
    lineYUsed = courseSegments[ownCurrent->nextSegment].rightY - courseSegments[ownCurrent->nextSegment].leftY;
    lineZ = courseSegments[ownCurrent->nextSegment].rightZ - courseSegments[ownCurrent->nextSegment].leftZ;
    fromLeftXUsed = courseSegments[ownCurrent->nextSegment].leftX - courseSegments[ownCurrent->segment].leftX;
    fromLeftY = courseSegments[ownCurrent->nextSegment].leftY - courseSegments[ownCurrent->segment].leftY;
    ownFromLeftZ = courseSegments[ownCurrent->nextSegment].leftZ - courseSegments[ownCurrent->segment].leftZ;
    PsxOuterProduct12((ScaleWork *)&fromLeftXUsed, (ScaleWork *)&thisAcrossX, (EffectScratchWork *)&normalXHeld);
    if (normalY) {
        valueWord = ((courseSegments[ownCurrent->segment].leftX - ownCurrent->x) * normalXHeld + (courseSegments[ownCurrent->segment].leftZ - ownCurrent->z) * curNormalZ + normalY * courseSegments[ownCurrent->segment].leftY) / normalY;
    } else {
        valueWord = ownCurrent->y;
    }
    ownCurrent->y = (ownCurrent->lastHeight + valueWord) / 2;
    ownCurrent->lastHeight = ownCurrent->y;
}

/* WHAT IT DOES: Puts the camera's racer into the place of another racer the camera is to look
 *      at.
 * HOW: Does nothing when it already follows that one. Copies the racer whole, moves it to the
 *      middle of the course and works out its direction.
 * Entry: the number of the racer.
 * Exit: nothing. */
/* @implements 0x0076B6FD ff7 FollowRacerWithCamera */
void FollowRacerWithCamera(int racer)
{
    int other_share;
    CameraRacer *follower;
    int aheadX;
    int theAheadY;
    int aheadZ;
    int unused;
    int source;

    if (cameraRacerSource == racer) {
    } else {
        cameraRacerSource = racer;
        follower = (CameraRacer *)&cameraRacer;
        source = racer * 164 + (int)&chocoboRacers[0].segment;
        *(Block164 *)follower = *(Block164 *)source;
        follower->lane = 127;
        other_share = 256 - follower->lane;
        follower->x = (courseSegments[follower->segment].leftX * follower->lane + courseSegments[follower->segment].rightX * other_share) / 256;
        follower->y = (courseSegments[follower->segment].leftY * follower->lane + courseSegments[follower->segment].rightY * other_share) / 256;
        follower->z = (courseSegments[follower->segment].leftZ * follower->lane + courseSegments[follower->segment].rightZ * other_share) / 256;
        follower->targetX = (courseSegments[follower->nextSegment].leftX * follower->lane + courseSegments[follower->nextSegment].rightX * other_share) / 256;
        follower->targetY = (courseSegments[follower->nextSegment].leftY * follower->lane + courseSegments[follower->nextSegment].rightY * other_share) / 256;
        follower->targetZ = (courseSegments[follower->nextSegment].leftZ * follower->lane + courseSegments[follower->nextSegment].rightZ * other_share) / 256;
        aheadX = follower->targetX - follower->x;
        theAheadY = 0;
        aheadZ = follower->targetZ - follower->z;
        PsxVectorNormal((EffectScratchWork *)&aheadX, (EffectScratchWork *)&aheadX);
        follower->targetHeading = GetRaceDirectionAngle(aheadX, aheadZ);
    }
}

/* WHAT IT DOES: Puts the camera's racer on a segment of the course with a speed of its own.
 * HOW: Copies a racer whole, then sets segment and speed, moves it to the middle of the course
 *      and works out its direction.
 * Entry: the number of the racer, the speed and the segment.
 * Exit: nothing. */
/* @implements 0x0076B97E ff7 PlaceCameraRacer */
void PlaceCameraRacer(int racer, int speed, int segment)
{
    int other_share;
    CameraRacer *follower;
    int aheadX;
    int theAheadY;
    int aheadZ;
    int unused;
    int nextSegment;

    cameraRacerSource = racer;
    follower = (CameraRacer *)&cameraRacer;
    *(Block164 *)follower = *(Block164 *)((char *)chocoboRacers + racer * 164);
    nextSegment = (segment + courseSegmentCount + 1) % courseSegmentCount;
    follower->nextSegment = nextSegment;
    follower->segment = segment;
    follower->lane = 127;
    other_share = 256 - follower->lane;
    follower->speed = speed;
    follower->x = (courseSegments[segment].leftX * follower->lane + courseSegments[segment].rightX * other_share) / 256;
    follower->y = (courseSegments[segment].leftY * follower->lane + courseSegments[segment].rightY * other_share) / 256;
    follower->z = (courseSegments[segment].leftZ * follower->lane + courseSegments[segment].rightZ * other_share) / 256;
    follower->targetX = (courseSegments[nextSegment].leftX * follower->lane + courseSegments[nextSegment].rightX * other_share) / 256;
    follower->targetY = (courseSegments[nextSegment].leftY * follower->lane + courseSegments[nextSegment].rightY * other_share) / 256;
    follower->targetZ = (courseSegments[nextSegment].leftZ * follower->lane + courseSegments[nextSegment].rightZ * other_share) / 256;
    aheadX = follower->targetX - follower->x;
    theAheadY = 0;
    aheadZ = follower->targetZ - follower->z;
    PsxVectorNormal((EffectScratchWork *)&aheadX, (EffectScratchWork *)&aheadX);
    follower->targetHeading = GetRaceDirectionAngle(aheadX, aheadZ);
}

/* WHAT IT DOES: Runs the camera's racer along the middle of the course and starts the sounds of
 *      the course.
 * HOW: Moves like a real racer, but turns only an eighth of the way each frame. Marks in the
 *      segment it passes start models, and sounds when the player rides. The height comes from
 *      the plane of the course; the height under the racer the camera looks at is smoothed too.
 *      When asked, it takes over the speed of that racer: it stands when it is level or ahead,
 *      and catches up by 150 for each segment when it is more than two behind.
 * Entry: nonzero to keep up with the racer the camera looks at.
 * Exit: nothing. */
/* @implements 0x0076BBF5 ff7 MoveCameraRacer */
void MoveCameraRacer(int keepsUp)
{
    int target;
    int rightShareHere;
    int directionX;
    int forwardY;
    int myForwardZ;
    int unusedWord;
    int nextX;
    int theAheadY;
    int aheadZ;
    int notUsed[2];
    int valueIndex;
    int mark;
    CourseRightEdgeCamera *right;
    int normalXHeld;
    int normalY;
    int curNormalZ;
    int spare;
    CourseLeftEdgeCamera *ownLeftEdge;
    int ownSegmentGap;
    int lastSegment;
    int heightNow;
    CameraRacer *cameraHeld;
    int toCameraX;
    int fromLeftY;
    int ownFromLeftZ;
    int unusedNow;
    int thisAcrossX;
    int lineYUsed;
    int lineZ;
    int spareVar;

    cameraHeld = (CameraRacer *)&cameraRacer;
    ownLeftEdge = (CourseLeftEdgeCamera *)((int)courseSegments + cameraHeld->nextSegment * 24);
    right = (CourseRightEdgeCamera *)((int)courseSegments + cameraHeld->nextSegment * 24 + 8);
    thisAcrossX = right->x - ownLeftEdge->x;
    lineYUsed = 0;
    lineZ = right->z - ownLeftEdge->z;
    toCameraX = cameraHeld->x - ownLeftEdge->x;
    fromLeftY = 0;
    ownFromLeftZ = cameraHeld->z - ownLeftEdge->z;
    PsxOuterProduct12((ScaleWork *)&thisAcrossX, (ScaleWork *)&toCameraX, (EffectScratchWork *)&thisAcrossX);
    if (lineYUsed >= 0) {
        cameraHeld->stuckTime = 0;
        lastSegment = cameraHeld->segment + 60;
        for (heightNow = cameraHeld->segment; heightNow < lastSegment; heightNow++) {
            ownSegmentGap = (heightNow + courseSegmentCount) % courseSegmentCount;
            ownLeftEdge = (CourseLeftEdgeCamera *)((int)courseSegments + ownSegmentGap * 24);
            right = (CourseRightEdgeCamera *)((int)courseSegments + ownSegmentGap * 24 + 8);
            thisAcrossX = right->x - ownLeftEdge->x;
            lineYUsed = 0;
            lineZ = right->z - ownLeftEdge->z;
            toCameraX = cameraHeld->x - ownLeftEdge->x;
            fromLeftY = 0;
            ownFromLeftZ = cameraHeld->z - ownLeftEdge->z;
            PsxOuterProduct12((ScaleWork *)&thisAcrossX, (ScaleWork *)&toCameraX, (EffectScratchWork *)&thisAcrossX);
            if (lineYUsed < 0) {
                break;
            }
        }
        cameraHeld->segment = cameraHeld->nextSegment;
        cameraHeld->nextSegment = ownSegmentGap + courseSegmentCount;
        cameraHeld->nextSegment = cameraHeld->nextSegment % courseSegmentCount;
        rightShareHere = 256 - cameraHeld->lane;
        target = cameraHeld->nextSegment;
        cameraHeld->targetX = (courseSegments[target].leftX * cameraHeld->lane + courseSegments[target].rightX * rightShareHere) / 256;
        cameraHeld->targetY = (courseSegments[target].leftY * cameraHeld->lane + courseSegments[target].rightY * rightShareHere) / 256;
        cameraHeld->targetZ = (courseSegments[target].leftZ * cameraHeld->lane + courseSegments[target].rightZ * rightShareHere) / 256;
        target = (cameraHeld->nextSegment + 1) % courseSegmentCount;
        nextX = (courseSegments[target].leftX * cameraHeld->lane + courseSegments[target].rightX * rightShareHere) / 256;
        theAheadY = (courseSegments[target].leftY * cameraHeld->lane + courseSegments[target].rightY * rightShareHere) / 256;
        aheadZ = (courseSegments[target].leftZ * cameraHeld->lane + courseSegments[target].rightZ * rightShareHere) / 256;
        directionX = nextX - cameraHeld->x;
        forwardY = 0;
        myForwardZ = aheadZ - cameraHeld->z;
        PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
        cameraHeld->targetHeading = GetRaceDirectionAngle(directionX, myForwardZ);
        mark = courseSegments[cameraHeld->segment].modelMark;
        if (mark) {
            StartCourseModel(mark);
        }
        if (playerInRace) {
            mark = courseSegments[cameraHeld->segment].soundMark;
            if (mark) {
                mark--;
                raceSound->command = ((CourseSound *)raceCourse->sounds)[mark].command;
                for (valueIndex = 0; valueIndex < 6; valueIndex++) {
                    *(int *)((char *)raceSound + valueIndex * 4 + 4) = *(u16 *)((char *)raceCourse->sounds + mark * 16 + valueIndex * 2 + 2);
                }
                RunSoundCommand(raceSound->command, raceSound->value1, raceSound->value2, raceSound->value3, raceSound->value4, raceSound->value5, raceSound->value6, 0, 0);
            }
        }
    }
    if (cameraHeld->heading - cameraHeld->targetHeading > 0xbb8) {
        cameraHeld->heading -= 0x1000;
    }
    if (cameraHeld->heading - cameraHeld->targetHeading < -0xbb8) {
        cameraHeld->heading += 0x1000;
    }
    cameraHeld->heading = (cameraHeld->heading * 7 + cameraHeld->targetHeading) / 8;
    cameraHeld->restX += PsxSin(cameraHeld->heading) * cameraHeld->speed / 64;
    cameraHeld->restZ += -PsxCos(cameraHeld->heading) * cameraHeld->speed / 64;
    cameraHeld->x += cameraHeld->restX / 0x1000;
    cameraHeld->z += cameraHeld->restZ / 0x1000;
    cameraHeld->restX &= ~0x7ffff000;
    cameraHeld->restZ &= ~0x7ffff000;
    thisAcrossX = courseSegments[cameraHeld->nextSegment].rightX - courseSegments[cameraHeld->nextSegment].leftX;
    lineYUsed = courseSegments[cameraHeld->nextSegment].rightY - courseSegments[cameraHeld->nextSegment].leftY;
    lineZ = courseSegments[cameraHeld->nextSegment].rightZ - courseSegments[cameraHeld->nextSegment].leftZ;
    toCameraX = courseSegments[cameraHeld->nextSegment].leftX - courseSegments[cameraHeld->segment].leftX;
    fromLeftY = courseSegments[cameraHeld->nextSegment].leftY - courseSegments[cameraHeld->segment].leftY;
    ownFromLeftZ = courseSegments[cameraHeld->nextSegment].leftZ - courseSegments[cameraHeld->segment].leftZ;
    PsxOuterProduct12((ScaleWork *)&toCameraX, (ScaleWork *)&thisAcrossX, (EffectScratchWork *)&normalXHeld);
    if (normalY) {
        heightNow = ((courseSegments[chocoboRacers[watchedRacer].segment].leftX - cameraHeld->x) * normalXHeld + (courseSegments[chocoboRacers[watchedRacer].segment].leftZ - cameraHeld->z) * curNormalZ + normalY * courseSegments[chocoboRacers[watchedRacer].segment].leftY) / normalY;
        racerGroundHeight = (racerGroundHeight * 7 + heightNow) / 8;
        heightNow = ((courseSegments[cameraHeld->segment].leftX - cameraHeld->x) * normalXHeld + (courseSegments[cameraHeld->segment].leftZ - cameraHeld->z) * curNormalZ + normalY * courseSegments[cameraHeld->segment].leftY) / normalY;
    } else {
        heightNow = cameraHeld->y;
    }
    cameraHeld->y = (cameraHeld->lastHeight + heightNow) / 2;
    cameraHeld->lastHeight = cameraHeld->y;
    if (keepsUp && raceStarted) {
        ownSegmentGap = chocoboRacers[watchedRacer].segment - cameraHeld->segment;
        cameraHeld->speed = chocoboRacers[watchedRacer].speed;
        if (!chocoboRacers[watchedRacer].finished) {
            if (ownSegmentGap < 1) {
                cameraHeld->speed = 0;
            } else if (ownSegmentGap > 2) {
                cameraHeld->speed += ownSegmentGap * 150;
            }
        }
    }
}
