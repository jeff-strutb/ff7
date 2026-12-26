#include "game.h"

/* WHAT IT DOES: Loads the pictures and models of the enemy attack whose files are named
 *      HIKARI3, light, unless they are there already.
 * HOW: Asks for the 2 files of the folder SPECIAL/HIKARI3 with keep kind 0. Does nothing while
 *      the battle has no resources.
 * Entry: nothing.
 * Exit: nothing; the drawing set of the attack is filled. */
/* @implements 0x00533F50 ff7 LoadHikari3Drawings */
void LoadHikari3Drawings(void)
{
    int fileCount;
    int folderPath[50];
    int resourcePart;
    int requestSpace[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !hikari3Set) {
        fileCount = 2;
        drawings = hikari3Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)requestSpace;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/HIKARI3", folderPath);
        LoadDrawingSet((void *)fileCount, drawings, setOptions, (int *)&hikari3Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of an enemy's attack with a flash of light that turns the
 *      screen red. The game's name for its files is HIKARI3.
 * HOW: Sets the red and its step to 0 and starts the targets.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00533FE0 ff7 StartHikari3Effect */
void StartHikari3Effect(int targets, int attacker)
{
    hikari3Red = 0;
    hikari3RedStep = 0;
    StartHikari3Targets(targets, attacker);
}

/* WHAT IT DOES: Starts the Hikari3 attack on all its targets.
 * HOW: Loads the drawings, starts the effect on each target with 4 frames between them and
 *      plays sound 107 where the attacker stands.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00534007 ff7 StartHikari3Targets */
void StartHikari3Targets(int targets, int attacker)
{
    LoadHikari3Drawings();
    ForEachTarget(targets, attacker, 4, (int)StartHikari3OnTarget);
    PlayBattleSoundAtActor(107, attacker, 64);
}

/* WHAT IT DOES: Starts the flash of light of the Hikari3 attack for one target.
 * HOW: The task gets the place of the attacker's tenth attach part and the number of the
 *      target.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00534039 ff7 StartHikari3OnTarget */
void StartHikari3OnTarget(s16 target, int attacker)
{
    EffectTask *started;
    int unused;

    started = &effectTasks[StartEffectTask((int)RunHikari3)];
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)started + 4));
    started->pictureIndex = target;
}

/* WHAT IT DOES: Runs the Hikari3 attack on one target frame by frame.
 * HOW: Frame 0 starts the flash 100 in front of the attacker's attach part. The direction is
 *      worked out from a second point that nothing fills in. Frames 2 and 3 show a black stage
 *      with all ten actors hidden, whose flags are kept and put back on frame 4. From frame 4
 *      the screen turns red and from frame 20 the red goes again. The target is hit on frame 30
 *      with sound 149, and until frame 34 two sparks a frame appear round it. The task ends
 *      after 40 frames. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053408D ff7 RunHikari3 */
void RunHikari3(void)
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
            child = &effectTasks[StartEffectTask((int)DrawHikari3Flash)];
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
                hikari3ActorFlags[i] = battleActorStates[i].displayFlags;
                battleActorStates[i].displayFlags |= 2;
            }
        }
        if (effect->frame == 4) {
            stageFadeLevel = 0;
            StartHikari3Red(15);
            for (i = 0; i < 10; i++) {
                battleActorStates[i].displayFlags = hikari3ActorFlags[i];
            }
        }
        if (effect->frame == 20) {
            EndHikari3Red(15);
        }
        if (effect->frame == 30) {
            ShowTargetHit(effect->stepD);
            PlayBattleSoundAtActor(149, effect->stepD, 64);
        }
        if (effect->frame > 30 && effect->frame < 35) {
            for (i = 0; i < 2; i++) {
                child = &effectTasks[StartEffectTask((int)DrawHikari3Spark)];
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

/* WHAT IT DOES: Starts to turn the screen red in the Hikari3 attack.
 * HOW: Works out the step to full red. The stage keeps its light.
 * Entry: the number of frames.
 * Exit: nothing. */
/* @implements 0x00534421 ff7 StartHikari3Red */
void StartHikari3Red(s16 frames)
{
    hikari3Red = 0;
    hikari3RedStep = 255 / frames;
    StartEffectTask((int)DrawHikari3Red);
}

/* WHAT IT DOES: Lays the red of the Hikari3 attack over the screen.
 * HOW: Adds the red to the picture and then changes it by the step. Ends when it is back at 0.
 *      Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0053444E ff7 DrawHikari3Red */
void DrawHikari3Red(void)
{
    s16 *task;

    task = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    battlePacketPointer = AddScreenColour(hikari3Red, 0, 0);
    if (battlePaused) {
    } else {
        hikari3Red += hikari3RedStep;
        if (!hikari3Red) {
            *task = 0xffff;
        }
    }
}

/* WHAT IT DOES: Lets the red of the Hikari3 attack go.
 * HOW: Sets full red and a step below 0; the task that draws the red ends itself later.
 * Entry: the number of frames.
 * Exit: nothing. */
/* @implements 0x005344B4 ff7 EndHikari3Red */
void EndHikari3Red(s16 frames)
{
    hikari3Red = 255;
    hikari3RedStep = -(255 / frames);
}

/* WHAT IT DOES: Draws the flash of light at the attacker in the Hikari3 attack.
 * HOW: The picture faces the camera at one and a half times its size, shows one frame after the
 *      other and ends after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005344D6 ff7 DrawHikari3Flash */
void DrawHikari3Flash(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hikari3FlashSprite = GetSecondOfSet(0, hikari3Set);
    hikari3FlashTexture = GetSpriteOfSet(0, hikari3Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    hikari3FlashFrame = task->frame;
    hikari3PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hikari3FlashSprite, battleOrderingTable + 112, 12, hikari3PacketPointer);
    if (battlePaused) {
    } else if (hikari3FlashSprite) {
        task->frame++;
        if (task->frame >= hikari3FlashSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one spark round the target of the Hikari3 attack.
 * HOW: The picture faces the camera at one and a half times its size, shows one frame after the
 *      other and ends after the last. Stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005345A9 ff7 DrawHikari3Spark */
void DrawHikari3Spark(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    hikari3SparkSprite = GetSecondOfSet(1, hikari3Set);
    hikari3SparkTexture = GetSpriteOfSet(1, hikari3Set);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1800, 0);
    hikari3SparkFrame = task->frame;
    hikari3PacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hikari3SparkSprite, battleOrderingTable + 112, 12, hikari3PacketPointer);
    if (!battlePaused && hikari3SparkSprite) {
        task->frame++;
        if (task->frame >= hikari3SparkSprite->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}
