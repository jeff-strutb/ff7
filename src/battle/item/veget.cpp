#include "game.h"

/* WHAT IT DOES: Loads the models of the eight kinds of greens.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for 16 models of the folder ITEM/VEGET with keep kind 0: each kind twice, the second
 *      time in a form that can fade.
 * Entry: nothing.
 * Exit: the set of the greens is loaded. */
/* @implements 0x00514680 ff7 LoadGreensEffect */
void LoadGreensEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !greensSet) {
        myDrawingCount = 16;
        drawings = greensFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("ITEM/VEGET", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&greensSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of giving Gysahl Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 0 with model 8 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x00514710 ff7 StartGysahlGreensEffect */
void StartGysahlGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 0;
    greensFadeModel = 8;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the effect of giving Krakka Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 1 with model 9 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x0051473E ff7 StartKrakkaGreensEffect */
void StartKrakkaGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 1;
    greensFadeModel = 9;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the effect of giving Tantal Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 2 with model 10 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x0051476C ff7 StartTantalGreensEffect */
void StartTantalGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 2;
    greensFadeModel = 10;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the effect of giving Pahsana Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 3 with model 11 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x0051479A ff7 StartPahsanaGreensEffect */
void StartPahsanaGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 3;
    greensFadeModel = 11;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the effect of giving Curiel Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 4 with model 12 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x005147C8 ff7 StartCurielGreensEffect */
void StartCurielGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 4;
    greensFadeModel = 12;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the effect of giving Mimett Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 5 with model 13 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x005147F6 ff7 StartMimettGreensEffect */
void StartMimettGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 5;
    greensFadeModel = 13;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the effect of giving Reagan Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 6 with model 14 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x00514824 ff7 StartReaganGreensEffect */
void StartReaganGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 6;
    greensFadeModel = 14;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the effect of giving Sylkis Greens to a chocobo in battle.
 * HOW: Loads the models if needed and chooses model 7 with model 15 for the fade.
 * Entry: the mask of the targets and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x00514852 ff7 StartSylkisGreensEffect */
void StartSylkisGreensEffect(int targets, int user)
{
    LoadGreensEffect();
    greensModel = 7;
    greensFadeModel = 15;
    StartGreensOnTargets(targets, user);
}

/* WHAT IT DOES: Starts the greens for each target.
 * HOW: All targets begin on the same frame.
 * Entry: the mask of the targets and the actor that uses the item; the kind of greens is set
 *        already.
 * Exit: nothing. */
/* @implements 0x00514880 ff7 StartGreensOnTargets */
void StartGreensOnTargets(int targets, int user)
{
    greensFading = 0;
    ForEachTarget(targets, user, 0, (int)ThrowGreensToTarget);
}

/* WHAT IT DOES: Starts the throw of greens from the user to the front of one target.
 * HOW: The greens start at the body of the user and go to a point 300 units before the edge of
 *      the target's body, a sixteenth of the way in a frame. They rise by 200 a frame at first,
 *      and the fall is worked out so that they reach the ground after 14 frames; 2800 stands
 *      for the 14 rises.
 * Entry: the target and the actor that uses the item.
 * Exit: nothing. */
/* @implements 0x005148A6 ff7 ThrowGreensToTarget */
void ThrowGreensToTarget(int targetArg, int user)
{
    MovingEffectTask *greens;

    if (!(greensThrowWorkReady & 1)) {
        greensThrowWorkReady |= 1;
        greensThrowWork = (PointWork *)GetScratchpad(0);
    }
    greens = (MovingEffectTask *)&effectTasks[StartEffectTask((int)RunThrownGreens)];
    greens->state = targetArg;
    GetActorBonePosition(user, battleActorStates[user].centerPart, greensThrowWork);
    *(Block8 *)((char *)greens + 4) = *(Block8 *)greensThrowWork;
    greensThrowWork->secondX = battleActorStates[targetArg].x - (PsxSin(battleActorStates[targetArg].turnY) * (battleActorStates[targetArg].bodyRadius + 300) >> 12);
    greensThrowWork->secondY = 0;
    greensThrowWork->secondZ = battleActorStates[targetArg].z - (PsxCos(battleActorStates[targetArg].turnY) * (battleActorStates[targetArg].bodyRadius + 300) >> 12);
    greens->stepX = (greensThrowWork->secondX - greensThrowWork->x) / 16;
    greens->stepY = 0xff38;
    greens->stepZ = (greensThrowWork->secondZ - greensThrowWork->z) / 16;
    greens->target = (0xaf0 - greensThrowWork->y) * 2 / 196;
    greens->valueD = 0;
    greens->stepC = 0;
    greens->valueC = 0;
}

/* WHAT IT DOES: Moves and draws the greens: they fly to the target, bounce, lie there and fade.
 * HOW: For 15 frames they fly in a bow. Then they bounce for 4 frames at a quarter of the
 *      speed, with five puffs of dust and a sound, and lie still for 10 frames after five more
 *      puffs. For 10 frames they fade with the second form of the model. Then the target shows
 *      its hit and the task ends. A shadow is drawn under them on the ground with the shared
 *      shadow model and fades with them. The fade is one value for all greens in the air.
 *      Nothing moves while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00514A77 ff7 RunThrownGreens */
void RunThrownGreens(void)
{
    int thePuff;
    MovingEffectTask *greens;
    int theTime;
    int angle;

    greens = (MovingEffectTask *)&effectTasks[currentEffectTask];
    if (!(greensWorkReady & 1)) {
        greensWorkReady |= 1;
        greensWork = (GreensWork *)GetScratchpad(0);
    }
    if (battleResources) {
        greensShadowRequest = *(int *)((char *)battleResources + 8);
    } else {
        greensShadowRequest = 0;
    }
    greensModelRequest = GetDrawingOfSet(greensModel, greensSet);
    greensModelFlags = 128;
    greensModelFade = 0;
    greensShadowFade = 0;
    if (greensFading) {
        greensModelFlags = 136;
        greensModelRequest = GetDrawingOfSet(greensFadeModel, greensSet);
    }
    PsxRotMatrix((EffectScratchVector *)((int)greens + 20), (PsxTurnMatrix *)((int)greensWork + 8));
    greensShadowX = greens->x;
    greensWork->matrixX = greensShadowX;
    greensWork->matrixY = greens->y;
    greensShadowZ = greens->z;
    greensWork->matrixZ = greensShadowZ;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, (char *)((int)greensWork + 8), (PsxMatrixNode *)((int)greensWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)greensWork + 8));
    PsxSetTransMatrix((PsxMatrixNode *)((int)greensWork + 8));
    PsxSetFarColour(0, 0, 0);
    greensPacketPointer = DrawEffectModel((ModelDrawRequest *)&greensModelRequest, battleOrderingTable + 112, 12, greensPacketPointer);
    greensShadowY = 0;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, greensShadowMatrix, (PsxMatrixNode *)((int)greensWork + 8));
    PsxSetRotMatrix((PsxTurnMatrix *)((int)greensWork + 8));
    PsxSetTransMatrix((PsxMatrixNode *)((int)greensWork + 8));
    greensPacketPointer = DrawEffectModel((ModelDrawRequest *)&greensShadowRequest, battleOrderingTable + 0x4078, 0, greensPacketPointer);
    if (!battlePaused) {
        theTime = greens->frame;
        if (theTime < 15) {
            greens->x += greens->stepX;
            greens->y += greens->stepY;
            greens->z += greens->stepZ;
            greens->stepY += greens->target;
        } else {
            theTime -= 15;
            if (theTime < 4) {
                if (!theTime) {
                    greens->stepX = greens->stepX / 4;
                    greens->stepY = 0xffc4;
                    greens->stepZ = greens->stepZ / 4;
                    for (thePuff = 0; thePuff < 5; thePuff++) {
                        angle = (thePuff << 12) / 5 + rand() % 819;
                        greensWork->dustX = greens->x + (PsxSin(angle) * 100 >> 12);
                        greensWork->dustY = 0;
                        greensWork->dustZ = greens->z + (PsxCos(angle) * 100 >> 12);
                        StartDustPuff((int)greensWork, 0x1000, 0x1000);
                    }
                    PlayEffectSound(32, GetSoundPan((EffectScratchVector *)((int)greens + 4)), 204);
                }
                greens->x += greens->stepX;
                greens->y += greens->stepY;
                greens->z += greens->stepZ;
                greens->stepY += 30;
            } else {
                theTime -= 4;
                if (theTime < 10) {
                    if (!theTime) {
                        for (thePuff = 0; thePuff < 5; thePuff++) {
                            angle = (thePuff << 12) / 5 + rand() % 819;
                            greensWork->dustX = greens->x + (PsxSin(angle) * 100 >> 12);
                            greensWork->dustY = 0;
                            greensWork->dustZ = greens->z + (PsxCos(angle) * 100 >> 12);
                            StartDustPuff((int)greensWork, 0x1000, 0x1000);
                        }
                        greens->y = 0;
                    }
                } else {
                    theTime -= 10;
                    if (theTime < 10) {
                        if (!theTime) {
                            greensFading = 1;
                        }
                        greensShadowFade = (theTime << 12) / 10;
                        greensModelFade = greensShadowFade;
                    } else {
                        ShowTargetHit(greens->state);
                        greens->state = 0xffff;
                        return;
                    }
                }
            }
        }
        greens->frame++;
    }
}
