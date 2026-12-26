#include "game.h"

/* WHAT IT DOES: Loads the models of Aerith's weapons for the throw command.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 22 models of the folder item/wp_ea with keep kind 0: each of the 11 weapons twice,
 *      the second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the weapons is loaded. */
/* @implements 0x004D1B00 ff7 LoadAerithWeaponModels */
void LoadAerithWeaponModels(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !aerithThrowModelSet) {
        myDrawingCount = 22;
        drawings = aerithThrowModelFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("item/wp_ea", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&aerithThrowModelSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of throwing the Guard Stick.
 * HOW: Chooses model 0 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1B90 ff7 StartGuardStickThrow */
void StartGuardStickThrow(int targets, int thrower)
{
    aerithThrowModel = 0;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Mythril Rod.
 * HOW: Chooses model 1 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1BC5 ff7 StartMythrilRodThrow */
void StartMythrilRodThrow(int targets, int thrower)
{
    aerithThrowModel = 1;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Full Metal Staff.
 * HOW: Chooses model 2 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1BFA ff7 StartFullMetalStaffThrow */
void StartFullMetalStaffThrow(int targets, int thrower)
{
    aerithThrowModel = 2;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Striking Staff.
 * HOW: Chooses model 3 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1C2F ff7 StartStrikingStaffThrow */
void StartStrikingStaffThrow(int targets, int thrower)
{
    aerithThrowModel = 3;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Prism Staff.
 * HOW: Chooses model 4 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1C64 ff7 StartPrismStaffThrow */
void StartPrismStaffThrow(int targets, int thrower)
{
    aerithThrowModel = 4;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Aurora Rod.
 * HOW: Chooses model 5 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1C99 ff7 StartAuroraRodThrow */
void StartAuroraRodThrow(int targets, int thrower)
{
    aerithThrowModel = 5;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Wizard Staff.
 * HOW: Chooses model 6 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1CCE ff7 StartWizardStaffThrow */
void StartWizardStaffThrow(int targets, int thrower)
{
    aerithThrowModel = 6;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Wizer Staff.
 * HOW: Chooses model 7 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1D03 ff7 StartWizerStaffThrow */
void StartWizerStaffThrow(int targets, int thrower)
{
    aerithThrowModel = 7;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Fairy Tale.
 * HOW: Chooses model 8 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1D38 ff7 StartFairyTaleThrow */
void StartFairyTaleThrow(int targets, int thrower)
{
    aerithThrowModel = 8;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Umbrella.
 * HOW: Chooses model 9 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1D6D ff7 StartUmbrellaThrow */
void StartUmbrellaThrow(int targets, int thrower)
{
    aerithThrowModel = 9;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Princess Guard.
 * HOW: Chooses model 10 and one of the two ways of flying by chance, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D1DA2 ff7 StartPrincessGuardThrow */
void StartPrincessGuardThrow(int targets, int thrower)
{
    aerithThrowModel = 10;
    aerithThrowMotion = rand() % 2;
    StartAerithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the throw of one of Aerith's weapons at the targets.
 * HOW: Starts the task that changes the packet buffer of the effects each frame, loads the
 *      models if needed, takes the lowest slot of the mask as the target and starts the task
 *      that begins the flight.
 * Entry: the mask of the targets and the actor that throws; model and motion are set already.
 * Exit: nothing. */
/* @implements 0x004D1DD7 ff7 StartAerithWeaponThrow */
void StartAerithWeaponThrow(int targets, int thrower)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadAerithWeaponModels();
    aerithThrowTargetMask = targets;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                aerithThrowTarget = slot;
            }
        }
    }
    aerithThrowThrower = thrower;
    StartEffectTask((int)BeginAerithWeaponFlight);
}

/* WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the
 *      task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is
 *      kept beside its place and gives the direction it faces. That direction is worked out and
 *      not used by these weapons. Motion 0 is the straight flight, motion 1 the spinning one.
 *      Runs once.
 * Entry: none; reads the throw that is starting.
 * Exit: nothing. */
/* @implements 0x004D1E77 ff7 BeginAerithWeaponFlight */
void BeginAerithWeaponFlight(void)
{
    int turnMatrix[8];
    EffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(aerithThrowTarget, battleActorStates[aerithThrowTarget].centerPart, (PointWork *)&aerithThrowTargetX);
    GetActorBonePosition(aerithThrowThrower, battleActorStates[aerithThrowThrower].centerPart, (PointWork *)&aerithThrowStartX);
    aerithThrowStartTurn = battleActorStates[aerithThrowThrower].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = aerithThrowStartTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)aerithThrowModelAxis, (EffectScratchWork *)aerithThrowFacing);
    switch (aerithThrowMotion) {
    case 0:
        task = &effectTasks[StartEffectTask((int)RunAerithStraightFlight)];
        break;
    case 1:
        task = &effectTasks[StartEffectTask((int)RunAerithSpinningFlight)];
    }
    task->target = 0;
}

/* WHAT IT DOES: Runs the throw of a staff of Aerith that flies straight and stays in the
 *      target.
 * HOW: On the first frame works out direction and speed and starts the weapon. The staff needs
 *      6 frames to the target. The hit shows with its sound on frame 6; the task ends on frame
 *      30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D1F9A ff7 RunAerithStraightFlight */
void RunAerithStraightFlight(void)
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
            aerithThrowDirectionX = aerithThrowTargetX - aerithThrowStartX;
            aerithThrowDirectionY = aerithThrowTargetY - aerithThrowStartY;
            aerithThrowDirectionZ = aerithThrowTargetZ - aerithThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&aerithThrowDirectionX, (EffectScratchWork *)&aerithThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 6;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAerithStraightWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&aerithThrowStartX;
            weapon->stepX = speed * aerithThrowDirectionX >> 12;
            weapon->stepY = speed * aerithThrowDirectionY >> 12;
            weapon->stepZ = speed * aerithThrowDirectionZ >> 12;
        }
        if (task->frame == 6) {
            ShowTargetHit(aerithThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&aerithThrowTargetX), 50);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a staff of Aerith that flies straight to the target and stays
 *      there.
 * HOW: Moves for 6 frames only. The model is turned by the smallest turn that brings its axis
 *      onto the direction of the flight. It is drawn 380 units back along its own length. From
 *      frame 22 on the second form of the model is used and fades, and the task ends on frame
 *      30. While the battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D210B ff7 DrawAerithStraightWeapon */
void DrawAerithStraightWeapon(void)
{
    int myMatrix[4];
    int matrixPlaceKept[2];
    int matrixPlaceZ[2];
    MovingEffectTask *weaponUsed;
    int myOffsetX;
    int offsetY;
    int offsetZ;
    int spare;
    int angle;
    s16 turn[2];
    s16 oneTurnZ;
    int aimMatrixKept[8];
    int axis[4];
    ModelDrawRequest *ownModel;

    weaponUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turn[0] = 0;
    turn[1] = 0;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    angle = AngleBetweenVectors((ScaleWork *)aerithThrowModelAxis, (ScaleWork *)&aerithThrowDirectionX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)aimMatrixKept, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)aimMatrixKept, (PsxMatrixNode *)myMatrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    myOffsetX = 0;
    offsetY = 0;
    offsetZ = 380;
    PsxApplyMatrixLV((PsxMatrix *)myMatrix, (EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    *(int *)((char *)matrixPlaceKept + 2) += myOffsetX;
    *(int *)((char *)matrixPlaceKept + 6) += offsetY;
    *(int *)((char *)matrixPlaceZ + 2) += offsetZ;
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    ownModel = (ModelDrawRequest *)GetScratchpad(0);
    ownModel->model = GetDrawingOfSet(aerithThrowModel, aerithThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 22) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(aerithThrowModel + 11, aerithThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 22) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 30) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (weaponUsed->frame < 6) {
            weaponUsed->x += weaponUsed->stepX;
            weaponUsed->y += weaponUsed->stepY;
            weaponUsed->z += weaponUsed->stepZ;
        }
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Runs the throw of a staff of Aerith that spins and flies off after the hit.
 * HOW: On the first frame works out direction and speed and starts the weapon. The staff needs
 *      5 frames to the target and spins by 800 a frame. The hit shows with its sound on frame
 *      5; the task ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D2366 ff7 RunAerithSpinningFlight */
void RunAerithSpinningFlight(void)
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
            aerithThrowDirectionX = aerithThrowTargetX - aerithThrowStartX;
            aerithThrowDirectionY = aerithThrowTargetY - aerithThrowStartY;
            aerithThrowDirectionZ = aerithThrowTargetZ - aerithThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&aerithThrowDirectionX, (EffectScratchWork *)&aerithThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) * 2 / 10;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawAerithSpinningWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&aerithThrowStartX;
            weapon->valueA = 0xfff4;
            weapon->stepX = speed * aerithThrowDirectionX >> 12;
            weapon->stepY = speed * aerithThrowDirectionY >> 12;
            weapon->stepZ = speed * aerithThrowDirectionZ >> 12;
            weapon->valueC = 0;
            weapon->stepC = 800;
        }
        if (task->frame == 5) {
            ShowTargetHit(aerithThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&aerithThrowTargetX), 50);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a staff of Aerith that spins to the target, then rises and is
 *      gone.
 * HOW: The staff keeps its speed. From frame 5 on it also rises, first by 12 a frame and then
 *      by half as much again each time. The model is turned by the smallest turn that brings
 *      its axis onto the direction of the flight. From frame 6 on the second form of the model
 *      is used and fades slowly, and the task ends on frame 30. While the battle is paused the
 *      weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D24F4 ff7 DrawAerithSpinningWeapon */
void DrawAerithSpinningWeapon(void)
{
    int myMatrix[4];
    int matrixPlaceKept[2];
    int matrixPlaceZ[2];
    MovingEffectTask *weaponUsed;
    int myOffsetX;
    int offsetY;
    int offsetZ;
    int spare;
    int angle;
    s16 turn[2];
    s16 oneTurnZ;
    int aimMatrixKept[8];
    int axis[4];
    ModelDrawRequest *ownModel;

    weaponUsed = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turn[0] = 0;
    turn[1] = weaponUsed->valueC;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)turn, (PsxTurnMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    angle = AngleBetweenVectors((ScaleWork *)aerithThrowModelAxis, (ScaleWork *)&aerithThrowDirectionX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)aimMatrixKept, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)aimMatrixKept, (PsxMatrixNode *)myMatrix);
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
    ownModel = (ModelDrawRequest *)GetScratchpad(0);
    ownModel->model = GetDrawingOfSet(aerithThrowModel, aerithThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 6) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(aerithThrowModel + 11, aerithThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 6) * 170;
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
        if (weaponUsed->frame >= 5) {
            weaponUsed->y += weaponUsed->valueA;
            weaponUsed->valueA += weaponUsed->valueA >> 1;
        }
        weaponUsed->valueC += weaponUsed->stepC;
        weaponUsed->frame++;
    }
}
