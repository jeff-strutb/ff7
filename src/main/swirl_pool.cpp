#include "game.h"

/* WHAT IT DOES: Frees the four copies of the screen that the battle swirl can use.
 * HOW: Hands the whole list of four places over. No place in the program calls it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041A000 ff7 FreeSwirlShots */
void FreeSwirlShots(void)
{
    FreeSceneShots(4, (BattleResources *)swirlShots);
}

/* WHAT IT DOES: Frees one of the four copies of the screen for the battle swirl.
 * HOW: Each place takes 292 bytes. A number outside 0 to 3 is ignored.
 * Entry: number of the copy.
 * Exit: nothing. */
/* @implements 0x0041A014 ff7 FreeSwirlShot */
void FreeSwirlShot(int shotNumber)
{
    if (shotNumber >= 0 && shotNumber < 4) {
        FreeSceneShot((BattleResources *)(shotNumber * 292 + (int)swirlShots));
    }
}

/* WHAT IT DOES: Takes a free place for a copy of the screen and gives back its request to be
 *      filled in.
 * HOW: The request lies 12 bytes into the place. It is cleared and gets the sprite kit and the
 *      number of the place. The way the screen is read is set to 0 when the display option
 *      forbids the other.
 * Entry: the graphics record.
 * Exit: returns the request, or 0 when all four places are taken. */
/* @implements 0x0041A03C ff7 RequestSwirlShot */
PictureCopyRequest *RequestSwirlShot(GraphicsState *graphics)
{
    PictureCopyRequest *request;
    BattleResources *shot;

    request = 0;
    shot = TakeSceneShotSlot(4, (BattleResources *)swirlShots);
    if (shot) {
        request = (PictureCopyRequest *)((int)shot + 12);
        ClearSceneShotRequest(request);
        if (!battleScreenCopyOption) {
            request->copyKind = 0;
        }
        request->spriteKit = graphics->spriteKit;
        request->frameCounter = 0;
        request->slot = shot->shadowOrNumber;
    }
    return request;
}

/* WHAT IT DOES: Gives the finished picture of one of the four copies of the screen.
 * HOW: Reads the third word of the place.
 * Entry: number of the copy.
 * Exit: returns the drawing list with the picture, or 0 when the number is outside 0 to 3. */
/* @implements 0x0041A0C1 ff7 GetSwirlPicture */
int GetSwirlPicture(int shotNumber)
{
    int picture;

    picture = 0;
    if (shotNumber >= 0 && shotNumber < 4) {
        picture = swirlShotPictures[shotNumber].picture;
    }
    return picture;
}

/* WHAT IT DOES: Makes the copies of the screen that were asked for.
 * HOW: Hands the list of four places to the routine that fills them.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0041A0F1 ff7 MakeSwirlShots */
void MakeSwirlShots(void)
{
    RenderSceneShots(4, (BattleResources *)swirlShots);
}

/* WHAT IT DOES: Draws the copies of the screen that belong to one layer.
 * HOW: Hands the list of four places and the layer over.
 * Entry: 0 for the solid pictures, 1 for the blended ones.
 * Exit: nothing. */
/* @implements 0x0041A105 ff7 DrawSwirlShots */
void DrawSwirlShots(int layer)
{
    DrawSceneShots(layer, 4, (BattleResources *)swirlShots);
}
