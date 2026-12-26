#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Goblin Punch, unless they are loaded
 *      already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      blue/goblinp and asks for 2 drawings; goblinPunchDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; goblinPunchDrawings holds the set. */
/* @implements 0x00572B00 ff7 LoadGoblinPunchDrawings */
void LoadGoblinPunchDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !goblinPunchDrawings) {
        fileCount = 2;
        theFileList = goblinPunchFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("blue/goblinp", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&goblinPunchDrawings, (void *)pool);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Goblin Punch.
 * HOW: Loads the drawings first, then starts the tasks.
 * Entry: the mask of the targets and the actor that uses the skill.
 * Exit: nothing. */
/* @implements 0x00572B90 ff7 StartGoblinPunchEffect */
void StartGoblinPunchEffect(int targets, int attacker)
{
    LoadGoblinPunchDrawings();
    BeginGoblinPunch(targets, attacker);
}

/* WHAT IT DOES: Starts the tasks of Goblin Punch, takes its target and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the
 *      target. The ring of shards begins again at its first place.
 * Entry: the mask of the targets and the actor that uses the skill, which is not used.
 * Exit: nothing; goblinPunchTarget is set. */
/* @implements 0x00572BAA ff7 BeginGoblinPunch */
void BeginGoblinPunch(int targets, int attacker)
{
    int count;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    slot = 0;
    for (count = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            count++;
            if (count == 1) {
                goblinPunchTarget = slot;
            }
        }
    }
    StartEffectTask((int)SetUpGoblinPunch);
    goblinPunchNextShard = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 158);
}

/* WHAT IT DOES: Sets up the task that runs Goblin Punch at the target.
 * HOW: Ends itself at once. Works out from the radius of the target, at most 1266, how far the
 *      sparks spread and how long and how fast the shards are.
 * Entry: goblinPunchTarget.
 * Exit: nothing; the running task is started. */
/* @implements 0x00572C50 ff7 SetUpGoblinPunch */
void SetUpGoblinPunch(void)
{
    MovingEffectTask *task;
    int size;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunGoblinPunch)];
    GetActorBonePosition(goblinPunchTarget, battleActorStates[goblinPunchTarget].centerPart, (PointWork *)((int)task + 4));
    size = battleActorStates[goblinPunchTarget].bodyRadius + 224;
    if (size > 0x4f2) {
        size = 0x4f2;
    }
    task->stepX = size;
    task->stepY = task->stepX * 2;
    task->stepZ = -(task->y >> 1);
    task->valueB = task->stepZ * 2 + task->stepZ;
    task->valueC = size / 10 + 140;
    task->stepC = size / 8 + 55;
}

/* WHAT IT DOES: Runs one frame of the goblin punch effect: it starts the sparks, the shards and
 *      the flash.
 * HOW: Frames 1 to 7 start one spark task each. Frames 8 to 10 write 18 shards each into the
 *      ring of 222 (goblinPunchShards), with a random direction and a speed that follows from
 *      it, and start their drawing task. The first move of a shard takes parts of its length
 *      and its speed along the wrong axes. Frame 9 also starts the flash and shows the hit. The
 *      slot is freed at frame 24.
 * Entry: the task slot of the running effect (currentEffectTask).
 * Exit: nothing. */
/* @implements 0x00572D57 ff7 RunGoblinPunch */
void RunGoblinPunch(void)
{
    MovingEffectTask *thisTask;
    MovingEffectTask *newTask;
    int ownWordSum;
    int theLength;
    int sizeFactor;
    int ownOffsetX;
    int offsetY;
    int offsetZ;
    int notUsed;
    int i;
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused[2];

    if (battlePaused) {
        return;
    }
    thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (thisTask->frame >= 1 && thisTask->frame <= 7) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGoblinPunchSpark)];
        newTask->x = thisTask->x + rand() % thisTask->stepY - thisTask->stepX;
        newTask->y = thisTask->y - rand() % thisTask->valueB + thisTask->stepZ;
        newTask->z = thisTask->z + rand() % thisTask->stepY - thisTask->stepX;
        i = (thisTask->stepX << 12) / 400;
        sizeFactor = rand() % 0x1000 + 0x800;
        newTask->stepX = i * sizeFactor >> 12;
        newTask->valueD = thisTask->frame;
    }
    if (thisTask->frame >= 8 && thisTask->frame <= 10) {
        if (thisTask->frame == 9) {
            FadeScreenToWhite(1);
        }
        if (thisTask->frame == 10) {
            FadeScreenFromWhite(4);
        }
        sizeFactor = goblinPunchNextShard;
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGoblinPunchShards)];
        newTask->valueD = sizeFactor;
        ownOffsetX = rand() % thisTask->stepY - thisTask->stepX;
        offsetY = rand() % thisTask->stepY - thisTask->stepX;
        offsetZ = rand() % thisTask->stepY - thisTask->stepX;
        for (i = 0; i < 18; i++) {
            *(Block8 *)((char *)goblinPunchShards + sizeFactor * 24) = *(Block8 *)((char *)thisTask + 4);
            directionX = rand() % thisTask->stepY - thisTask->stepX + ownOffsetX;
            directionY = rand() % thisTask->stepY - thisTask->stepX + offsetY;
            myDirectionZ = rand() % thisTask->stepY - thisTask->stepX + offsetZ;
            PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
            ownWordSum = directionX + directionY + myDirectionZ;
            theLength = thisTask->valueC + (ownWordSum & 0x1f);
            goblinPunchShards[sizeFactor].lengthX = directionX * theLength >> 12;
            goblinPunchShards[sizeFactor].lengthY = directionY * theLength >> 12;
            goblinPunchShards[sizeFactor].lengthZ = myDirectionZ * theLength >> 12;
            if (ownWordSum < 0) {
                theLength = thisTask->stepC >> 1;
            } else {
                theLength = 0;
            }
            theLength += thisTask->stepC + (ownWordSum & 0xf) + (directionX & 0xf);
            goblinPunchShards[sizeFactor].speedX = directionX * theLength >> 12;
            goblinPunchShards[sizeFactor].speedY = directionY * theLength >> 12;
            goblinPunchShards[sizeFactor].speedZ = myDirectionZ * theLength >> 12;
            goblinPunchShards[sizeFactor].x += goblinPunchShards[sizeFactor].lengthY;
            goblinPunchShards[sizeFactor].y += goblinPunchShards[sizeFactor].speedZ;
            goblinPunchShards[sizeFactor].z += goblinPunchShards[sizeFactor].lengthX;
            sizeFactor++;
            if (sizeFactor >= 222) {
                sizeFactor = 0;
            }
        }
        goblinPunchNextShard = sizeFactor;
    }
    if (thisTask->frame == 9) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawGoblinPunchFlash)];
        *(Block8 *)((char *)newTask + 4) = *(Block8 *)((char *)thisTask + 4);
        newTask->stepX = (thisTask->stepX << 12) / 350;
    }
    if (thisTask->frame == 9) {
        ShowTargetHit(goblinPunchTarget);
    }
    if (thisTask->frame >= 24) {
        thisTask->state = 0xffff;
    }
    thisTask->frame++;
}

/* WHAT IT DOES: Draws one spark of Goblin Punch and lets the screen flicker with some of them.
 * HOW: The spark lasts two frames, the second time at half the size. The second and the fifth
 *      spark turn the screen white in their first frame and let the white go in the next.
 * Entry: the running task, with the size and the number of the spark.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x00573201 ff7 DrawGoblinPunchSpark */
void DrawGoblinPunchSpark(void)
{
    MovingEffectTask *task;
    s16 size;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (task->frame) {
        size = task->stepX >> 1;
    } else {
        size = task->stepX;
    }
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), size, 0);
    goblinPunchSparkAnimation = GetSecondOfSet(1, goblinPunchDrawings);
    goblinPunchSparkTexture = GetSpriteOfSet(1, goblinPunchDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&goblinPunchSparkAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 1) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (task->valueD == 2 || task->valueD == 5) {
            if (task->frame) {
                FadeScreenFromWhite(1);
            } else {
                FadeScreenToWhite(1);
            }
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the 18 shards of one frame of Goblin Punch as lines and moves them.
 * HOW: Each shard is a line from its place to its tip, with one colour at each end. Both
 *      colours fade to black over 8 frames and the task ends there. The packets are built on
 *      the stack.
 * Entry: the running task, which holds the first of its shards.
 * Exit: nothing; the lines are drawn. */
/* @implements 0x00573314 ff7 DrawGoblinPunchShards */
void DrawGoblinPunchShards(void)
{
    ShownEffectTask *task;
    int notUsed;
    int place;
    int lineWordsHeld[5];
    ScreenSpriteRequest *area;
    int number;
    PsxTexturedPacket *linePointer;
    int spare[4];
    int fadeAmount;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    linePointer = (PsxTexturedPacket *)lineWordsHeld;
    area = (ScreenSpriteRequest *)GetScratchpad(0);
    fadeAmount = task->frame * 512;
    PsxSetFarColour(0, 0, 0);
    area->texture = 0x1c1450;
    area->tipColour = 0x6050f0;
    PsxDpqColour((ColourBytes *)((int)area + 16), fadeAmount, (ColourBytes *)((int)area + 24));
    PsxDpqColour((ColourBytes *)((int)area + 20), fadeAmount, (ColourBytes *)((int)area + 28));
    *(u8 *)((char *)area + 27) = 82;
    place = task->valueD;
    for (number = 0; number < 18; number++) {
        area->tipX = goblinPunchShards[place].x + goblinPunchShards[place].lengthX;
        area->tipY = goblinPunchShards[place].y + goblinPunchShards[place].lengthY;
        area->tipZ = goblinPunchShards[place].z + goblinPunchShards[place].lengthZ;
        area->colour = PsxTransformCorner0((ScratchCorners *)(place * 24 + (int)&goblinPunchShards[0].x), (int)area + 4, (int *)((int)area + 12));
        PsxTransformCorner1((EffectScratchVector *)((int)area + 32), (int)area + 4, (int *)((int)area + 12));
        linePointer->tag = linePointer->tag & 0xffffff | 0x4000000;
        linePointer->colour = area->fadedColour;
        linePointer->uv0 = area->fadedTipColour;
        DrawPsxPrimitive((PsxPacket *)linePointer);
        if (!battlePaused) {
            goblinPunchShards[place].x += goblinPunchShards[place].speedX;
            goblinPunchShards[place].y += goblinPunchShards[place].speedY;
            goblinPunchShards[place].z += goblinPunchShards[place].speedZ;
        }
        place++;
        if (place >= 222) {
            place = 0;
        }
    }
    effectPacketPointer = linePointer;
    if (task->frame >= 8) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}

/* WHAT IT DOES: Draws the flash where Goblin Punch hits.
 * HOW: Plays one frame of the animation each frame and ends at frame 11.
 * Entry: the running task, with the size.
 * Exit: nothing; the packets are added to the effects' packets. */
/* @implements 0x005735B2 ff7 DrawGoblinPunchFlash */
void DrawGoblinPunchFlash(void)
{
    EffectTask *task;
    int unused;

    task = &effectTasks[currentEffectTask];
    goblinPunchFlashFrame = task->frame;
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), task->stepX, -(task->stepX >> 2));
    goblinPunchFlashAnimation = GetSecondOfSet(0, goblinPunchDrawings);
    goblinPunchFlashTexture = GetSpriteOfSet(0, goblinPunchDrawings);
    effectPacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&goblinPunchFlashAnimation, battleOrderingTable + 112, 12, effectPacketPointer);
    if (task->frame >= 11) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
