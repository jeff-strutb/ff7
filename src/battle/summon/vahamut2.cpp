#include "game.h"

/* WHAT IT DOES: Loads the models, pictures and sounds of the summon Neo Bahamut.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 20 files of the folder SUMMON/VAHAMUT2 with keep kind 0 and then for the sounds.
 * Entry: nothing.
 * Exit: the set of the summon is loaded. */
/* @implements 0x0048C170 ff7 LoadNeoBahamutSummonFiles */
void LoadNeoBahamutSummonFiles(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !neoBahamutSet) {
        myDrawingCount = 20;
        drawings = neoBahamutFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SUMMON/VAHAMUT2", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&neoBahamutSet, (void *)resourcePart);
        LoadSoundSets(neoBahamutSounds);
    }
}

/* WHAT IT DOES: Starts the summon Neo Bahamut.
 * HOW: Sets the turns and places of the scene, of Neo Bahamut and of his breath, the matrices
 *      of the ground, the breath and the pictures that face the camera, and the packets of the
 *      sky: a rectangle over the whole view and two quads of glow. Then loads the files and
 *      starts the scene.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: 0 always. */
/* @implements 0x0048C211 ff7 StartNeoBahamutSummon */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int StartNeoBahamutSummon(int targets, int summoner)
{
    neoBahamutSceneRoll = 0;
    neoBahamutSceneYaw = neoBahamutSceneRoll;
    neoBahamutScenePitch = neoBahamutSceneYaw;
    neoBahamutSceneZ = 0;
    neoBahamutSceneY = neoBahamutSceneZ;
    neoBahamutSceneX = neoBahamutSceneY;
    neoBahamutPlaceX = 0;
    neoBahamutPlaceY = 0xd8f0;
    neoBahamutPlaceZ = 0xd8f0;
    neoBahamutBreathX = 0;
    neoBahamutBreathY = 0xfa24;
    neoBahamutBreathZ = 0xe2b4;
    neoBahamutRayDirection = 0;
    neoBahamutShadowsOff = 0;
    memset(&neoBahamutGlowPacketsB[0].blockScaleX, 0, 30);
    neoBahamutBlockScaleZ = 0x1000;
    neoBahamutBlockScaleY = neoBahamutBlockScaleZ;
    neoBahamutGlowPacketsB[0].blockScaleX = neoBahamutBlockScaleY;
    memset(&neoBahamutBreathWidthMatrix, 0, 30);
    neoBahamutBreathWidthMatrix = 0xfb00;
    neoBahamutBreathWidthY = 0x500;
    memset(&neoBahamutBillboardMatrix, 0, 30);
    memset(neoBahamutBreathDrawMatrix, 0, 30);
    memset(&neoBahamutBallVectorX, 0, 38);
    neoBahamutSkyPacket = 0x3000000;
    *(u8 *)neoBahamutSkyPackets = 0;
    *(u8 *)((char *)neoBahamutSkyPackets + 1) = 32;
    *(u8 *)((char *)neoBahamutSkyPackets + 2) = 128;
    *(u8 *)((char *)neoBahamutSkyPackets + 3) = 96;
    neoBahamutSkyPackets[0].left = battleViewX;
    neoBahamutSkyPackets[0].top = battleViewY;
    neoBahamutSkyPackets[0].width = battleViewWidth;
    neoBahamutSkyPackets[0].height = battleViewHeight;
    neoBahamutGlowPacketA = 0x8000000;
    neoBahamutGlowRedA = 0;
    neoBahamutGlowGreenA = 0;
    neoBahamutGlowBlueA = 0;
    neoBahamutGlowKindA = 58;
    neoBahamutGlowLeftA = battleViewX;
    neoBahamutGlowPacketsA[0].top0 = battleViewY;
    neoBahamutGlowPacketsA[0].red1 = 0;
    neoBahamutGlowPacketsA[0].green1 = 0;
    neoBahamutGlowPacketsA[0].blue1 = 0;
    neoBahamutGlowPacketsA[0].pad1 = 0;
    neoBahamutGlowPacketsA[0].right1 = *(int *)&battleViewX + battleViewWidth;
    neoBahamutGlowPacketsA[0].top1 = battleViewY;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 10) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 11) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 12) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 13) = 0;
    neoBahamutGlowPacketsA[0].left2 = battleViewX;
    neoBahamutGlowPacketsA[0].bottom2 = battleViewY;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 18) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 19) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 20) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 21) = 0;
    neoBahamutGlowPacketsA[0].right3 = *(int *)&battleViewX + battleViewWidth;
    neoBahamutGlowPacketsA[0].bottom3 = battleViewY;
    neoBahamutGlowPacketsA[0].nextTag = 0x8000000;
    *(u8 *)((char *)neoBahamutGlowPacketsA + 34) = 255;
    neoBahamutGlowPacketsA[0].nextGreen0 = 255;
    neoBahamutGlowBlueB = 255;
    neoBahamutGlowKindB = 58;
    neoBahamutGlowLeftB = battleViewX;
    neoBahamutGlowPacketsB[0].top0 = battleViewY;
    *(u8 *)((char *)neoBahamutGlowPacketsB + 2) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsB + 3) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsB + 4) = 255;
    *(u8 *)((char *)neoBahamutGlowPacketsB + 5) = 0;
    neoBahamutGlowPacketsB[0].right1 = *(int *)&battleViewX + battleViewWidth;
    neoBahamutGlowPacketsB[0].top1 = battleViewY;
    neoBahamutGlowPacketsB[0].red2 = 0;
    neoBahamutGlowPacketsB[0].green2 = 0;
    neoBahamutGlowPacketsB[0].blue2 = 0;
    neoBahamutGlowPacketsB[0].pad2 = 0;
    neoBahamutGlowPacketsB[0].left2 = battleViewX;
    neoBahamutGlowPacketsB[0].bottom2 = battleViewY;
    neoBahamutGlowPacketsB[0].red3 = 0;
    neoBahamutGlowPacketsB[0].green3 = 0;
    neoBahamutGlowPacketsB[0].blue3 = 0;
    neoBahamutGlowPacketsB[0].pad3 = 0;
    neoBahamutGlowPacketsB[0].right3 = *(int *)&battleViewX + battleViewWidth;
    neoBahamutGlowPacketsB[0].bottom3 = battleViewY;
    LoadNeoBahamutSummonFiles();
    SetUpNeoBahamutScene(targets, summoner);
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Puts the scene of Neo Bahamut on the place of the targets and starts its tasks.
 * HOW: The scene stands on the middle of the targets along z and is turned by half a turn when
 *      the summoner is on the far side. The breath gets a matrix of its own, tilted by 21
 *      units. Starts the task that moves Neo Bahamut, one of two camera scripts taken by
 *      chance, and the task that leads the scene. The backdrop of the stage is hidden.
 * Entry: the mask of the targets and the actor that summons.
 * Exit: nothing. */
/* @implements 0x0048C57B ff7 SetUpNeoBahamutScene */
void SetUpNeoBahamutScene(int targets, int summoner)
{
    s16 middle[2];
    s16 centreZ;

    GetTargetsCentre(neoBahamutTargets = targets, (PointWork *)middle);
    if (centreZ < battleActorStates[summoner].z) {
        neoBahamutSceneYaw = 0x800;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)&neoBahamutScenePitch, (PsxMatrix *)&neoBahamutSceneMatrix);
    neoBahamutSceneZ = centreZ;
    middle[0] = 0xffeb;
    centreZ = 0;
    middle[1] = centreZ;
    PsxRotMatrixYXZ((EffectScratchVector *)middle, (PsxMatrix *)neoBahamutBreathMatrix);
    neoBahamutBreathMatrixX = neoBahamutBreathX;
    neoBahamutBreathMatrixY = neoBahamutBreathY;
    neoBahamutBreathMatrixZ = neoBahamutBreathZ;
    StartEffectTask((int)MoveNeoBahamut);
    if (rand() & 0x100) {
        StartNeoBahamutCameraScript((int)neoBahamutCameraScriptA, (int)&neoBahamutSceneMatrix, summoner);
    } else {
        StartNeoBahamutCameraScript((int)neoBahamutCameraScriptB, (int)&neoBahamutSceneMatrix, summoner);
    }
    StartEffectTask((int)RunNeoBahamutSummon);
    stageHideFlags |= 8;
}

/* WHAT IT DOES: Starts the task that leads the camera through the summon Neo Bahamut.
 * HOW: Gives the new task its script, the matrix of the scene and the actor that is used when
 *      the script names none.
 * Entry: the script, the matrix its places are turned by, and the actor.
 * Exit: nothing. */
/* @implements 0x0048C68D ff7 StartNeoBahamutCameraScript */
void StartNeoBahamutCameraScript(int scriptArg, int sceneMatrix, int summoner)
{
    ScriptedEffectTask *cameraTask;

    cameraTask = (ScriptedEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutCameraScript)];
    cameraTask->script = (s16 *)scriptArg;
    cameraTask->parentMatrix = (PsxTurnMatrix *)sceneMatrix;
    cameraTask->actorOrPage = summoner;
}

/* WHAT IT DOES: Leads the camera through the summon Neo Bahamut: moves its eye and the point it
 *      looks at as a script tells.
 * HOW: Eye and point looked at are two tracks, each with a command and the frames it still
 *      lasts. When one of them has run out, commands are read until both are busy again; bit
 *      0x40 of a command means the eye. 0 waits, 1 sets a place, 2 moves in a straight line, 3
 *      moves and lets the distance to the other track change evenly, 4 moves with a steady
 *      acceleration, 5 moves with a softened start or end, 6 ties the track to an actor or one
 *      of its bones, 7 unties it, 8 sets the distance of the projection, 9 leaves the camera
 *      alone for a time. Any other command ends the task. Then both tracks go one step on, and
 *      the places are turned by the scene's matrix and given to the camera. Without a matrix
 *      they are copied as they are. While the battle is paused nothing moves, but the camera is
 *      still set.
 * Entry: none; reads the running effect task. Its field for the texture page holds the actor
 *        that is used when command 6 gives actor 0.
 * Exit: the eye of the camera and the point it looks at are set. */
/* @implements 0x0048C6CD ff7 RunNeoBahamutCameraScript */
void RunNeoBahamutCameraScript(void)
{
    s16 opcode;
    int curUnused[66];
    PsxShortVector *targetPoint;
    int notUsed;
    EffectScratchVector *vectorHeld;
    int track;
    int projectionFlags;
    ScriptedEffectTask *cameraTask;
    EffectScratchWork *rotated;
    int eased;

    cameraTask = (ScriptedEffectTask *)&effectTasks[currentEffectTask];
    vectorHeld = (EffectScratchVector *)GetScratchpad(0);
    targetPoint = (PsxShortVector *)((int)vectorHeld + 8);
    rotated = (EffectScratchWork *)((int)targetPoint + 8);
    if (!battlePaused) {
        if (!cameraTask->frame) {
            neoBahamutEyeFrames = 0;
            neoBahamutTargetFrames = 0;
            neoBahamutEyeActor = 0xffff;
            neoBahamutTargetActor = 0xffff;
            cameraTask->frame = 1;
        }
        while (!neoBahamutEyeFrames || !neoBahamutTargetFrames) {
            opcode = *cameraTask->script;
            cameraTask->script++;
            if (opcode & 0x40) {
                neoBahamutCameraTrack = (NeoBahamutCameraTrack *)&neoBahamutEyeTrack;
                neoBahamutOtherTrack = (NeoBahamutCameraTrack *)&neoBahamutTargetTrack;
            } else {
                neoBahamutCameraTrack = (NeoBahamutCameraTrack *)&neoBahamutTargetTrack;
                neoBahamutOtherTrack = (NeoBahamutCameraTrack *)&neoBahamutEyeTrack;
            }
            neoBahamutCameraTrack->command = opcode & ~0xc0;
            switch ((u32)neoBahamutCameraTrack->command) {
            case 0:
                neoBahamutCameraTrack->framesLeft = ReadNeoBahamutCameraLength((int *)((int)cameraTask + 12));
                break;
            case 1:
                neoBahamutCameraTrack->x = *cameraTask->script;
                cameraTask->script++;
                neoBahamutCameraTrack->y = *cameraTask->script;
                cameraTask->script++;
                neoBahamutCameraTrack->z = *cameraTask->script;
                cameraTask->script++;
                break;
            case 2:
                neoBahamutCameraTrack->framesLeft = ReadNeoBahamutCameraLength((int *)((int)cameraTask + 12));
                neoBahamutCameraTrack->stepX = (*cameraTask->script - neoBahamutCameraTrack->x) / neoBahamutCameraTrack->framesLeft;
                cameraTask->script++;
                neoBahamutCameraTrack->stepY = (*cameraTask->script - neoBahamutCameraTrack->y) / neoBahamutCameraTrack->framesLeft;
                cameraTask->script++;
                neoBahamutCameraTrack->stepZ = (*cameraTask->script - neoBahamutCameraTrack->z) / neoBahamutCameraTrack->framesLeft;
                cameraTask->script++;
                break;
            case 3:
                vectorHeld->x = neoBahamutOtherTrack->x - neoBahamutCameraTrack->x;
                vectorHeld->y = neoBahamutOtherTrack->y - neoBahamutCameraTrack->y;
                vectorHeld->z = neoBahamutOtherTrack->z - neoBahamutCameraTrack->z;
                neoBahamutCameraTrack->distance = PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z);
                *(Block8 *)((char *)neoBahamutCameraTrack + 24) = *(Block8 *)((char *)neoBahamutCameraTrack + 16);
                neoBahamutCameraTrack->framesLeft = ReadNeoBahamutCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script;
                cameraTask->script++;
                neoBahamutCameraTrack->stepX = (vectorHeld->x - neoBahamutCameraTrack->x) / neoBahamutCameraTrack->framesLeft;
                neoBahamutCameraTrack->stepY = (vectorHeld->y - neoBahamutCameraTrack->y) / neoBahamutCameraTrack->framesLeft;
                neoBahamutCameraTrack->stepZ = (vectorHeld->z - neoBahamutCameraTrack->z) / neoBahamutCameraTrack->framesLeft;
                switch (neoBahamutOtherTrack->command) {
                case 2:
                    targetPoint->x = neoBahamutOtherTrack->x + neoBahamutOtherTrack->stepX * neoBahamutOtherTrack->framesLeft;
                    targetPoint->y = neoBahamutOtherTrack->y + neoBahamutOtherTrack->stepY * neoBahamutOtherTrack->framesLeft;
                    targetPoint->z = neoBahamutOtherTrack->z + neoBahamutOtherTrack->stepZ * neoBahamutOtherTrack->framesLeft;
                    break;
                default:
                    targetPoint->x = neoBahamutOtherTrack->x;
                    targetPoint->y = neoBahamutOtherTrack->y;
                    targetPoint->z = neoBahamutOtherTrack->z;
                }
                vectorHeld->x -= targetPoint->x;
                vectorHeld->y -= targetPoint->y;
                vectorHeld->z -= targetPoint->z;
                neoBahamutCameraTrack->distanceStep = (PsxSquareRoot0(vectorHeld->x * vectorHeld->x + vectorHeld->y * vectorHeld->y + vectorHeld->z * vectorHeld->z) - neoBahamutCameraTrack->distance) / neoBahamutCameraTrack->framesLeft;
                break;
            case 4:
                neoBahamutCameraTrack->framesLeft = ReadNeoBahamutCameraLength((int *)((int)cameraTask + 12));
                vectorHeld->x = *cameraTask->script - neoBahamutCameraTrack->x;
                cameraTask->script++;
                vectorHeld->y = *cameraTask->script - neoBahamutCameraTrack->y;
                cameraTask->script++;
                vectorHeld->z = *cameraTask->script - neoBahamutCameraTrack->z;
                cameraTask->script++;
                neoBahamutCameraTrack->baseX = (vectorHeld->x - neoBahamutCameraTrack->stepX * neoBahamutCameraTrack->framesLeft) * 2 / (neoBahamutCameraTrack->framesLeft * neoBahamutCameraTrack->framesLeft);
                neoBahamutCameraTrack->baseY = (vectorHeld->y - neoBahamutCameraTrack->stepY * neoBahamutCameraTrack->framesLeft) * 2 / (neoBahamutCameraTrack->framesLeft * neoBahamutCameraTrack->framesLeft);
                neoBahamutCameraTrack->baseZ = (vectorHeld->z - neoBahamutCameraTrack->stepZ * neoBahamutCameraTrack->framesLeft) * 2 / (neoBahamutCameraTrack->framesLeft * neoBahamutCameraTrack->framesLeft);
                break;
            case 5:
                neoBahamutCameraTrack->framesLeft = ReadNeoBahamutCameraLength((int *)((int)cameraTask + 12));
                neoBahamutCameraTrack->easeStrength = *cameraTask->script;
                cameraTask->script++;
                neoBahamutCameraTrack->distance = 0;
                neoBahamutCameraTrack->distanceStep = 0x1000 / neoBahamutCameraTrack->framesLeft;
                neoBahamutCameraTrack->baseX = neoBahamutCameraTrack->x;
                neoBahamutCameraTrack->baseY = neoBahamutCameraTrack->y;
                neoBahamutCameraTrack->baseZ = neoBahamutCameraTrack->z;
                neoBahamutCameraTrack->stepX = *cameraTask->script - neoBahamutCameraTrack->x;
                cameraTask->script++;
                neoBahamutCameraTrack->stepY = *cameraTask->script - neoBahamutCameraTrack->y;
                cameraTask->script++;
                neoBahamutCameraTrack->stepZ = *cameraTask->script - neoBahamutCameraTrack->z;
                cameraTask->script++;
                break;
            case 6:
                if (!(neoBahamutCameraTrack->actor = *cameraTask->script++)) {
                    neoBahamutCameraTrack->actor = cameraTask->actorOrPage;
                }
                neoBahamutCameraTrack->bone = *cameraTask->script;
                cameraTask->script++;
                break;
            case 7:
                neoBahamutCameraTrack->actor = 0xffff;
                break;
            case 9:
                neoBahamutCameraTrack->framesLeft = ReadNeoBahamutCameraLength((int *)((int)cameraTask + 12));
                break;
            case 8:
                battleViewDistance = *cameraTask->script;
                cameraTask->script++;
                break;
            default:
                cameraTask->state = 0xffff;
                return;
            }
        }
        neoBahamutCameraTrack = (NeoBahamutCameraTrack *)&neoBahamutEyeTrack;
        neoBahamutOtherTrack = (NeoBahamutCameraTrack *)&neoBahamutTargetTrack;
        for (track = 0; track < 2; track++) {
            switch ((u32)neoBahamutCameraTrack->command) {
            case 0:
                break;
            case 4:
                neoBahamutCameraTrack->stepX += neoBahamutCameraTrack->baseX;
                neoBahamutCameraTrack->stepY += neoBahamutCameraTrack->baseY;
                neoBahamutCameraTrack->stepZ += neoBahamutCameraTrack->baseZ;
            case 2:
                neoBahamutCameraTrack->x += neoBahamutCameraTrack->stepX;
                neoBahamutCameraTrack->y += neoBahamutCameraTrack->stepY;
                neoBahamutCameraTrack->z += neoBahamutCameraTrack->stepZ;
                break;
            case 3:
                neoBahamutCameraTrack->baseX += neoBahamutCameraTrack->stepX;
                neoBahamutCameraTrack->baseY += neoBahamutCameraTrack->stepY;
                neoBahamutCameraTrack->baseZ += neoBahamutCameraTrack->stepZ;
                neoBahamutCameraTrack->distance += neoBahamutCameraTrack->distanceStep;
                rotated->x = neoBahamutOtherTrack->x - neoBahamutCameraTrack->baseX;
                rotated->y = neoBahamutOtherTrack->y - neoBahamutCameraTrack->baseY;
                rotated->z = neoBahamutOtherTrack->z - neoBahamutCameraTrack->baseZ;
                PsxVectorNormalS(rotated, vectorHeld);
                neoBahamutCameraTrack->x = neoBahamutOtherTrack->x - (vectorHeld->x * neoBahamutCameraTrack->distance >> 12);
                neoBahamutCameraTrack->y = neoBahamutOtherTrack->y - (vectorHeld->y * neoBahamutCameraTrack->distance >> 12);
                neoBahamutCameraTrack->z = neoBahamutOtherTrack->z - (vectorHeld->z * neoBahamutCameraTrack->distance >> 12);
                break;
            case 5:
                neoBahamutCameraTrack->distance += neoBahamutCameraTrack->distanceStep;
                eased = neoBahamutCameraTrack->distance;
                eased = EaseNeoBahamutValue(eased, neoBahamutCameraTrack->easeStrength);
                neoBahamutCameraTrack->x = neoBahamutCameraTrack->baseX + (neoBahamutCameraTrack->stepX * eased >> 12);
                neoBahamutCameraTrack->y = neoBahamutCameraTrack->baseY + (neoBahamutCameraTrack->stepY * eased >> 12);
                neoBahamutCameraTrack->z = neoBahamutCameraTrack->baseZ + (neoBahamutCameraTrack->stepZ * eased >> 12);
            }
            neoBahamutCameraTrack->framesLeft--;
            neoBahamutCameraTrack = (NeoBahamutCameraTrack *)&neoBahamutTargetTrack;
            neoBahamutOtherTrack = (NeoBahamutCameraTrack *)&neoBahamutEyeTrack;
        }
    }
    if (cameraTask->parentMatrix) {
        if (neoBahamutEyeTrack != 9) {
            PsxSetRotMatrix(cameraTask->parentMatrix);
            PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            if (neoBahamutEyeActor == -1) {
                PsxRotTrans((EffectScratchVector *)&neoBahamutEyePoint, rotated, &projectionFlags);
                cameraEyeX = rotated->x;
                cameraEyeY = rotated->y;
                cameraEyeZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&neoBahamutEyePoint, rotated);
                if (neoBahamutEyeBone != -1) {
                    GetActorBonePosition(neoBahamutEyeActor, neoBahamutEyeBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[neoBahamutEyeActor].x;
                    vectorHeld->y = battleActorStates[neoBahamutEyeActor].y;
                    vectorHeld->z = battleActorStates[neoBahamutEyeActor].z;
                }
                cameraEyeX = rotated->x + vectorHeld->x;
                cameraEyeY = rotated->y + vectorHeld->y;
                cameraEyeZ = rotated->z + vectorHeld->z;
                PsxSetRotMatrix(cameraTask->parentMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)cameraTask->parentMatrix);
            }
        }
        if (neoBahamutTargetTrack != 9) {
            if (neoBahamutTargetActor == -1) {
                PsxRotTrans((EffectScratchVector *)&neoBahamutTargetPoint, rotated, &projectionFlags);
                cameraTargetX = rotated->x;
                cameraTargetY = rotated->y;
                cameraTargetZ = rotated->z;
            } else {
                PsxApplyRotMatrix((EffectScratchVector *)&neoBahamutTargetPoint, rotated);
                if (neoBahamutTargetBone != -1) {
                    GetActorBonePosition(neoBahamutTargetActor, neoBahamutTargetBone, (PointWork *)vectorHeld);
                } else {
                    vectorHeld->x = battleActorStates[neoBahamutTargetActor].x;
                    vectorHeld->y = battleActorStates[neoBahamutTargetActor].y;
                    vectorHeld->z = battleActorStates[neoBahamutTargetActor].z;
                }
                cameraTargetX = rotated->x + vectorHeld->x;
                cameraTargetY = rotated->y + vectorHeld->y;
                cameraTargetZ = rotated->z + vectorHeld->z;
            }
        }
    } else {
        if (neoBahamutEyeTrack != 9) {
            *(int *)&cameraEyeX = neoBahamutEyePoint;
            *(int *)&cameraEyeZ = neoBahamutEyePointZ;
        }
        if (neoBahamutTargetTrack != 9) {
            *(int *)&cameraTargetX = neoBahamutTargetPoint;
            *(int *)&cameraTargetZ = neoBahamutTargetPointZ;
        }
    }
}

/* WHAT IT DOES: Reads how many frames a command of Neo Bahamut's camera script lasts.
 * HOW: A number below 0 stands for a value from a list, taken with the number without its sign.
 * Entry: where the pointer to the script is kept.
 * Exit: the number of frames; the pointer stands behind the word. */
/* @implements 0x0048D613 ff7 ReadNeoBahamutCameraLength */
s16 ReadNeoBahamutCameraLength(int *scriptPointer)
{
    int length;

    length = *(s16 *)*scriptPointer;
    *scriptPointer += 2;
    if (length < 0) {
        length = neoBahamutCameraLengths[-length];
    }
    return length;
}

/* WHAT IT DOES: Softens the start or the end of a movement in the summon Neo Bahamut, of the
 *      camera and of the effects.
 * HOW: Puts the progress through a quarter of a sine wave as many times as the high byte of the
 *      strength says: from the end when the strength is below 0, so that the start is soft, and
 *      from the start otherwise, so that the end is soft. The low byte then mixes this with the
 *      even progress.
 * Entry: the progress from 0 to 0x1000 and the strength.
 * Exit: the softened progress. */
/* @implements 0x0048D64D ff7 EaseNeoBahamutValue */
int EaseNeoBahamutValue(int progress, int strength)
{
    int evenProgress;
    int thisRounds;
    int round;

    evenProgress = progress;
    if (strength > 0) {
        thisRounds = strength >> 8;
        for (round = 0; round < thisRounds; round++) {
            progress = PsxSin(progress / 4);
        }
    } else {
        strength = -strength;
        thisRounds = strength >> 8;
        progress = 0x1000 - progress;
        for (round = 0; round < thisRounds; round++) {
            progress = PsxSin(progress / 4);
        }
        progress = 0x1000 - progress;
    }
    thisRounds = (strength & 0xff) + 1;
    progress = progress * thisRounds + evenProgress * (256 - thisRounds) >> 8;
    return progress;
}

/* WHAT IT DOES: Lets Neo Bahamut appear, come down, back off and go.
 * HOW: Waits 207 frames, then asks for him to be shown, turned half round against the scene. In
 *      110 frames he comes down from 10,000 units above to a little under the height of the
 *      ground. After 112 frames he moves back by 8000 in 15 frames, and the place of the breath
 *      goes with him, 2700 above and 2500 before him. 75 frames later he is taken away. His
 *      place is turned by the scene's matrix and written to his actor in each frame.
 * Entry: none; reads the running effect task.
 * Exit: the place of the actor is set. */
/* @implements 0x0048D72C ff7 MoveNeoBahamut */
void MoveNeoBahamut(void)
{
    int progress;
    ImpactRecord *theMessage;
    EffectTask *mover;
    int thisTime;

    mover = &effectTasks[currentEffectTask];
    if (!(neoBahamutPlaceWorkReady & 1)) {
        neoBahamutPlaceWorkReady |= 1;
        neoBahamutPlaceWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    thisTime = mover->frame;
    if (thisTime < 207) {
        mover->frame++;
    } else {
        thisTime -= 207;
        if (thisTime < 110) {
            if (!thisTime) {
                theMessage = NewEffectMessage(1);
                PsxApplyMatrixSV((PsxMatrix *)&neoBahamutSceneMatrix, (EffectScratchVector *)&neoBahamutPlaceX, neoBahamutPlaceWork);
                theMessage->x = neoBahamutPlaceWork->x + neoBahamutSceneX;
                theMessage->y = neoBahamutPlaceWork->y + neoBahamutSceneY;
                theMessage->z = neoBahamutPlaceWork->z + neoBahamutSceneZ;
                theMessage->angle = neoBahamutSceneYaw + 0x800;
            }
            progress = (thisTime << 12) / 110;
            progress = EaseNeoBahamutValue(progress, 992);
            neoBahamutPlaceY = (progress * 0x2bc0 >> 12) - 0x2710;
        } else {
            thisTime -= 110;
            if (thisTime < 112) {
            } else {
                thisTime -= 112;
                if (thisTime < 15) {
                    progress = (thisTime << 12) / 15;
                    progress = EaseNeoBahamutValue(progress, 448);
                    neoBahamutPlaceX = 0 * thisTime >> 12;
                    neoBahamutBreathX = neoBahamutPlaceX;
                    neoBahamutPlaceY = (0 * thisTime >> 12) + 0x4b0;
                    neoBahamutBreathY = neoBahamutPlaceY - 0xa8c;
                    neoBahamutPlaceZ = (progress * -0x1f40 >> 12) - 0x2710;
                    neoBahamutBreathZ = neoBahamutPlaceZ + 0x9c4;
                } else {
                    thisTime -= 15;
                    if (thisTime < 75) {
                        if (thisTime == 74) {
                            NewEffectMessage(2);
                        }
                    } else {
                        mover->state = 0xffff;
                        return;
                    }
                }
            }
        }
        PsxApplyMatrixSV((PsxMatrix *)&neoBahamutSceneMatrix, (EffectScratchVector *)&neoBahamutPlaceX, neoBahamutPlaceWork);
        neoBahamutActor->x = neoBahamutPlaceWork->x + neoBahamutSceneX;
        neoBahamutActor->y = neoBahamutPlaceWork->y + neoBahamutSceneY;
        neoBahamutActor->z = neoBahamutPlaceWork->z + neoBahamutSceneZ;
        mover->frame++;
    }
}

/* WHAT IT DOES: Leads the whole scene of the summon Neo Bahamut: starts each part on its frame.
 * HOW: On frame 4 two pictures of the ground are taken. On 5 lightning runs round the block of
 *      ground under the targets while the camera shakes and the stage darkens; on 25 the block
 *      breaks out and rises with dust and stones, and the targets ride on it with their shadows
 *      off. On 68 the stage is hidden. On 70 the clouds part, on 85 the second clouds open and
 *      on 100 lines of light pass. On 150 the screen turns white, and on 170 it comes back
 *      above a sea of clouds. On 388 lights gather in front of Neo Bahamut, on 430 the breath
 *      starts, on 445 stones fly up from the block. On 520 there is a flash, stones and rays
 *      fall, and the screen turns white again; on 559 the stage and the shadows are back. On
 *      561 the targets show the hit, the two pictures and the sounds are freed and the task
 *      ends. Four groups of sounds are played on the way. Each step writes a line to the log.
 *      Nothing starts while the battle is paused, but the matrix of the scene is still worked
 *      out for the other tasks.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0048D9EA ff7 RunNeoBahamutSummon */
void RunNeoBahamutSummon(void)
{
    MovingEffectTask *newTask;
    ImpactRecord *message;
    int slot;
    EffectTask *theScene;
    int time;

    theScene = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)&neoBahamutSceneMatrix, (PsxMatrixNode *)neoBahamutSceneView);
    if (battlePaused) {
    } else {
        time = theScene->frame;
        if (time < 5) {
            if (!time) {
                stageFadeLevel = 0;
            }
            if (time == 4) {
                LogText("[Neo] begin scan ground\n");
                PrepareNeoBahamutGroundPictures();
                LogText("[Neo] finish scan ground\n");
            }
        } else {
            time -= 5;
            if (time < 10) {
                if (!time) {
                    LogText("[Neo] begin thunder\n");
                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutLightning)];
                    message = NewEffectMessage(7);
                    message->angle = 5;
                }
                if (!time) {
                    StartNeoBahamutShake(50, 0, 20, 0);
                }
                if (time == 5) {
                    stageColourRed = 0;
                    stageColourGreen = 0;
                    stageColourBlue = 0;
                    FadeStageBrightness(0x800, 25);
                }
                if (!time) {
                    LogText("[Neo] Effect_play3 group 0\n");
                    PlayEffectSound(34, 64, 0);
                    LogText("[Neo] finished effect play\n");
                }
            } else {
                time -= 10;
                if (time < 10) {
                    if (time == 9) {
                        ForEachTarget(0x3f0, 0, 0, (int)StartNeoBahamutTargetRide);
                        ToggleNeoBahamutTargetShadows();
                    }
                } else {
                    time -= 10;
                    if (time < 25) {
                        if (!time) {
                            LogText("[Neo] Link ground, dust_manager, rock1_manager\n");
                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutGroundBlock)];
                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutDust)];
                            newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutCrumblingStones)];
                        }
                        if (!time) {
                            StartNeoBahamutShake(100, 0, 45, 0);
                        }
                    } else {
                        time -= 25;
                        if (time < 20) {
                            if (time == 18) {
                                stageHideFlags |= 7;
                            }
                        } else {
                            time -= 20;
                            if (time < 100) {
                                if (!time) {
                                    LogText("[Neo] link cloud1, sky_mask\n");
                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutFirstClouds)];
                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutSkyMask)];
                                    message = NewEffectMessage(7);
                                    message->angle = 6;
                                }
                                if (time == 15) {
                                    LogText("[Neo] link cloud2\n");
                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutPartingClouds)];
                                    newTask->x = 0x2580;
                                    newTask->y = 0xb1e0;
                                    newTask->z = 0;
                                    newTask->stepZ = 0;
                                    newTask->stepY = 0;
                                    newTask->stepX = 0;
                                    newTask->valueD = 0x1f00;
                                }
                                if (time == 30) {
                                    LogText("[Neo] link line_light3_manager\n");
                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutLightLines)];
                                }
                                if (time == 80) {
                                    LogText("[Neo] white out\n");
                                    FadeScreenToWhite(10);
                                }
                                if (time == 90) {
                                    stageHideFlags |= 7;
                                    stageFadeLevel = 0;
                                }
                            } else {
                                time -= 100;
                                if (time < 55) {
                                    if (!time) {
                                        LogText("[Neo] white-in, link cloudsea, backsky\n");
                                        FadeScreenFromWhite(15);
                                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutCloudSea)];
                                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutSky)];
                                    }
                                    if (!time) {
                                        LogText("[Neo] effect play3 group 1\n");
                                        PlayEffectSound(34, 64, 1);
                                        LogText("[Neo] finished effect play 3\n");
                                    }
                                } else {
                                    time -= 55;
                                    if (time < 163) {
                                    } else {
                                        time -= 163;
                                        if (time < 42) {
                                            if (!time) {
                                                LogText("[Neo] linke ball_manager, circle, line_light1_manager\n");
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutGatheringLights)];
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutBreathGlow)];
                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutBlueRays)];
                                            }
                                            if (!time) {
                                                LogText("[Neo] effect_play3 group 2\n");
                                                PlayEffectSound(34, 64, 2);
                                                LogText("[Neo] finished effect play3\n");
                                                UnloadSoundEffect(648, 0);
                                                UnloadSoundEffect(649, 0);
                                                UnloadSoundEffect(650, 0);
                                            }
                                        } else {
                                            time -= 42;
                                            if (time < 15) {
                                                if (!time) {
                                                    LogText("[Neo] link breath\n");
                                                    newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutBreath)];
                                                }
                                            } else {
                                                time -= 15;
                                                if (time < 45) {
                                                    if (!time) {
                                                        LogText("[Neo] rock2_manager\n");
                                                        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutBlownStones)];
                                                    }
                                                } else {
                                                    time -= 45;
                                                    if (time < 30) {
                                                    } else {
                                                        time -= 30;
                                                        if (time < 40) {
                                                            if (!time) {
                                                                LogText("[Neo] link flash2, rock3_manager, line_light2_manager\n");
                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutFlash)];
                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutFallingStones)];
                                                                newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)StartNeoBahamutYellowRays)];
                                                            }
                                                            if (time == 20) {
                                                                LogText("[Neo] white-out\n");
                                                                FadeScreenToWhite(10);
                                                            }
                                                            if (time == 39) {
                                                                stageHideFlags &= 0xf8;
                                                                ToggleNeoBahamutTargetShadows();
                                                            }
                                                            if (!time) {
                                                                LogText("[Neo] effect_play3 group 3\n");
                                                                PlayEffectSound(34, 64, 3);
                                                                LogText("[Neo] finished effect_play3\n");
                                                                UnloadSoundEffect(651, 1);
                                                                UnloadSoundEffect(652, 1);
                                                                UnloadSoundEffect(653, 1);
                                                            }
                                                        } else {
                                                            time -= 40;
                                                            if (time < 1) {
                                                                if (!time) {
                                                                    LogText("[Neo] white-in\n");
                                                                    FadeScreenFromWhite(10);
                                                                }
                                                            } else {
                                                                for (slot = 0; slot < 10; slot++) {
                                                                    if (neoBahamutTargets & 1 << slot) {
                                                                        ShowTargetHit(slot);
                                                                    }
                                                                }
                                                                stageHideFlags = 0;
                                                                theScene->state = 0xffff;
                                                                if (neoBahamutGroundPictureA >= 0) {
                                                                    ReleaseEffectTexture(neoBahamutGroundPictureA);
                                                                    neoBahamutGroundPictureA = -1;
                                                                }
                                                                if (neoBahamutGroundPictureB >= 0) {
                                                                    ReleaseEffectTexture(neoBahamutGroundPictureB);
                                                                    neoBahamutGroundPictureB = -1;
                                                                }
                                                                UnloadSoundEffect(654, 2);
                                                                UnloadSoundEffect(655, 2);
                                                                UnloadSoundEffect(656, 2);
                                                                UnloadSoundEffect(657, 3);
                                                                UnloadSoundEffect(658, 3);
                                                                UnloadSoundEffect(659, 3);
                                                                LogText("[Neo] finish Neo Bahamut\n");
                                                                return;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        theScene->frame++;
    }
}

/* WHAT IT DOES: Starts a shake of the camera.
 * HOW: Only notes the four values in the new task.
 * Entry: how strong it is, and the frames it grows, stays and dies down.
 * Exit: nothing. */
/* @implements 0x0048E1EE ff7 StartNeoBahamutShake */
void StartNeoBahamutShake(s16 strength, s16 growFrames, s16 holdFrames, s16 fadeFrames)
{
    EffectTask *shake;

    shake = &effectTasks[StartEffectTask((int)RunNeoBahamutShake)];
    shake->x = strength;
    shake->y = growFrames;
    shake->z = holdFrames;
    shake->valueA = fadeFrames;
}

/* WHAT IT DOES: Shakes the camera along z.
 * HOW: The strength grows, stays and dies down in the frames given; the direction changes in
 *      every frame.
 * Entry: none; reads the running effect task.
 * Exit: the camera's shake is set, and 0 at the end. */
/* @implements 0x0048E23D ff7 RunNeoBahamutShake */
void RunNeoBahamutShake(void)
{
    int theProgress;
    EffectTask *shake;
    int time;
    int theStrength;

    shake = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        time = shake->frame;
        if (time < shake->y) {
            theProgress = (time << 12) / shake->y;
            theStrength = shake->x * theProgress >> 12;
        } else {
            time -= shake->y;
            if (time < shake->z) {
                theStrength = shake->x;
            } else {
                time -= shake->z;
                if (time < shake->valueA) {
                    theProgress = (time << 12) / shake->valueA;
                    theStrength = shake->x * (0x1000 - theProgress) >> 12;
                } else {
                    shake->state = 0xffff;
                    cameraShakeZ = 0;
                    return;
                }
            }
        }
        cameraShakeZ = shake->frame & 1 ? theStrength : -theStrength;
        shake->frame++;
    }
}

/* WHAT IT DOES: Chooses how the pictures of the ground are taken for the block that breaks out.
 * HOW: 64 pixels wide and 128 high, or twice that in the high screen mode. The ground is seen
 *      from straight above, moved so that the scene is in the middle and turned with the scene.
 * Entry: nothing.
 * Exit: the pictures are asked for. */
/* @implements 0x0048E366 ff7 PrepareNeoBahamutGroundPictures */
void PrepareNeoBahamutGroundPictures(void)
{
    int groundMatrix[8];

    if (battleResolutionMode != 2) {
        neoBahamutGroundPictureLeft = battleViewX;
        neoBahamutGroundPictureTop = battleViewY;
        neoBahamutGroundPictureWidth = 64;
        neoBahamutGroundPictureHeight = 128;
    } else {
        neoBahamutGroundPictureLeft = battleViewX;
        neoBahamutGroundPictureTop = battleViewY;
        neoBahamutGroundPictureWidth = 128;
        neoBahamutGroundPictureHeight = 256;
    }
    neoBahamutGroundPictureScaleZ = neoBahamutSceneMatrix;
    neoBahamutGroundPictureMatrix = neoBahamutGroundPictureScaleZ;
    if (neoBahamutSceneYaw) {
        neoBahamutGroundPictureZ = neoBahamutSceneZ;
    } else {
        neoBahamutGroundPictureZ = -neoBahamutSceneZ;
    }
    PsxCompMatrix((PsxMatrix *)neoBahamutGroundViewMatrix, (char *)&neoBahamutGroundPictureMatrix, (PsxMatrixNode *)groundMatrix);
    TakeNeoBahamutGroundPictures((PsxTurnMatrix *)groundMatrix, (PsxShortVector *)&neoBahamutGroundPictureLeft);
}

/* WHAT IT DOES: Asks for two textures with the ground of the stage as seen through a matrix.
 * HOW: Does nothing when the battle's resources or its stage are missing. Both show the same
 *      part; they differ in the kind of texture, 12 for the first and 4 for the second.
 * Entry: the matrix and the part of the screen.
 * Exit: the two texture places are kept. */
/* @implements 0x0048E43D ff7 TakeNeoBahamutGroundPictures */
void TakeNeoBahamutGroundPictures(PsxTurnMatrix *groundMatrix, PsxShortVector *area)
{
    int loadedStage;
    PictureCopyRequest *copy;

    PsxSetRotMatrix(groundMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)groundMatrix);
    if (battleResources && *(int *)battleResources) {
        loadedStage = *(int *)battleResources;
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, loadedStage);
            PsxMatrixToTransposedFloat(groundMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 0;
            copy->textureKind = 12;
            copy->blendKind = 4;
            copy->left = area->x;
            copy->top = area->y;
            copy->width = area->z;
            copy->height = area->height;
            copy->stepX = 1;
            copy->stepY = 1;
            neoBahamutGroundPictureA = copy->slot;
        }
        copy = TakeEffectTexture();
        if (copy) {
            copy->source = 1;
            copy->model = GetStagePart(1, loadedStage);
            PsxMatrixToTransposedFloat(groundMatrix, (Matrix4 *)((int)copy + 136));
            copy->colourKeyOn = 0;
            copy->textureKind = 4;
            copy->blendKind = 4;
            copy->left = area->x;
            copy->top = area->y;
            copy->width = area->z;
            copy->height = area->height;
            copy->stepX = 1;
            copy->stepY = 1;
            neoBahamutGroundPictureB = copy->slot;
        }
    }
}

/* WHAT IT DOES: Draws the block of ground that is lifted with the targets, and lets it break
 *      up.
 * HOW: Rises by 111 a frame for 45 frames while the darkness of the stage leaves it, then by
 *      200 a frame for 100 frames. After that it stands still for 320 frames in front of the
 *      sky and trembles in the last 45. Then it is cut into pieces, which are drawn one by one
 *      for 75 frames: for 30 the whole tilts, trembles and sinks, and after that it is seen
 *      from far away at a sixteenth of its size.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0048E62D ff7 RunNeoBahamutGroundBlock */
void RunNeoBahamutGroundBlock(void)
{
    int part;
    int unused;
    EffectTask *theBlock;
    int time;

    theBlock = &effectTasks[currentEffectTask];
    if (!(neoBahamutBlockWorkReady & 1)) {
        neoBahamutBlockWorkReady |= 1;
        neoBahamutBlockWork = (EffectScratchVector *)GetScratchpad(0);
    }
    time = theBlock->frame;
    if (time < 465) {
        if (time < 45) {
            part = (time << 12) / 45;
            neoBahamutBlockFade = stageFadeLevel + ((0 - stageFadeLevel) * part >> 12);
            if (!battlePaused) {
                neoBahamutBlockY -= 111;
            }
        } else {
            time -= 45;
            if (time < 100) {
                if (!time) {
                    neoBahamutBlockY = 0;
                    neoBahamutBlockFade = 0;
                }
                if (!battlePaused) {
                    neoBahamutBlockY -= 200;
                }
            } else {
                time -= 100;
                if (time < 320) {
                    if (!time) {
                        neoBahamutBlockY = 0;
                    }
                    if (time >= 275) {
                        neoBahamutBlockX = time & 1 ? 30 : -30;
                    }
                }
            }
        }
        PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)&neoBahamutGlowPacketsB[0].blockScaleX, (PsxMatrixNode *)((int)neoBahamutBlockWork + 8));
        PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutBlockWork + 8));
        PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutBlockWork + 8));
        PsxSetFarColour(stageColourRed, stageColourGreen, stageColourBlue);
        UpdateGteMatrices();
        SetPrimitiveSprite(9, 4, (int)GetEffectTexture(neoBahamutGroundPictureB));
        SetPrimitiveSprite(9, 1, (int)GetEffectTexture(neoBahamutGroundPictureB));
        SetPrimitiveSprite(11, 4, (int)GetEffectTexture(neoBahamutGroundPictureA));
        SetPrimitiveSprite(11, 1, (int)GetEffectTexture(neoBahamutGroundPictureA));
        battlePacketPointer = (PsxTexturedPacket *)DrawNeoBahamutMesh((NeoBahamutMeshRequest *)neoBahamutBlockRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer);
    } else {
        time -= 465;
        if (time < 75) {
            if (!time) {
                CutNeoBahamutBlock();
            }
            if (time < 30) {
                part = (time << 12) / 30;
                neoBahamutBlockWork->x = part * -64 >> 12;
                neoBahamutBlockWork->y = 0;
                neoBahamutBlockWork->z = part * 128 >> 12;
                PsxRotMatrixYXZ(neoBahamutBlockWork, (PsxMatrix *)((int)neoBahamutBlockWork + 8));
                neoBahamutBlockWork->nearMatrixX = time & 1 ? 50 : -50;
                neoBahamutBlockWork->nearMatrixZ = time * 30;
                neoBahamutBlockWork->nearMatrixY = neoBahamutBlockWork->nearMatrixZ;
                PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutBlockWork + 8), (PsxMatrixNode *)((int)neoBahamutBlockWork + 8));
            } else {
                if (time == 30) {
                    neoBahamutBlockScaleZ = 256;
                    neoBahamutBlockScaleY = neoBahamutBlockScaleZ;
                    neoBahamutGlowPacketsB[0].blockScaleX = neoBahamutBlockScaleY;
                    neoBahamutBlockX = -0x1388;
                    neoBahamutBlockY = -0x4e20;
                    neoBahamutBlockZ = 0;
                }
                PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)&neoBahamutGlowPacketsB[0].blockScaleX, (PsxMatrixNode *)((int)neoBahamutBlockWork + 8));
            }
            MoveNeoBahamutBlockPieces((PsxMatrix *)((int)neoBahamutBlockWork + 8));
            SetPrimitiveSprite(9, 4, (int)GetEffectTexture(neoBahamutGroundPictureB));
            SetPrimitiveSprite(9, 1, (int)GetEffectTexture(neoBahamutGroundPictureB));
            SetPrimitiveSprite(11, 4, (int)GetEffectTexture(neoBahamutGroundPictureA));
            SetPrimitiveSprite(11, 1, (int)GetEffectTexture(neoBahamutGroundPictureA));
            battlePacketPointer = (PsxTexturedPacket *)DrawNeoBahamutBlockPieces((NeoBahamutMeshRequest *)neoBahamutBlockRequest, battleOrderingTable + 112, 12, (int)battlePacketPointer, (PsxTurnMatrix *)neoBahamutPieceMatrices);
        } else {
            theBlock->state = 0xffff;
            return;
        }
    }
    if (!battlePaused) {
        theBlock->frame++;
    }
}

/* WHAT IT DOES: Draws a model of the summon Neo Bahamut face by face as PSX primitives.
 * HOW: The corners stand behind the size word of the model, the faces behind the corners. There
 *      are four lists, each with its count in front: textured triangles, textured quads, shaded
 *      triangles, shaded quads. A face outside the screen is left out, and one that looks away
 *      too, unless flag 0x20 is set. With flag 0x80 a textured face has a brightness of its
 *      own; the fade takes the colours to the far colour. Flag 8 makes the faces see-through.
 *      The places of the next face's corners are read before the present one is drawn. A bug:
 *      for textured triangles without flag 0x80 the colour is made from a value that has not
 *      been set; the quads take it from the fade. In low resolution the texture places are
 *      halved.
 * Entry: the request, the depth table, the depth shift and the next packet; the last three are
 *        not used, because the primitives are drawn at once.
 * Exit: the place behind the last packet. */
/* @implements 0x0048EA7B ff7 DrawNeoBahamutMesh */
PsxShadedQuad *DrawNeoBahamutMesh(NeoBahamutMeshRequest *request, int orderingTable, int depthShift, int packet)
{
    int averageDepthHere;
    PsxTexturedQuad *texturedQuad;
    int notUsed;
    PsxTexturedQuad *texturedTriangle;
    int faceIndexHeld;
    NeoBahamutMeshFace *curFaceData;
    PsxShadedQuad *ownShadedPacket;
    int thisFlags;
    int facing;
    PsxShadedQuad *shadedTriangle;
    int ownColour[2];
    int count;
    TracedPoint *corner2;
    int cornerBase;
    s16 onePage;
    TracedPoint *secondCorner;
    int unusedNow;
    ScratchCorners *corner0;

    cornerBase = (int)request->model + 4;
    curFaceData = (NeoBahamutMeshFace *)(cornerBase + *request->model);
    texturedTriangle = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = curFaceData->corner0;
    *(int *)&curFaceData += 2;
    onePage = curFaceData->corner0 & 0x19f | request->texturePage;
    *(int *)&curFaceData += 2;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + *(s16 *)((char *)curFaceData + 16));
        secondCorner = (TracedPoint *)(cornerBase + *(s16 *)((char *)curFaceData + 18));
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerA);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing > 0) {
                texturedTriangle->tag = 0x7000000;
                GteStoreAverageDepth(&averageDepthHere);
                *(int *)((char *)texturedTriangle + 12) = curFaceData->uvOrColour0;
                *(s16 *)((char *)texturedTriangle + 20) = curFaceData->uvOrColour1;
                *(s16 *)((char *)texturedTriangle + 28) = *(s16 *)((char *)curFaceData + 14);
                texturedTriangle->texturePage = onePage;
                if (battleResolutionMode != 2) {
                    texturedTriangle->u0 >>= 1;
                    texturedTriangle->v0 >>= 1;
                    texturedTriangle->u1 >>= 1;
                    texturedTriangle->v1 >>= 1;
                    texturedTriangle->u2 >>= 1;
                    texturedTriangle->v2 >>= 1;
                }
                if (request->flags & 0x80) {
                    ownColour[0] = curFaceData->corner3 & 0xff;
                    ownColour[0] = ownColour[0] << 16 | 0x24000000 | ownColour[0] * 256 | ownColour[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)ownColour, request->fade, (ColourBytes *)((int)texturedTriangle + 4));
                        *(u8 *)((char *)texturedTriangle + 7) = 36;
                    } else {
                        texturedTriangle->colour = ownColour[0];
                    }
                } else {
                    texturedTriangle->colour = ownColour[0] << 16 | 0x24000000 | ownColour[0] * 256 | ownColour[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedTriangle);
            }
        }
        *(int *)&curFaceData += 16;
    }
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    texturedQuad = texturedTriangle;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + curFaceData->nextCornerA);
        secondCorner = (TracedPoint *)(cornerBase + curFaceData->nextCornerB);
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerC);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(cornerBase + curFaceData->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&averageDepthHere);
                texturedQuad->tag = 0x9000000;
                *(int *)((char *)texturedQuad + 12) = curFaceData->uvOrColour0;
                *(s16 *)((char *)texturedQuad + 20) = curFaceData->uvOrColour1;
                *(s16 *)((char *)texturedQuad + 28) = *(s16 *)((char *)curFaceData + 14);
                *(s16 *)((char *)texturedQuad + 36) = curFaceData->uvOrColour2;
                if (battleResolutionMode != 2) {
                    texturedQuad->u0 >>= 1;
                    texturedQuad->v0 >>= 1;
                    texturedQuad->u1 >>= 1;
                    texturedQuad->v1 >>= 1;
                    texturedQuad->u2 >>= 1;
                    texturedQuad->v2 >>= 1;
                    texturedQuad->u3 >>= 1;
                    texturedQuad->v3 >>= 1;
                }
                texturedQuad->texturePage = onePage;
                if (request->flags & 0x80) {
                    ownColour[0] = *(s16 *)((char *)curFaceData + 18) & 0xff;
                    ownColour[0] = ownColour[0] << 16 | 0x2c000000 | ownColour[0] * 256 | ownColour[0];
                    if (request->fade) {
                        PsxDpqColour((ColourBytes *)ownColour, request->fade, (ColourBytes *)((int)texturedQuad + 4));
                        *(u8 *)((char *)texturedQuad + 7) = 44;
                    } else {
                        texturedQuad->colour = ownColour[0];
                    }
                } else {
                    ownColour[0] = request->fade & 0xff;
                    texturedQuad->colour = ownColour[0] << 16 | 0x2c000000 | ownColour[0] * 256 | ownColour[0];
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)texturedQuad + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)texturedQuad);
            }
        }
        *(int *)&curFaceData += 20;
    }
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    shadedTriangle = (PsxShadedQuad *)texturedQuad;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + curFaceData->nextCornerA);
        secondCorner = (TracedPoint *)(cornerBase + curFaceData->nextCornerB);
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerC);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                shadedTriangle->tag = 0x6000000;
                GteStoreAverageDepth(&averageDepthHere);
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)curFaceData + 8), (ColourBytes *)((int)curFaceData + 12), (ColourBytes *)((int)curFaceData + 16), request->fade, (ColourBytes *)((int)shadedTriangle + 4), (ColourBytes *)((int)shadedTriangle + 12), (ColourBytes *)((int)shadedTriangle + 20));
                } else {
                    shadedTriangle->colour0 = curFaceData->uvOrColour0;
                    shadedTriangle->colour1 = curFaceData->uvOrColour1;
                    shadedTriangle->colour2 = curFaceData->uvOrColour2;
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)shadedTriangle + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)shadedTriangle);
            }
        }
        *(int *)&curFaceData += 20;
    }
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    ownShadedPacket = shadedTriangle;
    corner0 = (ScratchCorners *)(cornerBase + curFaceData->corner0);
    secondCorner = (TracedPoint *)(cornerBase + curFaceData->corner1);
    corner2 = (TracedPoint *)(cornerBase + curFaceData->corner2);
    for (faceIndexHeld = 0; faceIndexHeld < count; faceIndexHeld++) {
        GteLoadVertices(corner0, secondCorner, corner2);
        GteTransformTriangle();
        corner0 = (ScratchCorners *)(cornerBase + curFaceData->nextCornerC);
        secondCorner = (TracedPoint *)(cornerBase + curFaceData->nextCornerD);
        corner2 = (TracedPoint *)(cornerBase + curFaceData->nextCornerE);
        GteStoreFlag(&thisFlags);
        if (!(thisFlags & 0x60000)) {
            if (request->flags & 0x20) {
                facing = 1;
            } else {
                GteStoreFacing(&facing);
            }
            if (facing >= 0) {
                GteLoadVertex3((ScratchCorners *)(cornerBase + curFaceData->corner3));
                GteTransformVertex3();
                GteStoreAverageDepth(&averageDepthHere);
                ownShadedPacket->tag = 0x8000000;
                if (request->fade) {
                    PsxDpqColour3((ColourBytes *)((int)curFaceData + 8), (ColourBytes *)((int)curFaceData + 12), (ColourBytes *)((int)curFaceData + 16), request->fade, (ColourBytes *)((int)ownShadedPacket + 4), (ColourBytes *)((int)ownShadedPacket + 12), (ColourBytes *)((int)ownShadedPacket + 20));
                    PsxDpqColour((ColourBytes *)((int)curFaceData + 20), request->fade, (ColourBytes *)((int)ownShadedPacket + 28));
                } else {
                    ownShadedPacket->colour0 = curFaceData->uvOrColour0;
                    ownShadedPacket->colour1 = curFaceData->uvOrColour1;
                    ownShadedPacket->colour2 = curFaceData->uvOrColour2;
                    ownShadedPacket->colour3 = *(int *)((char *)curFaceData + 20);
                }
                if (request->flags & 8) {
                    *(u8 *)((char *)ownShadedPacket + 7) |= 2;
                }
                DrawPsxPrimitive((PsxPacket *)ownShadedPacket);
            }
        }
        *(int *)&curFaceData += 24;
    }
    return ownShadedPacket;
}

/* WHAT IT DOES: Draws the block of ground with a matrix of its own for each face.
 * HOW: The corners of each triangle or quad are taken round their middle and then moved by the
 *      next matrix of the list. A face behind the camera is left out. In low resolution the
 *      texture places are halved.
 * Entry: the request; the depth table, the depth shift and the next packet, which are not used;
 *        the list of matrices.
 * Exit: the place behind the last packet. */
/* @implements 0x0048F35D ff7 DrawNeoBahamutBlockPieces */
PsxTexturedQuad *DrawNeoBahamutBlockPieces(NeoBahamutMeshRequest *request, int orderingTable, int depthShift, int nextPacket, PsxTurnMatrix *matrices)
{
    PsxTexturedQuad *texturedQuad;
    PsxTexturedQuad *trianglePacketUsed;
    int index;
    NeoBahamutPieceFace *facesUsed;
    int shade;
    PsxShortVector *theCorner3;
    int count;
    PsxShortVector *corner2;
    int cornerBase;
    s16 onePage;
    PsxShortVector *secondCorner;
    PsxShortVector *corner0;

    if (!(neoBahamutPieceCornersReady & 1)) {
        neoBahamutPieceCornersReady |= 1;
        neoBahamutPieceCorners = GetScratchpad(192);
    }
    PsxSetFarColour(0, 0, 0);
    cornerBase = (int)request->model + 4;
    facesUsed = (NeoBahamutPieceFace *)(cornerBase + *request->model);
    trianglePacketUsed = (PsxTexturedQuad *)GetPrimitiveBuffer();
    count = facesUsed->corner0;
    *(int *)&facesUsed += 2;
    onePage = facesUsed->corner0 & 0x19f | request->texturePage;
    *(int *)&facesUsed += 2;
    corner0 = (PsxShortVector *)(cornerBase + facesUsed->corner0);
    secondCorner = (PsxShortVector *)(cornerBase + facesUsed->corner1);
    corner2 = (PsxShortVector *)(cornerBase + facesUsed->corner2);
    for (index = 0; index < count; index++) {
        neoBahamutPieceCorners->centerX = (corner0->x + secondCorner->x + corner2->x) / 3;
        neoBahamutPieceCorners->centerY = (corner0->y + secondCorner->y + corner2->y) / 3;
        neoBahamutPieceCorners->centerZ = (corner0->z + secondCorner->z + corner2->z) / 3;
        neoBahamutPieceCorners->corner0X = corner0->x - neoBahamutPieceCorners->centerX;
        neoBahamutPieceCorners->corner0Y = corner0->y - neoBahamutPieceCorners->centerY;
        neoBahamutPieceCorners->corner0Z = corner0->z - neoBahamutPieceCorners->centerZ;
        neoBahamutPieceCorners->corner1X = secondCorner->x - neoBahamutPieceCorners->centerX;
        neoBahamutPieceCorners->corner1Y = secondCorner->y - neoBahamutPieceCorners->centerY;
        neoBahamutPieceCorners->corner1Z = secondCorner->z - neoBahamutPieceCorners->centerZ;
        neoBahamutPieceCorners->corner2X = corner2->x - neoBahamutPieceCorners->centerX;
        neoBahamutPieceCorners->corner2Y = corner2->y - neoBahamutPieceCorners->centerY;
        neoBahamutPieceCorners->corner2Z = corner2->z - neoBahamutPieceCorners->centerZ;
        PsxSetRotMatrix(matrices);
        PsxSetTransMatrix((PsxMatrixNode *)matrices);
        UpdateGteMatrices();
        *(int *)&matrices += 30;
        GteLoadVertices(neoBahamutPieceCorners, (TracedPoint *)((int)neoBahamutPieceCorners + 8), (TracedPoint *)((int)neoBahamutPieceCorners + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(cornerBase + facesUsed->uv3);
        secondCorner = (PsxShortVector *)(cornerBase + facesUsed->brightness);
        corner2 = (PsxShortVector *)(cornerBase + facesUsed->nextCorner0);
        GteStoreFlag((int *)((int)neoBahamutPieceCorners + 48));
        if (!(neoBahamutPieceCorners->wideAZ & 0x60000)) {
            trianglePacketUsed->tag = 0x7000000;
            GteStoreAverageDepth((int *)((int)neoBahamutPieceCorners + 40));
            trianglePacketUsed->texturePage = onePage;
            shade = facesUsed->corner3 & 0xff;
            shade = shade | shade * 256 | shade << 16;
            trianglePacketUsed->colour = shade | 0x24000000;
            *(int *)((char *)trianglePacketUsed + 12) = facesUsed->uv0;
            *(s16 *)((char *)trianglePacketUsed + 20) = facesUsed->uv1;
            *(s16 *)((char *)trianglePacketUsed + 28) = facesUsed->uv2;
            if (battleResolutionMode != 2) {
                trianglePacketUsed->u0 >>= 1;
                trianglePacketUsed->v0 >>= 1;
                trianglePacketUsed->u1 >>= 1;
                trianglePacketUsed->v1 >>= 1;
                trianglePacketUsed->u2 >>= 1;
                trianglePacketUsed->v2 >>= 1;
            }
            DrawPsxPrimitive((PsxPacket *)trianglePacketUsed);
        }
        *(int *)&facesUsed += 16;
    }
    texturedQuad = trianglePacketUsed;
    count = facesUsed->corner0;
    *(int *)&facesUsed += 4;
    corner0 = (PsxShortVector *)(cornerBase + facesUsed->corner0);
    secondCorner = (PsxShortVector *)(cornerBase + facesUsed->corner1);
    corner2 = (PsxShortVector *)(cornerBase + facesUsed->corner2);
    theCorner3 = (PsxShortVector *)(cornerBase + facesUsed->corner3);
    for (index = 0; index < count; index++) {
        neoBahamutPieceCorners->centerX = (corner0->x + secondCorner->x + corner2->x + theCorner3->x) / 4;
        neoBahamutPieceCorners->centerY = (corner0->y + secondCorner->y + corner2->y + theCorner3->y) / 4;
        neoBahamutPieceCorners->centerZ = (corner0->z + secondCorner->z + corner2->z + theCorner3->z) / 4;
        neoBahamutPieceCorners->corner0X = corner0->x - neoBahamutPieceCorners->centerX;
        neoBahamutPieceCorners->corner0Y = corner0->y - neoBahamutPieceCorners->centerY;
        neoBahamutPieceCorners->corner0Z = corner0->z - neoBahamutPieceCorners->centerZ;
        neoBahamutPieceCorners->corner1X = secondCorner->x - neoBahamutPieceCorners->centerX;
        neoBahamutPieceCorners->corner1Y = secondCorner->y - neoBahamutPieceCorners->centerY;
        neoBahamutPieceCorners->corner1Z = secondCorner->z - neoBahamutPieceCorners->centerZ;
        neoBahamutPieceCorners->corner2X = corner2->x - neoBahamutPieceCorners->centerX;
        neoBahamutPieceCorners->corner2Y = corner2->y - neoBahamutPieceCorners->centerY;
        neoBahamutPieceCorners->corner2Z = corner2->z - neoBahamutPieceCorners->centerZ;
        neoBahamutPieceCorners->corner3X = theCorner3->x - neoBahamutPieceCorners->centerX;
        neoBahamutPieceCorners->corner3Y = theCorner3->y - neoBahamutPieceCorners->centerY;
        neoBahamutPieceCorners->corner3Z = theCorner3->z - neoBahamutPieceCorners->centerZ;
        PsxSetRotMatrix(matrices);
        PsxSetTransMatrix((PsxMatrixNode *)matrices);
        UpdateGteMatrices();
        *(int *)&matrices += 30;
        GteLoadVertices(neoBahamutPieceCorners, (TracedPoint *)((int)neoBahamutPieceCorners + 8), (TracedPoint *)((int)neoBahamutPieceCorners + 16));
        GteTransformTriangle();
        corner0 = (PsxShortVector *)(cornerBase + facesUsed->nextCorner0);
        secondCorner = (PsxShortVector *)(cornerBase + facesUsed->nextCorner1);
        corner2 = (PsxShortVector *)(cornerBase + facesUsed->nextCorner2);
        theCorner3 = (PsxShortVector *)(cornerBase + facesUsed->nextCorner3);
        GteStoreFlag((int *)((int)neoBahamutPieceCorners + 48));
        if (!(neoBahamutPieceCorners->wideAZ & 0x60000)) {
            GteLoadVertex3((ScratchCorners *)((int)neoBahamutPieceCorners + 24));
            GteTransformVertex3();
            texturedQuad->tag = 0x9000000;
            texturedQuad->texturePage = onePage;
            shade = facesUsed->brightness & 0xff;
            shade = shade | shade * 256 | shade << 16;
            texturedQuad->colour = shade | 0x2c000000;
            *(int *)((char *)texturedQuad + 12) = facesUsed->uv0;
            *(s16 *)((char *)texturedQuad + 20) = facesUsed->uv1;
            *(s16 *)((char *)texturedQuad + 28) = facesUsed->uv2;
            *(s16 *)((char *)texturedQuad + 36) = facesUsed->uv3;
            if (battleResolutionMode != 2) {
                texturedQuad->u0 >>= 1;
                texturedQuad->v0 >>= 1;
                texturedQuad->u1 >>= 1;
                texturedQuad->v1 >>= 1;
                texturedQuad->u2 >>= 1;
                texturedQuad->v2 >>= 1;
                texturedQuad->u3 >>= 1;
                texturedQuad->v3 >>= 1;
            }
            GteStoreAverageDepth((int *)((int)neoBahamutPieceCorners + 40));
            DrawPsxPrimitive((PsxPacket *)texturedQuad);
        }
        *(int *)&facesUsed += 20;
    }
    return texturedQuad;
}

/* WHAT IT DOES: Cuts the block of ground into pieces, one for each face.
 * HOW: Each piece starts in the middle of its triangle or quad. It gets a chance speed away
 *      from the middle and up, a chance speed along z, and a wait of up to 45 frames that is
 *      longer the further along z it lies, so that the block breaks from one end to the other.
 * Entry: nothing.
 * Exit: the list of pieces is filled in. */
/* @implements 0x0048FBAE ff7 CutNeoBahamutBlock */
void CutNeoBahamutBlock(void)
{
    int quadChanceZNow;
    int quadChanceSpeed;
    int triangleChanceZ;
    int triangleChanceSpeed;
    NeoBahamutBlockPiece *myPiece;
    int curUnused;
    int faceIndex;
    NeoBahamutBlockFace *curFaceData;
    int count;
    PsxShortVector *fourthCornerRef;
    int spread;
    PsxShortVector *corner2;
    int cornerBase;
    PsxShortVector *secondCorner;
    PsxShortVector *corner0;

    cornerBase = (int)neoBahamutBlockCorners;
    curFaceData = (NeoBahamutBlockFace *)(cornerBase + neoBahamutBlockModel);
    myPiece = (NeoBahamutBlockPiece *)neoBahamutBlockPieces;
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    for (faceIndex = 0; faceIndex < count; faceIndex++) {
        corner0 = (PsxShortVector *)(cornerBase + curFaceData->corner0);
        secondCorner = (PsxShortVector *)(cornerBase + curFaceData->corner1);
        corner2 = (PsxShortVector *)(cornerBase + curFaceData->corner2);
        myPiece->x = (corner0->x + secondCorner->x + corner2->x) / 3;
        myPiece->y = (corner0->y + secondCorner->y + corner2->y) / 3;
        myPiece->z = (corner0->z + secondCorner->z + corner2->z) / 3;
        if (0) {
            triangleChanceSpeed = 256;
        } else {
            triangleChanceSpeed = rand() % 256 + 512;
        }
        spread = triangleChanceSpeed;
        myPiece->stepX = myPiece->x * spread >> 12;
        myPiece->stepY = (myPiece->y - 1000) * spread >> 12;
        if (0) {
            triangleChanceZ = 100;
        } else {
            triangleChanceZ = rand() % 100;
        }
        myPiece->stepZ = triangleChanceZ;
        myPiece->delay = (myPiece->z + 0x1194) * 45 / 0x2328;
        myPiece->spare = 0;
        myPiece->turnX = 0;
        myPiece->turnY = 0;
        myPiece->turnZ = 0;
        myPiece++;
        curFaceData += 2;
    }
    count = curFaceData->corner0;
    *(int *)&curFaceData += 4;
    for (faceIndex = 0; faceIndex < count; faceIndex++) {
        corner0 = (PsxShortVector *)(cornerBase + curFaceData->corner0);
        secondCorner = (PsxShortVector *)(cornerBase + curFaceData->corner1);
        corner2 = (PsxShortVector *)(cornerBase + curFaceData->corner2);
        fourthCornerRef = (PsxShortVector *)(cornerBase + curFaceData->corner3);
        myPiece->x = (corner0->x + secondCorner->x + corner2->x + fourthCornerRef->x) / 4;
        myPiece->y = (corner0->y + secondCorner->y + corner2->y + fourthCornerRef->y) / 4;
        myPiece->z = (corner0->z + secondCorner->z + corner2->z + fourthCornerRef->z) / 4;
        if (0) {
            quadChanceSpeed = 256;
        } else {
            quadChanceSpeed = rand() % 256 + 512;
        }
        spread = quadChanceSpeed;
        myPiece->stepX = myPiece->x * spread >> 12;
        myPiece->stepY = (myPiece->y - 1000) * spread >> 12;
        if (0) {
            quadChanceZNow = 100;
        } else {
            quadChanceZNow = rand() % 100;
        }
        myPiece->stepZ = quadChanceZNow;
        myPiece->delay = (myPiece->z + 0x1194) * 45 / 0x2328;
        myPiece->spare = 0;
        myPiece->turnX = 0;
        myPiece->turnY = 0;
        myPiece->turnZ = 0;
        myPiece++;
        *(int *)&curFaceData += 20;
    }
}

/* WHAT IT DOES: Moves the 434 pieces of the block and works out their matrices.
 * HOW: A piece waits for its time, then flies, loses a 32nd of its speed a frame, is pushed
 *      along z and turns. One that has come beyond 25,000 gets a matrix of zeros and is not
 *      seen any more. While the battle is paused only the matrices are worked out.
 * Entry: the matrix of the whole block.
 * Exit: the list of matrices is filled in. */
/* @implements 0x0048FF63 ff7 MoveNeoBahamutBlockPieces */
void MoveNeoBahamutBlockPieces(PsxMatrix *blockMatrix)
{
    int notUsed;
    NeoBahamutBlockPiece *blockPiece;
    PsxMatrixNode *pieceMatrix;
    int indexValue;
    int unused;

    if (!(neoBahamutPieceWorkReady & 1)) {
        neoBahamutPieceWorkReady |= 1;
        neoBahamutPieceMatrix = (PsxMatrix *)GetScratchpad(192);
    }
    blockPiece = (NeoBahamutBlockPiece *)neoBahamutBlockPieces;
    pieceMatrix = (PsxMatrixNode *)neoBahamutPieceMatrices;
    for (indexValue = 0; indexValue < 434; indexValue++) {
        if (!battlePaused) {
            if (blockPiece->delay > 0) {
                blockPiece->delay--;
            } else if (blockPiece->z < 0x61a8) {
                blockPiece->x += blockPiece->stepX;
                blockPiece->y += blockPiece->stepY;
                blockPiece->z += blockPiece->stepZ;
                blockPiece->stepX = blockPiece->stepX * 0xf80 >> 12;
                blockPiece->stepY = blockPiece->stepY * 0xf80 >> 12;
                blockPiece->stepZ = (blockPiece->stepZ * 0xf80 >> 12) + 50;
                blockPiece->turnX += 18;
                blockPiece->turnY += 564;
                blockPiece->turnZ += 0x456;
            } else {
                pieceMatrix->m22 = 0;
                pieceMatrix->m21 = 0;
                pieceMatrix->m20 = 0;
                pieceMatrix->m12 = 0;
                pieceMatrix->m11 = 0;
                pieceMatrix->m10 = 0;
                pieceMatrix->m02 = 0;
                pieceMatrix->m01 = 0;
                pieceMatrix->m00 = 0;
                blockPiece++;
                *(int *)&pieceMatrix += 30;
                continue;
            }
        }
        PsxRotMatrixYXZ((EffectScratchVector *)((int)blockPiece + 20), neoBahamutPieceMatrix);
        neoBahamutPieceMatrix->transX = blockPiece->x;
        neoBahamutPieceMatrix->transY = blockPiece->y;
        neoBahamutPieceMatrix->transZ = blockPiece->z;
        PsxCompMatrix(blockMatrix, (char *)neoBahamutPieceMatrix, pieceMatrix);
        blockPiece++;
        *(int *)&pieceMatrix += 30;
    }
}

/* WHAT IT DOES: Starts the lightning round the edge of the block of ground.
 * HOW: For 45 frames. The number grows from one in two frames to one in each frame over the
 *      first 20; parts of one are carried over with the frame count. Each stands on a chance
 *      place of the edge in a chance size.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004901A4 ff7 StartNeoBahamutLightning */
void StartNeoBahamutLightning(void)
{
    int curChanceSize;
    ShownEffectTask *bolt;
    int amount;
    int progress;
    EffectTask *taskNow;
    int time;

    taskNow = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    time = taskNow->frame;
    if (time < 20) {
        progress = (time << 12) / 20;
        amount = (progress * 128 >> 12) + 128;
    } else {
        time -= 20;
        if (time < 25) {
            amount = 256;
        } else {
            taskNow->state = 0xffff;
            return;
        }
    }
    amount = (amount * taskNow->frame & 0xff) + amount;
    while (amount >= 256) {
        bolt = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutLightning)];
        bolt->state = taskNow->frame;
        PickNeoBahamutEdgePlace((PsxShortVector *)((int)bolt + 4));
        if (0) {
            curChanceSize = 0x4000;
        } else {
            curChanceSize = rand() % 0x1000 + 0x3000;
        }
        bolt->valueD = curChanceSize;
        amount -= 256;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Draws one stroke of lightning on the edge of the block.
 * HOW: Two pictures lie on one another, 1000 units nearer to the camera; nothing is drawn when
 *      the place is behind the camera. Ends with the last frame of the picture, or 45 frames
 *      after the first lightning.
 * Entry: none; reads the running effect task; its state is the frame it was started in.
 * Exit: nothing. */
/* @implements 0x004902DD ff7 RunNeoBahamutLightning */
void RunNeoBahamutLightning(void)
{
    PsxTurnMatrix *matrix;
    ShownEffectTask *bolt;
    int unused;

    bolt = (ShownEffectTask *)&effectTasks[currentEffectTask];
    neoBahamutLightningRequestA = GetSecondOfSet(16, neoBahamutSet);
    neoBahamutLightningTextureA = GetSpriteOfSet(16, neoBahamutSet);
    neoBahamutLightningRequestB = GetSecondOfSet(19, neoBahamutSet);
    neoBahamutLightningTextureB = GetSpriteOfSet(19, neoBahamutSet);
    matrix = PlaceNeoBahamutBillboard((EffectScratchVector *)((int)bolt + 4), bolt->valueD, -1000);
    if (matrix->transZ > 0) {
        neoBahamutLightningFrameB = bolt->frame;
        neoBahamutLightningFrameA = neoBahamutLightningFrameB;
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&neoBahamutLightningRequestA, battleOrderingTable + 112, 12, battlePacketPointer);
        battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&neoBahamutLightningRequestB, battleOrderingTable + 112, 12, battlePacketPointer);
    }
    if (!battlePaused) {
        if (neoBahamutLightningRequestA && (++bolt->frame) >= neoBahamutLightningRequestA->kind->frameCount) {
            bolt->state = 0xffff;
        } else if (bolt->frame + bolt->state >= 45) {
            bolt->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Sets the matrix for a picture that faces the camera at a point of the scene.
 * HOW: The matrix has only the size on its middle line. The place can be moved along the line
 *      to the camera; below 0 brings it nearer.
 * Entry: the place in the scene, the size and how far to move it.
 * Exit: the address of the matrix, which is also the present one. */
/* @implements 0x0049043D ff7 PlaceNeoBahamutBillboard */
PsxTurnMatrix *PlaceNeoBahamutBillboard(EffectScratchVector *place, s16 size, int shift)
{
    int directionX;
    int directionY;
    int myDirectionZ;
    int unused;
    int flags;

    neoBahamutBillboardScaleZ = size;
    neoBahamutBillboardScaleY = neoBahamutBillboardScaleZ;
    neoBahamutBillboardMatrix = neoBahamutBillboardScaleY;
    PsxSetRotMatrix((PsxTurnMatrix *)neoBahamutSceneView);
    PsxSetTransMatrix((PsxMatrixNode *)neoBahamutSceneView);
    PsxRotTrans(place, (EffectScratchWork *)&neoBahamutBillboardX, &flags);
    if (shift) {
        PsxVectorNormal((EffectScratchWork *)&neoBahamutBillboardX, (EffectScratchWork *)&directionX);
        neoBahamutBillboardX += directionX * shift >> 12;
        neoBahamutBillboardY += directionY * shift >> 12;
        neoBahamutBillboardZ += myDirectionZ * shift >> 12;
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&neoBahamutBillboardMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&neoBahamutBillboardMatrix);
    return (PsxTurnMatrix *)&neoBahamutBillboardMatrix;
}

/* WHAT IT DOES: Gives a chance place on the edge of the block of ground.
 * HOW: Takes one of the 24 corners of the edge and the next one, and a chance point between
 *      them.
 * Entry: where the place goes.
 * Exit: the place is set. */
/* @implements 0x00490518 ff7 PickNeoBahamutEdgePlace */
void PickNeoBahamutEdgePlace(PsxShortVector *place)
{
    int cornerBase;
    PsxShortVector *nextCorner;
    PsxShortVector *corner;
    int ownPick;

    cornerBase = (int)neoBahamutBlockCorners;
    ownPick = rand() % 24;
    corner = (PsxShortVector *)(cornerBase + ownPick * 8 + 392);
    nextCorner = (PsxShortVector *)(cornerBase + (ownPick + 1) % 24 * 8 + 392);
    ownPick = rand() & 0xfff;
    place->x = corner->x * ownPick + nextCorner->x * (0x1000 - ownPick) >> 12;
    place->y = corner->y * ownPick + nextCorner->y * (0x1000 - ownPick) >> 12;
    place->z = corner->z * ownPick + nextCorner->z * (0x1000 - ownPick) >> 12;
}

/* WHAT IT DOES: Starts the clouds of dust round the edge of the block when it breaks out.
 * HOW: Four a frame for 4 frames, on chance places of the edge in chance sizes.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004905E9 ff7 StartNeoBahamutDust */
void StartNeoBahamutDust(void)
{
    int ownChanceSize;
    ShownEffectTask *dust;
    int curAmount;
    EffectTask *starter;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    curAmount = (starter->frame * 0x400 & 0xff) + 0x400;
    while (curAmount >= 256) {
        dust = (ShownEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutDust)];
        PickNeoBahamutEdgePlace((PsxShortVector *)((int)dust + 4));
        if (0) {
            ownChanceSize = 0x8000;
        } else {
            ownChanceSize = rand() % 0x3000 + 0x5000;
        }
        dust->valueD = *(u16 *)&ownChanceSize;
        curAmount -= 256;
    }
    starter->frame++;
    if (starter->frame >= 4) {
        starter->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one cloud of dust.
 * HOW: Shows each frame of picture 18 once with one of the battle's shared textures. It also
 *      runs on while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004906C5 ff7 RunNeoBahamutDust */
void RunNeoBahamutDust(void)
{
    ShownEffectTask *dust;

    dust = (ShownEffectTask *)&effectTasks[currentEffectTask];
    neoBahamutDustRequest = GetSecondOfSet(18, neoBahamutSet);
    neoBahamutDustTexture = GetBattleTexture(1, battleResources);
    PlaceNeoBahamutBillboard((EffectScratchVector *)((int)dust + 4), dust->valueD, 0);
    neoBahamutDustFrame = dust->frame | 0x8000;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&neoBahamutDustRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (neoBahamutDustRequest) {
        dust->frame++;
        if (dust->frame >= neoBahamutDustRequest->kind->frameCount) {
            dust->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Starts the stones that crumble from the block while it rises.
 * HOW: Five a frame for 25 frames, none for 20, then one a frame for 75, a little darker. Each
 *      starts at a chance place under the block; the nearer to the middle, the lower. The
 *      height follows that of the block. Speed, size, turn and kind are left to chance.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0049078F ff7 StartNeoBahamutCrumblingStones */
void StartNeoBahamutCrumblingStones(void)
{
    int oneChanceSize;
    int speedPick;
    int height;
    ShardEffectTask *theStone;
    int stonesPerFrame;
    int number;
    int unused;
    int sideSpeed;
    int thisDarkness;
    EffectTask *taskNow;
    int time;
    int oneAngle;

    taskNow = &effectTasks[currentEffectTask];
    if (!(neoBahamutCrumblingStartWorkReady & 1)) {
        neoBahamutCrumblingStartWorkReady |= 1;
        neoBahamutCrumblingStartWork = GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    time = taskNow->frame;
    if (time < 25) {
        height = time * -111;
        stonesPerFrame = 5;
        thisDarkness = 0;
    } else {
        time -= 25;
        if (time < 20) {
            taskNow->frame++;
            return;
        }
        time -= 20;
        if (time < 75) {
            height = time * -200;
            stonesPerFrame = 1;
            thisDarkness = 512;
        } else {
            taskNow->state = 0xffff;
            return;
        }
    }
    for (number = 0; number < stonesPerFrame; number++) {
        theStone = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutCrumblingStone)];
        theStone->state = rand() % 3;
        oneAngle = rand() & 0xfff;
        neoBahamutCrumblingStartWork->corner0X = PsxSin(oneAngle) * 0xfa0 >> 12;
        neoBahamutCrumblingStartWork->corner0Z = PsxCos(oneAngle) * 0xfa0 >> 12;
        oneAngle = rand() & 0xfff;
        theStone->x = neoBahamutCrumblingStartWork->corner0X * oneAngle >> 12;
        theStone->y = height + ((0x1000 - oneAngle) * 0xfa0 >> 12);
        theStone->z = neoBahamutCrumblingStartWork->corner0Z * oneAngle >> 12;
        if (0) {
            speedPick = 100;
        } else {
            speedPick = rand() % 100;
        }
        sideSpeed = speedPick;
        theStone->stepX = sideSpeed * PsxSin(oneAngle) >> 12;
        theStone->stepY = 0;
        theStone->stepZ = sideSpeed * PsxCos(oneAngle) >> 12;
        if (0) {
            oneChanceSize = 512;
        } else {
            oneChanceSize = rand() % 256 + 256;
        }
        theStone->valueA = oneChanceSize;
        theStone->matrix = (PsxMatrix *)(rand() & 0xffffff);
        theStone->amount = thisDarkness;
    }
    taskNow->frame++;
}

/* WHAT IT DOES: Moves and draws one stone that crumbles from the block.
 * HOW: Falls faster and faster and turns. After 20 frames it changes to a second model that
 *      fades in 5. It ends early when it reaches the ground.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00490A2C ff7 RunNeoBahamutCrumblingStone */
void RunNeoBahamutCrumblingStone(void)
{
    int progress;
    TumblingEffectTask *stone;
    int thisTime;

    stone = (TumblingEffectTask *)&effectTasks[currentEffectTask];
    if (!(neoBahamutCrumblingWorkReady & 1)) {
        neoBahamutCrumblingWorkReady |= 1;
        neoBahamutCrumblingWork = (EffectScratchVector *)GetScratchpad(0);
    }
    thisTime = stone->frame;
    if (thisTime < 20) {
        neoBahamutCrumblingFlags = 128;
        neoBahamutCrumblingFade = 0;
        neoBahamutCrumblingRequest = GetDrawingOfSet(neoBahamutStoneModels[stone->state], neoBahamutSet);
    } else {
        thisTime -= 20;
        if (thisTime < 5) {
            progress = (thisTime << 12) / 5;
            neoBahamutCrumblingFlags = 136;
            neoBahamutCrumblingFade = progress;
            neoBahamutCrumblingRequest = GetDrawingOfSet(neoBahamutFadingStoneModels[stone->state], neoBahamutSet);
        } else {
            stone->state = 0xffff;
            return;
        }
    }
    if (stone->valueA) {
        progress = 0x1000 - neoBahamutCrumblingFade;
        neoBahamutCrumblingFade = 0x1000 - (progress * (0x1000 - stone->valueA) >> 12);
    }
    neoBahamutCrumblingWork->x = stone->turnX;
    neoBahamutCrumblingWork->y = stone->turnY;
    neoBahamutCrumblingWork->z = stone->turnZ;
    PsxRotMatrixYXZ(neoBahamutCrumblingWork, (PsxMatrix *)((int)neoBahamutCrumblingWork + 24));
    neoBahamutCrumblingWork->farMatrixX = stone->x;
    neoBahamutCrumblingWork->farMatrixY = stone->y;
    neoBahamutCrumblingWork->farMatrixZ = stone->z;
    neoBahamutCrumblingWork->scaleZ = stone->size;
    neoBahamutCrumblingWork->scaleY = neoBahamutCrumblingWork->scaleZ;
    neoBahamutCrumblingWork->scaleX = neoBahamutCrumblingWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutCrumblingWork + 24), (ScaleWork *)((int)neoBahamutCrumblingWork + 8));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutCrumblingWork + 24), (PsxMatrixNode *)((int)neoBahamutCrumblingWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutCrumblingWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutCrumblingWork + 24));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutCrumblingRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        stone->frame++;
        stone->x += stone->stepX;
        stone->y += stone->stepY;
        if (stone->y > 0) {
            stone->state = 0xffff;
        } else {
            stone->z += stone->stepZ;
            stone->stepY += 50;
            stone->turnX += 8;
            stone->turnY += 32;
            stone->turnZ += 48;
        }
    }
}

/* WHAT IT DOES: Draws the first clouds in the sky.
 * HOW: Stay for 15 frames and fade in 30.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00490D55 ff7 RunNeoBahamutFirstClouds */
void RunNeoBahamutFirstClouds(void)
{
    int part;
    EffectTask *clouds;
    int time;

    clouds = &effectTasks[currentEffectTask];
    if (!(neoBahamutFirstCloudsWorkReady & 1)) {
        neoBahamutFirstCloudsWorkReady |= 1;
        neoBahamutFirstCloudsWork = (EffectScratchWork *)GetScratchpad(0);
    }
    neoBahamutFirstCloudsRequest = GetDrawingOfSet(14, neoBahamutSet);
    time = clouds->frame;
    if (time < 15) {
        neoBahamutFirstCloudsFade = 0;
    } else {
        time -= 15;
        if (time < 30) {
            part = (time << 12) / 30;
            neoBahamutFirstCloudsFade = part;
        } else {
            clouds->state = 0xffff;
            return;
        }
    }
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, neoBahamutFirstCloudsMatrix, (PsxMatrixNode *)((int)neoBahamutFirstCloudsWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutFirstCloudsWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutFirstCloudsWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutFirstCloudsRequest, battleOrderingTable + 0x4064, 0, battlePacketPointer);
    if (!battlePaused) {
        clouds->frame++;
    }
}

/* WHAT IT DOES: Draws the clouds that part in the sky.
 * HOW: A large and a small model are each drawn twice, mirrored to both sides of the middle,
 *      turning opposite ways and moving apart for 85 frames. They come in 30 frames. They go to
 *      depth tables of their own. A rectangle is laid behind them: a strip in the middle of the
 *      view for the first 15 frames, then the full width.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00490E9A ff7 RunNeoBahamutPartingClouds */
void RunNeoBahamutPartingClouds(void)
{
    int theProgress;
    ShownEffectTask *clouds;
    int time;

    clouds = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(neoBahamutPartingCloudsWorkReady & 1)) {
        neoBahamutPartingCloudsWorkReady |= 1;
        neoBahamutPartingCloudsWork = (EffectScratchVector *)GetScratchpad(0);
    }
    if (!clouds->frame) {
        neoBahamutCloudBackLeft = (battleViewWidth - battlePixelScale * 160) / 2 + *(int *)&battleViewX;
        neoBahamutCloudBackTop = battleViewY;
        neoBahamutCloudBackWidth = battlePixelScale * 160;
        neoBahamutCloudBackHeight = *(int *)&battleViewHeight + *(int *)&battleViewY;
    }
    neoBahamutLargeCloudRequest = GetDrawingOfSet(11, neoBahamutSet);
    neoBahamutSmallCloudRequest = GetDrawingOfSet(12, neoBahamutSet);
    time = clouds->frame;
    if (time < 0) {
        neoBahamutLargeCloudFade = 0x1000;
    } else {
        time = time;
        if (time < 30) {
            theProgress = (time << 12) / 30;
            neoBahamutLargeCloudFade = 0x1000 - theProgress;
        } else {
            time -= 30;
            if (time < 55) {
                neoBahamutLargeCloudFade = 0;
            } else {
                clouds->state = 0xffff;
                return;
            }
        }
    }
    time = clouds->frame;
    if (time < 0) {
        neoBahamutSmallCloudFade = 0x1000;
    } else {
        time = time;
        if (time < 30) {
            theProgress = (time << 12) / 30;
            neoBahamutSmallCloudFade = 0x1000 - theProgress;
        } else {
            neoBahamutSmallCloudFade = 0;
        }
    }
    if (clouds->frame == 15) {
        neoBahamutCloudBackLeft = battleViewX;
        neoBahamutCloudBackWidth = battleViewWidth;
    }
    theProgress = (clouds->frame << 12) / 85;
    theProgress = EaseNeoBahamutValue(theProgress, 448);
    clouds->x = (theProgress * 0x4fb0 >> 12) + 0x2580;
    PsxSetFarColour(0, 0, 0);
    neoBahamutPartingCloudsWork->y = 0;
    neoBahamutPartingCloudsWork->x = 0;
    neoBahamutPartingCloudsWork->z = clouds->frame * 24;
    PsxRotMatrixYXZ(neoBahamutPartingCloudsWork, (PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    neoBahamutPartingCloudsWork->farMatrixX = clouds->x;
    neoBahamutPartingCloudsWork->farMatrixY = clouds->y;
    neoBahamutPartingCloudsWork->farMatrixZ = clouds->z;
    neoBahamutPartingCloudsWork->scaleZ = clouds->valueD;
    neoBahamutPartingCloudsWork->scaleY = neoBahamutPartingCloudsWork->scaleZ;
    neoBahamutPartingCloudsWork->scaleX = neoBahamutPartingCloudsWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24), (ScaleWork *)((int)neoBahamutPartingCloudsWork + 8));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutPartingCloudsWork + 24), (PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutLargeCloudRequest, neoBahamutCloudPacketSet * 0x1100 + (int)neoBahamutLargeCloudOrdering, 10, battlePacketPointer);
    neoBahamutPartingCloudsWork->z = -neoBahamutPartingCloudsWork->z;
    PsxRotMatrixYXZ(neoBahamutPartingCloudsWork, (PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    neoBahamutPartingCloudsWork->farMatrixX = -clouds->x;
    neoBahamutPartingCloudsWork->farMatrixY = clouds->y;
    neoBahamutPartingCloudsWork->farMatrixZ = clouds->z;
    neoBahamutPartingCloudsWork->scaleZ = clouds->valueD;
    neoBahamutPartingCloudsWork->scaleY = neoBahamutPartingCloudsWork->scaleZ;
    neoBahamutPartingCloudsWork->scaleX = neoBahamutPartingCloudsWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24), (ScaleWork *)((int)neoBahamutPartingCloudsWork + 8));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutPartingCloudsWork + 24), (PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutLargeCloudRequest, neoBahamutCloudPacketSet * 0x1100 + (int)neoBahamutLargeCloudOrdering, 10, battlePacketPointer);
    neoBahamutPartingCloudsWork->z = clouds->frame * 64;
    PsxRotMatrixYXZ(neoBahamutPartingCloudsWork, (PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    neoBahamutPartingCloudsWork->farMatrixX = clouds->x;
    neoBahamutPartingCloudsWork->farMatrixY = clouds->y;
    neoBahamutPartingCloudsWork->farMatrixZ = clouds->z;
    neoBahamutPartingCloudsWork->scaleZ = 0x2000;
    neoBahamutPartingCloudsWork->scaleY = 0x2000;
    neoBahamutPartingCloudsWork->scaleX = 0x2000;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24), (ScaleWork *)((int)neoBahamutPartingCloudsWork + 8));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutPartingCloudsWork + 24), (PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutSmallCloudRequest, neoBahamutCloudPacketSet * 0x1100 + (int)neoBahamutSmallCloudOrdering, 10, battlePacketPointer);
    neoBahamutPartingCloudsWork->z = -neoBahamutPartingCloudsWork->z;
    PsxRotMatrixYXZ(neoBahamutPartingCloudsWork, (PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    neoBahamutPartingCloudsWork->farMatrixX = -clouds->x;
    neoBahamutPartingCloudsWork->farMatrixY = clouds->y;
    neoBahamutPartingCloudsWork->farMatrixZ = clouds->z;
    neoBahamutPartingCloudsWork->scaleZ = 0x2000;
    neoBahamutPartingCloudsWork->scaleY = 0x2000;
    neoBahamutPartingCloudsWork->scaleX = 0x2000;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutPartingCloudsWork + 24), (ScaleWork *)((int)neoBahamutPartingCloudsWork + 8));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutPartingCloudsWork + 24), (PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutPartingCloudsWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutPartingCloudsWork + 24));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutSmallCloudRequest, neoBahamutCloudPacketSet * 0x1100 + (int)neoBahamutSmallCloudOrdering, 10, battlePacketPointer);
    SetPrimitiveDepth(0.99999f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)(neoBahamutCloudPacketSet * 16 + (int)neoBahamutCloudBackPacket));
    if (!battlePaused) {
        clouds->frame++;
    }
}

/* WHAT IT DOES: Draws the mask over the sky, straight before the camera.
 * HOW: Stays as it is for 10 frames and grows by half in 90. Its matrix does not follow the
 *      scene.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00491559 ff7 RunNeoBahamutSkyMask */
void RunNeoBahamutSkyMask(void)
{
    int theProgress;
    EffectTask *mask;
    int time;

    mask = &effectTasks[currentEffectTask];
    neoBahamutSkyMaskRequest = GetDrawingOfSet(4, neoBahamutSet);
    time = mask->frame;
    if (time < 10) {
        neoBahamutSkyMaskDepthScale = 0xf00;
        neoBahamutSkyMaskMatrix = neoBahamutSkyMaskDepthScale;
        neoBahamutSkyMaskScaleY = 0xf830;
        neoBahamutSpareMaskDepthScale = 0xf00;
        neoBahamutSpareMaskMatrix = neoBahamutSpareMaskDepthScale;
        neoBahamutSpareMaskScaleY = 0xf830;
    } else {
        time -= 10;
        if (time < 90) {
            theProgress = (time << 12) / 90;
            neoBahamutSkyMaskDepthScale = (theProgress * 0x780 >> 12) + 0xf00;
            neoBahamutSkyMaskMatrix = neoBahamutSkyMaskDepthScale;
            neoBahamutSkyMaskScaleY = -((theProgress * 1000 >> 12) + 0x7d0);
        } else {
            mask->state = 0xffff;
            return;
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)&neoBahamutSkyMaskMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)&neoBahamutSkyMaskMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutSkyMaskRequest, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        mask->frame++;
    }
}

/* WHAT IT DOES: Starts the lines of light that pass in the sky.
 * HOW: For 30 frames, three in every eight frames. Each is 5000 to 6000 units to one side,
 *      20,000 up, at a chance place along z and with a chance length.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004916A8 ff7 StartNeoBahamutLightLines */
void StartNeoBahamutLightLines(void)
{
    int thisChanceLength;
    int chanceTilt;
    int chanceZ;
    int chanceX;
    MovingEffectTask *line;
    int amountNow;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    amountNow = (oneTask->frame * 96 & 0xff) + 96;
    while (amountNow >= 256) {
        line = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutLightLine)];
        line->state = oneTask->frame;
        if (0) {
            chanceX = 0x1770;
        } else {
            chanceX = rand() % 1000 + 0x1388;
        }
        line->x = chanceX;
        line->y = 0xb1e0;
        if (0) {
            chanceZ = 0x2710;
        } else {
            chanceZ = rand() % 0x4e20 - 0x2710;
        }
        line->z = chanceZ;
        if (0) {
            chanceTilt = 128;
        } else {
            chanceTilt = rand() % 64 + 64;
        }
        line->stepX = chanceTilt;
        if (rand() & 0x1000) {
            line->x = -line->x;
            line->stepX = -line->stepX;
        }
        line->stepY = 0x400;
        line->stepZ = 0;
        if (0) {
            thisChanceLength = 0x8000;
        } else {
            thisChanceLength = rand() % 0x3000 + 0x5000;
        }
        line->valueD = *(u16 *)&thisChanceLength;
        amountNow -= 256;
    }
    oneTask->frame++;
    if (oneTask->frame >= 30) {
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one line of light in the sky.
 * HOW: Comes in 10 frames, stays for 5 and fades in 10. None lasts longer than 70 frames after
 *      the first one was started.
 * Entry: none; reads the running effect task; its state is the frame it was started in.
 * Exit: nothing. */
/* @implements 0x00491861 ff7 RunNeoBahamutLightLine */
void RunNeoBahamutLightLine(void)
{
    int progress;
    ShownEffectTask *line;
    int thisTime;

    line = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(neoBahamutLightLineWorkReady & 1)) {
        neoBahamutLightLineWorkReady |= 1;
        neoBahamutLightLineWork = (ScaleWork *)GetScratchpad(0);
    }
    neoBahamutLightLineRequest = GetDrawingOfSet(3, neoBahamutSet);
    thisTime = line->frame;
    if (thisTime < 10) {
        progress = (thisTime << 12) / 10;
        neoBahamutLightLineFade = 0x1000 - progress;
    } else {
        thisTime -= 10;
        if (thisTime < 5) {
            neoBahamutLightLineFade = 0;
        } else {
            thisTime -= 5;
            if (thisTime < 10) {
                progress = (thisTime << 12) / 10;
                neoBahamutLightLineFade = progress;
            } else {
                line->state = 0xffff;
                return;
            }
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)line + 12), (PsxMatrix *)((int)neoBahamutLightLineWork + 16));
    neoBahamutLightLineWork->transX = line->x;
    neoBahamutLightLineWork->transY = line->y;
    neoBahamutLightLineWork->transZ = line->z;
    neoBahamutLightLineWork->scaleX = line->valueD;
    neoBahamutLightLineWork->scaleZ = 0x2000;
    neoBahamutLightLineWork->scaleY = 0x2000;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutLightLineWork + 16), neoBahamutLightLineWork);
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutLightLineWork + 16), (PsxMatrixNode *)((int)neoBahamutLightLineWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutLightLineWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutLightLineWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutLightLineRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        line->frame++;
        if (line->frame + line->state >= 70) {
            line->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws the sea of clouds below and the battle's shadow model on it.
 * HOW: Moves slowly sideways for 260 frames and grows dark by three quarters in the last 42.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00491A7E ff7 RunNeoBahamutCloudSea */
void RunNeoBahamutCloudSea(void)
{
    int part;
    EffectTask *clouds;
    int time;

    clouds = &effectTasks[currentEffectTask];
    if (!(neoBahamutCloudSeaWorkReady & 1)) {
        neoBahamutCloudSeaWorkReady |= 1;
        neoBahamutCloudSeaWork = (EffectScratchVector *)GetScratchpad(0);
    }
    neoBahamutCloudSeaRequest = GetDrawingOfSet(13, neoBahamutSet);
    if (battleResources) {
        neoBahamutShadowRequest = *(int *)((char *)battleResources + 8);
    } else {
        neoBahamutShadowRequest = 0;
    }
    if (!clouds->frame) {
        neoBahamutCloudSeaWork->x = 0;
        neoBahamutCloudSeaWork->y = 0x400;
        neoBahamutCloudSeaWork->z = 0;
        PsxRotMatrixYXZ(neoBahamutCloudSeaWork, (PsxMatrix *)neoBahamutCloudSeaMatrix);
        neoBahamutCloudSeaX = 1000;
        neoBahamutCloudSeaY = 0x1388;
        neoBahamutCloudSeaZ = 0;
        neoBahamutCloudSeaWork->scaleZ = 0x3800;
        neoBahamutCloudSeaWork->scaleY = 0x3800;
        neoBahamutCloudSeaWork->scaleX = 0x3800;
        PsxScaleMatrix((PsxMatrix *)neoBahamutCloudSeaMatrix, (ScaleWork *)((int)neoBahamutCloudSeaWork + 8));
    }
    time = clouds->frame;
    if (time < 218) {
        neoBahamutCloudSeaFade = 0;
    } else {
        time -= 218;
        if (time < 42) {
            part = (time << 12) / 42;
            neoBahamutCloudSeaFade = part * 0xc00 >> 12;
        } else {
            time -= 42;
            if (time < 0) {
                part = 0x1000 - (time << 12) / 42;
                neoBahamutCloudSeaFade = part * 0xc00 >> 12;
            } else {
                time = time;
                if (time < 0) {
                    neoBahamutCloudSeaFade = 0;
                } else {
                    clouds->state = 0xffff;
                    return;
                }
            }
        }
    }
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, neoBahamutCloudSeaMatrix, (PsxMatrixNode *)((int)neoBahamutCloudSeaWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutCloudSeaWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutCloudSeaWork + 24));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutCloudSeaRequest, battleOrderingTable + 0x4068, 0, battlePacketPointer);
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, neoBahamutShadowMatrix, (PsxMatrixNode *)((int)neoBahamutCloudSeaWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutCloudSeaWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutCloudSeaWork + 24));
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutShadowRequest, battleOrderingTable + 0x4064, 0, battlePacketPointer);
    if (!battlePaused) {
        clouds->frame++;
        part = (clouds->frame << 12) / 260;
        neoBahamutCloudSeaX = (part * -0x7d0 >> 12) + 1000;
        neoBahamutCloudSeaY = (0 * time >> 12) + 0x1388;
        neoBahamutCloudSeaZ = 0 * time >> 12;
    }
}

/* WHAT IT DOES: Draws the sky behind the scene: one colour over the whole view and a band of
 *      glow across it.
 * HOW: After 218 frames both colours grow dark by three quarters in 42 frames and come back in
 *      15. The band is two quads that meet in the bright line; their heights on the screen come
 *      from three points turned with the camera, without its roll. It is drawn up to frame 350,
 *      the colour up to 370.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00491D94 ff7 RunNeoBahamutSky */
void RunNeoBahamutSky(void)
{
    int skyColour;
    int glowColour;
    int darknessHere;
    int index;
    EffectTask *sky;
    int time;

    sky = &effectTasks[currentEffectTask];
    if (!(neoBahamutSkyWorkReady & 1)) {
        neoBahamutSkyWorkReady |= 1;
        neoBahamutSkyWork = (PsxMatrixFromAxis *)GetScratchpad(0);
    }
    time = sky->frame;
    if (time < 218) {
    } else {
        time -= 218;
        if (time < 42) {
            darknessHere = (time << 12) / 42;
            darknessHere = darknessHere * 0xc00 >> 12;
            PsxSetFarColour(0, 0, 0);
            PsxDpqColour((ColourBytes *)&neoBahamutSkyColour, darknessHere, (ColourBytes *)&skyColour);
            PsxDpqColour((ColourBytes *)&neoBahamutGlowColour, darknessHere, (ColourBytes *)&glowColour);
            neoBahamutSkyPackets[neoBahamutSkyPacketSet].colour = skyColour & 0xffffff | 0x60000000;
            neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].colour1 = glowColour & 0xffffff | 0x3a000000;
            *(int *)((char *)neoBahamutGlowPacketsA + neoBahamutSkyPacketSet * 36 + 34) = neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].colour1;
            neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].colour3 = *(int *)((char *)neoBahamutGlowPacketsA + neoBahamutSkyPacketSet * 36 + 34);
            neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].colour2 = neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].colour3;
        } else {
            time -= 42;
            if (time < 15) {
                darknessHere = 0x1000 - (time << 12) / 15;
                darknessHere = darknessHere * 0xc00 >> 12;
                PsxSetFarColour(0, 0, 0);
                PsxDpqColour((ColourBytes *)&neoBahamutSkyColour, darknessHere, (ColourBytes *)&skyColour);
                PsxDpqColour((ColourBytes *)&neoBahamutGlowColour, darknessHere, (ColourBytes *)&glowColour);
                neoBahamutSkyPackets[neoBahamutSkyPacketSet].colour = skyColour & 0xffffff | 0x60000000;
                neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].colour1 = glowColour & 0xffffff | 0x3a000000;
                *(int *)((char *)neoBahamutGlowPacketsA + neoBahamutSkyPacketSet * 36 + 34) = neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].colour1;
                neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].colour3 = *(int *)((char *)neoBahamutGlowPacketsA + neoBahamutSkyPacketSet * 36 + 34);
                neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].colour2 = neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].colour3;
            } else {
                time -= 15;
                if (time < 95) {
                    if (!time) {
                        for (index = 0; index < 1; index++) {
                            neoBahamutSkyPackets[index].colour = neoBahamutSkyColour | 0x60000000;
                            neoBahamutGlowPacketsB[index].colour1 = neoBahamutGlowColour | 0x3a000000;
                            *(int *)((char *)neoBahamutGlowPacketsA + index * 36 + 34) = neoBahamutGlowPacketsB[index].colour1;
                            neoBahamutGlowPacketsA[index].colour3 = *(int *)((char *)neoBahamutGlowPacketsA + index * 36 + 34);
                            neoBahamutGlowPacketsA[index].colour2 = neoBahamutGlowPacketsA[index].colour3;
                        }
                    }
                } else {
                    sky->state = 0xffff;
                    return;
                }
            }
        }
    }
    SetPrimitiveDepth(0.99999f, 1.0f);
    DrawPsxPrimitive((PsxPacket *)(neoBahamutSkyPacketSet * 16 + (int)&neoBahamutSkyPacket));
    *(Block30 *)neoBahamutSkyWork = *(Block30 *)neoBahamutSceneView;
    OrthonormalizeFromSecondColumn(neoBahamutSkyWork);
    neoBahamutSkyWork->scaleZ = 0x3800;
    neoBahamutSkyWork->scaleY = 0x3800;
    neoBahamutSkyWork->scaleX = 0x3800;
    PsxScaleMatrix((PsxMatrix *)neoBahamutSkyWork, (ScaleWork *)((int)neoBahamutSkyWork + 30));
    PsxSetRotMatrix((PsxTurnMatrix *)neoBahamutSkyWork);
    PsxSetTransMatrix((PsxMatrixNode *)neoBahamutSkyWork);
    UpdateGteMatrices();
    PsxRotAverage3ToScreenAgain((ScratchCorners *)neoBahamutGlowMiddlePoint, (TracedPoint *)neoBahamutGlowEdgePointA, (TracedPoint *)neoBahamutGlowEdgePointB, (int *)((int)neoBahamutSkyWork + 46), (int *)((int)neoBahamutSkyWork + 50), (int *)((int)neoBahamutSkyWork + 54), (int)neoBahamutSkyWork + 60, (int *)((int)neoBahamutSkyWork + 64));
    neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].top1 = neoBahamutSkyWork->screenYB;
    neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].top0 = neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].top1;
    neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].bottom3 = neoBahamutSkyWork->screenYA;
    neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].bottom2 = neoBahamutGlowPacketsA[neoBahamutSkyPacketSet].bottom3;
    neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].top1 = neoBahamutSkyWork->screenYA;
    neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].top0 = neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].top1;
    neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].bottom3 = neoBahamutSkyWork->screenYC;
    neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].bottom2 = neoBahamutGlowPacketsB[neoBahamutSkyPacketSet].bottom3;
    if (sky->frame < 350) {
        SetPrimitiveDepth(0.9999f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)(neoBahamutSkyPacketSet * 36 + (int)&neoBahamutGlowPacketA));
        SetPrimitiveDepth(0.9999f, 1.0f);
        DrawPsxPrimitive((PsxPacket *)(neoBahamutSkyPacketSet * 36 + (int)&neoBahamutGlowPacketsA[0].nextTag));
    }
    if (!battlePaused) {
        sky->frame++;
    }
}

/* WHAT IT DOES: Starts the balls of light that gather where the breath will come from.
 * HOW: Three a frame for 22 frames, each 3000 to 5000 units away in a chance direction, with a
 *      speed that brings it there in 20 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0049231B ff7 StartNeoBahamutGatheringLights */
void StartNeoBahamutGatheringLights(void)
{
    int oneChanceSize;
    int chanceDistance;
    MovingEffectTask *newTask;
    int index;
    EffectTask *starter;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (index = 0; index < 3; index++) {
        newTask = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutGatheringLight)];
        neoBahamutBallVectorX = rand() & 0xfff;
        neoBahamutBallVectorY = 0xfc00;
        neoBahamutBallVectorZ = rand() % 768;
        PsxRotMatrixYXZ((EffectScratchVector *)&neoBahamutBallVectorX, (PsxMatrix *)neoBahamutBallTurnMatrix);
        if (0) {
            chanceDistance = 0x1388;
        } else {
            chanceDistance = rand() % 0x7d0 + 0xbb8;
        }
        neoBahamutBallVectorX = *(u16 *)&chanceDistance;
        neoBahamutBallVectorY = 0;
        neoBahamutBallVectorZ = 0;
        PsxApplyMatrixSV((PsxMatrix *)neoBahamutBallTurnMatrix, (EffectScratchVector *)&neoBahamutBallVectorX, (PointWork *)&neoBahamutBallVectorX);
        newTask->x = neoBahamutBreathX + neoBahamutBallVectorX;
        newTask->y = neoBahamutBreathY + neoBahamutBallVectorY;
        newTask->z = neoBahamutBreathZ + neoBahamutBallVectorZ;
        newTask->stepX = -neoBahamutBallVectorX / 20;
        newTask->stepY = -neoBahamutBallVectorY / 20;
        newTask->stepZ = -neoBahamutBallVectorZ / 20;
        if (0) {
            oneChanceSize = 0x600;
        } else {
            oneChanceSize = rand() % 768 + 768;
        }
        newTask->valueD = *(u16 *)&oneChanceSize;
    }
    starter->frame++;
    if (starter->frame >= 22) {
        starter->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws one ball of light on its way to the place of the breath.
 * HOW: Comes up out of black in 10 frames and lasts for 10 more.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004924FF ff7 RunNeoBahamutGatheringLight */
void RunNeoBahamutGatheringLight(void)
{
    int theProgress;
    MovingEffectTask *ball;
    int time;

    ball = (MovingEffectTask *)&effectTasks[currentEffectTask];
    neoBahamutBallRequest = GetSecondOfSet(17, neoBahamutSet);
    neoBahamutBallTexture = GetSpriteOfSet(17, neoBahamutSet);
    time = ball->frame;
    if (time < 10) {
        theProgress = (time << 12) / 10;
        PsxSetFarColour(0, 0, 0);
        PsxDpqColour((ColourBytes *)neoBahamutBallFullColour, 0x1000 - theProgress, (ColourBytes *)&neoBahamutBallColour);
    } else {
        time -= 10;
        if (time < 10) {
            neoBahamutBallColour = 0x2e808080;
        } else {
            ball->state = 0xffff;
            return;
        }
    }
    PlaceNeoBahamutBillboard((EffectScratchVector *)((int)ball + 4), ball->valueD, 0);
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&neoBahamutBallRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        ball->frame++;
        ball->x += ball->stepX;
        ball->y += ball->stepY;
        ball->z += ball->stepZ;
    }
}

/* WHAT IT DOES: Draws the round glow where the breath comes from.
 * HOW: Faces the camera. Grows slowly for 37 frames, then quickly for 10 to four times that
 *      size, and shrinks again in 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00492655 ff7 RunNeoBahamutBreathGlow */
void RunNeoBahamutBreathGlow(void)
{
    int progress;
    EffectTask *thisGlow;
    int time;
    int size;

    thisGlow = &effectTasks[currentEffectTask];
    neoBahamutBreathGlowRequest = GetDrawingOfSet(1, neoBahamutSet);
    time = thisGlow->frame;
    if (time < 37) {
        progress = (time << 12) / 37;
        size = progress * 0x800 >> 12;
    } else {
        time -= 37;
        if (time < 10) {
            progress = (time << 12) / 10;
            size = (progress * 0x1800 >> 12) + 0x800;
        } else {
            time -= 10;
            if (time < 15) {
                progress = (time << 12) / 15;
                size = (progress * -0x1800 >> 12) + 0x2000;
            } else {
                thisGlow->state = 0xffff;
                return;
            }
        }
    }
    PlaceNeoBahamutBillboard((EffectScratchVector *)&neoBahamutBreathX, size, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutBreathGlowRequest, battleOrderingTable + 0x4084, 0, battlePacketPointer);
    if (!battlePaused) {
        thisGlow->frame++;
    }
}

/* WHAT IT DOES: Starts the blue rays that turn round the place of the breath.
 * HOW: One every second frame for 27 frames. The direction goes on by a chance step from one to
 *      the next; length and speed of turning are left to chance, and so is which way it turns.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00492786 ff7 StartNeoBahamutBlueRays */
void StartNeoBahamutBlueRays(void)
{
    int length;
    int turnSpeed;
    MovingEffectTask *theRay;
    int amount;
    EffectTask *starterHeld;

    starterHeld = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    amount = (starterHeld->frame * 128 & 0xff) + 128;
    while (amount >= 256) {
        theRay = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutBlueRay)];
        theRay->state = starterHeld->frame;
        *(Block8 *)((char *)theRay + 4) = *(Block8 *)&neoBahamutBreathX;
        theRay->stepY = 0;
        theRay->stepX = 0;
        neoBahamutRayDirection = neoBahamutRayDirection + (rand() & 0x7ff) + 0x400;
        theRay->stepZ = neoBahamutRayDirection;
        if (0) {
            turnSpeed = 64;
        } else {
            turnSpeed = rand() % 32 + 32;
        }
        theRay->stepD = turnSpeed;
        if (rand() & 0x800) {
            theRay->stepD = -theRay->stepD;
        }
        if (0) {
            length = 0x1800;
        } else {
            length = rand() % 0x1000 + 0x800;
        }
        theRay->valueD = length;
        amount -= 256;
    }
    starterHeld->frame++;
    if (starterHeld->frame >= 27) {
        starterHeld->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one blue ray at the place of the breath.
 * HOW: A triangle that is turned on the screen, grey at the middle and blue at its two other
 *      corners. Gets longer for 5 frames, stays for 5 and shrinks for 5.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0049290C ff7 RunNeoBahamutBlueRay */
void RunNeoBahamutBlueRay(void)
{
    PsxShadedQuad *packet;
    int theProgress;
    ShownEffectTask *ray;
    int time;

    ray = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(neoBahamutBlueRayWorkReady & 1)) {
        neoBahamutBlueRayWorkReady |= 1;
        neoBahamutBlueRayWork = (ScaleWork *)GetScratchpad(0);
    }
    time = ray->frame;
    if (time < 5) {
        theProgress = (time << 12) / 5;
        neoBahamutBlueRayWork->scaleX = ray->valueD * theProgress >> 12;
    } else {
        time -= 5;
        if (time < 5) {
            neoBahamutBlueRayWork->scaleX = ray->valueD;
        } else {
            time -= 5;
            if (time < 5) {
                theProgress = (time << 12) / 5;
                neoBahamutBlueRayWork->scaleX = ray->valueD * (0x1000 - theProgress) >> 12;
            } else {
                ray->state = 0xffff;
                return;
            }
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)neoBahamutSceneView);
    PsxSetTransMatrix((PsxMatrixNode *)neoBahamutSceneView);
    neoBahamutBlueRayWork->screenDepth = PsxRotTransPers((EffectScratchVector *)((int)ray + 4), (EffectScratchVector *)((int)neoBahamutBlueRayWork + 46), (int *)((int)neoBahamutBlueRayWork + 56), (int *)((int)neoBahamutBlueRayWork + 60));
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ray + 12), (PsxMatrix *)((int)neoBahamutBlueRayWork + 16));
    PsxReadGeomOffset((int *)((int)neoBahamutBlueRayWork + 64), (int *)((int)neoBahamutBlueRayWork + 68));
    neoBahamutBlueRayWork->transX = neoBahamutBlueRayWork->screenX - neoBahamutBlueRayWork->centerX;
    neoBahamutBlueRayWork->transY = neoBahamutBlueRayWork->screenY - neoBahamutBlueRayWork->centerY;
    neoBahamutBlueRayWork->transZ = PsxReadGeomScreen();
    neoBahamutBlueRayWork->scaleZ = 0x1000;
    neoBahamutBlueRayWork->scaleY = 0x1000;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutBlueRayWork + 16), neoBahamutBlueRayWork);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutBlueRayWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutBlueRayWork + 16));
    UpdateGteMatrices();
    packet = ProjectNeoBahamutRay();
    packet->colour0 = 0x32808080;
    packet->colour2 = 0x32808040;
    packet->colour1 = 0x32808040;
    DrawPsxPrimitive((PsxPacket *)packet);
    if (!battlePaused) {
        ray->frame++;
        ray->stepZ += ray->stepD;
    }
}

/* WHAT IT DOES: Projects the triangle of a ray with the present matrix into a new packet.
 * HOW: The three points are fixed; the matrix gives length, turn and place. The colours are
 *      left to the caller.
 * Entry: nothing.
 * Exit: the packet. */
/* @implements 0x00492B7F ff7 ProjectNeoBahamutRay */
PsxShadedQuad *ProjectNeoBahamutRay(void)
{
    PsxTexturedQuad *packet;
    int spare;
    int projectionFlags;
    int depth;

    packet = (PsxTexturedQuad *)GetPrimitiveBuffer();
    PsxRotAverage3Again((ScratchCorners *)neoBahamutRayPointA, (TracedPoint *)neoBahamutRayPointB, (TracedPoint *)neoBahamutRayPointC, (int)&depth, &projectionFlags);
    packet->tag = 0x6000000;
    return (PsxShadedQuad *)packet;
}

/* WHAT IT DOES: Draws the breath of Neo Bahamut.
 * HOW: Shoots out to its full length of about 31,500 units in 4 frames and leaves two rings a
 *      frame behind its front. Stays thin for 35 frames, spreads to more than nine times its
 *      width in 40 and stays for 30. The matrix is tilted and stands at the place of the
 *      breath, 1500 lower and 7500 along z.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00492BBC ff7 RunNeoBahamutBreath */
void RunNeoBahamutBreath(void)
{
    int depthShift;
    MovingEffectTask *thisRing;
    int length;
    int amount;
    int progress;
    int unusedUsed;
    int orderingTable;
    int ringSpacingWord;
    EffectTask *taskNow;
    int time;
    int ringZNow;

    taskNow = &effectTasks[currentEffectTask];
    neoBahamutBreathRequest = GetDrawingOfSet(0, neoBahamutSet);
    time = taskNow->frame;
    if (time < 4) {
        progress = (time << 12) / 4;
        length = progress * 0x7b0c >> 12;
        neoBahamutBreathLength = -(length << 12) / 0x2328;
        if (!battlePaused) {
            amount = (u8)(time * 512) + 512;
            ringZNow = length - 500;
            ringSpacingWord = 0xf61;
            while (amount >= 256) {
                thisRing = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutBreathRing)];
                thisRing->x = 0;
                thisRing->y = 0;
                thisRing->z = ringZNow;
                thisRing->stepX = 0;
                thisRing->stepY = 0;
                thisRing->stepZ = rand() & 0xfff;
                ringZNow -= ringSpacingWord;
                amount -= 256;
            }
        }
        orderingTable = battleOrderingTable + 112;
        depthShift = 12;
    } else {
        time -= 4;
        if (time < 35) {
            orderingTable = battleOrderingTable + 112;
            depthShift = 12;
        } else {
            time -= 35;
            if (time < 40) {
                progress = (time << 12) / 40;
                progress = EaseNeoBahamutValue(progress, 384);
                neoBahamutBreathWidthY = (progress * 0x2b00 >> 12) + 0x500;
                neoBahamutBreathWidthMatrix = -neoBahamutBreathWidthY;
                orderingTable = battleOrderingTable + 120;
                depthShift = 0;
            } else {
                time -= 40;
                if (time < 30) {
                    orderingTable = battleOrderingTable + 120;
                    depthShift = 0;
                } else {
                    taskNow->state = 0xffff;
                    return;
                }
            }
        }
    }
    PsxCompMatrix((PsxMatrix *)neoBahamutBreathMatrix, (char *)&neoBahamutBreathWidthMatrix, (PsxMatrixNode *)neoBahamutBreathDrawMatrix);
    neoBahamutBreathDrawX += neoBahamutBreathX;
    neoBahamutBreathDrawY = neoBahamutBreathDrawY + neoBahamutBreathY + 0x5dc;
    neoBahamutBreathDrawZ = neoBahamutBreathDrawZ + neoBahamutBreathZ + 0x1d4c;
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, neoBahamutBreathDrawMatrix, (PsxMatrixNode *)neoBahamutBreathDrawMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)neoBahamutBreathDrawMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)neoBahamutBreathDrawMatrix);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutBreathRequest, orderingTable, depthShift, battlePacketPointer);
    if (!battlePaused) {
        taskNow->frame++;
    }
}

/* WHAT IT DOES: Draws one ring round the breath.
 * HOW: Grows to twice its size, turns and fades in 10 frames.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00492E97 ff7 RunNeoBahamutBreathRing */
void RunNeoBahamutBreathRing(void)
{
    int progress;
    ShownEffectTask *ring;
    int time;

    ring = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(neoBahamutBreathRingWorkReady & 1)) {
        neoBahamutBreathRingWorkReady |= 1;
        neoBahamutBreathRingWork = (ScaleWork *)GetScratchpad(0);
    }
    neoBahamutBreathRingRequest = GetDrawingOfSet(15, neoBahamutSet);
    time = ring->frame;
    if (time < 10) {
        progress = (time << 12) / 10;
        progress = EaseNeoBahamutValue(progress, 511);
        neoBahamutBreathRingWork->scaleZ = (progress * 0x400 >> 12) + 0x400;
        neoBahamutBreathRingWork->scaleY = neoBahamutBreathRingWork->scaleZ;
        neoBahamutBreathRingWork->scaleX = neoBahamutBreathRingWork->scaleY;
        neoBahamutBreathRingFade = progress;
    } else {
        ring->state = 0xffff;
        return;
    }
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ring + 12), (PsxMatrix *)((int)neoBahamutBreathRingWork + 16));
    neoBahamutBreathRingWork->transX = ring->x;
    neoBahamutBreathRingWork->transY = ring->y;
    neoBahamutBreathRingWork->transZ = ring->z;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutBreathRingWork + 16), neoBahamutBreathRingWork);
    PsxCompMatrix((PsxMatrix *)neoBahamutBreathMatrix, (char *)((int)neoBahamutBreathRingWork + 16), (PsxMatrixNode *)((int)neoBahamutBreathRingWork + 16));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutBreathRingWork + 16), (PsxMatrixNode *)((int)neoBahamutBreathRingWork + 16));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutBreathRingWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutBreathRingWork + 16));
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutBreathRingRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        ring->frame++;
        ring->stepZ += 128;
    }
}

/* WHAT IT DOES: Starts the stones that fly up from the block under the breath.
 * HOW: One a frame for 40 frames, from a chance place within 3000 units of the middle. It
 *      starts towards the place of the breath with a speed of 300 to 500 and is pushed the
 *      other way along x and z in each frame. The size is written to a record that all these
 *      stones share, so each new one changes them all.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004930A3 ff7 StartNeoBahamutBlownStones */
void StartNeoBahamutBlownStones(void)
{
    int curChanceSize;
    int chancePush;
    int chanceSpeedNow;
    int chanceZ;
    int chanceX;
    NeoBahamutBlownStone *stone;
    int indexLocal;
    int speed;
    EffectTask *starterAt;

    starterAt = &effectTasks[currentEffectTask];
    if (!(neoBahamutBlownStartWorkReady & 1)) {
        neoBahamutBlownStartWorkReady |= 1;
        neoBahamutBlownStartWork = (EffectScratchWork *)GetScratchpad(0);
    }
    if (battlePaused) {
        return;
    }
    for (indexLocal = 0; indexLocal < 1; indexLocal++) {
        stone = (NeoBahamutBlownStone *)&effectTasks[StartEffectTask((int)RunNeoBahamutBlownStone)];
        stone->kind = rand() % 3;
        if (0) {
            chanceX = 0xbb8;
        } else {
            chanceX = rand() % 0x1770 - 0xbb8;
        }
        stone->x = chanceX;
        stone->y = 0;
        if (0) {
            chanceZ = 0xbb8;
        } else {
            chanceZ = rand() % 0x1770 - 0xbb8;
        }
        stone->z = chanceZ;
        neoBahamutBlownStartWork->x = neoBahamutBreathX - stone->x;
        neoBahamutBlownStartWork->y = neoBahamutBreathY - stone->y;
        neoBahamutBlownStartWork->z = neoBahamutBreathZ - stone->z;
        while (neoBahamutBlownStartWork->x < -0x4000 || (neoBahamutBlownStartWork->x > 0x4000 || (neoBahamutBlownStartWork->y < -0x4000 || (neoBahamutBlownStartWork->y > 0x4000 || (neoBahamutBlownStartWork->z < -0x4000 || neoBahamutBlownStartWork->z > 0x4000))))) {
            neoBahamutBlownStartWork->x >>= 1;
            neoBahamutBlownStartWork->y >>= 1;
            neoBahamutBlownStartWork->z >>= 1;
        }
        PsxVectorNormal(neoBahamutBlownStartWork, neoBahamutBlownStartWork);
        if (0) {
            chanceSpeedNow = 500;
        } else {
            chanceSpeedNow = rand() % 200 + 300;
        }
        speed = chanceSpeedNow;
        stone->stepX = neoBahamutBlownStartWork->x * speed >> 12;
        stone->stepY = neoBahamutBlownStartWork->y * speed >> 12;
        stone->stepZ = neoBahamutBlownStartWork->z * speed >> 12;
        if (0) {
            chancePush = 100;
        } else {
            chancePush = rand() % 30 + 70;
        }
        speed = chancePush;
        stone->pushX = -neoBahamutBlownStartWork->x * speed >> 12;
        stone->pushY = 0;
        stone->pushZ = -neoBahamutBlownStartWork->z * speed >> 12;
        if (0) {
            curChanceSize = 288;
        } else {
            curChanceSize = rand() % 256 + 32;
        }
        neoBahamutBlownStoneShape->size = curChanceSize;
        stone->shape = neoBahamutBlownStoneShape;
    }
    starterAt->frame++;
    if (starterAt->frame >= 40) {
        starterAt->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws one stone that flies up from the block.
 * HOW: Loses a 32nd of its speed a frame and is pushed away from the breath. Stays for 20
 *      frames and fades in 10. The turns are kept in the record that all these stones share.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004933DB ff7 RunNeoBahamutBlownStone */
void RunNeoBahamutBlownStone(void)
{
    int progress;
    NeoBahamutBlownStone *stone;
    int thisTime;

    stone = (NeoBahamutBlownStone *)&effectTasks[currentEffectTask];
    if (!(neoBahamutBlownStoneWorkReady & 1)) {
        neoBahamutBlownStoneWorkReady |= 1;
        neoBahamutBlownStoneWork = (NeoBahamutBlownStoneWork *)GetScratchpad(0);
    }
    thisTime = stone->frame;
    if (thisTime < 20) {
        neoBahamutBlownStoneFade = 0;
    } else {
        thisTime -= 20;
        if (thisTime < 10) {
            progress = (thisTime << 12) / 10;
            neoBahamutBlownStoneFade = progress;
        } else {
            stone->kind = 0xffff;
            return;
        }
    }
    PsxRotMatrixYXZ((EffectScratchVector *)stone->shape, (PsxMatrix *)((int)neoBahamutBlownStoneWork + 24));
    neoBahamutBlownStoneWork->placeX = stone->x;
    neoBahamutBlownStoneWork->placeY = stone->y;
    neoBahamutBlownStoneWork->placeZ = stone->z;
    neoBahamutBlownStoneWork->scaleZ = stone->shape->size;
    neoBahamutBlownStoneWork->scaleY = neoBahamutBlownStoneWork->scaleZ;
    neoBahamutBlownStoneWork->scaleX = neoBahamutBlownStoneWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutBlownStoneWork + 24), (ScaleWork *)((int)neoBahamutBlownStoneWork + 8));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutBlownStoneWork + 24), (PsxMatrixNode *)((int)neoBahamutBlownStoneWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutBlownStoneWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutBlownStoneWork + 24));
    PsxSetFarColour(0, 0, 0);
    neoBahamutBlownStoneRequest = GetDrawingOfSet(neoBahamutStoneModels[stone->kind], neoBahamutSet);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutBlownStoneRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        stone->x += stone->stepX;
        stone->y += stone->stepY;
        stone->z += stone->stepZ;
        stone->stepX = (stone->stepX * 0xf80 >> 12) + stone->pushX;
        stone->stepY = stone->stepY * 0xf80 >> 12;
        stone->stepZ = (stone->stepZ * 0xf80 >> 12) + stone->pushZ;
        progress = (stone->frame << 12) / 30;
        progress = EaseNeoBahamutValue(progress, -736);
        stone->shape->turnX += progress * 786 >> 12;
        stone->shape->turnY += 0 * thisTime >> 12;
        stone->shape->turnZ += progress * 37 >> 12;
        stone->frame++;
    }
}

/* WHAT IT DOES: Draws the great flash after the breath.
 * HOW: Faces the camera and grows to 16 times its size in 30 frames; fades in the last 15.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004936E5 ff7 RunNeoBahamutFlash */
void RunNeoBahamutFlash(void)
{
    int theProgress;
    int notUsed;
    EffectTask *flash;
    int time;
    int size;

    flash = &effectTasks[currentEffectTask];
    neoBahamutFlashRequest = GetDrawingOfSet(2, neoBahamutSet);
    time = flash->frame;
    if (time < 15) {
        neoBahamutFlashFade = 0;
    } else {
        time -= 15;
        if (time < 15) {
            theProgress = (time << 12) / 15;
            neoBahamutFlashFade = theProgress;
        } else {
            flash->state = 0xffff;
            return;
        }
    }
    theProgress = (flash->frame << 12) / 30;
    theProgress = EaseNeoBahamutValue(theProgress, -528);
    size = (theProgress * 0x4b00 >> 12) + 0x500;
    PlaceNeoBahamutBillboard((EffectScratchVector *)neoBahamutFlashPlace, size, 0);
    PsxSetFarColour(0, 0, 0);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutFlashRequest, battleOrderingTable + 0x4060, 0, battlePacketPointer);
    if (!battlePaused) {
        flash->frame++;
    }
}

/* WHAT IT DOES: Starts the stones that fall down with the targets.
 * HOW: Six a frame for 10 frames, 20,000 units up and within 2000 of the middle. Speed, size,
 *      turn and kind are left to chance.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x0049380F ff7 StartNeoBahamutFallingStones */
void StartNeoBahamutFallingStones(void)
{
    int curChanceSize;
    int fallSpeed;
    int chanceZ;
    int chanceX;
    ShardEffectTask *stone;
    int indexKept;
    EffectTask *oneTask;

    oneTask = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    for (indexKept = 0; indexKept < 6; indexKept++) {
        stone = (ShardEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutFallingStone)];
        stone->state = rand() % 3;
        if (0) {
            chanceX = 0x7d0;
        } else {
            chanceX = rand() % 0xfa0 - 0x7d0;
        }
        stone->x = chanceX;
        stone->y = 0xb1e0;
        if (0) {
            chanceZ = 0x7d0;
        } else {
            chanceZ = rand() % 0xfa0 - 0x7d0;
        }
        stone->z = chanceZ;
        if (0) {
            fallSpeed = 100;
        } else {
            fallSpeed = rand() % 100;
        }
        stone->stepY = fallSpeed;
        if (0) {
            curChanceSize = 576;
        } else {
            curChanceSize = rand() % 496 + 80;
        }
        stone->valueA = curChanceSize;
        stone->matrix = (PsxMatrix *)(rand() & 0xffffff);
    }
    oneTask->frame++;
    if (oneTask->frame >= 10) {
        oneTask->state = 0xffff;
    }
}

/* WHAT IT DOES: Moves and draws one stone that falls down with the targets.
 * HOW: Falls faster up to a limit, on a slanting way, and turns. Ends when it reaches the
 *      ground.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00493981 ff7 RunNeoBahamutFallingStone */
void RunNeoBahamutFallingStone(void)
{
    int thisUnused;
    TumblingEffectTask *curStone;
    int unused;

    curStone = (TumblingEffectTask *)&effectTasks[currentEffectTask];
    if (!(neoBahamutFallingStoneWorkReady & 1)) {
        neoBahamutFallingStoneWorkReady |= 1;
        neoBahamutFallingStoneWork = (EffectScratchVector *)GetScratchpad(0);
    }
    neoBahamutFallingStoneWork->x = curStone->turnX * 16;
    neoBahamutFallingStoneWork->y = curStone->turnY * 16;
    neoBahamutFallingStoneWork->z = curStone->turnZ * 16;
    PsxRotMatrixYXZ(neoBahamutFallingStoneWork, (PsxMatrix *)((int)neoBahamutFallingStoneWork + 24));
    neoBahamutFallingStoneWork->farMatrixX = curStone->x + SlantNeoBahamutFall(curStone->y);
    neoBahamutFallingStoneWork->farMatrixY = curStone->y;
    neoBahamutFallingStoneWork->farMatrixZ = curStone->z;
    neoBahamutFallingStoneWork->scaleZ = curStone->size;
    neoBahamutFallingStoneWork->scaleY = neoBahamutFallingStoneWork->scaleZ;
    neoBahamutFallingStoneWork->scaleX = neoBahamutFallingStoneWork->scaleY;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutFallingStoneWork + 24), (ScaleWork *)((int)neoBahamutFallingStoneWork + 8));
    PsxCompMatrix((PsxMatrix *)neoBahamutSceneView, (char *)((int)neoBahamutFallingStoneWork + 24), (PsxMatrixNode *)((int)neoBahamutFallingStoneWork + 24));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutFallingStoneWork + 24));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutFallingStoneWork + 24));
    neoBahamutFallingStoneRequest = GetDrawingOfSet(neoBahamutStoneModels[curStone->state], neoBahamutSet);
    battlePacketPointer = DrawEffectModel((ModelDrawRequest *)&neoBahamutFallingStoneRequest, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused) {
        curStone->y += curStone->stepY;
        if (curStone->y >= 0) {
            curStone->state = 0xffff;
        } else {
            curStone->stepY = (curStone->stepY * 0xfc0 >> 12) + 60;
            curStone->turnX++;
            curStone->turnY += 8;
            curStone->turnZ += 16;
            curStone->frame++;
        }
    }
}

/* WHAT IT DOES: Gives how far to the side something that falls is at a height.
 * HOW: A quarter of the height, so that the way is a slanting line that ends in the middle.
 * Entry: the height.
 * Exit: the distance along x. */
/* @implements 0x00493BCA ff7 SlantNeoBahamutFall */
int SlantNeoBahamutFall(int height)
{
    return height * -0x1388 / -0x4e20;
}

/* WHAT IT DOES: Starts the task that moves one actor with the block of ground.
 * HOW: The number of the actor is kept in the word that ends the task.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x00493BE0 ff7 StartNeoBahamutTargetRide */
void StartNeoBahamutTargetRide(s16 actor)
{
    s16 *rideState;

    rideState = (s16 *)(StartEffectTask((int)RunNeoBahamutTargetRide) * 32 + (int)&effectTasks[0].state);
    *rideState = actor;
}

/* WHAT IT DOES: Moves one actor up with the block of ground and lets it fall down again.
 * HOW: Rises by 5000 in 45 frames, then from 0 by 20,000 in 100, as the picture changes. Stays
 *      at height 0 for 320 frames. 30 frames later it is put 20,000 up and falls faster up to a
 *      limit, on the same slanting way as the stones, until it is on the ground. At the end its
 *      own place is put back.
 * Entry: none; reads the running effect task; its state is the actor.
 * Exit: the actor's place is set. */
/* @implements 0x00493C0D ff7 RunNeoBahamutTargetRide */
void RunNeoBahamutTargetRide(void)
{
    ActorState *actor;
    int part;
    EffectTask *ride;
    int time;

    ride = &effectTasks[currentEffectTask];
    actor = &battleActorStates[ride->state];
    if (!(neoBahamutTargetRideWorkReady & 1)) {
        neoBahamutTargetRideWorkReady |= 1;
        neoBahamutTargetRideWork = (PointWork *)GetScratchpad(0);
    }
    if (battlePaused) {
    } else {
        if (!ride->frame) {
            ride->x = actor->x;
            ride->y = actor->y;
            ride->z = actor->z;
        }
        time = ride->frame;
        if (time < 45) {
            part = (time << 12) / 45;
            actor->y = part * -0x1388 >> 12;
        } else {
            time -= 45;
            if (time < 100) {
                part = (time << 12) / 100;
                actor->y = part * -0x4e20 >> 12;
            } else {
                time -= 100;
                if (time < 320) {
                    if (!time) {
                        actor->y = 0;
                    }
                } else {
                    time -= 320;
                    if (time < 30) {
                    } else {
                        time -= 30;
                        if (time < 40) {
                            if (!time) {
                                ride->stepY = 0;
                                actor->y += 0xb1e0;
                            }
                            if (actor->y < 0) {
                                actor->y += ride->stepY;
                                ride->stepY = (ride->stepY * 0xfc0 >> 12) + 60;
                                neoBahamutTargetRideWork->x = SlantNeoBahamutFall(actor->y);
                                neoBahamutTargetRideWork->y = 0;
                                neoBahamutTargetRideWork->z = 0;
                                PsxApplyMatrixSV((PsxMatrix *)&neoBahamutSceneMatrix, (EffectScratchVector *)neoBahamutTargetRideWork, neoBahamutTargetRideWork);
                                actor->x = ride->x + neoBahamutTargetRideWork->x;
                                actor->z = ride->z + neoBahamutTargetRideWork->z;
                            } else {
                                actor->y = 0;
                            }
                        } else {
                            *(Block8 *)((char *)actor + 358) = *(Block8 *)((char *)ride + 4);
                            ride->state = 0xffff;
                            return;
                        }
                    }
                }
            }
        }
        ride->frame++;
    }
}

/* WHAT IT DOES: Starts the yellow rays at the place from which the stones and the targets fall.
 * HOW: One a frame for 40 frames, 5000 to the side and 20,000 up, with a chance direction and
 *      length.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00493EB9 ff7 StartNeoBahamutYellowRays */
void StartNeoBahamutYellowRays(void)
{
    int thisChanceLength;
    int chanceDirection;
    MovingEffectTask *ray;
    int curAmount;
    EffectTask *starter;

    starter = &effectTasks[currentEffectTask];
    if (battlePaused) {
        return;
    }
    curAmount = (starter->frame * 256 & 0xff) + 256;
    while (curAmount >= 256) {
        ray = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunNeoBahamutYellowRay)];
        ray->state = starter->frame;
        ray->x = 0xec78;
        ray->y = 0xb1e0;
        ray->z = 0;
        ray->stepY = 0;
        ray->stepX = 0;
        if (0) {
            chanceDirection = 0x600;
        } else {
            chanceDirection = rand() % 0x800 - 512;
        }
        ray->stepZ = chanceDirection;
        if (0) {
            thisChanceLength = 0x1800;
        } else {
            thisChanceLength = rand() % 0x1000 + 0x800;
        }
        ray->valueD = thisChanceLength;
        curAmount -= 256;
    }
    starter->frame++;
    if (starter->frame >= 40) {
        starter->state = 0xffff;
    }
}

/* WHAT IT DOES: Draws one yellow ray.
 * HOW: A triangle that is turned on the screen, grey at the middle and yellow at its two other
 *      corners. Gets longer for 5 frames and shrinks for 5. None lasts longer than 40 frames
 *      after the first one was started.
 * Entry: none; reads the running effect task; its state is the frame it was started in.
 * Exit: nothing. */
/* @implements 0x00494001 ff7 RunNeoBahamutYellowRay */
void RunNeoBahamutYellowRay(void)
{
    PsxShadedQuad *packet;
    int theProgress;
    ShownEffectTask *ray;
    int time;

    ray = (ShownEffectTask *)&effectTasks[currentEffectTask];
    if (!(neoBahamutYellowRayWorkReady & 1)) {
        neoBahamutYellowRayWorkReady |= 1;
        neoBahamutYellowRayWork = (ScaleWork *)GetScratchpad(0);
    }
    time = ray->frame;
    if (time < 5) {
        theProgress = (time << 12) / 5;
        neoBahamutYellowRayWork->scaleX = ray->valueD * theProgress >> 12;
    } else {
        time -= 5;
        if (time < 0) {
            neoBahamutYellowRayWork->scaleX = ray->valueD;
        } else {
            time = time;
            if (time < 5) {
                theProgress = (time << 12) / 5;
                neoBahamutYellowRayWork->scaleX = ray->valueD * (0x1000 - theProgress) >> 12;
            } else {
                ray->state = 0xffff;
                return;
            }
        }
    }
    PsxSetRotMatrix((PsxTurnMatrix *)neoBahamutSceneView);
    PsxSetTransMatrix((PsxMatrixNode *)neoBahamutSceneView);
    neoBahamutYellowRayWork->screenDepth = PsxRotTransPers((EffectScratchVector *)((int)ray + 4), (EffectScratchVector *)((int)neoBahamutYellowRayWork + 46), (int *)((int)neoBahamutYellowRayWork + 56), (int *)((int)neoBahamutYellowRayWork + 60));
    PsxRotMatrixYXZ((EffectScratchVector *)((int)ray + 12), (PsxMatrix *)((int)neoBahamutYellowRayWork + 16));
    PsxReadGeomOffset((int *)((int)neoBahamutYellowRayWork + 64), (int *)((int)neoBahamutYellowRayWork + 68));
    neoBahamutYellowRayWork->transX = neoBahamutYellowRayWork->screenX - neoBahamutYellowRayWork->centerX;
    neoBahamutYellowRayWork->transY = neoBahamutYellowRayWork->screenY - neoBahamutYellowRayWork->centerY;
    neoBahamutYellowRayWork->transZ = PsxReadGeomScreen();
    neoBahamutYellowRayWork->scaleZ = 0x1000;
    neoBahamutYellowRayWork->scaleY = 0x1000;
    PsxScaleMatrix((PsxMatrix *)((int)neoBahamutYellowRayWork + 16), neoBahamutYellowRayWork);
    PsxSetRotMatrix((PsxTurnMatrix *)((int)neoBahamutYellowRayWork + 16));
    PsxSetTransMatrix((PsxMatrixNode *)((int)neoBahamutYellowRayWork + 16));
    UpdateGteMatrices();
    packet = ProjectNeoBahamutRay();
    packet->colour0 = 0x32808080;
    packet->colour2 = 0x32208080;
    packet->colour1 = 0x32208080;
    DrawPsxPrimitive((PsxPacket *)packet);
    if (!battlePaused) {
        ray->frame++;
        if (ray->frame + ray->state >= 40) {
            ray->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Switches the shadows of the targets off, and at the next call back.
 * HOW: The first call keeps the display flags of every target and sets the bit that hides the
 *      shadow; the second puts the flags back. A switch remembers which one is next.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00494278 ff7 ToggleNeoBahamutTargetShadows */
void ToggleNeoBahamutTargetShadows(void)
{
    int slot;

    if (!neoBahamutShadowsOff) {
        for (slot = 0; slot < 10; slot++) {
            if (neoBahamutTargets & 1 << slot) {
                neoBahamutKeptDisplayFlags[slot] = battleActorStates[slot].displayFlags;
                battleActorStates[slot].displayFlags |= 0x10;
            }
        }
    } else {
        for (slot = 0; slot < 10; slot++) {
            if (neoBahamutTargets & 1 << slot) {
                battleActorStates[slot].displayFlags = neoBahamutKeptDisplayFlags[slot];
            }
        }
    }
    neoBahamutShadowsOff ^= 1;
}
