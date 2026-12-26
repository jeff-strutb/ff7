#include "game.h"

/* WHAT IT DOES: Does nothing.
 * HOW: It stands where a part of the game has the routine for its start.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00741C40 ff7 StartWorldMapIdle */
void StartWorldMapIdle(void)
{
}

/* WHAT IT DOES: Does nothing.
 * HOW: It stands where a part of the game has the routine for its end.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00741C45 ff7 StopWorldMapIdle */
void StopWorldMapIdle(void)
{
}

/* WHAT IT DOES: Writes a text on the screen with the routines of Windows, and the place on the
 *      map below it.
 * HOW: Yellow on blue. A help from the time the game was made; nothing calls it.
 * Entry: the place on the screen, the text and the device to write on.
 * Exit: nothing. */
/* @implements 0x00741C4A ff7 DrawWorldDebugText */
void DrawWorldDebugText(int left, int top, int text, int device)
{
    SetBkColor(device, 0xff0000);
    SetTextColor(device, 0xffff);
    TextOutA(device, left, top, text, lstrlenA(text));
    TextOutA(device, 0, worldScreenHeight - 32, (int)worldPositionText, lstrlenA((int)worldPositionText));
}

/* WHAT IT DOES: Prepares the world map when the game goes into it.
 * HOW: When it comes back from the menu only the clock is set. Else it reads the screen size,
 *      takes the memory, clears the state and hides all models. The view reaches from depth 250
 *      to 40000. The clock runs 30 frames a second, and a frame counts as late below 22 frames
 *      a second.
 * Entry: the game's graphics record.
 * Exit: nothing. */
/* @implements 0x00741CB5 ff7 EnterWorldMap */
void EnterWorldMap(GraphicsState *graphics)
{
    int sizeMode;
    int slot;
    int flags;

    LogText(worldStartLogText);
    if (!worldMenuOpen) {
        sizeMode = ReadScreenSizeMode();
        flags = 0x4051;
        SetSkeletonFlags(&flags);
        ResetWorldVehicleSound();
        worldTextureCount = 0;
        mapKindNumber = worldTextureCount;
        if (sizeMode == 2) {
            worldScreenLeft = 0;
            worldScreenTop = 0;
            worldScreenScale = 2;
            worldScreenScaleFloat = 2.0f;
            worldScreenWidth = 640;
            worldScreenHeight = 480;
            SetMenuScreenSize(2);
        } else {
            if (sizeMode == 1) {
                worldScreenLeft = 160;
                worldScreenTop = 120;
                SetMenuScreenSize(1);
            } else {
                worldScreenLeft = 0;
                worldScreenTop = 0;
                SetMenuScreenSize(0);
            }
            worldScreenScale = 1;
            worldScreenScaleFloat = 1.0f;
            worldScreenWidth = 320;
            worldScreenHeight = 240;
        }
        PsxSetColumnOrder(1);
        PsxSetViewSize(0, 0x406e0000);
        SetInputRepeat(200, 50);
        AllocWorldMemory();
        isWorldMapStarted = 0;
        isWorldMapDone = isWorldMapStarted;
        isWorldStateReset = isWorldMapDone;
        for (slot = 0; slot < 3; slot++) {
            playerModelSlotParts[slot].isDrawn = 0;
        }
        for (slot = 0; slot < 13; slot++) {
            worldModelSlotParts[slot].isDrawn = 0;
        }
        SetViewport(worldScreenLeft, worldScreenTop, worldScreenWidth, worldScreenHeight, graphics);
        loadedWorldMapKind = -1;
        graphics->nearPlane = 0x43fa0000;
        graphics->farPlane = 40000.0f;
    }
    worldFrameTicks = graphics->clockFrequency / worldFrameRate;
    isWorldFrameLate = 0;
    isWorldFrameWaitOn = 0;
    SetWorldDrawingOn(1);
    SetWorldFrameSkipOn(1);
    StopWorldFlash();
    ClearMarkedWorldFlash();
    worldLateTicks = graphics->clockFrequency / worldLateFrameRate;
}

/* WHAT IT DOES: Frees the world map when the game ends or goes elsewhere from its menu.
 * HOW: Does nothing when the menu was not opened from the map.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00741F10 ff7 CloseWorldMapFromMenu */
void CloseWorldMapFromMenu(void)
{
    if (worldMenuOpen) {
        FreeWorldPictures();
        FreeWorldModels();
        FreeWorldPlayerModel();
        FreeWorldMemory();
        FreeWorldLights();
    }
}

/* WHAT IT DOES: Frees the world map when the game goes out of it.
 * HOW: Does nothing when only the menu opens. Else it frees all, and the reason for the end
 *      picks the next part: 0 the field, 1 a battle, 2 the ending.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00741F37 ff7 LeaveWorldMap */
void LeaveWorldMap(void)
{
    if (!worldMenuOpen) {
        FreeWorldPictures();
        FreeWorldModels();
        FreeWorldPlayerModel();
        FreeWorldMemory();
        FreeWorldLights();
        if (currentFieldId != nearestExitField || !nearestExitField) {
        } else {
            nearestExitField = 0;
            preloadState = 0;
        }
        fieldDrawBuffer = drawnWorldBuffer;
        currentFieldId = fieldRequestValue;
        switch (worldMapExit) {
        case 0:
            previousModule = 3;
            currentGameMode = 1;
            break;
        case 1:
            previousModule = 3;
            currentGameMode = 23;
            break;
        case 2:
            fieldRequest = 10;
        }
    }
    LogText(worldEndLogText);
}

/* WHAT IT DOES: Draws one frame of the world map.
 * HOW: Clears the screen, begins the scene, runs the routine in worldDrawRoutine and ends the
 *      scene. When isWorldFrameLate is set it does so a second time. Then, when isWorldMapDone
 *      or worldMenuOpen asks for it, hands over the routines of the next part of the game. Each
 *      empty if (0) is a test the compiler left out: no code of it is left, only a gap in the
 *      order the registers are used.
 * Entry: the game's main record.
 * Exit: nothing. */
/* @implements 0x00742009 ff7 UpdateWorldMap */
void UpdateWorldMap(GraphicsState *graphics)
{
    int unused[52];
    int unusedFlag;
    int background;
    int theGreen;
    int thisBlue;
    int alpha;

    unusedFlag = 1;
    if (isWorldFrameWaitOn) {
        WaitForWorldFrame((int)graphics);
    }
    if (isWorldFrameLate) {
        isWorldFrameWaitOn = 0;
    } else {
        isWorldFrameWaitOn = 1;
    }
    ReadClockCounter((int)worldFrameStart);
    ReadInputDevices(0);
    UpdateSound();
    ResetDeferredDrawings(graphics);
    ResetDepthSortedDrawings(graphics);
    ResetInstancePool(graphics);
    ResetSpritePools(graphics);
    thisBlue = 0;
    theGreen = 0;
    background = 0;
    alpha = 0x3f800000;
    SetBackgroundColour((int)&background, graphics);
    ClearScreenParts(1, 1, 1, graphics);
    if (BeginScene(0, graphics)) {
        if (isWorldFrameLate) {
            SetWorldDrawingOn(0);
        } else {
            SetWorldDrawingOn(1);
        }
        drawnWorldBuffer = RunWorldMapFrame(&worldMapExit, &worldStartPlace, &worldEncounter, 0);
        ((int (*)())worldDrawRoutine)();
        DrawDeferredDrawings(graphics);
        DrawDepthSortedDrawings(graphics);
        StartDrawPass(1, graphics);
        DrawSpriteBlocks((DrawingList *)worldFadeLists[0], graphics);
        if (1 && isWorldFrameLate) {
            isWorldFrameWaitOn = 1;
            isWorldFrameLate = 0;
            SetWorldDrawingOn(1);
            graphics->framesCounted += 1.0;
            ResetDeferredDrawings(graphics);
            ResetDepthSortedDrawings(graphics);
            ResetInstancePool(graphics);
            ResetSpritePools(graphics);
            ReadClockCounter((int)worldFrameStart);
            ReadInputDevices(0);
            drawnWorldBuffer = RunWorldMapFrame(&worldMapExit, &worldStartPlace, &worldEncounter, 0);
            ((int (*)())worldDrawRoutine)();
            DrawDeferredDrawings(graphics);
            DrawDepthSortedDrawings(graphics);
            StartDrawPass(1, graphics);
            DrawSpriteBlocks((DrawingList *)worldFadeLists[0], graphics);
        }
        EndScene(graphics);
        if (0) {
            /* left out by the compiler */
        }
        if (0) {
            /* left out by the compiler */
        }
    }
    if (isWorldMapDone) {
        isWorldMapStarted = 0;
        isWorldMapDone = isWorldMapStarted;
        ReadGameModeHandlers((GameModeRoutines *)nextWorldMode, graphics);
        nextWorldModeMouse = (int)OnMainMouseMove;
        nextWorldModeKey = (int)OnMainKey;
        nextWorldModeFrame = (int)RunMainMode;
        nextWorldModeEnter = (int)EnterMainMode;
        nextWorldModeLeave = (int)LeaveMainMode;
        RequestGameMode((int)nextWorldMode, graphics);
    } else if (worldMenuOpen) {
        ReadGameModeHandlers((GameModeRoutines *)nextWorldMode, graphics);
        nextWorldModeMouse = (int)MenuModuleEventA;
        nextWorldModeKey = (int)MenuModuleEventB;
        nextWorldModeFrame = (int)RunMenuModule;
        nextWorldModeEnter = (int)EnterMenuModule;
        nextWorldModeLeave = (int)LeaveMenuModule;
        RequestGameMode((int)nextWorldMode, graphics);
    }
}

/* WHAT IT DOES: Draws all lists of a frame on the overworld.
 * HOW: First 22 textures that must lie below the others, then the rest of the ground, the sky
 *      and the parts of the great snake. Then clouds, the picture in the sky, shadows, models,
 *      map, effects, markers and the message window.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00742339 ff7 DrawOverworld */
void DrawOverworld(void)
{
    u32 i;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (!IsWorldDrawingOn()) {
    } else {
        StartDrawPass(0, graphics);
        for (i = 0; i < 22; i++) {
            DrawSpriteBlocks((DrawingList *)worldTextures[texturesNotLoaded[i]], graphics);
        }
        for (i = 0; i < worldTextureCount; i++) {
            if (!IsMovingTextureNumber(i)) {
                DrawSpriteBlocks((DrawingList *)worldTextures[i], graphics);
            }
        }
        DrawSpriteBlocks(worldSkyList, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSpriteBlocks(midgarZolomList, graphics);
        StartDrawPass(1, graphics);
        DrawSpriteBlocks(worldCloudList, graphics);
        DrawSpriteBlocks(worldMeteorList, graphics);
        StartDrawPass(1, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSpriteBlocks(worldShadowPicture, graphics);
        StartDrawPass(0, graphics);
        DrawWorldModels(graphics);
        StartDrawPass(1, graphics);
        DrawSpriteBlocks(radarViewCone, graphics);
        DrawSpriteBlocks(worldMapPicture, graphics);
        DrawSpriteBlocks(radarPicture, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSpriteBlocks(worldEffectListMixed, graphics);
        DrawSpriteBlocks(worldEffectListAdded, graphics);
        DrawSpriteBlocks(worldEffectListTaken, graphics);
        DrawSpriteBlocks(worldEffectListQuarter, graphics);
        DrawSpriteBlocks(radarMarkers, graphics);
        if (worldMessageDrawn) {
            SetFieldWindowOffsetY(0);
            DrawFieldWindows((MessageWindow *)&fieldWindows[0].text, 1, !GetWorldBufferIndex());
            FlushFieldWindows();
            worldMessageDrawn = 0;
            SetViewport(worldScreenLeft, worldScreenTop, worldScreenWidth, worldScreenHeight, graphics);
        }
    }
}

/* WHAT IT DOES: Draws all lists of a frame under water.
 * HOW: The ground, the models, the map, the effects, the markers and the message window.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x007425B0 ff7 DrawUnderwaterMap */
void DrawUnderwaterMap(void)
{
    u32 i;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (!IsWorldDrawingOn()) {
    } else {
        StartDrawPass(0, graphics);
        for (i = 0; i < worldTextureCount; i++) {
            DrawSpriteBlocks((DrawingList *)worldTextures[i], graphics);
        }
        DrawWorldModels(graphics);
        StartDrawPass(1, graphics);
        DrawSpriteBlocks(radarViewCone, graphics);
        DrawSpriteBlocks(worldMapPicture, graphics);
        DrawSpriteBlocks(radarPicture, graphics);
        SetRenderFeature(2, 0, graphics);
        DrawSpriteBlocks(worldEffectListMixed, graphics);
        DrawSpriteBlocks(worldEffectListAdded, graphics);
        DrawSpriteBlocks(worldEffectListTaken, graphics);
        DrawSpriteBlocks(worldEffectListQuarter, graphics);
        DrawSpriteBlocks(worldShadowPicture, graphics);
        DrawSpriteBlocks(radarMarkers, graphics);
        if (worldMessageDrawn) {
            SetFieldWindowOffsetY(0);
            DrawFieldWindows((MessageWindow *)&fieldWindows[0].text, 1, !GetWorldBufferIndex());
            FlushFieldWindows();
            worldMessageDrawn = 0;
            SetViewport(worldScreenLeft, worldScreenTop, worldScreenWidth, worldScreenHeight, graphics);
        }
    }
}

/* WHAT IT DOES: Draws all lists of a frame in the snowfield.
 * HOW: The ground, the models, two lists of snow, the shadows and the message window. There is
 *      no map.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00742749 ff7 DrawSnowfield */
void DrawSnowfield(void)
{
    u32 i;
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    if (!IsWorldDrawingOn()) {
    } else {
        StartDrawPass(0, graphics);
        for (i = 0; i < worldTextureCount; i++) {
            DrawSpriteBlocks((DrawingList *)worldTextures[i], graphics);
        }
        StartDrawPass(0, graphics);
        DrawWorldModels(graphics);
        StartDrawPass(1, graphics);
        DrawSpriteBlocks((DrawingList *)snowLists[0], graphics);
        DrawSpriteBlocks(snowListSecond, graphics);
        DrawSpriteBlocks(worldShadowPicture, graphics);
        if (worldMessageDrawn) {
            SetFieldWindowOffsetY(0);
            DrawFieldWindows((MessageWindow *)&fieldWindows[0].text, 1, !GetWorldBufferIndex());
            FlushFieldWindows();
            worldMessageDrawn = 0;
            SetViewport(worldScreenLeft, worldScreenTop, worldScreenWidth, worldScreenHeight, graphics);
        }
    }
}

/* WHAT IT DOES: Draws all models that are shown in this frame.
 * HOW: The player's figure first, then the models of the set. A model that is blended with what
 *      lies behind it is drawn in the pass for that.
 * Entry: the game's graphics record.
 * Exit: nothing. */
/* @implements 0x00742870 ff7 DrawWorldModels */
void DrawWorldModels(GraphicsState *graphics)
{
    int i;
    int count;

    if (!IsWorldDrawingOn()) {
    } else {
        if (playerModelSlotParts[0].isDrawn) {
            DrawSkeletonFrame(playerModelSlotParts[0].picture, (SkeletonAnimation *)*(int *)((char *)playerModelSlotParts[0].animations + playerModelSlotParts[0].animation * 4), (ModelStance *)playerModelSlotPlacement, (Skeleton *)playerModelSlotParts[0].skeleton, graphics);
        }
        count = GetWorldModelCount();
        for (i = 0; i < count; i++) {
            if (worldModelSlotParts[i].isDrawn) {
                if (worldModelSlotParts[i].isBlended) {
                    StartDrawPass(1, graphics);
                }
                DrawSkeletonFrame(worldModelSlotParts[i].picture, (SkeletonAnimation *)*(int *)((char *)worldModelSlotParts[i].animations + worldModelSlotParts[i].animation * 4), (ModelStance *)(i * 184 + (int)worldModelSlotPlacements), (Skeleton *)worldModelSlotParts[i].skeleton, graphics);
                if (worldModelSlotParts[i].isBlended) {
                    StartDrawPass(0, graphics);
                }
            }
        }
    }
}

/* WHAT IT DOES: Waits until it is time for the next frame.
 * HOW: Reads the clock again and again until a thirtieth of a second is over. When a frame took
 *      too long the next picture is left out, if that is allowed, and the time that was lost is
 *      taken off the next wait. A fixed number of ticks, 358484.5, is taken off the first
 *      reading.
 * Entry: the game's graphics record, which is not used.
 * Exit: nothing. */
/* @implements 0x007429A4 ff7 WaitForWorldFrame */
void WaitForWorldFrame(int graphics)
{
    int gone[2];
    double ticks[1];

    *(int *)ticks = 0;
    *(int *)((char *)ticks + 4) = 0;
    ReadClockCounter((int)worldFrameNow);
    SubtractClockTime((int)worldFrameNow, (int)worldFrameStart, (int)gone);
    ticks[0] = ClockTimeToDouble((ClockReading *)gone) - 358484.5;
    if (!isWorldFrameLate) {
        if (ticks[0] <= worldFrameTicks) {
            while (ticks[0] < worldFrameTicks) {
                ReadClockCounter((int)worldFrameNow);
                SubtractClockTime((int)worldFrameNow, (int)worldFrameStart, (int)gone);
                ticks[0] = ClockTimeToDouble((ClockReading *)gone);
            }
            isWorldFrameLate = 0;
            *(int *)&worldLostTicks = 0;
            worldLostTicksUpper = 0;
        } else if (ticks[0] <= worldLateTicks) {
            isWorldFrameLate = 0;
        } else {
            worldLostTicks = ticks[0] - worldLateTicks;
            if (IsWorldFrameSkipOn()) {
                isWorldFrameLate = 1;
            } else {
                isWorldFrameLate = 0;
            }
        }
    } else {
        while (worldLateTicks - worldLostTicks > ticks[0]) {
            ReadClockCounter((int)worldFrameNow);
            SubtractClockTime((int)worldFrameNow, (int)worldFrameStart, (int)gone);
            ticks[0] = ClockTimeToDouble((ClockReading *)gone);
        }
        isWorldFrameLate = 0;
        *(int *)&worldLostTicks = 0;
        worldLostTicksUpper = 0;
    }
}

/* WHAT IT DOES: Tells whether the world map is drawn.
 * HOW: It is off while a picture is left out to catch up.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00742B29 ff7 IsWorldDrawingOn */
int IsWorldDrawingOn(void)
{
    return isWorldDrawingEnabled;
}

/* WHAT IT DOES: Switches drawing on or off.
 * HOW: Writes the variable.
 * Entry: 1 or 0.
 * Exit: nothing. */
/* @implements 0x00742B33 ff7 SetWorldDrawingOn */
void SetWorldDrawingOn(int isOn)
{
    isWorldDrawingEnabled = isOn;
}

/* WHAT IT DOES: Lets pictures be left out when the game is late, or not.
 * HOW: It is switched off when the map is about to end.
 * Entry: 1 or 0.
 * Exit: nothing. */
/* @implements 0x00742B40 ff7 SetWorldFrameSkipOn */
void SetWorldFrameSkipOn(int isOn)
{
    isWorldFrameSkipEnabled = isOn;
}

/* WHAT IT DOES: Tells whether pictures may be left out.
 * HOW: Reads the variable.
 * Entry: nothing.
 * Exit: 1 or 0. */
/* @implements 0x00742B4D ff7 IsWorldFrameSkipOn */
int IsWorldFrameSkipOn(void)
{
    return isWorldFrameSkipEnabled;
}
