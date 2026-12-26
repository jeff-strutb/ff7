#include "game.h"

/* WHAT IT DOES: Loads the picture of the smoke for the Smoke Bomb.
 * HOW: Does nothing when the battle's resources are missing or the set is there already. Asks
 *      for the one sprite of the folder ITEM/KEMURI with keep kind 0.
 * Entry: nothing.
 * Exit: the set of the smoke is loaded. */
/* @implements 0x00465810 ff7 LoadSmokeBombEffect */
void LoadSmokeBombEffect(void)
{
    int myDrawingCount;
    int folderPath[50];
    int resourcePart;
    int request[3];
    TextureSetOptions *setOptions;
    void *drawings;

    if (battleResources && !smokeBombSet) {
        myDrawingCount = 1;
        drawings = smokeBombFiles;
        resourcePart = battleResources->drawingPool;
        setOptions = (TextureSetOptions *)request;
        InitDrawingSetRequest(setOptions);
        setOptions->keepKind = 0;
        setOptions->folder = MakeBattleDataPath("ITEM/KEMURI", folderPath);
        LoadDrawingSet((void *)myDrawingCount, drawings, setOptions, (int *)&smokeBombSet, (void *)resourcePart);
    }
}

/* WHAT IT DOES: Starts the effect of the item Smoke Bomb.
 * HOW: Loads the smoke if needed and starts it.
 * Entry: the mask of the targets and the actor that uses the item; neither is used.
 * Exit: nothing. */
/* @implements 0x004658A0 ff7 StartSmokeBombEffect */
void StartSmokeBombEffect(int targets, int user)
{
    LoadSmokeBombEffect();
    StartSmokeBombTask(targets, user);
}

/* WHAT IT DOES: Starts the smoke of the Smoke Bomb with its sound.
 * HOW: Starts one task and plays the sound in the middle.
 * Entry: the mask of the targets and the actor that uses the item; neither is used.
 * Exit: nothing. */
/* @implements 0x004658BA ff7 StartSmokeBombTask */
void StartSmokeBombTask(int targets, int user)
{
    StartEffectTask((int)RunSmokeBomb);
    PlayEffectSound(32, 64, 609);
}

/* WHAT IT DOES: Fills the screen with smoke for 30 frames.
 * HOW: Starts seven puffs a frame at random places of a field 320 wide and 92 high on the
 *      screen. The places belong to the screen, not to the battle. Ends on frame 30; halts
 *      while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x004658DD ff7 RunSmokeBomb */
void RunSmokeBomb(void)
{
    EffectTask *thePuff;
    int index;
    EffectTask *smoke;

    smoke = &effectTasks[currentEffectTask];
    if (battlePaused) {
    } else {
        if (smoke->frame < 30) {
            for (index = 0; index < 7; index++) {
                thePuff = &effectTasks[StartEffectTask((int)DrawSmokePuff)];
                thePuff->x = rand() % 320 - 160;
                thePuff->y = rand() % 92 - 120;
            }
        } else {
            smoke->state = 0xffff;
        }
        smoke->frame++;
    }
}

/* WHAT IT DOES: Draws one puff of the Smoke Bomb.
 * HOW: Places the sprite straight in front of the camera, at four times the distance of the
 *      screen, with its place on the screen multiplied by four to match. All puffs share one
 *      fixed place in the depth table. The task ends after the last frame of the sprite; the
 *      frame stands still while the battle is paused.
 * Entry: none; reads the running effect task.
 * Exit: nothing. */
/* @implements 0x00465999 ff7 DrawSmokePuff */
void DrawSmokePuff(void)
{
    EffectTask *puff;

    puff = &effectTasks[currentEffectTask];
    smokePuffAnimation = GetSecondOfSet(0, smokeBombSet);
    smokePuffTexture = GetSpriteOfSet(0, smokeBombSet);
    smokePuffMatrixX = puff->x * 4;
    smokePuffMatrixY = puff->y * 4;
    smokePuffMatrixZ = PsxReadGeomScreen() * 4;
    PsxSetRotMatrix((PsxTurnMatrix *)smokePuffMatrix);
    PsxSetTransMatrix((PsxMatrixNode *)smokePuffMatrix);
    smokePuffFrame = puff->frame;
    smokePacketPointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&smokePuffAnimation, battleOrderingTable + 0x4084, 0, smokePacketPointer);
    if (!battlePaused && smokePuffAnimation) {
        puff->frame++;
        if (puff->frame >= smokePuffAnimation->kind->frameCount) {
            puff->state = 0xffff;
        }
    }
}
