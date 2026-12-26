#include "game.h"

/* WHAT IT DOES: Empties a request for a picture of the scene.
 * HOW: Clears its 280 bytes, sets the place of the model to its start values and the way of
 *      copying to 1.
 * Entry: the request.
 * Exit: nothing. */
/* @implements 0x00682410 ff7 ClearSceneShotRequest */
void ClearSceneShotRequest(PictureCopyRequest *request)
{
    ClearMemory(280, (int)request);
    InitModelPlacement((ModelPlacement *)((int)request + 20));
    request->copyKind = 1;
}

/* WHAT IT DOES: Makes a sprite from a part of the screen, after drawing one model there when
 *      asked.
 * HOW: For a model the whole screen is cleared to black, the centre and the height of the
 *      projection are set, and the view is the rectangle of the picture or one of its own.
 *      Source 1 draws a model, source 2 one frame of a skeleton with its colours as they are.
 *      The parts that wait for later are drawn as well. Then the rectangle is copied, its width
 *      and height raised to the next power of two, and a sprite is made of it.
 * Entry: the request and the graphics record.
 * Exit: the sprite, or 0. */
/* @implements 0x00682442 ff7 RenderSceneShot */
int RenderSceneShot(SceneShotRequest *request, GraphicsState *state)
{
    int thisKeptActive;
    int thisEffectMemory[17];
    ModelDrawState *effectUsed;
    int spriteKept;
    int sourceKind;
    int copyLeftHere;
    int copyYKept;
    int pictureWidth;
    int thisCopyHeight;
    int pixelStepX;
    int copyStepY;
    int theCopyColourKey;
    int notUsed[38];
    int backBlue;
    int greenUsed;
    int red;
    int opacity;

    spriteKept = 0;
    if (request) {
        if (request->sceneSource) {
            SetViewport(0, 0, state->screenWidth, state->screenHeight, state);
            red = 0;
            greenUsed = 0;
            backBlue = 0;
            opacity = 0x3f800000;
            SetBackgroundColour((int)&backBlue, state);
            ClearScreenParts(1, 1, 1, state);
            PsxStoreScreenCentre(request->centreX, request->centreY);
            state->projectionHeight = request->projectionHeight;
            if (!request->viewX && (!request->viewY && (!request->viewWidth && !request->viewHeight))) {
                SetViewport(request->copyX, request->copyY, request->copyWidth, request->copyHeight, state);
            } else {
                SetViewport(request->viewX, request->viewY, request->viewWidth, request->viewHeight, state);
            }
            ResetDepthSortedDrawings(state);
            ResetDeferredDrawings(state);
            if (BeginScene(0, state)) {
                switch (request->sceneSource) {
                case 0:
                    break;
                case 1:
                    SetModelMatrix((int)request + 136, (int *)request->model, state);
                    DrawModelPolygonSet(request->model, state);
                    break;
                case 2:
                    effectUsed = (ModelDrawState *)thisEffectMemory;
                    InitVertexEffect(15, effectUsed);
                    SetSkeletonColourEffect(effectUsed, request->skeleton);
                    SetCameraMatrix((int)request + 136, state);
                    thisKeptActive = *(int *)((char *)request->skeleton + 4);
                    request->skeleton->isActive = 1;
                    DrawSkeletonFrame(request->animationFrame, request->animation, (ModelStance *)((int)request + 20), request->skeleton, state);
                    *(int *)((char *)request->skeleton + 4) = thisKeptActive;
                }
                StartDrawPass(1, state);
                DrawDeferredDrawings(state);
                EndScene(state);
            }
        }
        ClearPictureRequest((int)&sourceKind);
        sourceKind = request->copyKind;
        copyLeftHere = request->copyX;
        copyYKept = request->copyY;
        pictureWidth = request->copyWidth;
        if (IsPowerOfTwo(pictureWidth)) {
        } else {
            pictureWidth = NextPowerOfTwo(pictureWidth);
        }
        thisCopyHeight = request->copyHeight;
        if (IsPowerOfTwo(thisCopyHeight)) {
        } else {
            thisCopyHeight = NextPowerOfTwo(thisCopyHeight);
        }
        pixelStepX = request->stepX;
        copyStepY = request->stepY;
        theCopyColourKey = request->colourKeyOn;
        spriteKept = (int)CreatePictureSprite(request->textureKind, request->blendKind, 1, (PictureRequest *)&sourceKind, request->frameCounter, (SoftwareRenderer *)request->spriteKit);
    }
    return spriteKept;
}

/* WHAT IT DOES: Frees a picture of the scene.
 * HOW: Frees the sprite and marks the entry as free.
 * Entry: the entry; it may be 0.
 * Exit: nothing. */
/* @implements 0x0068280E ff7 FreeSceneShot */
void FreeSceneShot(BattleResources *entry)
{
    if (entry) {
        entry->stageOrState = 0;
        FreeSprite((DrawingList *)entry->shadowOrPicture);
        entry->shadowOrPicture = 0;
    }
}

/* WHAT IT DOES: Frees all pictures of a table.
 * HOW: Walks the entries of 292 bytes.
 * Entry: the number of entries and the first one.
 * Exit: nothing. */
/* @implements 0x0068283B ff7 FreeSceneShots */
void FreeSceneShots(int entryCount, BattleResources *entries)
{
    int index;
    BattleResources *entry;

    entry = entries;
    for (index = 0; index < entryCount; index++) {
        FreeSceneShot(entry);
        *(int *)&entry += 292;
    }
}

/* WHAT IT DOES: Takes a free entry from a table of pictures.
 * HOW: The first entry in state 0 is cleared, gets state 1 for a picture that is asked for, and
 *      its own number.
 * Entry: the number of entries and the first one.
 * Exit: the entry, or 0 when all are taken. */
/* @implements 0x0068287F ff7 TakeSceneShotSlot */
BattleResources *TakeSceneShotSlot(int entryCount, BattleResources *entries)
{
    int index;
    BattleResources *freeEntry;
    BattleResources *entry;

    freeEntry = 0;
    entry = entries;
    for (index = 0; index < entryCount; index++) {
        if (!entry->stageOrState) {
            freeEntry = entry;
            ClearMemory(292, (int)freeEntry);
            freeEntry->stageOrState = 1;
            freeEntry->shadowOrNumber = index;
            break;
        }
        *(int *)&entry += 292;
    }
    return freeEntry;
}

/* WHAT IT DOES: Makes the pictures that were asked for and frees those no longer wanted.
 * HOW: An entry in state 1 is drawn by RenderSceneShot; state 2 says that its picture is there.
 *      When that fails the entry is freed, and so is one in state 3.
 * Entry: the number of entries and the first one.
 * Exit: nothing. */
/* @implements 0x006828F3 ff7 RenderSceneShots */
void RenderSceneShots(int entryCount, BattleResources *entries)
{
    int index;
    SceneShotRequest *theRequest;
    BattleResources *entry;
    GraphicsState *state;

    state = GetGraphicsState();
    entry = entries;
    for (index = 0; index < entryCount; index++) {
        switch (entry->stageOrState) {
        case 0:
            break;
        case 1:
            theRequest = (SceneShotRequest *)((int)entry + 12);
            entry->shadowOrPicture = (int *)RenderSceneShot(theRequest, state);
            if (entry->shadowOrPicture) {
                entry->stageOrState = 2;
            } else {
                FreeSceneShot(entry);
            }
            break;
        case 3:
            FreeSceneShot(entry);
        }
        *(int *)&entry += 292;
    }
}

/* WHAT IT DOES: Draws the sprites made from pictures of the scene.
 * HOW: A picture that is not blended is drawn when the first argument is 0, a blended one when
 *      it is not 0.
 * Entry: 0 for the pictures without blending or not 0 for the others, the number of entries and
 *        the first one.
 * Exit: nothing. */
/* @implements 0x006829A1 ff7 DrawSceneShots */
void DrawSceneShots(int blendedPass, int entryCount, BattleResources *entries)
{
    int index;
    int drawNow;
    BattleResources *entry;
    GraphicsState *state;

    state = GetGraphicsState();
    entry = entries;
    for (index = 0; index < entryCount; index++) {
        switch (entry->stageOrState) {
        case 0:
            break;
        case 2:
        case 3:
            if (entry->sceneBlendKind == 4) {
                if (blendedPass) {
                    drawNow = 0;
                } else {
                    drawNow = 1;
                }
            } else if (blendedPass) {
                drawNow = 1;
            } else {
                drawNow = 0;
            }
            if (drawNow) {
                DrawSpriteBlocks((DrawingList *)entry->shadowOrPicture, state);
            }
        }
        *(int *)&entry += 292;
    }
}
