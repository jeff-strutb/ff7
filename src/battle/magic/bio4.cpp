#include "game.h"

/* WHAT IT DOES: Loads the model and the two sprites of the spell Bio3 on many targets.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for three drawings of the folder MAGIC/BIO4 with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005A24E0 ff7 LoadBio3AllEffect */
void LoadBio3AllEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !bio3AllSet) {
        myDrawingCount = 3;
        drawings = bio3AllFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/BIO4", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&bio3AllSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Moves one vertex of the great poison mass to its place in the present shape.
 * HOW: Called for every vertex of the model. The shape is a list of points of 8 bytes each. The
 *      normal stays as it is.
 * Entry: the number of the vertex, its normal and its place.
 * Exit: the place is set. */
/* @implements 0x005A2570 ff7 SetBio3AllMassVertex */
void SetBio3AllMassVertex(int vertex, int normal, FloatVector *place)
{
    PsxShortVector *point;

    point = (PsxShortVector *)(bio3AllMassShape + vertex * 8);
    place->x = (float)point->x;
    place->y = (float)point->y;
    place->z = (float)point->z;
}

/* WHAT IT DOES: Starts the effect of the spell Bio3 on many targets.
 * HOW: Loads the drawings if needed and gives the poison mass its first shape before the task
 *      starts.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A25C0 ff7 StartBio3AllEffect */
void StartBio3AllEffect(int targets, int caster)
{
    DrawingList *massModel;

    LoadBio3AllEffect();
    massModel = GetDrawingOfSet(0, bio3AllSet);
    bio3AllMassShape = bio3AllMassShapes[0];
    ForEachVertexWithNormal((int)SetBio3AllMassVertex, (DrawnPolygonSet *)massModel->contents);
    StartBio3AllTask(targets, caster);
}

/* WHAT IT DOES: Notes the targets of Bio3 and their middle, and starts the task of the effect.
 * HOW: The caster is not used.
 * Entry: the mask of the targets and the actor that casts.
 * Exit: nothing. */
/* @implements 0x005A2610 ff7 StartBio3AllTask */
void StartBio3AllTask(int targets, int caster)
{
    int unused[2];

    GetTargetsCentre(bio3AllTargets = targets, (PointWork *)&bio3AllCentreX);
    StartEffectTask((int)RunBio3AllEffect);
}

/* WHAT IT DOES: Task that runs Bio3 on many targets: green darkness, one mass of poison in the
 *      middle, fumes and bubbles.
 * HOW: On frame 0 the stage begins to fade half way to green in 5 frames. The other times count
 *      from frame 5. On 0 come the sound, the mass and for each target a task that makes
 *      bubbles. On the even frames 0 to 14 a fume starts on the ground up to 2000 units from
 *      the middle, which rises at 50 to 99 a frame. On 20 all targets are hit. On 30 the stage
 *      begins to come back and the task ends. It stops while the battle is paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A2643 ff7 RunBio3AllEffect */
void RunBio3AllEffect(void)
{
    MovingEffectTask *part;
    int slot;
    int unused;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!taskNow->frame) {
            FadeStageBrightness(0x800, 5);
            stageColourRed = 0;
            stageColourGreen = 80;
            stageColourBlue = 0;
        }
        time = taskNow->frame - 5;
        if (!time) {
            PlayEffectSound(32, GetTargetsSoundPan(bio3AllTargets), 82);
        }
        if (!time) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3AllMass)];
            *(Block8 *)((char *)part + 8) = *(Block8 *)&bio3AllCentreX;
        }
        if (time >= 0 && (time < 15 && !(time % 2))) {
            part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3AllFume)];
            part->z = bio3AllCentreX + rand() % 0xfa0 + (-0x7d0);
            part->valueA = 0;
            part->stepX = bio3AllCentreZ + rand() % 0xfa0 + (-0x7d0);
            part->stepZ = rand() % 0x1b00 + 0x1500;
            part->valueB = rand() % 50 + 50;
        }
        if (!time) {
            for (slot = 0; slot < 10; slot++) {
                if (bio3AllTargets & 1 << slot) {
                    part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3AllBubbleSource)];
                    part->x = slot;
                }
            }
        }
        if (time == 20) {
            for (slot = 0; slot < 10; slot++) {
                if (bio3AllTargets & 1 << slot) {
                    ShowTargetHit(slot);
                }
            }
        }
        if (time == 30) {
            FadeStageBrightness(0, 5);
            taskNow->state = 0xffff;
        }
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Task that draws the great mass of poison, a model that changes its shape each
 *      frame and grows.
 * HOW: It goes round through 15 shapes and grows more along x and z than along y. The
 *      brightness swings with a sine every 5 frames. After 20 frames it gets dark in 10 frames
 *      and ends. It stands on the ground in the middle of the targets.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A2893 ff7 RunBio3AllMass */
void RunBio3AllMass(void)
{
    EffectScratchWork *matrix;
    int curUnused;
    EffectTask *task;
    int phaseFrame;
    int unused[2];

    task = &effectTasks[currentEffectTask];
    matrix = (EffectScratchWork *)GetScratchpad(0);
    bio3AllMassFade = ((PsxSin((task->frame % 5 << 12) / 5) + 0x1000) * 159 >> 13) + 96;
    bio3AllMassMatrix = task->frame * 0x2500 / 30 + 0xb00;
    bio3AllMassScaleY = task->frame * 0x1a00 / 30 + 0xb00;
    bio3AllMassScaleZ = task->frame * 0x2500 / 30 + 0xb00;
    phaseFrame = task->frame;
    if (phaseFrame < 20) {
    } else {
        phaseFrame -= 20;
        if (phaseFrame < 10) {
            bio3AllMassFade = bio3AllMassFade * (10 - phaseFrame) / 10;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    bio3AllMassRequest = GetDrawingOfSet(0, bio3AllSet);
    bio3AllMassShape = bio3AllMassShapes[task->frame % 15];
    ForEachVertexWithNormal((int)SetBio3AllMassVertex, (DrawnPolygonSet *)bio3AllMassRequest->contents);
    bio3AllMassX = task->z;
    bio3AllMassZ = task->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&bio3AllMassMatrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    bio3AllPacketPointer = DrawEffectModel((ModelDrawRequest *)&bio3AllMassRequest, battleOrderingTable + 112, 12, bio3AllPacketPointer);
    if (!battlePaused) {
        task->frame++;
    }
}

/* WHAT IT DOES: Task of one fume of Bio3 on many targets that rises.
 * HOW: A sprite that faces the camera goes round through seven pictures. It has full brightness
 *      for 10 frames, then gets dark in 15 frames and ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A2A78 ff7 RunBio3AllFume */
void RunBio3AllFume(void)
{
    ShownEffectTask *task;
    int phaseFrame;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bio3AllFumeAnimation = GetSecondOfSet(1, bio3AllSet);
    bio3AllFumeTexture = GetSpriteOfSet(1, bio3AllSet);
    phaseFrame = task->frame;
    if (phaseFrame < 10) {
        bio3AllFumeColour = 0x2c808080;
    } else {
        phaseFrame -= 10;
        if (phaseFrame < 15) {
            bio3AllFumeCode = 46;
            bio3AllFumeBlue = phaseFrame * -128 / 15 + 128;
            bio3AllFumeGreen = bio3AllFumeBlue;
            *(u8 *)&bio3AllFumeColour = bio3AllFumeGreen;
        } else {
            task->state = 0xffff;
            return;
        }
    }
    bio3AllFumeFrame = task->frame % 7;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepZ, 0);
    bio3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bio3AllFumeAnimation, battleOrderingTable + 112, 12, bio3AllPacketPointer);
    if (!battlePaused) {
        task->frame++;
        task->valueA -= task->valueB;
    }
}

/* WHAT IT DOES: Task that lets bubbles burst around one target of Bio3.
 * HOW: On every second frame it starts a bubble up to 500 units from the middle of the body,
 *      with a size chosen by chance. It ends after 25 frames and stops while the battle is
 *      paused.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A2BB5 ff7 RunBio3AllBubbleSource */
void RunBio3AllBubbleSource(void)
{
    MovingEffectTask *bubble;
    EffectTask *task;
    int phaseFrame;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        phaseFrame = task->frame;
        if (phaseFrame < 25) {
            if (!(phaseFrame % 2)) {
                bubble = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunBio3AllBubble)];
                GetActorBonePosition(task->x, battleActorStates[task->x].centerPart, (PointWork *)((int)bubble + 8));
                bubble->z += rand() % 1000 - 500;
                bubble->valueA += rand() % 1000 - 500;
                bubble->stepX += rand() % 1000 - 500;
                bubble->stepZ = rand() % 0x1000 + 0x1000;
            }
        } else {
            task->state = 0xffff;
            return;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Task of one bubble of Bio3 on many targets.
 * HOW: A sprite that faces the camera shows its six pictures once and ends.
 * Entry: the task slot that is running.
 * Exit: nothing. */
/* @implements 0x005A2CFE ff7 RunBio3AllBubble */
void RunBio3AllBubble(void)
{
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    bio3AllBubbleAnimation = GetSecondOfSet(2, bio3AllSet);
    bio3AllBubbleTexture = GetSpriteOfSet(2, bio3AllSet);
    bio3AllBubbleFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 8), task->stepZ, 0);
    bio3AllPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bio3AllBubbleAnimation, battleOrderingTable + 112, 12, bio3AllPacketPointer);
    if (!battlePaused) {
        task->frame++;
        if (task->frame >= 6) {
            task->state = 0xffff;
        }
    }
}
