#include "game.h"

/* WHAT IT DOES: Starts the effect of limit attack 58, Cait Sith's Toy Soldier, with its targets
 *      and its actor.
 * HOW: Hands its values on.
 * Entry: the target mask and the actor that acts.
 * Exit: always 0. */
/* @implements 0x005D7690 ff7 StartLimitEffect58 */
int StartLimitEffect58(int targets, int actor)
{
    StartToySoldierTasks(targets, actor);
    return 0;
}

/* WHAT IT DOES: Starts the tasks of the Toy Soldier and notes its targets and its actor.
 * HOW: One task changes the packet buffers, another sets the scene in the next frame.
 * Entry: the target mask and the actor that acts.
 * Exit: nothing; the tasks are started. */
/* @implements 0x005D76A7 ff7 StartToySoldierTasks */
void StartToySoldierTasks(int targets, int actor)
{
    effectPacketTask = (int *)(StartEffectTask((int)SwapEffectPacketBuffer) * 32 + (int)&effectTasks[0].state);
    StartEffectTask((int)PlaceToySoldiers);
    toySoldierTargets = targets;
    toySoldierActor = actor;
}

/* WHAT IT DOES: Finds the place and the direction of the row of toy soldiers and starts their
 *      march.
 * HOW: The direction goes from the actor to the middle of the targets. The row starts 330
 *      before the actor and moves 45 a frame. The matrix for the flashes of their guns gets the
 *      same turn and a scale of 4.
 * Entry: none; works on the running task.
 * Exit: nothing; the task of the march is started. */
/* @implements 0x005D76E8 ff7 PlaceToySoldiers */
void PlaceToySoldiers(void)
{
    MovingEffectTask *task;
    int direction;
    s16 thisTurn[2];
    s16 turnZ;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    task = (MovingEffectTask *)&effectTasks[currentEffectTask];
    task->state = 0xffff;
    GetActorBonePosition(toySoldierActor, battleActorStates[toySoldierActor].centerPart, (PointWork *)&toySoldierActorX);
    GetTargetsCentre(toySoldierTargets, (PointWork *)&toySoldierTargetsX);
    direction = PsxArcTan(toySoldierActorX - toySoldierTargetsX, toySoldierActorZ - toySoldierTargetsZ);
    direction = 0x1000 - (direction + 0x800);
    task = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunToySoldiers)];
    *(Block8 *)((char *)task + 4) = *(Block8 *)&toySoldierActorX;
    task->x += -(PsxSin(direction) * 330 >> 12);
    task->y = 0;
    task->z += PsxCos(direction) * 330 >> 12;
    task->valueA = 0x800 - direction;
    task->stepX = -(PsxSin(direction) * 45 >> 12);
    task->stepZ = PsxCos(direction) * 45 >> 12;
    thisTurn[0] = 0;
    thisTurn[1] = 0x800 - direction;
    turnZ = 0;
    PsxRotMatrix((EffectScratchVector *)thisTurn, (PsxTurnMatrix *)toySoldierMatrix);
    scaleZ = 0x4000;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)toySoldierMatrix, (ScaleWork *)&scaleX);
}

/* WHAT IT DOES: Runs the march and the shots of the toy soldiers frame by frame.
 * HOW: Frame 4 shows the soldiers. They walk from frame 26 to 38 with three steps to be heard.
 *      They shoot at frame 58, at 60 every target is hit and gets a hit mark, at 70 the
 *      soldiers leave and at 75 the task ends.
 * Entry: none; works on the running task.
 * Exit: nothing; the soldiers move, and messages go to the battle. */
/* @implements 0x005D789E ff7 RunToySoldiers */
void RunToySoldiers(void)
{
    MovingEffectTask *thisTask;
    int flashTask;
    int target;
    ImpactRecord *message;

    if (battlePaused) {
    } else {
        thisTask = (MovingEffectTask *)&effectTasks[currentEffectTask];
        if (thisTask->frame == 4) {
            message = NewEffectMessage(1);
            *(Block8 *)((char *)message + 4) = *(Block8 *)((char *)thisTask + 4);
            message->angle = thisTask->valueA;
        }
        if (thisTask->frame >= 26 && thisTask->frame < 39) {
            summonActorX += thisTask->stepX;
            summonActorZ += thisTask->stepZ;
            toySoldierMatrixX = summonActorX;
            toySoldierMatrixY = 0;
            toySoldierMatrixZ = summonActorZ;
        }
        if (thisTask->frame == 28 || (thisTask->frame == 33 || thisTask->frame == 38)) {
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&summonActorX), 204);
        }
        if (thisTask->frame == 58) {
            flashTask = StartEffectTask((int)DrawToySoldierFlashes) * 32 + (int)&effectTasks[0].state;
            PlayEffectSound(32, GetSoundPan((EffectScratchVector *)&summonActorX), 454);
        }
        if (thisTask->frame == 70) {
            NewEffectMessage(2);
        }
        if (thisTask->frame == 60) {
            for (target = 0; target < 10; target++) {
                if (toySoldierTargets & 1 << target) {
                    ShowTargetHit(target);
                    StartHitMark(target, rand() % 2 * 256 | 0x29);
                }
            }
        }
        if (thisTask->frame >= 75) {
            thisTask->state = 0xffff;
        }
        thisTask->frame++;
    }
}

/* WHAT IT DOES: Draws the flashes of the six guns of the toy soldiers.
 * HOW: Each gun has a state: 1 waits, 0 is over, and above that it is the row of the picture
 *      with the frames in the low bits. A waiting gun starts at random, at the latest in frame
 *      3, with one of six pictures that stays for two frames. The task ends after frame 4. The
 *      states are never set back to 1, so nothing here lets the guns shoot a second time.
 * Entry: none; works on the running task.
 * Exit: nothing; the flashes are drawn and their states changed. */
/* @implements 0x005D7A94 ff7 DrawToySoldierFlashes */
void DrawToySoldierFlashes(void)
{
    EffectTask *task;
    int unused;
    int gunMatrix[9];
    int chance;
    int gunVal;

    toySoldierFlashTexture = GetBattleTexture(1, battleResources);
    task = &effectTasks[currentEffectTask];
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, toySoldierMatrix, (PsxMatrixNode *)toySoldierViewMatrix);
    for (gunVal = 0; gunVal < 6; gunVal++) {
        if (toySoldierGunStates[gunVal]) {
            if (toySoldierGunStates[gunVal] == 1) {
                chance = rand() % 2;
                if (chance || task->frame >= 3) {
                    toySoldierGunStates[gunVal] = (rand() % 6 + 1) * 32;
                }
            } else {
                toySoldierFlashColumn = toySoldierGunStates[gunVal] & ~0xf;
                toySoldierGunX = toySoldierGunPlaces[gunVal];
                toySoldierGunY = -50;
                toySoldierGunZ = -110;
                PsxCompMatrix((PsxMatrix *)toySoldierViewMatrix, toySoldierGunMatrix, (PsxMatrixNode *)gunMatrix);
                PsxSetRotMatrix((PsxTurnMatrix *)toySoldierGunMatrix);
                PsxSetTransMatrix((PsxMatrixNode *)gunMatrix);
                DrawEffectSprite((SpriteRectRequest *)toySoldierFlashSprite, battleOrderingTable + 112, 12, 0);
                if (!battlePaused) {
                    toySoldierGunStates[gunVal]++;
                }
                if ((toySoldierGunStates[gunVal] & 0xf) >= 2) {
                    toySoldierGunStates[gunVal] = 0;
                }
            }
        }
    }
    if (task->frame >= 4) {
        task->state = 0xffff;
    }
    if (battlePaused) {
    } else {
        task->frame++;
    }
}
