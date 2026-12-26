#include "game.h"

/* WHAT IT DOES: Loads the sprites of the attacks W-Laser and Hidden Artillery.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for four sprites of the folder SPECIAL/WLASER with keep kind 0: the beam, a round light,
 *      a picture of the shared sheet and an explosion.
 * Entry: nothing.
 * Exit: the set of the attack is loaded. */
/* @implements 0x00538FB0 ff7 LoadTwinLaserEffect */
void LoadTwinLaserEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !twinLaserSet) {
        myDrawingCount = 4;
        drawings = twinLaserFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("SPECIAL/WLASER", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&twinLaserSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the attacks W-Laser of Jenova BIRTH and the Flower Prong
 *      and Hidden Artillery of the Hundred Gunner.
 * HOW: Hands on to the routine that loads and starts it.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00539040 ff7 StartTwinLaserEffect */
void StartTwinLaserEffect(int targets, int user)
{
    StartTwinLaserOnTargets(targets, user);
}

/* WHAT IT DOES: Loads the set if needed and fires at each target with the sound.
 * HOW: The targets follow each other after four frames. The sound comes from the attacker.
 * Entry: the mask of the targets and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00539055 ff7 StartTwinLaserOnTargets */
void StartTwinLaserOnTargets(int targets, int user)
{
    LoadTwinLaserEffect();
    ForEachTarget(targets, user, 4, (int)FireTwinLaserAtTarget);
    PlayBattleSoundAtActor(58, user, 0);
}

/* WHAT IT DOES: Starts the two beams at one target.
 * HOW: Notes the middle of the target, its number and the attacker.
 * Entry: the target and the actor that attacks.
 * Exit: nothing. */
/* @implements 0x00539087 ff7 FireTwinLaserAtTarget */
void FireTwinLaserAtTarget(int targetArg, s16 user)
{
    EffectTask *task;

    task = &effectTasks[StartEffectTask((int)RunTwinLaser)];
    GetActorBonePosition(targetArg, battleActorStates[targetArg].centerPart, (PointWork *)((int)task + 12));
    task->target = targetArg;
    task->otherActor = user;
}

/* WHAT IT DOES: Runs the two beams at one target and the hit.
 * HOW: On the first frame one beam leaves the seventh and one the eighth attach part of the
 *      attacker. From frame 4 to 7 one round light a frame flashes within 400 units of the
 *      target, and from frame 8 to 15 a picture of the shared sheet and an explosion a frame
 *      within 600. On frame 10 the target shows its hit with its sound. Ends on frame 35. Halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005390E4 ff7 RunTwinLaser */
void RunTwinLaser(void)
{
    int notUsed[13];
    MovingEffectTask *part;
    int theUnused;
    s16 muzzle;
    int unused;
    MovingEffectTask *shot;

    shot = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (!shot->frame) {
            for (muzzle = 6; muzzle < 8; muzzle++) {
                part = (MovingEffectTask *)&effectTasks[StartEffectTask((int)DrawTwinLaserBeam)];
                GetActorBonePosition(shot->otherActor, *(s8 *)((char *)battleActorStates + shot->otherActor * 6892 + muzzle + 43), (PointWork *)((int)part + 4));
                part->stepX = shot->stepX;
                part->stepY = shot->stepY;
                part->stepZ = shot->stepZ;
            }
        }
        if (shot->frame >= 4 && shot->frame < 8) {
            part = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawTwinLaserPicture)];
            part->x = shot->stepX + rand() % 800 + (-400);
            part->y = shot->stepY + rand() % 800 + (-400);
            part->z = shot->stepZ + rand() % 800 + (-400);
            part->stepC = 0;
        }
        if (shot->frame >= 8 && shot->frame < 16) {
            part = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawTwinLaserPicture)];
            part->x = shot->stepX + rand() % 0x4b0 + (-600);
            part->y = shot->stepY + rand() % 0x4b0 + (-600);
            part->z = shot->stepZ + rand() % 0x4b0 + (-600);
            part->stepC = 1;
            part = (MovingEffectTask *)&drawTasks[StartDrawTask((int)DrawTwinLaserPicture)];
            part->x = shot->stepX + rand() % 0x4b0 + (-600);
            part->y = shot->stepY + rand() % 0x4b0 + (-600);
            part->z = shot->stepZ + rand() % 0x4b0 + (-600);
            part->stepC = 2;
        }
        if (shot->frame == 10) {
            ShowTargetHit(shot->target);
            PlayBattleSoundAtActor(250, shot->target, 0);
        }
        shot->frame++;
        if (shot->frame == 35) {
            shot->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one of three short pictures at the target: a round light, a picture of
 *      the shared sheet or an explosion.
 * HOW: A sprite that faces the camera at twice its size. Number 1 takes its texture from the
 *      third effect sheet of the battle. It ends after its last picture. Nothing moves while
 *      the battle is paused.
 * Entry: none; reads the running draw task.
 * Exit: nothing. */
/* @implements 0x005393F2 ff7 DrawTwinLaserPicture */
void DrawTwinLaserPicture(void)
{
    PictureEffectTask *task;

    task = (PictureEffectTask *)&drawTasks[currentDrawTask];
    PlaceScaledBillboard((EffectScratchVector *)((int)task + 4), 0x2000, 0);
    twinLaserPictureAnimation = GetSecondOfSet(twinLaserPictureNumbers[task->pictureIndex], twinLaserSet);
    if (task->pictureIndex != 1) {
        twinLaserPictureTexture = GetSpriteOfSet(twinLaserPictureNumbers[task->pictureIndex], twinLaserSet);
    } else {
        twinLaserPictureTexture = GetBattleTexture(3, battleResources);
    }
    twinLaserPictureFrame = task->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&twinLaserPictureAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (!battlePaused && twinLaserPictureAnimation) {
        task->frame++;
        if (task->frame == twinLaserPictureAnimation->kind->frameCount) {
            task->state = 0xffff;
        }
    }
}

/* WHAT IT DOES: Draws one beam from the attacker to the target.
 * HOW: The sprite is laid along the way and stretched to its length; 2000 is the length of the
 *      sprite. Its width is four times the normal one. It ends after its last picture. Nothing
 *      moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00539500 ff7 DrawTwinLaserBeam */
void DrawTwinLaserBeam(void)
{
    int turnMatrix[4];
    int curPlaceXY[2];
    int onePlaceZ[2];
    s16 way[2];
    s16 theWayZ;
    MovingEffectTask *running;
    int directionMatrix[8];
    int viewMatrix[8];
    s16 length;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    running = (MovingEffectTask *)&effectTasks[currentEffectTask];
    twinLaserBeamAnimation = GetSecondOfSet(0, twinLaserSet);
    twinLaserBeamTexture = GetSpriteOfSet(0, twinLaserSet);
    way[0] = running->stepX - running->x;
    way[1] = running->stepY - running->y;
    theWayZ = running->stepZ - running->z;
    length = PsxSquareRoot0(way[0] * way[0] + way[1] * way[1] + theWayZ * theWayZ);
    BuildDirectionMatrix((PsxMatrix *)way, (PsxMatrix *)directionMatrix);
    PsxRotMatrix((EffectScratchVector *)twinLaserBeamAngles, (PsxTurnMatrix *)turnMatrix);
    PsxMulMatrix0((PsxMatrix *)directionMatrix, (PsxMatrix *)turnMatrix, (PsxTurnMatrix *)turnMatrix);
    scaleX = (length << 12) / 0x7d0;
    scaleZ = 0x4000;
    curScaleY = scaleZ;
    PsxScaleMatrix((PsxMatrix *)turnMatrix, (ScaleWork *)&scaleX);
    *(int *)((char *)curPlaceXY + 2) = running->x;
    *(int *)((char *)curPlaceXY + 6) = running->y;
    *(int *)((char *)onePlaceZ + 2) = running->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)turnMatrix, (PsxMatrixNode *)viewMatrix);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrix);
    twinLaserBeamFrame = running->frame;
    battlePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&twinLaserBeamAnimation, battleOrderingTable + 112, 12, battlePacketPointer);
    if (battlePaused) {
    } else if (twinLaserBeamAnimation) {
        running->frame++;
        if (running->frame == twinLaserBeamAnimation->kind->frameCount) {
            running->state = 0xffff;
        }
    }
}
