#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KAHUN,
 *      pollen, unless they are there already.
 * HOW: Asks for the 3 files of the folder SPECIAL/KAHUN with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00542650 ff7 LoadKahunDrawings */
void LoadKahunDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !kahunSet) {
        fileCount = 3;
        drawings = kahunFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KAHUN", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kahunSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that blows pollen at its target, from
 *      the ninth attach part of the attacker. The game's name for its files is KAHUN, pollen.
 * HOW: Sets the attach part, the packet pointer and the brightness of the cone, loads the
 *      drawings, starts the effect on each target with 4 frames between them and plays sound
 *      105.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005426E0 ff7 StartKahunEffect */
void StartKahunEffect(int targets, int attacker)
{
    kahunAttachPart = 8;
    kahunPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    kahunConeBrightness = 0;
    LoadKahunDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartKahunOnTarget);
    PlayBattleSoundAtActor(105, attacker, 64);
}

/* WHAT IT DOES: Starts the pollen of the Kahun attack for one target.
 * HOW: The task gets the place of the chosen attach part of the attacker, the middle of the
 *      target and its number. All 200 grains are marked as free, which every target shares.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054272E ff7 StartKahunOnTarget */
void StartKahunOnTarget(int victim, int attacker)
{
    EffectTask *task;
    s16 i;

    task = &effectTasks[StartEffectTask((int)RunKahun)];
    GetActorBonePosition(attacker, *(s8 *)((char *)battleActorStates + attacker * 6892 + kahunAttachPart + 43), (PointWork *)((int)task + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)task + 12));
    task->target = victim;
    for (i = 0; i < 200; i++) {
        kahunGrains[i].inUse = 0;
    }
}

/* WHAT IT DOES: Runs the Kahun attack on one target frame by frame.
 * HOW: Frame 0 starts the cloud of grains, a cone from the attacker to the target and a haze
 *      over the screen. The target is hit on frame 40; from frame 33 to 43 two puffs a frame
 *      appear round it. Ends after 50 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005427DE ff7 RunKahun */
void RunKahun(void)
{
    MovingEffectTask *child;
    s16 i;
    int notUsed[2];
    s16 oneDistance;
    MovingEffectTask *effect;
    s16 wayX;
    s16 gapZ;
    s16 heading;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            heading = PsxArcTan(effect->stepX - effect->x, effect->stepZ - effect->z);
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunKahunGrains)];
            child->x = effect->x;
            child->y = effect->y;
            child->z = effect->z;
            child->stepX = (effect->stepX - effect->x) / 20;
            child->stepY = 0;
            child->stepZ = (effect->stepZ - effect->z) / 20;
            child->valueC = heading;
            child->stepD = 0;
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKahunCone)];
            child->x = effect->x;
            child->y = effect->y;
            child->z = effect->z;
            child->stepZ = 0x400;
            child->stepY = heading - 0x400;
            wayX = effect->stepX - effect->x;
            gapZ = effect->stepZ - effect->z;
            oneDistance = PsxSquareRoot0(wayX * wayX + gapZ * gapZ);
            child->valueD = oneDistance * 0x1500 / 0xaf0;
            child->stepD = 0;
        }
        if (!effect->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKahunHaze)];
            child->x = 0;
            child->y = 0xff9c;
            child->z = 0x7d0;
            child->valueD = 0xf00;
            child->valueC = 6;
            child->stepC = 0;
        }
        if (effect->frame == 40) {
            ShowTargetHit(effect->target);
        }
        if (effect->frame > 32 && effect->frame < 44) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKahunPuff)];
                child->x = effect->stepX + rand() % 0x578 + (-700);
                child->y = effect->stepY + rand() % 0x578 + (-700);
                child->z = effect->stepZ + rand() % 0x578 + (-700);
            }
        }
        effect->frame++;
        if (effect->frame == 50) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff of pollen round the target of the Kahun attack.
 * HOW: The picture faces the camera at one and a half times its size, shows one frame after the
 *      other and ends after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00542B1E ff7 DrawKahunPuff */
void DrawKahunPuff(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    kahunPuffSprite = GetSecondOfSet(1, kahunSet);
    kahunPuffTexture = GetSpriteOfSet(1, kahunSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    kahunPuffFrame = task->frame;
    kahunPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kahunPuffSprite, battleOrderingTable + 112, 12, kahunPacketPointer);
    if (!battlePaused && kahunPuffSprite) {
        task->frame++;
        if (task->frame >= kahunPuffSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the haze of the Kahun attack over the screen.
 * HOW: The picture keeps its place in front of the camera and drifts slowly. It gets brighter
 *      for 8 frames, darker from frame 38 and ends after 45. Stands still while the battle is
 *      paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00542BEF ff7 DrawKahunHaze */
void DrawKahunHaze(void)
{
    ShownEffectTask *task;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    Matrix matrix = {0x1000, 0, 0,  0, 0x1000, 0,  0, 0, 0x1000};
    kahunHazeSprite = GetSecondOfSet(2, kahunSet);
    kahunHazeTexture = GetSpriteOfSet(2, kahunSet);
    scaleZ = task->valueD;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)&matrix, (ScaleWork *)&scaleX);
    *(int *)((char *)&matrix + 18) = task->x;
    *(int *)((char *)&matrix + 22) = task->y;
    *(int *)((char *)&matrix + 26) = task->z;
    PsxSetRotMatrix((PsxTurnMatrix *)&matrix);
    PsxSetTransMatrix((PsxMatrixNode *)&matrix);
    kahunHazeBlue = task->stepC * 12;
    kahunHazeGreen = kahunHazeBlue;
    kahunHazeRed = kahunHazeGreen;
    kahunPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kahunHazeSprite, battleOrderingTable + 112, 12, kahunPacketPointer);
    if (battlePaused) {
        return;
    }
    task->x += task->valueC;
    task->y += task->valueC;
    if (task->frame < 8) {
        task->stepC++;
    }
    if (task->frame > 37) {
        task->stepC--;
    }
    task->frame++;
    if (task->frame == 45) {
        task->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves the grains of pollen of the Kahun attack.
 * HOW: Draws them all. From frame 1 to 24 eight new grains a frame get a random angle and
 *      distance from the axis. Every grain turns about the axis and is free again after 25
 *      frames. Ends when the last grain is gone. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00542DBA ff7 RunKahunGrains */
void RunKahunGrains(void)
{
    KahunGrain *theGrain;
    s16 grainsInUse;
    s16 i;
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    DrawKahunGrains(effect);
    if (battlePaused) {
    } else {
        effect->stepD += 8;
        if (effect->frame > 0 && effect->frame < 25) {
            for (i = 0; i < 8; i++) {
                theGrain = TakeKahunGrain();
                if (theGrain) {
                    theGrain->radius = rand() % 512;
                    theGrain->angle = rand() & 0xfff;
                }
            }
        }
        i = 0;
        for (grainsInUse = 0; i < 200; i++) {
            if (kahunGrains[i].inUse) {
                grainsInUse++;
                kahunGrains[i].angle -= 128;
                kahunGrains[i].age++;
                if (kahunGrains[i].age == 25) {
                    kahunGrains[i].inUse = 0;
                }
            }
        }
        effect->frame++;
        if (effect->frame > 25 && !grainsInUse) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Takes a free grain of pollen for the Kahun attack.
 * HOW: Looks for the first of 200 that is not in use and sets its age to 0.
 * Entry: nothing.
 * Exit: the grain, or 0 when all are in use. */
/* @implements 0x00542F40 ff7 TakeKahunGrain */
KahunGrain *TakeKahunGrain(void)
{
    s16 i;

    for (i = 0; i < 200; i++) {
        if (!kahunGrains[i].inUse) {
            kahunGrains[i].inUse = 1;
            kahunGrains[i].age = 0;
            return &kahunGrains[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Draws the grains of pollen of the Kahun attack as single yellow dots.
 * HOW: A grain flies along the way to the target on a spiral that widens with its age and with
 *      the time. It gets darker in its last 8 frames. Its blue is a number multiplied by 0. All
 *      dots are built in the same place.
 * Entry: the task of the grains.
 * Exit: nothing. */
/* @implements 0x00542FA5 ff7 DrawKahunGrains */
void DrawKahunGrains(MovingEffectTask *task)
{
    s16 spin[2];
    s16 angleZ;
    int depthFlagsNow;
    s16 offsetNow[2];
    s16 offsetZ;
    s16 grainsInUse;
    PsxPacket *dot;
    int depthHeld;
    s16 brightness;
    int modelMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    s16 theI;
    int depthCue;

    angleZ = 0;
    spin[0] = angleZ;
    spin[1] = task->valueC;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)modelMatrix);
    *(int *)((char *)shiftZ + 2) = 0;
    *(int *)((char *)matrixShift + 6) = *(int *)((char *)shiftZ + 2);
    *(int *)((char *)matrixShift + 2) = *(int *)((char *)matrixShift + 6);
    theI = 0;
    for (grainsInUse = 0; theI < 200; theI++) {
        if (kahunGrains[theI].inUse) {
            grainsInUse++;
            offsetNow[0] = PsxCos(kahunGrains[theI].angle) * kahunGrains[theI].radius * kahunGrains[theI].age / 20 * (task->stepD + 256) >> 20;
            offsetNow[1] = PsxSin(kahunGrains[theI].angle) * kahunGrains[theI].radius * kahunGrains[theI].age / 20 * (task->stepD + 256) >> 20;
            offsetZ = 0;
            PsxSetRotMatrix((PsxTurnMatrix *)modelMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)modelMatrix);
            PsxRotTransSV((EffectScratchVector *)offsetNow, (EffectScratchVector *)offsetNow, &depthFlagsNow);
            offsetNow[0] += task->x + task->stepX * kahunGrains[theI].age;
            offsetNow[1] += task->y + task->stepY * kahunGrains[theI].age;
            offsetZ += task->z + task->stepZ * kahunGrains[theI].age;
            PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
            UpdateGteMatrices();
            dot = (PsxPacket *)kahunPacketPointer;
            dot->tag = dot->tag & 0xffffff | 0x2000000;
            dot->code = 104;
            dot->code = 106;
            depthHeld = PsxTransformCorner0((ScratchCorners *)offsetNow, (int)&depthCue, &depthFlagsNow);
            brightness = kahunGrains[theI].age < 17 ? 8 : 25 - kahunGrains[theI].age;
            dot->red = brightness * 104 >> 3;
            dot->green = brightness * 104 >> 3;
            dot->blue = 0 * depthCue >> 3;
            DrawPsxPrimitive(dot);
        }
    }
}

/* WHAT IT DOES: Draws the cone from the attacker to the target in the Kahun attack.
 * HOW: One model lies along the way, is as long as the distance, turns about its axis and gets
 *      wider. It gets brighter for 8 frames, darker from frame 38 and ends after 45. Stands
 *      still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054325E ff7 DrawKahunCone */
void DrawKahunCone(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    int spare[4];
    MovingEffectTask *current;
    int screenMatrix[8];

    current = (MovingEffectTask *)&effectTasks[currentEffectTask];
    kahunConeModel = GetDrawingOfSet(0, kahunSet);
    current->stepX = -current->frame * 128;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)current + 12), (PsxMatrix *)turnMatrix);
    kahunConeLength = current->valueD;
    kahunConeScaleZ = (current->stepD + 256) * 0x1a00 >> 8;
    kahunConeScaleX = kahunConeScaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&kahunConeScaleX);
    *(int *)((char *)shiftXY + 2) = current->x;
    *(int *)((char *)shiftXY + 6) = current->y;
    *(int *)((char *)shiftDepth + 2) = current->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    kahunConeFade = kahunConeBrightness * 16;
    kahunPacketPointer = DrawEffectModel((ModelDrawRequest *)&kahunConeModel, battleOrderingTable + 112, 12, kahunPacketPointer);
    if (battlePaused) {
    } else {
        current->stepD += 8;
        if (current->frame < 8) {
            kahunConeBrightness++;
        }
        if (current->frame > 37) {
            kahunConeBrightness--;
        }
        current->frame++;
        if (current->frame == 45) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the effect of the Kahun attack from the tenth attach part of the
 *      attacker instead of the ninth.
 * HOW: Does the same as the other start. The attach part is set last, before the task that
 *      starts the targets has run.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005433FE ff7 StartKahunEffectB */
void StartKahunEffectB(int targets, int attacker)
{
    kahunPacketPointer = (PsxTexturedPacket *)psxPacketBuffer;
    kahunConeBrightness = 0;
    LoadKahunDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartKahunOnTarget);
    PlayBattleSoundAtActor(105, attacker, 64);
    kahunAttachPart = 9;
}
