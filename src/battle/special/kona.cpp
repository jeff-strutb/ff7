#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named KONA,
 *      powder, unless they are there already.
 * HOW: Asks for the 5 files of the folder SPECIAL/KONA with keep kind 0. Does nothing while the
 *      battle has no resources. Sets the tint of the screen to 0 first.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0051F560 ff7 LoadKonaDrawings */
void LoadKonaDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    konaTint = 0;
    if (battleResources && !konaSet) {
        fileCount = 5;
        drawings = konaFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/KONA", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&konaSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that blows a stream of powder at its
 *      target. The game's name for its files is KONA, powder.
 * HOW: Clears the mark that ends the powder and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051F5F9 ff7 StartKonaEffect */
void StartKonaEffect(int targets, int attacker)
{
    konaOver = 0;
    StartKonaTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Kona attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them, plays
 *      sound 286, clears the puffs of powder and starts the tint of the screen.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051F617 ff7 StartKonaTargets */
void StartKonaTargets(int targets, int attacker)
{
    LoadKonaDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartKonaOnTarget);
    PlayBattleSoundAtActor(286, attacker, 0);
    ClearKonaPuffs();
    StartEffectTask((int)TintKonaScreen);
}

/* WHAT IT DOES: Turns the screen purple during the Kona attack.
 * HOW: The tint grows by 3 a frame for 16 frames and goes again from frame 85. After 100 frames
 *      the task sets the mark that ends the task of the powder, and ends. Stands still while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051F65E ff7 TintKonaScreen */
void TintKonaScreen(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    battlePacketPointer = AddScreenColour(konaTint, 0, konaTint);
    if (battlePaused) {
    } else {
        if (task->frame < 16) {
            konaTint += 3;
        }
        if (task->frame > 84) {
            konaTint -= 3;
        }
        task->frame++;
        if (task->frame == 100) {
            konaOver = 1;
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the powder of the Kona attack for one target.
 * HOW: The task gets the place of the attacker's tenth attach part, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0051F709 ff7 StartKonaOnTarget */
void StartKonaOnTarget(int victim, int attacker)
{
    EffectTask *started;
    int unused;

    started = &effectTasks[StartEffectTask((int)RunKona)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Kona attack on one target frame by frame.
 * HOW: Frame 0 starts the stream of powder, which needs 24 frames for the way. Frame 48 starts
 *      a burst at the target with sound 411. The target is hit on frame 70 and the task ends
 *      after 80. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051F781 ff7 RunKona */
void RunKona(void)
{
    int notUsed[11];
    ShownEffectTask *started;
    int unusedHere[3];
    MovingEffectTask *effect;
    s16 wayX;
    s16 gapZ;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunKonaStream)];
            started->valueC = PsxArcTan(effect->stepX - effect->x, effect->stepZ - effect->z);
            started->x = effect->x;
            started->y = effect->y;
            started->z = effect->z;
            wayX = effect->stepX - started->x;
            gapZ = effect->stepZ - started->z;
            started->valueD = PsxSquareRoot0(wayX * wayX + gapZ * gapZ) / 24;
        }
        if (effect->frame == 70) {
            ShowTargetHit(effect->target);
        }
        if (effect->frame == 48) {
            started = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawKonaBurst)];
            started->x = effect->stepX;
            started->y = effect->stepY;
            started->z = effect->stepZ;
            PlayBattleSoundAtActor(411, effect->target, 0);
        }
        effect->frame++;
        if (effect->frame == 80) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the burst at the target of the Kona attack.
 * HOW: The model faces the camera, starts at half its size, grows by 300 of 4096 a frame and
 *      fades to black. For 20 frames two flakes a frame start on a circle of 600 round it. Ends
 *      after 30 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051F936 ff7 DrawKonaBurst */
void DrawKonaBurst(void)
{
    int projectionFlagsKept;
    int spinMatrix[9];
    s16 pictureMatrix;
    s16 curMatrixRowA[2];
    s16 matrixMiddle;
    s16 matrixRowC;
    s16 matrixCorner[8];
    EffectTask *child;
    s16 i;
    int oneNotUsed;
    EffectTask *current;
    int spare;
    s16 angle;

    current = &effectTasks[currentEffectTask];
    konaBurstModel = GetDrawingOfSet(0, konaSet);
    for (i = 0; i < 3; i++) {
        *(s16 *)((char *)&matrixRowC + i * 2) = 0;
        curMatrixRowA[i + 1] = 0;
        *(s16 *)((char *)&pictureMatrix + i * 2) = 0;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    PsxRotTrans((EffectScratchVector *)((int)current + 4), (EffectScratchWork *)((char *)matrixCorner + 2), &projectionFlagsKept);
    matrixCorner[0] = current->frame * 300 + 0x800;
    matrixMiddle = matrixCorner[0];
    pictureMatrix = matrixMiddle;
    PsxRotMatrixYXZ((EffectScratchVector *)konaBurstTurn, (PsxMatrix *)spinMatrix);
    PsxMulMatrix((PsxTurnMatrix *)&pictureMatrix, (PsxMatrix *)spinMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)&pictureMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&pictureMatrix);
    PsxSetFarColour(0, 0, 0);
    konaBurstFade = current->frame * 128;
    konaPacketPointer = DrawEffectModel((ModelDrawRequest *)&konaBurstModel, battleOrderingTable + 112, 12, konaPacketPointer);
    if (battlePaused) {
    } else {
        if (current->frame < 20) {
            for (i = 0; i < 2; i++) {
                angle = rand() % 0x1000;
                child = &effectTasks[StartEffectTask((int)DrawKonaFlake)];
                child->x = current->x + (PsxSin(angle) * 600 >> 12);
                child->y = current->y + current->frame * 50 + rand() % 800 + (-1000);
                child->z = current->z + (PsxCos(angle) * 600 >> 12);
                child->pictureIndex = 0;
            }
        }
        current->frame++;
        if (current->frame == 30) {
            current->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flake at the target of the Kona attack.
 * HOW: Shows one of two animations; only the first is ever asked for. It is three times its
 *      size and sinks by 20 a frame. Ends after the last frame. Stands still while the battle
 *      is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051FBA1 ff7 DrawKonaFlake */
void DrawKonaFlake(void)
{
    int firstDrawing;
    int drawingB;
    EffectTask *current;

    current = &effectTasks[currentEffectTask];
    firstDrawing = 3;
    drawingB = 4;
    PlaceScaledBillboard((EffectScratchVector *)((int)current + 4), current->pictureIndex ? 0x2000 : 0x3000, 0);
    konaFlakeFrame = current->frame;
    konaFlakeSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + current->pictureIndex * 4), konaSet);
    konaFlakeTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + current->pictureIndex * 4), konaSet);
    konaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&konaFlakeSprite, battleOrderingTable + 112, 12, konaPacketPointer);
    if (battlePaused) {
    } else {
        if (!current->pictureIndex) {
            current->y += 20;
        }
        if (konaFlakeSprite) {
            current->frame++;
            if (current->frame >= konaFlakeSprite->kind->frameCount) {
                current->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Blows the powder of the Kona attack from the attacker towards the target.
 * HOW: For 32 frames every second frame sets up a puff. The puff flies towards the target on a
 *      slope that swings up, and gets a random angle for its sparkle; the later it starts, the
 *      larger the circle and the size of that sparkle. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051FCC6 ff7 RunKonaStream */
void RunKonaStream(void)
{
    s16 spin[2];
    s16 angleZ;
    int projectionFlags;
    s16 flight[2];
    s16 flightZ;
    int theMatrix[4];
    int matrixShift[2];
    int shiftZ[2];
    KonaPuffStart *puff;
    s16 thisRadius;
    ShownEffectTask *oneTask;

    oneTask = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!(oneTask->frame % 2)) {
            thisRadius = (PsxSin(oneTask->frame * 64) * 320 >> 12) + 320;
            puff = (KonaPuffStart *)(TakeKonaPuff() * 32 + (int)konaPuffs);
            puff->x = oneTask->x;
            puff->y = oneTask->y;
            puff->z = oneTask->z;
            puff->picture = oneTask->frame >> 1;
            puff->sparkleSize = thisRadius * 10 + 0x1000;
            puff->radius = thisRadius;
            puff->angle = rand() % 0x1000;
            flight[0] = 0;
            flight[1] = 0;
            flightZ = oneTask->valueD;
            spin[0] = 0;
            spin[1] = -PsxSin(oneTask->frame * 136) / 16;
            angleZ = 512;
            PsxRotMatrixZYX((ShownEffectTask *)spin, (PsxMatrixNode *)theMatrix);
            PsxRotMatrixY(oneTask->valueC, (PsxMatrix *)theMatrix);
            *(int *)((char *)shiftZ + 2) = 0;
            *(int *)((char *)matrixShift + 6) = *(int *)((char *)shiftZ + 2);
            *(int *)((char *)matrixShift + 2) = *(int *)((char *)matrixShift + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)theMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)theMatrix);
            PsxRotTransSV((EffectScratchVector *)flight, (EffectScratchVector *)((int)puff + 12), &projectionFlags);
        }
        oneTask->frame++;
        if (oneTask->frame == 32) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Clears the puffs of powder of the Kona attack and starts their task.
 * HOW: Marks all 150 puffs as free.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0051FE8D ff7 ClearKonaPuffs */
void ClearKonaPuffs(void)
{
    s16 i;
    KonaPuffState *puff;

    puff = (KonaPuffState *)konaPuffs;
    for (i = 0; i < 150; i++) {
        puff->frame = 0;
        puff->state = 0;
        puff += 8;
    }
    StartEffectTask((int)RunKonaPuffs);
}

/* WHAT IT DOES: Shows the puffs of powder of the Kona attack.
 * HOW: Goes through all 150, draws those in use and frees the ones that have ended. Ends when
 *      the tint of the screen has set the mark.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0051FEE7 ff7 RunKonaPuffs */
void RunKonaPuffs(void)
{
    KonaPuffState *thePuff;
    s16 *task;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    thePuff = (KonaPuffState *)konaPuffs;
    for (konaPuffIndex = 0; konaPuffIndex < 150; konaPuffIndex++) {
        if (thePuff->state == 1) {
            DrawKonaPuff();
            if (thePuff->state == -1) {
                thePuff->frame = 0;
                thePuff->state = 0;
            }
        }
        thePuff += 8;
    }
    if (konaOver == 1) {
        *task = 0xffff;
    }
}

/* WHAT IT DOES: Draws one puff of powder of the Kona attack with a sparkle that circles round
 *      it, and moves it on.
 * HOW: The puff keeps the frame it was given at the start. The sparkle runs through its frames,
 *      but takes the number of frames of the puff's animation for its own. The puff ends after
 *      twice as many frames as that animation has. Stands still while the battle is paused.
 * Entry: none; the number of the puff is in a global.
 * Exit: nothing. */
/* @implements 0x0051FF81 ff7 DrawKonaPuff */
void DrawKonaPuff(void)
{
    s16 place[2];
    s16 placeZ;
    KonaPuff *puff;

    puff = (KonaPuff *)(konaPuffIndex * 32 + (int)konaPuffs);
    konaPuffSprite = GetSecondOfSet(1, konaSet);
    konaPuffTexture = GetSpriteOfSet(1, konaSet);
    konaSparkleSprite = GetSecondOfSet(2, konaSet);
    konaSparkleTexture = GetBattleTexture(1, battleResources);
    PlaceScaledBillboard((EffectScratchVector *)((int)puff + 4), 0x2000, 0);
    konaPuffFrame = puff->picture;
    konaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&konaPuffSprite, battleOrderingTable + 112, 12, konaPacketPointer);
    place[0] = puff->x + (PsxCos(puff->angle) * puff->radius >> 12);
    place[1] = puff->y + (PsxSin(puff->angle) * puff->radius >> 12);
    placeZ = puff->z;
    PlaceScaledBillboard((EffectScratchVector *)place, puff->sparkleSize, 0);
    konaSparkleFrame = puff->frame % konaPuffSprite->kind->frameCount;
    konaPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&konaSparkleSprite, battleOrderingTable + 112, 12, konaPacketPointer);
    if (battlePaused) {
    } else {
        puff->x += puff->stepX;
        puff->y += puff->stepY;
        puff->z += puff->stepZ;
        puff->angle += 256;
        if (konaPuffSprite) {
            puff->frame++;
            if (puff->frame >> 1 >= konaPuffSprite->kind->frameCount) {
                puff->state = 0xffff;
            }
        }
    }
}

/* WHAT IT DOES: Takes a free puff of powder for the Kona attack.
 * HOW: Looks for the first of 150 that is free. When all are in use it plays sound 6 and gives
 *      the first one again.
 * Entry: nothing.
 * Exit: the number of the puff. */
/* @implements 0x0052018C ff7 TakeKonaPuff */
s16 TakeKonaPuff(void)
{
    s16 index;
    s16 *puffState;

    puffState = (s16 *)konaPuffs;
    for (index = 0; index < 150; index++) {
        if (!*puffState) {
            *puffState = 1;
            return index;
        }
        puffState += 16;
    }
    index = 0;
    PlayBattleSoundAtActor(6, -1, 64);
    return 0;
}
