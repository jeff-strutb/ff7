#include "game.h"

/* WHAT IT DOES: Loads the models of Yuffie's weapons for the throw command, and the coin for
 *      the command Coin.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 30 models of the folder item/wp_yu with keep kind 0: each of the 14 weapons and the
 *      coin twice, the second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the weapons is loaded. */
/* @implements 0x004CE060 ff7 LoadYuffieWeaponModels */
void LoadYuffieWeaponModels(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !yuffieThrowModelSet) {
        myDrawingCount = 30;
        drawings = yuffieThrowModelFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("item/wp_yu", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&yuffieThrowModelSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of throwing the 4-point Shuriken.
 * HOW: Chooses model 0 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE0F0 ff7 StartFourPointShurikenThrow */
void StartFourPointShurikenThrow(int targets, int thrower)
{
    yuffieThrowModel = 0;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Boomerang.
 * HOW: Chooses model 1 and the flight there and back, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE119 ff7 StartBoomerangThrow */
void StartBoomerangThrow(int targets, int thrower)
{
    yuffieThrowModel = 1;
    yuffieThrowMotion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Pinwheel.
 * HOW: Chooses model 2 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE142 ff7 StartPinwheelThrow */
void StartPinwheelThrow(int targets, int thrower)
{
    yuffieThrowModel = 2;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Razor Ring.
 * HOW: Chooses model 3 and the flight there and back, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE16B ff7 StartRazorRingThrow */
void StartRazorRingThrow(int targets, int thrower)
{
    yuffieThrowModel = 3;
    yuffieThrowMotion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Hawkeye.
 * HOW: Chooses model 4 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE194 ff7 StartHawkeyeThrow */
void StartHawkeyeThrow(int targets, int thrower)
{
    yuffieThrowModel = 4;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Crystal Cross.
 * HOW: Chooses model 5 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE1BD ff7 StartCrystalCrossThrow */
void StartCrystalCrossThrow(int targets, int thrower)
{
    yuffieThrowModel = 5;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Wind Slash.
 * HOW: Chooses model 6 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE1E6 ff7 StartWindSlashThrow */
void StartWindSlashThrow(int targets, int thrower)
{
    yuffieThrowModel = 6;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Twin Viper.
 * HOW: Chooses model 7 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE20F ff7 StartTwinViperThrow */
void StartTwinViperThrow(int targets, int thrower)
{
    yuffieThrowModel = 7;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Spiral Shuriken.
 * HOW: Chooses model 8 and the flight that comes back as seven blades, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE238 ff7 StartSpiralShurikenThrow */
void StartSpiralShurikenThrow(int targets, int thrower)
{
    yuffieThrowModel = 8;
    yuffieThrowMotion = 2;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Superball.
 * HOW: Chooses model 9 and the flight there and back, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE261 ff7 StartSuperballThrow */
void StartSuperballThrow(int targets, int thrower)
{
    yuffieThrowModel = 9;
    yuffieThrowMotion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Magic Shuriken.
 * HOW: Chooses model 10 and the flight that comes back as seven blades, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE28A ff7 StartMagicShurikenThrow */
void StartMagicShurikenThrow(int targets, int thrower)
{
    yuffieThrowModel = 10;
    yuffieThrowMotion = 2;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Rising Sun.
 * HOW: Chooses model 11 and the flight there and back, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE2B3 ff7 StartRisingSunThrow */
void StartRisingSunThrow(int targets, int thrower)
{
    yuffieThrowModel = 11;
    yuffieThrowMotion = 1;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Oritsuru.
 * HOW: Chooses model 12 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE2DC ff7 StartOritsuruThrow */
void StartOritsuruThrow(int targets, int thrower)
{
    yuffieThrowModel = 12;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Conformer.
 * HOW: Chooses model 13 and the flight through the target, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE305 ff7 StartConformerThrow */
void StartConformerThrow(int targets, int thrower)
{
    yuffieThrowModel = 13;
    yuffieThrowMotion = 0;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing money. The command Coin calls it.
 * HOW: Chooses model 14 and the flight that sprays coins over all targets, then starts the
 *      throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CE32E ff7 StartCoinThrowEffect */
void StartCoinThrowEffect(int targets, int thrower)
{
    yuffieThrowModel = 14;
    yuffieThrowMotion = 3;
    StartYuffieWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the throw of one of Yuffie's weapons at the targets.
 * HOW: Starts the task that changes the packet buffer of the effects each frame, loads the
 *      models if needed, takes the lowest slot of the mask as the target and starts the task
 *      that begins the flight. The coins use the whole mask instead.
 * Entry: the mask of the targets and the actor that throws; model and motion are set already.
 * Exit: nothing. */
/* @implements 0x004CE357 ff7 StartYuffieWeaponThrow */
void StartYuffieWeaponThrow(int targets, int thrower)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadYuffieWeaponModels();
    yuffieThrowTargetMask = targets;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                yuffieThrowTarget = slot;
            }
        }
    }
    yuffieThrowThrower = thrower;
    StartEffectTask((int)BeginYuffieWeaponFlight);
}

/* WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the
 *      task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is
 *      kept beside its place and gives the direction it faces. That direction is worked out and
 *      not used by these weapons. Motion 0 goes through the target, 1 comes back, 2 comes again
 *      as seven blades, 3 throws coins. Runs once.
 * Entry: none; reads the throw that is starting.
 * Exit: nothing. */
/* @implements 0x004CE3F7 ff7 BeginYuffieWeaponFlight */
void BeginYuffieWeaponFlight(void)
{
    int turnMatrix[8];
    EffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(yuffieThrowTarget, battleActorStates[yuffieThrowTarget].centerPart, (PointWork *)&yuffieThrowTargetX);
    GetActorBonePosition(yuffieThrowThrower, battleActorStates[yuffieThrowThrower].centerPart, (PointWork *)&yuffieThrowStartX);
    yuffieThrowStartTurn = battleActorStates[yuffieThrowThrower].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = yuffieThrowStartTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)yuffieThrowModelAxis, (EffectScratchWork *)yuffieThrowFacing);
    switch (yuffieThrowMotion) {
    case 0:
        task = &effectTasks[StartEffectTask((int)RunYuffieThroughFlight)];
        break;
    case 1:
        task = &effectTasks[StartEffectTask((int)RunYuffieReturnFlight)];
        break;
    case 2:
        task = &effectTasks[StartEffectTask((int)RunYuffieSwarmFlight)];
        break;
    case 3:
        task = &effectTasks[StartEffectTask((int)RunCoinThrow)];
    }
    task->target = 0;
}

/* WHAT IT DOES: Runs the throw of a weapon of Yuffie that flies through the target.
 * HOW: On the first frame works out direction and speed and starts the weapon. It covers a
 *      sixth of the way in a frame and spins by 700. The hit shows with its sound on frame 7;
 *      the task ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CE568 ff7 RunYuffieThroughFlight */
void RunYuffieThroughFlight(void)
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
            yuffieThrowDirectionX = yuffieThrowTargetX - yuffieThrowStartX;
            yuffieThrowDirectionY = yuffieThrowTargetY - yuffieThrowStartY;
            yuffieThrowDirectionZ = yuffieThrowTargetZ - yuffieThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&yuffieThrowDirectionX, (EffectScratchWork *)&yuffieThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) * 2 / 12;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawYuffieThroughWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&yuffieThrowStartX;
            weapon->stepX = speed * yuffieThrowDirectionX >> 12;
            weapon->stepY = speed * yuffieThrowDirectionY >> 12;
            weapon->stepZ = speed * yuffieThrowDirectionZ >> 12;
            weapon->valueC = 0;
            weapon->stepC = 700;
        }
        if (task->frame == 7) {
            ShowTargetHit(yuffieThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&yuffieThrowTargetX), 345);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a weapon of Yuffie that flies through the target and on.
 * HOW: The weapon keeps its speed. The spin is about the weapon's own axis, with the model laid
 *      flat by a quarter turn. The model is turned by the smallest turn that brings its axis
 *      onto the direction of the flight. From frame 22 on the second form of the model is used
 *      and fades, and the task ends on frame 30. While the battle is paused the weapon is drawn
 *      but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CE6F0 ff7 DrawYuffieThroughWeapon */
void DrawYuffieThroughWeapon(void)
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
    oneTurnZ = 0xfc00;
    PsxRotMatrixYXZ((EffectScratchVector *)turn, (PsxMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    angle = AngleBetweenVectors((ScaleWork *)yuffieThrowModelAxis, (ScaleWork *)&yuffieThrowDirectionX, (EffectScratchWork *)axis);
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
    ownModel->model = GetDrawingOfSet(yuffieThrowModel, yuffieThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 22) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(yuffieThrowModel + 15, yuffieThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 22) * 512;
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
        weaponUsed->valueC += weaponUsed->stepC;
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Runs the throw of a weapon of Yuffie that comes back.
 * HOW: On the first frame works out direction and speed and starts the weapon. It covers a
 *      quarter of the way in a frame and spins by 700. The hit shows with its sound on frame
 *      20, when the weapon passes the target on its way back; the task ends on frame 30. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CE95A ff7 RunYuffieReturnFlight */
void RunYuffieReturnFlight(void)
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
            yuffieThrowDirectionX = yuffieThrowTargetX - yuffieThrowStartX;
            yuffieThrowDirectionY = yuffieThrowTargetY - yuffieThrowStartY;
            yuffieThrowDirectionZ = yuffieThrowTargetZ - yuffieThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&yuffieThrowDirectionX, (EffectScratchWork *)&yuffieThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) * 3 / 12;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawYuffieReturnWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&yuffieThrowStartX;
            weapon->stepX = speed * yuffieThrowDirectionX >> 12;
            weapon->stepY = speed * yuffieThrowDirectionY >> 12;
            weapon->stepZ = speed * yuffieThrowDirectionZ >> 12;
            weapon->valueC = 0;
            weapon->stepC = 700;
        }
        if (task->frame == 20) {
            ShowTargetHit(yuffieThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&yuffieThrowTargetX), 345);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a weapon of Yuffie that flies out and back again.
 * HOW: Flies out for 12 frames, far behind the target, and the same way back for 12; then the
 *      task ends. The spin is about the weapon's own axis, with the model laid flat by a
 *      quarter turn. The model is turned by the smallest turn that brings its axis onto the
 *      direction of the flight. The sound of a hit is also played on frame 6. While the battle
 *      is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CEAE3 ff7 DrawYuffieReturnWeapon */
void DrawYuffieReturnWeapon(void)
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
    oneTurnZ = 0xfc00;
    PsxRotMatrixYXZ((EffectScratchVector *)turn, (PsxMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    angle = AngleBetweenVectors((ScaleWork *)yuffieThrowModelAxis, (ScaleWork *)&yuffieThrowDirectionX, (EffectScratchWork *)axis);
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
    ownModel->model = GetDrawingOfSet(yuffieThrowModel, yuffieThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 24) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (weaponUsed->frame < 12) {
            weaponUsed->x += weaponUsed->stepX;
            weaponUsed->y += weaponUsed->stepY;
            weaponUsed->z += weaponUsed->stepZ;
            weaponUsed->valueC += weaponUsed->stepC;
        } else if (weaponUsed->frame < 24) {
            weaponUsed->x -= weaponUsed->stepX;
            weaponUsed->y -= weaponUsed->stepY;
            weaponUsed->z -= weaponUsed->stepZ;
            weaponUsed->valueC += weaponUsed->stepC;
        }
        if (weaponUsed->frame == 6) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&yuffieThrowTargetX), 345);
        }
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Runs the throw of the Spiral Shuriken and the Magic Shuriken: the weapon
 *      vanishes and comes back as seven blades.
 * HOW: On the first frame starts the weapon with a speed of 300. On each of the frames 7 to 13
 *      starts one blade that ends at a random point of the target's body: it begins four steps
 *      before that point, with a random speed and spin, and lives so long that all vanish
 *      together. The hit shows with its sound on frame 26; the task ends on frame 30. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CED9A ff7 RunYuffieSwarmFlight */
void RunYuffieSwarmFlight(void)
{
    EffectTask *task;
    MovingEffectTask *weapon;
    int unused[5];
    int speed;
    int thisRadius;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            yuffieThrowDirectionX = yuffieThrowTargetX - yuffieThrowStartX;
            yuffieThrowDirectionY = yuffieThrowTargetY - yuffieThrowStartY;
            yuffieThrowDirectionZ = yuffieThrowTargetZ - yuffieThrowStartZ;
            PsxVectorNormal((EffectScratchWork *)&yuffieThrowDirectionX, (EffectScratchWork *)&yuffieThrowDirectionX);
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawYuffieSwarmWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&yuffieThrowStartX;
            weapon->stepX = yuffieThrowDirectionX * 300 >> 12;
            weapon->stepY = yuffieThrowDirectionY * 300 >> 12;
            weapon->stepZ = yuffieThrowDirectionZ * 300 >> 12;
            weapon->valueC = 0;
            weapon->stepC = 700;
        }
        if (task->frame >= 7 && task->frame <= 13) {
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawYuffieSwarmBlade)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&yuffieThrowTargetX;
            thisRadius = battleActorStates[yuffieThrowTarget].bodyRadius;
            weapon->x += rand() % (thisRadius * 2) - thisRadius;
            weapon->y += rand() % (thisRadius * 2) - thisRadius;
            weapon->z += rand() % (thisRadius * 2) - thisRadius;
            speed = rand() % 150 + 300;
            thisRadius = speed * yuffieThrowDirectionX >> 12;
            weapon->x -= thisRadius * 4;
            weapon->stepX = thisRadius;
            thisRadius = speed * yuffieThrowDirectionY >> 12;
            weapon->y -= thisRadius * 4;
            weapon->stepY = thisRadius;
            thisRadius = speed * yuffieThrowDirectionZ >> 12;
            weapon->z -= thisRadius * 4;
            weapon->stepZ = thisRadius;
            weapon->valueC = rand() % 200 + 300;
            weapon->stepC = rand() % 300 + 400;
            weapon->target = 16 - (task->frame - 13);
        }
        if (task->frame == 26) {
            ShowTargetHit(yuffieThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&yuffieThrowTargetX), 341);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws the weapon of Yuffie that vanishes after the throw.
 * HOW: The weapon spins about its own axis and keeps its speed. The model is turned by the
 *      smallest turn that brings its axis onto the direction of the flight. From frame 2 on the
 *      second form of the model is used and fades, and the task ends on frame 4. While the
 *      battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CF0CB ff7 DrawYuffieSwarmWeapon */
void DrawYuffieSwarmWeapon(void)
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
    turn[0] = weaponUsed->valueC;
    turn[1] = 0;
    oneTurnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turn, (PsxMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    angle = AngleBetweenVectors((ScaleWork *)yuffieThrowModelAxis, (ScaleWork *)&yuffieThrowDirectionX, (EffectScratchWork *)axis);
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
    ownModel->model = GetDrawingOfSet(yuffieThrowModel, yuffieThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 2) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(yuffieThrowModel + 15, yuffieThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 2) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 4) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        weaponUsed->x += weaponUsed->stepX;
        weaponUsed->y += weaponUsed->stepY;
        weaponUsed->z += weaponUsed->stepZ;
        weaponUsed->valueC += weaponUsed->stepC;
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one of the seven blades that strike the target.
 * HOW: The blade fades in while it flies for 4 frames, then sticks where it is. It fades out in
 *      the last 4 frames of its life. The model is turned by the smallest turn that brings its
 *      axis onto the direction of the flight. A sound is played on frame 4. While the battle is
 *      paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CF335 ff7 DrawYuffieSwarmBlade */
void DrawYuffieSwarmBlade(void)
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
    turn[0] = weaponUsed->valueC;
    turn[1] = 0;
    oneTurnZ = 0;
    PsxRotMatrixYXZ((EffectScratchVector *)turn, (PsxMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    angle = AngleBetweenVectors((ScaleWork *)yuffieThrowModelAxis, (ScaleWork *)&yuffieThrowDirectionX, (EffectScratchWork *)axis);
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
    ownModel->model = GetDrawingOfSet(yuffieThrowModel, yuffieThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame < 4) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(yuffieThrowModel + 15, yuffieThrowModelSet);
        ownModel->fade = 0x1000 - weaponUsed->frame * 0x400;
    } else if (weaponUsed->frame >= weaponUsed->target - 4) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(yuffieThrowModel + 15, yuffieThrowModelSet);
        ownModel->fade = (weaponUsed->frame - (weaponUsed->target - 4)) * 0x400;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= weaponUsed->target) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (weaponUsed->frame < 4) {
            weaponUsed->x += weaponUsed->stepX;
            weaponUsed->y += weaponUsed->stepY;
            weaponUsed->z += weaponUsed->stepZ;
            weaponUsed->valueC += weaponUsed->stepC;
        }
        if (weaponUsed->frame == 4) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&yuffieThrowTargetX), 345);
        }
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Runs the command Coin: sprays coins over all targets.
 * HOW: On the first frame notes the place and size of every target, the size being at most
 *      1200, and shares 24 coins among them. Then up to two coins fly on each frame to a random
 *      point of one target. The targets take turns in an order that is mixed anew for every
 *      round. When all coins are thrown nothing more is started. All targets show the hit on
 *      frame 25; the task ends on frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CF642 ff7 RunCoinThrow */
void RunCoinThrow(void)
{
    EffectTask *task;
    MovingEffectTask *coin;
    int targetRadius;
    int swapped;
    int other;
    int count;
    s16 theAim[2];
    s16 pointZ;
    int theI;

    task = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!task->frame) {
            theI = 0;
            for (count = 0; theI < 10; theI++) {
                if (yuffieThrowTargetMask & 1 << theI) {
                    coinThrowTargets[count].actor = theI;
                    GetActorBonePosition(theI, battleActorStates[theI].centerPart, (PointWork *)(count * 20 + (int)coinThrowTargetPlaces));
                    other = battleActorStates[theI].bodyRadius;
                    if (other > 0x4b0) {
                        other = 0x4b0;
                    }
                    coinThrowTargets[count].radius = other;
                    coinThrowTargets[count].coinsThrown = 0;
                    count++;
                }
            }
            coinThrowTargetCount = count;
            coinThrowStep = 1;
            coinThrowShare = 24 / count;
            PlayEffectSound(32, 64, 672);
        }
        if (coinThrowStep == 1) {
            switch (coinThrowTargetCount) {
            case 0:
                break;
            case 1:
                coinThrowOrder[0] = 0;
                break;
            case 2:
                theI = rand() % 2;
                coinThrowOrder[0] = theI;
                coinThrowOrderSecond = theI + 1 & 1;
                break;
            default:
                for (theI = 0; theI < coinThrowTargetCount; theI++) {
                    coinThrowOrder[theI] = theI;
                }
                for (theI = 0; theI < coinThrowTargetCount; theI++) {
                    count = coinThrowTargetCount - theI;
                    if (count <= 1) {
                        break;
                    }
                    other = rand() % count + theI;
                    swapped = coinThrowOrder[theI];
                    coinThrowOrder[theI] = coinThrowOrder[other];
                    coinThrowOrder[other] = swapped;
                }
            }
            coinThrowStep = 0;
            coinThrowTurn = coinThrowStep;
        }
        if (!coinThrowStep) {
            count = coinThrowOrder[coinThrowTurn];
            targetRadius = coinThrowTargets[count].radius;
            for (theI = 0; theI < 2; theI++) {
                coinThrowTargets[count].coinsThrown++;
                if (coinThrowTargets[count].coinsThrown > coinThrowShare) {
                    break;
                }
                *(Block8 *)theAim = *(Block8 *)((char *)coinThrowTargetPlaces + count * 20);
                theAim[0] += rand() % (targetRadius * 2) - targetRadius;
                theAim[1] += rand() % (targetRadius * 2) - targetRadius;
                pointZ += rand() % (targetRadius * 2) - targetRadius;
                yuffieThrowDirectionX = theAim[0] - yuffieThrowStartX;
                yuffieThrowDirectionY = theAim[1] - yuffieThrowStartY;
                yuffieThrowDirectionZ = pointZ - yuffieThrowStartZ;
                other = PsxVectorNormal((EffectScratchWork *)&yuffieThrowDirectionX, (EffectScratchWork *)&yuffieThrowDirectionX);
                swapped = PsxSquareRoot0(other) / 4;
                coin = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawThrownCoin)];
                *(Block8 *)((char *)coin + 4) = *(Block8 *)&yuffieThrowStartX;
                coin->stepX = swapped * yuffieThrowDirectionX >> 12;
                coin->stepY = swapped * yuffieThrowDirectionY >> 12;
                coin->stepZ = swapped * yuffieThrowDirectionZ >> 12;
                coin->target = 30 - task->frame;
            }
            coinThrowTurn++;
            if (coinThrowTurn >= coinThrowTargetCount) {
                theI = 0;
                for (count = 0; theI < coinThrowTargetCount; theI++) {
                    if (coinThrowTargets[theI].coinsThrown >= coinThrowShare) {
                        count++;
                    }
                }
                if (count >= coinThrowTargetCount) {
                    coinThrowStep = 2;
                } else {
                    coinThrowStep = 1;
                }
            }
        }
        if (task->frame == 25) {
            for (theI = 0; theI < 10; theI++) {
                if (yuffieThrowTargetMask & 1 << theI) {
                    ShowTargetHit(theI);
                }
            }
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one coin of the command Coin.
 * HOW: The coin flies for 4 frames and stays where it is. It is shown at eight tenths of its
 *      size and turned to the way it flies. From frame 6 on the second form of the model is
 *      used and fades, and the task ends on frame 10. While the battle is paused the weapon is
 *      drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004CFB55 ff7 DrawThrownCoin */
void DrawThrownCoin(void)
{
    int matrix[4];
    int ownMatrixPlace[2];
    int thisMatrixPlaceZ[2];
    MovingEffectTask *coin;
    int directionX;
    int directionY;
    int myDirectionZ;
    int spare;
    int angle;
    s16 turnLocal[2];
    s16 turnZ;
    int curAimMatrix[8];
    int theAxis[4];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    coin = (MovingEffectTask *)&effectTasks[currentEffectTask];
    turnLocal[0] = 0;
    turnLocal[1] = 0;
    turnZ = 0x400;
    PsxRotMatrix((EffectScratchVector *)turnLocal, (PsxTurnMatrix *)matrix);
    *(int *)((char *)ownMatrixPlace + 2) = coin->x;
    *(int *)((char *)ownMatrixPlace + 6) = coin->y;
    *(int *)((char *)thisMatrixPlaceZ + 2) = coin->z;
    directionX = coin->stepX;
    directionY = coin->stepY;
    myDirectionZ = coin->stepZ;
    PsxVectorNormal((EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    angle = AngleBetweenVectors((ScaleWork *)yuffieThrowModelAxis, (ScaleWork *)&directionX, (EffectScratchWork *)theAxis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)curAimMatrix, (EffectScratchWork *)theAxis);
    PsxMulMatrix2((PsxMatrix *)curAimMatrix, (PsxMatrixNode *)matrix);
    scaleZ = 0xccc;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)matrix, (ScaleWork *)&scaleX);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)matrix, (PsxMatrixNode *)matrix);
    PsxSetRotMatrix((PsxTurnMatrix *)matrix);
    directionX = 0;
    directionY = 0;
    myDirectionZ = 0;
    PsxApplyMatrixLV((PsxMatrix *)matrix, (EffectScratchWork *)&directionX, (EffectScratchWork *)&directionX);
    *(int *)((char *)ownMatrixPlace + 2) += directionX;
    *(int *)((char *)ownMatrixPlace + 6) += directionY;
    *(int *)((char *)thisMatrixPlaceZ + 2) += myDirectionZ;
    PsxSetTransMatrix((PsxMatrixNode *)matrix);
    request = (ModelDrawRequest *)GetScratchpad(0);
    request->model = GetDrawingOfSet(yuffieThrowModel, yuffieThrowModelSet);
    request->flags = 128;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (coin->frame >= 6) {
        request->flags |= 8;
        request->model = GetDrawingOfSet(yuffieThrowModel + 15, yuffieThrowModelSet);
        request->fade = (coin->frame - 6) * 0x400;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, effectPacketPointer);
    if (coin->frame >= 10) {
        coin->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (coin->frame < 4) {
            coin->x += coin->stepX;
            coin->y += coin->stepY;
            coin->z += coin->stepZ;
        }
        coin->frame++;
    }
}
