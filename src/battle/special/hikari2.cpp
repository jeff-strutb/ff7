#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      HIKARI2, light, unless they are there already.
 * HOW: Asks for the 2 files of the folder SPECIAL/HIKARI2 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00534680 ff7 LoadHikari2Drawings */
void LoadHikari2Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hikari2Set) {
        fileCount = 2;
        drawings = hikari2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/HIKARI2", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&hikari2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack with a flash of light that turns the
 *      screen blue. The game's name for its files is HIKARI2.
 * HOW: Sets the blue and its step to 0 and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00534710 ff7 StartHikari2Effect */
void StartHikari2Effect(int targets, int attacker)
{
    hikari2Blue = 0;
    hikari2BlueStep = 0;
    StartHikari2Targets(targets, attacker);
}

/* WHAT IT DOES: Starts the Hikari2 attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 107 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00534737 ff7 StartHikari2Targets */
void StartHikari2Targets(int targets, int attacker)
{
    LoadHikari2Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartHikari2OnTarget);
    PlayBattleSoundAtActor(107, attacker, 64);
}

/* WHAT IT DOES: Starts the flash of light of the Hikari2 attack for one target.
 * HOW: The task gets the place of the attacker's tenth attach part and the number of the
 *      target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00534769 ff7 StartHikari2OnTarget */
void StartHikari2OnTarget(s16 target, int attacker)
{
    EffectTask *started;
    int unused;

    started = &effectTasks[StartEffectTask((int)RunHikari2)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    started->pictureIndex = target;
}

/* WHAT IT DOES: Runs the Hikari2 attack on one target frame by frame.
 * HOW: Frame 0 starts the flash 100 in front of the attacker's attach part. The direction is
 *      worked out from a second point that nothing fills in. Frames 2 and 3 show a black stage
 *      with all ten actors hidden, whose flags are kept and put back on frame 4. From frame 4
 *      the screen turns blue and from frame 20 the blue goes again. The target is hit on frame
 *      30 with sound 149, and until frame 34 two sparks a frame appear round it. The task ends
 *      after 40 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005347BD ff7 RunHikari2 */
void RunHikari2(void)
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
            child = &effectTasks[StartEffectTask((int)DrawHikari2Flash)];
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
                hikari2ActorFlags[i] = battleActorStates[i].displayFlags;
                battleActorStates[i].displayFlags |= 2;
            }
        }
        if (effect->frame == 4) {
            stageFadeLevel = 0;
            StartHikari2Blue(15);
            for (i = 0; i < 10; i++) {
                battleActorStates[i].displayFlags = hikari2ActorFlags[i];
            }
        }
        if (effect->frame == 20) {
            EndHikari2Blue(15);
        }
        if (effect->frame == 30) {
            ShowTargetHit(effect->stepD);
            PlayBattleSoundAtActor(149, effect->stepD, 64);
        }
        if (effect->frame > 30 && effect->frame < 35) {
            for (i = 0; i < 2; i++) {
                child = &effectTasks[StartEffectTask((int)DrawHikari2Spark)];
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

/* WHAT IT DOES: Starts to turn the screen blue in the Hikari2 attack and darkens the stage.
 * HOW: Works out the step to full blue. The stage always takes 15 frames, whatever the number
 *      given.
 * Entry: the number of frames.
 * Exit: nothing. */
/* @implements 0x00534B51 ff7 StartHikari2Blue */
void StartHikari2Blue(s16 frames)
{
    hikari2Blue = 0;
    hikari2BlueStep = 255 / frames;
    StartEffectTask((int)DrawHikari2Blue);
    stageColourBlue = 0;
    stageColourGreen = stageColourBlue;
    stageColourRed = stageColourGreen;
    FadeStageBrightness(0x1000, 15);
}

/* WHAT IT DOES: Lays the blue of the Hikari2 attack over the screen.
 * HOW: Adds the blue to the picture and then changes it by the step. Ends when it is back at 0.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00534BAA ff7 DrawHikari2Blue */
void DrawHikari2Blue(void)
{
    s16 *task;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    battlePacketPointer = AddScreenColour(0, 0, hikari2Blue);
    if (battlePaused) {
    } else {
        hikari2Blue += hikari2BlueStep;
        if (!hikari2Blue) {
            *task = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets the blue of the Hikari2 attack go and gives the stage its light back.
 * HOW: Sets full blue and a step below 0; the task that draws the blue ends itself later. The
 *      stage always takes 15 frames.
 * Entry: the number of frames.
 * Exit: nothing. */
/* @implements 0x00534C10 ff7 EndHikari2Blue */
void EndHikari2Blue(s16 frames)
{
    hikari2Blue = 255;
    hikari2BlueStep = -(255 / frames);
    FadeStageBrightness(0, 15);
}

/* WHAT IT DOES: Draws the flash of light at the attacker in the Hikari2 attack.
 * HOW: The picture faces the camera at one and a half times its size, shows one frame after the
 *      other and ends after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00534C3E ff7 DrawHikari2Flash */
void DrawHikari2Flash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hikari2FlashSprite = GetSecondOfSet(0, hikari2Set);
    hikari2FlashTexture = GetSpriteOfSet(0, hikari2Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    hikari2FlashFrame = task->frame;
    hikari2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hikari2FlashSprite, battleOrderingTable + 112, 12, hikari2PacketPointer);
    if (battlePaused) {
    } else if (hikari2FlashSprite) {
        task->frame++;
        if (task->frame >= hikari2FlashSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark round the target of the Hikari2 attack.
 * HOW: The picture faces the camera at one and a half times its size, shows one frame after the
 *      other and ends after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00534D11 ff7 DrawHikari2Spark */
void DrawHikari2Spark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hikari2SparkSprite = GetSecondOfSet(1, hikari2Set);
    hikari2SparkTexture = GetSpriteOfSet(1, hikari2Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    hikari2SparkFrame = task->frame;
    hikari2PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hikari2SparkSprite, battleOrderingTable + 112, 12, hikari2PacketPointer);
    if (!battlePaused && hikari2SparkSprite) {
        task->frame++;
        if (task->frame >= hikari2SparkSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
