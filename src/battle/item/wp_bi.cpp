#include "game.h"

/* WHAT IT DOES: Loads the models of Vincent's weapons for the throw command.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 26 models of the folder item/wp_bi with keep kind 0: each of the 13 weapons twice,
 *      the second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the weapons is loaded. */
/* @implements 0x004CCEA0 ff7 LoadVincentWeaponModels */
void LoadVincentWeaponModels(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !vincentThrowModelSet) {
        myDrawingCount = 26;
        drawings = vincentThrowModelFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("item/wp_bi", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&vincentThrowModelSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of throwing the Quicksilver.
 * HOW: Chooses model 0 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CCF30 ff7 StartQuicksilverThrow */
void StartQuicksilverThrow(int targets, int thrower)
{
    vincentThrowModel = 0;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Shotgun.
 * HOW: Chooses model 1 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CCF59 ff7 StartShotgunThrow */
void StartShotgunThrow(int targets, int thrower)
{
    vincentThrowModel = 1;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Shortbarrel.
 * HOW: Chooses model 2 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CCF82 ff7 StartShortbarrelThrow */
void StartShortbarrelThrow(int targets, int thrower)
{
    vincentThrowModel = 2;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Lariat.
 * HOW: Chooses model 3 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CCFAB ff7 StartLariatThrow */
void StartLariatThrow(int targets, int thrower)
{
    vincentThrowModel = 3;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Winchester.
 * HOW: Chooses model 4 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CCFD4 ff7 StartWinchesterThrow */
void StartWinchesterThrow(int targets, int thrower)
{
    vincentThrowModel = 4;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Peacemaker.
 * HOW: Chooses model 5 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CCFFD ff7 StartPeacemakerThrow */
void StartPeacemakerThrow(int targets, int thrower)
{
    vincentThrowModel = 5;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Buntline.
 * HOW: Chooses model 6 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD026 ff7 StartBuntlineThrow */
void StartBuntlineThrow(int targets, int thrower)
{
    vincentThrowModel = 6;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Long Barrel R.
 * HOW: Chooses model 7 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD04F ff7 StartLongBarrelRThrow */
void StartLongBarrelRThrow(int targets, int thrower)
{
    vincentThrowModel = 7;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Silver Rifle.
 * HOW: Chooses model 8 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD078 ff7 StartSilverRifleThrow */
void StartSilverRifleThrow(int targets, int thrower)
{
    vincentThrowModel = 8;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Sniper CR.
 * HOW: Chooses model 9 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD0A1 ff7 StartSniperCRThrow */
void StartSniperCRThrow(int targets, int thrower)
{
    vincentThrowModel = 9;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Supershot ST.
 * HOW: Chooses model 10 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD0CA ff7 StartSupershotSTThrow */
void StartSupershotSTThrow(int targets, int thrower)
{
    vincentThrowModel = 10;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Outsider.
 * HOW: Chooses model 11 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD0F3 ff7 StartOutsiderThrow */
void StartOutsiderThrow(int targets, int thrower)
{
    vincentThrowModel = 11;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Death Penalty.
 * HOW: Chooses model 12 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD11C ff7 StartDeathPenaltyThrow */
void StartDeathPenaltyThrow(int targets, int thrower)
{
    vincentThrowModel = 12;
    vincentThrowMotion = 0;
    StartVincentWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the throw of one of Vincent's weapons at the targets.
 * HOW: Starts the task that changes the packet buffer of the effects each frame, loads the
 *      models if needed, takes the lowest slot of the mask as the target and starts the task
 *      that begins the flight.
 * Entry: the mask of the targets and the actor that throws; model and motion are set already.
 * Exit: nothing. */
/* @implements 0x004CD145 ff7 StartVincentWeaponThrow */
void StartVincentWeaponThrow(int targets, int thrower)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadVincentWeaponModels();
    vincentThrowTargetMask = targets;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                vincentThrowTarget = slot;
            }
        }
    }
    vincentThrowThrower = thrower;
    StartEffectTask((int)BeginVincentWeaponFlight);
}

/* WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the
 *      task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is
 *      kept beside its place and gives the direction it faces. There is only motion 0. Runs
 *      once.
 * Entry: none; reads the throw that is starting.
 * Exit: nothing. */
/* @implements 0x004CD1E5 ff7 BeginVincentWeaponFlight */
void BeginVincentWeaponFlight(void)
{
    int turnMatrix[8];
    EffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(vincentThrowTarget, battleActorStates[vincentThrowTarget].centerPart, (PointWork *)&vincentThrowTargetX);
    GetActorBonePosition(vincentThrowThrower, battleActorStates[vincentThrowThrower].centerPart, (PointWork *)&vincentThrowStartX);
    vincentThrowStartTurn = battleActorStates[vincentThrowThrower].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = vincentThrowStartTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)vincentThrowModelAxis, (EffectScratchWork *)vincentThrowFacing);
    switch (vincentThrowMotion) {
    case 0:
        task = &effectTasks[StartEffectTask((int)RunVincentWeaponFlight)];
    }
    task->target = 0;
}

/* WHAT IT DOES: Runs the throw of a gun of Vincent, which tumbles through the air.
 * HOW: On the first frame works out direction and speed and starts the weapon. The weapon needs
 *      16 frames to the target and gets a random spin about two axes. The hit shows with its
 *      sound on frame 17; the task ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CD2E4 ff7 RunVincentWeaponFlight */
void RunVincentWeaponFlight(void)
{
    EffectTask *task;
    MovingEffectTask *weapon;
    int unused[5];
    int speed;
    int thisDistance;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            vincentThrowDirectionX = vincentThrowTargetX - vincentThrowStartX;
            vincentThrowDirectionY = vincentThrowTargetY - vincentThrowStartY;
            vincentThrowDirectionZ = vincentThrowTargetZ - vincentThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&vincentThrowDirectionX, (EffectScratchWork *)&vincentThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 16;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawVincentThrownWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&vincentThrowStartX;
            weapon->stepX = speed * vincentThrowDirectionX >> 12;
            weapon->stepY = speed * vincentThrowDirectionY >> 12;
            weapon->stepZ = speed * vincentThrowDirectionZ >> 12;
            weapon->valueB = 128;
            weapon->valueA = 128;
            weapon->stepC = rand() % 200 + 180;
            weapon->valueC = weapon->stepC;
            weapon->stepD = rand() % 150 + 160;
            weapon->valueD = weapon->stepD;
        }
        if (task->frame == 17) {
            ShowTargetHit(vincentThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&vincentThrowTargetX), 274);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a gun of Vincent that tumbles in a bow to the target and on
 *      past it.
 * HOW: The height follows a sine wave of up to 500, more when the target stands to the side of
 *      the thrower; it starts again at frame 16, so the weapon begins a second bow behind the
 *      target. From frame 22 on the second form of the model is used and fades, and the task
 *      ends on frame 30. While the battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CD4BA ff7 DrawVincentThrownWeapon */
void DrawVincentThrownWeapon(void)
{
    int myMatrix[4];
    int matrixPlaceKept[2];
    int matrixPlaceZ[2];
    MovingEffectTask *weaponUsed;
    int myOffsetX;
    int offsetY;
    int offsetZ;
    int notUsed;
    int theHeight;
    int heightFactorKept;
    int angle;
    s16 turnLocal[2];
    s16 turnZ;
    int unused[8];
    int theAxis[4];
    ModelDrawRequest *request;

    weaponUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    angle = AngleBetweenVectors((ScaleWork *)vincentThrowFacing, (ScaleWork *)&vincentThrowDirectionX, (EffectScratchWork *)theAxis);
    heightFactorKept = angle / 190 + 1;
    theHeight = (PsxSin(weaponUsed->valueA) * -500 >> 12) * heightFactorKept;
    turnLocal[0] = weaponUsed->valueC;
    turnLocal[1] = 0;
    turnZ = weaponUsed->valueD;
    PsxRotMatrix((EffectScratchVector *)turnLocal, (PsxTurnMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y + theHeight;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    myOffsetX = 0;
    offsetY = 0;
    offsetZ = 0;
    PsxApplyMatrixLV((PsxMatrix *)myMatrix, (EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    *(int *)((char *)matrixPlaceKept + 2) += myOffsetX;
    *(int *)((char *)matrixPlaceKept + 6) += offsetY;
    *(int *)((char *)matrixPlaceZ + 2) += offsetZ;
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(vincentThrowModel, vincentThrowModelSet);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weaponUsed->frame >= 22) {
        request->flags |= 8;
        request->model = GetDrawingOfSet(vincentThrowModel + 13, vincentThrowModelSet);
        request->fade = (weaponUsed->frame - 22) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 30) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        weaponUsed->x += weaponUsed->stepX;
        weaponUsed->y += weaponUsed->stepY;
        weaponUsed->z += weaponUsed->stepZ;
        weaponUsed->valueA += weaponUsed->valueB;
        if (weaponUsed->frame == 16) {
            weaponUsed->valueA = 0;
        }
        weaponUsed->valueC += weaponUsed->stepC;
        weaponUsed->valueD += weaponUsed->stepD;
        weaponUsed->frame++;
    }
}
