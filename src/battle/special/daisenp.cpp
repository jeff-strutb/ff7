#include "game.h"

/* WHAT IT DOES: Loads the drawings of the great whirlwind: one sprite from the folder
 *      special/daisenp.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x00531360 ff7 LoadGreatWhirlwindDrawings */
void LoadGreatWhirlwindDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !whirlwindDrawings) {
        fileCount = 1;
        files = whirlwindFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("special/daisenp", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&whirlwindDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the great whirlwind, an attack of an enemy, as one that stays at the
 *      targets.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x005313F0 ff7 PlayGreatWhirlwind */
void PlayGreatWhirlwind(int targetMask, int attacker)
{
    greatWhirlwindMoves = 0;
    LoadGreatWhirlwindDrawings();
    StartGreatWhirlwind(targetMask, attacker);
}

/* WHAT IT DOES: Starts the great whirlwind, an attack of an enemy, as one that wanders past the
 *      targets.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x00531414 ff7 PlayMovingGreatWhirlwind */
void PlayMovingGreatWhirlwind(int targetMask, int attacker)
{
    greatWhirlwindMoves = 1;
    LoadGreatWhirlwindDrawings();
    StartGreatWhirlwind(targetMask, attacker);
}

/* WHAT IT DOES: Remembers the targets and starts the task and the sound of the great whirlwind.
 * HOW: Starts the task that changes the packet buffer of the effects each frame. The sound
 *      comes from the side of the targets.
 * Entry: the mask of the targets and the acting actor, who is not used.
 * Exit: nothing. */
/* @implements 0x00531438 ff7 StartGreatWhirlwind */
void StartGreatWhirlwind(int targetMask, int attacker)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)BeginGreatWhirlwind);
    greatWhirlwindTargets = targetMask;
    greatWhirlwindNextPlace = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targetMask), 362);
}

/* WHAT IT DOES: Sets up the place, the size and the way of the great whirlwind.
 * HOW: Runs once and ends itself. A whirlwind that stays stands at the middle of the targets.
 *      One that wanders starts at a random place off that middle and passes it to the place
 *      opposite in 60 frames; the direction along the way and the one across it are kept, for
 *      it sways as it goes.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the main task is started. */
/* @implements 0x00531496 ff7 BeginGreatWhirlwind */
void BeginGreatWhirlwind(void)
{
    MovingEffectTask *task;
    int range;
    s16 farPlaceRoom[2];
    s16 endPlaceZ;
    int spread;
    s16 startPlace[2];
    s16 startOffsetZ;
    int unused;
    int distance;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunGreatWhirlwind)];
    GetTargetsCentre(greatWhirlwindTargets, (PointWork *)((int)task + 4));
    task->y = 0;
    if (greatWhirlwindMoves) {
        task->stepX = rand() % 0x1000;
        task->stepY = rand() % 96 + 72;
        task->stepZ = 0xd80;
        task->valueB = task->stepZ * 2;
        task->valueC = 0x2507;
        spread = 0x7e0;
        range = spread * 2;
        startPlace[0] = (rand() % range - spread) * 3;
        startOffsetZ = (rand() % range - spread) * 3;
        farPlaceRoom[0] = task->x - startPlace[0];
        farPlaceRoom[1] = 0;
        endPlaceZ = task->z - startOffsetZ;
        startPlace[0] = task->x + startPlace[0];
        startPlace[1] = 0;
        startOffsetZ = task->z + startOffsetZ;
        *(int *)&greatWhirlwindPathX = *(int *)startPlace;
        *(int *)&greatWhirlwindPathZ = *(int *)&startOffsetZ;
        *(Block8 *)((char *)task + 4) = *(Block8 *)&greatWhirlwindPathX;
        greatWhirlwindAlongX = farPlaceRoom[0] - startPlace[0];
        greatWhirlwindAlongY = 0;
        greatWhirlwindAlongZ = endPlaceZ - startOffsetZ;
        distance = PsxVectorNormal((EffectScratchWork *)&greatWhirlwindAlongX, (EffectScratchWork *)&greatWhirlwindAlongX);
        distance = PsxSquareRoot0(distance) / 60;
        greatWhirlwindAcrossX = -greatWhirlwindAlongZ;
        greatWhirlwindAcrossY = 0;
        greatWhirlwindAcrossZ = greatWhirlwindAlongX;
        greatWhirlwindStepX = distance * greatWhirlwindAlongX >> 12;
        greatWhirlwindStepY = 0;
        greatWhirlwindStepZ = distance * greatWhirlwindAlongZ >> 12;
        task->valueD = distance;
    } else {
        task->stepZ = 0x900;
        task->valueB = task->stepZ * 2;
        task->valueC = 0x1ea0;
    }
    *(Block8 *)&greatWhirlwindMiddleX = *(Block8 *)((char *)task + 4);
}

/* WHAT IT DOES: Runs the great whirlwind frame by frame.
 * HOW: In each of the frames 2 to 44 four places in the dust around it are filled, five when it
 *      wanders, and one task starts that draws four of them. In frames 5 to 49 three puffs a
 *      frame start to climb around the middle. The stage gets half black in 8 frames and light
 *      again from frame 48 on. A wandering whirlwind sways to both sides of its way with a
 *      sine. Frame 55 tells the battle of the hits; the task ends at 60.
 * Entry: none; reads the running effect task.
 * Exit: nothing; the level goes to stageFadeLevel. */
/* @implements 0x005316EB ff7 RunGreatWhirlwind */
void RunGreatWhirlwind(void)
{
    MovingEffectTask *thisTask;
    MovingEffectTask *newTask;
    int sizeFactor;
    int place;
    int swaySine;
    int placeCount;
    s16 level;

    if (battlePaused) {
    } else {
        thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (thisTask->frame > 1 && thisTask->frame < 45) {
            place = greatWhirlwindNextPlace;
            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatWhirlwindDust)];
            newTask->valueD = place;
            placeCount = (greatWhirlwindMoves != 0) + 4;
            for (swaySine = 0; swaySine < placeCount; swaySine++) {
                sizeFactor = rand() % 0x1000 + 0x800;
                greatWhirlwindDustPlaces[place].x = thisTask->x + rand() % thisTask->valueB - thisTask->stepZ;
                greatWhirlwindDustPlaces[place].y = 0;
                greatWhirlwindDustPlaces[place].z = thisTask->z + rand() % thisTask->valueB - thisTask->stepZ;
                greatWhirlwindDustPlaces[place].size = thisTask->valueC * sizeFactor >> 12;
                place++;
                if (place >= 311) {
                    place = 0;
                }
            }
            greatWhirlwindNextPlace = place;
        }
        if (thisTask->frame > 4 && thisTask->frame < 50) {
            for (swaySine = 0; swaySine < 3; swaySine++) {
                sizeFactor = rand() % 0xa00 + 0xc00;
                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGreatWhirlwindPuff)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)thisTask + 4);
                newTask->stepX = (greatWhirlwindNextPlace + swaySine & 0xfff) * 64;
                newTask->stepY = rand() % 28 + 32;
                newTask->stepZ = thisTask->valueC * sizeFactor >> 12;
                if (greatWhirlwindMoves) {
                    newTask->valueB = rand() % 110 + 32;
                    newTask->valueC = -(rand() % 220 + 400);
                    newTask->stepC = rand() % 80 + 100;
                } else {
                    newTask->valueB = rand() % 180 + 48;
                    newTask->valueC = -(rand() % 260 + 500);
                    newTask->stepC = rand() % 100 + 120;
                }
            }
        }
        if (thisTask->frame < 8) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            level = thisTask->frame * 256;
        } else if (thisTask->frame >= 48) {
            level = 0x800 - (thisTask->frame - 48) * 170;
        } else {
            level = 0x800;
        }
        if (thisTask->frame == 55) {
            for (swaySine = 0; swaySine < 10; swaySine++) {
                if (greatWhirlwindTargets & 1 << swaySine) {
                    ShowTargetHit(swaySine);
                }
            }
        }
        if (thisTask->frame >= 60) {
            level = 0;
            thisTask->state = 0xffff;
        }
        stageFadeLevel = level;
        if (greatWhirlwindMoves) {
            greatWhirlwindPathX += greatWhirlwindStepX;
            greatWhirlwindPathY = 0;
            greatWhirlwindPathZ += greatWhirlwindStepZ;
            swaySine = PsxSin(thisTask->stepX);
            thisTask->stepX += thisTask->stepY;
            place = thisTask->valueD * 8;
            sizeFactor = place * swaySine >> 12;
            thisTask->x = (sizeFactor * greatWhirlwindAcrossX >> 12) + greatWhirlwindPathX;
            thisTask->y = 0;
            thisTask->z = (sizeFactor * greatWhirlwindAcrossZ >> 12) + greatWhirlwindPathZ;
        }
        *(Block8 *)&greatWhirlwindMiddleX = *(Block8 *)((char *)thisTask + 4);
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a puff that climbs around the middle of the great whirlwind.
 * HOW: The puff goes round by stepY a frame, away from the middle by stepC, which grows by a
 *      sixteenth, and up by valueC. Plays the sprite once, 12 frames.
 * Entry: none; reads the running effect task; stepX is the angle, stepZ the size, valueB the
 *        distance from the middle.
 * Exit: nothing. */
/* @implements 0x00531B80 ff7 DrawGreatWhirlwindPuff */
void DrawGreatWhirlwindPuff(void)
{
    int matrix[8];
    MovingEffectTask *task;
    s16 place[2];
    s16 pointZ;
    s16 turn[2];
    s16 oneTurnZ;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    greatWhirlwindPuffFrame = task->frame;
    turn[0] = 0;
    turn[1] = task->stepX;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)matrix);
    place[0] = task->valueB;
    place[1] = 0;
    pointZ = 0;
    PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)place, (PointWork *)place);
    place[0] += task->x;
    place[1] += task->y;
    pointZ += task->z;
    PlaceScaledBillboard((EffectScratchVector *)place, task->stepZ, -(task->stepZ >> 2));
    greatWhirlwindPuffAnimation = GetSecondOfSet(0, whirlwindDrawings);
    greatWhirlwindPuffTexture = GetSpriteOfSet(0, whirlwindDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatWhirlwindPuffAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->y += task->valueC;
        task->stepX -= task->stepY;
        task->stepZ += task->stepZ >> 8;
        task->valueB += task->stepC;
        task->stepC += task->stepC >> 4;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws four puffs of the dust on the ground and draws them in towards the
 *      middle.
 * HOW: Each frame a puff goes a thirty-second of the way to the present middle of the
 *      whirlwind. Plays the sprite once, 12 frames.
 * Entry: none; reads the running effect task; valueD is the first of the places.
 * Exit: nothing. */
/* @implements 0x00531D45 ff7 DrawGreatWhirlwindDust */
void DrawGreatWhirlwindDust(void)
{
    ShownEffectTask *task;
    int directionX;
    int directionY;
    int inwardZ;
    int unused;
    int distance;
    int curPlace;
    int indexKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    greatWhirlwindDustFrame = task->frame;
    curPlace = task->valueD;
    greatWhirlwindDustAnimation = GetSecondOfSet(0, whirlwindDrawings);
    greatWhirlwindDustTexture = GetSpriteOfSet(0, whirlwindDrawings);
    for (indexKept = 0; indexKept < 4; indexKept++) {
        if (!battlePaused) {
            directionX = greatWhirlwindMiddleX - greatWhirlwindDustPlaces[curPlace].x;
            directionY = greatWhirlwindMiddleY - greatWhirlwindDustPlaces[curPlace].y;
            inwardZ = greatWhirlwindMiddleZ - greatWhirlwindDustPlaces[curPlace].z;
            distance = PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            distance = PsxSquareRoot0(distance) >> 5;
            greatWhirlwindDustPlaces[curPlace].x += distance * directionX >> 12;
            greatWhirlwindDustPlaces[curPlace].y += distance * directionY >> 12;
            greatWhirlwindDustPlaces[curPlace].z += distance * inwardZ >> 12;
        }
        PlaceScaledBillboard((EffectScratchVector *)((int)&greatWhirlwindDustPlaces[0].x + curPlace * 8), greatWhirlwindDustPlaces[curPlace].size, -(greatWhirlwindDustPlaces[curPlace].size >> 2));
        effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&greatWhirlwindDustAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        curPlace++;
        if (curPlace >= 311) {
            curPlace = 0;
        }
    }
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
