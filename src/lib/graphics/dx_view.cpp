#include "game.h"

/* WHAT IT DOES: Takes the first kind of viewport away from the device.
 * HOW: The device is told to let it go. The viewport itself is not released.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x006A2340 ff7 FreeViewport */
void FreeViewport(GraphicsState *state)
{
    if (state && state->viewport) {
        if (state->d3dDevice) {
            CheckDirectXResult(((Com10_1 *)state->d3dDevice)->m10((int)state->viewport), "C:\\lib\\src\\graphics\\dx_view.cpp", 18);
        }
        state->viewport = 0;
    }
}

/* WHAT IT DOES: Makes the first kind of viewport and adds it to the device.
 * HOW: The old viewport is taken away first.
 * Entry: the graphics record; it may be 0.
 * Exit: the record holds the viewport; nothing is stored when a step fails. */
/* @implements 0x006A23A2 ff7 CreateDirect3dViewport */
void CreateDirect3dViewport(GraphicsState *state)
{
    int *newViewport;

    if (state && (state->direct3d && state->d3dDevice)) {
        newViewport = 0;
        FreeViewport(state);
        if (CheckDirectXResult(((Com7_2 *)state->direct3d)->m7((int)&newViewport, 0), "C:\\lib\\src\\graphics\\dx_view.cpp", 37) && CheckDirectXResult(((Com9_1 *)state->d3dDevice)->m9((int)newViewport), "C:\\lib\\src\\graphics\\dx_view.cpp", 39)) {
            state->viewport = newViewport;
        }
    }
}

/* WHAT IT DOES: Fills the description of the first kind of viewport.
 * HOW: Half the width and half the height are the scale, so that places from -1 to 1 cover the
 *      rectangle. With a projection height set, half of that height is the vertical scale, and
 *      the largest y is the ratio of height to width divided by 0.75. The depth goes from 0 to
 *      1.
 * Entry: x, y, width and height of the rectangle, and the description of 44 bytes.
 * Exit: nothing. */
/* @implements 0x006A2455 ff7 FillViewportData */
void FillViewportData(int x, int y, int width, int height, GraphicsPaletteOrRect *viewportData)
{
    float aspect;

    ClearMemory(44, (int)viewportData);
    viewportData->options = 44;
    viewportData->colourCount = x;
    viewportData->bitsPerPixel = y;
    viewportData->paletteCount = width;
    viewportData->coloursPerPalette = height;
    *(float *)&viewportData->ownsColours = (float)(u32)viewportData->paletteCount / 2.0f;
    if (GetGraphicsState()->projectionHeight) {
        *(float *)&viewportData->colours = (float)GetGraphicsState()->projectionHeight / 2.0f;
    } else {
        *(float *)&viewportData->colours = (float)(u32)viewportData->coloursPerPalette / 2.0f;
    }
    viewportData->largestX = 0x3f800000;
    viewportData->largestY = 1.0f;
    if (GetGraphicsState()->projectionHeight) {
        aspect = (float)height / (float)width;
        viewportData->largestY = aspect / 0.75f;
    }
    viewportData->floatColours = 0;
    viewportData->originalColours = (int *)0x3f800000;
}

/* WHAT IT DOES: Fills the description of a viewport that covers the whole screen.
 * HOW: Calls FillViewportData with the screen size.
 * Entry: the description and the graphics record.
 * Exit: nothing. */
/* @implements 0x006A254A ff7 FillScreenViewport */
void FillScreenViewport(GraphicsPaletteOrRect *viewportData, GraphicsState *state)
{
    FillViewportData(0, 0, state->screenWidth, state->screenHeight, viewportData);
}

/* WHAT IT DOES: Gives a description to the first kind of viewport.
 * HOW: Calls its SetViewport; an error is reported.
 * Entry: the description and the graphics record, which may be 0.
 * Exit: nothing. */
/* @implements 0x006A2573 ff7 SetViewportData */
void SetViewportData(int viewportData, GraphicsState *state)
{
    if (state && state->viewport) {
        CheckDirectXResult(((Com5_1 *)state->viewport)->m5(viewportData), "C:\\lib\\src\\graphics\\dx_view.cpp", 108);
    }
}

/* WHAT IT DOES: Sets the viewport to the whole screen.
 * HOW: Calls SetViewport with the screen size when the first kind of viewport is there.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x006A25B6 ff7 UseFullScreenViewport */
void UseFullScreenViewport(GraphicsState *state)
{
    if (state && state->viewport) {
        SetViewport(0, 0, state->screenWidth, state->screenHeight, state);
    }
}

/* WHAT IT DOES: Takes the second kind of viewport away from the device.
 * HOW: The device is told to let it go. The viewport itself is not released.
 * Entry: the graphics record; it may be 0.
 * Exit: nothing. */
/* @implements 0x006A25F1 ff7 FreeViewport2 */
void FreeViewport2(GraphicsState *state)
{
    if (state && state->viewport2) {
        if (state->d3dDevice2) {
            CheckDirectXResult(((Com7_1 *)state->d3dDevice2)->m7((int)state->viewport2), "C:\\lib\\src\\graphics\\dx_view.cpp", 130);
        }
        state->viewport2 = 0;
    }
}

/* WHAT IT DOES: Makes the second kind of viewport and adds it to the device.
 * HOW: The old viewport is taken away first.
 * Entry: the graphics record; it may be 0.
 * Exit: the record holds the viewport; nothing is stored when a step fails. */
/* @implements 0x006A2656 ff7 CreateDirect3dViewport2 */
void CreateDirect3dViewport2(GraphicsState *state)
{
    int *newViewport;

    if (state && (state->direct3d2 && state->d3dDevice2)) {
        newViewport = 0;
        FreeViewport2(state);
        if (CheckDirectXResult(((Com6_2 *)state->direct3d2)->m6((int)&newViewport, 0), "C:\\lib\\src\\graphics\\dx_view.cpp", 149) && CheckDirectXResult(((Com6_1 *)state->d3dDevice2)->m6((int)newViewport), "C:\\lib\\src\\graphics\\dx_view.cpp", 151)) {
            state->viewport2 = newViewport;
        }
    }
}

/* WHAT IT DOES: Fills the description of the second kind of viewport.
 * HOW: The clip volume goes from -1 with a width of 2, its height is 2 as well. With a
 *      projection height set, the height is twice the ratio of height to width divided by 0.75.
 *      The top is half the height, and the depth goes from 0 to 1.
 * Entry: x, y, width and height of the rectangle, and the description of 44 bytes.
 * Exit: nothing. */
/* @implements 0x006A270F ff7 FillViewport2Data */
void FillViewport2Data(int x, int y, int width, int height, Viewport2Data *viewportData)
{
    float aspect;

    ClearMemory(44, (int)viewportData);
    viewportData->byteSize = 44;
    viewportData->x = x;
    viewportData->y = y;
    viewportData->width = width;
    viewportData->height = height;
    viewportData->clipX = -0x40800000;
    viewportData->clipWidth = 0x40000000;
    if (GetGraphicsState()->projectionHeight) {
        aspect = (float)height / (float)width;
        viewportData->clipHeight = aspect / 0.75f * 2.0f;
        viewportData->clipY = viewportData->clipHeight / 2.0f;
    } else {
        viewportData->clipHeight = 2.0f;
        viewportData->clipY = viewportData->clipHeight / 2.0f;
    }
    viewportData->nearestDepth = 0;
    viewportData->farthestDepth = 0x3f800000;
}

/* WHAT IT DOES: Fills the second kind of description for the whole screen.
 * HOW: Calls FillViewport2Data with the screen size.
 * Entry: the description and the graphics record.
 * Exit: nothing. */
/* @implements 0x006A27D3 ff7 FillScreenViewport2 */
void FillScreenViewport2(Viewport2Data *viewportData, GraphicsState *state)
{
    FillViewport2Data(0, 0, state->screenWidth, state->screenHeight, viewportData);
}

/* WHAT IT DOES: Gives a description to the second kind of viewport.
 * HOW: Calls its SetViewport2; an error is reported.
 * Entry: the description and the graphics record, which may be 0.
 * Exit: nothing. */
/* @implements 0x006A27FC ff7 SetViewport2Data */
void SetViewport2Data(int viewportData, GraphicsState *state)
{
    if (state && state->viewport2) {
        CheckDirectXResult(((Com17_1 *)state->viewport2)->m17(viewportData), "C:\\lib\\src\\graphics\\dx_view.cpp", 210);
    }
}

/* WHAT IT DOES: Clears the picture, the depth buffer or both.
 * HOW: One rectangle of the screen size goes to the Clear of the viewport in use. The depth is
 *      cleared only when depth is tested and there is a depth buffer. Without a background
 *      material nothing is cleared.
 * Entry: not 0 to clear the picture; not 0 to clear the depths; a value that is not used; and
 *        the graphics record.
 * Exit: nothing. */
/* @implements 0x006A2842 ff7 ClearDirect3dScreen */
void ClearDirect3dScreen(int clearPicture, int clearDepth, int notRead, ClearedScreen *state)
{
    int rectangleCount;
    int clearLeft;
    int clearTop;
    int areaRight;
    int areaBottom;
    int clearFlags;

    if (clearPicture || clearDepth) {
        if (state->useDirect3d2) {
            if (state && (state->viewport2 && state->backgroundMaterial)) {
                clearFlags = 0;
                if (clearPicture) {
                    clearFlags = 1;
                }
                if (state->useZBuffer && (state->depthBufferOn && clearDepth)) {
                    clearFlags |= 2;
                }
                if (clearFlags) {
                    rectangleCount = 1;
                    clearLeft = 0;
                    clearTop = 0;
                    areaRight = state->screenWidth;
                    areaBottom = state->screenHeight;
                    CheckDirectXResult(((Com12_3 *)state->viewport2)->m12(rectangleCount, (int)&clearLeft, clearFlags), "C:\\lib\\src\\graphics\\dx_view.cpp", 262);
                }
            }
        } else if (state && (state->viewport && state->backgroundMaterial)) {
            clearFlags = 0;
            if (clearPicture) {
                clearFlags = 1;
            }
            if (state->useZBuffer && (state->depthBufferOn && clearDepth)) {
                clearFlags |= 2;
            }
            if (clearFlags) {
                rectangleCount = 1;
                clearLeft = 0;
                clearTop = 0;
                areaRight = state->screenWidth;
                areaBottom = state->screenHeight;
                CheckDirectXResult(((Com12_3 *)state->viewport)->m12(rectangleCount, (int)&clearLeft, clearFlags), "C:\\lib\\src\\graphics\\dx_view.cpp", 317);
            }
        }
    }
}

/* WHAT IT DOES: Clears everything the driver can clear.
 * HOW: Calls ClearScreenParts with all three choices on.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x006A2A0F ff7 ClearDirect3dAll */
void ClearDirect3dAll(GraphicsState *state)
{
    ClearScreenParts(1, 1, 1, state);
}

/* WHAT IT DOES: Sets the rectangle of the screen that is drawn to.
 * HOW: Fills the description that fits the device and gives it to the viewport. The Direct3D 5
 *      device makes its viewport only once and is then told to draw to surface 1 through it;
 *      the older device gets a new viewport every time. The projection is worked out again for
 *      the new size.
 * Entry: x, y, width and height, and the graphics record.
 * Exit: the rectangle is kept in the graphics record. */
/* @implements 0x006A2A26 ff7 SetDirect3dViewport */
void SetDirect3dViewport(int x, int y, int width, int height, GraphicsState *state)
{
    int olderDescription[11];
    int viewport2Data[11];

    if (state->useDirect3d2) {
        FillViewport2Data(x, y, width, height, (Viewport2Data *)viewport2Data);
        if (!state->viewport2) {
            CreateDirect3dViewport2(state);
        }
        SetViewport2Data((int)viewport2Data, state);
        SetDirect3d2Targets(0, 1, GetScreenSurface(1), state->viewport2, state);
    } else {
        FillViewportData(x, y, width, height, (GraphicsPaletteOrRect *)olderDescription);
        CreateDirect3dViewport(state);
        SetViewportData((int)olderDescription, state);
    }
    state->viewportX = x;
    state->viewportY = y;
    state->viewportWidth = width;
    state->viewportHeight = height;
    SetProjection(*(int *)((char *)state + 0x99c), state->nearPlane, *(int *)((char *)state + 0x9a4), *(int *)((char *)state + 0x9a8), *(int *)((char *)state + 0x9ac), (float)state->viewportWidth, (float)state->viewportHeight, state);
}

/* WHAT IT DOES: Sets the colour that clears the screen.
 * HOW: Puts the colour into a material, asks the material for its handle and gives that to the
 *      viewport in use as its background.
 * Entry: the colour, and the graphics record, which may be 0.
 * Exit: nothing happens when the first kind of viewport is missing, even if the second is in
 *        use. */
/* @implements 0x006A2B67 ff7 SetDirect3dBackground */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetDirect3dBackground(BlueFirstColour *colour, BackgroundOwner *state)
{
    int theMaterialHandle;
    TextureOrDeviceCaps *material;
    int materialMemory[20];

    if (state && state->viewport) {
        material = (TextureOrDeviceCaps *)materialMemory;
        memset(material, 0, 80);
        material->sizeOrSurface = 80;
        material->rampSize = 1;
        if (material) {
            SetMaterialColour(1, colour, material);
            if (CheckDirectXResult(((Com4_1 *)state->backgroundMaterial)->m4((int)material), "C:\\lib\\src\\graphics\\dx_view.cpp", 407) && CheckDirectXResult(((Com6_2 *)state->backgroundMaterial)->m6(state->d3dDevice, (int)&theMaterialHandle), "C:\\lib\\src\\graphics\\dx_view.cpp", 409)) {
                if (state->useDirect3d2) {
                    CheckDirectXResult(((Com8_1 *)state->viewport2)->m8(theMaterialHandle), "C:\\lib\\src\\graphics\\dx_view.cpp", 413);
                } else {
                    CheckDirectXResult(((Com8_1 *)state->viewport)->m8(theMaterialHandle), "C:\\lib\\src\\graphics\\dx_view.cpp", 420);
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
