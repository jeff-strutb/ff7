#include "game.h"

/* WHAT IT DOES: Draws the first batch of a polygon set at once with the vertices the set names,
 *      which is how a picture is put on the screen without waiting for its list.
 * HOW: A texture whose surface reports itself lost is restored through RestoreLostTexture
 *      first; the handle that is set afterwards is still the one of the old record. The handle
 *      of the texture is set as state 1 and the shade mode of the render state as state 9. Flag
 *      4 of the draw, do not clip, is cleared when the set asks for clipping, and set
 *      otherwise. A draw answered with 0x8876021C is counted by CountBusyDraw and tried again;
 *      any other error is reported through CheckDirectXResult and ends the loop.
 * Entry: polygonSet the polygon set; graphics the graphics record with the Direct3D 5 device.
 * Exit: the batch is drawn. */
/* @implements 0x006A2050 ff7 DrawPictureAtOnce */
void DrawPictureAtOnce(PicturePolygonSet *polygonSet, GraphicsState *graphicsArg)
{
    int curResult;
    int surfaceState;
    TextureOrDeviceCaps *textureNow;
    void *renderState;
    int vertices;
    int *device;
    int *theBatch;

    device = graphicsArg->d3dDevice2;
    renderState = polygonSet->renderState;
    textureNow = (TextureOrDeviceCaps *)*(int *)((char *)renderState + 20);
    if (textureNow && *(int *)((char *)textureNow + 8)) {
        surfaceState = ((Com24_0 *)*(int *)((char *)textureNow + 8))->m24();
        if (surfaceState == -0x7789fe3e) {
            *(int *)((char *)renderState + 20) = (int)RestoreLostTexture(textureNow);
            /* What to do when the texture is still missing has been left empty. */
            if (!*(int *)((char *)renderState + 20)) {
            }
        }
    }
    ((Com23_2 *)device)->m23(1, (int)textureNow->textureHandle);
    ((Com23_2 *)device)->m23(9, *(int *)((char *)renderState + 36));
    theBatch = (int *)*polygonSet->batches;
    if (*(int *)((char *)polygonSet + 4)) {
        theBatch[8] &= ~0x4;
    } else {
        theBatch[8] |= 4;
    }
    vertices = polygonSet->pictureCorners;
    do {
        curResult = ((Com30_7 *)device)->m30(theBatch[2], theBatch[3], vertices, theBatch[5], theBatch[6], theBatch[7], theBatch[8]);
        switch (curResult) {
        case 0:
            break;
        case -0x7789fde4:
            CountBusyDraw(1, (int)graphicsArg);
            break;
        default:
            CheckDirectXResult(curResult, "C:\\lib\\src\\graphics\\dx_rendx.cpp", 236);
            curResult = 0;
        }
    } while (curResult);
}
