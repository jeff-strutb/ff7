#include "game.h"

/* WHAT IT DOES: Loads the models of Barret's weapons for the throw command.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 30 models of the folder item/wp_ba with keep kind 0: each of the 15 weapons twice,
 *      the second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the weapons is loaded. */
/* @implements 0x004D27A0 ff7 LoadBarretWeaponModels */
void LoadBarretWeaponModels(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !barretThrowModelSet) {
        myDrawingCount = 30;
        drawings = barretThrowModelFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("item/wp_ba", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&barretThrowModelSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of throwing the Gatling Gun. The Cannon Ball uses it too.
 * HOW: Chooses model 0 and the way that flies point first and bounces off, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2830 ff7 StartGatlingGunThrow */
void StartGatlingGunThrow(int targets, int thrower)
{
    barretThrowModel = 0;
    barretThrowMotion = 0;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Assault Gun.
 * HOW: Chooses model 1 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2859 ff7 StartAssaultGunThrow */
void StartAssaultGunThrow(int targets, int thrower)
{
    barretThrowModel = 1;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Atomic Scissors.
 * HOW: Chooses model 2 and the way that flies point first and bounces off, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2882 ff7 StartAtomicScissorsThrow */
void StartAtomicScissorsThrow(int targets, int thrower)
{
    barretThrowModel = 2;
    barretThrowMotion = 0;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Heavy Vulcan.
 * HOW: Chooses model 3 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D28AB ff7 StartHeavyVulcanThrow */
void StartHeavyVulcanThrow(int targets, int thrower)
{
    barretThrowModel = 3;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Chainsaw.
 * HOW: Chooses model 4 and the way that flies point first and bounces off, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D28D4 ff7 StartChainsawThrow */
void StartChainsawThrow(int targets, int thrower)
{
    barretThrowModel = 4;
    barretThrowMotion = 0;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Microlaser.
 * HOW: Chooses model 5 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D28FD ff7 StartMicrolaserThrow */
void StartMicrolaserThrow(int targets, int thrower)
{
    barretThrowModel = 5;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the A-M Cannon.
 * HOW: Chooses model 6 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2926 ff7 StartAMCannonThrow */
void StartAMCannonThrow(int targets, int thrower)
{
    barretThrowModel = 6;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the W Machine Gun.
 * HOW: Chooses model 7 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D294F ff7 StartWMachineGunThrow */
void StartWMachineGunThrow(int targets, int thrower)
{
    barretThrowModel = 7;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Drill Arm.
 * HOW: Chooses model 8 and the way that flies point first and bounces off, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2978 ff7 StartDrillArmThrow */
void StartDrillArmThrow(int targets, int thrower)
{
    barretThrowModel = 8;
    barretThrowMotion = 0;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Solid Bazooka.
 * HOW: Chooses model 9 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D29A1 ff7 StartSolidBazookaThrow */
void StartSolidBazookaThrow(int targets, int thrower)
{
    barretThrowModel = 9;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Rocket Punch.
 * HOW: Chooses model 10 and the way that flies point first and bounces off, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D29CA ff7 StartRocketPunchThrow */
void StartRocketPunchThrow(int targets, int thrower)
{
    barretThrowModel = 10;
    barretThrowMotion = 0;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Enemy Launcher.
 * HOW: Chooses model 11 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D29F3 ff7 StartEnemyLauncherThrow */
void StartEnemyLauncherThrow(int targets, int thrower)
{
    barretThrowModel = 11;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Pile Banger.
 * HOW: Chooses model 12 and the way that flies point first and bounces off, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2A1C ff7 StartPileBangerThrow */
void StartPileBangerThrow(int targets, int thrower)
{
    barretThrowModel = 12;
    barretThrowMotion = 0;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Max Ray.
 * HOW: Chooses model 13 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2A45 ff7 StartMaxRayThrow */
void StartMaxRayThrow(int targets, int thrower)
{
    barretThrowModel = 13;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Missing Score.
 * HOW: Chooses model 14 and the way that tumbles, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D2A6E ff7 StartMissingScoreThrow */
void StartMissingScoreThrow(int targets, int thrower)
{
    barretThrowModel = 14;
    barretThrowMotion = 1;
    StartBarretWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the throw of one of Barret's weapons at the targets.
 * HOW: Starts the task that changes the packet buffer of the effects each frame, loads the
 *      models if needed, takes the lowest slot of the mask as the target and starts the task
 *      that begins the flight.
 * Entry: the mask of the targets and the actor that throws; model and motion are set already.
 * Exit: nothing. */
/* @implements 0x004D2A97 ff7 StartBarretWeaponThrow */
void StartBarretWeaponThrow(int targets, int thrower)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadBarretWeaponModels();
    barretThrowTargetMask = targets;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                barretThrowTarget = slot;
            }
        }
    }
    barretThrowThrower = thrower;
    StartEffectTask((int)BeginBarretWeaponFlight);
}

/* WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the
 *      task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is
 *      kept beside its place and gives the direction it faces. Motion 0 is the flight point
 *      first, motion 1 the tumbling one. Runs once.
 * Entry: none; reads the throw that is starting.
 * Exit: nothing. */
/* @implements 0x004D2B37 ff7 BeginBarretWeaponFlight */
void BeginBarretWeaponFlight(void)
{
    int turnMatrix[8];
    EffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(barretThrowTarget, battleActorStates[barretThrowTarget].centerPart, (PointWork *)&barretThrowTargetX);
    GetActorBonePosition(barretThrowThrower, battleActorStates[barretThrowThrower].centerPart, (PointWork *)&barretThrowStartX);
    barretThrowStartTurn = battleActorStates[barretThrowThrower].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = barretThrowStartTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)barretThrowModelAxis, (EffectScratchWork *)barretThrowFacing);
    switch (barretThrowMotion) {
    case 0:
        task = &effectTasks[StartEffectTask((int)RunBarretPointedFlight)];
        break;
    case 1:
        task = &effectTasks[StartEffectTask((int)RunBarretTumblingFlight)];
    }
    task->target = 0;
}

/* WHAT IT DOES: Runs the throw of an arm of Barret that flies point first.
 * HOW: On the first frame works out direction and speed and starts the weapon. The weapon needs
 *      12 frames to the target. The hit shows with its sound on frame 13; the task ends on
 *      frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D2C5A ff7 RunBarretPointedFlight */
void RunBarretPointedFlight(void)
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
            barretThrowDirectionX = barretThrowTargetX - barretThrowStartX;
            barretThrowDirectionY = barretThrowTargetY - barretThrowStartY;
            barretThrowDirectionZ = barretThrowTargetZ - barretThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&barretThrowDirectionX, (EffectScratchWork *)&barretThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 12;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBarretPointedWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&barretThrowStartX;
            weapon->stepX = speed * barretThrowDirectionX >> 12;
            weapon->stepY = speed * barretThrowDirectionY >> 12;
            weapon->stepZ = speed * barretThrowDirectionZ >> 12;
            weapon->valueB = 170;
            weapon->valueA = 170;
            barretThrowLastX = weapon->x - weapon->stepX;
            barretThrowLastY = weapon->y - weapon->stepY;
            barretThrowLastZ = weapon->z - weapon->stepZ;
        }
        if (task->frame == 13) {
            ShowTargetHit(barretThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&barretThrowTargetX), 484);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws an arm of Barret that flies point first in a bow and bounces
 *      off the target.
 * HOW: For 12 frames the height follows half a sine wave, higher the more the target stands to
 *      the side of the thrower. After that the weapon goes on past the target and is driven
 *      upwards by 60 to 89 a frame. It is turned along the way it went since the last frame.
 *      From frame 24 on it fades, and the task ends on frame 30. While the battle is paused the
 *      weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D2E24 ff7 DrawBarretPointedWeapon */
void DrawBarretPointedWeapon(void)
{
    int myMatrix[4];
    int matrixPlaceKept[2];
    int matrixPlaceZ[2];
    MovingEffectTask *weaponUsed;
    int myOffsetX;
    int offsetY;
    int offsetZ;
    int unused;
    int thisHeight;
    int heightFactor;
    int oneAngle;
    s16 angles[2];
    s16 oneTurnZ;
    int aimMatrixKept[8];
    int axis[4];
    ModelDrawRequest *ownModel;

    weaponUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (weaponUsed->frame < 12) {
        oneAngle = AngleBetweenVectors((ScaleWork *)barretThrowFacing, (ScaleWork *)&barretThrowDirectionX, (EffectScratchWork *)axis);
        heightFactor = oneAngle / 190 + 1;
        thisHeight = (PsxSin(weaponUsed->valueA) * -400 >> 12) * heightFactor;
    } else {
        thisHeight = weaponUsed->valueA;
    }
    angles[0] = 0;
    angles[1] = 0;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y + thisHeight;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    myOffsetX = *(int *)((char *)matrixPlaceKept + 2) - barretThrowLastX;
    offsetY = *(int *)((char *)matrixPlaceKept + 6) - barretThrowLastY;
    offsetZ = *(int *)((char *)matrixPlaceZ + 2) - barretThrowLastZ;
    PsxVectorNormal((EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    oneAngle = AngleBetweenVectors((ScaleWork *)barretThrowModelAxis, (ScaleWork *)&myOffsetX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(oneAngle, (PsxMatrix *)aimMatrixKept, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)aimMatrixKept, (PsxMatrixNode *)myMatrix);
    if (!battlePaused) {
        barretThrowLastX = *(s16 *)((char *)matrixPlaceKept + 2);
        barretThrowLastY = *(s16 *)((char *)matrixPlaceKept + 6);
        barretThrowLastZ = *(s16 *)((char *)matrixPlaceZ + 2);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    myOffsetX = 0;
    offsetY = 0;
    offsetZ = 80;
    PsxApplyMatrixLV((PsxMatrix *)myMatrix, (EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    *(int *)((char *)matrixPlaceKept + 2) += myOffsetX;
    *(int *)((char *)matrixPlaceKept + 6) += offsetY;
    *(int *)((char *)matrixPlaceZ + 2) += offsetZ;
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    ownModel = (ModelDrawRequest *)GetScratchpad(0);
    ownModel->model = GetDrawingOfSet(barretThrowModel, barretThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 24) {
        ownModel->flags |= 8;
        ownModel->fade = (weaponUsed->frame - 24) * 682;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 30) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        weaponUsed->x += weaponUsed->stepX;
        weaponUsed->y += weaponUsed->stepY;
        weaponUsed->z += weaponUsed->stepZ;
        weaponUsed->valueA += weaponUsed->valueB;
        if (weaponUsed->frame == 12) {
            weaponUsed->valueA = 0;
            weaponUsed->valueB = -(rand() % 30 + 60);
        }
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Runs the throw of a gun of Barret that tumbles through the air.
 * HOW: On the first frame works out direction and speed and starts the weapon. The weapon needs
 *      18 frames to the target and gets a random spin about two axes. The hit shows with its
 *      sound on frame 18; the task ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D316C ff7 RunBarretTumblingFlight */
void RunBarretTumblingFlight(void)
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
            barretThrowDirectionX = barretThrowTargetX - barretThrowStartX;
            barretThrowDirectionY = barretThrowTargetY - barretThrowStartY;
            barretThrowDirectionZ = barretThrowTargetZ - barretThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&barretThrowDirectionX, (EffectScratchWork *)&barretThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 18;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawBarretTumblingWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&barretThrowStartX;
            weapon->stepX = speed * barretThrowDirectionX >> 12;
            weapon->stepY = speed * barretThrowDirectionY >> 12;
            weapon->stepZ = speed * barretThrowDirectionZ >> 12;
            weapon->valueB = 113;
            weapon->valueA = 113;
            weapon->stepC = rand() % 200 + 180;
            weapon->valueC = weapon->stepC;
            weapon->stepD = rand() % 150 + 160;
            weapon->valueD = weapon->stepD;
        }
        if (task->frame == 18) {
            ShowTargetHit(barretThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&barretThrowTargetX), 484);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a gun of Barret that tumbles in a bow to the target and on past
 *      it.
 * HOW: The height follows a sine wave, higher the more the target stands to the side of the
 *      thrower; it starts again at frame 18, so the weapon makes a second bow behind the
 *      target. From frame 24 on the second form of the model is used and fades, and the task
 *      ends on frame 30. While the battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D3341 ff7 DrawBarretTumblingWeapon */
void DrawBarretTumblingWeapon(void)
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
    angle = AngleBetweenVectors((ScaleWork *)barretThrowFacing, (ScaleWork *)&barretThrowDirectionX, (EffectScratchWork *)theAxis);
    heightFactorKept = angle / 190 + 1;
    theHeight = (PsxSin(weaponUsed->valueA) * -600 >> 12) * heightFactorKept;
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
    offsetZ = 80;
    PsxApplyMatrixLV((PsxMatrix *)myMatrix, (EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    *(int *)((char *)matrixPlaceKept + 2) += myOffsetX;
    *(int *)((char *)matrixPlaceKept + 6) += offsetY;
    *(int *)((char *)matrixPlaceZ + 2) += offsetZ;
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(barretThrowModel, barretThrowModelSet);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weaponUsed->frame >= 24) {
        request->flags |= 8;
        request->model = GetDrawingOfSet(barretThrowModel + 15, barretThrowModelSet);
        request->fade = (weaponUsed->frame - 24) * 682;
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
        if (weaponUsed->frame == 18) {
            weaponUsed->valueA = 0;
        }
        weaponUsed->valueC += weaponUsed->stepC;
        weaponUsed->valueD += weaponUsed->stepD;
        weaponUsed->frame++;
    }
}
