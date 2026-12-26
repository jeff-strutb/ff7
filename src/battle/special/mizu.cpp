#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named MIZU,
 *      water, unless they are there already.
 * HOW: Asks for the 3 files of the folder SPECIAL/MIZU with keep kind 0. Does nothing while the
 *      battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x0054F200 ff7 LoadMizuDrawings */
void LoadMizuDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !mizuSet) {
        fileCount = 3;
        drawings = mizuFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/MIZU", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&mizuSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack that shoots a jet of water at its
 *      target. The game's name for its files is MIZU, water.
 * HOW: Sets the size of the jet and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054F290 ff7 StartMizuEffect */
void StartMizuEffect(int targets, int attacker)
{
    mizuJetQuarters = 1;
    mizuJetScaleX = 0x2000;
    mizuJetLength = 0;
    mizuJetScaleZ = 0x2000;
    StartMizuTargets(targets, attacker);
}

/* WHAT IT DOES: Starts the Mizu attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 235 for the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054F2CC ff7 StartMizuTargets */
void StartMizuTargets(int targets, int attacker)
{
    LoadMizuDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartMizuOnTarget);
    PlayBattleSoundAtActor(235, attacker, 0);
}

/* WHAT IT DOES: Starts the jet of the Mizu attack for one target.
 * HOW: The task gets the place of the attacker's ninth attach part, the middle of the target
 *      and its number.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x0054F301 ff7 StartMizuOnTarget */
void StartMizuOnTarget(int victim, int attacker)
{
    EffectTask *started;
    int unused;

    started = &effectTasks[StartEffectTask((int)RunMizu)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)started + 4));
    GetActorBonePosition(victim, battleActorStates[victim].centerPart, (PointWork *)((int)started + 12));
    started->target = victim;
}

/* WHAT IT DOES: Runs the Mizu attack on one target frame by frame.
 * HOW: Frame 0 starts the jet and works out how long it has to be for the way. From frame 6 to
 *      9 three splashes a frame appear at the target, two of the first kind and one of the
 *      second. The target is hit on frame 10 and the task ends after 15. Stands still while the
 *      battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054F379 ff7 RunMizu */
void RunMizu(void)
{
    int curUnused[11];
    MovingEffectTask *child;
    int notUsed;
    s16 i;
    s16 oneDistance;
    MovingEffectTask *effect;
    s16 difference[2];
    s16 gapZ;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizuJet)];
            child->valueC = PsxArcTan(effect->stepX - effect->x, effect->stepZ - effect->z);
            child->x = effect->x;
            child->y = effect->y;
            child->z = effect->z;
            child->stepX = effect->stepX - effect->x;
            difference[0] = child->stepX;
            child->stepY = effect->stepY - effect->y;
            difference[1] = child->stepY;
            child->stepZ = effect->stepZ - effect->z;
            gapZ = child->stepZ;
            oneDistance = PsxSquareRoot0(difference[0] * difference[0] + difference[1] * difference[1] + gapZ * gapZ);
            child->valueD = (oneDistance << 12) / 0xaf0;
        }
        if (effect->frame == 10) {
            ShowTargetHit(effect->target);
        }
        if (effect->frame > 5 && effect->frame < 10) {
            for (i = 0; i < 2; i++) {
                child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizuSplash)];
                GetActorBonePosition(effect->target, battleActorStates[effect->target].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 0x4b0 - 600;
                child->y += rand() % 0x4b0 - 600;
                child->z += rand() % 0x4b0 - 600;
                child->stepD = 0;
            }
            child = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawMizuSplash)];
            GetActorBonePosition(effect->target, battleActorStates[effect->target].centerPart, (PointWork *)((int)child + 4));
            child->x += rand() % 600 - 300;
            child->y += rand() % 600 - 300;
            child->z += rand() % 600 - 300;
            child->stepD = 1;
        }
        effect->frame++;
        if (effect->frame == 15) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one splash at the target of the Mizu attack.
 * HOW: The first kind is one and a half times its size, the second twice; the second uses a
 *      picture of the battle's own. Both are drawn at three quarters of their brightness and
 *      end after the last frame. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054F6DC ff7 DrawMizuSplash */
void DrawMizuSplash(void)
{
    int firstDrawing;
    int secondDrawing;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    firstDrawing = 1;
    secondDrawing = 2;
    PlaceScaledBillboard((EffectScratchVector *)((int)oneTask + 4), oneTask->pictureIndex ? 0x2000 : 0x1800, 0);
    mizuSplashFrame = oneTask->frame;
    mizuSplashBlue = 96;
    mizuSplashGreen = mizuSplashBlue;
    mizuSplashRed = mizuSplashGreen;
    mizuSplashSprite = GetSecondOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), mizuSet);
    if (oneTask->pictureIndex != 1) {
        mizuSplashTexture = GetSpriteOfSet(*(int *)((char *)&firstDrawing + oneTask->pictureIndex * 4), mizuSet);
    } else {
        mizuSplashTexture = GetBattleTexture(3, battleResources);
    }
    mizuPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&mizuSplashSprite, battleOrderingTable + 112, 12, mizuPacketPointer);
    if (battlePaused) {
    } else if (mizuSplashSprite) {
        oneTask->frame++;
        if (oneTask->frame >= mizuSplashSprite->kind->frameCount) {
            oneTask->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the jet of water of the Mizu attack.
 * HOW: The model points to the target. It gets longer by a quarter of the way a frame for 4
 *      frames and then narrower by half its size. Ends after 8 frames. All jets share one
 *      length and width. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0054F825 ff7 DrawMizuJet */
void DrawMizuJet(void)
{
    int turnMatrix[4];
    int shiftXY[2];
    int shiftDepth[2];
    ShownEffectTask *task;
    int wayMatrix[8];
    int screenMatrix[8];

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    mizuJetModel = GetDrawingOfSet(0, mizuSet);
    BuildDirectionMatrix((PsxMatrix *)((int)task + 12), (PsxMatrix *)wayMatrix);
    PsxRotMatrix((EffectScratchVector *)mizuJetTurn, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)wayMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    mizuJetLength = task->valueD * mizuJetQuarters / 4;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&mizuJetScaleX);
    *(int *)((char *)shiftXY + 2) = task->x;
    *(int *)((char *)shiftXY + 6) = task->y;
    *(int *)((char *)shiftDepth + 2) = task->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)screenMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)screenMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)screenMatrix);
    PsxSetFarColour(0, 0, 0);
    mizuPacketPointer = DrawEffectModel((ModelDrawRequest *)&mizuJetModel, battleOrderingTable + 112, 12, mizuPacketPointer);
    if (battlePaused) {
    } else {
        if (task->frame < 4) {
            mizuJetQuarters++;
        } else {
            mizuJetScaleX -= 0x800;
            mizuJetScaleZ -= 0x800;
        }
        task->frame++;
        if (task->frame == 8) {
            task->state = 0xffff;
        }
    }
}
