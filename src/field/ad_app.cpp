#include "game.h"

/* WHAT IT DOES: Stores where the field is drawn on the screen and how large.
 * HOW: Copies the left and upper edge, the width and the height into the view globals.
 * Entry: left edge, upper edge, width and height in screen pixels.
 * Exit: nothing. */
/* @implements 0x0060D780 ff7 SetFieldViewRectangle */
void SetFieldViewRectangle(int left, int top, int width, int height)
{
    fieldViewX = left;
    fieldViewWidth = width;
    fieldViewY = top;
    fieldViewHeight = height;
}

/* WHAT IT DOES: Stores the driver kind and the screen mode and works out the field's view,
 *      scale and middle.
 * HOW: Mode 2 draws the field at double size, 640 by 448, with the large picture of the
 *      pointing hand. Mode 0 draws it at 320 by 224 on a screen of that size. Every other mode
 *      draws it at 320 by 224 in the middle of a 640 by 480 screen, from 160, 120. The size of
 *      the pointing hand and the place where it is mirrored go with the mode.
 * Entry: the driver kind and the screen mode.
 * Exit: nothing. */
/* @implements 0x0060D7A7 ff7 SetFieldScreenMode */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void SetFieldScreenMode(int driverKind, int screenMode)
{
    fieldDriverKind = driverKind;
    fieldScreenModeSet = 1;
    fieldScreenMode = screenMode;
    if (screenMode == 2) {
        SetFieldViewRectangle(0, 0, 640, 448);
        fieldPixelScale = 2;
        projectionCentreX = 320;
        projectionCentreY = 240;
        fieldHalfWidth = 320;
        fieldHalfHeight = 224;
        fieldProjectionSize = 224.0f;
        fieldTileSize = 32.0f;
        pointerSize = 31.0f;
        pointerTextureWidth = 0.125f;
        pointerTextureHeight = 0.969f;
        fieldOriginX = 0;
        fieldOriginY = 0;
        pointerFlipX = 580;
        pointerFlipY = 34;
        strcpy(pointerTextureName, (const char *)"hand_1.tim");
    } else {
        fieldPixelScale = 1;
        fieldTileSize = 16.0f;
        strcpy(pointerTextureName, (const char *)"hand.tim");
        projectionCentreX = 160;
        projectionCentreY = 120;
        fieldHalfWidth = 160;
        fieldHalfHeight = 112;
        fieldProjectionSize = 224.0f;
        pointerSize = 15.0f;
        pointerTextureWidth = 0.125f;
        pointerTextureHeight = 0.934f;
        if (!screenMode) {
            SetFieldViewRectangle(0, 0, 320, 224);
            fieldOriginX = 0;
            fieldOriginY = 0;
            pointerFlipX = 290;
            pointerFlipY = 17;
        } else {
            projectionCentreX = 320;
            projectionCentreY = 240;
            SetFieldViewRectangle(160, 120, 320, 224);
            fieldOriginX = 160;
            fieldOriginY = 120;
            pointerFlipX = 450;
            pointerFlipY = 137;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees a small record together with the model it holds.
 * HOW: Does nothing when there is no record. Nothing is known to call it.
 * Entry: the record and the graphics record.
 * Exit: nothing. */
/* @implements 0x0060D9C9 ff7 FreeFieldModelHolder */
void FreeFieldModelHolder(FieldModelHolder *holder, GraphicsState *graphicsState)
{
    if (holder) {
        FreeModel(holder->model, graphicsState);
        FreeMemory((int)holder, "C:\\FF7\\field\\src\\ad_app.cpp", 241);
    }
}

/* WHAT IT DOES: Makes a small record of 16 bytes and fills its first three values.
 * HOW: The memory is cleared, then the three values become the whole numbers 1, 1 and 4,
 *      written here as the tiny floats with the same bits. The fourth value, the model, stays
 *      0. Nothing is known to call it.
 * Entry: nothing.
 * Exit: the record, or 0 when there is no memory. */
/* @implements 0x0060D9FD ff7 NewFieldModelHolder */
FloatVector *NewFieldModelHolder(void)
{
    FloatVector *holder;

    holder = (FloatVector *)AllocateClearedMemory(1, 16, "C:\\FF7\\field\\src\\ad_app.cpp", 249);
    if (holder) {
        *(int *)&holder->x = 1;
        *(int *)&holder->y = 1;
        *(int *)&holder->z = 4;
    }
    return holder;
}

/* WHAT IT DOES: Copies the current field's own drawing settings out of the table of all fields.
 * HOW: Takes the nearest depth, the light flag, the shifts of the layers and of each of the 18
 *      models, which models may show, and the colour that clears the screen. It also marks the
 *      effects of all models as new, holds the flipping back for one frame, sets the tint of
 *      the fade to black and loads the field's tutorial. Field 389 also stops every sound
 *      effect.
 * Entry: the graphics record; fieldNumber says which field.
 * Exit: nothing. */
/* @implements 0x0060DA44 ff7 LoadFieldDrawSettings */
void LoadFieldDrawSettings(GraphicsState *graphicsState)
{
    int model;

    for (model = 0; model < 18; model++) {
        modelEffectNew[model] = 1;
    }
    graphicsState->nearPlane = fieldDrawSettings[fieldNumber].nearPlane;
    *(int *)&fieldNearPlane = graphicsState->nearPlane;
    fieldFlipHeld = 1;
    modelLightFlagOff = fieldDrawSettings[fieldNumber].lightFlagOff;
    layer2ShiftY = fieldDrawSettings[fieldNumber].layer2ShiftDown;
    layerShiftY = fieldDrawSettings[fieldNumber].layersShiftDown;
    noCatchUpModel = fieldDrawSettings[fieldNumber].standingModel;
    keepLastAnimFrame = fieldDrawSettings[fieldNumber].holdsLastFrame;
    fadeColourBlue = 0;
    fadeColourGreen = fadeColourBlue;
    fadeColourRed = fadeColourGreen;
    for (model = 0; model < 18; model++) {
        modelShiftY[model] = *(int *)((char *)fieldDrawSettings + fieldNumber * 208 + model * 4 + 8);
        modelShiftZ[model] = *(int *)((char *)fieldDrawSettings + fieldNumber * 208 + model * 4 + 80);
        modelMayShow[model] = *(s8 *)((char *)fieldDrawSettings + fieldNumber * 208 + model + 168);
    }
    linesStopWhenLocked = fieldDrawSettings[fieldNumber].linesStopLocked;
    fieldFileRoom = fieldDrawSettings[fieldNumber].unpackedSize;
    *(Block16 *)&fieldClearBlue = *(Block16 *)((char *)fieldDrawSettings + fieldNumber * 208 + 192);
    LoadFieldTutorial(fieldNumber);
    if (fieldNumber == 389) {
        StopAllSoundEffects();
    }
}

/* WHAT IT DOES: Makes everything a loaded field needs before its first frame: rain, background,
 *      textures and models.
 * HOW: Reads the palettes (with both images when no archives are used), takes memory for the
 *      texture pages, reads the finished background, makes textures from the pages, loads the
 *      models and lets the player enter. Pages of a field without palettes get two more load
 *      flags. The condition around the last part is always true.
 * Entry: the graphics record; the sections of the field are found already.
 * Exit: 1, or 0 when the models cannot be loaded. */
/* @implements 0x0060DC5D ff7 SetupFieldScene */
int SetupFieldScene(GraphicsState *graphicsState)
{
    GraphicsLoadOptions *loadOptions;
    int unused;
    int optionRoom[29];

    loadOptions = (GraphicsLoadOptions *)optionRoom;
    InitFieldRain(graphicsState, loadOptions);
    lastScreenShiftX = 0;
    lastScreenShiftY = 0;
    screenShiftX = 0;
    screenShiftY = 0;
    fieldSceneMark = 1;
    fieldTintColour = -0x7f000001;
    movieViewUsed = 0;
    if (!fieldUsesArchives) {
        LoadFieldPaletteAndImages((int *)fieldPaletteSection);
    } else {
        LoadFieldPaletteHeader((int *)fieldPaletteSection);
    }
    AllocTilePages();
    LoadFieldBackground();
    PsxSetScreenCentre(0, 0);
    fieldShownUnderMovie = 0;
    pointerScreenX = 0x7fff;
    pointerScreenY = 0x7fff;
    SetGraphicsState(graphicsState);
    if (1) {
        FindLayer3MixedPages();
        InitBlendLoadOptions(4, loadOptions);
        if (fieldImageKind == 2) {
            loadOptions->flags |= 0x24;
        }
        CreateTilePageTextures(graphicsState, loadOptions);
        InitLoadOptions(loadOptions);
        loadOptions->flags |= 0x2000000;
        SetLoadBlendMode(6, loadOptions);
        if (fieldUsesArchives) {
            loadOptions->fromArchive = 1;
            loadOptions->archiveNumber = 0;
            loadOptions->nameRoutine = 0;
        }
        if (!LoadFieldModels(loadOptions, graphicsState)) {
            return 0;
        }
        EnterField();
    } else {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Makes the four pictures of a water splash.
 * HOW: Loads sibuki1.tim to sibuki4.tim as drawing lists for up to 12 squares each, from
 *      archive 1 when archives are used.
 * Entry: the graphics record.
 * Exit: the four drawing lists are set. */
/* @implements 0x0060DDE9 ff7 LoadFieldSplashQuads */
void LoadFieldSplashQuads(GraphicsState *graphicsState)
{
    int theLoadOptions[9];
    int folderPath;
    int unused[7];
    int inArchive;
    int curArchiveNumber;
    int nameRoutine;
    int unusedNow[9];

    InitBlendLoadOptions(0, (GraphicsLoadOptions *)theLoadOptions);
    if (fieldUsesArchives) {
        inArchive = 1;
        curArchiveNumber = 1;
        nameRoutine = 0;
    }
    folderPath = (int)splashFolderPath;
    splashQuads[0] = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, "sibuki1.tim", (SoftwareRenderer *)graphicsState->spriteKit);
    splashQuadTwo = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, "sibuki2.tim", (SoftwareRenderer *)graphicsState->spriteKit);
    splashQuadThree = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, "sibuki3.tim", (SoftwareRenderer *)graphicsState->spriteKit);
    splashQuadFour = (int)CreateSprite(1, 12, (GraphicsLoadOptions *)theLoadOptions, "sibuki4.tim", (SoftwareRenderer *)graphicsState->spriteKit);
}

/* WHAT IT DOES: Gives back the four pictures of a water splash.
 * HOW: Frees each drawing list that is there and forgets it.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060DEB6 ff7 FreeFieldSplashQuads */
void FreeFieldSplashQuads(void)
{
    int quad;

    for (quad = 0; quad < 4; quad++) {
        if (splashQuads[quad]) {
            FreeSprite((DrawingList *)splashQuads[quad]);
            splashQuads[quad] = 0;
        }
    }
}

/* WHAT IT DOES: Sets up what the field module needs once, when the program starts.
 * HOW: Takes the surfaces over from the graphics record, fills the table of drawing settings,
 *      takes memory for tile lists and movement, loads the list of field names, and makes the
 *      pointing hand, the splashes and the fade rectangles. The hand's picture comes from
 *      archive 1.
 * Entry: the graphics record, the folder of the fields and the folder of the models.
 * Exit: nothing. */
/* @implements 0x0060DF06 ff7 InitFieldSystem */
void InitFieldSystem(GraphicsState *graphicsState, int fieldPath, int modelPath)
{
    int loadOptions[17];
    int fromArchive;
    int theArchiveNumber;
    int nameRoutine;
    int unusedNow[9];

    fieldFileKept = 0;
    fieldFileData = 0;
    TakeFieldSurfaces(graphicsState);
    InitFieldDrawSettings();
    AllocTileLists();
    SetFieldFolder(fieldPath);
    SetFieldModelPath(modelPath);
    LoadFieldNameList();
    AllocFieldMoveVectors();
    SetSoundStateBuffer();
    fieldUsesHardware = 1;
    InitLoadOptions((GraphicsLoadOptions *)loadOptions);
    SetLoadBlendMode(4, (GraphicsLoadOptions *)loadOptions);
    fromArchive = 1;
    theArchiveNumber = 1;
    nameRoutine = 0;
    CreateFieldPointer(graphicsState, (GraphicsLoadOptions *)loadOptions);
    LoadFieldSplashQuads(graphicsState);
    CreateFieldFadeQuads(graphicsState);
    fadeMode = 0;
    fieldReady = 0;
    fieldScript = 0;
}

/* WHAT IT DOES: Gives back what the field module took when the program started.
 * HOW: Frees the list of field names, the tile lists, the palettes, the movement vectors, the
 *      pointing hand, the fade rectangles and the splashes.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060DFDF ff7 FreeFieldSystem */
void FreeFieldSystem(void)
{
    FreeFieldNameList();
    FreeTileLists();
    FreeFieldPalettes();
    FreeFieldMoveVectors();
    if (pointerQuad) {
        FreeSprite((DrawingList *)pointerQuad);
        pointerQuad = 0;
    }
    FreeFieldFadeQuads();
    FreeFieldSplashQuads();
    fieldFileKept = 0;
}

/* WHAT IT DOES: Starts the field module when the game enters it: loads the field and sets up
 *      drawing, models and sound.
 * HOW: Coming back from another module (previousModule is 5 or 13) it only sets the renderer up
 *      again and, for 5, the fade's values. Otherwise it builds the path NAME\NAME.ate of the
 *      field currentFieldId, loads it and sets up what the field needs. After a battle (2) a
 *      field file that is still in memory is used again. A frame is set to a thirtieth of a
 *      second less 10,000 ticks of the clock. The condition around the last part is always
 *      true.
 * Entry: the graphics record.
 * Exit: nothing; the field globals and the renderer are set. */
/* @implements 0x0060E02D ff7 StartFieldModule */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void StartFieldModule(GraphicsState *graphicsState)
{
    int skeletonFlags;
    int fieldPath[32];
    int mapName[32];
    int flagRoom[95];
    int ready;
    int thisWorkFolder[64];

    fieldLeaveState = 0;
    fieldFrameCounter = 0;
    LogText("Field Start\n");
    InitModelEffectTables();
    if (previousModule == 2 && fieldFileData) {
        fieldFileKept = 1;
    } else {
        fieldFileKept = 0;
    }
    fieldChangeAllowed = 1;
    if (previousModule == 5 || previousModule == 13) {
        graphicsState->nearPlane = 0x42480000;
        graphicsState->farPlane = 32000.0f;
        ((int (*)(double))PsxSetViewSize)(fieldProjectionSize);
        LoadFieldDrawSettings(graphicsState);
        GetDefaultSkeletonFlags(flagRoom);
        flagRoom[0] = 0x4051;
        SetSkeletonFlags(flagRoom);
        SetViewport(fieldViewX, fieldViewY, fieldViewWidth, fieldViewHeight, graphicsState);
        if (previousModule != 13) {
            fadeTintsField = 0;
            fadeMode = 1;
            fadeSpeed = 16;
            fadeAmount = 256;
            fadeRed = 0;
            fadeGreen = 0;
            fadeBlue = 0;
        }
    } else {
        GetFieldName(currentFieldId, (PathBuffer *)mapName);
        strcpy((char *)fieldPath, (const char *)mapName);
        strcat((char *)fieldPath, (const char *)"\\");
        strcat((char *)fieldPath, (const char *)mapName);
        strcat((char *)fieldPath, (const char *)".ate");
        fieldNumber = currentFieldId;
        if (OpenFieldFile((int)fieldPath)) {
            FindFieldSections();
            if (!fieldSectionsFound) {
                ReturnFromFieldToMain(graphicsState, 1);
            }
            fieldFileLoaded = 1;
        }
        fieldUsesArchives = 1;
        ready = 0;
        if (1) {
            graphicsState->nearPlane = 0x42480000;
            graphicsState->farPlane = 32000.0f;
            ((int (*)(double))PsxSetViewSize)(fieldProjectionSize);
            GetDefaultSkeletonFlags(&skeletonFlags);
            skeletonFlags = 0x4051;
            SetSkeletonFlags(&skeletonFlags);
            LoadFieldDrawSettings(graphicsState);
            SetDefaultLoadFlags(0x100000);
            StartDrawPass(0, graphicsState);
            SetFieldCameraMatrices(graphicsState);
            ready = 1;
            ReadScreenPixelFormat(graphicsState);
            GetCurrentDirectoryA(256, (int)thisWorkFolder);
            if (fieldUsesArchives) {
                SetSourceConversion(0);
            }
            SetSoundCommandBuffer();
            FreeFieldBackground();
            SetViewport(fieldViewX, fieldViewY, fieldViewWidth, fieldViewHeight, graphicsState);
            fieldFrameTicks = graphicsState->clockFrequency / 30.0 - 10000.0;
            ready = SetupFieldScene(graphicsState);
            fieldReady = 1;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Leaves the field module and frees its models, textures and images.
 * HOW: Frees everything of the field, but keeps the unpacked field file when a battle comes
 *      next (game mode 23 or 2), so that the field need not be read again after it.
 * Entry: the graphics record, which is not used.
 * Exit: nothing. */
/* @implements 0x0060E3CD ff7 QuitFieldModule */
void QuitFieldModule(int graphicsState)
{
    if (currentGameMode == 23 || currentGameMode == 2) {
        fieldFileKept = 1;
    } else {
        fieldFileKept = 0;
    }
    FreeFieldTutorial();
    FreeFieldBackground();
    FreePaletteBlackLists();
    FreeFieldPalettes();
    FreeFieldModels();
    FreeFieldTileLists();
    FreeFieldRain();
    if (!fieldFileKept) {
        FreeFieldFileAndModelList();
    }
    fieldFileKept = 0;
    FieldGraphicsStub();
    LogText("Field Quit\n");
}

/* WHAT IT DOES: Writes a line of text on a window in yellow on blue.
 * HOW: Sets the two colours of the device context and writes the text with its whole length.
 *      Nothing is known to call it.
 * Entry: place across, place down, the text and the device context.
 * Exit: nothing. */
/* @implements 0x0060E44D ff7 DrawFieldDebugText */
void DrawFieldDebugText(int x, int y, int text, int deviceContext)
{
    SetBkColor(deviceContext, 0xff0000);
    SetTextColor(deviceContext, 0xffff);
    TextOutA(deviceContext, x, y, text, lstrlenA(text));
}

/* WHAT IT DOES: Hands the program back from the field to the main mode.
 * HOW: Leaves the field module first when asked to, notes that the field (1) ran last, forgets
 *      the pressed buttons and asks for the main mode with its five routines: start, end,
 *      frame, mouse and keys.
 * Entry: the graphics record; not 0 to free the field as well.
 * Exit: nothing. */
/* @implements 0x0060E491 ff7 ReturnFromFieldToMain */
void ReturnFromFieldToMain(GraphicsState *graphicsState, int freesField)
{
    int handlers[2];
    int startRoutine;
    int leaveRoutine;
    int theFrameRoutine;
    int mouseRoutine;
    int keyRoutineHere;

    if (freesField && (int)QuitFieldModule) {
        QuitFieldModule((int)graphicsState);
    }
    previousModule = 1;
    FieldBackgroundStub();
    ClearFieldKeys();
    theFrameRoutine = (int)RunMainMode;
    mouseRoutine = (int)OnMainMouseMove;
    keyRoutineHere = (int)OnMainKey;
    startRoutine = (int)EnterMainMode;
    leaveRoutine = (int)LeaveMainMode;
    RequestGameMode((int)handlers, graphicsState);
}

/* WHAT IT DOES: Ends the game when a field cannot go on, as when its file cannot be loaded.
 * HOW: Sets the game mode to 19, which ends the program, frees the field and goes back to the
 *      main mode. The message is not shown.
 * Entry: the graphics record and a message that is not used.
 * Exit: nothing. */
/* @implements 0x0060E4FC ff7 QuitGameFromField */
void QuitGameFromField(GraphicsState *graphicsState, int message)
{
    currentGameMode = 19;
    ReturnFromFieldToMain(graphicsState, 1);
}

/* WHAT IT DOES: Sets the field's frame counter to 0.
 * HOW: Clears the one value.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060E518 ff7 ResetFieldFrameCounter */
void ResetFieldFrameCounter(void)
{
    fieldFrameCounter = 0;
}

/* WHAT IT DOES: Runs one frame of the field: either draws it or changes to the next field.
 * HOW: While UpdateField says no it runs the field, and leaves when GetFieldExitMode says so;
 *      exit mode 1 keeps the field in memory. Otherwise it clears the screen, to a colour when
 *      red, green and blue of the fade are all 200 or more, frees the old field, builds the
 *      path of the new one from its number fieldRequestValue, loads it and starts it. The
 *      division by 255 is one of whole numbers, so a colour is only full or nothing. When
 *      loading fails the game is left.
 * Entry: the graphics record.
 * Exit: nothing; the field globals are changed. */
/* @implements 0x0060E527 ff7 RunFieldFrame */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void RunFieldFrame(GraphicsState *graphicsState)
{
    int filePathHere[32];
    int ownErrorText[32];
    int nameText[32];
    int leaveMode;
    float ownBlue;
    float green;
    float red;
    int alpha;

    leaveMode = 0;
    ReadClockCounter((int)fieldFrameStart);
    if (!fieldFlipHeld) {
        graphicsState->flipOn = 1;
    } else {
        fieldFlipHeld = 0;
    }
    if (fieldFrameCounter < 10) {
        fieldFrameCounter++;
    }
    if (!UpdateField()) {
        leaveMode = GetFieldExitMode();
        if (leaveMode) {
            if (leaveMode == 1) {
                ReturnFromFieldToMain(graphicsState, 0);
            } else {
                ReturnFromFieldToMain(graphicsState, 1);
            }
            return;
        }
        fieldJustChanged = 0;
        ResetDeferredDrawings(graphicsState);
        *(int *)&ownBlue = fieldClearBlue;
        *(int *)&green = fieldClearGreen;
        *(int *)&red = fieldClearRed;
        alpha = fieldClearAlpha;
        SetBackgroundColour((int)&ownBlue, graphicsState);
        ClearScreen(graphicsState);
        LatchPaletteChange();
        PlaceFieldModels();
        ShowFieldFrame(graphicsState);
    } else {
        fieldChangedInFrame = 1;
        fieldFileKept = 0;
        if (fadeColourRed >= 200 && (fadeColourGreen >= 200 && fadeColourBlue >= 200)) {
            red = (float)(fadeColourRed / 255);
            green = (float)(fadeColourGreen / 255);
            ownBlue = (float)(fadeColourBlue / 255);
            alpha = 0x3f800000;
        } else {
            red = 0.0f;
            green = 0.0f;
            ownBlue = 0.0f;
            alpha = 0x3f800000;
        }
        fadeColourRed = 0;
        fadeColourGreen = 0;
        fadeColourBlue = 0;
        SetBackgroundColour((int)&ownBlue, graphicsState);
        ClearScreen(graphicsState);
        FlipFieldScreen();
        ClearScreen(graphicsState);
        FreeFieldTutorial();
        FreeFieldPalettes();
        FreePaletteBlackLists();
        FreeFieldBackground();
        FreeFieldModels();
        FreeFieldFileAndModelList();
        FreeFieldTileLists();
        FreeFieldRain();
        if (!fieldChangeAllowed) {
            QuitGameFromField(graphicsState, (int)&fieldExitText);
        } else {
            fieldFrameLate = 0;
            ResetDeferredDrawings(graphicsState);
            GetFieldName(fieldRequestValue, (PathBuffer *)nameText);
            strcpy((char *)filePathHere, (const char *)nameText);
            strcat((char *)filePathHere, (const char *)"\\");
            strcat((char *)filePathHere, (const char *)nameText);
            strcat((char *)filePathHere, (const char *)".ate");
            fieldNumber = fieldRequestValue;
            if (OpenFieldFile((int)filePathHere)) {
                FindFieldSections();
                if (!fieldSectionsFound) {
                    QuitGameFromField(graphicsState, (int)ownErrorText);
                } else {
                    fieldReady = 1;
                    SetFieldCameraMatrices(graphicsState);
                    SetupFieldScene(graphicsState);
                    fieldJustChanged = 1;
                    graphicsState->flipOn = 0;
                }
            } else {
                QuitGameFromField(graphicsState, (int)ownErrorText);
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Runs one more frame of the field without showing it when the field is late, or
 *      changes to the next field, and tells whether the field goes on.
 * HOW: The same steps as RunFieldFrame, but the screen is cleared and the models are placed
 *      before GetFieldExitMode is asked, the frame is not shown, and a frame that is still
 *      being drawn is finished before the field is left.
 * Entry: the graphics record.
 * Exit: 1 when the field goes on, 0 when the field module is left. */
/* @implements 0x0060E8DC ff7 RunCatchUpFieldFrame */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int RunCatchUpFieldFrame(GraphicsState *graphicsState)
{
    int filePathHere[32];
    int ownErrorText[32];
    int nameText[32];
    int leaveMode;
    float ownBlue;
    float green;
    float red;
    int alpha;

    leaveMode = 0;
    ReadClockCounter((int)fieldFrameStart);
    if (!fieldFlipHeld) {
        graphicsState->flipOn = 1;
    } else {
        fieldFlipHeld = 0;
    }
    if (fieldFrameCounter < 10) {
        fieldFrameCounter++;
    }
    if (!UpdateField()) {
        fieldJustChanged = 0;
        ResetDeferredDrawings(graphicsState);
        *(int *)&ownBlue = fieldClearBlue;
        *(int *)&green = fieldClearGreen;
        *(int *)&red = fieldClearRed;
        alpha = fieldClearAlpha;
        SetBackgroundColour((int)&ownBlue, graphicsState);
        ClearScreen(graphicsState);
        LatchPaletteChange();
        PlaceFieldModels();
        leaveMode = GetFieldExitMode();
        if (leaveMode) {
            if (leaveMode == 1) {
                ReturnFromFieldToMain(graphicsState, 0);
            } else {
                FinishLastFieldFrame(graphicsState);
                ReturnFromFieldToMain(graphicsState, 1);
            }
            return 0;
        }
    } else {
        fieldChangedInFrame = 2;
        fieldFileKept = 0;
        if (fadeColourRed >= 200 && (fadeColourGreen >= 200 && fadeColourBlue >= 200)) {
            red = (float)(fadeColourRed / 255);
            green = (float)(fadeColourGreen / 255);
            ownBlue = (float)(fadeColourBlue / 255);
            alpha = 0x3f800000;
        } else {
            red = 0.0f;
            green = 0.0f;
            ownBlue = 0.0f;
            alpha = 0x3f800000;
        }
        fadeColourRed = 0;
        fadeColourGreen = 0;
        fadeColourBlue = 0;
        SetBackgroundColour((int)&ownBlue, graphicsState);
        ClearScreen(graphicsState);
        FlipFieldScreen();
        ClearScreen(graphicsState);
        FreeFieldTutorial();
        FreeFieldPalettes();
        FreePaletteBlackLists();
        FreeFieldBackground();
        FreeFieldModels();
        FreeFieldFileAndModelList();
        FreeFieldTileLists();
        FreeFieldRain();
        if (!fieldChangeAllowed) {
            QuitGameFromField(graphicsState, (int)&fieldExitText);
            return 0;
        }
        fieldFrameLate = 0;
        ResetDeferredDrawings(graphicsState);
        GetFieldName(fieldRequestValue, (PathBuffer *)nameText);
        strcpy((char *)filePathHere, (const char *)nameText);
        strcat((char *)filePathHere, (const char *)"\\");
        strcat((char *)filePathHere, (const char *)nameText);
        strcat((char *)filePathHere, (const char *)".ate");
        fieldNumber = fieldRequestValue;
        if (OpenFieldFile((int)filePathHere)) {
            FindFieldSections();
            if (!fieldSectionsFound) {
                QuitGameFromField(graphicsState, (int)ownErrorText);
                return 0;
            }
            fieldReady = 1;
            SetFieldCameraMatrices(graphicsState);
            SetupFieldScene(graphicsState);
            fieldJustChanged = 1;
            graphicsState->flipOn = 0;
        } else {
            QuitGameFromField(graphicsState, (int)ownErrorText);
            return 0;
        }
    }
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Keeps the place of the mouse that a window message brings.
 * HOW: The lower half of the message's value is the place across, the upper half the place
 *      down.
 * Entry: the window and the message, which are not used, the value of the message and the
 *        record that keeps the place.
 * Exit: nothing. */
/* @implements 0x0060ECA1 ff7 StoreFieldMousePoint */
void StoreFieldMousePoint(int windowHandle, int message, u16 pointValue, FieldMouseRecord *mouseRecord)
{
    int unusedWindow;
    int mouseY;
    int mouseX;

    mouseX = pointValue;
    mouseY = (u16)((u32)*(int *)&pointValue >> 16 & 0xffff);
    mouseRecord->mouseX = mouseX;
    mouseRecord->mouseY = mouseY;
    unusedWindow = windowHandle;
}

/* WHAT IT DOES: Does nothing.
 * HOW: Puts the name TEST.A into a local that is never used.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060ECE9 ff7 FieldTestStub */
void FieldTestStub(void)
{
    int unused[5];
    int fileName;

    fileName = (int)"TEST.A";
}

/* WHAT IT DOES: Makes a graphics record with the settings for drawing a field.
 * HOW: Asks for a full screen of 16 bits per pixel, a hardware device on the first display and
 *      the Direct3D 5 interface, sets the depths and the skeleton flags, then lets the file
 *      APP.CFG change the display settings. Turns the record of taken memory off.
 * Entry: two values that are not used.
 * Exit: nothing; the program's graphics record is set. */
/* @implements 0x0060ECFA ff7 ConfigureFieldRenderer */
void ConfigureFieldRenderer(int unusedFirst, int unusedSecond)
{
    void *configName;
    int ownSkeletonFlags;
    GraphicsState *graphicsState;

    SetMemoryTracking(0);
    graphicsState = NewDefaultGraphicsState();
    if (graphicsState) {
        graphicsState->screenBits = 16;
        graphicsState->fullScreen = 1;
        graphicsState->usePrimaryDevice = 1;
        graphicsState->useSystemMemory = 0;
        graphicsState->useSoftware3d = 1;
        if (graphicsState->useSoftware3d) {
            graphicsState->useRgbColourModel = 1;
        }
        graphicsState->logCaps = 0;
        graphicsState->showCursor = 1;
        graphicsState->nearPlane = 0x42480000;
        graphicsState->farPlane = 32000.0f;
        graphicsState->useDirect3d2 = 1;
        ((int (*)(double))PsxSetViewSize)(fieldProjectionSize);
        GetDefaultSkeletonFlags(&ownSkeletonFlags);
        ownSkeletonFlags = 0x4051;
        SetSkeletonFlags(&ownSkeletonFlags);
        configName = (void *)"APP.CFG";
        LoadDisplayConfigFile(configName, graphicsState);
        SetGraphicsState(graphicsState);
    }
}

/* 212 bytes, the size of the local in FieldFrameStub; what they were is not known */
struct SwitchedOffRecord {
    int words[53];
};

/* WHAT IT DOES: Does nothing.
 * HOW: It returns at once. The statement behind the return is never reached and made no code; it
 *      only shows in the room for a 212 byte local and in the two registers a copy needs. That
 *      it copied a record of this size follows from both; from where is a guess.
 * Entry: one value that is not used.
 * Exit: nothing. */
/* @implements 0x0060EE11 ff7 FieldFrameStub */
void FieldFrameStub(int unusedValue)
{
    SwitchedOffRecord record;

    return;
    record = *(SwitchedOffRecord *)unusedValue;
}

/* WHAT IT DOES: Fills the table of drawing settings for all 1200 field numbers.
 * HOW: Every field gets the defaults: nearest depth 50, no shifts, all 18 models shown, a black
 *      screen behind the field, which is dark blue for field 90. After that single fields get
 *      values of their own, by number: models moved along or up, models hidden, a last frame
 *      that is held, another nearest depth. Lists at the end set the nearest depth 512 for 55
 *      fields, the missing light flag for 12, the shift of the second layer for one field, the
 *      shift of all layers for one, the model that stands still in a repeated frame for 9, and
 *      lines that stop with the player for 5. Last it reads the sizes of the unpacked fields.
 * Entry: nothing.
 * Exit: the table is filled. */
/* @implements 0x0060EE22 ff7 InitFieldDrawSettings */
void InitFieldDrawSettings(void)
{
    int slot;
    int field;

    keepLastAnimFrame = 0;
    for (field = 0; field < 0x4b0; field++) {
        fieldDrawSettings[field].nearPlane = 0x42480000;
        fieldDrawSettings[field].layer2ShiftDown = 0;
        fieldDrawSettings[field].layersShiftDown = 0;
        fieldDrawSettings[field].standingModel = -1;
        fieldDrawSettings[field].holdsLastFrame = 0;
        fieldDrawSettings[field].linesStopLocked = 0;
        if (field != 90) {
            fieldDrawSettings[field].clearRed = 0;
            fieldDrawSettings[field].clearGreen = 0;
            fieldDrawSettings[field].clearBlue = 0;
            fieldDrawSettings[field].clearAlpha = 0x3f800000;
        } else {
            fieldDrawSettings[field].clearRed = 0;
            fieldDrawSettings[field].clearGreen = 0x3d408312;
            fieldDrawSettings[field].clearBlue = 0x3dc00000;
            fieldDrawSettings[field].clearAlpha = 0x3f800000;
        }
        fieldDrawSettings[field].lightFlagOff = 0;
        for (slot = 0; slot < 18; slot++) {
            *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 8) = 0;
            *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 80) = 0;
            *(u8 *)((char *)fieldDrawSettings + field * 208 + slot + 168) = 1;
        }
        if (field == 466) {
            fieldDrawSettings[field].nearPlane = 0x3f800000;
            for (slot = 0; slot < 18; slot++) {
                *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 8) = 31;
                *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 80) = -16;
            }
        }
        if (field == 154) {
            fieldDrawSettings[field].model0ShiftZ = 9;
            fieldDrawSettings[field].model1ShiftZ = 7;
        }
        if (field == 155) {
            fieldDrawSettings[field].model0ShiftZ = 9;
        }
        if (field == 204) {
            fieldDrawSettings[field].model6ShiftY = 11;
            fieldDrawSettings[field].model7ShiftY = 11;
            fieldDrawSettings[field].model7ShiftZ = -34;
            fieldDrawSettings[field].model6ShiftZ = -34;
        }
        if (field == 294) {
            fieldDrawSettings[field].model0ShiftZ = 4;
            fieldDrawSettings[field].model0ShiftY = -10;
            fieldDrawSettings[field].model1ShiftZ = 4;
            fieldDrawSettings[field].model1ShiftY = -10;
            fieldDrawSettings[field].model2ShiftZ = 4;
            fieldDrawSettings[field].model2ShiftY = -10;
            fieldDrawSettings[field].model3ShiftZ = 0;
            fieldDrawSettings[field].model3ShiftY = -10;
        }
        if (field == 295) {
            fieldDrawSettings[field].model0ShiftZ = 8;
            fieldDrawSettings[field].model0ShiftY = -10;
            fieldDrawSettings[field].model1ShiftZ = 2;
            fieldDrawSettings[field].model1ShiftY = -12;
            fieldDrawSettings[field].model2ShiftZ = 4;
            fieldDrawSettings[field].model2ShiftY = -10;
            fieldDrawSettings[field].model3ShiftZ = 0;
            fieldDrawSettings[field].model3ShiftY = -10;
        }
        if (field == 322) {
            fieldDrawSettings[field].model4ShiftZ = 25;
            fieldDrawSettings[field].model5ShiftZ = 25;
        }
        if (field == 141) {
            for (slot = 0; slot < 18; slot++) {
                if (slot == 1) {
                    *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 8) = 22;
                } else {
                    *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 8) = 0;
                }
                *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 80) = 0;
            }
        }
        if (field == 202) {
            for (slot = 0; slot < 18; slot++) {
                *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 80) = 11;
            }
        }
        if (field == 704) {
            fieldDrawSettings[field].model1Shown = 0;
            fieldDrawSettings[field].model2Shown = 0;
        }
        if (field == 444) {
            for (slot = 0; slot < 18; slot++) {
                *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 80) = 10;
            }
        }
        if (field == 323 || field == 324) {
            for (slot = 0; slot < 18; slot++) {
                *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 80) = 12;
            }
        }
        if (field == 258) {
            for (slot = 0; slot < 18; slot++) {
                *(int *)((char *)fieldDrawSettings + field * 208 + slot * 4 + 80) = 28;
            }
        }
        if (field == 138) {
            fieldDrawSettings[field].nearPlane = 0x41800000;
        }
        if (field == 139) {
            fieldDrawSettings[field].nearPlane = 0x41f00000;
        }
        if (field == 253) {
            fieldDrawSettings[field].holdsLastFrame = 1;
            fieldDrawSettings[field].nearPlane = 0x42600000;
        }
        if (field == 697) {
            fieldDrawSettings[field].holdsLastFrame = 1;
        }
        if (field == 414) {
            fieldDrawSettings[field].holdsLastFrame = 1;
        }
    }
    for (field = 0; field < 55; field++) {
        fieldDrawSettings[farNearPlaneFields[field]].nearPlane = 0x44000000;
    }
    for (field = 0; field < 12; field++) {
        fieldDrawSettings[fieldsWithoutLightFlag[field]].lightFlagOff = 1;
    }
    for (field = 0; field < 1; field++) {
        fieldDrawSettings[shiftedLayerFields[field]].layer2ShiftDown = shiftedLayerDistances[field];
    }
    for (field = 1; field < 2; field++) {
        fieldDrawSettings[shiftedLayerFields[field]].layersShiftDown = shiftedLayerDistances[field];
    }
    for (field = 0; field < 9; field++) {
        fieldDrawSettings[standingModelFields[field]].standingModel = standingModelNumbers[field];
    }
    for (field = 0; field < 5; field++) {
        fieldDrawSettings[linesStopFields[field]].linesStopLocked = 1;
    }
    ReadFieldFileSizes();
}

/* WHAT IT DOES: Reads how much memory each unpacked field file needs.
 * HOW: Reads the 787 sizes of flevel.siz from archive 1 and stores each with 2,000,000 bytes to
 *      spare. Does nothing when no archives are used.
 * Entry: nothing.
 * Exit: 1, or 0 when the file is not in the archive. */
/* @implements 0x0060F5CA ff7 ReadFieldFileSizes */
int ReadFieldFileSizes(void)
{
    int index;
    int unused;
    void *sizeFile;
    int *mySizes;
    MemoryBlock *fileData;
    int fileSizeNow;

    if (!fieldUsesArchives) {
        return 1;
    }
    sizeFile = (void *)FindArchiveFile("flevel.siz", 1);
    if (sizeFile) {
        fileSizeNow = GetArchiveFileSize(sizeFile, 1);
        fileData = AllocateMemory(fileSizeNow, "C:\\FF7\\field\\src\\ad_app.cpp", 0x781);
        ReadArchiveFile(sizeFile, 1, (int)fileData, fileSizeNow);
        mySizes = (int *)fileData;
        for (index = 0; index < 787; index++) {
            fieldDrawSettings[index].unpackedSize = mySizes[index] + 0x1e8480;
        }
        if (fileData) {
            FreeMemory((int)fileData, "C:\\FF7\\field\\src\\ad_app.cpp", 0x78e);
            fileData = 0;
        }
    } else {
        return 0;
    }
    return 1;
}
