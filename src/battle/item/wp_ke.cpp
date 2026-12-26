#include "game.h"

/* WHAT IT DOES: Loads the models of Cait Sith's weapons for the throw command.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 26 models of the folder item/wp_ke with keep kind 0: each of the 13 weapons twice,
 *      the second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the weapons is loaded. */
/* @implements 0x004CD780 ff7 LoadCaitSithWeaponModels */
void LoadCaitSithWeaponModels(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !caitSithThrowModelSet) {
        myDrawingCount = 26;
        drawings = caitSithThrowModelFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("item/wp_ke", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&caitSithThrowModelSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of throwing the Yellow M-phone.
 * HOW: Chooses model 0 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD810 ff7 StartYellowMPhoneThrow */
void StartYellowMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 0;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Green M-phone.
 * HOW: Chooses model 1 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD839 ff7 StartGreenMPhoneThrow */
void StartGreenMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 1;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Blue M-phone.
 * HOW: Chooses model 2 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD862 ff7 StartBlueMPhoneThrow */
void StartBlueMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 2;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Red M-phone.
 * HOW: Chooses model 3 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD88B ff7 StartRedMPhoneThrow */
void StartRedMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 3;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Crystal M-phone.
 * HOW: Chooses model 4 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD8B4 ff7 StartCrystalMPhoneThrow */
void StartCrystalMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 4;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the White M-phone.
 * HOW: Chooses model 5 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD8DD ff7 StartWhiteMPhoneThrow */
void StartWhiteMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 5;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Black M-phone.
 * HOW: Chooses model 6 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD906 ff7 StartBlackMPhoneThrow */
void StartBlackMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 6;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Silver M-phone.
 * HOW: Chooses model 7 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD92F ff7 StartSilverMPhoneThrow */
void StartSilverMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 7;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Trumpet Shell.
 * HOW: Chooses model 8 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD958 ff7 StartTrumpetShellThrow */
void StartTrumpetShellThrow(int targets, int thrower)
{
    caitSithThrowModel = 8;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Gold M-phone.
 * HOW: Chooses model 9 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD981 ff7 StartGoldMPhoneThrow */
void StartGoldMPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 9;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Battle Trumpet.
 * HOW: Chooses model 10 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD9AA ff7 StartBattleTrumpetThrow */
void StartBattleTrumpetThrow(int targets, int thrower)
{
    caitSithThrowModel = 10;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Starlight Phone.
 * HOW: Chooses model 11 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD9D3 ff7 StartStarlightPhoneThrow */
void StartStarlightPhoneThrow(int targets, int thrower)
{
    caitSithThrowModel = 11;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the HP Shout.
 * HOW: Chooses model 12 and the only way of flying there is, the tumbling one, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CD9FC ff7 StartHPShoutThrow */
void StartHPShoutThrow(int targets, int thrower)
{
    caitSithThrowModel = 12;
    caitSithThrowMotion = 0;
    StartCaitSithWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the throw of one of Cait Sith's weapons at the targets.
 * HOW: Starts the task that changes the packet buffer of the effects each frame, loads the
 *      models if needed, takes the lowest slot of the mask as the target and starts the task
 *      that begins the flight.
 * Entry: the mask of the targets and the actor that throws; model and motion are set already.
 * Exit: nothing. */
/* @implements 0x004CDA25 ff7 StartCaitSithWeaponThrow */
void StartCaitSithWeaponThrow(int targets, int thrower)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadCaitSithWeaponModels();
    caitSithThrowTargetMask = targets;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                caitSithThrowTarget = slot;
            }
        }
    }
    caitSithThrowThrower = thrower;
    StartEffectTask((int)BeginCaitSithWeaponFlight);
}

/* WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the
 *      task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is
 *      kept beside its place and gives the direction it faces. There is only motion 0. Runs
 *      once.
 * Entry: none; reads the throw that is starting.
 * Exit: nothing. */
/* @implements 0x004CDAC5 ff7 BeginCaitSithWeaponFlight */
void BeginCaitSithWeaponFlight(void)
{
    int turnMatrix[8];
    EffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(caitSithThrowTarget, battleActorStates[caitSithThrowTarget].centerPart, (PointWork *)&caitSithThrowTargetX);
    GetActorBonePosition(caitSithThrowThrower, battleActorStates[caitSithThrowThrower].centerPart, (PointWork *)&caitSithThrowStartX);
    caitSithThrowStartTurn = battleActorStates[caitSithThrowThrower].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = caitSithThrowStartTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)caitSithThrowModelAxis, (EffectScratchWork *)caitSithThrowFacing);
    switch (caitSithThrowMotion) {
    case 0:
        task = &effectTasks[StartEffectTask((int)RunCaitSithWeaponFlight)];
    }
    task->target = 0;
}

/* WHAT IT DOES: Runs the throw of a megaphone of Cait Sith, which tumbles through the air.
 * HOW: On the first frame works out direction and speed and starts the weapon. The weapon needs
 *      20 frames to the target and gets a random spin about two axes. The hit shows with its
 *      sound on frame 21; the task ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CDBC4 ff7 RunCaitSithWeaponFlight */
void RunCaitSithWeaponFlight(void)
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
            caitSithThrowDirectionX = caitSithThrowTargetX - caitSithThrowStartX;
            caitSithThrowDirectionY = caitSithThrowTargetY - caitSithThrowStartY;
            caitSithThrowDirectionZ = caitSithThrowTargetZ - caitSithThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&caitSithThrowDirectionX, (EffectScratchWork *)&caitSithThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 20;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCaitSithThrownWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&caitSithThrowStartX;
            weapon->stepX = speed * caitSithThrowDirectionX >> 12;
            weapon->stepY = speed * caitSithThrowDirectionY >> 12;
            weapon->stepZ = speed * caitSithThrowDirectionZ >> 12;
            weapon->valueB = 102;
            weapon->valueA = 102;
            weapon->stepC = rand() % 200 + 180;
            weapon->valueC = weapon->stepC;
            weapon->stepD = rand() % 150 + 160;
            weapon->valueD = weapon->stepD;
        }
        if (task->frame == 21) {
            ShowTargetHit(caitSithThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&caitSithThrowTargetX), 225);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a megaphone of Cait Sith that tumbles in a bow to the target
 *      and on past it.
 * HOW: The height follows a sine wave of up to 700, more when the target stands to the side of
 *      the thrower; it starts again at frame 20, so the weapon begins a second bow behind the
 *      target. From frame 26 on the second form of the model is used and fades, and the task
 *      ends on frame 30. While the battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CDD99 ff7 DrawCaitSithThrownWeapon */
void DrawCaitSithThrownWeapon(void)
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
    angle = AngleBetweenVectors((ScaleWork *)caitSithThrowFacing, (ScaleWork *)&caitSithThrowDirectionX, (EffectScratchWork *)theAxis);
    heightFactorKept = angle / 190 + 1;
    theHeight = (PsxSin(weaponUsed->valueA) * -700 >> 12) * heightFactorKept;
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
    request->model = GetDrawingOfSet(caitSithThrowModel, caitSithThrowModelSet);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weaponUsed->frame >= 26) {
        request->flags |= 8;
        request->model = GetDrawingOfSet(caitSithThrowModel + 13, caitSithThrowModelSet);
        request->fade = (weaponUsed->frame - 26) * 0x400;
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
        if (weaponUsed->frame == 20) {
            weaponUsed->valueA = 0;
        }
        weaponUsed->valueC += weaponUsed->stepC;
        weaponUsed->valueD += weaponUsed->stepD;
        weaponUsed->frame++;
    }
}
