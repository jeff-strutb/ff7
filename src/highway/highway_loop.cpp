/* @flags /Od /Ob1 /GX */
#include "game.h"

/* The parts of the motorcycle game that are made at its start and thrown away at its end. */
struct HighwayMatrixSet {
    char _00[24];

    HighwayMatrixSet();
    ~HighwayMatrixSet();
};

struct HighwayCameraObject {
    char _00[192];

    HighwayCameraObject();
};

struct HighwayModelList {
    char _00[8];

    HighwayModelList();
    ~HighwayModelList();
};

struct HighwayNodeList {
    char _00[51324];

    HighwayNodeList();
};

struct HighwayBackdropObject {
    char _00[24];

    HighwayBackdropObject();
};

struct HighwayDisplayObject {
    char _00[120];

    HighwayDisplayObject();
    ~HighwayDisplayObject();
};

struct HighwayRoadObject {
    char _00[284];

    HighwayRoadObject();
    ~HighwayRoadObject();
};

/* One part of a colour, cut off at full. */
inline u8 ColourPart(float v)
{
    if (v >= 255.0f) {
        return 255;
    }
    return (int)v;
}

/* WHAT IT DOES: Sets up the holder of the chase's data file before the program starts.
 * HOW: Clears the holder, then registers the routine that frees it at the end of the program.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064FF90 ff7 InitHighwayDataObject */
void InitHighwayDataObject(void)
{
    ClearHighwayDataObject();
    RegisterHighwayDataExit();
}

/* WHAT IT DOES: Clears the holder of the chase's data file.
 * HOW: Sets the pointer to the data and the mark that it is loaded to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064FF9F ff7 ClearHighwayDataObject */
void ClearHighwayDataObject(void)
{
    highwayData = 0;
    highwayDataLoaded = 0;
}

/* WHAT IT DOES: Sees to it that the data file is freed when the program ends.
 * HOW: Hands FreeHighwayDataAtExit to atexit.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064FFB8 ff7 RegisterHighwayDataExit */
void RegisterHighwayDataExit(void)
{
    atexit((void (*)())FreeHighwayDataAtExit);
}

/* WHAT IT DOES: Frees the data file of the chase when the program ends.
 * HOW: Calls the destructor of the holder.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0064FFCA ff7 FreeHighwayDataAtExit */
void FreeHighwayDataAtExit(void)
{
    ((Object *)&highwayData)->DestroyHighwayData();
}

/* WHAT IT DOES: Sets every value of the chase back to its start.
 * HOW: Reads whether this is the story or the minigame, and the best score from its two bytes
 *      in the save data. Sets the distances of the fog to 3000 and 6000 and the speed to 122.
 *      Gives Cloud, Barret, Aerith, Tifa and Red XIII 65535 hit points each. Finds the list of
 *      events: block 17 of the data file for the story, 31 for the minigame. Bit 2 of the view
 *      flags sets the speed to 0.
 * Entry: nothing.
 * Exit: all counters are 0 and the first event is next. */
/* @implements 0x0064FFD9 ff7 ResetHighwayGame */
void ResetHighwayGame(void)
{
    int eventBlock;
    HighwayEvent *eventList;
    int myStoryBlock;
    int theI;

    isHighwayMinigame = savedHighwayKind;
    highwayScore = 0;
    highwayBestScore = 0;
    highwayBestScore += savedHighwayBestHigh * 256;
    highwayBestScore += savedHighwayBestLow;
    highwayFogNear = 0xbb8;
    highwayFogFar = 0x1770;
    highwaySpare16800 = 0x41a0;
    highwaySpare20300 = 0x4f4c;
    highwaySpeed = 122;
    highwayIsOver = 0;
    highwaySpareFlag = 0;
    highwayEnemiesLeave = 0;
    highwayDistance = 0;
    highwayPieceCount = 0;
    highwayPieceRest = 0;
    highwaySpareZero = 0;
    highwaySpare128 = 128;
    cloudLoudness = 0;
    highwaySpareCounter = 0;
    nearestEnemyLoudness = 0;
    cloudLoudnessCopy = 0;
    highwayChannel1Lock = 0;
    highwayChannel2Lock = 0;
    highwayParty[0].maxHp = 0xffff;
    aerithChaseMaxHp = 0xffff;
    redXiiiChaseMaxHp = 0xffff;
    barretChaseMaxHp = 0xffff;
    tifaChaseMaxHp = 0xffff;
    for (theI = 0; theI < 5; theI++) {
        highwayParty[theI].damageSum = 0;
        highwayParty[theI].spareZero = 0;
        highwayParty[theI].flash = 0;
        highwayParty[theI].hp = highwayParty[theI].maxHp;
        highwayParty[theI].faceFrame = 1;
    }
    highwayBossEnding = 0;
    highwaySpinEnding = 0;
    highwayStage = 1;
    if (highwayViewFlags & 2) {
        highwaySpeed = 0;
    }
    if (!isHighwayMinigame) {
        myStoryBlock = HighwayBlockOffset(17);
        if (myStoryBlock >= highwayDataSize) {
            eventList = 0;
        } else {
            eventList = (HighwayEvent *)(highwayData + myStoryBlock);
        }
        highwayEvents = eventList;
    } else {
        eventBlock = HighwayBlockOffset(31);
        highwayEvents = eventBlock >= highwayDataSize ? 0 : (HighwayEvent *)(highwayData + eventBlock);
    }
    nextHighwayEvent = 0;
}

/* WHAT IT DOES: Starts the motorcycle game.
 * HOW: Opens the archive high-us.lgp, reads aaaa.adr and baaa.bin, makes the parts of the game
 *      one after the other and runs the set-up functions. Loads ten sound effects and starts
 *      the music; the sounds 179 and 299 run on channels 4 and 3 from the start. If a
 *      constructor throws, the memory it was to fill is freed by code the compiler adds.
 * Entry: nothing
 * Exit: returns 1, or 0 when a file or a part is missing; highwayRunning = 1 on success */
/* @implements 0x0065023D ff7 StartHighwayGame */
int StartHighwayGame(void)
{
    GraphicsState *graphics;
    int i;
    int result;

    highwayRunning = 0;
    graphics = GetGraphicsState();
    PsxSetColumnOrder(1);
    SetSourceConversion(highwayConvertsSource);
    highwayDirectory = (s8 *)GetHighwayPath();
    if (highwayUsesArchive && !OpenArchive("high-us.lgp", 8)) {
        return 0;
    }
    if (!((Object *)&highwayData)->LoadHighwayData((void *)"aaaa.adr", (void *)"baaa.bin")) {
        return 0;
    }
    highwayMatrices = (HighwayMatrixPointers *)(new HighwayMatrixSet);
    ResetHighwayGame();
    highwayCamera = (HighwayCameraView *)(new HighwayCameraObject);
    if (!highwayCamera) {
        return 0;
    }
    highwayModels = (int)(new HighwayModelList);
    if (!highwayModels) {
        return 0;
    }
    ((Object *)highwayModels)->LoadHighwayModels();
    highwayNodes = (PsxTurnMatrix *)(new HighwayNodeList);
    highwayBackdrop = (HighwayBackdropFlags *)(new HighwayBackdropObject);
    ((Object *)highwayBackdrop)->MakeHighwayBackdrop();
    highwayDisplay = (HighwayDisplaySwitches *)(new HighwayDisplayObject);
    highwayRoad = (HighwayRoadPieces *)(new HighwayRoadObject);
    if (!highwayRoad) {
        return 0;
    }
    result = ((int (*)(GraphicsState *))StartHighwayActors)(GetGraphicsState());
    ResetHighwayEffects();
    OpenSnowboardText(24, 240, 640, 240, 0, 0);
    ClearHighwayInput();
    for (i = 9; i >= 0; i--) {
        LoadSoundEffect(highwaySoundList[i], 0);
    }
    StartHighwayMusic();
    PlayHighwaySound(179, 4, 0);
    PlayHighwaySound(299, 3, 0);
    highwayRunning = 1;
    return 1;
}

/* WHAT IT DOES: Ends the motorcycle game.
 * HOW: Silences music and sounds. Writes the results into the save data: the last and the best
 *      score in the minigame, or the hit points of the five in the story. The five go into the
 *      saved script variables from 372 on, low byte first: Cloud, Barret, Tifa, Aerith, Red
 *      XIII. Then frees the parts of the game and closes the archive.
 * Entry: nothing
 * Exit: nothing */
/* @implements 0x006505A5 ff7 EndHighwayGame */
void EndHighwayGame(void)
{
    int place;
    int theI;

    StopMidi();
    highwaySoundRequest->command = 184;
    highwaySoundRequest->firstValue = 0;
    RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, 0, 0, 0, 0, 0, 0, 0);
    for (theI = 9; theI >= 0; theI--) {
        UnloadSoundEffect(highwaySoundList[theI], 15);
    }
    CloseSnowboardText();
    if (isHighwayMinigame == 1) {
        if (highwayScore > highwayBestScore) {
            highwayBestScore = highwayScore;
        }
        savedHighwayBestHigh = (highwayBestScore & 0xff00) >> 8;
        savedHighwayBestLow = highwayBestScore & 0xff;
        savedHighwayScoreHigh = (highwayScore & 0xff00) >> 8;
        savedHighwayScoreLow = highwayScore & 0xff;
    } else {
        place = 372;
        savedVars[place] = highwayParty[0].hp & 0xff;
        place++;
        savedVars[place] = (highwayParty[0].hp & 0xff00) >> 8;
        place++;
        savedVars[place] = barretChaseHp & 0xff;
        place++;
        savedVars[place] = (barretChaseHp & 0xff00) >> 8;
        place++;
        savedVars[place] = tifaChaseHp & 0xff;
        place++;
        savedVars[place] = (tifaChaseHp & 0xff00) >> 8;
        place++;
        savedVars[place] = aerithChaseHp & 0xff;
        place++;
        savedVars[place] = (aerithChaseHp & 0xff00) >> 8;
        place++;
        savedVars[place] = redXiiiChaseHp & 0xff;
        place++;
        savedVars[place] = (redXiiiChaseHp & 0xff00) >> 8;
        place++;
    }
    FreeHighwayActors();
    delete (HighwayCameraObject *)highwayCamera;
    delete (HighwayRoadObject *)highwayRoad;
    delete (HighwayDisplayObject *)highwayDisplay;
    delete (HighwayBackdropObject *)highwayBackdrop;
    delete (HighwayNodeList *)highwayNodes;
    delete (HighwayModelList *)highwayModels;
    delete (HighwayMatrixSet *)highwayMatrices;
    ((Object *)&highwayData)->FreeHighwayData();
    if (highwayUsesArchive) {
        CloseArchive(8);
    }
}

/* WHAT IT DOES: Measures how long a frame takes.
 * HOW: The first call only reads the clock and works out the length of one tick. Every later
 *      call takes the difference from the last reading, turns it into parts of 1/25 second and
 *      holds it at 16. Nothing reads the result: the chase goes on by one step a frame.
 * Entry: the graphics record, for the frequency of the clock.
 * Exit: highwayFrameTicks is set. */
/* @implements 0x00650958 ff7 MeasureHighwayFrameTime */
void MeasureHighwayFrameTime(GraphicsState *graphics)
{
    int timeNow;
    int theTimeNowHigh;
    double seconds;
    int elapsed[2];

    if (highwayClockIsNew) {
        ReadClockCounter((int)&highwayLastClock);
        highwaySecondsPerTick = 1.0 / graphics->clockFrequency;
        highwayClockIsNew = 0;
    } else {
        ReadClockCounter((int)&timeNow);
        SubtractClockTime((int)&timeNow, (int)&highwayLastClock, (int)elapsed);
        seconds = ClockTimeToDouble((ClockReading *)elapsed) * highwaySecondsPerTick;
        highwayFrameTicks = seconds * 25.0;
        if (highwayFrameTicks >= 16.0f) {
            highwayFrameTicks = 16.0f;
        }
        highwayLastClock = timeNow;
        highwayLastClockHigh = theTimeNowHigh;
    }
}

/* WHAT IT DOES: Moves and draws one frame of the chase.
 * HOW: Inside one scene it sets the renderer, runs the events, measures the time, moves the
 *      road on, runs the bikes and the truck, then draws backdrop, road, effects and display
 *      and moves the camera. The camera moves last, so all is drawn with the camera of the
 *      frame before. The fade to black is drawn over everything.
 * Entry: the graphics record.
 * Exit: nothing. */
/* @implements 0x00650A06 ff7 DrawHighwayFrame */
void DrawHighwayFrame(GraphicsState *graphics)
{
    int feature;

    if (BeginScene(0, graphics)) {
        ResetInstancePool(graphics);
        ResetSpritePools(graphics);
        ResetDeferredDrawings(graphics);
        for (feature = 0; feature < 22; feature++) {
            SetRenderFeature(feature, 0, graphics);
        }
        SetRenderFeature(15, 1, graphics);
        SetRenderFeature(16, 1, graphics);
        SetRenderFeature(3, 1, graphics);
        SetRenderFeature(2, 1, graphics);
        SetRenderFeature(9, 1, graphics);
        RunHighwayEvents();
        MeasureHighwayFrameTime(graphics);
        AdvanceHighwayRoad();
        RunHighwayActors(highwayViewDistance, graphics);
        DrawHighwayBackdrop();
        DrawHighwayRoad();
        RunHighwayEffects();
        DrawHighwayDisplay();
        MoveHighwayCamera();
        ClearSnowboardText(-1);
        StartDrawPass(1, graphics);
        DrawDeferredDrawings(graphics);
        ((Object *)highwayDisplay)->DrawHighwayFade();
        EndScene(graphics);
    }
}

/* WHAT IT DOES: Drives on along the road.
 * HOW: Adds the speed to the distance and counts the whole road pieces of 256 in it. For every
 *      piece passed, the oldest one loses its objects and is laid anew at the far end. The
 *      place of the actors is 0x2300 ahead of the distance.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00650B41 ff7 AdvanceHighwayRoad */
void AdvanceHighwayRoad(void)
{
    int passedPieces;
    int i;
    int speed;

    speed = highwaySpeed;
    highwayDistance += speed;
    highwayPieceRest += speed;
    passedPieces = highwayPieceRest >> 8;
    highwayPieceRest &= 0xff;
    highwayPieceCount += passedPieces;
    highwayViewDistance = highwayDistance + 0x2300;
    for (i = 0; i < passedPieces; i++) {
        ((Object *)highwayRoad)->ClearHighwayPieceObjects();
        ((Object *)highwayRoad)->LayHighwayPiece();
    }
}

/* WHAT IT DOES: Moves the camera of the chase.
 * HOW: Hands on to the camera object.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00650BDE ff7 MoveHighwayCamera */
void MoveHighwayCamera(void)
{
    ((Object *)highwayCamera)->RunHighwayCamera();
}

/* WHAT IT DOES: Draws the road of the chase.
 * HOW: Hands on to the road object.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00650BEE ff7 DrawHighwayRoad */
void DrawHighwayRoad(void)
{
    ((Object *)highwayRoad)->DrawHighwayRoadPieces();
}

/* WHAT IT DOES: Draws the backdrop of the chase.
 * HOW: Hands on to the backdrop object.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00650BFE ff7 DrawHighwayBackdrop */
void DrawHighwayBackdrop(void)
{
    ((Object *)highwayBackdrop)->DrawHighwayBackdropLayers();
}

/* WHAT IT DOES: Draws the display of the chase.
 * HOW: Hands on to the display object.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00650C0E ff7 DrawHighwayDisplay */
void DrawHighwayDisplay(void)
{
    ((Object *)highwayDisplay)->DrawHighwayDisplayKind();
}

/* WHAT IT DOES: Runs the events of the course and the two endings of the chase.
 * HOW: Counts the locks of the sound channels down. When the road has gone 45 pieces past the
 *      place of the next event, that event is carried out, one a frame: 5, 6, 18 and 19 choose
 *      the camera, 10 to 13, 16, 17, 25 and 26 switch the four parts of the backdrop, 8 sends
 *      the enemies away, 14 brings the boss, 20 and 21 start the endings, 22, 23 and 24 show
 *      the large word ready, the word go and no word, 28 hands Cloud over to the program.
 *      Ending 21, with the word goal, brakes from frame 6 on, fades out from 265 and is over at
 *      400. Ending 20 leads Cloud, the truck and the boss along paths of their own, brakes from
 *      frame 181 on, fades out from 315 with the music, and is over at 450. Sound 577 on
 *      channels 3 and 4 is the braking.
 * Entry: nothing.
 * Exit: the camera, the backdrop, the actors and the speed are changed; highwayIsOver is set at
 *        the end. */
/* @implements 0x00650C1E ff7 RunHighwayEvents */
void RunHighwayEvents(void)
{
    HighwayDisplaySwitches *endDisplay;
    HighwayDisplaySwitches *curFadeDisplay;
    HighwayDisplaySwitches *no_picture_display;
    HighwayDisplaySwitches *goDisplay;
    HighwayDisplaySwitches *displayHere;
    HighwayDisplaySwitches *myDisplay;
    HighwayBackdropFlags *layerFourOnPtr;
    HighwayBackdropFlags *my_layer_four_off;
    HighwayBackdropFlags *layerThreeOnPointer;
    HighwayBackdropFlags *thisLayerThreeOff;
    HighwayBackdropFlags *ownLayerTwoOn;
    HighwayBackdropFlags *backdropKept;
    HighwayBackdropFlags *backdrop;
    HighwayBackdropFlags *layerOneOff;
    HighwayCameraView *camera;
    int volume;
    HighwayActorState *actorNow;

    if (highwayChannel1Lock > 0) {
        highwayChannel1Lock--;
    }
    if (highwayChannel2Lock > 0) {
        highwayChannel2Lock--;
    }
    if (highwayPieceCount - 45 > highwayEvents[nextHighwayEvent].pieceNumber) {
        switch (highwayEvents[nextHighwayEvent].action) {
        case 18:
            if (!(highwayViewFlags & 3)) {
                ((Object *)highwayCamera)->StartHighwayCameraPath(5, 4, 0x27100);
            }
            break;
        case 5:
            if (!(highwayViewFlags & 3)) {
                ((Object *)highwayCamera)->SetHighwayFarRoadsideCamera();
            }
            break;
        case 19:
            if (!(highwayViewFlags & 3)) {
                ((Object *)highwayCamera)->SetHighwayNearRoadsideCamera();
            }
            break;
        case 6:
            if (!(highwayViewFlags & 3)) {
                camera = highwayCamera;
                camera->kind = 1;
            }
            break;
        case 11:
            layerOneOff = highwayBackdrop;
            layerOneOff->showsLayer1 = 0;
            break;
        case 10:
            backdrop = highwayBackdrop;
            backdrop->showsLayer1 = 1;
            break;
        case 13:
            backdropKept = highwayBackdrop;
            backdropKept->showsLayer2 = 0;
            break;
        case 12:
            ownLayerTwoOn = highwayBackdrop;
            ownLayerTwoOn->showsLayer2 = 1;
            break;
        case 17:
            thisLayerThreeOff = highwayBackdrop;
            thisLayerThreeOff->showsLayer3 = 0;
            break;
        case 16:
            layerThreeOnPointer = highwayBackdrop;
            layerThreeOnPointer->showsLayer3 = 1;
            break;
        case 26:
            my_layer_four_off = highwayBackdrop;
            my_layer_four_off->showsLayer4 = 0;
            break;
        case 25:
            layerFourOnPtr = highwayBackdrop;
            layerFourOnPtr->showsLayer4 = 1;
            break;
        case 8:
            firstEnemyLeaves = 1;
            secondEnemyLeaves = 1;
            thirdEnemyLeaves = 1;
            highwayEnemiesLeave = 1;
            break;
        case 14:
            PlayHighwaySound(0, 3, 0);
            PlayHighwaySound(294, 3, 0);
            bossState = 0;
            ((Object *)bossVehicleModel)->ShowHighwayActorModel(1);
            break;
        case 20:
            actorNow = (HighwayActorState *)&highwayActors[0].mode;
            actorNow->spinTimer = 0;
            actorNow->pathBaseSide = -0xc800;
            actorNow->pathBaseForward = 0x38400;
            ((Object *)highwayCamera)->LeadHighwayActor(0, 7);
            actorNow = (HighwayActorState *)&bossState;
            actorNow->pathBaseSide = 0xaa00;
            actorNow->pathBaseForward = 0x1f400;
            actorNow->mode = 6;
            ((Object *)highwayCamera)->LeadHighwayActor(5, 6);
            actorNow = (HighwayActorState *)&truckState;
            actorNow->pathBaseSide = -0xb400;
            actorNow->pathBaseForward = 0x5dc00;
            actorNow->mode = 6;
            ((Object *)highwayCamera)->LeadHighwayActor(1, 8);
            ((Object *)highwayCamera)->StartHighwayCameraPath(2, 4, 0x10000);
            highwayInputLocked = 1;
            highwayBossEnding = 1;
            highwayEndingFrame = 0;
            break;
        case 21:
            if (!highwaySpinEnding) {
                highwayActors[0].partLimit--;
                highwayActors[0].spinTimer = 74;
                truckSwayTimer = 49;
                ((Object *)highwayCamera)->StartHighwayCameraPath(9, 4, 0x10000);
                highwayInputLocked = 1;
                highwaySpinEnding = 1;
                highwayEndingFrame = 0;
                myDisplay = highwayDisplay;
                myDisplay->largePicture = 2;
            }
            break;
        case 22:
            displayHere = highwayDisplay;
            displayHere->largePicture = 1;
            break;
        case 23:
            goDisplay = highwayDisplay;
            goDisplay->largePicture = 3;
            break;
        case 24:
            no_picture_display = highwayDisplay;
            no_picture_display->largePicture = 0;
            break;
        case 28:
            highwayActors[0].mode = 6;
        }
        nextHighwayEvent++;
    }
    if (highwaySpinEnding) {
        if (highwayEndingFrame > 5) {
            if (highwaySpeed > 0) {
                highwaySpeed -= 10;
            }
            if (highwaySpeed < 0) {
                highwaySpeed = 0;
            }
        }
        if (highwayEndingFrame == 265) {
            FadeOutHighwaySounds();
            curFadeDisplay = highwayDisplay;
            curFadeDisplay->fadesOut = 1;
        }
        if (highwayEndingFrame == 5) {
            SetHighwaySoundVolume(127, 3);
            SetHighwaySoundVolume(127, 4);
            SetHighwaySoundPitch(1, 3);
            SetHighwaySoundPitch(1, 4);
            PlayHighwaySound(577, 3, 0);
            PlayHighwaySound(577, 4, 0);
            highwayActors[0].forward -= 0x2800;
            truckForward += 0x6400;
        }
        if (highwayEndingFrame == 25) {
            PlayHighwaySound(0, 3, 0);
            PlayHighwaySound(0, 4, 0);
            SetHighwaySoundVolume(0, 3);
            SetHighwaySoundVolume(0, 4);
        }
        if (highwayEndingFrame == 330) {
            highwayStage = 2;
        }
        if (highwayEndingFrame == 400) {
            highwayIsOver = 1;
        }
        highwayEndingFrame++;
    }
    if (highwayBossEnding) {
        if (highwayEndingFrame > 220) {
            bossEndingFrame++;
        }
        if (highwayEndingFrame > 180) {
            if (highwaySpeed > 0) {
                highwaySpeed -= 3;
            }
            if (highwaySpeed < 0) {
                highwaySpeed = 0;
            }
        }
        if (highwayEndingFrame == 315) {
            FadeOutHighwaySounds();
            endDisplay = highwayDisplay;
            endDisplay->fadesOut = 1;
        }
        if (highwayEndingFrame > 315) {
            volume = 127 - (highwayEndingFrame - 315);
            if (volume < 0) {
                volume = 0;
            }
            SetMidiVolume(volume);
            UpdateSound();
        }
        if (highwayEndingFrame == 184) {
            SetHighwaySoundVolume(127, 3);
            SetHighwaySoundVolume(127, 4);
            SetHighwaySoundPitch(1, 3);
            SetHighwaySoundPitch(1, 4);
            PlayHighwaySound(577, 3, 0);
            PlayHighwaySound(577, 4, 0);
        }
        if (highwayEndingFrame == 203) {
            PlayHighwaySound(0, 3, 0);
            PlayHighwaySound(0, 4, 0);
            SetHighwaySoundVolume(0, 3);
            SetHighwaySoundVolume(0, 4);
        }
        if (highwayEndingFrame == 380) {
            highwayStage = 2;
        }
        if (highwayEndingFrame == 450) {
            highwayIsOver = 1;
        }
        highwayEndingFrame++;
    }
}

/* WHAT IT DOES: Takes hit points from Cloud or from one of the four on the truck.
 * HOW: Aerith is spared once she has fewer than 30 left: the hit becomes 0. Someone who has no
 *      hit points left passes the hit on: the four on the truck are gone through and the last
 *      one found with hit points takes it. Cloud with none left passes it on as well.
 * Entry: the person: 0 Cloud, 1 Barret, 2 Aerith, 3 Tifa, 4 Red XIII; the hit points to take.
 * Exit: hit points, the sum of the hits and the flash of the bar are set. */
/* @implements 0x00651314 ff7 HurtHighwayParty */
void HurtHighwayParty(s8 member, s16 damage)
{
    s8 found;
    s8 candidate;
    s8 i;

    if (aerithChaseHp < 30 && member == 2) {
        damage = 0;
    }
    highwayParty[member].flash = 112;
    highwayParty[member].damageSum += damage;
    if (highwayParty[member].hp > damage) {
        highwayParty[member].hp -= damage;
    } else {
        highwayParty[member].hp = 0;
    }
    if (highwayParty[member].hp < 1) {
        found = 0;
        for (i = 0; i < 4; i++) {
            candidate = (member + i) % 4 + 1;
            if (highwayParty[candidate].hp) {
                member = candidate;
                found = 1;
            }
        }
        if (found == 1) {
            highwayParty[member].flash = 112;
            highwayParty[member].damageSum += damage;
            if (highwayParty[member].hp > damage) {
                highwayParty[member].hp -= damage;
            } else {
                highwayParty[member].hp = 0;
            }
        }
    }
}

/* WHAT IT DOES: Tells how bright something is at a distance.
 * HOW: 1 up to 3000, 0 from 6000 on, and a straight line between them.
 * Entry: the depth.
 * Exit: returns the factor, 0 to 1. */
/* @implements 0x006514A3 ff7 HighwayFogFactor */
float HighwayFogFactor(float depth)
{
    int fogDepth;

    if ((float)highwayFogNear > depth) {
        return 1.0f;
    }
    if ((float)highwayFogFar < depth) {
        return 0.0f;
    }
    return 1.0f - (depth - (float)highwayFogNear) / (float)(fogDepth = highwayFogFar - highwayFogNear);
}

/* WHAT IT DOES: Gives the depth of a point seen through a matrix.
 * HOW: Works out only the third coordinate of the product.
 * Entry: the matrix and the point.
 * Exit: returns the depth. */
/* @implements 0x006514FB ff7 HighwayPointDepth */
float HighwayPointDepth(Matrix4 *matrix, FloatVector *point)
{
    return matrix->m02 * point->x + matrix->m12 * point->y + matrix->m22 * point->z + matrix->m32;
}

/* WHAT IT DOES: Notes the matrix the depth of the next corners is worked out with.
 * HOW: Stores the pointer beside the matrices of the camera. The model effect calls it for each
 *      part.
 * Entry: the matrix of the model.
 * Exit: nothing. */
/* @implements 0x0065152D ff7 SetHighwayFogMatrix */
void SetHighwayFogMatrix(Matrix4 *matrix)
{
    highwayMatrices->fogMatrix = matrix;
}

/* WHAT IT DOES: Darkens a colour with its depth.
 * HOW: HighwayPointDepth gives the depth and HighwayFogFactor the factor for it, 1 near and 0
 *      far; each part of the colour is multiplied by it and cut off at 255.
 * Entry: colour = the colour; point = the place; result = where the result goes
 * Exit: result holds the three parts */
/* @implements 0x0065153D ff7 FogHighwayColour */
void FogHighwayColour(HighwayPlainColour *colour, FloatVector *point, HighwayFoggedColour *result)
{
    float depth;
    float factor;

    depth = HighwayPointDepth(highwayMatrices->fogMatrix, point);
    factor = ((float (*)(int))HighwayFogFactor)(*(int *)&depth);
    result->redPart = ColourPart((float)colour->redPart * factor);
    result->greenPart = ColourPart((float)colour->greenPart * factor);
    result->bluePart = ColourPart((float)colour->bluePart * factor);
}

/* WHAT IT DOES: Fades the sound effects of the chase out.
 * HOW: Sound command 185 brings all channels to volume 0 in 240 steps.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0065161E ff7 FadeOutHighwaySounds */
void FadeOutHighwaySounds(void)
{
    highwaySoundRequest->command = 185;
    highwaySoundRequest->firstValue = 240;
    highwaySoundRequest->secondValue = 0;
    RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, highwaySoundRequest->secondValue, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Starts the music of the chase.
 * HOW: Sound command 184 sets all channels of the sound effects to full volume, then piece 38
 *      is played.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00651678 ff7 StartHighwayMusic */
void StartHighwayMusic(void)
{
    highwaySoundRequest->command = 184;
    highwaySoundRequest->firstValue = 127;
    RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, 0, 0, 0, 0, 0, 0, 0);
    PlayMidiSong(38, 0, 127);
}

/* WHAT IT DOES: Plays a sound effect on one of the four channels.
 * HOW: Channels 1 and 2 can be locked for some frames; a sound that comes in that time is
 *      dropped. A hold below 0 breaks the lock: the sound is played at once and the channel is
 *      locked for that many frames. In that case the command is sent twice, once with the place
 *      0 and once with the place 64.
 * Entry: the number of the sound, the channel 1 to 4, and the frames to lock the channel for.
 * Exit: nothing. */
/* @implements 0x006516CC ff7 PlayHighwaySound */
void PlayHighwaySound(int sound, int channel, int holdFrames)
{
    int isLocked;

    isLocked = 0;
    if (channel == 1 && highwayChannel1Lock > 0) {
        isLocked = 1;
    }
    if (channel == 2 && highwayChannel2Lock > 0) {
        isLocked = 1;
    }
    if (channel == 1 && holdFrames < 0) {
        isLocked = 0;
        highwaySoundRequest->command = 40;
        highwaySoundRequest->firstValue = 0;
        highwaySoundRequest->secondValue = sound;
        RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, highwaySoundRequest->secondValue, 0, 0, 0, 0, 0, 0);
    }
    if (channel == 2 && holdFrames < 0) {
        isLocked = 0;
        highwaySoundRequest->command = 41;
        highwaySoundRequest->firstValue = 0;
        highwaySoundRequest->secondValue = sound;
        RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, highwaySoundRequest->secondValue, 0, 0, 0, 0, 0, 0);
    }
    if (isLocked != 1) {
        if (channel == 1) {
            highwaySoundRequest->command = 40;
        }
        if (channel == 2) {
            highwaySoundRequest->command = 41;
        }
        if (channel == 3) {
            highwaySoundRequest->command = 42;
        }
        if (channel == 4) {
            highwaySoundRequest->command = 43;
        }
        highwaySoundRequest->firstValue = 64;
        highwaySoundRequest->secondValue = sound;
        RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, highwaySoundRequest->secondValue, 0, 0, 0, 0, 0, 0);
    }
    if (!isLocked && channel == 1) {
        highwayChannel1Lock = holdFrames;
    }
    if (!isLocked && channel == 2) {
        highwayChannel2Lock = holdFrames;
    }
    if (channel == 1 && holdFrames < 0) {
        highwayChannel1Lock = -holdFrames;
    }
    if (channel == 2 && holdFrames < 0) {
        highwayChannel2Lock = -holdFrames;
    }
}

/* WHAT IT DOES: Sets the pitch of a sound channel.
 * HOW: Sends one of the sound commands 176 to 179.
 * Entry: the pitch, the channel 1 to 4.
 * Exit: nothing. */
/* @implements 0x006518C1 ff7 SetHighwaySoundPitch */
void SetHighwaySoundPitch(int pitch, int channel)
{
    if (channel == 1) {
        highwaySoundRequest->command = 176;
    }
    if (channel == 2) {
        highwaySoundRequest->command = 177;
    }
    if (channel == 3) {
        highwaySoundRequest->command = 178;
    }
    if (channel == 4) {
        highwaySoundRequest->command = 179;
    }
    highwaySoundRequest->firstValue = pitch;
    RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Sets the volume of a sound channel.
 * HOW: Sends one of the sound commands 160 to 163.
 * Entry: the volume 0 to 127, the channel 1 to 4.
 * Exit: nothing. */
/* @implements 0x0065193D ff7 SetHighwaySoundVolume */
void SetHighwaySoundVolume(int volume, s8 channel)
{
    if (channel == 1) {
        highwaySoundRequest->command = 160;
    }
    if (channel == 2) {
        highwaySoundRequest->command = 161;
    }
    if (channel == 3) {
        highwaySoundRequest->command = 162;
    }
    if (channel == 4) {
        highwaySoundRequest->command = 163;
    }
    highwaySoundRequest->firstValue = volume;
    RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Sets from which side a sound channel is heard.
 * HOW: Sends one of the sound commands 168 to 171.
 * Entry: the side, 0 to 127 with 64 in the middle; the channel 1 to 4.
 * Exit: nothing. */
/* @implements 0x006519C6 ff7 SetHighwaySoundSide */
void SetHighwaySoundSide(s16 side, s8 channel)
{
    if (channel == 1) {
        highwaySoundRequest->command = 168;
    }
    if (channel == 2) {
        highwaySoundRequest->command = 169;
    }
    if (channel == 3) {
        highwaySoundRequest->command = 170;
    }
    if (channel == 4) {
        highwaySoundRequest->command = 171;
    }
    highwaySoundRequest->firstValue = side;
    RunSoundCommand(highwaySoundRequest->command, highwaySoundRequest->firstValue, 0, 0, 0, 0, 0, 0, 0);
}

/* WHAT IT DOES: Makes the matrices of the camera of the chase.
 * HOW: The first is the camera matrix of the graphics record itself. Four more are taken from
 *      memory; all but the first of these are set to the identity.
 * Entry: nothing.
 * Exit: returns this. */
/* @implements 0x00651A4F ff7 Object::InitHighwayMatrixSet */
HighwayMatrixMemory *Object::InitHighwayMatrixSet(void)
{
    GraphicsState *graphics;

    graphics = GetGraphicsState();
    ((HighwayMatrixMemory *)this)->cameraMatrix = (int)graphics->cameraMatrix;
    ((HighwayMatrixMemory *)this)->moveMatrix = (int)AllocSnowboardMemory(64);
    ((HighwayMatrixMemory *)this)->turnMatrix = AllocSnowboardMemory(64);
    ((HighwayMatrixMemory *)this)->rollMatrix = AllocSnowboardMemory(64);
    ((HighwayMatrixMemory *)this)->levelMatrix = AllocSnowboardMemory(64);
    MakeIdentityMatrix((Matrix4 *)((HighwayMatrixMemory *)this)->turnMatrix);
    MakeIdentityMatrix((Matrix4 *)((HighwayMatrixMemory *)this)->rollMatrix);
    MakeIdentityMatrix((Matrix4 *)((HighwayMatrixMemory *)this)->levelMatrix);
    return (HighwayMatrixMemory *)this;
}

/* WHAT IT DOES: Frees the four matrices that were taken from memory.
 * HOW: The first matrix belongs to the graphics record and stays.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00651AE2 ff7 Object::FreeHighwayMatrixSet */
void Object::FreeHighwayMatrixSet(void)
{
    int fourthMatrix;
    int thirdMatrix;
    int matrix;
    int firstMatrix;

    firstMatrix = ((HighwayMatrixFree *)this)->moveMatrix;
    FreeSnowboardMemory(firstMatrix);
    matrix = ((HighwayMatrixFree *)this)->turnMatrix;
    FreeSnowboardMemory(matrix);
    thirdMatrix = ((HighwayMatrixFree *)this)->rollMatrix;
    FreeSnowboardMemory(thirdMatrix);
    fourthMatrix = ((HighwayMatrixFree *)this)->levelMatrix;
    FreeSnowboardMemory(fourthMatrix);
}

/* WHAT IT DOES: Writes a formatted text to the log.
 * HOW: Puts the values into the format in a room of 200 bytes. Nothing in the chase calls it.
 * Entry: the format, then the values.
 * Exit: nothing. */
/* @implements 0x00651B43 ff7 LogHighwayText */
void LogHighwayText(int format, int firstValue)
{
    int values;
    int text[50];

    values = (int)&firstValue;
    vsprintf((int)text, format, values);
    LogText((char *)text);
    values = 0;
}

/* WHAT IT DOES: Frees the memory of a new in StartHighwayGame when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB450 ff7 by StartHighwayGame */

/* WHAT IT DOES: Frees the memory of a new in StartHighwayGame when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB45B ff7 by StartHighwayGame */

/* WHAT IT DOES: Frees the memory of a new in StartHighwayGame when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB466 ff7 by StartHighwayGame */

/* WHAT IT DOES: Frees the memory of a new in StartHighwayGame when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB471 ff7 by StartHighwayGame */

/* WHAT IT DOES: Frees the memory of a new in StartHighwayGame when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB47C ff7 by StartHighwayGame */

/* WHAT IT DOES: Frees the memory of a new in StartHighwayGame when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB487 ff7 by StartHighwayGame */

/* WHAT IT DOES: Frees the memory of a new in StartHighwayGame when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB492 ff7 by StartHighwayGame */
