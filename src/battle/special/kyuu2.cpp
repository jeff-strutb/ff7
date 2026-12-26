#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KYUU2,
 *      sucking out, unless they are there already.
 * HOW: Asks for the 5 files of the folder SPECIAL/KYUU2 with keep kind 0. Does nothing while
 *      the battle has no resources. Sets the brightness of the ball to 0 first.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00551AF0 ff7 LoadKyuu2Drawings */
void LoadKyuu2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    kyuu2OrbBrightness = 0;
    if (battleResources && !kyuu2Set) {
        fileCount = 5;
        drawings = kyuu2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KYUU2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&kyuu2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that sends a ball over its target and
 *      draws light back from it. The game's name for its files is KYUU2, sucking out.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 126 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00551B89 ff7 StartKyuu2Effect */
void StartKyuu2Effect(int targets, int attacker)
{
    LoadKyuu2Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartKyuu2OnTarget);
    PlayBattleSoundAtActor(126, attacker, 64);
}

/* WHAT IT DOES: Starts the ball of the Kyuu2 attack for one target.
 * HOW: The task gets the middle of the attacker, the middle of the target and the numbers of
 *      both.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00551BBB ff7 StartKyuu2OnTarget */
void StartKyuu2OnTarget(int victim, int attacker)
{
    EffectTask *started;

    started = &effectTasks[StartEffectTask((int)RunKyuu2)];
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
    started->otherActor = attacker;
}

/* WHAT IT DOES: Runs the Kyuu2 attack on one target frame by frame.
 * HOW: Frame 0 sends off the ball from 400 above the attacker; it takes 20 frames to a point
 *      800 above the target. On frame 90 the target is hit and sound 31 plays at the attacker.
 *      From frame 87 to 101 four sparkles a frame appear at random parts of the attacker's
 *      body. Ends after 110 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00551C3C ff7 RunKyuu2 */
void RunKyuu2(void)
{
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKyuu2Orb)];
            child->x = effect->x;
            child->y = effect->y - 400;
            child->z = effect->z;
            child->stepX = (effect->stepX - child->x) / 20;
            child->stepY = (effect->stepY - 800 - child->y) / 20;
            child->stepZ = (effect->stepZ - child->z) / 20;
        }
        if (effect->frame == 90) {
            ShowTargetHit(effect->target);
            PlayBattleSoundAtActor(31, effect->otherActor, 64);
        }
        if (effect->frame > 86 && effect->frame < 102) {
            for (i = 0; i < 4; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKyuu2Sparkle)];
                GetActorBonePosition(effect->otherActor, rand() % battleActorStates[effect->otherActor].partCount, (PointWork *)((int)child + 4));
                child->x += rand() % 600 - 300;
                child->y += rand() % 600 - 300;
                child->z += rand() % 600 - 300;
            }
        }
        effect->frame++;
        if (effect->frame == 110) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one sparkle on the attacker in the Kyuu2 attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00551E7C ff7 DrawKyuu2Sparkle */
void DrawKyuu2Sparkle(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    kyuu2SparkleSprite = GetSecondOfSet(4, kyuu2Set);
    kyuu2SparkleTexture = GetSpriteOfSet(4, kyuu2Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    kyuu2SparkleFrame = task->frame;
    kyuu2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kyuu2SparkleSprite, battleOrderingTable + 112, 12, kyuu2PacketPointer);
    if (!battlePaused && kyuu2SparkleSprite) {
        task->frame++;
        if (task->frame >= kyuu2SparkleSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the ball that hangs over the target in the Kyuu2 attack and lets it draw
 *      light in.
 * HOW: The model turns and shows five palettes in turn. For 20 frames it flies to its place and
 *      gets brighter by 6 a frame. From frame 20 to 49 one wisp a frame starts round it. Frames
 *      38, 40 and 42 send a drop of light back to the attacker, twice as fast as the ball came.
 *      From frame 51 it gets darker and it ends at 0. All balls share one brightness. The
 *      request for the model is kept in loose words. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00551F4D ff7 DrawKyuu2Orb */
void DrawKyuu2Orb(void)
{
    s16 spin[2];
    s16 angleZ;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    MovingEffectTask *child;
    s16 curI;
    int curUnused[3];
    MovingEffectTask *task;
    int theSpare;
    int viewMatrix[9];
    DrawingList *requestModel;
    int drawFlags;
    s16 requestFade[2];
    s16 pageAndPalette[2];

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    requestModel = 0;
    drawFlags = 8;
    requestFade[0] = 0;
    requestFade[1] = 0;
    pageAndPalette[0] = 32;
    pageAndPalette[1] = 0;
    requestModel = GetDrawingOfSet(0, kyuu2Set);
    angleZ = 0;
    spin[0] = angleZ;
    spin[1] = task->frame * 128;
    PsxRotMatrixYXZ((EffectScratchVector *)spin, (PsxMatrix *)matrix);
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)kyuu2OrbScale);
    *(int *)((char *)theShiftXY + 2) = task->x;
    *(int *)((char *)theShiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    requestFade[1] = kyuu2OrbBrightness;
    pageAndPalette[1] = task->frame % 5 * 3 * 64;
    kyuu2PacketPointer = DrawEffectModel((ModelDrawRequest *)&requestModel, battleOrderingTable + 112, 12, kyuu2PacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame < 20) {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            kyuu2OrbBrightness += 6;
        }
        if (task->frame >= 20 && task->frame < 50) {
            for (curI = 0; curI < 1; curI++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKyuu2Wisp)];
                child->x = task->x;
                child->y = task->y;
                child->z = task->z;
                child->valueC = rand() & 0xfff;
                child->valueD = 1000;
                child->stepD = 1000;
            }
        }
        if (task->frame >= 38 && (task->frame < 44 && !(task->frame % 2))) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawKyuu2Drop)];
            child->x = task->x;
            child->y = task->y - 500;
            child->z = task->z;
            child->stepX = -task->stepX * 2;
            child->stepY = -task->stepY * 2;
            child->stepZ = -task->stepZ * 2;
            child->stepC = 256;
            child->stepD = 0;
            child->valueD = 0;
            child->target = (task->frame - 38) / 2 + 5;
        }
        if (task->frame > 50) {
            kyuu2OrbBrightness -= 6;
            if (!kyuu2OrbBrightness) {
                task->state = 0xffff;
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one wisp that is drawn into the ball of the Kyuu2 attack.
 * HOW: Circles round the ball while the circle gets a tenth smaller a frame, starts 1000 below
 *      and rises by 50 a frame. Ends after 20 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005522B9 ff7 DrawKyuu2Wisp */
void DrawKyuu2Wisp(void)
{
    s16 place[2];
    s16 placeZ;
    ShownEffectTask *theTask;

    theTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    kyuu2WispSprite = GetSecondOfSet(2, kyuu2Set);
    kyuu2WispTexture = GetSpriteOfSet(2, kyuu2Set);
    place[0] = theTask->x + (PsxSin(theTask->valueC) * theTask->valueD >> 12);
    placeZ = theTask->z + (PsxCos(theTask->valueC) * theTask->valueD >> 12);
    place[1] = theTask->y + theTask->stepD;
    PlaceScaledBillboard((EffectScratchVector *)place, 0x2000, 0);
    if (kyuu2WispSprite) {
        kyuu2WispFrame = theTask->frame % kyuu2WispSprite->kind->frameCount;
    }
    kyuu2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kyuu2WispSprite, battleOrderingTable + 112, 12, kyuu2PacketPointer);
    if (battlePaused) {
    } else {
        theTask->valueD -= theTask->valueD / 10;
        theTask->stepD -= 50;
        theTask->valueC += 128;
        theTask->frame++;
        if (theTask->frame == 20) {
            theTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one drop of light that goes back to the attacker in the Kyuu2 attack.
 * HOW: Its size is divided by a number of its own, 5, 6 or 7. It grows for 30 frames, flies to
 *      the attacker for 10 in a curl that opens and closes, and leaves a puff each frame. From
 *      frame 41 it shrinks and sheds a crumb each frame. Ends after 60 frames. Stands still
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055243E ff7 DrawKyuu2Drop */
void DrawKyuu2Drop(void)
{
    s16 point[2];
    s16 thisPlaceZ;
    ShownEffectTask *child;
    int notUsed;
    MovingEffectTask *drop;

    drop = (MovingEffectTask *)&effectTasks[currentEffectTask];
    kyuu2DropSprite = GetSecondOfSet(3, kyuu2Set);
    kyuu2DropTexture = GetSpriteOfSet(3, kyuu2Set);
    point[0] = drop->x + (PsxSin(drop->valueC) * drop->valueD >> 12);
    point[1] = drop->y + (PsxCos(drop->valueC) * drop->valueD >> 12);
    thisPlaceZ = drop->z;
    PlaceScaledBillboard((EffectScratchVector *)point, drop->stepC * 5 / drop->target, 0);
    if (kyuu2DropSprite) {
        kyuu2DropFrame = drop->frame % kyuu2DropSprite->kind->frameCount;
    }
    kyuu2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kyuu2DropSprite, battleOrderingTable + 112, 12, kyuu2PacketPointer);
    if (battlePaused) {
    } else {
        if (drop->frame < 30) {
            drop->stepC += 192;
        }
        if (drop->frame >= 30 && drop->frame < 40) {
            drop->x += drop->stepX;
            drop->y += drop->stepY;
            drop->z += drop->stepZ;
            drop->stepD += 204;
            drop->valueD = PsxSin(drop->stepD) * 400 >> 12;
            drop->valueC += 512;
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawKyuu2Puff)];
            child->x = drop->x + rand() % 800 + (-400);
            child->y = drop->y + rand() % 800 + (-400);
            child->z = drop->z + rand() % 800 + (-400);
        }
        if (drop->frame > 40) {
            drop->stepC -= 256;
            child = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawKyuu2Crumb)];
            child->x = drop->x + rand() % 600 + (-300);
            child->y = drop->y + rand() % 600 + (-300);
            child->z = drop->z + rand() % 600 + (-300);
            child->valueC = rand() & 1;
        }
        drop->frame++;
        if (drop->frame == 60) {
            drop->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one crumb that falls off a drop of light in the Kyuu2 attack.
 * HOW: Shows one of two pictures at twice its size, falls by 100 a frame and ends after 10
 *      frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055277F ff7 DrawKyuu2Crumb */
void DrawKyuu2Crumb(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    kyuu2CrumbSprite = GetSecondOfSet(kyuu2CrumbDrawings[task->valueC], kyuu2Set);
    kyuu2CrumbTexture = GetSpriteOfSet(kyuu2CrumbDrawings[task->valueC], kyuu2Set);
    if (kyuu2CrumbSprite) {
        kyuu2CrumbFrame = task->frame % kyuu2CrumbSprite->kind->frameCount;
    }
    kyuu2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kyuu2CrumbSprite, battleOrderingTable + 112, 12, kyuu2PacketPointer);
    if (battlePaused) {
    } else {
        task->y += 100;
        task->frame++;
        if (task->frame == 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one puff behind a drop of light in the Kyuu2 attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00552881 ff7 DrawKyuu2Puff */
void DrawKyuu2Puff(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    kyuu2PuffSprite = GetSecondOfSet(1, kyuu2Set);
    kyuu2PuffTexture = GetSpriteOfSet(1, kyuu2Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    kyuu2PuffFrame = task->frame;
    kyuu2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kyuu2PuffSprite, battleOrderingTable + 112, 12, kyuu2PacketPointer);
    if (battlePaused) {
    } else if (kyuu2PuffSprite) {
        task->frame++;
        if (task->frame >= kyuu2PuffSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
