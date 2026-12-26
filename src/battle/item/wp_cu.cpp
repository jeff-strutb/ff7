#include "game.h"

/* WHAT IT DOES: Loads the models of Cloud's weapons for the throw command.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 30 models of the folder item/wp_cu with keep kind 0: each of the 15 weapons twice,
 *      the second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the weapons is loaded. */
/* @implements 0x004D3610 ff7 LoadCloudWeaponModels */
void LoadCloudWeaponModels(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !cloudThrowModelSet) {
        myDrawingCount = 30;
        drawings = cloudThrowModelFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("item/wp_cu", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&cloudThrowModelSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of throwing the Buster Sword. The Mythril Saber uses it too,
 *      and it stands in the list for every weapon of Red XIII.
 * HOW: Chooses model 0 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D36A0 ff7 StartBusterSwordThrow */
void StartBusterSwordThrow(int targets, int thrower)
{
    cloudThrowModel = 0;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Hardedge.
 * HOW: Chooses model 1 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D36C9 ff7 StartHardedgeThrow */
void StartHardedgeThrow(int targets, int thrower)
{
    cloudThrowModel = 1;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Butterfly Edge.
 * HOW: Chooses model 2 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D36F2 ff7 StartButterflyEdgeThrow */
void StartButterflyEdgeThrow(int targets, int thrower)
{
    cloudThrowModel = 2;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Enhance Sword.
 * HOW: Chooses model 3 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D371B ff7 StartEnhanceSwordThrow */
void StartEnhanceSwordThrow(int targets, int thrower)
{
    cloudThrowModel = 3;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Organics.
 * HOW: Chooses model 4 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D3744 ff7 StartOrganicsThrow */
void StartOrganicsThrow(int targets, int thrower)
{
    cloudThrowModel = 4;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Crystal Sword.
 * HOW: Chooses model 5 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D376D ff7 StartCrystalSwordThrow */
void StartCrystalSwordThrow(int targets, int thrower)
{
    cloudThrowModel = 5;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Force Stealer.
 * HOW: Chooses model 6 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D3796 ff7 StartForceStealerThrow */
void StartForceStealerThrow(int targets, int thrower)
{
    cloudThrowModel = 6;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Rune Blade.
 * HOW: Chooses model 7 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D37BF ff7 StartRuneBladeThrow */
void StartRuneBladeThrow(int targets, int thrower)
{
    cloudThrowModel = 7;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Murasame.
 * HOW: Chooses model 8 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D37E8 ff7 StartMurasameThrow */
void StartMurasameThrow(int targets, int thrower)
{
    cloudThrowModel = 8;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Nail Bat.
 * HOW: Chooses model 9 and the only way of flying there is, straight to the target, then starts
 *      the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D3811 ff7 StartNailBatThrow */
void StartNailBatThrow(int targets, int thrower)
{
    cloudThrowModel = 9;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Yoshiyuki.
 * HOW: Chooses model 10 and the only way of flying there is, straight to the target, then
 *      starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D383A ff7 StartYoshiyukiThrow */
void StartYoshiyukiThrow(int targets, int thrower)
{
    cloudThrowModel = 10;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Apocalypse.
 * HOW: Chooses model 11 and the only way of flying there is, straight to the target, then
 *      starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D3863 ff7 StartApocalypseThrow */
void StartApocalypseThrow(int targets, int thrower)
{
    cloudThrowModel = 11;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Heaven's Cloud.
 * HOW: Chooses model 12 and the only way of flying there is, straight to the target, then
 *      starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D388C ff7 StartHeavensCloudThrow */
void StartHeavensCloudThrow(int targets, int thrower)
{
    cloudThrowModel = 12;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Ragnarok.
 * HOW: Chooses model 13 and the only way of flying there is, straight to the target, then
 *      starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D38B5 ff7 StartRagnarokThrow */
void StartRagnarokThrow(int targets, int thrower)
{
    cloudThrowModel = 13;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Ultima Weapon. It also stands in the list for
 *      every weapon of Tifa.
 * HOW: Chooses model 14 and the only way of flying there is, straight to the target, then
 *      starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D38DE ff7 StartUltimaWeaponThrow */
void StartUltimaWeaponThrow(int targets, int thrower)
{
    cloudThrowModel = 14;
    cloudThrowMotion = 0;
    StartCloudWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the throw of one of Cloud's weapons at the targets.
 * HOW: Starts the task that changes the packet buffer of the effects each frame, loads the
 *      models if needed, takes the lowest slot of the mask as the target and starts the task
 *      that begins the flight.
 * Entry: the mask of the targets and the actor that throws; model and motion are set already.
 * Exit: nothing. */
/* @implements 0x004D3907 ff7 StartCloudWeaponThrow */
void StartCloudWeaponThrow(int targets, int thrower)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadCloudWeaponModels();
    cloudThrowTargetMask = targets;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                cloudThrowTarget = slot;
            }
        }
    }
    cloudThrowThrower = thrower;
    StartEffectTask((int)BeginCloudWeaponFlight);
}

/* WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the
 *      task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is
 *      kept beside its place and gives the direction it faces. That direction is worked out and
 *      not used by these weapons. There is only motion 0. Runs once.
 * Entry: none; reads the throw that is starting.
 * Exit: nothing. */
/* @implements 0x004D39A7 ff7 BeginCloudWeaponFlight */
void BeginCloudWeaponFlight(void)
{
    int turnMatrix[8];
    EffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(cloudThrowTarget, battleActorStates[cloudThrowTarget].centerPart, (PointWork *)&cloudThrowTargetX);
    GetActorBonePosition(cloudThrowThrower, battleActorStates[cloudThrowThrower].centerPart, (PointWork *)&cloudThrowStartX);
    cloudThrowStartTurn = battleActorStates[cloudThrowThrower].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = cloudThrowStartTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)cloudThrowModelAxis, (EffectScratchWork *)cloudThrowFacing);
    switch (cloudThrowMotion) {
    case 0:
        task = &effectTasks[StartEffectTask((int)RunCloudWeaponFlight)];
    }
    task->target = 0;
}

/* WHAT IT DOES: Runs the throw of a sword of Cloud, which flies straight and stays in the
 *      target.
 * HOW: On the first frame works out direction and speed and starts the weapon. The sword needs
 *      4 frames to the target. The hit shows with its sound on frame 4; the task ends on frame
 *      30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D3AA6 ff7 RunCloudWeaponFlight */
void RunCloudWeaponFlight(void)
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
            cloudThrowDirectionX = cloudThrowTargetX - cloudThrowStartX;
            cloudThrowDirectionY = cloudThrowTargetY - cloudThrowStartY;
            cloudThrowDirectionZ = cloudThrowTargetZ - cloudThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&cloudThrowDirectionX, (EffectScratchWork *)&cloudThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 4;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCloudThrownWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&cloudThrowStartX;
            weapon->stepX = speed * cloudThrowDirectionX >> 12;
            weapon->stepY = speed * cloudThrowDirectionY >> 12;
            weapon->stepZ = speed * cloudThrowDirectionZ >> 12;
        }
        if (task->frame == 4) {
            ShowTargetHit(cloudThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&cloudThrowTargetX), 18);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a sword of Cloud that flies straight to the target and stays
 *      there.
 * HOW: Moves for 4 frames only. The model is turned by the smallest turn that brings its axis
 *      onto the direction of the flight. It is drawn 380 units back along its own length. From
 *      frame 22 on the second form of the model is used and fades, and the task ends on frame
 *      30. While the battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D3C18 ff7 DrawCloudThrownWeapon */
void DrawCloudThrownWeapon(void)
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
    angle = AngleBetweenVectors((ScaleWork *)cloudThrowModelAxis, (ScaleWork *)&cloudThrowDirectionX, (EffectScratchWork *)axis);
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
    ownModel->flags = 128;
    ownModel->model = GetDrawingOfSet(cloudThrowModel, cloudThrowModelSet);
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 22) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(cloudThrowModel + 15, cloudThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 22) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 30) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (weaponUsed->frame < 4) {
            weaponUsed->x += weaponUsed->stepX;
            weaponUsed->y += weaponUsed->stepY;
            weaponUsed->z += weaponUsed->stepZ;
        }
        weaponUsed->frame++;
    }
}
