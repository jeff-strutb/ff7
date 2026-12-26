#include "game.h"

/* WHAT IT DOES: Loads the models of Cid's weapons for the throw command.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 28 models of the folder item/wp_si with keep kind 0: each of the 14 weapons twice,
 *      the second time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the weapons is loaded. */
/* @implements 0x004CFE20 ff7 LoadCidWeaponModels */
void LoadCidWeaponModels(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !cidThrowModelSet) {
        myDrawingCount = 28;
        drawings = cidThrowModelFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("item/wp_si", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&cidThrowModelSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of throwing the Spear.
 * HOW: Chooses model 0 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFEB0 ff7 StartSpearThrow */
void StartSpearThrow(int targets, int thrower)
{
    cidThrowModel = 0;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Slash Lance.
 * HOW: Chooses model 1 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFED9 ff7 StartSlashLanceThrow */
void StartSlashLanceThrow(int targets, int thrower)
{
    cidThrowModel = 1;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Trident.
 * HOW: Chooses model 2 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFF02 ff7 StartTridentThrow */
void StartTridentThrow(int targets, int thrower)
{
    cidThrowModel = 2;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Mast Ax.
 * HOW: Chooses model 3 and the straight flight, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFF2B ff7 StartMastAxThrow */
void StartMastAxThrow(int targets, int thrower)
{
    cidThrowModel = 3;
    cidThrowMotion = 1;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Partisan.
 * HOW: Chooses model 4 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFF54 ff7 StartPartisanThrow */
void StartPartisanThrow(int targets, int thrower)
{
    cidThrowModel = 4;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Viper Halberd.
 * HOW: Chooses model 5 and the straight flight, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFF7D ff7 StartViperHalberdThrow */
void StartViperHalberdThrow(int targets, int thrower)
{
    cidThrowModel = 5;
    cidThrowMotion = 1;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Javelin.
 * HOW: Chooses model 6 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFFA6 ff7 StartJavelinThrow */
void StartJavelinThrow(int targets, int thrower)
{
    cidThrowModel = 6;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Grow Lance.
 * HOW: Chooses model 7 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFFCF ff7 StartGrowLanceThrow */
void StartGrowLanceThrow(int targets, int thrower)
{
    cidThrowModel = 7;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Mop.
 * HOW: Chooses model 8 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004CFFF8 ff7 StartMopThrow */
void StartMopThrow(int targets, int thrower)
{
    cidThrowModel = 8;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Dragoon Lance.
 * HOW: Chooses model 9 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D0021 ff7 StartDragoonLanceThrow */
void StartDragoonLanceThrow(int targets, int thrower)
{
    cidThrowModel = 9;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Scimitar.
 * HOW: Chooses model 10 and the straight flight, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D004A ff7 StartScimitarThrow */
void StartScimitarThrow(int targets, int thrower)
{
    cidThrowModel = 10;
    cidThrowMotion = 1;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Flayer.
 * HOW: Chooses model 11 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D0073 ff7 StartFlayerThrow */
void StartFlayerThrow(int targets, int thrower)
{
    cidThrowModel = 11;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Spirit Lance.
 * HOW: Chooses model 12 and the flight with a trail of light, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D009C ff7 StartSpiritLanceThrow */
void StartSpiritLanceThrow(int targets, int thrower)
{
    cidThrowModel = 12;
    cidThrowMotion = 2;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the effect of throwing the Venus Gospel.
 * HOW: Chooses model 13 and the flight in a bow, then starts the throw.
 * Entry: the mask of the targets and the actor that throws.
 * Exit: nothing. */
/* @implements 0x004D00C5 ff7 StartVenusGospelThrow */
void StartVenusGospelThrow(int targets, int thrower)
{
    cidThrowModel = 13;
    cidThrowMotion = 0;
    StartCidWeaponThrow(targets, thrower);
}

/* WHAT IT DOES: Starts the throw of one of Cid's weapons at the targets.
 * HOW: Starts the task that changes the packet buffer of the effects each frame, loads the
 *      models if needed, takes the lowest slot of the mask as the target and starts the task
 *      that begins the flight.
 * Entry: the mask of the targets and the actor that throws; model and motion are set already.
 * Exit: nothing. */
/* @implements 0x004D00EE ff7 StartCidWeaponThrow */
void StartCidWeaponThrow(int targets, int thrower)
{
    int found;
    int slot;

    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    effectPacketPointer = (PsxTexturedPacket *)GetPrimitiveBuffer();
    LoadCidWeaponModels();
    cidThrowTargetMask = targets;
    slot = 0;
    for (found = 0; slot < 10; slot++) {
        if (targets & 1 << slot) {
            found++;
            if (found == 1) {
                cidThrowTarget = slot;
            }
        }
    }
    cidThrowThrower = thrower;
    StartEffectTask((int)BeginCidWeaponFlight);
}

/* WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the
 *      task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is
 *      kept beside its place and gives the direction it faces. Motion 0 is the flight in a bow,
 *      motion 1 the straight one, motion 2 the one with a trail. The two trails are emptied at
 *      the end. Runs once.
 * Entry: none; reads the throw that is starting.
 * Exit: nothing. */
/* @implements 0x004D018E ff7 BeginCidWeaponFlight */
void BeginCidWeaponFlight(void)
{
    int turnMatrix[8];
    EffectTask *task;
    s16 thisTurn[2];
    s16 turnZ;

    task = &effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(cidThrowTarget, battleActorStates[cidThrowTarget].centerPart, (PointWork *)&cidThrowTargetX);
    GetActorBonePosition(cidThrowThrower, battleActorStates[cidThrowThrower].centerPart, (PointWork *)&cidThrowStartX);
    cidThrowStartTurn = battleActorStates[cidThrowThrower].turnY;
    thisTurn[0] = 0;
    thisTurn[1] = cidThrowStartTurn;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)turnMatrix);
    PsxApplyMatrixLV((PsxMatrix *)turnMatrix, (EffectScratchWork *)cidThrowModelAxis, (EffectScratchWork *)cidThrowFacing);
    switch (cidThrowMotion) {
    case 0:
        task = &effectTasks[StartEffectTask((int)RunCidArcFlight)];
        break;
    case 1:
        task = &effectTasks[StartEffectTask((int)RunCidStraightFlight)];
        break;
    case 2:
        task = &effectTasks[StartEffectTask((int)RunSpiritLanceFlight)];
    }
    task->target = 0;
    ClearSpiritLanceTrails();
}

/* WHAT IT DOES: Empties the two trails of light behind the Spirit Lance.
 * HOW: Sets the three counters and the 24 pointers of both rings to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x004D02DA ff7 ClearSpiritLanceTrails */
void ClearSpiritLanceTrails(void)
{
    int unused;
    int slot;
    int trail;

    for (trail = 0; trail < 2; trail++) {
        spiritLanceTrailRings[trail].pointCount = 0;
        spiritLanceTrailRings[trail].oldestSlot = 0;
        spiritLanceTrailRings[trail].nextSlot = 0;
        for (slot = 0; slot < 24; slot++) {
            *(int *)((char *)spiritLanceTrailRings + trail * 108 + slot * 4 + 12) = 0;
        }
    }
}

/* WHAT IT DOES: Runs the throw of a spear of Cid that flies in a bow and stays in the target.
 * HOW: On the first frame works out direction and speed and starts the weapon. The spear needs
 *      10 frames to the target. The hit shows with its sound on frame 11; the task ends on
 *      frame 30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D035C ff7 RunCidArcFlight */
void RunCidArcFlight(void)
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
            cidThrowDirectionX = cidThrowTargetX - cidThrowStartX;
            cidThrowDirectionY = cidThrowTargetY - cidThrowStartY;
            cidThrowDirectionZ = cidThrowTargetZ - cidThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&cidThrowDirectionX, (EffectScratchWork *)&cidThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 10;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCidArcWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&cidThrowStartX;
            weapon->stepX = speed * cidThrowDirectionX >> 12;
            weapon->stepY = speed * cidThrowDirectionY >> 12;
            weapon->stepZ = speed * cidThrowDirectionZ >> 12;
            weapon->valueB = 204;
            weapon->valueA = 204;
            cidThrowLastX = weapon->x - weapon->stepX;
            cidThrowLastY = weapon->y - weapon->stepY;
            cidThrowLastZ = weapon->z - weapon->stepZ;
        }
        if (task->frame == 11) {
            ShowTargetHit(cidThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&cidThrowTargetX), 342);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a spear of Cid that flies in a bow and stays in the target.
 * HOW: For 10 frames the spear moves and its height follows half a sine wave of up to 300, more
 *      when the target stands to the side of the thrower. It is turned along the way it went
 *      since the last frame and drawn 420 units back along its own length. From frame 22 on the
 *      second form of the model is used and fades, and the task ends on frame 30. While the
 *      battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D0526 ff7 DrawCidArcWeapon */
void DrawCidArcWeapon(void)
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
    oneAngle = AngleBetweenVectors((ScaleWork *)cidThrowFacing, (ScaleWork *)&cidThrowDirectionX, (EffectScratchWork *)axis);
    heightFactor = oneAngle / 190 + 1;
    thisHeight = (PsxSin(weaponUsed->valueA) * -300 >> 12) * heightFactor;
    angles[0] = 0;
    angles[1] = 0;
    oneTurnZ = 0;
    PsxRotMatrix((EffectScratchVector *)angles, (PsxTurnMatrix *)myMatrix);
    *(int *)((char *)matrixPlaceKept + 2) = weaponUsed->x;
    *(int *)((char *)matrixPlaceKept + 6) = weaponUsed->y + thisHeight;
    *(int *)((char *)matrixPlaceZ + 2) = weaponUsed->z;
    myOffsetX = *(int *)((char *)matrixPlaceKept + 2) - cidThrowLastX;
    offsetY = *(int *)((char *)matrixPlaceKept + 6) - cidThrowLastY;
    offsetZ = *(int *)((char *)matrixPlaceZ + 2) - cidThrowLastZ;
    PsxVectorNormal((EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    oneAngle = AngleBetweenVectors((ScaleWork *)cidThrowModelAxis, (ScaleWork *)&myOffsetX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(oneAngle, (PsxMatrix *)aimMatrixKept, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)aimMatrixKept, (PsxMatrixNode *)myMatrix);
    if (!battlePaused && weaponUsed->frame < 10) {
        cidThrowLastX = *(s16 *)((char *)matrixPlaceKept + 2);
        cidThrowLastY = *(s16 *)((char *)matrixPlaceKept + 6);
        cidThrowLastZ = *(s16 *)((char *)matrixPlaceZ + 2);
    }
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    myOffsetX = 0;
    offsetY = 0;
    offsetZ = 420;
    PsxApplyMatrixLV((PsxMatrix *)myMatrix, (EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    *(int *)((char *)matrixPlaceKept + 2) += myOffsetX;
    *(int *)((char *)matrixPlaceKept + 6) += offsetY;
    *(int *)((char *)matrixPlaceZ + 2) += offsetZ;
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    ownModel = (ModelDrawRequest *)GetScratchpad(0);
    ownModel->model = GetDrawingOfSet(cidThrowModel, cidThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 22) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(cidThrowModel + 14, cidThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 22) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 30) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (weaponUsed->frame < 10) {
            weaponUsed->x += weaponUsed->stepX;
            weaponUsed->y += weaponUsed->stepY;
            weaponUsed->z += weaponUsed->stepZ;
            weaponUsed->valueA += weaponUsed->valueB;
        }
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Runs the throw of a weapon of Cid that flies straight and stays in the target.
 * HOW: On the first frame works out direction and speed and starts the weapon. The weapon needs
 *      5 frames to the target. The hit shows with its sound on frame 5; the task ends on frame
 *      30. Halts while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D0856 ff7 RunCidStraightFlight */
void RunCidStraightFlight(void)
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
            cidThrowDirectionX = cidThrowTargetX - cidThrowStartX;
            cidThrowDirectionY = cidThrowTargetY - cidThrowStartY;
            cidThrowDirectionZ = cidThrowTargetZ - cidThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&cidThrowDirectionX, (EffectScratchWork *)&cidThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) / 5;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawCidStraightWeapon)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&cidThrowStartX;
            weapon->stepX = speed * cidThrowDirectionX >> 12;
            weapon->stepY = speed * cidThrowDirectionY >> 12;
            weapon->stepZ = speed * cidThrowDirectionZ >> 12;
        }
        if (task->frame == 5) {
            ShowTargetHit(cidThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&cidThrowTargetX), 342);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Moves and draws a weapon of Cid that flies straight to the target and stays
 *      there.
 * HOW: Moves for 5 frames only. The model is turned by the smallest turn that brings its axis
 *      onto the direction of the flight. It is drawn 420 units back along its own length. From
 *      frame 22 on the second form of the model is used and fades, and the task ends on frame
 *      30. While the battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D09CA ff7 DrawCidStraightWeapon */
void DrawCidStraightWeapon(void)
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
    angle = AngleBetweenVectors((ScaleWork *)cidThrowModelAxis, (ScaleWork *)&cidThrowDirectionX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)aimMatrixKept, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)aimMatrixKept, (PsxMatrixNode *)myMatrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    myOffsetX = 0;
    offsetY = 0;
    offsetZ = 420;
    PsxApplyMatrixLV((PsxMatrix *)myMatrix, (EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    *(int *)((char *)matrixPlaceKept + 2) += myOffsetX;
    *(int *)((char *)matrixPlaceKept + 6) += offsetY;
    *(int *)((char *)matrixPlaceZ + 2) += offsetZ;
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    ownModel = (ModelDrawRequest *)GetScratchpad(0);
    ownModel->model = GetDrawingOfSet(cidThrowModel, cidThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 22) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(cidThrowModel + 14, cidThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 22) * 512;
    }
    PsxSetFarColour(0, 0, 0);
    effectPacketPointer = DrawEffectModel(ownModel, battleOrderingTable + 112, 12, effectPacketPointer);
    if (weaponUsed->frame >= 30) {
        weaponUsed->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (weaponUsed->frame < 5) {
            weaponUsed->x += weaponUsed->stepX;
            weaponUsed->y += weaponUsed->stepY;
            weaponUsed->z += weaponUsed->stepZ;
        }
        weaponUsed->frame++;
    }
}

/* WHAT IT DOES: Runs the throw of the Spirit Lance, which goes through the target with two
 *      bands of light behind it.
 * HOW: On the first frame works out direction and speed and starts the weapon. The lance covers
 *      three sevenths of the way in a frame and does not stop. Starts two trails that lie on
 *      opposite sides of the lance, half a circle apart, and sets their colours, turn and
 *      width. The hit shows with its sound on frame 6; the task ends on frame 30. Halts while
 *      the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D0C25 ff7 RunSpiritLanceFlight */
void RunSpiritLanceFlight(void)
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
            cidThrowDirectionX = cidThrowTargetX - cidThrowStartX;
            cidThrowDirectionY = cidThrowTargetY - cidThrowStartY;
            cidThrowDirectionZ = cidThrowTargetZ - cidThrowStartZ;
            thisDistance = PsxVectorNormal((EffectScratchWork *)&cidThrowDirectionX, (EffectScratchWork *)&cidThrowDirectionX);
            speed = PsxSquareRoot0(thisDistance) * 3 / 7;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSpiritLance)];
            *(Block8 *)((char *)weapon + 4) = *(Block8 *)&cidThrowStartX;
            weapon->stepX = speed * cidThrowDirectionX >> 12;
            weapon->stepY = speed * cidThrowDirectionY >> 12;
            weapon->stepZ = speed * cidThrowDirectionZ >> 12;
            *(Block8 *)&spiritLancePlace = *(Block8 *)((char *)weapon + 4);
            cidThrowLastX = weapon->x - weapon->stepX;
            cidThrowLastY = weapon->y - weapon->stepY;
            cidThrowLastZ = weapon->z - weapon->stepZ;
            speed = 0;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSpiritLanceTrail)];
            weapon->target = speed;
            spiritLanceTrailLooks[speed].brightRed = 128;
            spiritLanceTrailLooks[speed].brightGreen = 128;
            spiritLanceTrailLooks[speed].brightBlue = 128;
            spiritLanceTrailLooks[speed].darkRed = 4;
            spiritLanceTrailLooks[speed].darkGreen = 4;
            spiritLanceTrailLooks[speed].darkBlue = 4;
            spiritLanceTrailLooks[speed].startRoll = 0;
            spiritLanceTrailLooks[speed].rollStep = -300;
            spiritLanceTrailLooks[speed].sectionRoll = 96;
            spiritLanceTrailLooks[speed].startOffset = 0;
            spiritLanceTrailLooks[speed].sectionOffset = -32;
            spiritLanceTrailLooks[speed].startWidth = 8;
            spiritLanceTrailLooks[speed].sectionWidth = 8;
            spiritLanceTrailLooks[speed].backShift = -400;
            speed = 1;
            weapon = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawSpiritLanceTrail)];
            weapon->target = speed;
            spiritLanceTrailLooks[speed].brightRed = 128;
            spiritLanceTrailLooks[speed].brightGreen = 128;
            spiritLanceTrailLooks[speed].brightBlue = 128;
            spiritLanceTrailLooks[speed].darkRed = 4;
            spiritLanceTrailLooks[speed].darkGreen = 4;
            spiritLanceTrailLooks[speed].darkBlue = 4;
            spiritLanceTrailLooks[speed].startRoll = 0x800;
            spiritLanceTrailLooks[speed].rollStep = -300;
            spiritLanceTrailLooks[speed].sectionRoll = 96;
            spiritLanceTrailLooks[speed].startOffset = 0;
            spiritLanceTrailLooks[speed].sectionOffset = -32;
            spiritLanceTrailLooks[speed].startWidth = 8;
            spiritLanceTrailLooks[speed].sectionWidth = 8;
            spiritLanceTrailLooks[speed].backShift = -400;
        }
        if (task->frame == 6) {
            ShowTargetHit(cidThrowTarget);
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&cidThrowTargetX), 342);
        }
        if (task->frame >= 30) {
            task->state = 0xffff;
        }
        task->frame++;
    }
}

/* WHAT IT DOES: Draws one of the two bands of light that wind around the way of the Spirit
 *      Lance.
 * HOW: Each frame puts four points between the last place of the lance and its present one into
 *      the ring of the trail. Then it goes from the newest point back to the oldest and joins
 *      their neighbours with pieces of a band. Each piece sits at a distance from the way and
 *      is turned about it; distance, turn and width change from piece to piece, so the band
 *      winds and widens. It is moved back along the flight by a fixed length. After frame 12
 *      the trail loses two points a frame; the task ends when fewer than two are left, or on
 *      frame 30.
 * Entry: none; reads the running effect task, whose target field is the number of the trail.
 * Exit: nothing. */
/* @implements 0x004D0FEB ff7 DrawSpiritLanceTrail */
void DrawSpiritLanceTrail(void)
{
    EffectTask *trailTask;
    int sectionCount;
    int *oneRing;
    int backShift;
    int unusedHere;
    int thisSection;
    SpiritLanceTrailPoint *pointStore;
    int myNextSlot;
    RibbonWork *work;
    int slot;
    PsxShortVector *thePoint;
    int roll;
    SpiritLanceTrailLook *settings;

    trailTask = &effectTasks[currentEffectTask];
    work = (RibbonWork *)GetScratchpad(0);
    oneRing = (int *)(trailTask->target * 108 + (int)&spiritLanceTrailRings[0].nextSlot);
    settings = (SpiritLanceTrailLook *)&spiritLanceTrailLooks[trailTask->target];
    pointStore = (SpiritLanceTrailPoint *)(trailTask->target * 192 + (int)spiritLanceTrailPoints);
    if (!battlePaused) {
        *(Block8 *)((char *)work + 16) = *(Block8 *)&spiritLancePlace;
        *(Block8 *)((char *)work + 24) = *(Block8 *)&cidThrowLastX;
        work->corner2X = work->corner0X + work->corner1X >> 1;
        work->corner2Y = work->corner0Y + work->corner1Y >> 1;
        work->corner2Z = work->corner0Z + work->corner1Z >> 1;
        pointStore[*oneRing].x = work->corner2X + work->corner1X >> 1;
        pointStore[*oneRing].y = work->corner2Y + work->corner1Y >> 1;
        pointStore[*oneRing].z = work->corner2Z + work->corner1Z >> 1;
        AddSpiritLanceTrailPoint(oneRing, (PsxShortVector *)((int)pointStore + *oneRing * 8));
        *(Block8 *)((char *)pointStore + *oneRing * 8) = *(Block8 *)((char *)work + 32);
        AddSpiritLanceTrailPoint(oneRing, (PsxShortVector *)((int)pointStore + *oneRing * 8));
        pointStore[*oneRing].x = work->corner2X + work->corner0X >> 1;
        pointStore[*oneRing].y = work->corner2Y + work->corner0Y >> 1;
        pointStore[*oneRing].z = work->corner2Z + work->corner0Z >> 1;
        AddSpiritLanceTrailPoint(oneRing, (PsxShortVector *)((int)pointStore + *oneRing * 8));
        *(Block8 *)((char *)pointStore + *oneRing * 8) = *(Block8 *)((char *)work + 16);
        AddSpiritLanceTrailPoint(oneRing, (PsxShortVector *)((int)pointStore + *oneRing * 8));
    }
    slot = AngleBetweenVectors((ScaleWork *)cidThrowModelAxis, (ScaleWork *)&cidThrowDirectionX, (EffectScratchWork *)((int)work + 196));
    BuildAxisAngleMatrix(slot, (PsxMatrix *)((int)work + 120), (EffectScratchWork *)((int)work + 196));
    PsxApplyMatrixLV((PsxMatrix *)((int)work + 120), (EffectScratchWork *)cidThrowModelAxis, (EffectScratchWork *)((int)work + 180));
    PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
    UpdateGteMatrices();
    PsxSetFarColour(settings->brightRed, settings->brightGreen, settings->brightBlue);
    work->edgeColour = settings->darkColour;
    work->darkColour = work->edgeColour;
    roll = settings->startRoll + trailTask->frame * settings->rollStep;
    work->previousDepth = settings->startOffset;
    work->sectionColour = settings->startWidth;
    backShift = settings->backShift;
    sectionCount = oneRing[2] - 1;
    slot = *oneRing - 1;
    if (slot < 0) {
        slot = 23;
    }
    *(Block8 *)((char *)work + 48) = *(Block8 *)oneRing[slot + 3];
    work->startX += -backShift * work->alongA >> 12;
    work->startY += -backShift * work->alongY >> 12;
    work->startZ += -backShift * work->alongB >> 12;
    ProjectSpiritLanceTrailEdge(work, (EffectScratchVector *)((int)work + 48), (EffectScratchVector *)((int)work + 48));
    for (thisSection = 1; thisSection <= sectionCount; slot--, thisSection++) {
        if (slot < 0) {
            slot = 23;
        }
        myNextSlot = slot - 1;
        if (myNextSlot < 0) {
            myNextSlot = 23;
        }
        roll += settings->sectionRoll;
        work->startX = 0;
        work->startY = work->previousDepth;
        work->startZ = backShift;
        work->rollAngle = roll - work->sectionColour;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)work + 112), (PsxMatrix *)((int)work + 150));
        PsxApplyMatrixSV((PsxMatrix *)((int)work + 150), (EffectScratchVector *)((int)work + 48), (PointWork *)((int)work + 56));
        PsxApplyMatrixSV((PsxMatrix *)((int)work + 120), (EffectScratchVector *)((int)work + 56), (PointWork *)((int)work + 56));
        work->rollAngle = roll + work->sectionColour;
        PsxRotMatrixYXZ((EffectScratchVector *)((int)work + 112), (PsxMatrix *)((int)work + 150));
        PsxApplyMatrixSV((PsxMatrix *)((int)work + 150), (EffectScratchVector *)((int)work + 48), (PointWork *)((int)work + 48));
        PsxApplyMatrixSV((PsxMatrix *)((int)work + 120), (EffectScratchVector *)((int)work + 48), (PointWork *)((int)work + 48));
        work->previousDepth += settings->sectionOffset;
        work->sectionColour += settings->sectionWidth;
        thePoint = (PsxShortVector *)oneRing[myNextSlot + 3];
        work->startX += thePoint->x;
        work->startY += thePoint->y;
        work->startZ += thePoint->z;
        work->endX += thePoint->x;
        work->endY += thePoint->y;
        work->endZ += thePoint->z;
        work->lastEdgeScreenA = work->edgeScreenA;
        work->lastEdgeScreenB = work->edgeScreenB;
        work->lastEdgeDepth = work->depth;
        work->lastEdgeColour = work->edgeColour;
        PsxSetRotMatrix((PsxTurnMatrix *)battleCameraMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)battleCameraMatrix);
        UpdateGteMatrices();
        ProjectSpiritLanceTrailEdge(work, (EffectScratchVector *)((int)work + 48), (EffectScratchVector *)((int)work + 56));
        DrawSpiritLanceTrailSection(work, sectionCount - thisSection, sectionCount);
    }
    if (trailTask->frame >= 30) {
        trailTask->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        if (trailTask->frame > 12) {
            oneRing[2] -= 2;
        }
        if (oneRing[2] < 2) {
            trailTask->state = 0xffff;
        }
        trailTask->frame++;
    }
}

/* WHAT IT DOES: Draws one piece of the band behind the Spirit Lance as a shaded face with four
 *      corners.
 * HOW: The colour goes from the dark one at the end of the trail to the bright far colour at
 *      the lance; the two corners shared with the piece before keep the colour of that piece.
 *      The face is added to the picture behind it. Pieces behind the camera are left out.
 * Entry: the ribbon with its screen points, the pieces still to come and the number of all
 *        pieces.
 * Exit: the packet pointer is where it was, for the face is handed on at once. */
/* @implements 0x004D169A ff7 DrawSpiritLanceTrailSection */
void DrawSpiritLanceTrailSection(RibbonWork *ribbon, int sectionsLeft, int sectionCount)
{
    int theDepth;
    int notUsed;
    int brightness;
    PsxShadedQuad *face;
    int lastColourWord;
    int colourHere;

    brightness = 0x1000 / sectionCount * sectionsLeft;
    PsxDpqColour((ColourBytes *)((int)ribbon + 84), brightness, (ColourBytes *)((int)ribbon + 88));
    colourHere = ribbon->edgeColour;
    lastColourWord = ribbon->lastEdgeColour;
    face = (PsxShadedQuad *)effectPacketPointer;
    theDepth = ribbon->lastEdgeDepth + ribbon->depth >> 1 >> 2;
    if (theDepth > 0) {
        face->point0 = ribbon->edgeScreenA;
        face->point1 = ribbon->edgeScreenB;
        face->point2 = ribbon->lastEdgeScreenA;
        face->point3 = ribbon->lastEdgeScreenB;
        face->colour0 = colourHere;
        face->colour1 = colourHere;
        face->colour2 = lastColourWord;
        face->colour3 = lastColourWord;
        face->tag = face->tag & 0xffffff | 0x8000000;
        *(u8 *)((char *)face + 7) = 58;
        DrawPsxPrimitive((PsxPacket *)face);
    }
    effectPacketPointer = (PsxTexturedPacket *)face;
}

/* WHAT IT DOES: Finds where the two edge points of a trail piece are on the screen.
 * HOW: Turns both points by the matrix that is set. The depth is kept from the first point
 *      only.
 * Entry: the ribbon, and the two points in the battle.
 * Exit: the two screen places and the depth of the ribbon. */
/* @implements 0x004D1788 ff7 ProjectSpiritLanceTrailEdge */
void ProjectSpiritLanceTrailEdge(RibbonWork *ribbon, EffectScratchVector *edgeA, EffectScratchVector *edgeB)
{
    ribbon->depth = PsxRotTransPers(edgeA, (EffectScratchVector *)((int)ribbon + 64), (int *)((int)ribbon + 4), (int *)((int)ribbon + 12));
    PsxRotTransPers(edgeB, (EffectScratchVector *)((int)ribbon + 68), (int *)((int)ribbon + 4), (int *)((int)ribbon + 12));
}

/* WHAT IT DOES: Puts a point into the ring of a trail.
 * HOW: The ring holds 24 pointers after its three counters: the slot written next, the oldest
 *      slot and the number of points. When the ring is full the oldest point is given up.
 * Entry: the ring, and the point; only its address is kept.
 * Exit: nothing. */
/* @implements 0x004D17D5 ff7 AddSpiritLanceTrailPoint */
void AddSpiritLanceTrailPoint(int *ring, PsxShortVector *point)
{
    int theCount;
    int oldest;
    int slot;

    slot = *ring;
    oldest = ring[1];
    theCount = ring[2];
    ring[slot + 3] = (int)point;
    slot++;
    theCount++;
    if (theCount >= 24) {
        theCount = 24;
    }
    if (slot >= 24) {
        slot = 0;
    }
    if (slot == oldest) {
        oldest++;
        theCount--;
        if (theCount < 0) {
            theCount = 0;
        }
        if (oldest >= 24) {
            oldest = 0;
        }
    }
    *ring = slot;
    ring[1] = oldest;
    ring[2] = theCount;
}

/* WHAT IT DOES: Moves and draws the Spirit Lance and notes its way for the two trails.
 * HOW: The lance keeps its speed. The model is turned by the smallest turn that brings its axis
 *      onto the direction of the flight. It is drawn 420 units back along its own length. From
 *      frame 12 on the second form of the model is used and fades slowly, and the task ends on
 *      frame 30. Each frame the present place becomes the last one before the new place is
 *      stored. While the battle is paused the weapon is drawn but does not move.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004D1880 ff7 DrawSpiritLance */
void DrawSpiritLance(void)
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
    angle = AngleBetweenVectors((ScaleWork *)cidThrowModelAxis, (ScaleWork *)&cidThrowDirectionX, (EffectScratchWork *)axis);
    BuildAxisAngleMatrix(angle, (PsxMatrix *)aimMatrixKept, (EffectScratchWork *)axis);
    PsxMulMatrix2((PsxMatrix *)aimMatrixKept, (PsxMatrixNode *)myMatrix);
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    myOffsetX = 0;
    offsetY = 0;
    offsetZ = 420;
    PsxApplyMatrixLV((PsxMatrix *)myMatrix, (EffectScratchWork *)&myOffsetX, (EffectScratchWork *)&myOffsetX);
    *(int *)((char *)matrixPlaceKept + 2) += myOffsetX;
    *(int *)((char *)matrixPlaceKept + 6) += offsetY;
    *(int *)((char *)matrixPlaceZ + 2) += offsetZ;
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    ownModel = (ModelDrawRequest *)GetScratchpad(0);
    ownModel->model = GetDrawingOfSet(cidThrowModel, cidThrowModelSet);
    ownModel->flags = 128;
    ownModel->textureScroll = 0;
    ownModel->fade = 0;
    ownModel->texturePage = 0;
    ownModel->palette = 0;
    if (weaponUsed->frame >= 12) {
        ownModel->flags |= 8;
        ownModel->model = GetDrawingOfSet(cidThrowModel + 14, cidThrowModelSet);
        ownModel->fade = (weaponUsed->frame - 12) * 227;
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
        *(int *)&cidThrowLastX = spiritLancePlace;
        *(int *)&cidThrowLastZ = spiritLancePlaceZ;
        *(Block8 *)&spiritLancePlace = *(Block8 *)((char *)weaponUsed + 4);
        weaponUsed->frame++;
    }
}
