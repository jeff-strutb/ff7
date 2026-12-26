#include "game.h"

/* WHAT IT DOES: Loads the sprites, the models and the sounds for the spell Freeze.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the snow and mist sprites, the ice block and its base, each of these two twice (as
 *      they are and for fading), the breeze, the ring and the light from the folder
 *      MAGIC/FREEZE with keep kind 0. The sounds come with them.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x0058CDC0 ff7 LoadFreezeEffect */
void LoadFreezeEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !freezeSet) {
        myDrawingCount = 9;
        drawings = freezeFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/FREEZE", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&freezeSet, (void *)resourcePart);
        LoadSoundSets(freezeSounds);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Freeze.
 * HOW: Loads the set if needed and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0058CE61 ff7 StartFreezeEffect */
void StartFreezeEffect(int targets, int user)
{
    LoadFreezeEffect();
    StartFreezeOnTargets(targets, user);
}

/* WHAT IT DOES: Starts Freeze on every target.
 * HOW: All targets start on the same frame. Only one target and one place are kept, so the
 *      effect is made for one target.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x0058CE7B ff7 StartFreezeOnTargets */
void StartFreezeOnTargets(int targets, int user)
{
    ForEachTarget(targets, user, 0, (int)StartFreezeOnTarget);
}

/* WHAT IT DOES: Starts Freeze on one actor.
 * HOW: Keeps the actor and the place of its middle, which all parts of the effect use.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x0058CE97 ff7 StartFreezeOnTarget */
void StartFreezeOnTarget(int target)
{
    int effect;

    freezeTarget = target;
    effect = StartEffectTask((int)RunFreeze) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)&freezeTargetX);
    *(Block8 *)((char *)effect + 4) = *(Block8 *)&freezeTargetX;
}

/* WHAT IT DOES: Leads the spell Freeze: snow gathers, a block of ice closes round the target,
 *      then it bursts and the hit shows.
 * HOW: On frame 0 the stage light goes a quarter of the way to dark blue in 4 frames. Frame 4
 *      starts the snow and the sound. Frame 34 starts the ice block and a flash of light at a
 *      fixed height of 1400. Mist follows on frame 39, the ice at the foot on frame 44 and the
 *      breeze on frame 54. On frame 79 the rings start and the hit shows. On frame 94 the stage
 *      gets its light back, the two sounds are given up and the task ends. It halts while the
 *      battle is paused.
 * Entry: none; reads the running effect task and the target that is kept.
 * Exit: nothing. */
/* @implements 0x0058CEF9 ff7 RunFreeze */
void RunFreeze(void)
{
    EffectTask *part;
    int unused;
    EffectTask *oneEffect;

    oneEffect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!oneEffect->frame) {
            FadeStageBrightness(0x400, 4);
            stageColourRed = 0;
            stageColourGreen = 0;
            stageColourBlue = 128;
        }
        if (oneEffect->frame == 4) {
            PlayEffectSound(33, GetSoundPan((EffectScratchVector *)&freezeTargetX), 0);
            part = &effectTasks[StartEffectTask((int)StartFreezeSnow)];
        }
        if (oneEffect->frame == 34) {
            part = &effectTasks[StartEffectTask((int)DrawFreezeIceBlock)];
            part->x = freezeTargetX;
            part->y = 0xfa88;
            part->z = freezeTargetZ;
        }
        if (oneEffect->frame == 34) {
            part = &effectTasks[StartEffectTask((int)DrawFreezeFlash)];
            part->x = freezeTargetX;
            part->y = 0xfa88;
            part->z = freezeTargetZ;
        }
        if (oneEffect->frame == 54) {
            part = &effectTasks[StartEffectTask((int)StartFreezeBreeze)];
        }
        if (oneEffect->frame == 44) {
            part = &effectTasks[StartEffectTask((int)DrawFreezeIceBase)];
            part->x = freezeTargetX;
            part->y = 0;
            part->z = freezeTargetZ;
        }
        if (oneEffect->frame == 79) {
            part = &effectTasks[StartEffectTask((int)StartFreezeRings)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)oneEffect + 4);
        }
        if (oneEffect->frame == 39) {
            part = &effectTasks[StartEffectTask((int)StartFreezeMist)];
            *(Block8 *)((char *)part + 4) = *(Block8 *)((char *)oneEffect + 4);
        }
        if (oneEffect->frame == 79) {
            ShowTargetHit(freezeTarget);
        }
        if (oneEffect->frame == 94) {
            FadeStageBrightness(0, 4);
            oneEffect->state = 0xffff;
            UnloadSoundEffect(452, 15);
            UnloadSoundEffect(453, 15);
        }
        oneEffect->frame++;
    }
}

/* WHAT IT DOES: Starts the snowflakes of Freeze round the target.
 * HOW: Three flakes a frame for 20 frames, 2000 to 5000 from the target, at a random turn and
 *      tilt and of random size. A flake is told the frame it starts on, so that all of them fly
 *      to the target at the same time. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058D180 ff7 StartFreezeSnow */
void StartFreezeSnow(void)
{
    ShownEffectTask *oneFlake;
    PsxTurnMatrix *turnMatrix;
    int index;
    EffectScratchVector *vector;
    int radius;
    int *theFlags;
    EffectTask *effect;
    ScratchCorners *place;
    int unused;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        turnMatrix = (PsxTurnMatrix *)GetScratchpad(0);
        vector = (EffectScratchVector *)((int)turnMatrix + 30);
        place = (ScratchCorners *)((int)vector + 8);
        theFlags = (int *)((int)place + 16);
        for (index = 0; index < 3; index++) {
            oneFlake = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeSnowflake)];
            oneFlake->state = effect->frame;
            radius = rand() % 0xbb8 + 0x7d0;
            vector->x = 0;
            vector->y = rand() & 0xfff;
            vector->z = -(rand() % 0xa00 - 256);
            PsxRotMatrixYXZ(vector, (PsxMatrix *)turnMatrix);
            turnMatrix->transX = freezeTargetX;
            turnMatrix->transY = freezeTargetY;
            turnMatrix->transZ = freezeTargetZ;
            PsxSetRotMatrix(turnMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)turnMatrix);
            vector->x = radius;
            vector->y = 0;
            vector->z = 0;
            PsxRotTrans(vector, (EffectScratchWork *)place, theFlags);
            oneFlake->x = place->corner0X;
            oneFlake->y = place->corner0Z;
            oneFlake->z = place->corner1X;
            oneFlake->valueC = rand() % 0xd00 + 0x500;
        }
        effect->frame++;
        if (effect->frame >= 20) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one snowflake of Freeze.
 * HOW: It lights up in 5 frames and sinks along a slow wave until frame 25 of the snow. Then it
 *      flies to the middle of the target in 5 frames and is gone. It stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task, whose state holds the frame the flake started on.
 * Exit: nothing. */
/* @implements 0x0058D351 ff7 DrawFreezeSnowflake */
void DrawFreezeSnowflake(void)
{
    MovingEffectTask *flake;
    int theAge;

    flake = (MovingEffectTask *)&effectTasks[currentEffectTask];
    freezeSnowAnimation = GetSecondOfSet(0, freezeSet);
    freezeSnowTexture = GetSpriteOfSet(0, freezeSet);
    if (flake->frame < 5) {
        freezeSnowBlue = flake->frame * 128 / 5;
        freezeSnowGreen = freezeSnowBlue;
        freezeSnowRed = freezeSnowGreen;
    } else {
        freezeSnowBlue = 128;
        freezeSnowGreen = freezeSnowBlue;
        freezeSnowRed = freezeSnowGreen;
    }
    theAge = flake->frame + flake->state;
    if (theAge < 25) {
        if (!battlePaused) {
            flake->y += PsxSin((flake->frame << 12) / 40) * 70 >> 12;
        }
    } else {
        theAge -= 25;
        if (theAge < 5) {
            if (!theAge) {
                flake->stepX = (freezeTargetX - flake->x) / 5;
                flake->stepY = (freezeTargetY - flake->y) / 5;
                flake->stepZ = (freezeTargetZ - flake->z) / 5;
            }
            if (!battlePaused) {
                flake->x += flake->stepX;
                flake->y += flake->stepY;
                flake->z += flake->stepZ;
            }
        } else {
            flake->state = 0xffff;
            return;
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)flake + 4), flake->valueC, 0);
    freezePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&freezeSnowAnimation, battleOrderingTable + 112, 12, freezePacketPointer);
    if (!battlePaused) {
        flake->frame++;
    }
}

/* WHAT IT DOES: Draws the block of ice that holds the target of Freeze.
 * HOW: It comes out of black in 5 frames, stays for 40 and fades in 15. While it fades in or
 *      out the see-through copy of the model is drawn.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058D575 ff7 DrawFreezeIceBlock */
void DrawFreezeIceBlock(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    age = effect->frame;
    if (age < 5) {
        freezeBlockFlags = 136;
        freezeBlockFade = age * -0x1000 / 5 + 0x1000;
        freezeBlockModel = GetDrawingOfSet(2, freezeSet);
    } else {
        age -= 5;
        if (age < 40) {
            freezeBlockFlags = 128;
            freezeBlockFade = 0;
            freezeBlockModel = GetDrawingOfSet(1, freezeSet);
        } else {
            age -= 40;
            if (age < 15) {
                freezeBlockFlags = 136;
                freezeBlockFade = (age << 12) / 15;
                freezeBlockModel = GetDrawingOfSet(2, freezeSet);
            } else {
                effect->state = 0xffff;
                return;
            }
        }
    }
    freezeBlockX = effect->x;
    freezeBlockY = effect->y;
    freezeBlockZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, freezeBlockMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    freezePacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeBlockModel, battleOrderingTable + 112, 12, freezePacketPointer);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the flash of light when the ice of Freeze closes.
 * HOW: The place is turned into a point of the screen first, and the model is drawn flat on the
 *      screen, over nearly all else. It grows for 4 frames and fades for 4.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058D71F ff7 DrawFreezeFlash */
void DrawFreezeFlash(void)
{
    s16 screenPoint[2];
    int screenCentreY;
    int screenCentreX;
    int flags;
    EffectTask *flashHeld;
    int ageWord;
    int scale;
    int depthValue;

    flashHeld = &effectTasks[currentEffectTask];
    freezeFlashModel = GetDrawingOfSet(8, freezeSet);
    ageWord = flashHeld->frame;
    if (ageWord < 4) {
        freezeFlashFade = 0;
        scale = ageWord * 0x1100 / 4 + 0x400;
    } else {
        ageWord -= 4;
        if (ageWord < 4) {
            freezeFlashFade = (ageWord << 12) / 4;
            scale = 0x1500;
        } else {
            flashHeld->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTransPers((EffectScratchVector *)((int)flashHeld + 4), (EffectScratchVector *)screenPoint, &depthValue, &flags);
    PsxReadGeomOffset(&screenCentreX, &screenCentreY);
    freezeFlashX = (screenPoint[0] - screenCentreX) * 32;
    freezeFlashY = (screenPoint[1] - screenCentreY) * 32;
    freezeFlashZ = PsxReadGeomScreen() * 32;
    freezeFlashScaleZ = scale;
    freezeFlashScaleY = freezeFlashScaleZ;
    freezeFlashScaleX = freezeFlashScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)&freezeFlashScaleX);
    PsxSetTransMatrix((PsxMatrixNode *)&freezeFlashScaleX);
    PsxSetFarColour(0, 0, 0);
    freezePacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeFlashModel, battleOrderingTable + 0x4084, 0, freezePacketPointer);
    if (!battlePaused) {
        flashHeld->frame++;
    }
}

/* WHAT IT DOES: Starts the breeze that blows over the ground in Freeze.
 * HOW: It would start one every 5 frames, but ends after 5, so there is only one. It halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058D8C2 ff7 StartFreezeBreeze */
void StartFreezeBreeze(void)
{
    EffectTask *breeze;
    EffectTask *oneEffect;

    oneEffect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(oneEffect->frame % 5)) {
            breeze = &effectTasks[StartEffectTask((int)DrawFreezeBreeze)];
            breeze->x = freezeTargetX;
            breeze->y = 0;
            breeze->z = freezeTargetZ;
        }
        oneEffect->frame++;
        if (oneEffect->frame >= 5) {
            oneEffect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the breeze that spreads from the target of Freeze.
 * HOW: It lives for 15 frames, spreads to the full size on the ground and to half of that in
 *      height, and fades in the last 5.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058D966 ff7 DrawFreezeBreeze */
void DrawFreezeBreeze(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *effect;
    int age;

    effect = &effectTasks[currentEffectTask];
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    freezeBreezeModel = GetDrawingOfSet(5, freezeSet);
    age = effect->frame;
    if (age < 10) {
        freezeBreezeFade = 0;
    } else {
        age -= 10;
        if (age < 5) {
            freezeBreezeFade = (age << 12) / 5;
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    freezeBreezeScaleZ = effect->frame * 0xf00 / 15 + 256;
    freezeBreezeScaleX = freezeBreezeScaleZ;
    freezeBreezeScaleY = effect->frame * 0x700 / 15 + 256;
    freezeBreezeX = effect->x;
    freezeBreezeY = effect->y;
    freezeBreezeZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&freezeBreezeScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    freezePacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeBreezeModel, battleOrderingTable + 112, 12, freezePacketPointer);
    if (!battlePaused) {
        effect->frame++;
    }
}

/* WHAT IT DOES: Draws the ice at the foot of the block of Freeze.
 * HOW: It grows for 5 frames, stays for 30 and fades in 15. The see-through copy of the model
 *      is drawn while it fades.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058DAE4 ff7 DrawFreezeIceBase */
void DrawFreezeIceBase(void)
{
    EffectScratchWork *viewMatrix;
    EffectTask *theBase;
    int age;

    theBase = &effectTasks[currentEffectTask];
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    age = theBase->frame;
    if (age < 5) {
        freezeBaseFlags = 128;
        freezeBaseFade = 0;
        freezeBaseScaleZ = theBase->frame * 720 / 5 + 128;
        freezeBaseScaleY = freezeBaseScaleZ;
        freezeBaseScaleX = freezeBaseScaleY;
        freezeBaseModel = GetDrawingOfSet(3, freezeSet);
    } else {
        age -= 5;
        if (age < 30) {
            freezeBaseFlags = 128;
            freezeBaseFade = 0;
            freezeBaseScaleZ = 848;
            freezeBaseScaleY = freezeBaseScaleZ;
            freezeBaseScaleX = freezeBaseScaleY;
            freezeBaseModel = GetDrawingOfSet(3, freezeSet);
        } else {
            age -= 30;
            if (age < 15) {
                freezeBaseFlags = 136;
                freezeBaseFade = (age << 12) / 15;
                freezeBaseScaleZ = 848;
                freezeBaseScaleY = freezeBaseScaleZ;
                freezeBaseScaleX = freezeBaseScaleY;
                freezeBaseModel = GetDrawingOfSet(4, freezeSet);
            } else {
                theBase->state = 0xffff;
                return;
            }
        }
    }
    freezeBaseX = theBase->x;
    freezeBaseY = theBase->y;
    freezeBaseZ = theBase->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&freezeBaseScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    freezePacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeBaseModel, battleOrderingTable + 112, 12, freezePacketPointer);
    if (!battlePaused) {
        theBase->frame++;
    }
}

/* WHAT IT DOES: Starts the three rings that burst from the ice of Freeze.
 * HOW: One each on frames 0, 3 and 6, at random heights up to 2500 over the ground, with random
 *      size and speed. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058DCFB ff7 StartFreezeRings */
void StartFreezeRings(void)
{
    ShownEffectTask *theRing;
    EffectTask *effect;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(effect->frame % 3)) {
            theRing = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeRing)];
            theRing->x = effect->x;
            theRing->y = -(rand() % 0x884 + 320);
            theRing->z = effect->z;
            theRing->valueC = rand() % 768 + 0x400;
            theRing->stepC = rand() % 256 + 768;
        }
        effect->frame++;
        if (effect->frame >= 9) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one ring of Freeze that flies apart.
 * HOW: It lives for 13 frames and fades in the last 10. Its size grows a little less each
 *      frame. The height of the ring itself does not grow.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058DDF2 ff7 DrawFreezeRing */
void DrawFreezeRing(void)
{
    EffectScratchWork *viewMatrix;
    ShownEffectTask *effect;
    int age;

    effect = (ShownEffectTask *)&effectTasks[currentEffectTask];
    viewMatrix = (EffectScratchWork *)GetScratchpad(0);
    freezeRingModel = GetDrawingOfSet(7, freezeSet);
    age = effect->frame;
    if (age < 3) {
        freezeRingFade = 0;
    } else {
        age -= 3;
        if (age < 10) {
            freezeRingFade = (age << 12) / 10;
        } else {
            effect->state = 0xffff;
            return;
        }
    }
    freezeRingScaleZ = effect->valueC;
    freezeRingScaleX = freezeRingScaleZ;
    freezeRingX = effect->x;
    freezeRingY = effect->y;
    freezeRingZ = effect->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&freezeRingScaleX, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    PsxSetFarColour(0, 0, 0);
    freezePacketPointer = DrawEffectModel((ModelDrawRequest *)&freezeRingModel, battleOrderingTable + 112, 12, freezePacketPointer);
    if (!battlePaused) {
        effect->valueC += effect->stepC;
        effect->stepC = effect->stepC * 0x950 >> 12;
        effect->frame++;
    }
}

/* WHAT IT DOES: Starts the mist round the ice of Freeze.
 * HOW: For 40 frames, three puffs a frame that sink from up to 3000 over the ground, and three
 *      that crawl outwards over the ground. All start 1000 to 1500 from the middle and have a
 *      random size. It halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058DF6A ff7 StartFreezeMist */
void StartFreezeMist(void)
{
    MovingEffectTask *mist;
    int i;
    int oneDistance;
    EffectTask *effect;
    int angle;

    effect = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (i = 0; i < 3; i++) {
            mist = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeMistPuff)];
            angle = rand() & 0xfff;
            oneDistance = rand() % 500 + 1000;
            mist->x = effect->x + (PsxSin(angle) * oneDistance >> 12);
            mist->y = -(rand() % 0x9c4 + 500);
            mist->z = effect->z + (PsxCos(angle) * oneDistance >> 12);
            mist->stepX = 0;
            mist->stepY = 50;
            mist->stepZ = 0;
            mist->valueC = rand() % 0x2800 + 0x1000;
        }
        for (i = 0; i < 3; i++) {
            mist = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawFreezeMistPuff)];
            angle = rand() & 0xfff;
            oneDistance = rand() % 500 + 1000;
            mist->x = effect->x + (PsxSin(angle) * oneDistance >> 12);
            mist->y = 0;
            mist->z = effect->z + (PsxCos(angle) * oneDistance >> 12);
            mist->stepX = PsxSin(angle) * 130 >> 12;
            mist->stepY = 0;
            mist->stepZ = PsxCos(angle) * 130 >> 12;
            mist->valueC = rand() % 0x2800 + 0x1000;
        }
        effect->frame++;
        if (effect->frame >= 40) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Moves and draws one puff of the mist of Freeze.
 * HOW: A sprite that faces the camera and ends with its last frame. It stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0058E1BF ff7 DrawFreezeMistPuff */
void DrawFreezeMistPuff(void)
{
    MovingEffectTask *puff;

    puff = (MovingEffectTask *)&effectTasks[currentEffectTask];
    freezeMistAnimation = GetSecondOfSet(6, freezeSet);
    freezeMistTexture = GetSpriteOfSet(6, freezeSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), puff->valueC, 0);
    freezeMistFrame = puff->frame;
    freezePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&freezeMistAnimation, battleOrderingTable + 112, 12, freezePacketPointer);
    if (!battlePaused) {
        puff->frame++;
        puff->x += puff->stepX;
        puff->y += puff->stepY;
        puff->z += puff->stepZ;
        if (freezeMistAnimation && puff->frame >= freezeMistAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}
