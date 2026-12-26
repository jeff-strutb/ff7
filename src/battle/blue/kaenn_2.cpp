#include "game.h"

/* WHAT IT DOES: Loads the drawings of the enemy skill Flame Thrower and other flame attacks,
 *      unless they are loaded already.
 * HOW: Does nothing while the battle has no resources. Fills in a request with the folder
 *      BLUE/KAENN and asks for 2 drawings; flameThrowerDrawings remembers the set.
 * Entry: nothing.
 * Exit: nothing; flameThrowerDrawings holds the set. */
/* @implements 0x0058BC80 ff7 LoadFlameThrowerDrawings */
void LoadFlameThrowerDrawings(void)
{
    int fileCount;
    int folderPath[50];
    int pool;
    int requestWords[3];
    TextureSetOptions *options;
    void *theFileList;

    if (battleResources && !flameThrowerDrawings) {
        fileCount = 2;
        theFileList = flameThrowerFiles;
        pool = battleResources->drawingPool;
        options = (TextureSetOptions *)requestWords;
        InitDrawingSetRequest(options);
        options->keepKind = 0;
        options->folder = MakeBattleDataPath("BLUE/KAENN", folderPath);
        LoadDrawingSet((void *)fileCount, theFileList, options, (int *)&flameThrowerDrawings, (void *)pool);
        LoadSoundSets(flameThrowerSounds);
    }
}

/* WHAT IT DOES: Starts the effect of the enemy skill Flame Thrower.
 * HOW: Flames in the first palette fly from body part 8 of the attacker to each target.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BD21 ff7 StartFlameThrowerEffect */
void StartFlameThrowerEffect(int targets, int attacker)
{
    LoadFlameThrowerDrawings();
    flameThrowerPaletteMode = 0;
    BeginFlameThrower(targets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 478);
}

/* WHAT IT DOES: Starts the flame effect in the second palette for an enemy's attack.
 * HOW: Flames fly from body part 8 of the attacker to each target of the running action; the
 *      mask that is given is not used. It has another sound. Which attack uses it is not known.
 * Entry: a mask of targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BD61 ff7 StartOtherFlameThrowerEffect */
void StartOtherFlameThrowerEffect(int targets, int attacker)
{
    LoadFlameThrowerDrawings();
    flameThrowerPaletteMode = 1;
    BeginFlameThrower(actionTargets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 506);
}

/* WHAT IT DOES: Starts the flame effect in the second palette from another part of the
 *      attacker's body.
 * HOW: The same as StartOtherFlameThrowerEffect, but the flames come from body part 9.
 * Entry: a mask of targets, which is not used, and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BDA9 ff7 StartOtherFlameThrowerFromPart9 */
void StartOtherFlameThrowerFromPart9(int targets, int attacker)
{
    LoadFlameThrowerDrawings();
    flameThrowerPaletteMode = 1;
    BeginFlameThrowerFromPart9(actionTargets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 506);
}

/* WHAT IT DOES: Starts an effect of two flames in the first palette that sweep across all
 *      targets.
 * HOW: The flames come from body parts 8 and 9 of the attacker.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BDF1 ff7 StartTwinFlamesEffect */
void StartTwinFlamesEffect(int targets, int attacker)
{
    LoadFlameThrowerDrawings();
    flameThrowerPaletteMode = 0;
    BeginTwinFlames(targets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 478);
}

/* WHAT IT DOES: Starts the two sweeping flames in the second palette, without a sound.
 * HOW: The flames come from body parts 8 and 9 of the attacker.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BE31 ff7 StartOtherTwinFlamesEffect */
void StartOtherTwinFlamesEffect(int targets, int attacker)
{
    LoadFlameThrowerDrawings();
    flameThrowerPaletteMode = 1;
    BeginTwinFlames(targets, attacker);
}

/* WHAT IT DOES: Starts the two sweeping flames, one in each palette.
 * HOW: Bits of flame take the two palettes in turn, group by group. It plays the set of sounds
 *      that was loaded with the drawings.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BE55 ff7 StartMixedTwinFlamesEffect */
void StartMixedTwinFlamesEffect(int targets, int attacker)
{
    LoadFlameThrowerDrawings();
    flameThrowerPaletteMode = 2;
    BeginTwinFlames(targets, attacker);
    PlayEffectSound(33, GetTargetsSoundPan(targets), 0);
}

/* WHAT IT DOES: Starts two sweeping flames in the first palette from two places on a bone of
 *      the attacker.
 * HOW: The same as StartTwinFlamesEffect, but the places are measured from bone 2.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BE92 ff7 StartBoneFlamesEffect */
void StartBoneFlamesEffect(int targets, int attacker)
{
    LoadFlameThrowerDrawings();
    flameThrowerPaletteMode = 0;
    BeginBoneFlames(targets, attacker);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 478);
}

/* WHAT IT DOES: Starts a flame from body part 8 for each target.
 * HOW: All targets are started in the same frame.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058BED2 ff7 BeginFlameThrower */
void BeginFlameThrower(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 0, (int)AimFlameThrower);
}

/* WHAT IT DOES: Starts the flame that goes from body part 8 of the attacker to one target.
 * HOW: The task gets the beginning of the flame and the way to the middle of the target. Its
 *      state holds the target.
 * Entry: the target and the attacker.
 * Exit: nothing; the running task is started. */
/* @implements 0x0058BEEE ff7 AimFlameThrower */
void AimFlameThrower(int target, int attacker)
{
    MovingEffectTask *flame;
    int unused[2];
    s16 myTargetPlace[2];
    s16 targetZ;

    flame = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFlameThrower)];
    flame->state = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)myTargetPlace);
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart8, (PointWork *)((int)flame + 4));
    flame->stepX = myTargetPlace[0] - flame->x;
    flame->stepY = myTargetPlace[1] - flame->y;
    flame->stepZ = targetZ - flame->z;
}

/* WHAT IT DOES: Runs one flame of the flame thrower and shows its hit.
 * HOW: Frame 0 clears the bits of flame and starts the task that moves them. For 18 frames four
 *      bits a frame are sent. Frame 30 shows the hit, frees the two sounds and ends the task.
 * Entry: the running task, with the place, the way and the target.
 * Exit: nothing. */
/* @implements 0x0058BF9E ff7 RunFlameThrower */
void RunFlameThrower(void)
{
    EffectTask *task;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            ClearFlameThrower();
            StartEffectTask((int)UpdateFlameThrower);
        }
        if (task->frame >= 0 && task->frame < 18) {
            EmitFlameThrower((PsxShortVector *)((int)task + 4), (PointWork *)((int)task + 12), task->frame, 4);
        }
        if (task->frame == 30) {
            ShowTargetHit(task->state);
        }
        if (task->frame == 30) {
            task->state = 0xffff;
            UnloadSoundEffect(478, 15);
            UnloadSoundEffect(506, 15);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws all bits of flame of the flame thrower.
 * HOW: Goes through the 200 places. The task ends when no bit is left and no more than two
 *      effect tasks run.
 * Entry: the running task.
 * Exit: nothing. */
/* @implements 0x0058C07C ff7 UpdateFlameThrower */
void UpdateFlameThrower(void)
{
    int bit;
    s16 *taskState;
    int liveBits;

    taskState = (s16 *)(currentEffectTask * 32 + (int)&effectTasks[0].state);
    liveBits = 0;
    for (bit = 0; bit < 200; bit++) {
        if (flameThrowerBits[bit].state != -1) {
            DrawFlameThrowerBit(&flameThrowerBits[bit]);
            liveBits++;
        }
    }
    if (!liveBits && effectTaskCount <= 2) {
        *taskState = 0xffff;
    }
}

/* WHAT IT DOES: Draws one bit of flame of the flame thrower and moves it.
 * HOW: The bit swings out along its way by the sine of its age and gets a height that grows on
 *      its own. The ten frames of the picture are spread over its life, and it has its own
 *      palette. A quarter of the height is worked out for a bit that sinks, but not used. The
 *      bit is free again at the end of its life.
 * Entry: the bit.
 * Exit: nothing; the packets are added behind flameThrowerPacket. */
/* @implements 0x0058C106 ff7 DrawFlameThrowerBit */
void DrawFlameThrowerBit(FlameThrowerBit *bit)
{
    int drift;
    int swing;

    if (!(flameThrowerDrawReady & 1)) {
        flameThrowerDrawReady |= 1;
        flameThrowerDrawWork = (EffectScratchVector *)GetScratchpad(0);
    }
    flameThrowerAnimation = GetSecondOfSet(0, flameThrowerDrawings);
    flameThrowerTexture = GetSpriteOfSet(0, flameThrowerDrawings);
    if (flameThrowerAnimation) {
        flameThrowerAnimation->cornerStore = (PictureCorner *)GetSpriteOfSet(0, flameThrowerDrawings);
        *(int *)((char *)flameThrowerAnimation + 36) = (int)GetSpriteOfSet(1, flameThrowerDrawings);
    }
    swing = PsxSin(bit->swingRate * bit->age / 20);
    flameThrowerDrawWork->x = bit->startX + (bit->wayX * swing >> 12);
    drift = bit->drift < 0 ? bit->drift : bit->drift / 4;
    flameThrowerDrawWork->y = bit->startY + (bit->wayY * swing >> 12) + bit->drift;
    flameThrowerDrawWork->z = bit->startZ + (bit->wayZ * swing >> 12);
    flameThrowerFrame = bit->age * 10 / bit->life | 0x8000;
    flameThrowerPalette = bit->palette;
    PlaceScaledBillboard(flameThrowerDrawWork, 0x1800, -384);
    flameThrowerPacket = DrawEffectSpriteFrame((SpriteFrameRequest *)&flameThrowerAnimation, battleOrderingTable + 112, 12, flameThrowerPacket);
    if (!battlePaused) {
        bit->age++;
        if (bit->age >= bit->life) {
            bit->state = 0xffff;
        } else {
            bit->drift += bit->driftSpeed;
            bit->driftSpeed += bit->driftChange;
        }
    }
}

/* WHAT IT DOES: Marks all 200 bits of the flame thrower as free.
 * HOW: Writes -1 as the state of each.
 * Entry: nothing.
 * Exit: nothing; flameThrowerBits is cleared. */
/* @implements 0x0058C32E ff7 ClearFlameThrower */
void ClearFlameThrower(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        flameThrowerBits[i].state = 0xffff;
    }
}

/* WHAT IT DOES: Starts some bits of flame at one place.
 * HOW: Each bit gets a life of 10 to 24 frames, a place within 100 of the beginning, and a
 *      length of way that swings with the frame and has a random part. Two tests of a constant
 *      always take the random value. The palette is the first, the second, or one that changes
 *      with each call. A bit is written without asking whether a free one was found.
 * Entry: the beginning of the flame, its way, the frame number, the number of bits.
 * Exit: nothing; the bits are started. */
/* @implements 0x0058C362 ff7 EmitFlameThrower */
void EmitFlameThrower(PsxShortVector *nozzle, PointWork *direction, int frame, int bitCount)
{
    int theRate;
    int slowing;
    FlameThrowerBit *ownBit;
    int i;
    int length;

    for (i = 0; i < bitCount; i++) {
        ownBit = TakeFlameThrowerBit();
        ownBit->life = rand() % 15 + 10;
        ownBit->startX = nozzle->x + rand() % 200 + (-100);
        ownBit->startY = nozzle->y + rand() % 200 + (-100);
        ownBit->startZ = nozzle->z + rand() % 200 + (-100);
        length = (PsxSin((frame << 12) / 6) * 0x400 >> 12) + rand() % 0x400 + 0xe00;
        ownBit->wayX = direction->x * length >> 12;
        ownBit->wayY = direction->y * length >> 12;
        ownBit->wayZ = direction->z * length >> 12;
        ownBit->drift = 0;
        ownBit->driftSpeed = 75;
        if (0) {
            slowing = 20;
        } else {
            slowing = rand() % 15 + 5;
        }
        ownBit->driftChange = -slowing;
        if (0) {
            theRate = 0x5c0;
        } else {
            theRate = rand() % 384 + 0x440;
        }
        ownBit->swingRate = theRate;
        switch (flameThrowerPaletteMode) {
        case 0:
            ownBit->palette = 0;
            break;
        case 1:
            ownBit->palette = 64;
            break;
        case 2:
            ownBit->palette = flameThrowerNextPalette;
        }
    }
    flameThrowerNextPalette ^= 0x40;
}

/* WHAT IT DOES: Finds a free bit of the flame thrower.
 * HOW: Takes the first with the state -1 and clears its state and its age.
 * Entry: nothing.
 * Exit: the bit, or 0 when all are in use. */
/* @implements 0x0058C544 ff7 TakeFlameThrowerBit */
FlameThrowerBit *TakeFlameThrowerBit(void)
{
    int i;

    for (i = 0; i < 200; i++) {
        if (flameThrowerBits[i].state == -1) {
            flameThrowerBits[i].state = 0;
            flameThrowerBits[i].age = 0;
            return &flameThrowerBits[i];
        }
    }
    return 0;
}

/* WHAT IT DOES: Starts a flame from body part 9 for each target.
 * HOW: All targets are started in the same frame.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing. */
/* @implements 0x0058C5A8 ff7 BeginFlameThrowerFromPart9 */
void BeginFlameThrowerFromPart9(int targets, int attacker)
{
    ForEachTarget(targets, attacker, 0, (int)AimFlameThrowerFromPart9);
}

/* WHAT IT DOES: Starts the flame that goes from body part 9 of the attacker to one target.
 * HOW: The task gets the beginning of the flame and the way to the middle of the target. Its
 *      state holds the target.
 * Entry: the target and the attacker.
 * Exit: nothing; the running task is started. */
/* @implements 0x0058C5C4 ff7 AimFlameThrowerFromPart9 */
void AimFlameThrowerFromPart9(int target, int attacker)
{
    MovingEffectTask *flame;
    int unused[2];
    s16 myTargetPlace[2];
    s16 targetZ;

    flame = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunFlameThrower)];
    flame->state = target;
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)myTargetPlace);
    GetActorBonePosition(attacker, battleActorStates[attacker].attachPart9, (PointWork *)((int)flame + 4));
    flame->stepX = myTargetPlace[0] - flame->x;
    flame->stepY = myTargetPlace[1] - flame->y;
    flame->stepZ = targetZ - flame->z;
}

/* WHAT IT DOES: Sets up the two flames that sweep across the targets from two body parts.
 * HOW: The way goes from the middle of the attacker to the middle of the targets, 500 above the
 *      ground. The flames begin an eighth of a turn to both sides and close by 56 a frame.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing; the running task is started. */
/* @implements 0x0058C674 ff7 BeginTwinFlames */
void BeginTwinFlames(int targets, int attacker)
{
    ShownEffectTask *flame;
    s16 source[2];
    s16 attackerZ;
    s16 goal[2];
    s16 oneTargetZ;

    GetTargetsCentre(twinFlamesTargets = targets, (PointWork *)goal);
    goal[1] = 0xfe0c;
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)source);
    goal[0] -= source[0];
    goal[1] -= source[1];
    oneTargetZ -= attackerZ;
    flame = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunTwinFlames)];
    flame->state = attacker;
    *(Block8 *)((char *)flame + 12) = *(Block8 *)goal;
    flame->valueC = 512;
    flame->stepC = 0xffc8;
}

/* WHAT IT DOES: Runs the two flames that sweep across the targets and shows the hits.
 * HOW: For 18 frames each flame sends four bits a frame, one from body part 8 with the way
 *      turned to one side, one from part 9 with the way turned to the other. The angle gets
 *      smaller, so that the flames cross. Frame 30 shows the hits, frees the two sounds and
 *      ends the task.
 * Entry: the running task, with the attacker, the way and the angle.
 * Exit: nothing. */
/* @implements 0x0058C72C ff7 RunTwinFlames */
void RunTwinFlames(void)
{
    int actor;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(twinFlamesReady & 1)) {
        twinFlamesReady |= 1;
        twinFlamesWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (!task->frame) {
            ClearFlameThrower();
            StartEffectTask((int)UpdateFlameThrower);
        }
        if (task->frame >= 0 && task->frame < 18) {
            twinFlamesWork->x = 0;
            twinFlamesWork->y = task->valueC;
            twinFlamesWork->z = 0;
            PsxRotMatrixYXZ((EffectScratchVector *)twinFlamesWork, (PsxMatrix *)((int)twinFlamesWork + 16));
            PsxApplyMatrixSV((PsxMatrix *)((int)twinFlamesWork + 16), (EffectScratchVector *)((int)task + 12), twinFlamesWork);
            GetActorBonePosition(task->state, battleActorStates[task->state].attachPart8, (PointWork *)((int)twinFlamesWork + 8));
            EmitFlameThrower((PsxShortVector *)((int)twinFlamesWork + 8), twinFlamesWork, task->frame, 4);
            twinFlamesWork->x = 0;
            twinFlamesWork->y = -task->valueC;
            twinFlamesWork->z = 0;
            PsxRotMatrixYXZ((EffectScratchVector *)twinFlamesWork, (PsxMatrix *)((int)twinFlamesWork + 16));
            PsxApplyMatrixSV((PsxMatrix *)((int)twinFlamesWork + 16), (EffectScratchVector *)((int)task + 12), twinFlamesWork);
            GetActorBonePosition(task->state, battleActorStates[task->state].attachPart9, (PointWork *)((int)twinFlamesWork + 8));
            EmitFlameThrower((PsxShortVector *)((int)twinFlamesWork + 8), twinFlamesWork, task->frame, 4);
            task->valueC += task->stepC;
        }
        if (task->frame == 30) {
            for (actor = 0; actor < 10; actor++) {
                if (twinFlamesTargets & 1 << actor) {
                    ShowTargetHit(actor);
                }
            }
        }
        if (task->frame == 30) {
            task->state = 0xffff;
            UnloadSoundEffect(478, 15);
            UnloadSoundEffect(506, 15);
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Sets up the two sweeping flames that come from a bone of the attacker.
 * HOW: The same as BeginTwinFlames but for the task that runs them.
 * Entry: the mask of the targets and the attacker.
 * Exit: nothing; the running task is started. */
/* @implements 0x0058C9C0 ff7 BeginBoneFlames */
void BeginBoneFlames(int targets, int attacker)
{
    ShownEffectTask *flame;
    s16 source[2];
    s16 attackerZ;
    s16 goal[2];
    s16 oneTargetZ;

    GetTargetsCentre(twinFlamesTargets = targets, (PointWork *)goal);
    goal[1] = 0xfe0c;
    GetActorBonePosition(attacker, battleActorStates[attacker].centerPart, (PointWork *)source);
    goal[0] -= source[0];
    goal[1] -= source[1];
    oneTargetZ -= attackerZ;
    flame = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunBoneFlames)];
    flame->state = attacker;
    *(Block8 *)((char *)flame + 12) = *(Block8 *)goal;
    flame->valueC = 512;
    flame->stepC = 0xffc8;
}

/* WHAT IT DOES: Runs the two sweeping flames that come from bone 2 of the attacker and shows
 *      the hits.
 * HOW: For 18 frames each flame sends four bits a frame from its own place on the bone, with
 *      the way turned to its side. The angle gets smaller, so that the flames cross. Frame 30
 *      shows the hits, frees the two sounds and ends the task.
 * Entry: the running task, with the attacker, the way and the angle.
 * Exit: nothing. */
/* @implements 0x0058CA78 ff7 RunBoneFlames */
void RunBoneFlames(void)
{
    int boneMatrixStore[8];
    int actor;
    ShownEffectTask *task;

    task = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(boneFlamesReady & 1)) {
        boneFlamesReady |= 1;
        boneFlamesWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (!task->frame) {
            ClearFlameThrower();
            StartEffectTask((int)UpdateFlameThrower);
        }
        if (task->frame >= 0 && task->frame < 18) {
            GetActorBoneMatrix(task->state, 2, (PsxTurnMatrix *)boneMatrixStore);
            MakeMatrixRelative((PsxTurnMatrix *)battleCameraMatrix, (PsxTurnMatrix *)boneMatrixStore, (PsxTurnMatrix *)((int)boneFlamesWork + 48));
            PsxSetRotMatrix((PsxTurnMatrix *)((int)boneFlamesWork + 48));
            PsxSetTransMatrix((PsxMatrixNode *)((int)boneFlamesWork + 48));
            PsxRotTrans((EffectScratchVector *)boneFlamesNozzleA, (EffectScratchWork *)((int)boneFlamesWork + 16), (int *)((int)boneFlamesWork + 108));
            PsxRotTrans((EffectScratchVector *)boneFlamesNozzleB, (EffectScratchWork *)((int)boneFlamesWork + 32), (int *)((int)boneFlamesWork + 108));
            boneFlamesWork->x = 0;
            boneFlamesWork->y = task->valueC;
            boneFlamesWork->z = 0;
            PsxRotMatrixYXZ((EffectScratchVector *)boneFlamesWork, (PsxMatrix *)((int)boneFlamesWork + 48));
            PsxApplyMatrixSV((PsxMatrix *)((int)boneFlamesWork + 48), (EffectScratchVector *)((int)task + 12), boneFlamesWork);
            boneFlamesWork->secondX = boneFlamesWork->thirdX;
            boneFlamesWork->secondY = boneFlamesWork->thirdZ;
            boneFlamesWork->secondZ = boneFlamesWork->fourthX;
            EmitFlameThrower((PsxShortVector *)((int)boneFlamesWork + 8), boneFlamesWork, task->frame, 4);
            boneFlamesWork->x = 0;
            boneFlamesWork->y = -task->valueC;
            boneFlamesWork->z = 0;
            PsxRotMatrixYXZ((EffectScratchVector *)boneFlamesWork, (PsxMatrix *)((int)boneFlamesWork + 48));
            PsxApplyMatrixSV((PsxMatrix *)((int)boneFlamesWork + 48), (EffectScratchVector *)((int)task + 12), boneFlamesWork);
            boneFlamesWork->secondX = boneFlamesWork->wideX;
            boneFlamesWork->secondY = boneFlamesWork->originY;
            boneFlamesWork->secondZ = boneFlamesWork->wideZ;
            EmitFlameThrower((PsxShortVector *)((int)boneFlamesWork + 8), boneFlamesWork, task->frame, 4);
            task->valueC += task->stepC;
        }
        if (task->frame == 30) {
            for (actor = 0; actor < 10; actor++) {
                if (twinFlamesTargets & 1 << actor) {
                    ShowTargetHit(actor);
                }
            }
        }
        if (task->frame == 30) {
            task->state = 0xffff;
            UnloadSoundEffect(478, 15);
            UnloadSoundEffect(506, 15);
        }
        task->frame++;
    }
}
