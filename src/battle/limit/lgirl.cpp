#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 2 models and sprites from the folder
 *      limit/lgirl.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004C3EF0 ff7 LoadLuckyGirlDrawings */
void LoadLuckyGirlDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !luckyGirlDrawings) {
        fileCount = 2;
        files = luckyGirlFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("limit/lgirl", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&luckyGirlDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Lucky Girl, one of the results of Cait Sith's
 *      limit break Slots.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004C3F80 ff7 PlayLuckyGirl */
int PlayLuckyGirl(int targetMask, int actor)
{
    LoadLuckyGirlDrawings();
    StartLuckyGirl(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of Lucky Girl.
 * HOW: One task swaps the packet memory each frame, the other prepares the effect. The targets
 *      and the actor are kept in globals.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004C3F9C ff7 StartLuckyGirl */
void StartLuckyGirl(int targetMask, int actor)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PrepareLuckyGirl);
    luckyGirlTargetMask = targetMask;
    luckyGirlActor = actor;
}

/* WHAT IT DOES: Works out where the figure appears and starts the main task.
 * HOW: The place is 800 units above the middle of the actor's body. The task ends in its first
 *      frame.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004C3FDD ff7 PrepareLuckyGirl */
void PrepareLuckyGirl(void)
{
    s16 *taskState;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    *taskState = 0xffff;
    GetActorBonePosition(luckyGirlActor, battleActorStates[luckyGirlActor].centerPart, (PointWork *)luckyGirlPlace);
    luckyGirlPlaceY += 0xfce0;
    taskState = (s16 *)(StartEffectTask((int)RunLuckyGirl) * 32 + (int)&effectTasks[0].state);
}

/* WHAT IT DOES: Runs Lucky Girl frame by frame: a figure above Cait Sith, a token that flies
 *      off, and a burst on every target.
 * HOW: Frame 6 starts the figure. Frame 14 empties the trail, starts the token and plays the
 *      first sound. Frame 30 starts the bursts with the second sound, frame 55 tells the battle
 *      of the effect, and the task ends at 60.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004C4055 ff7 RunLuckyGirl */
void RunLuckyGirl(void)
{
    EffectTask *task;
    ShownEffectTask *part;
    int unused[2];
    int slot;

    if (battlePaused) {
    } else {
        task = &effectTasks[currentEffectTask];
        if (task->frame == 6) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawLuckyGirlFigure)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)luckyGirlPlace;
            part->valueC = 0xc00;
        }
        if (task->frame == 14) {
            part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawLuckyGirlToken)];
            part->x = 230;
            part->y = 0xfef2;
            part->z = 0xfda8;
            part->valueA = 200;
            *(Block8 *)((char *)part + 12) = *(Block8 *)((char *)part + 4);
            part->valueB = 60;
            part->stepC = 409;
            part->valueC = 409;
            part->valueD = 0x800;
            part->stepD = 500;
            part->valueE = 0;
            luckyGirlTrailCount = 0;
            luckyGirlTrailOldest = luckyGirlTrailCount;
            luckyGirlTrailNext = luckyGirlTrailOldest;
            luckyGirlTrailLast = -1;
            luckyGirlTrailCapacity = 6;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)luckyGirlPlace), 269);
        }
        if (task->frame == 30) {
            for (slot = 0; slot < 10; slot++) {
                if (luckyGirlTargetMask & 1 << slot) {
                    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawLuckyGirlBurst)];
                    GetActorBonePosition(slot, battleActorStates[slot].centerPart, (PointWork *)((int)part + 4));
                    part->valueC = 0;
                    part->stepC = 0x4b00;
                    part->stepD = 350;
                    part->valueD = 350;
                }
            }
            PlayEffectSound(32, GetTargetsSoundPan(luckyGirlTargetMask), 284);
        }
        if (task->frame == 55) {
            for (slot = 0; slot < 10; slot++) {
                if (luckyGirlTargetMask & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
        }
        if (task->frame >= 60) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the figure that appears above Cait Sith.
 * HOW: It faces the camera at three quarters of its size. It is half through while it gets
 *      brighter in the first 8 frames and darker in the last 8, and solid between. The task
 *      ends at frame 50.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004C42E2 ff7 DrawLuckyGirlFigure */
void DrawLuckyGirlFigure(void)
{
    ShownEffectTask *task;
    int theBlended;
    int unused[3];
    u8 light;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame < 8) {
        luckyGirlFigureCode = 46;
        theBlended = 1;
        light = task->frame * 16;
    } else if (task->frame >= 42) {
        luckyGirlFigureCode = 46;
        theBlended = 1;
        light = 128 - (task->frame - 42) * 16;
    } else {
        luckyGirlFigureCode = 44;
        theBlended = 0;
        light = 128;
    }
    luckyGirlFigureBlue = light;
    luckyGirlFigureGreen = luckyGirlFigureBlue;
    luckyGirlFigureRed = luckyGirlFigureGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 3));
    luckyGirlFigureAnimation = GetSecondOfSet(0, luckyGirlDrawings);
    luckyGirlFigureTexture = GetSpriteOfSet(0, luckyGirlDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&luckyGirlFigureAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 50) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the token that flies off from the figure, with a trail of smaller ones
 *      behind it, and moves it on.
 * HOW: It flies ever faster along a straight line, swings up and down across it with a growing
 *      reach, and gets larger. The present place is put into a ring first; the places before it
 *      are then drawn too, each a third smaller and darker than the last. It gets brighter for
 *      6 frames and darker in the last 6 of 20.
 * Entry: the task slot of the running effect (currentEffectTask); target is the number of the
 *        trail, always 0.
 * Exit: nothing. */
/* @implements 0x004C4432 ff7 DrawLuckyGirlToken */
void DrawLuckyGirlToken(void)
{
    int facingMatrix[8];
    MovingEffectTask *token;
    PsxShortVector *curOldPlace;
    int *trail;
    int oneTrailSize;
    int curBlended;
    int piece;
    int thisPlaces;
    int before;
    int ringIndexVar;
    s16 turn[2];
    s16 thisAngleZ;
    int drawMatrix[4];
    int matrixShiftXNow[2];
    int shiftZ[2];
    u8 oneLight;
    int theScaleX;
    int sizeYWord;
    int scaleZ;
    int unusedKept;

    token = (MovingEffectTask *)&effectTasks[currentEffectTask];
    trail = (int *)(token->target * 56 + (int)&luckyGirlTrailNext);
    thisPlaces = token->target * 64 + (int)luckyGirlTrailPlaces;
    if (!battlePaused) {
        *(Block8 *)((char *)thisPlaces + *trail * 8) = *(Block8 *)((char *)token + 4);
        PushLuckyGirlTrail(trail, (PsxShortVector *)(thisPlaces + *trail * 8));
    }
    if (token->frame < 6) {
        luckyGirlTokenCode = 46;
        curBlended = 1;
        oneLight = token->frame * 21;
    } else if (token->frame >= 14) {
        luckyGirlTokenCode = 46;
        curBlended = 1;
        oneLight = 128 - (token->frame - 14) * 21;
    } else {
        luckyGirlTokenCode = 44;
        curBlended = 0;
        oneLight = 128;
    }
    luckyGirlTokenBlue = oneLight;
    luckyGirlTokenGreen = luckyGirlTokenBlue;
    luckyGirlTokenRed = luckyGirlTokenGreen;
    turn[0] = 0;
    turn[1] = 0;
    thisAngleZ = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)facingMatrix);
    PlaceBillboard((EffectScratchVector *)luckyGirlPlace, 0, (PsxMatrix *)facingMatrix);
    *(Block30 *)drawMatrix = *(Block30 *)facingMatrix;
    scaleZ = token->valueC;
    sizeYWord = scaleZ;
    theScaleX = sizeYWord;
    PsxScaleMatrix((PsxMatrix *)drawMatrix, (ScaleWork *)&theScaleX);
    *(int *)((char *)matrixShiftXNow + 2) = token->x;
    *(int *)((char *)matrixShiftXNow + 6) = token->y;
    *(int *)((char *)shiftZ + 2) = token->z - (token->valueC >> 3);
    PsxCompMatrix((PsxMatrix *)facingMatrix, (char *)drawMatrix, (PsxMatrixNode *)drawMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)drawMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)drawMatrix);
    luckyGirlTokenAnimation = GetSecondOfSet(1, luckyGirlDrawings);
    luckyGirlTokenTexture = GetSpriteOfSet(1, luckyGirlDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&luckyGirlTokenAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (trail[2] > 1) {
        ringIndexVar = trail[5];
        curBlended = trail[2] - 1;
        oneTrailSize = token->valueC;
        for (piece = 1; piece <= curBlended; piece++, ringIndexVar--) {
            if (ringIndexVar < 0) {
                ringIndexVar = trail[3] - 1;
            }
            before = ringIndexVar - 1;
            if (before < 0) {
                before = trail[3] - 1;
            }
            curOldPlace = (PsxShortVector *)trail[ringIndexVar + 6];
            *(Block30 *)drawMatrix = *(Block30 *)facingMatrix;
            oneTrailSize = oneTrailSize / 3 * 2;
            scaleZ = oneTrailSize;
            sizeYWord = scaleZ;
            theScaleX = sizeYWord;
            PsxScaleMatrix((PsxMatrix *)drawMatrix, (ScaleWork *)&theScaleX);
            *(int *)((char *)matrixShiftXNow + 2) = curOldPlace->x;
            *(int *)((char *)matrixShiftXNow + 6) = curOldPlace->y;
            *(int *)((char *)shiftZ + 2) = curOldPlace->z;
            PsxCompMatrix((PsxMatrix *)facingMatrix, (char *)drawMatrix, (PsxMatrixNode *)drawMatrix);
            PsxSetRotMatrix((PsxTurnMatrix *)drawMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)drawMatrix);
            oneLight = oneLight / 3 * 2;
            luckyGirlTokenBlue = oneLight;
            luckyGirlTokenGreen = luckyGirlTokenBlue;
            luckyGirlTokenRed = luckyGirlTokenGreen;
            effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&luckyGirlTokenAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
        }
    }
    if (token->frame >= 20) {
        token->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        token->stepX += -(token->valueB * PsxSin(0x514) >> 12);
        token->stepY += token->valueB * PsxCos(0x514) >> 12;
        token->valueB += token->valueB >> 4;
        token->x = token->stepX;
        token->y = token->stepY + (token->valueA * PsxSin(token->valueD) >> 12);
        token->valueA += token->valueA >> 4;
        token->valueC += token->stepC;
        token->valueD += token->stepD;
        token->stepD -= token->stepD >> 4;
        token->frame++;
    }
}

/* WHAT IT DOES: Puts one place into the ring of a trail.
 * HOW: The ring keeps the entry to write next, the oldest entry, the number of entries, the
 *      size of the ring, and the last two entries written. When the ring is full the oldest
 *      entry is given up.
 * Entry: the ring and the address of the place.
 * Exit: nothing. */
/* @implements 0x004C490E ff7 PushLuckyGirlTrail */
void PushLuckyGirlTrail(int *trail, PsxShortVector *place)
{
    int capacity;
    int count;
    int first;
    int oneNext;

    trail[5] = trail[4];
    trail[4] = *trail;
    oneNext = trail[4];
    first = trail[1];
    count = trail[2];
    capacity = trail[3];
    trail[oneNext + 6] = (int)place;
    oneNext++;
    count++;
    if (oneNext >= capacity) {
        oneNext = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (oneNext == first) {
        first++;
        count--;
        if (first >= capacity) {
            first = 0;
        }
    }
    *trail = oneNext;
    trail[1] = first;
    trail[2] = count;
    trail[3] = capacity;
}

/* WHAT IT DOES: Draws the burst on one target.
 * HOW: The picture of the token faces the camera and grows fast at first and then slower, along
 *      a sine. It gets darker from frame 6 on and ends at 12.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004C49DB ff7 DrawLuckyGirlBurst */
void DrawLuckyGirlBurst(void)
{
    ShownEffectTask *task;
    u8 brightness;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame >= 6) {
        brightness = 128 - (task->frame - 6) * 21;
    } else {
        brightness = 128;
    }
    luckyGirlBurstBlue = brightness;
    luckyGirlBurstGreen = luckyGirlBurstBlue;
    luckyGirlBurstRed = luckyGirlBurstGreen;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->valueC, -(task->valueC >> 3));
    luckyGirlBurstAnimation = GetSecondOfSet(1, luckyGirlDrawings);
    luckyGirlBurstTexture = GetSpriteOfSet(1, luckyGirlDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&luckyGirlBurstAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 12) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->valueC = task->stepC * PsxSin(task->valueD) >> 12;
        task->valueD += task->stepD;
        task->stepD -= task->stepD / 6;
        task->frame++;
    }
}
