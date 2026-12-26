#include "game.h"

/* WHAT IT DOES: Loads the two models for machine gun fire.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the cartridge case and the gun fire from the folder MAGIC/MGUN with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x00439060 ff7 LoadMachineGunEffect */
void LoadMachineGunEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !machineGunSet) {
        myDrawingCount = 2;
        drawings = machineGunFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/MGUN", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&machineGunSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts a weak light on the ground for one frame.
 * HOW: Copies the place into a drawing task and marks it so that a quarter of the brightness is
 *      used. Nothing calls it.
 * Entry: the place.
 * Exit: nothing. */
/* @implements 0x004390F0 ff7 StartWeakGunLight */
void StartWeakGunLight(int place)
{
    s16 *light;

    light = (s16 *)(StartDrawTask((int)DrawGunLight) * 32 + (int)&drawTasks[0].state);
    *(Block8 *)((char *)light + 8) = *(Block8 *)place;
    *light = 1;
}

/* WHAT IT DOES: Draws the light that gun fire throws on the ground, for one frame.
 * HOW: A flat square of 2000 a side, a hair over the ground, below the place, with a random
 *      turn up to a quarter of a circle. It adds to the picture, and is weaker when the state
 *      of the task is not 0. The picture comes from the common sheet of the battle.
 * Entry: none; reads the running drawing task.
 * Exit: nothing. */
/* @implements 0x0043912C ff7 DrawGunLight */
void DrawGunLight(void)
{
    PsxQuadShorts *packet;
    DrawingList *theDepth;
    int viewMatrix[8];
    int gteFlags;
    OverlayTask *light;
    int perspective;

    light = &drawTasks[currentDrawTask];
    gunLightTurnY = rand() & 0x3ff;
    PsxRotMatrixYXZ((EffectScratchVector *)gunLightTurn, (PsxMatrix *)gunLightMatrix);
    gunLightX = light->valueA;
    gunLightZ = light->placeZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, gunLightMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    UpdateGteMatrices();
    SetPrimitiveSprite(11, 1, GetEffectSheetSecondBlend(1, battleResources));
    packet = machineGunPacketPointer;
    theDepth = PsxRotAverage4((QuadCorners *)gunLightCorner0, (SmokeEffectTask *)gunLightCorner1, (TrailEdge *)gunLightCorner2, (SmokeEffectTask *)gunLightCorner3, (int)&perspective, &gteFlags);
    if ((int)theDepth > 0) {
        packet->tag = 0x9000000;
        if (!light->state) {
            packet->colour = 0x2e808080;
        } else {
            packet->colour = 0x2e202020;
        }
        packet->palette = 0x78c7;
        packet->texturePage = 58;
        packet->uv0 = 0xc000;
        packet->uv1 = 0xc03f;
        packet->uv2 = 0xff00;
        packet->uv3 = 0xff3f;
        DrawPsxPrimitive((PsxPacket *)packet);
    }
    light->state = 0xffff;
}

/* WHAT IT DOES: Lets an actor fire a machine gun for some frames.
 * HOW: Takes the packet memory, loads the models if needed and keeps the values in a drawing
 *      task.
 * Entry: the target, which is only passed on; the actor; the body part with the gun, or -1 for
 *        the weapon in its hand; the distance of the fire from it; the frames before the first
 *        shot; the number of frames, with 0x80 added when no cases are to fly.
 * Exit: nothing. */
/* @implements 0x0043927D ff7 StartMachineGun */
void StartMachineGun(int target, int shooter, int gunPart, int fireDistance, int delay, int frameCount)
{
    OverlayTask *gun;

    machineGunPacketPointer = (PsxQuadShorts *)psxPacketBuffer;
    LoadMachineGunEffect();
    gun = &drawTasks[StartDrawTask((int)RunMachineGun)];
    gun->framesLeft = target;
    gun->actor = shooter;
    gun->followUp = gunPart;
    gun->pictureIndex = fireDistance;
    gun->valueA = delay;
    gun->eventNumber = frameCount;
}

/* WHAT IT DOES: Fires a machine gun: gun fire every second frame, and a cartridge case with a
 *      puff of dust.
 * HOW: Waits for the delay, then works on the frames that use the first drawing buffer. The
 *      case starts at the gun and is thrown to one side and up, turned with the actor, at a
 *      random speed. The task ends when the frames are over. It halts while the battle is
 *      paused.
 * Entry: none; reads the running drawing task.
 * Exit: nothing. */
/* @implements 0x004392EF ff7 RunMachineGun */
void RunMachineGun(void)
{
    int matrix[8];
    GunShotTask *part;
    s16 theSpeed[2];
    s16 speedZ;
    OverlayTask *gunNow;
    int theAge;

    gunNow = &drawTasks[currentDrawTask];
    if (battlePaused) {
    } else {
        theAge = gunNow->frame;
        if (theAge < gunNow->valueA) {
        } else {
            theAge -= gunNow->valueA;
            if (theAge < (gunNow->eventNumber & ~0x80)) {
                if (!drawBufferIndex) {
                    part = (GunShotTask *)&drawTasks[StartDrawTask((int)DrawGunFire)];
                    part->shooter = gunNow->actor;
                    part->target = gunNow->framesLeft;
                    part->gunPart = gunNow->followUp;
                    part->fireDistance = gunNow->pictureIndex;
                    if (!(gunNow->eventNumber & 0x80)) {
                        part = (GunShotTask *)&drawTasks[StartDrawTask((int)DrawCartridgeCase)];
                        if (gunNow->followUp != -1) {
                            GetActorBonePosition(gunNow->actor, gunNow->followUp, (PointWork *)((int)part + 8));
                        } else {
                            ViewMatrixToWorldPos((PsxTurnMatrix *)(gunNow->actor * 64 + (int)actorWeaponMatrices), (PointWork *)((int)part + 8));
                        }
                        theSpeed[0] = -60 - (rand() & 0xf);
                        theSpeed[1] = (rand() & 0x1f) - 150;
                        speedZ = (rand() & 0xf) + 20;
                        PsxRotMatrixYXZ((EffectScratchVector *)(gunNow->actor * 0x1aec + (int)&battleActorStates[0].turnX), (PsxMatrix *)matrix);
                        PsxApplyMatrixSV((PsxMatrix *)matrix, (EffectScratchVector *)theSpeed, (PointWork *)((int)part + 16));
                        part->shooter = gunNow->actor;
                        part->state = 0;
                        part->turnY = battleActorStates[gunNow->actor].turnY;
                        StartDustPuff((int)part + 8, 0x400, 0x800);
                    }
                }
            } else {
                gunNow->state = 0xffff;
            }
        }
        gunNow->frame++;
    }
}

/* WHAT IT DOES: Moves and draws one cartridge case that falls to the ground.
 * HOW: It falls faster by 30 a frame. When it meets the ground it springs up with a quarter of
 *      its speed and a random part, and dust rises. The second time it is gone. It stands still
 *      while the battle is paused.
 * Entry: none; reads the running drawing task: place at its z, valueA and stepX, speed at its
 *        stepZ, valueB and valueC.
 * Exit: nothing. */
/* @implements 0x00439502 ff7 DrawCartridgeCase */
void DrawCartridgeCase(void)
{
    s16 ownTurn[2];
    s16 myTurnZ;
    int myMatrix[4];
    int matrixShiftXY[2];
    int matrixShiftZ[2];
    MovingEffectTask *shell;

    shell = (MovingEffectTask *)&drawTasks[currentDrawTask];
    myTurnZ = 0;
    ownTurn[0] = myTurnZ;
    ownTurn[1] = shell->valueD;
    PsxRotMatrixYXZ((EffectScratchVector *)ownTurn, (PsxMatrix *)myMatrix);
    *(int *)((char *)matrixShiftXY + 2) = shell->z;
    *(int *)((char *)matrixShiftXY + 6) = shell->valueA;
    *(int *)((char *)matrixShiftZ + 2) = shell->stepX;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)myMatrix, (PsxMatrixNode *)myMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)myMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)myMatrix);
    cartridgeCaseRequest = GetDrawingOfSet(0, machineGunSet);
    machineGunPacketPointer = (PsxQuadShorts *)DrawEffectModel((ModelDrawRequest *)&cartridgeCaseRequest, battleOrderingTable + 112, 12, (PsxTexturedPacket *)machineGunPacketPointer);
    if (!battlePaused) {
        shell->z += shell->stepZ;
        shell->valueA += shell->valueB;
        shell->stepX += shell->valueC;
        shell->valueB += 30;
        if (shell->valueA >= 0) {
            shell->valueB = (-shell->valueB >> 2) - (rand() & 0x1f);
            shell->valueA = -shell->valueA >> 2;
            shell->stepZ = (shell->stepZ >> 2) + (rand() & 0x1f) + (-16);
            shell->valueC = (shell->valueC >> 2) + (rand() & 0x1f) + (-16);
            shell->state++;
            if (shell->state == 2) {
                shell->state = 0xffff;
            }
            StartDustPuff((int)shell + 8, 512, 0x400);
        }
    }
}

/* WHAT IT DOES: Draws the fire at the mouth of a machine gun for one frame and starts its light
 *      on the ground.
 * HOW: The matrix of the body part or of the weapon is used, and the fire is moved away from it
 *      by the distance. Its place on the screen is turned back into a place of the battle for
 *      the light. While the battle is paused it goes on drawing.
 * Entry: none; reads the running drawing task.
 * Exit: nothing. */
/* @implements 0x004396E4 ff7 DrawGunFire */
void DrawGunFire(void)
{
    int thisBoneMatrix[8];
    PsxTurnMatrix *matrix;
    OverlayTask *part;
    OverlayTask *fire;
    int theFireMatrix[4];
    int thisFireShiftXY[2];
    int fireShiftZ[2];

    fire = &drawTasks[currentDrawTask];
    if (!battlePaused && fire->frame) {
        fire->state = 0xffff;
    } else {
        gunFireShift = -fire->pictureIndex;
        if (fire->followUp != -1) {
            matrix = (PsxTurnMatrix *)thisBoneMatrix;
            GetActorBoneMatrix(fire->actor, fire->followUp, matrix);
        } else {
            matrix = (PsxTurnMatrix *)(fire->actor * 64 + (int)actorWeaponMatrices);
        }
        PsxCompMatrix((PsxMatrix *)matrix, gunFireMatrix, (PsxMatrixNode *)theFireMatrix);
        PsxSetRotMatrix((PsxTurnMatrix *)theFireMatrix);
        PsxSetTransMatrix((PsxMatrixNode *)theFireMatrix);
        gunFireRequest = GetDrawingOfSet(1, machineGunSet);
        machineGunPacketPointer = (PsxQuadShorts *)DrawEffectModel((ModelDrawRequest *)&gunFireRequest, battleOrderingTable + 112, 12, (PsxTexturedPacket *)machineGunPacketPointer);
        if (!battlePaused) {
            part = &drawTasks[StartDrawTask((int)DrawGunLight)];
            part->valueA = *(int *)((char *)thisFireShiftXY + 2) - battleCameraTransX;
            part->eventNumber = *(int *)((char *)thisFireShiftXY + 6) - battleCameraTransY;
            part->placeZ = *(int *)((char *)fireShiftZ + 2) - battleCameraTransZ;
            PsxTransposeMatrix((int)battleCameraMatrix, (PsxTurnMatrix *)theFireMatrix);
            PsxApplyMatrixSV((PsxMatrix *)theFireMatrix, (EffectScratchVector *)((int)part + 8), (PointWork *)((int)part + 8));
            part->state = 0;
            fire->frame++;
        }
    }
}

/* WHAT IT DOES: Lets an actor fire the gun on its first gun part.
 * HOW: Takes the body part and the distance of the fire from the actor's record.
 * Entry: the target, the actor, the frames before the first shot, and the number of frames with
 *        the mark for no cases.
 * Exit: nothing. */
/* @implements 0x00439877 ff7 StartFirstMachineGun */
void StartFirstMachineGun(int target, int shooter, int delay, int frameCount)
{
    StartMachineGun(target, shooter, battleActorStates[shooter].attachPart6, battleActorStates[shooter].attachDistance, delay, frameCount);
}

/* WHAT IT DOES: Lets an actor fire the gun on its second gun part.
 * HOW: Takes the body part and the distance of the fire from the actor's record.
 * Entry: the target, the actor, the frames before the first shot, and the number of frames with
 *        the mark for no cases.
 * Exit: nothing. */
/* @implements 0x004398B6 ff7 StartSecondMachineGun */
void StartSecondMachineGun(int target, int shooter, int delay, int frameCount)
{
    StartMachineGun(target, shooter, battleActorStates[shooter].attachPart7, battleActorStates[shooter].gunFireDistance7, delay, frameCount);
}

/* WHAT IT DOES: Lets an actor fire both of its guns at once.
 * HOW: Starts the first and the second gun with the same values. Nothing calls it.
 * Entry: the target, the actor, the frames before the first shot, and the number of frames with
 *        the mark for no cases.
 * Exit: nothing. */
/* @implements 0x004398F5 ff7 StartBothMachineGuns */
void StartBothMachineGuns(int target, int shooter, int delay, int frameCount)
{
    StartMachineGun(target, shooter, battleActorStates[shooter].attachPart6, battleActorStates[shooter].attachDistance, delay, frameCount);
    StartMachineGun(target, shooter, battleActorStates[shooter].attachPart7, battleActorStates[shooter].gunFireDistance7, delay, frameCount);
}
