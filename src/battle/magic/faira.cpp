#include "game.h"

/* WHAT IT DOES: Loads the models for the spell Fire2.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for eight models of flames from the folder MAGIC/FAIRA with keep kind 0; they are the
 *      eight pictures of one movement.
 * Entry: nothing.
 * Exit: the set of the effect is loaded. */
/* @implements 0x005B93F0 ff7 LoadFire2Effect */
void LoadFire2Effect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !fire2Set) {
        myDrawingCount = 8;
        drawings = fire2Files;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("MAGIC/FAIRA", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&fire2Set, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the spell Fire2.
 * HOW: Loads the models if needed, begins with the first of them and starts the effect.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B9480 ff7 StartFire2Effect */
void StartFire2Effect(int targets, int user)
{
    LoadFire2Effect();
    fire2ModelNumber = 0;
    StartFire2OnTargets(targets, user);
}

/* WHAT IT DOES: Starts Fire2 on all targets at once, with one sound at the middle of them.
 * HOW: No pause between the targets.
 * Entry: the mask of the targets and the actor that casts the spell.
 * Exit: nothing. */
/* @implements 0x005B94A4 ff7 StartFire2OnTargets */
void StartFire2OnTargets(int targets, int user)
{
    ForEachTarget(targets, user, 0, (int)StartFire2OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 10);
}

/* WHAT IT DOES: Starts the flames of Fire2 on one actor and shows its hit at once.
 * HOW: The flames stand on the ground under the body part that effects are aimed at. Their size
 *      goes with the scaled radius of the actor, held to 0x7FFF.
 * Entry: the actor.
 * Exit: nothing. */
/* @implements 0x005B94D9 ff7 StartFire2OnTarget */
void StartFire2OnTarget(int target)
{
    EffectTask *flames;
    int unused;
    int size;

    flames = &effectTasks[StartEffectTask((int)DrawFire2Flames)];
    GetActorBonePosition(target, battleActorStates[target].centerPart, (PointWork *)((int)flames + 4));
    flames->y = 0;
    size = GetActorScaledRadius(target);
    flames->stepX = size <= 0x7fff ? size : 0x7fff;
    ShowTargetHit(target);
}

/* WHAT IT DOES: Draws the flames of Fire2 round an actor.
 * HOW: Each frame the next of the eight models is drawn; the counter is shared, so with several
 *      targets each of them skips models. The flames light up in 8 frames, stay for 8 and fade
 *      in 8. The bit of the blending changes with every eight frames. The texture shifts come
 *      from a table that nothing fills.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x005B9569 ff7 DrawFire2Flames */
void DrawFire2Flames(void)
{
    int notUsed;
    EffectTask *flames;
    int viewMatrixNow[8];
    int modelNumbers;
    int secondModelHeld;
    int model2;
    int fourthModel;
    int curFifthModel;
    int sixthModel;
    int curSeventhModel;
    int eighthModel;
    int unused[4];
    ModelDrawRequest *request;
    int scaleX;
    int curScaleY;
    int scaleZ;
    int unusedKept;

    flames = &effectTasks[currentEffectTask];
    request = (ModelDrawRequest *)GetScratchpad(0);
    modelNumbers = 0;
    secondModelHeld = 1;
    model2 = 2;
    fourthModel = 3;
    curFifthModel = 4;
    sixthModel = 5;
    curSeventhModel = 6;
    eighthModel = 7;
    PsxRotMatrixYXZ((EffectScratchVector *)fire2Turn, (PsxMatrix *)fire2Matrix);
    scaleZ = flames->stepX;
    curScaleY = scaleZ;
    scaleX = curScaleY;
    PsxScaleMatrix((PsxMatrix *)fire2Matrix, (ScaleWork *)&scaleX);
    fire2PlaceX = flames->x;
    fire2PlaceY = flames->y;
    fire2PlaceZ = flames->z;
    PsxCompMatrix((PsxMatrix *)battleCameraMatrix, fire2Matrix, (PsxMatrixNode *)viewMatrixNow);
    PsxSetRotMatrix((PsxTurnMatrix *)viewMatrixNow);
    PsxSetTransMatrix((PsxMatrixNode *)viewMatrixNow);
    request->model = GetDrawingOfSet(*(int *)((char *)&modelNumbers + fire2ModelNumber * 4), fire2Set);
    request->flags = 8;
    request->textureScroll = fire2TextureShifts[flames->frame & 3];
    if (flames->frame < 8) {
        request->fade = (flames->frame + 1) * 14;
    } else if (flames->frame < 16) {
        request->fade = 128;
    } else if (flames->frame < 24) {
        request->fade = 128 - (flames->frame - 15) * 14;
    } else {
        flames->state = 0xffff;
        return;
    }
    request->texturePage = flames->frame >> 3 & 1 | 0x20;
    request->palette = 0;
    fire2PacketPointer = DrawEffectModel(request, battleOrderingTable + 112, 12, fire2PacketPointer);
    if (!battlePaused) {
        flames->frame++;
        fire2ModelNumber = fire2ModelNumber + 1 & 7;
    }
}
