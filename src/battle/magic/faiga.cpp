#include "game.h"

/* WHAT IT DOES: Loads the sprites and models for the spell Fire3 on one target.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the flash, the small explosions and two models of flames from the folder magic/faiga
 *      with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x0057E1D0 ff7 LoadFire3Effect */
void LoadFire3Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fire3Set) {
        myDrawingCount = 4;
        drawings = fire3Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("magic/faiga", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fire3Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Fire3.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0057E260 ff7 StartFire3Effect */
void StartFire3Effect(int targets, int user)
{
    LoadFire3Effect();
    StartFire3OnTargets(targets, user);
}

/* WHAT IT DOES: Starts the tasks of Fire3 with its sound.
 * HOW: Starts the task that gives the effects their packet buffer and the task that sets the
 *      stage, and keeps the targets.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing; the targets are kept. */
/* @implements 0x0057E27A ff7 StartFire3OnTargets */
void StartFire3OnTargets(int targets, int user)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PlaceFire3);
    fire3Targets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 142);
}

/* WHAT IT DOES: Works out the place and size of Fire3 and starts its three parts: the flash,
 *      the flames and the small explosions.
 * HOW: One target gives the place of its body part that effects are aimed at and its radius
 *      plus 256, at most 1900. Several targets give their middle, 1280 above the ground, and a
 *      fixed 1536. The task that does this lives for one frame only.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057E2CE ff7 PlaceFire3 */
void PlaceFire3(void)
{
    ShownEffectTask *effect;
    ShownEffectTask *part;
    int onlyTarget;
    int targetCount;
    int theScaledRadius;
    int theI;
    int size;

    theI = 0;
    for (targetCount = 0; theI < 10; theI++) {
        if (fire3Targets & 1 << theI) {
            targetCount++;
            if (targetCount == 1) {
                onlyTarget = theI;
            }
        }
    }
    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    effect->state = 0xffff;
    effect = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3Flash)];
    if (targetCount == 1) {
        GetActorBonePosition(onlyTarget, battleActorStates[onlyTarget].centerPart, (PointWork *)((int)effect + 4));
        size = battleActorStates[onlyTarget].bodyRadius + 256;
        if (size > 0x76c) {
            size = 0x76c;
        }
    } else {
        GetTargetsCentre(fire3Targets, (PointWork *)((int)effect + 4));
        effect->y = 0xfb00;
        size = 0x600;
    }
    theScaledRadius = size << 12;
    effect->valueB = 0x5555;
    effect->valueC = effect->valueB / 8;
    effect->stepC = effect->valueB;
    effect->stepZ = size >> 1;
    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunFire3Flames)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)effect + 4);
    part->valueB = size;
    part = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunFire3Explosions)];
    *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)effect + 4);
    part->valueB = size;
    part->valueC = 0;
    part->stepC = 128;
}

/* WHAT IT DOES: Starts the three models of flames of Fire3, colours the stage and shows the
 *      hits.
 * HOW: The models start on frame 8, each with its own turn and speed of turning; they grow from
 *      half the size to about one and a half. The stage goes to a dark red in 8 frames and
 *      comes back from frame 38 on. All targets show their hits on frame 29; the task ends on
 *      frame 46. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057E49B ff7 RunFire3Flames */
void RunFire3Flames(void)
{
    ShownEffectTask *task;
    MovingEffectTask *flames;
    int scaledRadiusKept;
    int i;
    s16 darkness;

    if (battlePaused) {
    } else {
        task = (ShownEffectTask *)&effectTasks[currentEffectTask];
        if (task->frame == 8) {
            scaledRadiusKept = task->valueB << 12;
            flames = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3InnerFlames)];
            flames->stepX = 0;
            flames->stepY = 0;
            flames->stepZ = 0xffec;
            *(Block8 *)((char *)flames + 4) = *(Block8 *)((char *)task + 4);
            flames->valueB = scaledRadiusKept / 750 >> 1;
            flames->valueC = scaledRadiusKept / 750 / 32;
            flames = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3OuterFlames)];
            flames->stepX = 0;
            flames->stepY = 0xfc00;
            flames->stepZ = 0xffde;
            *(Block8 *)((char *)flames + 4) = *(Block8 *)((char *)task + 4);
            flames->valueB = scaledRadiusKept / 620 >> 1;
            flames->valueC = scaledRadiusKept / 620 / 32;
            flames = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3SlowFlames)];
            flames->stepX = 0;
            flames->stepY = 0xfc00;
            flames->stepZ = 0xffe6;
            *(Block8 *)((char *)flames + 4) = *(Block8 *)((char *)task + 4);
            flames->valueB = scaledRadiusKept / 600 >> 1;
            flames->valueC = scaledRadiusKept / 600 / 32;
        }
        if (task->frame < 8) {
            stageColourRed = 32;
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            darkness = task->frame * 448;
        } else if (task->frame >= 38) {
            darkness = 0xe00 - (task->frame - 38) * 597;
            if (darkness < 0) {
                darkness = 0;
            }
        } else {
            darkness = 0xe00;
        }
        if (task->frame == 29) {
            for (i = 0; i < 10; i++) {
                if (fire3Targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 46) {
            darkness = 0;
            stageColourRed = darkness;
            task->state = 0xffff;
        }
        stageFadeLevel = darkness;
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the first model of flames of Fire3, which turns and grows.
 * HOW: It lights up in 13 frames and fades from frame 20 to 29. A size that runs over the short
 *      number is set to 0x7000.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057E746 ff7 DrawFire3InnerFlames */
void DrawFire3InnerFlames(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *curModel;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curModel = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = curModel->stepX + curModel->stepY;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = curModel->x;
    *(int *)((char *)placeXY + 6) = curModel->y;
    *(int *)((char *)placeZ + 2) = curModel->z;
    scaleZ = curModel->valueB;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(2, fire3Set);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (curModel->frame < 13) {
        request->fade -= (13 - curModel->frame) * 9;
    } else if (curModel->frame >= 20) {
        request->fade -= (curModel->frame - 20) * 14;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (curModel->frame >= 29) {
        curModel->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curModel->valueB += curModel->valueC;
        if (curModel->valueB < 0) {
            curModel->valueB = 0x7000;
        }
        curModel->stepX += curModel->stepZ;
        curModel->frame++;
    }
}

/* WHAT IT DOES: Draws the second model of flames of Fire3, which turns and grows.
 * HOW: It lights up in 13 frames and fades from frame 22 to 35. A size that runs over the short
 *      number is set to 0x7000.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057E944 ff7 DrawFire3OuterFlames */
void DrawFire3OuterFlames(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *curModel;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curModel = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = curModel->stepX + curModel->stepY;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = curModel->x;
    *(int *)((char *)placeXY + 6) = curModel->y;
    *(int *)((char *)placeZ + 2) = curModel->z;
    scaleZ = curModel->valueB;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, fire3Set);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (curModel->frame < 13) {
        request->fade -= (13 - curModel->frame) * 9;
    } else if (curModel->frame >= 22) {
        request->fade -= (curModel->frame - 22) * 9;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (curModel->frame >= 35) {
        curModel->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curModel->valueB += curModel->valueC;
        if (curModel->valueB < 0) {
            curModel->valueB = 0x7000;
        }
        curModel->stepX += curModel->stepZ;
        curModel->frame++;
    }
}

/* WHAT IT DOES: Draws the second model of flames of Fire3 once more, with a slower turn.
 * HOW: It lights up in 13 frames and fades from frame 23 to 36. A size that runs over the short
 *      number is set to 0x7000.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057EB42 ff7 DrawFire3SlowFlames */
void DrawFire3SlowFlames(void)
{
    s16 theTurn[2];
    s16 angleZ;
    MovingEffectTask *curModel;
    int matrix[4];
    int placeXY[2];
    int placeZ[2];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    curModel = (MovingEffectTask *)&effectTasks[currentEffectTask];
    theTurn[0] = 0;
    theTurn[1] = curModel->stepX + curModel->stepY;
    angleZ = 0;
    PsxRotMatrix((EffectScratchVector *)theTurn, (PsxTurnMatrix *)matrix);
    *(int *)((char *)placeXY + 2) = curModel->x;
    *(int *)((char *)placeXY + 6) = curModel->y;
    *(int *)((char *)placeZ + 2) = curModel->z;
    scaleZ = curModel->valueB;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(3, fire3Set);
    request->flags = 8;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (curModel->frame < 13) {
        request->fade -= (13 - curModel->frame) * 9;
    } else if (curModel->frame >= 23) {
        request->fade -= (curModel->frame - 23) * 9;
    }
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (curModel->frame >= 36) {
        curModel->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        curModel->valueB += curModel->valueC;
        if (curModel->valueB < 0) {
            curModel->valueB = 0x7000;
        }
        curModel->stepX += curModel->stepZ;
        curModel->frame++;
    }
}

/* WHAT IT DOES: Draws the flash that opens Fire3 and lights up the screen twice.
 * HOW: The picture starts big and loses an eighth of its first size each frame; on frame 4 it
 *      is big again and shrinks once more. The grey over the screen comes on frames 2 and 6 and
 *      goes in 2 and 4 frames. It lies half a radius nearer to the camera; the task ends on
 *      frame 12.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057ED40 ff7 DrawFire3Flash */
void DrawFire3Flash(void)
{
    ShownEffectTask *flash;

    flash = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)flash + 4), flash->valueB, -flash->stepZ);
    fire3FlashAnimation = GetSecondOfSet(0, fire3Set);
    fire3FlashTexture = GetSpriteOfSet(0, fire3Set);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fire3FlashAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (flash->frame >= 12) {
        flash->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        switch (flash->frame) {
        case 0:
        case 1:
            flash->valueB -= flash->valueC;
            break;
        case 2:
            FadeScreenToWhite(1);
            flash->valueB -= flash->valueC;
            break;
        case 3:
            FadeScreenFromWhite(2);
            flash->valueB -= flash->valueC;
            break;
        case 4:
            flash->valueB = flash->stepC;
            break;
        case 5:
            flash->valueB -= flash->valueC;
            break;
        case 6:
            FadeScreenToWhite(1);
            flash->valueB -= flash->valueC;
            break;
        case 7:
            FadeScreenFromWhite(4);
        case 8:
        case 9:
        case 10:
        case 11:
            flash->valueB -= flash->valueC;
        }
        flash->frame++;
    }
}

/* WHAT IT DOES: Starts the small explosions of Fire3.
 * HOW: Three a frame from frame 3 to 36, at random places within one and a half times the
 *      radius. Their size goes with the radius, has a random part and grows with time. The task
 *      ends on frame 46 and halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057EF17 ff7 RunFire3Explosions */
void RunFire3Explosions(void)
{
    ShownEffectTask *ownEffect;
    ShownEffectTask *explosion;
    int randomScale;
    int baseScale;
    int range;
    int radiusWord;
    int i;

    ownEffect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (ownEffect->frame >= 3 && ownEffect->frame <= 36) {
            radiusWord = ownEffect->valueB;
            baseScale = (radiusWord << 12) / 650;
            radiusWord += radiusWord >> 1;
            range = radiusWord * 2;
            for (i = 0; i < 3; i++) {
                explosion = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFire3Explosion)];
                *(Block8 *)((char *)explosion + 4) = *(Block8 *)((char *)ownEffect + 4);
                explosion->x += rand() % range - radiusWord;
                explosion->y += rand() % range - radiusWord;
                explosion->z += rand() % range - radiusWord;
                randomScale = ownEffect->valueC + rand() % 0x1000 + 0x800;
                explosion->valueB = randomScale * baseScale >> 12;
            }
            ownEffect->valueC += ownEffect->stepC;
        }
        if (ownEffect->frame >= 46) {
            ownEffect->state = 0xffff;
        }
        ownEffect->frame++;
    }
}

/* WHAT IT DOES: Draws one small explosion of Fire3.
 * HOW: A sprite of eight frames that faces the camera, moved nearer by a quarter of its size.
 *      The frame stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0057F0AB ff7 DrawFire3Explosion */
void DrawFire3Explosion(void)
{
    ShownEffectTask *explosion;

    explosion = (ShownEffectTask *)&effectTasks[currentEffectTask];
    fire3ExplosionFrame = explosion->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)explosion + 4), explosion->valueB, -(explosion->valueB >> 2));
    fire3ExplosionAnimation = GetSecondOfSet(1, fire3Set);
    fire3ExplosionTexture = GetSpriteOfSet(1, fire3Set);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&fire3ExplosionAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (explosion->frame >= 7) {
        explosion->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        explosion->frame++;
    }
}
