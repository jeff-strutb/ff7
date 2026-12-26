#include "game.h"

/* WHAT IT DOES: Loads the drawings of the spell Berserk.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for three drawings of the folder MAGIC/BARSAC with keep kind 0: a model, the lightning
 *      and the smoke.
 * Entry: nothing.
 * Exit: the set of Berserk is loaded. */
/* @implements 0x005B3160 ff7 LoadBerserkEffect */
void LoadBerserkEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !berserkSet) {
        myDrawingCount = 3;
        drawings = berserkFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BARSAC", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&berserkSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Berserk.
 * HOW: Loads the drawings if needed. Up to three targets start together, more start 8 frames
 *      apart.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005B31F0 ff7 StartBerserkEffect */
void StartBerserkEffect(int targets, int caster)
{
    int pause;

    LoadBerserkEffect();
    pause = CountTargets(targets) <= 3 ? 0 : 8;
    ForEachTarget(targets, caster, pause, (int)StartBerserkOnTarget);
}

/* WHAT IT DOES: Starts the effect of Berserk on one target, shows the hit at once and plays the
 *      sound.
 * HOW: The effect stands at the middle of the body; the sound comes from the side of the
 *      target.
 * Entry: the target and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005B3234 ff7 StartBerserkOnTarget */
void StartBerserkOnTarget(int target, s16 caster)
{
    EffectTask *task;
    int unused;

    task = &effectTasks[StartEffectTask((int)RunBerserkEffect)];
    task->x = target;
    task->y = caster;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 8));
    ShowTargetHit(target);
    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)(target * 0x1aec + (int)&battleActorStates[0].x)), 66);
}

/* WHAT IT DOES: Task that starts the parts of Berserk on one target.
 * HOW: On frame 0 it starts the turning model on the ground and the lightning, which is drawn
 *      nearer to the camera by the radius of the body. On frames 0 to 7 it starts three puffs
 *      of smoke each, 250 units from the middle in any direction, that move outwards. It ends
 *      on frame 8 and stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B32C4 ff7 RunBerserkEffect */
void RunBerserkEffect(void)
{
    MovingEffectTask *curPart;
    int i;
    EffectTask *berserk;
    int angle;

    berserk = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!berserk->frame) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBerserkAura)];
            *(Block8 *)((char *)curPart + 8) = *(Block8 *)((char *)berserk + 8);
            curPart->valueA = 0;
        }
        if (!berserk->frame) {
            curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBerserkLightning)];
            *(Block8 *)((char *)curPart + 8) = *(Block8 *)((char *)berserk + 8);
            curPart->valueD = -battleActorStates[berserk->x].bodyRadius;
        }
        if (berserk->frame >= 0 && berserk->frame < 8) {
            for (i = 0; i < 3; i++) {
                curPart = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBerserkSmoke)];
                *(Block8 *)((char *)curPart + 8) = *(Block8 *)((char *)berserk + 8);
                curPart->valueA = 0;
                angle = rand() & 0xfff;
                curPart->z += PsxSin(angle) * 250 >> 12;
                curPart->stepX += PsxCos(angle) * 250 >> 12;
                curPart->stepZ = PsxSin(angle) * 70 >> 12;
                curPart->valueC = PsxCos(angle) * 70 >> 12;
                curPart->valueB = 0;
            }
        }
        if (berserk->frame == 8) {
            berserk->state = 0xffff;
        }
        berserk->frame++;
    }
}

/* WHAT IT DOES: Task that draws the turning model of Berserk around the target.
 * HOW: Four pictures follow each other: the texture moves by 128 and changes its page. The
 *      model turns by 80 a frame about y. It fades from frame 12 and ends on frame 22. The part
 *      that would let it grow at the start is for frames below 0, which never come, and would
 *      divide by zero.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B34B9 ff7 RunBerserkAura */
void RunBerserkAura(void)
{
    int ownUnused[8];
    int auraMatrix[4];
    int matrixPlaceUsed[2];
    int matrixPlaceZ[2];
    int pictureNumber;
    EffectTask *task;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept[5];

    task = &effectTasks[currentEffectTask];
    berserkAuraRequest = GetDrawingOfSet(0, berserkSet);
    pictureNumber = task->frame & 3;
    berserkAuraScroll = (pictureNumber & 1) * 128;
    berserkAuraPage = (pictureNumber & 2) >> 1 | 0x20;
    berserkAuraTurnY = task->frame * 80 & 0xfff;
    if (task->frame < 0) {
        scaleZ = (task->frame << 12) / 0;
        curScaleY = scaleZ;
        scaleX = curScaleY;
    } else {
        scaleZ = 0x1000;
        curScaleY = scaleZ;
        scaleX = curScaleY;
    }
    if (task->frame < 12) {
        berserkAuraFade = 128;
    } else {
        berserkAuraFade = 128 - (task->frame - 12) * 128 / 10;
    }
    PsxSetFarColour(0, 0, 0);
    PsxRotMatrixYXZ((EffectScratchVector *)berserkAuraTurn, (PsxMatrix *)auraMatrix);
    PsxScaleMatrix((PsxMatrix *)auraMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)matrixPlaceUsed + 2) = task->z;
    *(int *)((char *)matrixPlaceUsed + 6) = task->valueA;
    *(int *)((char *)matrixPlaceZ + 2) = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)auraMatrix, (PsxMatrixNode *)auraMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)auraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)auraMatrix);
    berserkPacketPointer = DrawEffectModel((ModelDrawRequest *)&berserkAuraRequest, battleOrderingTable + 112, 12, berserkPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 22) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Task that draws the lightning of Berserk on the target.
 * HOW: A sprite that faces the camera goes round through four pictures. It gets darker from
 *      frame 12 and ends on frame 17. The request is built on the stack.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B3679 ff7 RunBerserkLightning */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunBerserkLightning(void)
{
    DrawingList *animationAt;
    DrawingList *texture;
    u8 colourBytes[4];
    s16 frameNumber;
    ShownEffectTask *lightning;

    lightning = (ShownEffectTask *)&effectTasks[currentEffectTask];
    animationAt = 0;
    texture = 0;
    colourBytes[0] = 128;
    colourBytes[1] = 128;
    colourBytes[2] = 128;
    colourBytes[3] = 46;
    memset(&frameNumber, 0, 4);
    animationAt = GetSecondOfSet(1, berserkSet);
    texture = GetSpriteOfSet(1, berserkSet);
    frameNumber = lightning->frame & 3;
    if (lightning->frame < 12) {
        colourBytes[2] = 128;
        colourBytes[1] = colourBytes[2];
        colourBytes[0] = colourBytes[1];
    } else {
        colourBytes[2] = 128 - (lightning->frame - 12) * 128 / 5;
        colourBytes[1] = colourBytes[2];
        colourBytes[0] = colourBytes[1];
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)lightning + 8), 0x2500, lightning->valueD);
    berserkPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&animationAt, battleOrderingTable + 112, 12, berserkPacketPointer);
    if (!battlePaused) {
        lightning->frame++;
        if (lightning->frame >= 17) {
            lightning->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Task of one puff of smoke of Berserk that moves outwards and rises faster and
 *      faster.
 * HOW: A sprite that faces the camera shows one picture a frame. The speed upwards grows by 8 a
 *      frame. It ends after 14 frames. The request is built on the stack.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005B37A7 ff7 RunBerserkSmoke */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunBerserkSmoke(void)
{
    DrawingList *animationAt;
    DrawingList *texture;
    u8 colourBytes[4];
    s16 frameNumber;
    MovingEffectTask *puff;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    animationAt = 0;
    texture = 0;
    colourBytes[0] = 128;
    colourBytes[1] = 128;
    colourBytes[2] = 128;
    colourBytes[3] = 46;
    memset(&frameNumber, 0, 4);
    animationAt = GetSecondOfSet(2, berserkSet);
    texture = GetSpriteOfSet(2, berserkSet);
    frameNumber = puff->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 8), 0x1500, 0);
    berserkPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&animationAt, battleOrderingTable + 112, 12, berserkPacketPointer);
    if (!battlePaused) {
        puff->z += puff->stepZ;
        puff->valueA += puff->valueB;
        puff->stepX += puff->valueC;
        puff->valueB -= 8;
        puff->frame++;
        if (puff->frame >= 14) {
            puff->state = 0xffff;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
