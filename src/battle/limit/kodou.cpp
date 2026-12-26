#include "game.h"

/* WHAT IT DOES: Loads the drawings of this limit break: 5 models and sprites from the folder
 *      LIMIT/KODOU.
 * HOW: Does nothing before the battle resources are there or when the set is loaded already.
 *      The set is asked for with keep kind 0.
 * Entry: none; reads battleResources.
 * Exit: nothing; the set is remembered for the other routines. */
/* @implements 0x004AB880 ff7 LoadPulseOfLifeDrawings */
void LoadPulseOfLifeDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int drawResources;
    int requestWords[3];
    TextureSetOptions *loadOptions;
    void *files;

    if (battleResources && !pulseOfLifeDrawings) {
        fileCount = 5;
        files = pulseOfLifeFiles;
        drawResources = battleResources->drawingPool;
        loadOptions = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(loadOptions);
        loadOptions->keepKind = 0;
        loadOptions->folder = MakeBattleDataPath("LIMIT/KODOU", folderPath);
        LoadDrawingSet((void *)fileCount, files, loadOptions, (int *)&pulseOfLifeDrawings, (void *)drawResources);
    }
}

/* WHAT IT DOES: Starts the pictures and sounds of Aerith's limit break Pulse of Life.
 * HOW: Loads the drawings when needed and starts the effect.
 * Entry: the mask of the targets and the acting actor.
 * Exit: 0. */
/* @implements 0x004AB910 ff7 PlayPulseOfLife */
int PlayPulseOfLife(int targetMask, int actor)
{
    LoadPulseOfLifeDrawings();
    StartPulseOfLife(targetMask, actor);
    return 0;
}

/* WHAT IT DOES: Starts Pulse of Life for every target and the task of its sounds.
 * HOW: The sounds come from the middle of the acting actor's body.
 * Entry: the mask of the targets and the acting actor.
 * Exit: nothing. */
/* @implements 0x004AB92C ff7 StartPulseOfLife */
void StartPulseOfLife(int targetMask, int actor)
{
    int soundTask;

    ForEachTarget(targetMask, actor, 0, (int)StartPulseOfLifeOnTarget);
    soundTask = StartEffectTask((int)PlayPulseOfLifeSounds) * 32 + (int)&effectTasks[0].state;
    GetActorBonePosition(actor, battleActorStates[actor].centerPart, (PointWork *)(soundTask + 4));
}

/* WHAT IT DOES: Starts the task that runs Pulse of Life on one target.
 * HOW: The task keeps the target as its state, the middle of its body as its place, and its
 *      radius as the way towards the camera.
 * Entry: the target.
 * Exit: nothing. */
/* @implements 0x004AB98B ff7 StartPulseOfLifeOnTarget */
void StartPulseOfLifeOnTarget(int target)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunPulseOfLifeOnTarget)];
    task->state = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)task + 4));
    task->stepC = -battleActorStates[target].bodyRadius;
}

/* WHAT IT DOES: Runs Pulse of Life on one target: a glow, flakes that sink onto the target, and
 *      sparks at the end.
 * HOW: Frame 56 starts the glow on the ground and the flakes. Frame 97 starts 20 sparks with
 *      random speeds upwards, tells the battle of the effect and ends the task.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the target.
 * Exit: nothing. */
/* @implements 0x004AB9F5 ff7 RunPulseOfLifeOnTarget */
void RunPulseOfLifeOnTarget(void)
{
    ShownEffectTask *newTask;
    int index;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(pulseOfLifeSparkWorkReady & 1)) {
        pulseOfLifeSparkWorkReady |= 1;
        pulseOfLifeSparkWork = (EffectScratchVector *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (task->frame == 56) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPulseOfLifeGlow)];
            newTask->x = task->x;
            newTask->y = 0;
            newTask->z = task->z;
            newTask->stepC = task->stepC;
        }
        if (task->frame == 56) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)StartPulseOfLifeFlakes)];
            newTask->state = task->state;
            newTask->stepC = task->stepC;
        }
        if (task->frame == 97) {
            for (index = 0; index < 20; index++) {
                newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPulseOfLifeSpark)];
                *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)task + 4);
                pulseOfLifeSparkWork->x = 0;
                pulseOfLifeSparkWork->y = rand() & 0xfff;
                pulseOfLifeSparkWork->z = -(rand() % 256 + 512);
                PsxRotMatrixYXZ(pulseOfLifeSparkWork, (PsxMatrix *)((int)pulseOfLifeSparkWork + 8));
                pulseOfLifeSparkWork->x = rand() % 200 + 300;
                pulseOfLifeSparkWork->y = 0;
                pulseOfLifeSparkWork->z = 0;
                PsxApplyMatrixSV((PsxMatrix *)((int)pulseOfLifeSparkWork + 8), pulseOfLifeSparkWork, (PointWork *)((int)newTask + 12));
            }
            ShowTargetHit(task->state);
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the glow at the feet of a target and dims the battle ground while it
 *      lasts.
 * HOW: The model faces the camera at half its size. It comes up to half its light in 15 frames,
 *      stays for 25 and goes away in 15; the ground gets dark and light again in the same
 *      frames.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004ABC20 ff7 DrawPulseOfLifeGlow */
void DrawPulseOfLifeGlow(void)
{
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    pulseOfLifeGlowModel = GetDrawingOfSet(0, pulseOfLifeDrawings);
    frames = task->frame;
    if (frames < 15) {
        if (!frames) {
            FadeStageBrightness(0x800, 15);
        }
        pulseOfLifeGlowFade = frames * -0x800 / 15 + 0x1000;
    } else {
        frames -= 15;
        if (frames < 25) {
            pulseOfLifeGlowFade = 0x800;
        } else {
            frames -= 25;
            if (frames < 15) {
                if (!frames) {
                    FadeStageBrightness(0, 15);
                }
                pulseOfLifeGlowFade = frames * 0x800 / 15 + 0x800;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x800, task->stepC);
    PsxSetFarColour(0, 0, 0);
    pulseOfLifePacketPointer = DrawEffectModel((ModelDrawRequest *)&pulseOfLifeGlowModel, battleOrderingTable + 112, 12, pulseOfLifePacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Starts one flake per frame for 10 frames above a target.
 * HOW: Each one starts about 1900 units above a random body part, with a random turn and size.
 * Entry: the task slot of the running effect (currentEffectTask); its state is the target.
 * Exit: nothing. */
/* @implements 0x004ABD61 ff7 StartPulseOfLifeFlakes */
void StartPulseOfLifeFlakes(void)
{
    ShownEffectTask *newTask;
    int index;
    ShownEffectTask *task;
    int unused;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        for (index = 0; index < 1; index++) {
            newTask = (ShownEffectTask *)&effectTasks[StartEffectTask((int)DrawPulseOfLifeFlake)];
            newTask->state = 10 - task->frame;
            GetActorBonePosition(task->state, rand() % battleActorStates[task->state].partCount, (PointWork *)((int)newTask + 4));
            newTask->x += rand() % 200 - 100;
            newTask->y += rand() % 200 - 0x7b7;
            newTask->z += rand() % 200 - 100;
            newTask->stepZ = rand() & 0xfff;
            newTask->valueC = rand() % 0x400 + 0x400;
            newTask->stepC = task->stepC;
        }
        task->frame++;
        if (task->frame >= 10) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one flake and lets it sink.
 * HOW: It faces the camera, sinks by 75 units and turns by 128 per frame for 25 frames. It gets
 *      brighter for 5 frames, stays for 20, and gets darker and smaller for 5.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004ABEDA ff7 DrawPulseOfLifeFlake */
void DrawPulseOfLifeFlake(void)
{
    int theSize;
    ShownEffectTask *task;
    int frames;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(pulseOfLifeFlakeWorkReady & 1)) {
        pulseOfLifeFlakeWorkReady |= 1;
        pulseOfLifeFlakeWork = (PsxMatrix *)GetScratchpad(0);
    }
    pulseOfLifeFlakeAnimation = GetSecondOfSet(2, pulseOfLifeDrawings);
    pulseOfLifeFlakeTexture = GetSpriteOfSet(2, pulseOfLifeDrawings);
    frames = task->frame;
    if (frames < 5) {
        pulseOfLifeFlakeBlue = frames * 128 / 5;
        pulseOfLifeFlakeGreen = pulseOfLifeFlakeBlue;
        pulseOfLifeFlakeRed = pulseOfLifeFlakeGreen;
        theSize = task->valueC;
    } else {
        frames -= 5;
        if (frames < 20) {
            *(int *)&pulseOfLifeFlakeRed = 0x2e808080;
            theSize = task->valueC;
        } else {
            frames -= 20;
            if (frames < 5) {
                pulseOfLifeFlakeBlue = frames * -128 / 5 + 128;
                pulseOfLifeFlakeGreen = pulseOfLifeFlakeBlue;
                pulseOfLifeFlakeRed = pulseOfLifeFlakeGreen;
                theSize = task->valueC + (0 - task->valueC) * frames / 5;
            } else {
                task->state = 0xffff;
                return;
            }
        }
    }
    pulseOfLifeFlakeWork->behindTurnX = 0;
    pulseOfLifeFlakeWork->behindTurnY = 0;
    pulseOfLifeFlakeWork->behindTurnZ = task->stepZ;
    PsxRotMatrixYXZ((EffectScratchVector *)((int)pulseOfLifeFlakeWork + 30), pulseOfLifeFlakeWork);
    pulseOfLifeFlakeWork->secondTransY = theSize;
    pulseOfLifeFlakeWork->secondTransX = theSize;
    pulseOfLifeFlakeWork->behindScaleX = theSize;
    PsxScaleMatrix(pulseOfLifeFlakeWork, (ScaleWork *)((int)pulseOfLifeFlakeWork + 38));
    PlaceBillboard((EffectScratchVector *)((int)task + 4), task->stepC, pulseOfLifeFlakeWork);
    PsxSetRotMatrix((PsxTurnMatrix *)pulseOfLifeFlakeWork);
    PsxSetTransMatrix((PsxMatrixNode *)pulseOfLifeFlakeWork);
    pulseOfLifePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pulseOfLifeFlakeAnimation, battleOrderingTable + 112, 12, pulseOfLifePacketPointer);
    if (!battlePaused) {
        if (task->frame < 25) {
            task->y += 75;
            task->stepZ += 128;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the sparks at the end of Pulse of Life.
 * HOW: Plays the sprite at half speed, facing the camera, and ends the task after its last
 *      frame. The spark is only moved when the sprite is not loaded, so it stays where it
 *      starts.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x004AC157 ff7 DrawPulseOfLifeSpark */
void DrawPulseOfLifeSpark(void)
{
    MovingEffectTask *task;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    pulseOfLifeSparkAnimation = GetSecondOfSet(1, pulseOfLifeDrawings);
    pulseOfLifeSparkTexture = GetSpriteOfSet(1, pulseOfLifeDrawings);
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x1000, -256);
    pulseOfLifeSparkFrame = task->frame / 2;
    pulseOfLifePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&pulseOfLifeSparkAnimation, battleOrderingTable + 112, 12, pulseOfLifePacketPointer);
    if (!battlePaused) {
        if (pulseOfLifeSparkAnimation) {
            task->frame++;
            if (task->frame / 2 >= pulseOfLifeSparkAnimation->kind->frameCount) {
                task->state = 0xffff;
            }
        } else {
            task->x += task->stepX;
            task->y += task->stepY;
            task->z += task->stepZ;
            task->stepX = task->stepX * 0xc00 >> 12;
            task->stepY = (task->stepY * 0xe00 >> 12) + 30;
            task->stepZ = task->stepZ * 0xc00 >> 12;
        }
    }
}

/* WHAT IT DOES: Plays the two sounds of Pulse of Life.
 * HOW: One in frame 5 and one in frame 56, where the task ends.
 * Entry: the task slot of the running effect (currentEffectTask); its place is where the sounds
 *        come from.
 * Exit: nothing. */
/* @implements 0x004AC2C4 ff7 PlayPulseOfLifeSounds */
void PlayPulseOfLifeSounds(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (task->frame == 5) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 21);
        } else if (task->frame == 56) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)task + 4)), 286);
            task->state = 0xffff;
        }
        task->frame++;
    }
}
