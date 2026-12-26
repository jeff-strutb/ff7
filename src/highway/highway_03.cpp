#include "game.h"

/* WHAT IT DOES: Would set up the data of the bikes and the truck before the program starts.
 * HOW: Calls a routine that is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00652810 ff7 InitHighwayActorFile */
void InitHighwayActorFile(void)
{
    InitHighwayActorData();
}

/* WHAT IT DOES: Would set up the data of the bikes and the truck.
 * HOW: Does nothing.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065281A ff7 InitHighwayActorData */
void InitHighwayActorData(void)
{
}

/* WHAT IT DOES: Makes Cloud, the truck and the boss of the chase.
 * HOW: Sets the first wait for enemies to 120 frames and the numbers of the models for the
 *      bursts, clears all six places for actors, and loads the models.
 * Entry: the graphics record.
 * Exit: the answer of the loading is still in the register the caller reads. */
/* @implements 0x0065281F ff7 StartHighwayActors */
void StartHighwayActors(GraphicsState *graphics)
{
    highwayActorGraphics = graphics;
    highwayEnemyCount = 0;
    highwayEnemyDelay = 120;
    burstLastModel = 142;
    flickerFirstModel = 149;
    enemyPartModel = 148;
    bossBurstLastModel = 177;
    ClearHighwayActor(0);
    ClearHighwayActor(1);
    ClearHighwayActor(2);
    ClearHighwayActor(3);
    ClearHighwayActor(4);
    ClearHighwayActor(5);
    MakeHighwayActors(graphics);
}

/* WHAT IT DOES: Moves and draws Cloud, the truck, the enemies and the boss.
 * HOW: In this order: new enemies, moves, places and poses, limits of the road, models, bursts,
 *      skeletons, collisions. The limits come after the places, so they show one frame later.
 * Entry: the place on the road the actors are counted from; the graphics record.
 * Exit: nothing. */
/* @implements 0x006528AA ff7 RunHighwayActors */
void RunHighwayActors(int viewDistance, GraphicsState *graphics)
{
    highwayActorDistance = viewDistance;
    SpawnHighwayEnemies();
    MoveHighwayActors();
    PoseHighwayActors();
    LimitHighwayActors();
    DrawHighwayActors();
    DrawHighwayBursts();
    ((Object *)&highwayActorModels)->DrawHighwayActorModels(graphics);
    CollideHighwayActors();
}

/* WHAT IT DOES: Clears one actor of the chase.
 * HOW: Sets its place, its angles and 80 words of its state to 0 and its mode to 5, not there.
 * Entry: the number of the actor.
 * Exit: nothing. */
/* @implements 0x006528E8 ff7 ClearHighwayActor */
void ClearHighwayActor(int actorNumber)
{
    int *words;
    int i;

    words = (int *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    highwayActors[actorNumber].placeX = 0;
    highwayActors[actorNumber].placeY = 0;
    highwayActors[actorNumber].placeZ = 0;
    highwayActors[actorNumber].angleX = 0;
    highwayActors[actorNumber].angleY = 0;
    highwayActors[actorNumber].angleZ = 0;
    for (i = 0; i < 80; i++) {
        words[i] = 0;
    }
    *words = 5;
}

/* WHAT IT DOES: Loads the models of the bikes, the riders and the truck.
 * HOW: Loads them all with blend mode 4 and scale 1, from the archive when it is used. Then
 *      gives each its first animation, hides it, and sets its scale to 2.3.
 * Entry: the graphics record.
 * Exit: returns 1, or 0 when a file is missing; that is written to the log. */
/* @implements 0x006529A2 ff7 LoadHighwayActorModels */
int LoadHighwayActorModels(GraphicsState *graphics)
{
    AnimatedModel *theAnimated;
    int modelNumber;
    int animationNumber;
    HighwayModelStart *entry;
    int number;
    GraphicsLoadOptions *setOptions;
    int theI;
    int optionRoom[29];

    setOptions = (GraphicsLoadOptions *)optionRoom;
    InitLoadOptions(setOptions);
    setOptions->flags |= 0x100000;
    setOptions->flags |= 0x800;
    setOptions->flags |= 0x2000000;
    SetLoadBlendMode(4, setOptions);
    setOptions->scale = 1.0f;
    if (highwayUsesArchive) {
        setOptions->fromArchive = 1;
        setOptions->archiveNumber = 8;
        setOptions->nameRoutine = 0;
    }
    if (!((Object *)&highwayActorModels)->LoadHighwayActorModelList(setOptions, graphics)) {
        LogText("ERROR: Couldn't initialize animations!!!\n");
        return 0;
    }
    for (theI = 0; theI < highwayActorModels; theI++) {
        number = theI;
        if (number < 0 || number >= highwayActorModels) {
            number = 0;
        }
        entry = (HighwayModelStart *)((int)highwayActorModelList + number * 24);
        animationNumber = highwayFirstAnimations[theI];
        entry->animationNumber = animationNumber;
        ((Object *)entry)->ShowHighwayActorModel(0);
        modelNumber = theI;
        if (modelNumber < 0 || modelNumber >= highwayActorModels) {
            modelNumber = 0;
        }
        theAnimated = (AnimatedModel *)highwayActorModelList[modelNumber].animated;
        SetModelScale(0x40133333, theAnimated);
    }
    return 1;
}

/* WHAT IT DOES: Frees the models of the bikes, the riders and the truck.
 * HOW: Hands on to the list of the models.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00652B37 ff7 FreeHighwayActors */
void FreeHighwayActors(void)
{
    ((Object *)&highwayActorModels)->FreeHighwayActorModelList();
}

/* WHAT IT DOES: Loads the models and sets up Cloud, the truck and the boss.
 * HOW: Actor 0 is Cloud, actor 1 the truck, actor 5 the boss. Each gets its kind, its place,
 *      the limits it stays in, its collision circles, its way of moving and its objects on the
 *      road. In the minigame the truck has another model and nobody riding on it. The boss
 *      starts with mode 5, so it is not there until its event, and gets 9999 hit points.
 *      Numbers of models outside the list are read as 0.
 * Entry: the graphics record.
 * Exit: returns 1, or 0 when the models could not be loaded. */
/* @implements 0x00652B46 ff7 MakeHighwayActors */
int MakeHighwayActors(GraphicsState *graphics)
{
    int bossModel;
    int theTruckRiderModel;
    int truckModel;
    int bikeNumber;
    int cloudModel;
    HighwayActorState *state;
    int skeletonFlagsHeld;
    HighwayActorDrawing *drawing;

    if (!LoadHighwayActorModels(graphics)) {
        return 0;
    }
    skeletonFlagsHeld = 0x407b;
    SetSkeletonFlags(&skeletonFlagsHeld);
    ClearHighwayActor(0);
    drawing = (HighwayActorDrawing *)highwayActorDrawing;
    state = (HighwayActorState *)&highwayActors[0].mode;
    state->mode = 0;
    state->kind = 0;
    state->partCount = 4;
    state->partLimit = 2;
    state->vehicleKind = 1;
    state->riderKind = 0;
    state->sideways = 0;
    state->forward = 0x3e800;
    state->frontLimit = 0xdac00;
    state->rearLimit = 0x1f400;
    state->spareZero = 0;
    state->spareOne = 1;
    state->frontCirclePlace = 20;
    state->rearCirclePlace = 100;
    state->frontRadius = 36;
    state->rearRadius = 36;
    state->moveForce = 48;
    state->aimChance = 48;
    drawing->rootPart = ((Object *)highwayNodes)->AddHighwayNode(97, highwayNodes, 0, 0, 0, 0, 0, 0);
    drawing->firstPart = (int)((Object *)highwayNodes)->AddHighwayNode(155, drawing->rootPart, 0, -10, 85, 0, 0, 0);
    drawing->secondPart = (int)((Object *)highwayNodes)->AddHighwayNode(149, drawing->rootPart, -80, 0, -40, 0, 0, 0);
    drawing->thirdPart = (int)((Object *)highwayNodes)->AddHighwayNode(97, drawing->rootPart, 0, 0, 0, 0, 0, 0);
    drawing->flashVehicle = 0;
    drawing->vehicleIsBright = 0;
    drawing->flashRider = 0;
    drawing->riderIsBright = 0;
    drawing->spareA = -1;
    drawing->spareB = -1;
    drawing->riderNumber = 0;
    drawing->vehicleNumber = 1;
    cloudModel = drawing->riderNumber;
    if (cloudModel < 0 || cloudModel >= highwayActorModels) {
        cloudModel = 0;
    }
    drawing->riderModel = (int)highwayActorModelList + cloudModel * 24;
    bikeNumber = drawing->vehicleNumber;
    if (bikeNumber < 0 || bikeNumber >= highwayActorModels) {
        bikeNumber = 0;
    }
    drawing->vehicleModel = (int)highwayActorModelList + bikeNumber * 24;
    ((Object *)drawing->riderModel)->ShowHighwayActorModel(1);
    ((Object *)drawing->vehicleModel)->ShowHighwayActorModel(1);
    ClearHighwayActor(1);
    drawing = (HighwayActorDrawing *)truckDrawing;
    state = (HighwayActorState *)&truckState;
    state->mode = 0;
    state->kind = 1;
    state->partCount = 3;
    state->partLimit = 3;
    if (!isHighwayMinigame) {
        state->vehicleKind = 2;
        state->riderKind = 13;
        drawing->vehicleNumber = 2;
        drawing->riderNumber = 17;
    } else {
        state->vehicleKind = 17;
        state->riderKind = 19;
        drawing->vehicleNumber = 3;
        drawing->riderNumber = -1;
    }
    state->sideways = 0;
    state->forward = 0x9c400;
    state->frontLimit = 0x9c400;
    state->rearLimit = 0x5dc00;
    state->spareOne = 1;
    state->moveChance = 0x800;
    state->moveForce = 500;
    state->frontCirclePlace = -30;
    state->rearCirclePlace = 100;
    state->frontRadius = 75;
    state->rearRadius = 75;
    drawing->rootPart = ((Object *)highwayNodes)->AddHighwayNode(97, highwayNodes, 0, 0, 0, 0, 0, 0);
    drawing->firstPart = (int)((Object *)highwayNodes)->AddHighwayNode(153, drawing->rootPart, 0, 0, 0, 0, 0, 0);
    drawing->secondPart = (int)((Object *)highwayNodes)->AddHighwayNode(154, drawing->rootPart, 0, 3, -6, 0, 0, 0);
    drawing->flashVehicle = 0;
    drawing->vehicleIsBright = 0;
    drawing->flashRider = 0;
    drawing->riderIsBright = 0;
    drawing->spareA = -1;
    drawing->spareB = -1;
    truckModel = drawing->vehicleNumber;
    if (truckModel < 0 || truckModel >= highwayActorModels) {
        truckModel = 0;
    }
    drawing->vehicleModel = (int)highwayActorModelList + truckModel * 24;
    if (drawing->riderNumber != -1) {
        theTruckRiderModel = drawing->riderNumber;
        if (theTruckRiderModel < 0 || theTruckRiderModel >= highwayActorModels) {
            theTruckRiderModel = 0;
        }
        drawing->riderModel = (int)highwayActorModelList + theTruckRiderModel * 24;
    } else {
        drawing->riderModel = 0;
    }
    ((Object *)drawing->vehicleModel)->ShowHighwayActorModel(1);
    if (drawing->riderNumber != -1) {
        ((Object *)drawing->riderModel)->ShowHighwayActorModel(1);
    }
    ClearHighwayActor(5);
    drawing = (HighwayActorDrawing *)bossDrawing;
    state = (HighwayActorState *)&bossState;
    state->mode = 0;
    state->mode = 5;
    state->kind = 10;
    state->partCount = 2;
    state->partLimit = 1;
    state->vehicleKind = 12;
    state->riderKind = 19;
    state->sideways = 0x3e800;
    state->forward = -0x1b58;
    state->frontLimit = 0x5dc00;
    state->rearLimit = 0x1f400;
    state->spareOne = 1;
    state->frontCirclePlace = -80;
    state->rearCirclePlace = 75;
    state->frontRadius = 132;
    state->rearRadius = 240;
    state->moveChance = 256;
    state->aimChance = 0x1000;
    state->moveForce = 250;
    state->longestMove = 30;
    state->hitPoints = 0x270f;
    state->fullHitPoints = state->hitPoints;
    drawing->rootPart = ((Object *)highwayNodes)->AddHighwayNode(97, highwayNodes, 0, 0, 0, 0, 0, 0);
    drawing->firstPart = (int)((Object *)highwayNodes)->AddHighwayNode(97, drawing->rootPart, 0, 0, 0, 0, 0, 0);
    drawing->vehicleNumber = 4;
    drawing->riderNumber = -1;
    drawing->flashVehicle = 0;
    drawing->vehicleIsBright = 0;
    drawing->flashRider = 0;
    drawing->riderIsBright = 0;
    drawing->spareA = -1;
    drawing->spareB = -1;
    bossModel = drawing->vehicleNumber;
    if (bossModel < 0 || bossModel >= highwayActorModels) {
        bossModel = 0;
    }
    drawing->vehicleModel = (int)highwayActorModelList + bossModel * 24;
    drawing->riderModel = 0;
    return 1;
}

/* WHAT IT DOES: Sets up an enemy on a motorcycle.
 * HOW: Gives it the values all enemies share and three objects on the road. The three enemies
 *      come from behind: on the left, in the middle and on the right. Its rider has the model
 *      of its number plus 3; the motorcycle is chosen later.
 * Entry: the number of the actor, 2 to 4.
 * Exit: the number of enemies has grown by one. */
/* @implements 0x006531FA ff7 MakeHighwayEnemy */
void MakeHighwayEnemy(int actorNumber)
{
    int riderNumber;
    HighwayEnemySetup *state;
    HighwayEnemyDrawing *drawing;

    highwayEnemyCount++;
    drawing = (HighwayEnemyDrawing *)(actorNumber * 424 + (int)highwayActorDrawing);
    state = (HighwayEnemySetup *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    state->mode = 5;
    state->kind = 2;
    state->partCount = 3;
    state->partLimit = 2;
    state->frontLimit = 0xbb800;
    state->rearLimit = 0x1f400;
    state->spareOne = 1;
    state->frontCirclePlace = 20;
    state->rearCirclePlace = 100;
    state->frontRadius = 36;
    state->rearRadius = 36;
    state->moveChance = 0x400;
    state->aimChance = 0x400;
    state->moveForce = 450;
    state->longestMove = 20;
    drawing->rootPart = (int)((Object *)highwayNodes)->AddHighwayNode(97, highwayNodes, 0, 0, 0, 0, 0, 0);
    drawing->firstPart = (int)((Object *)highwayNodes)->AddHighwayNode(155, (PsxTurnMatrix *)drawing->rootPart, 0, 0, 120, 0, 0, 0);
    drawing->secondPart = (int)((Object *)highwayNodes)->AddHighwayNode(148, (PsxTurnMatrix *)drawing->rootPart, 0, 0, 0, 0, 0, 0);
    switch (actorNumber) {
    case 2:
        state->sideways = -0xc800;
        state->forward = -0xbb800;
        break;
    case 3:
        state->sideways = 0;
        state->forward = -0xbb800;
        break;
    case 4:
        state->sideways = 0xc800;
        state->forward = -0xbb800;
    }
    drawing->riderNumber = actorNumber + 3;
    drawing->flashVehicle = 0;
    drawing->vehicleIsBright = 0;
    drawing->flashRider = 0;
    drawing->riderIsBright = 0;
    drawing->spareA = -1;
    drawing->spareB = -1;
    riderNumber = drawing->riderNumber;
    if (riderNumber < 0 || riderNumber >= highwayActorModels) {
        riderNumber = 0;
    }
    drawing->riderModel = (int)highwayActorModelList + riderNumber * 24;
}

/* WHAT IT DOES: Keeps all actors within the road.
 * HOW: Cloud and the truck are always there; the others only when their mode is not 5.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065341D ff7 LimitHighwayActors */
void LimitHighwayActors(void)
{
    LimitHighwayActor(0);
    LimitHighwayActor(1);
    if (firstEnemyMode != 5) {
        LimitHighwayActor(2);
    }
    if (secondEnemyMode != 5) {
        LimitHighwayActor(3);
    }
    if (thirdEnemyMode != 5) {
        LimitHighwayActor(4);
    }
    if (bossState != 5) {
        LimitHighwayActor(5);
    }
}

/* WHAT IT DOES: Keeps one actor within the road.
 * HOW: Takes the width of the road piece the actor is on, halves it and leaves 96 free at each
 *      side; the boss stays another 120 away. Cloud is also held between his nearest and
 *      farthest place along the road. The closer Cloud comes to a wall, the less he can lean:
 *      from 512 down to 200 on one side and down to 40 on the other.
 * Entry: the number of the actor.
 * Exit: its place is held within the limits; for Cloud the limits of the lean are set. */
/* @implements 0x00653482 ff7 LimitHighwayActor */
void LimitHighwayActor(int actorNumber)
{
    int leftRoom;
    int rightRoom;
    int piece;
    HighwayLimitedActor *actorNow;
    int sideLimitHeld;

    actorNow = (HighwayLimitedActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    piece = (highwayViewDistance + (actorNow->forward >> 8) >> 8) % 80;
    sideLimitHeld = ((*(s16 *)((char *)highwayRoad->pieces + piece * 176 + 68) >> 1) - 96) * 256;
    if (actorNumber == 5) {
        if (actorNow->sideways > sideLimitHeld - 0x7800) {
            actorNow->sideways = sideLimitHeld - 0x7800;
        }
        if (actorNow->sideways < -sideLimitHeld + 0x7800) {
            actorNow->sideways = -sideLimitHeld + 0x7800;
        }
    } else {
        if (actorNow->sideways > sideLimitHeld) {
            actorNow->sideways = sideLimitHeld;
        }
        if (actorNow->sideways < -sideLimitHeld) {
            actorNow->sideways = -sideLimitHeld;
        }
    }
    if (!actorNumber) {
        if (actorNow->forward > actorNow->frontLimit) {
            actorNow->forward = actorNow->frontLimit;
        }
        if (actorNow->forward < actorNow->rearLimit) {
            actorNow->forward = actorNow->rearLimit;
        }
        leanFrameLeast = 1;
        leanFrameMost = 36;
        if (sideLimitHeld - actorNow->sideways < 0x8000) {
            rightRoom = sideLimitHeld - actorNow->sideways;
            cloudLeanLimit = (rightRoom * 312 / 128 >> 8) + 200;
        } else if (actorNow->sideways - -sideLimitHeld < 0x8000) {
            leftRoom = actorNow->sideways - -sideLimitHeld;
            cloudLeanLimit = (leftRoom * 472 / 128 >> 8) + 40;
        } else {
            cloudLeanLimit = 512;
        }
    }
}

/* WHAT IT DOES: Lets new enemies come.
 * HOW: Once the first wait of 120 frames is over, and as long as enemies may still come, each
 *      of the three that is not there comes back with a chance of 1 in 60 a frame.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00653630 ff7 SpawnHighwayEnemies */
void SpawnHighwayEnemies(void)
{
    if (!highwayEnemiesLeave && !highwayEnemyDelay) {
        if (!(rand() % 60) && firstEnemyMode == 5) {
            StartHighwayEnemy(2);
        }
        if (!(rand() % 60) && secondEnemyMode == 5) {
            StartHighwayEnemy(3);
        }
        if (!(rand() % 60) && thirdEnemyMode == 5) {
            StartHighwayEnemy(4);
        }
    }
    if (highwayEnemyDelay > 0) {
        highwayEnemyDelay--;
    }
}

/* WHAT IT DOES: Brings an enemy into the chase.
 * HOW: Clears it and sets it up, then draws one of three kinds, each with a motorcycle of its
 *      own: kind 10 has 5 hit points, kind 11 has 60, kind 12 has 30. Then shows the rider and
 *      the motorcycle.
 * Entry: the number of the actor, 2 to 4.
 * Exit: nothing. */
/* @implements 0x006536CE ff7 StartHighwayEnemy */
void StartHighwayEnemy(int actorNumber)
{
    int bikeNumber;
    int theRiderKind;
    HighwayNewEnemy *state;
    int vehicleKind;
    int thisKind;
    HighwayNewEnemyModels *look;

    ClearHighwayActor(actorNumber);
    MakeHighwayEnemy(actorNumber);
    state = (HighwayNewEnemy *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    look = (HighwayNewEnemyModels *)(actorNumber * 424 + (int)highwayActorDrawing);
    thisKind = rand() % 3;
    switch (thisKind) {
    case 0:
        vehicleKind = actorNumber + 1;
        state->hitPoints = 5;
        state->fullHitPoints = state->hitPoints;
        look->vehicleNumber = actorNumber + 6;
        break;
    case 1:
        vehicleKind = actorNumber + 7;
        state->hitPoints = 60;
        state->fullHitPoints = state->hitPoints;
        look->vehicleNumber = actorNumber + 9;
        break;
    case 2:
        vehicleKind = actorNumber + 12;
        state->hitPoints = 30;
        state->fullHitPoints = state->hitPoints;
        look->vehicleNumber = actorNumber + 12;
        break;
    default:
        vehicleKind = actorNumber + 1;
        state->hitPoints = 40;
        state->fullHitPoints = state->hitPoints;
    }
    theRiderKind = actorNumber + 4;
    state = (HighwayNewEnemy *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    state->mode = 0;
    state->vehicleKind = vehicleKind;
    state->riderKind = theRiderKind;
    state->behaviour = thisKind + 10;
    bikeNumber = look->vehicleNumber;
    if (bikeNumber < 0 || bikeNumber >= highwayActorModels) {
        bikeNumber = 0;
    }
    look->vehicleModel = (int)highwayActorModelList + bikeNumber * 24;
    ((Object *)look->riderModel)->ShowHighwayActorModel(1);
    ((Object *)look->vehicleModel)->ShowHighwayActorModel(1);
}

/* WHAT IT DOES: Takes an actor out of the chase.
 * HOW: Hides its rider and its vehicle, sets its mode to 5 and frees its objects on the road.
 * Entry: the number of the actor.
 * Exit: nothing. */
/* @implements 0x0065389F ff7 RemoveHighwayActor */
void RemoveHighwayActor(int actorNumber)
{
    HighwayRemovedActor *state;
    int *drawing;
    int theI;

    state = (HighwayRemovedActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    drawing = (int *)(actorNumber * 424 + (int)highwayActorDrawing);
    if (drawing[2]) {
        ((Object *)drawing[2])->ShowHighwayActorModel(0);
    }
    ((Object *)drawing[3])->ShowHighwayActorModel(0);
    state->mode = 5;
    for (theI = 0; theI < state->partCount; theI++) {
        ((Object *)drawing[theI + 16])->FreeHighwayNode();
    }
}

/* WHAT IT DOES: Moves all actors that are there.
 * HOW: Cloud, the truck and the boss go first, then the three enemies.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00653926 ff7 MoveHighwayActors */
void MoveHighwayActors(void)
{
    if (highwayActors[0].mode != 5) {
        MoveHighwayActor(0);
    }
    if (truckState != 5) {
        MoveHighwayActor(1);
    }
    if (bossState != 5) {
        MoveHighwayActor(5);
    }
    if (firstEnemyMode != 5) {
        MoveHighwayEnemy(2);
    }
    if (secondEnemyMode != 5) {
        MoveHighwayEnemy(3);
    }
    if (thirdEnemyMode != 5) {
        MoveHighwayEnemy(4);
    }
}

/* WHAT IT DOES: Moves Cloud, the truck or the boss across and along the road.
 * HOW: Cloud is moved by the direction that is held: it is turned into an angle, its push is
 *      added to the speed, and the speed falls to 8/10 each frame. In mode 6 the program steers
 *      him to a line about 170 to the right of the middle. In the story he drifts ahead and to
 *      the left while his bike makes its last turn. On a path he goes along it, leans into its
 *      turns, and begins his last turn at its end, together with the truck. The truck and the
 *      boss go in a random direction for some frames, or back when they come too far to the
 *      front or the rear; the boss often aims at the truck. On a path their place is the point
 *      of the path added to the place they had before. The boss plays its last animation from
 *      the counter of the ending.
 * Entry: the number of the actor: 0, 1 or 5.
 * Exit: nothing. */
/* @implements 0x0065399D ff7 MoveHighwayActor */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void MoveHighwayActor(int actorNumber)
{
    void *theBossPath;
    int bossPositionNow;
    void *truckPath;
    int truckPositionHeld;
    void *pathAheadAt;
    int curPosition;
    void *path;
    int position;
    int directionHere;
    HighwayMovedActor *actorNow;
    int riderModel;
    int pointAheadNow[4];
    HighwayMovedDrawing *look;
    int pathPointSpace[2];
    int pointForwardKept;
    int unusedKept;

    actorNow = (HighwayMovedActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    look = (HighwayMovedDrawing *)(actorNumber * 424 + (int)highwayActorDrawing);
    switch (actorNow->kind) {
    case 0:
        if (!actorNow->pathState) {
            riderModel = look->riderModel->animated;
            if (!actorNow->swingTimer) {
                if (highwaySwing == 1) {
                    actorNow->swingTimer = 29;
                }
                if (highwaySwing == 2) {
                    actorNow->swingTimer = -29;
                }
            }
            if (highwayDirection == 1) {
                directionHere = 0xa00;
            }
            if (highwayDirection == 2) {
                directionHere = 0xc00;
            }
            if (highwayDirection == 3) {
                directionHere = 0xe00;
            }
            if (highwayDirection == 4) {
                directionHere = 0x800;
            }
            if (highwayDirection == 6) {
                directionHere = 0;
            }
            if (highwayDirection == 7) {
                directionHere = 0x600;
            }
            if (highwayDirection == 8) {
                directionHere = 0x400;
            }
            if (highwayDirection == 9) {
                directionHere = 512;
            }
            if (actorNow->mode == 6) {
                highwayInputLocked = 1;
                if (actorNow->sideways > 0xb400) {
                    highwayDirection = 4;
                    directionHere = 0x800;
                }
                if (actorNow->sideways < 0xa500) {
                    highwayDirection = 6;
                    directionHere = 0;
                }
            }
            if (!isHighwayMinigame && actorNow->spinTimer > 1) {
                actorNow->sideways -= 0x600;
                actorNow->forward += 0x800;
            }
            if (highwayDirection) {
                actorNow->sideSpeed += PsxCos(directionHere) * 0x658 >> 12;
                actorNow->forwardSpeed += PsxSin(directionHere) * 0x658 >> 11;
            }
            actorNow->sideSpeed = actorNow->sideSpeed * 8 / 10;
            actorNow->forwardSpeed = actorNow->forwardSpeed * 8 / 10;
            actorNow->sideways += actorNow->sideSpeed;
            actorNow->forward += actorNow->forwardSpeed;
            if (!highwayDirection) {
                if (actorNow->steerOrBurst > 0x3ff) {
                    actorNow->steerOrBurst -= 0xc00;
                }
                if (actorNow->steerOrBurst < -0x3ff) {
                    actorNow->steerOrBurst += 0xc00;
                }
                if (actorNow->steerOrBurst > -0x400 && actorNow->steerOrBurst < 0x400) {
                    actorNow->steerOrBurst = 0;
                }
            } else {
                actorNow->steerOrBurst += PsxCos(directionHere) >> 1;
                if (actorNow->steerOrBurst > 0x4400) {
                    actorNow->steerOrBurst = 0x4400;
                }
                if (actorNow->steerOrBurst < -0x4400) {
                    actorNow->steerOrBurst = -0x4400;
                }
                actorNow->steerReach = abs(actorNow->steerOrBurst >> 9);
            }
        } else {
            path = (void *)actorNow->path;
            position = actorNow->pathPosition;
            ((Object *)highwayCamera)->HighwayPathPoint(position, path, (HighwayPathPlace *)pathPointSpace, 1);
            pathAheadAt = (void *)actorNow->path;
            curPosition = actorNow->pathPosition + 0x80000;
            ((Object *)highwayCamera)->HighwayPathPoint(curPosition, pathAheadAt, (HighwayPathPlace *)pointAheadNow, 1);
            actorNow->lean += pointAheadNow[0] - pathPointSpace[0] >> 1;
            actorNow->lean -= (actorNow->lastPathSide - pathPointSpace[0]) * 4;
            if (actorNow->lastPathSide < pathPointSpace[0]) {
                actorNow->lean += actorNow->moveForce * 2;
            }
            if (actorNow->lastPathSide > pathPointSpace[0]) {
                actorNow->lean -= actorNow->moveForce * 2;
            }
            if (actorNow->lean > cloudLeanLimit) {
                actorNow->lean = cloudLeanLimit;
            }
            if (actorNow->lean < -cloudLeanLimit) {
                actorNow->lean = -cloudLeanLimit;
            }
            actorNow->sideways = pathPointSpace[0] * 128 + actorNow->pathBaseSide;
            actorNow->forward = pointForwardKept * 128 + actorNow->pathBaseForward;
            actorNow->lastPathSide = pathPointSpace[0];
            actorNow->pathPosition += 0x10000;
            if (actorNow->pathPosition > actorNow->pathEnd) {
                actorNow->pathState = 0;
                actorNow->mode = 0;
                highwayActors[0].partLimit--;
                highwayActors[0].spinTimer = 73;
                truckSwayTimer = 49;
            }
        }
        break;
    case 1:
        if (!actorNow->pathState) {
            if (actorNow->truckSwayOrBossAngle) {
                actorNow->moveForce = 0;
            }
            if (actorNow->forward > actorNow->frontLimit) {
                actorNow->truckMoveFrames = 1;
                actorNow->truckAngleOrBossFrames = 0xc00;
            }
            if (actorNow->forward < actorNow->rearLimit) {
                actorNow->truckMoveFrames = 1;
                actorNow->truckAngleOrBossFrames = 0x400;
            }
            if (!actorNow->truckMoveFrames) {
                if (rand() % 0x1000 < actorNow->moveChance) {
                    actorNow->truckMoveFrames = 10;
                    actorNow->truckAngleOrBossFrames = rand() % 0x1000;
                    actorNow->sideSpeed = actorNow->sideSpeed * 8 / 10;
                    actorNow->forwardSpeed = actorNow->forwardSpeed * 8 / 10;
                }
            } else {
                actorNow->truckMoveFrames--;
                actorNow->sideSpeed += PsxCos(actorNow->truckAngleOrBossFrames) * actorNow->moveForce >> 12;
                actorNow->forwardSpeed += PsxSin(actorNow->truckAngleOrBossFrames) * actorNow->moveForce >> 11;
                actorNow->sideways += actorNow->sideSpeed;
                actorNow->forward += actorNow->forwardSpeed;
                actorNow->sideSpeed = actorNow->sideSpeed * 8 / 10;
                actorNow->forwardSpeed = actorNow->forwardSpeed * 8 / 10;
                actorNow->pathBaseSide = actorNow->sideways;
                actorNow->pathBaseForward = actorNow->forward;
            }
        } else if (actorNow->pathState == 1) {
            truckPath = (void *)actorNow->path;
            truckPositionHeld = actorNow->pathPosition;
            ((Object *)highwayCamera)->HighwayPathPoint(truckPositionHeld, truckPath, (HighwayPathPlace *)pathPointSpace, 1);
            actorNow->sideways = pathPointSpace[0] * 128 + actorNow->pathBaseSide;
            actorNow->forward = pointForwardKept * 128 + actorNow->pathBaseForward;
            actorNow->pathPosition += 0x10000;
            if (actorNow->pathPosition > actorNow->pathEnd) {
                actorNow->pathState = 2;
            }
        }
        break;
    case 10:
        if (!actorNow->pathState) {
            if (!(rand() % 30)) {
                if (!actorNow->steerOrBurst) {
                    PlayHighwaySound(301, 2, 0);
                }
                actorNow->steerOrBurst = 3;
            }
            if (actorNow->forward > actorNow->frontLimit) {
                actorNow->truckAngleOrBossFrames = 1;
                actorNow->truckSwayOrBossAngle = 0xc00;
            }
            if (actorNow->forward < actorNow->rearLimit) {
                actorNow->truckAngleOrBossFrames = 1;
                actorNow->truckSwayOrBossAngle = 0x400;
            }
            if (!actorNow->truckAngleOrBossFrames) {
                if (rand() % 0x1000 < actorNow->moveChance) {
                    if (rand() % 0x1000 < actorNow->aimChance) {
                        actorNow->truckSwayOrBossAngle = AngleToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)truckDrawing);
                    } else {
                        actorNow->truckSwayOrBossAngle = rand() % 0x1000;
                    }
                    actorNow->truckAngleOrBossFrames = rand() % (actorNow->longestMove + 1);
                }
            } else {
                actorNow->truckAngleOrBossFrames--;
                actorNow->sideSpeed += PsxCos(actorNow->truckSwayOrBossAngle) * actorNow->moveForce >> 12;
                actorNow->forwardSpeed += PsxSin(actorNow->truckSwayOrBossAngle) * actorNow->moveForce >> 11;
            }
            actorNow->sideSpeed = actorNow->sideSpeed * 8 / 10;
            actorNow->forwardSpeed = actorNow->forwardSpeed * 8 / 10;
            actorNow->sideways += actorNow->sideSpeed;
            actorNow->forward += actorNow->forwardSpeed;
            actorNow->pathBaseSide = actorNow->sideways;
            actorNow->pathBaseForward = actorNow->forward;
        } else {
            if (actorNow->pathState == 1) {
                theBossPath = (void *)actorNow->path;
                bossPositionNow = actorNow->pathPosition;
                ((Object *)highwayCamera)->HighwayPathPoint(bossPositionNow, theBossPath, (HighwayPathPlace *)pathPointSpace, 1);
                actorNow->sideways = pathPointSpace[0] * 128 + actorNow->pathBaseSide;
                actorNow->forward = pointForwardKept * 128 + actorNow->pathBaseForward;
                actorNow->pathPosition += 0x10000;
                if (actorNow->pathPosition > actorNow->pathEnd) {
                    actorNow->pathState = 2;
                }
            }
            if (actorNow->endingFrame) {
                actorNow->posesVehicle = 1;
                actorNow->vehiclePose = 0;
                actorNow->vehicleFrame = actorNow->endingFrame >> 2;
                actorNow->vehicleFrame %= 11;
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Moves an enemy that is there.
 * HOW: Lets it choose its way and holds it to its farthest place in front.
 * Entry: the number of the actor.
 * Exit: nothing. */
/* @implements 0x006544A2 ff7 MoveHighwayEnemy */
void MoveHighwayEnemy(int actorNumber)
{
    HighwayHeldEnemy *actor;
    int unusedZero;

    unusedZero = 0;
    actor = (HighwayHeldEnemy *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    if (actor->mode != 5) {
        SteerHighwayEnemy(actorNumber, unusedZero);
        if (actor->forward > actor->frontLimit) {
            actor->forward = actor->frontLimit;
        }
    }
}

/* WHAT IT DOES: Places all actors that are there on the road and chooses their poses.
 * HOW: Goes through the six actors.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006544F6 ff7 PoseHighwayActors */
void PoseHighwayActors(void)
{
    if (highwayActors[0].mode != 5) {
        PoseHighwayActor(0);
    }
    if (truckState != 5) {
        PoseHighwayActor(1);
    }
    if (firstEnemyMode != 5) {
        PoseHighwayActor(2);
    }
    if (secondEnemyMode != 5) {
        PoseHighwayActor(3);
    }
    if (thirdEnemyMode != 5) {
        PoseHighwayActor(4);
    }
    if (bossState != 5) {
        PoseHighwayActor(5);
    }
}

/* WHAT IT DOES: Places an actor on the road, turns it and chooses the frame of its animation;
 *      also lets Cloud's sword strike.
 * HOW: The place on the road gives a point and angles. Cloud leans by the held direction and
 *      comes upright without one. A swing lasts 29 frames; in its middle everyone within 160 on
 *      the side of the sword is hit, and an enemy that is hit loses 50 hit points in each of
 *      these frames. The boss only makes the sound of a hit. The mark for actor 5 is never
 *      cleared. The last turn of Cloud's bike lasts 73 frames. The truck and the enemies lean
 *      by the way the road turns 4000 further on. An enemy that was hit rides on after 28
 *      frames; one that is wrecked falls back faster and faster, smokes, and is taken away
 *      after 59 frames.
 * Entry: the number of the actor.
 * Exit: the matrix of its root object, its poses and its counters are set. */
/* @implements 0x0065456D ff7 PoseHighwayActor */
void PoseHighwayActor(int actorNumber)
{
    int theDistance;
    HighwaySmokePuff *smoke;
    int ahead[4];
    int direction;
    HighwayPosedActor *state;
    int theLeanFrame;
    PsxMatrix *root;
    s8 isHit;
    s8 thisIsStriking;
    s8 anyHitHere;
    s16 turn;
    int placeXNow;
    int placeY;
    int placeZValue;
    int unusedKept;
    int look;
    int enemyValue;
    s16 anglesAhead[4];
    s16 angles[2];
    s16 roll;
    u8 curHitMarks[4];
    u8 oneFourthMark;
    int unused_kept[3];

    state = (HighwayPosedActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    root = highwayActors[actorNumber].rootPart;
    look = actorNumber * 424 + (int)highwayActorDrawing;
    switch (state->kind) {
    case 0:
        state->posesRider = 0;
        ((Object *)highwayRoad)->HighwayPlaceAt(highwayActorDistance + (state->forward >> 8), state->sideways >> 8, (HighwayEffect *)&placeXNow, (EffectScratchVector *)angles);
        if (highwayButtons & 0x20 && state->leanOrFallBack < cloudLeanLimit) {
            state->leanOrFallBack += state->leanSpeed;
        }
        if (highwayButtons & 0x10 && state->leanOrFallBack > -cloudLeanLimit) {
            state->leanOrFallBack -= state->leanSpeed;
        }
        if (!highwayDirection) {
            if (state->leanOrFallBack > state->uprightSpeed) {
                state->leanOrFallBack -= state->uprightSpeed;
            }
            if (state->leanOrFallBack < -state->uprightSpeed) {
                state->leanOrFallBack += state->uprightSpeed;
            }
            if (state->leanOrFallBack > -state->uprightSpeed && state->leanOrFallBack < state->uprightSpeed) {
                state->leanOrFallBack = 0;
            }
        }
        if (state->swingOrHitTimer) {
            state->posesRider = 1;
            if (state->swingOrHitTimer > 0) {
                state->swingOrHitTimer--;
                state->riderPose = 2;
                state->riderFrame = 29 - state->swingOrHitTimer;
            }
            if (state->swingOrHitTimer < 0) {
                state->swingOrHitTimer++;
                state->riderPose = 3;
                state->riderFrame = state->swingOrHitTimer + 29;
            }
            thisIsStriking = 0;
            if (state->swingOrHitTimer < -10 && state->swingOrHitTimer > -23) {
                thisIsStriking = 1;
            }
            if (state->swingOrHitTimer > 10 && state->swingOrHitTimer < 20) {
                thisIsStriking = 1;
            }
            if (thisIsStriking) {
                thisIsStriking = 0;
                anyHitHere = 0;
                curHitMarks[2] = 0;
                curHitMarks[3] = 0;
                oneFourthMark = 0;
                SetHighwaySoundVolume(cloudLoudness, 2);
                PlayHighwaySound(5, 2, 14);
                SetHighwaySoundPitch(0, 2);
                for (enemyValue = 2; enemyValue <= 5; enemyValue++) {
                    if (!highwayActors[enemyValue].mode || highwayActors[enemyValue].mode == 1) {
                        theDistance = DistanceToHighwayActor((HighwayActorDrawing *)highwayActorDrawing, (HighwayActorDrawing *)(enemyValue * 424 + (int)highwayActorDrawing));
                        if (theDistance < 160) {
                            direction = AngleToHighwayActor((HighwayActorDrawing *)highwayActorDrawing, (HighwayActorDrawing *)(enemyValue * 424 + (int)highwayActorDrawing));
                            if (direction < 0) {
                                direction += 0x1000;
                            }
                            isHit = 0;
                            if (state->swingOrHitTimer < 0) {
                                if (direction > 0 && direction < 900) {
                                    isHit = 1;
                                }
                                if (direction > 0xe70 && direction < 0x1000) {
                                    isHit = 1;
                                }
                            }
                            if (state->swingOrHitTimer > 0 && (direction > 0x47c && direction < 0x990)) {
                                isHit = 1;
                            }
                            if (isHit == 1) {
                                curHitMarks[enemyValue] = 1;
                                anyHitHere = 1;
                            }
                        }
                    }
                }
                if (anyHitHere == 1) {
                    SetHighwaySoundVolume(cloudLoudness, 2);
                    PlayHighwaySound(18, 2, -30);
                    SetHighwaySoundPitch(0, 2);
                    for (enemyValue = 2; enemyValue <= 4; enemyValue++) {
                        if (*(s8 *)((char *)curHitMarks + enemyValue) == 1) {
                            HitHighwayActor(enemyValue, 50);
                        }
                    }
                }
            }
        }
        if (!state->spinOrWreckTimer) {
            if (state->leanOrFallBack > cloudLeanLimit) {
                state->leanOrFallBack = cloudLeanLimit;
            }
            if (state->leanOrFallBack < -cloudLeanLimit) {
                state->leanOrFallBack = -cloudLeanLimit;
            }
            turn = state->leanOrFallBack;
            if (!(rand() % 10)) {
                state->flickers = 1;
            }
            if (!(rand() % 30)) {
                if (!state->burstTimer) {
                    PlayHighwaySound(301, 2, 0);
                }
                state->burstTimer = 3;
            }
        } else {
            turn = 0;
            if (state->spinOrWreckTimer > 1) {
                state->spinOrWreckTimer--;
            }
            state->posesRider = 1;
            state->posesVehicle = 1;
            state->riderPose = 6;
            state->riderFrame = 73 - state->spinOrWreckTimer;
            state->vehiclePose = 1;
            state->vehicleFrame = 73 - state->spinOrWreckTimer;
        }
        roll += turn;
        if (turn > -50 && turn < 50) {
            turn = 0;
        }
        theLeanFrame = (turn >> 4) + (state->steer >> 10) + 18;
        if (theLeanFrame < leanFrameLeast) {
            theLeanFrame = leanFrameLeast;
        } else if (theLeanFrame > leanFrameMost) {
            theLeanFrame = leanFrameMost;
        }
        if (turn && (!state->posesVehicle && !state->swingOrHitTimer)) {
            state->posesRider = 1;
            state->riderPose = 1;
            state->riderFrame = theLeanFrame;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)angles, root);
        root->transX = placeXNow;
        root->transY = placeY;
        root->transZ = placeZValue;
        break;
    case 1:
        ((Object *)highwayRoad)->HighwayPlaceAt(highwayActorDistance + (state->forward >> 8), state->sideways >> 8, (HighwayEffect *)&placeXNow, (EffectScratchVector *)angles);
        ((Object *)highwayRoad)->HighwayPlaceAt(highwayActorDistance + (state->forward >> 8) + 0xfa0, state->sideways >> 8, (HighwayEffect *)ahead, (EffectScratchVector *)anglesAhead);
        if (state->mode == 1) {
            if (!state->shakeTimer--) {
                state->mode = 0;
            }
            state->posesVehicle = 1;
            state->vehiclePose = 3;
            state->vehicleFrame = 18 - state->shakeTimer;
        }
        if (state->swayTimer > 1) {
            if (state->swayTimer > 2) {
                state->swayTimer--;
            }
            state->posesVehicle = 1;
            state->posesRider = 1;
            state->vehiclePose = 2;
            state->riderPose = 1;
            state->vehicleFrame = 49 - state->swayTimer;
            state->riderFrame = 49 - state->swayTimer;
        }
        turn = anglesAhead[1] - angles[1];
        if (turn > 0x800) {
            turn -= 0x1000;
        }
        if (turn < -0x800) {
            turn += 0x1000;
        }
        roll += -turn >> 1;
        PsxRotMatrixYXZ((EffectScratchVector *)angles, root);
        root->transX = placeXNow;
        root->transY = placeY;
        root->transZ = placeZValue;
        break;
    case 10:
        ((Object *)highwayRoad)->HighwayPlaceAt(highwayActorDistance + (state->forward >> 8), state->sideways >> 8, (HighwayEffect *)&placeXNow, (EffectScratchVector *)angles);
        PsxRotMatrixYXZ((EffectScratchVector *)angles, root);
        root->transX = placeXNow;
        root->transY = placeY;
        root->transZ = placeZValue;
        break;
    case 2:
        ((Object *)highwayRoad)->HighwayPlaceAt(highwayActorDistance + (state->forward >> 8), state->sideways >> 8, (HighwayEffect *)&placeXNow, (EffectScratchVector *)angles);
        ((Object *)highwayRoad)->HighwayPlaceAt(highwayActorDistance + (state->forward >> 8) + 0xfa0, state->sideways >> 8, (HighwayEffect *)ahead, (EffectScratchVector *)anglesAhead);
        turn = anglesAhead[1] - angles[1] >> 1;
        if (turn > 0x800) {
            turn -= 0x1000;
        }
        if (turn < -0x800) {
            turn += 0x1000;
        }
        roll += turn * 2;
        theLeanFrame = (turn >> 4) + 9;
        if (theLeanFrame < 1) {
            theLeanFrame = 1;
        }
        if (theLeanFrame > 17) {
            theLeanFrame = 17;
        }
        if (turn && !state->posesRider) {
            state->posesRider = 1;
            state->riderPose = 1;
            state->riderFrame = theLeanFrame;
        }
        if (state->mode == 1) {
            if (!state->swingOrHitTimer--) {
                state->mode = 0;
            }
            state->posesRider = 1;
            state->riderPose = 2;
            state->riderFrame = 28 - state->swingOrHitTimer;
            state->posesVehicle = 1;
            state->vehiclePose = 1;
            state->vehicleFrame = 28 - state->swingOrHitTimer;
        }
        if (state->mode == 2) {
            if (!state->spinOrWreckTimer--) {
                RemoveHighwayActor(actorNumber);
            }
            state->posesRider = 1;
            state->riderPose = state->wreckKind + 3;
            state->riderFrame = 59 - state->spinOrWreckTimer;
            state->posesVehicle = 1;
            state->vehiclePose = state->wreckKind + 2;
            state->vehicleFrame = 59 - state->spinOrWreckTimer;
            state->leanOrFallBack += 512;
            state->forward -= state->leanOrFallBack;
            smoke = StartHighwayEffect(placeXNow, placeY, placeZValue, 2, 170);
            smoke->angleX = angles[0];
            smoke->angleY = angles[1];
            smoke->angleZ = roll;
        }
        PsxRotMatrixYXZ((EffectScratchVector *)angles, root);
        root->transX = placeXNow;
        root->transY = placeY;
        root->transZ = placeZValue;
    }
}

/* WHAT IT DOES: Prepares the models of all actors that are there.
 * HOW: Goes through the six actors.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00655137 ff7 DrawHighwayActors */
void DrawHighwayActors(void)
{
    if (highwayActors[0].mode != 5) {
        DrawHighwayActor(0);
    }
    if (truckState != 5) {
        DrawHighwayActor(1);
    }
    if (firstEnemyMode != 5) {
        DrawHighwayActor(2);
    }
    if (secondEnemyMode != 5) {
        DrawHighwayActor(3);
    }
    if (thirdEnemyMode != 5) {
        DrawHighwayActor(4);
    }
    if (bossState != 5) {
        DrawHighwayActor(5);
    }
}

/* WHAT IT DOES: Prepares the vehicle and the rider of an actor for drawing, and draws its other
 *      objects.
 * HOW: Takes the matrix of the actor against the camera, draws the objects from number 1 up to
 *      its limit, and turns the matrix half round, since the models look the other way. A model
 *      that was hit is made brighter by 0.3 for one frame and gets its colours back in the
 *      next. Without a wished pose the next frame of the usual animation is shown, otherwise
 *      the wished frame once. Look number 19 means there is no model.
 * Entry: the number of the actor.
 * Exit: animation, frame and matrix of both models are set; they are drawn later. */
/* @implements 0x006551AE ff7 DrawHighwayActor */
void DrawHighwayActor(int actorNumber)
{
    int riderAnimated;
    int riderFrame;
    HighwayShownModel *myPosedRider;
    int myRiderAnimation;
    HighwayShownModel *riderEntry;
    HighwayShownModel *ridingRider;
    int frameCount;
    HighwayShownModel *restingRiderNow;
    int riderBonesKept;
    int skeleton;
    int animatedVehicle;
    int vehicleFrameHere;
    HighwayShownModel *posedVehicleHeld;
    int vehicleAnimationNow;
    HighwayShownModel *vehicleEntryHere;
    HighwayShownModel *ownVehicle;
    int ownVehicleFrames;
    int ownUsualAnimation;
    HighwayShownModel *vehicle;
    int myVehicleBones;
    int brightVehicleWord;
    int flash;
    int flashGreenLocal;
    int thisRiderFlashBlue;
    int thisRiderFlashAlpha;
    int vehicleFlash;
    int flashGreen;
    int oneVehicleFlashBlue;
    int curVehicleFlashAlpha;
    int thisTurnedMatrix[16];
    HighwayShownActor *state;
    int psxMatrixHere[8];
    int riderKindHeld;
    int floatMatrixStore[16];
    PsxTurnMatrix *thisMatrixPointer;
    int *drawing;
    int iHeld;
    int halfTurn[16];
    int vehicleKind;

    thisMatrixPointer = (PsxTurnMatrix *)psxMatrixHere;
    state = (HighwayShownActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    drawing = (int *)(actorNumber * 424 + (int)highwayActorDrawing);
    vehicleKind = state->vehicleKind;
    riderKindHeld = state->riderKind;
    ((Object *)highwayActors[actorNumber].rootPart)->GetHighwayNodeMatrix((PsxMatrix *)psxMatrixHere);
    thisMatrixPointer = (PsxTurnMatrix *)psxMatrixHere;
    for (iHeld = 1; iHeld < state->partLimit; iHeld++) {
        ((Object *)drawing[iHeld + 16])->DrawHighwayNode(0);
    }
    PsxMatrixToTransposedFloat(thisMatrixPointer, (Matrix4 *)floatMatrixStore);
    MakeRotationMatrixY(180.0f, (Matrix4 *)halfTurn);
    MultiplyMatrix((int)halfTurn, (int)floatMatrixStore, (int)thisTurnedMatrix);
    if (vehicleKind != 19) {
        if (drawing[6]) {
            brightVehicleWord = *(int *)drawing[3];
            RestoreSkeletonColours(brightVehicleWord, (int)highwayActorGraphics);
            drawing[6] = 0;
        } else if (drawing[7]) {
            vehicleFlash = 0x3e99999a;
            flashGreen = 0x3e99999a;
            oneVehicleFlashBlue = 0x3e99999a;
            curVehicleFlashAlpha = 0x3f800000;
            myVehicleBones = *(int *)drawing[3];
            AddSkeletonColour((int)&vehicleFlash, myVehicleBones, (int)highwayActorGraphics);
            drawing[6] = 1;
            drawing[7] = 0;
        }
        if (!state->posesVehicle) {
            ownUsualAnimation = highwayPoses[actorNumber].usualVehicleAnimation;
            vehicle = (HighwayShownModel *)drawing[3];
            vehicle->animationNumber = ownUsualAnimation;
            ownVehicle = (HighwayShownModel *)drawing[3];
            ownVehicle->frame++;
            ownVehicleFrames = *(int *)((char *)ownVehicle->animations[ownVehicle->animationNumber] + 4);
            ownVehicle->frame %= ownVehicleFrames;
        } else {
            vehicleAnimationNow = *(int *)((char *)highwayPoses + actorNumber * 56 + state->vehiclePose * 4 + 28);
            vehicleEntryHere = (HighwayShownModel *)drawing[3];
            vehicleEntryHere->animationNumber = vehicleAnimationNow;
            vehicleFrameHere = state->vehicleFrame;
            posedVehicleHeld = (HighwayShownModel *)drawing[3];
            posedVehicleHeld->frame = vehicleFrameHere;
            state->posesVehicle = 0;
        }
        animatedVehicle = *(int *)((char *)drawing[3] + 20);
        MultiplyMatrix((int)thisTurnedMatrix, (int)highwayMatrices->cameraMatrix, animatedVehicle + 100);
    }
    if (riderKindHeld != 19) {
        if (drawing[8]) {
            skeleton = *(int *)drawing[2];
            RestoreSkeletonColours(skeleton, (int)highwayActorGraphics);
            drawing[8] = 0;
        } else if (drawing[9]) {
            flash = 0x3e99999a;
            flashGreenLocal = 0x3e99999a;
            thisRiderFlashBlue = 0x3e99999a;
            thisRiderFlashAlpha = 0x3f800000;
            riderBonesKept = *(int *)drawing[2];
            AddSkeletonColour((int)&flash, riderBonesKept, (int)highwayActorGraphics);
            drawing[8] = 1;
            drawing[9] = 0;
        }
        if (!state->posesRider) {
            restingRiderNow = (HighwayShownModel *)drawing[2];
            restingRiderNow->animationNumber = 0;
            ridingRider = (HighwayShownModel *)drawing[2];
            ridingRider->frame++;
            frameCount = *(int *)((char *)ridingRider->animations[ridingRider->animationNumber] + 4);
            ridingRider->frame %= frameCount;
        } else {
            myRiderAnimation = *(int *)((char *)highwayPoses + actorNumber * 56 + state->riderPose * 4);
            riderEntry = (HighwayShownModel *)drawing[2];
            riderEntry->animationNumber = myRiderAnimation;
            riderFrame = state->riderFrame;
            myPosedRider = (HighwayShownModel *)drawing[2];
            myPosedRider->frame = riderFrame;
            state->posesRider = 0;
        }
        riderAnimated = *(int *)((char *)drawing[2] + 20);
        MultiplyMatrix((int)thisTurnedMatrix, (int)highwayMatrices->cameraMatrix, riderAnimated + 100);
    }
}

/* WHAT IT DOES: Draws the short bursts at all vehicles that are there.
 * HOW: Goes through the six actors.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065566E ff7 DrawHighwayBursts */
void DrawHighwayBursts(void)
{
    if (highwayActors[0].mode != 5) {
        DrawHighwayActorBursts(0);
    }
    if (truckState != 5) {
        DrawHighwayActorBursts(1);
    }
    if (firstEnemyMode != 5) {
        DrawHighwayActorBursts(2);
    }
    if (secondEnemyMode != 5) {
        DrawHighwayActorBursts(3);
    }
    if (thirdEnemyMode != 5) {
        DrawHighwayActorBursts(4);
    }
    if (bossState != 5) {
        DrawHighwayActorBursts(5);
    }
}

/* WHAT IT DOES: Draws the short bursts at Cloud's bike or at the boss.
 * HOW: Cloud's bike has one burst of three pictures that runs once, with sound 301, and one
 *      that shows one of three other pictures now and then. What the pictures show is not known
 *      from the code. The boss has only the first kind. The other actors have none.
 * Entry: the number of the actor.
 * Exit: nothing. */
/* @implements 0x006556E5 ff7 DrawHighwayActorBursts */
void DrawHighwayActorBursts(int actorNumber)
{
    HighwayBurstActor *actor;
    HighwayBurstParts *drawing;

    actor = (HighwayBurstActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    drawing = (HighwayBurstParts *)(actorNumber * 424 + (int)highwayActorDrawing);
    switch (actor->kind) {
    case 0:
        if (actor->burstTimer) {
            actor->burstTimer--;
            ((Object *)drawing->burstPart)->ChangeHighwayNodeModel(burstLastModel - actor->burstTimer);
            ((Object *)drawing->burstPart)->DrawHighwayNode(0);
        }
        if (actor->flickers) {
            actor->flickers = 0;
            actor->flickerStep++;
            actor->flickerStep %= 3;
            ((Object *)drawing->flickerPart)->ChangeHighwayNodeModel(flickerFirstModel + actor->flickerStep);
            ((Object *)drawing->flickerPart)->DrawHighwayNode(0);
        }
        break;
    case 10:
        if (actor->bossBurstTimer) {
            actor->bossBurstTimer--;
            ((Object *)drawing->bossBurst)->ChangeHighwayNodeModel(bossBurstLastModel - actor->bossBurstTimer);
            ((Object *)drawing->bossBurst)->DrawHighwayNode(0);
        }
    }
}

/* WHAT IT DOES: Gives the direction from one actor to another on the road.
 * HOW: Counts with the places across and along the road, not with points in space; 0 is to the
 *      right, 0x400 ahead.
 * Entry: the two actors.
 * Exit: returns the angle, 0x1000 being a full turn. */
/* @implements 0x00655833 ff7 AngleToHighwayActor */
int AngleToHighwayActor(HighwayActorDrawing *fromActor, HighwayActorDrawing *toActor)
{
    int sideDistance;
    int forwardDistance;

    sideDistance = toActor->sideways - fromActor->sideways;
    forwardDistance = toActor->forward - fromActor->forward;
    return PsxArcTan(forwardDistance, sideDistance);
}

/* WHAT IT DOES: Gives the distance between two actors.
 * HOW: Takes the places of their root objects in space.
 * Entry: the two actors.
 * Exit: returns the distance. */
/* @implements 0x00655877 ff7 DistanceToHighwayActor */
int DistanceToHighwayActor(HighwayActorDrawing *fromActor, HighwayActorDrawing *toActor)
{
    PsxTurnMatrix *secondRoot;
    int distance;
    PsxTurnMatrix *theFirstRoot;

    theFirstRoot = fromActor->rootPart;
    secondRoot = toActor->rootPart;
    distance = PsxSquareRoot0((secondRoot->transX - theFirstRoot->transX) * (secondRoot->transX - theFirstRoot->transX) + (secondRoot->transY - theFirstRoot->transY) * (secondRoot->transY - theFirstRoot->transY) + (secondRoot->transZ - theFirstRoot->transZ) * (secondRoot->transZ - theFirstRoot->transZ));
    return distance;
}

/* WHAT IT DOES: Works out where the two collision circles of an actor are.
 * HOW: Both lie on the middle line of the vehicle; they are turned and moved with it.
 * Entry: the number of the actor; the places for the two centres; a place that gets 0.
 * Exit: the two centres are set as short numbers. */
/* @implements 0x006558F9 ff7 PlaceHighwayCircles */
void PlaceHighwayCircles(s16 actorNumber, PointWork *frontCentre, PointWork *rearCentre, s16 *unusedResult)
{
    s16 myRearPoint[2];
    s16 secondZ;
    s16 frontPoint[2];
    s16 frontPointZ;
    int oneFrontPlace;
    HighwayRootShift *root;
    int thisRearPlace;

    oneFrontPlace = highwayActors[actorNumber].frontCirclePlace;
    thisRearPlace = highwayActors[actorNumber].rearCirclePlace;
    frontPoint[0] = 0;
    frontPoint[1] = 0;
    frontPointZ = oneFrontPlace;
    myRearPoint[0] = 0;
    myRearPoint[1] = 0;
    secondZ = thisRearPlace;
    *unusedResult = 0;
    root = (HighwayRootShift *)highwayActors[actorNumber].rootPart;
    PsxApplyMatrixSV((PsxMatrix *)root, (EffectScratchVector *)frontPoint, frontCentre);
    PsxApplyMatrixSV((PsxMatrix *)root, (EffectScratchVector *)myRearPoint, rearCentre);
    frontCentre->x += root->shiftX;
    frontCentre->y += root->shiftY;
    frontCentre->z += root->shiftZ;
    rearCentre->x += root->shiftX;
    rearCentre->y += root->shiftY;
    rearCentre->z += root->shiftZ;
}

/* WHAT IT DOES: Looks which actors touch each other.
 * HOW: Compares every pair of actors, each with two circles, so there are four tests; the first
 *      circles that touch count. The radius grows when a bike steers. From the two centres and
 *      the turn of the road there it works out the direction of the push. The turn of the road
 *      is looked up with the place in its raw form, not divided by 256.
 * Entry: nothing.
 * Exit: each touch is handed on with the numbers of both and the angle. */
/* @implements 0x00655A0E ff7 CollideHighwayActors */
void CollideHighwayActors(void)
{
    s16 oneSecond;
    int oneFirstSpare;
    int secondSpare;
    int myDistance;
    s16 actorNumber;
    s16 theRoadAngles[4];
    s16 actorCountHere;
    int thisSquareSum;
    int roadPlace[4];
    HighwaySecondCollider *secondActor;
    HighwayFirstCollider *firstActor;
    s16 ownSecondRear[2];
    s16 secondRearZ;
    int angleKept;
    int radiusSum;
    s16 firstRear[2];
    s16 firstRearZValue;
    s16 thisSecondFront[2];
    s16 otherFrontZ;
    s16 firstFront[2];
    s16 thisFirstFrontZ;

    actorCountHere = 6;
    for (actorNumber = 0; actorNumber < actorCountHere; actorNumber++) {
        firstActor = (HighwayFirstCollider *)(actorNumber * 424 + (int)&highwayActors[0].mode);
        if (firstActor->mode != 5) {
            PlaceHighwayCircles(actorNumber, (PointWork *)firstFront, (PointWork *)firstRear, (s16 *)&oneFirstSpare);
            for (oneSecond = actorNumber + 1; oneSecond < actorCountHere; oneSecond++) {
                secondActor = (HighwaySecondCollider *)(oneSecond * 424 + (int)&highwayActors[0].mode);
                if (secondActor->mode != 5) {
                    PlaceHighwayCircles(oneSecond, (PointWork *)thisSecondFront, (PointWork *)ownSecondRear, (s16 *)&secondSpare);
                    ((Object *)highwayRoad)->HighwayPlaceAt(highwayActorDistance + secondActor->forward, secondActor->sideways, (HighwayEffect *)roadPlace, (EffectScratchVector *)theRoadAngles);
                    angleKept = 0xffff;
                    radiusSum = firstActor->frontRadius + secondActor->frontRadius + firstActor->steerReach + secondActor->steerReach;
                    thisSquareSum = (thisSecondFront[0] - firstFront[0]) * (thisSecondFront[0] - firstFront[0]) + (thisSecondFront[1] - firstFront[1]) * (thisSecondFront[1] - firstFront[1]) + (otherFrontZ - thisFirstFrontZ) * (otherFrontZ - thisFirstFrontZ);
                    if (thisSquareSum >= 0) {
                        myDistance = PsxSquareRoot0(thisSquareSum);
                        if (myDistance < radiusSum) {
                            angleKept = PsxArcTan(otherFrontZ - thisFirstFrontZ, thisSecondFront[0] - firstFront[0]) + theRoadAngles[1] + (-0x800);
                        }
                    }
                    if (angleKept == 0xffff) {
                        radiusSum = firstActor->rearRadius + secondActor->frontRadius + firstActor->steerReach + secondActor->steerReach;
                        thisSquareSum = (thisSecondFront[0] - firstRear[0]) * (thisSecondFront[0] - firstRear[0]) + (thisSecondFront[1] - firstRear[1]) * (thisSecondFront[1] - firstRear[1]) + (otherFrontZ - firstRearZValue) * (otherFrontZ - firstRearZValue);
                        if (thisSquareSum >= 0) {
                            myDistance = PsxSquareRoot0(thisSquareSum);
                            if (myDistance < radiusSum) {
                                angleKept = PsxArcTan(otherFrontZ - firstRearZValue, thisSecondFront[0] - firstRear[0]) + theRoadAngles[1] + (-0x800);
                            }
                        }
                    }
                    if (angleKept == 0xffff) {
                        radiusSum = firstActor->frontRadius + secondActor->rearRadius + firstActor->steerReach + secondActor->steerReach;
                        thisSquareSum = (ownSecondRear[0] - firstFront[0]) * (ownSecondRear[0] - firstFront[0]) + (ownSecondRear[1] - firstFront[1]) * (ownSecondRear[1] - firstFront[1]) + (secondRearZ - thisFirstFrontZ) * (secondRearZ - thisFirstFrontZ);
                        if (thisSquareSum >= 0) {
                            myDistance = PsxSquareRoot0(thisSquareSum);
                            if (myDistance < radiusSum) {
                                angleKept = PsxArcTan(secondRearZ - thisFirstFrontZ, ownSecondRear[0] - firstFront[0]) + theRoadAngles[1] + (-0x800);
                            }
                        }
                    }
                    if (angleKept == 0xffff) {
                        radiusSum = firstActor->rearRadius + secondActor->rearRadius + firstActor->steerReach + secondActor->steerReach;
                        thisSquareSum = (ownSecondRear[0] - firstRear[0]) * (ownSecondRear[0] - firstRear[0]) + (ownSecondRear[1] - firstRear[1]) * (ownSecondRear[1] - firstRear[1]) + (secondRearZ - firstRearZValue) * (secondRearZ - firstRearZValue);
                        if (thisSquareSum >= 0) {
                            myDistance = PsxSquareRoot0(thisSquareSum);
                            if (myDistance < radiusSum) {
                                angleKept = PsxArcTan(secondRearZ - firstRearZValue, ownSecondRear[0] - firstRear[0]) + theRoadAngles[1] + (-0x800);
                            }
                        }
                    }
                    if (angleKept != 0xffff) {
                        BumpHighwayActors(actorNumber, oneSecond, angleKept);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Pushes two actors apart that touch, and deals out the harm.
 * HOW: Both get a speed of 5000 away from each other; Cloud only half of it. An enemy that
 *      touches the boss is pushed twice as hard and the boss not at all. Any touch but the one
 *      of Cloud and the truck makes sound 145. An enemy that runs into a wrecked one loses 15
 *      hit points. Whoever touches the truck hurts those on it. Cloud loses 64 against anyone
 *      but the truck, and an enemy he touches loses 1. Whoever touches the boss loses 20; that
 *      does nothing to Cloud.
 * Entry: the numbers of the two actors, the lower one first; the angle of the push.
 * Exit: nothing. */
/* @implements 0x00655E31 ff7 BumpHighwayActors */
void BumpHighwayActors(s16 first, s16 second, int angle)
{
    int sidePush;
    int forwardPush;
    int makesSound;

    makesSound = 0;
    if (!first && second != 1) {
        makesSound = 1;
    }
    if (first == 1 && second != 1) {
        makesSound = 1;
    }
    if (makesSound == 1) {
        PlayHighwaySound(145, 2, 5);
        SetHighwaySoundVolume(111, 2);
        SetHighwaySoundPitch(0, 2);
    }
    angle %= 0x1000;
    if (angle < 0) {
        angle += 0x1000;
    }
    forwardPush = PsxSin(angle) * 0x1388 >> 11;
    sidePush = PsxCos(angle) * 0x1388 >> 12;
    if (first) {
        highwayActors[first].sideSpeed = sidePush;
        highwayActors[first].forwardSpeed = forwardPush;
    } else {
        highwayActors[first].sideSpeed = sidePush >> 1;
        highwayActors[first].forwardSpeed = forwardPush >> 1;
    }
    highwayActors[second].sideSpeed = -sidePush;
    highwayActors[second].forwardSpeed = -forwardPush;
    if (first > 1 && second == 5) {
        highwayActors[first].sideSpeed = sidePush * 2;
        highwayActors[first].forwardSpeed = forwardPush * 2;
        highwayActors[second].sideSpeed = 0;
        highwayActors[second].forwardSpeed = 0;
    }
    if (highwayActors[second].mode == 2 && (highwayActors[first].mode != 2 && (first > 1 && second > 1))) {
        HitHighwayActor(first, 15);
    }
    if (highwayActors[first].mode == 2 && (highwayActors[second].mode != 2 && (first > 1 && second > 1))) {
        HitHighwayActor(second, 15);
    }
    if (first == 1 && second) {
        HitHighwayTruck(second, angle);
    }
    if (!first) {
        if (second != 1) {
            HurtHighwayParty(0, 64);
        }
        if (highwayActors[second].mode != 2 && second != 1) {
            HitHighwayActor(second, 1);
        }
    }
    if (second == 5) {
        HitHighwayActor(first, 20);
    }
}

/* WHAT IT DOES: Takes hit points from an enemy, or shakes the truck.
 * HOW: Nothing happens to Cloud here. The truck is shaken for 18 frames; the angle it works out
 *      is not used. An enemy that still has hit points loses some and flashes; one that has
 *      none left is wrecked: 500 points, sound 312, one of three wreck animations over 59
 *      frames. If other enemies are there and the camera is behind Cloud, the camera flies
 *      along path 3 or 4 for a moment.
 * Entry: the number of the actor; the hit points to take.
 * Exit: nothing. */
/* @implements 0x006560F0 ff7 HitHighwayActor */
void HitHighwayActor(int actorNumber, int damage)
{
    int cameraKind;
    int unusedAngle;
    HighwayHitActor *actorPtr;
    HighwayHitDrawing *look;

    actorPtr = (HighwayHitActor *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    look = (HighwayHitDrawing *)(actorNumber * 424 + (int)highwayActorDrawing);
    switch (actorPtr->kind) {
    case 0:
        break;
    case 1:
        unusedAngle = AngleToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)truckDrawing);
        actorPtr->mode = 1;
        actorPtr->shakeTimer = 18;
        break;
    case 2:
        if (actorPtr->hitPoints < 1) {
            highwayScore += 500;
            PlayHighwaySound(312, 1, 10);
            actorPtr->mode = 2;
            actorPtr->wreckKind = rand() % 3;
            actorPtr->wreckTimer = 59;
            actorPtr->fallBackSpeed = 0;
            actorPtr->partLimit--;
            if (highwayEnemyCount != 1) {
                cameraKind = highwayCamera->kind;
                if (cameraKind == 1) {
                    ((Object *)highwayCamera)->StartHighwayCameraPath(rand() % 2 + 3, 4, 0x9c40);
                }
            }
            highwayEnemyCount--;
        } else {
            actorPtr->hitPoints -= damage;
            actorPtr->mode = 1;
            actorPtr->hitTimer = 28;
            look->flashRider = 1;
        }
    }
}

/* WHAT IT DOES: Hurts one of those on the truck when something runs into it.
 * HOW: Takes 50 points off the score when there are any. The angle of the push says which of
 *      the four quarters was hit: Aerith, Tifa, Barret or Red XIII loses 400 hit points. The
 *      truck flashes.
 * Entry: the number of the actor that hit it, which is not used; the angle of the push.
 * Exit: nothing. */
/* @implements 0x00656280 ff7 HitHighwayTruck */
void HitHighwayTruck(int attacker, int angle)
{
    HighwayActorDrawing *truck;

    truck = (HighwayActorDrawing *)truckDrawing;
    if (highwayScore > 0) {
        highwayScore -= 50;
    }
    angle += 0x800;
    angle %= 0x1000;
    if (angle >= 0 && angle < 0x400) {
        HurtHighwayParty(2, 400);
    }
    if (angle >= 0x400 && angle < 0x800) {
        HurtHighwayParty(3, 400);
    }
    if (angle >= 0x800 && angle < 0xc00) {
        HurtHighwayParty(1, 400);
    }
    if (angle >= 0xc00 && angle < 0x1000) {
        HurtHighwayParty(4, 400);
    }
    truck->flashVehicle = 1;
}

/* WHAT IT DOES: Lets an enemy choose its way and moves it.
 * HOW: An enemy that leaves falls back and is taken away far behind. Kind 10 rides at the
 *      truck, and away from Cloud when he is close and swings his sword. Kind 11 rides straight
 *      at the truck. Kind 12 rides at the truck too, but with a chance of 1 in 100 a frame it
 *      goes for Cloud for up to 90 frames, aiming a little beside him. An enemy that was hit
 *      has no push of its own, but for kind 10 the push is set again by the number of enemies.
 *      Behind its rearmost place every enemy rides ahead. The speed falls to 8/10 each frame.
 * Entry: the number of the actor; a value that is not used.
 * Exit: nothing. */
/* @implements 0x00656350 ff7 SteerHighwayEnemy */
void SteerHighwayEnemy(int actorNumber, int unusedValue)
{
    HighwaySteeredEnemy *actor;
    int cloudAngle;
    int cloudDistance;
    int curTruckDistance;
    int unusedZero;
    int force;
    int truckAngleHere;

    unusedZero = 0;
    actor = (HighwaySteeredEnemy *)(actorNumber * 424 + (int)&highwayActors[0].mode);
    if (actor->leaves) {
        force = 0xfa0;
        actor->moveAngle = 0xc00;
        actor->sideSpeed += PsxCos(actor->moveAngle) * force >> 12;
        actor->forwardSpeed += PsxSin(actor->moveAngle) * force >> 11;
        actor->sideSpeed = actor->sideSpeed * 8 / 10;
        actor->forwardSpeed = actor->forwardSpeed * 8 / 10;
        actor->sideways += actor->sideSpeed;
        actor->forward += actor->forwardSpeed;
        if (actor->forward < -0x1388) {
            RemoveHighwayActor(actorNumber);
        }
    } else {
        switch (actor->behaviour) {
        case 10:
            force = 1000;
            if (actor->mode == 1) {
                force = 0;
            }
            truckAngleHere = AngleToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)truckDrawing);
            cloudAngle = AngleToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)highwayActorDrawing);
            curTruckDistance = DistanceToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)truckDrawing);
            cloudDistance = DistanceToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)highwayActorDrawing);
            switch (highwayEnemyCount) {
            case 1:
                force = 1000;
                actor->moveAngle = truckAngleHere;
            case 2:
                force = 1000;
                actor->moveAngle = truckAngleHere;
            case 3:
                force = 1000;
                actor->moveAngle = truckAngleHere;
            }
            if (cloudDistance < 500 && highwayActors[0].swingTimer) {
                force = 0x514;
                actor->moveAngle = cloudAngle + 0x800;
            }
            if (actor->rearLimit > actor->forward) {
                force = 0x7d0;
                actor->moveAngle = 0x400;
            }
            actor->sideSpeed += PsxCos(actor->moveAngle) * force >> 12;
            actor->forwardSpeed += PsxSin(actor->moveAngle) * force >> 11;
            actor->sideSpeed = actor->sideSpeed * 8 / 10;
            actor->forwardSpeed = actor->forwardSpeed * 8 / 10;
            actor->sideways += actor->sideSpeed;
            actor->forward += actor->forwardSpeed;
            break;
        case 11:
            force = 800;
            if (actor->mode == 1) {
                force = 0;
            }
            actor->moveAngle = AngleToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)truckDrawing);
            if (actor->rearLimit > actor->forward) {
                force = 0x7d0;
                actor->moveAngle = 0x400;
            }
            actor->sideSpeed += PsxCos(actor->moveAngle) * force >> 12;
            actor->forwardSpeed += PsxSin(actor->moveAngle) * force >> 11;
            actor->sideSpeed = actor->sideSpeed * 8 / 10;
            actor->forwardSpeed = actor->forwardSpeed * 8 / 10;
            actor->sideways += actor->sideSpeed;
            actor->forward += actor->forwardSpeed;
            break;
        case 12:
            force = 800;
            if (actor->mode == 1) {
                force = 0;
            }
            truckAngleHere = AngleToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)truckDrawing);
            cloudAngle = AngleToHighwayActor((HighwayActorDrawing *)(actorNumber * 424 + (int)highwayActorDrawing), (HighwayActorDrawing *)highwayActorDrawing);
            if (!actor->chaseTimer && !(rand() % 100)) {
                actor->chaseTimer = rand() % 90;
            }
            if (!actor->chaseTimer) {
                actor->moveAngle = truckAngleHere;
            } else {
                actor->moveAngle = cloudAngle + 512;
                actor->chaseTimer--;
            }
            if (actor->rearLimit > actor->forward) {
                force = 0x7d0;
                actor->moveAngle = 0x400;
            }
            actor->sideSpeed += PsxCos(actor->moveAngle) * force >> 12;
            actor->forwardSpeed += PsxSin(actor->moveAngle) * force >> 11;
            actor->sideSpeed = actor->sideSpeed * 8 / 10;
            actor->forwardSpeed = actor->forwardSpeed * 8 / 10;
            actor->sideways += actor->sideSpeed;
            actor->forward += actor->forwardSpeed;
        }
        if (actor->forward > actor->frontLimit) {
            actor->forward = actor->frontLimit;
        }
    }
}
