#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named HIKARI,
 *      light, unless they are there already.
 * HOW: Asks for the 2 files of the folder SPECIAL/HIKARI with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x005593E0 ff7 LoadHikariDrawings */
void LoadHikariDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hikariSet) {
        fileCount = 2;
        drawings = hikariFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/HIKARI", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&hikariSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack with a flash of light. The game's name
 *      for its files is HIKARI, light.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 107 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00559470 ff7 StartHikariEffect */
void StartHikariEffect(int targets, int attacker)
{
    LoadHikariDrawings();
    ForEachTarget(targets, attacker, 4, (int)StartHikariOnTarget);
    PlayBattleSoundAtActor(107, attacker, 64);
}

/* WHAT IT DOES: Starts the flash of light of the Hikari attack for one target.
 * HOW: The task gets the place of the attacker's tenth attach part and the number of the
 *      target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x005594A2 ff7 StartHikariOnTarget */
void StartHikariOnTarget(s16 target, int attacker)
{
    EffectTask *started;
    int unused;

    started = &effectTasks[StartEffectTask((int)RunHikari)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    started->pictureIndex = target;
}

/* WHAT IT DOES: Runs the Hikari attack on one target frame by frame.
 * HOW: Frame 0 starts the flash 100 in front of the attacker's attach part. The direction is
 *      worked out from a second point that nothing fills in. Frames 2 and 3 show a black stage
 *      with all ten actors hidden, whose flags are kept and put back on frame 4. From frame 4
 *      the screen turns white and from frame 20 the white goes again. The target is hit on
 *      frame 30 with sound 149, and until frame 34 two sparks a frame appear round it. The task
 *      ends after 40 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005594F6 ff7 RunHikari */
void RunHikari(void)
{
    int depthFlags;
    s16 arm[2];
    s16 offsetZNow;
    int matrix[4];
    int theShiftXY[2];
    int shiftDepth[2];
    EffectTask *child;
    int notUsed;
    s16 i;
    MovingEffectTask *effect;

    effect = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!effect->frame) {
            child = &effectTasks[StartEffectTask((int)DrawHikariFlash)];
            child->stepX = 0;
            child->stepX = 0;
            child->stepY = PsxArcTan(effect->stepX - effect->x, effect->stepZ - effect->z);
            arm[1] = 0;
            arm[0] = arm[1];
            offsetZNow = 100;
            PsxRotMatrixYXZ((EffectScratchVector *)((int)child + 12), (PsxMatrix *)matrix);
            *(int *)((char *)shiftDepth + 2) = 0;
            *(int *)((char *)theShiftXY + 6) = *(int *)((char *)shiftDepth + 2);
            *(int *)((char *)theShiftXY + 2) = *(int *)((char *)theShiftXY + 6);
            PsxSetRotMatrix((PsxTurnMatrix *)matrix);
            PsxSetTransMatrix((PsxMatrixNode *)matrix);
            PsxRotTransSV((EffectScratchVector *)arm, (EffectScratchVector *)arm, &depthFlags);
            child->x = effect->x + arm[0];
            child->y = effect->y + arm[1];
            child->z = effect->z + offsetZNow;
        }
        if (effect->frame == 2) {
            stageColourBlue = 0;
            stageColourGreen = stageColourBlue;
            stageColourRed = stageColourGreen;
            stageFadeLevel = 0x1000;
            for (i = 0; i < 10; i++) {
                hikariActorFlags[i] = battleActorStates[i].displayFlags;
                battleActorStates[i].displayFlags |= 2;
            }
        }
        if (effect->frame == 4) {
            stageFadeLevel = 0;
            FadeScreenToWhite(15);
            for (i = 0; i < 10; i++) {
                battleActorStates[i].displayFlags = hikariActorFlags[i];
            }
        }
        if (effect->frame == 20) {
            FadeScreenFromWhite(15);
        }
        if (effect->frame == 30) {
            ShowTargetHit(effect->stepD);
            PlayBattleSoundAtActor(149, effect->stepD, 64);
        }
        if (effect->frame > 30 && effect->frame < 35) {
            for (i = 0; i < 2; i++) {
                child = &effectTasks[StartEffectTask((int)DrawHikariSpark)];
                GetActorBonePosition(effect->stepD, battleActorStates[effect->stepD].centerPart, (PointWork *)((int)child + 4));
                child->x += rand() % 1000 - 500;
                child->y += rand() % 1000 - 500;
                child->z += rand() % 1000 - 500;
            }
        }
        effect->frame++;
        if (effect->frame == 40) {
            effect->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the flash of light at the attacker in the Hikari attack.
 * HOW: The picture faces the camera at one and a half times its size, shows one frame after the
 *      other and ends after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055988A ff7 DrawHikariFlash */
void DrawHikariFlash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hikariFlashSprite = GetSecondOfSet(0, hikariSet);
    hikariFlashTexture = GetSpriteOfSet(0, hikariSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    hikariFlashFrame = task->frame;
    hikariPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hikariFlashSprite, battleOrderingTable + 112, 12, hikariPacketPointer);
    if (battlePaused) {
    } else if (hikariFlashSprite) {
        task->frame++;
        if (task->frame >= hikariFlashSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark round the target of the Hikari attack.
 * HOW: The picture faces the camera at twice its size, shows one frame after the other and ends
 *      after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0055995D ff7 DrawHikariSpark */
void DrawHikariSpark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hikariSparkSprite = GetSecondOfSet(1, hikariSet);
    hikariSparkTexture = GetSpriteOfSet(1, hikariSet);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    hikariSparkFrame = task->frame;
    hikariPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hikariSparkSprite, battleOrderingTable + 112, 12, hikariPacketPointer);
    if (!battlePaused && hikariSparkSprite) {
        task->frame++;
        if (task->frame >= hikariSparkSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
