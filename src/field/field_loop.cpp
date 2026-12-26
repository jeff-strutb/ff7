#include "game.h"

/* WHAT IT DOES: Sets what the program does after this frame of the field.
 * HOW: Stores the number.
 * Entry: 0 to go on, 1 to wait for the end of the fade, 2 to change to another module.
 * Exit: nothing. */
/* @implements 0x0063BA80 ff7 SetFieldExitMode */
void SetFieldExitMode(int exitMode)
{
    fieldExitMode = exitMode;
}

/* WHAT IT DOES: Gives what the program has to do after this frame of the field.
 * HOW: Returns the stored number.
 * Entry: nothing.
 * Exit: 0 to go on, 1 to wait for the end of the fade, 2 to change to another module. */
/* @implements 0x0063BA8D ff7 GetFieldExitMode */
int GetFieldExitMode(void)
{
    return fieldExitMode;
}

/* WHAT IT DOES: Starts the events of the field with the states of its models.
 * HOW: Hands the list of model states to InitFieldEvents.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063BA97 ff7 StartFieldEvents */
void StartFieldEvents(void)
{
    InitFieldEvents((FieldModelState *)&fieldModelStates[0].effectState);
}

/* WHAT IT DOES: Forgets the present field and the one that is read ahead.
 * HOW: Sets both numbers to 0.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063BAA9 ff7 ForgetCurrentField */
void ForgetCurrentField(void)
{
    currentFieldId = 0;
    preloadState = 0;
}

/* WHAT IT DOES: Notes the number of the field that is entered.
 * HOW: Copies currentFieldId; nothing reads the copy.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063BAC0 ff7 KeepEnteredField */
void KeepEnteredField(void)
{
    enteredField = currentFieldId;
}

/* WHAT IT DOES: Lets only the models of characters who are in the party show in field 502.
 * HOW: The first nine models are hidden, then those of the three members are allowed again,
 *      found by way of the character's entity. Other fields are left alone.
 * Entry: nothing.
 * Exit: nothing; modelMayShow is changed. */
/* @implements 0x0063BAD1 ff7 HideAbsentPartyModels */
void HideAbsentPartyModels(void)
{
    int i;
    s16 entity;
    s16 memberModel;
    s16 character;

    if (fieldNumber == 502) {
        for (i = 0; i <= 8; i++) {
            modelMayShow[i] = 0;
        }
        for (i = 0; i < 3; i++) {
            character = fieldParty[i];
            if (character != 255) {
                entity = characterEntity[character];
                if (entity != 255) {
                    memberModel = entityModel[entity];
                    if (memberModel != 255 && memberModel <= 8) {
                        modelMayShow[memberModel] = 1;
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Sets up the state of the field for the way it was entered and starts its
 *      events.
 * HOW: After a battle the windows are closed, a battle that came by chance is cleared, the
 *      lasting sounds and the music come back. Unless the menu was open the picture is cleared
 *      from black. Coming from the start, from another field, the world map or a mini-game sets
 *      everything anew: view, layers, keys, events, rain, shine of the models, the player's
 *      place and the background triggers. After a battle or the menu only the messages and the
 *      walkmesh are found again and the scripts are told that their request is done.
 * Entry: nothing.
 * Exit: nothing; the state of the field is set. */
/* @implements 0x0063BB98 ff7 EnterField */
void EnterField(void)
{
    int triangles;
    int model;

    KeepEnteredField();
    fieldCameraReplaced = 0;
    movieCameraActive = 0;
    moviePlaying = 0;
    playerSlideOff = 0;
    fadeFromBlackOnEntry = 0;
    if (previousModule == 2) {
        closeWindowsPending = 1;
        if (randomBattlePending == 1) {
            randomBattlePending = 0;
            encounterStepCount = 0;
            encounterDanger = 0;
            fieldRequest = 0;
        }
        RestoreLoopingSounds();
        soundCommand->command = 24;
        if (chosenFieldMusic != 0x157c0) {
            soundCommand->firstParam = chosenFieldMusic;
        } else {
            soundCommand->firstParam = currentFieldMusic;
        }
        soundCommand->secondParam = 4;
        RunSoundCommand(soundCommand->command, soundCommand->firstParam, soundCommand->secondParam, 0, 0, 0, 0, 0, 0);
    }
    if (previousModule != 13) {
        fadeFromBlackOnEntry = 1;
        fadeTintsField = 0;
        fadeMode = 1;
        fadeSpeed = 16;
        fadeAmount = 256;
        fadeRed = 0;
        fadeGreen = 0;
        fadeBlue = 0;
    }
    if (!previousModule || (previousModule == 1 || (previousModule == 3 || (previousModule == 6 || (previousModule == 8 || (previousModule == 7 || (previousModule == 9 || (previousModule == 11 || (previousModule == 10 || (!fieldState || !scriptModels)))))))))) {
        scriptScrolls = 0;
        fieldScrollX = 0;
        fieldScrollY = 0;
        screenCentreX = 160;
        screenCentreY = 120;
        ForgetLoopingSounds();
        layer3ScrollSpeedX = 0;
        layer3ScrollSpeedY = 0;
        layer4ScrollSpeedX = 0;
        layer4ScrollSpeedY = 0;
        heldKeysBefore = 0;
        heldKeys = 0;
        newKeys = 0;
        releasedKeys = 0;
        fieldKeysHeldBefore = 0;
        fieldKeysHeld = 0;
        fieldKeysPressed = 0;
        fieldKeysReleased = 0;
        layer4Depth = 1;
        layer3Depth = 0xfff;
        cameraFocusHeight = fieldTriggers->focusHeight;
        currentGameMode = 1;
        StartFieldEvents();
        ResetLayerScrollSteps();
        ClearPaletteChange();
        FieldBackgroundStub();
        battlesLocked = 0;
        musicLocked = 0;
        moviesLocked = 0;
        ClearFieldKeys();
        playerModelSlot = playerModel;
        fieldModelStates[playerModelSlot].direction = entryDirection;
        if (!(rainSetting & 0x80)) {
            rainAmount = 0;
        } else {
            rainAmount = 255;
        }
        encounterStepCount = 0;
        PlacePlayerOnWalkmesh();
        for (model = 0; model < 16; model++) {
            modelShineStates[model] = 255;
        }
        ResetBackgroundTriggers((FieldLine *)((int)fieldTriggers + 344));
    } else {
        FindFieldTexts();
        ClearFieldKeys();
        currentGameMode = 1;
        triangles = *walkmeshSection;
        walkTriangles = (void *)((int)walkmeshSection + 4);
        walkNeighbours = (s16 *)((int)walkmeshSection + triangles * 24 + 4);
        fieldRequestState = 2;
    }
    HideAbsentPartyModels();
    ClearFieldLineFacing((FieldLine *)&fieldLines[0].startX);
    preemptiveBattle = 0;
    fieldExitText = 0;
    fieldLeaveState = 0;
}

/* WHAT IT DOES: Runs one frame of the field and answers what its scripts ask of the program.
 * HOW: First does the menu orders that need no picture. Then it reads the keys and runs sound,
 *      movie, events, view and shaking. The number a script asked for chooses the next game
 *      mode: 5 the menu in one of its forms, 23 a battle, 12 a change of disc, 13 a menu order
 *      without a picture, 19 the end after a lost game, 16 and 25 for the orders 25 and 5,
 *      whose meaning is not known here, and one for each of the seven mini-games. The menu
 *      button opens the menu unless it is locked or a movie plays. Models, lines, talk, rain,
 *      marks and the fade follow. A change of field waits until the picture is dark; field
 *      numbers 1 to 64 lead to the world map, for which the screen is cleared on both pages. In
 *      field 116 frame 0x6E0 of the movie starts song 2.
 * Entry: nothing.
 * Exit: 1 when another field has to be loaded, else 0. */
/* @implements 0x0063BF6F ff7 UpdateField */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int UpdateField(void)
{
    int keys;
    int blackStart;
    int clearSecond;
    int clearThird;
    int theClearOpacity;
    GraphicsState *oneGraphics;

    oneGraphics = GetGraphicsState();
    EnableFieldWindowFade(0);
    if (currentGameMode == 13) {
        StorePositionInSavemap();
        switch (fieldRequest) {
        case 15:
            RunStealMateria();
            break;
        case 16:
            RunReturnMateria();
            break;
        case 17:
            RunUnequipCharacter(fieldRequestValue);
            break;
        case 21:
            RunScaleHitPoints();
            break;
        case 22:
            RunCheckMasteredMateria(fieldRequestValue);
            break;
        case 23:
            RunTradeMasteredMateria(fieldRequestValue);
            break;
        case 24:
            StoreCharacterLevels();
        }
        if (fieldRequest != 25) {
            SyncFieldParty();
        }
        fieldRequestState = 2;
        previousModule = 13;
        currentGameMode = 1;
    }
    UpdateSound();
    SetFieldExitMode(0);
    fieldDrawBuffer = fieldDrawBuffer & 1;
    UpdateFieldMovie();
    fieldStateBuffer = fieldDrawBuffer;
    UseMovieCamera();
    keys = ReadFieldKeys((int)&fieldScrollX, (int)&fieldScrollY);
    fieldMovieFrame = GetMovieFrameNumber();
    if (fieldNumber == 116 && fieldMovieFrame == 0x6e0) {
        PlayMidiSong(2, 0, 0);
        fieldState->fieldMusic = 2;
        currentFieldMusic = 2;
    }
    if (currentGameMode != 5) {
        RunFieldEvents();
    }
    playerModelSlot = playerModel;
    StartFieldScroll();
    UpdateFieldScroll();
    UpdateFieldShake((ShakeState *)fieldShakeAcross);
    UpdateFieldShake((ShakeState *)fieldShakeDown);
    PlaceFieldLayers();
    if (fieldRequest == 13) {
        currentGameMode = 12;
        SetFieldExitMode(2);
    }
    if (fieldRequest == 25) {
        previousModule = 1;
        currentGameMode = 16;
        SetFieldExitMode(2);
    }
    if (fieldRequest == 15 || (fieldRequest == 16 || (fieldRequest == 17 || (fieldRequest == 21 || (fieldRequest == 22 || (fieldRequest == 23 || fieldRequest == 24)))))) {
        previousModule = 1;
        currentGameMode = 13;
    }
    if (fieldRequest == 6 || (fieldRequest == 7 || (fieldRequest == 9 || (fieldRequest == 14 || (fieldRequest == 8 || (fieldRequest == 18 || fieldRequest == 19)))))) {
        previousModule = 1;
        currentGameMode = 5;
    }
    if (fieldRequest == 26) {
        previousModule = 1;
        currentGameMode = 19;
        SetFieldExitMode(2);
        return 0;
    }
    if (keys & 0x10 && (!fieldMenuLocked && !moviePlaying)) {
        previousModule = 1;
        currentGameMode = 5;
        fieldRequest = 9;
        fieldRequestValue = 0;
    }
    if (fieldRequest == 5) {
        previousModule = 1;
        currentGameMode = 25;
        SetFieldExitMode(2);
        return 0;
    }
    if (fieldRequest == 2) {
        entryX = fieldModelStates[playerModelSlot].x / 0x1000;
        entryY = fieldModelStates[playerModelSlot].y / 0x1000;
        entryTriangle = fieldModelStates[playerModelSlot].triangle;
        previousModule = 1;
        currentGameMode = 23;
        SetFieldExitMode(2);
        oneGraphics->flipOn = 0;
    }
    if (fieldRequest == 12) {
        previousField = currentFieldId;
        currentFieldId = fieldRequestValue;
        previousModule = 1;
        switch (tileGroupStates[0]) {
        case 0:
            currentGameMode = 6;
            strcpy((char *)&fieldExitText, (const char *)"Event completes -- Highway");
            break;
        case 1:
            currentGameMode = 7;
            strcpy((char *)&fieldExitText, (const char *)"Event completes -- Chocobo");
            break;
        case 2:
            currentGameMode = 8;
            strcpy((char *)&fieldExitText, (const char *)"Event completes -- Snow Board");
            break;
        case 3:
            currentGameMode = 9;
            strcpy((char *)&fieldExitText, (const char *)"Event completes -- Condor War");
            break;
        case 4:
            currentGameMode = 10;
            strcpy((char *)&fieldExitText, (const char *)"Event completes -- Sub Marine");
            break;
        case 5:
            currentGameMode = 11;
            strcpy((char *)&fieldExitText, (const char *)"Event completes -- Jet");
            break;
        case 6:
            currentGameMode = 14;
            strcpy((char *)&fieldExitText, (const char *)"Event completes -- Snow Board 2");
        }
        SetFieldExitMode(2);
    }
    if (currentGameMode == 1 && fieldRequest != 1) {
        UpdateFieldModels(keys);
    }
    UpdateFieldLines(&fieldModelStates[playerModelSlot], (FieldLine *)&fieldLines[0].startX);
    CheckTalkToModel();
    UpdateFieldRain();
    BuildFieldRain((PsxTurnMatrix *)&fieldCamera[0].x);
    BuildExitMarkers((PsxTurnMatrix *)&fieldCamera[0].x, (FieldExitLine *)((int)fieldTriggers + 56));
    UpdateFieldFade();
    if (currentGameMode == 5) {
        if (fadeMode && !fieldLeaveState) {
            SetFieldExitMode(1);
        } else {
            EnableFieldWindowFade(1);
            if (!fadeMode && !fieldLeaveState) {
                fadeMode = 13;
                leaveFadeMode = 13;
                fadeAmount = 0;
                screenChangeStep = 1;
                fieldLeaveState = 1;
            } else if (!fadeMode) {
                SetFieldExitMode(1);
            }
        }
    }
    if (fieldRequest == 1) {
        EnableFieldWindowFade(1);
        if (fieldLeaveState == 3) {
            fieldLeaveState = 0;
            previousModule = 1;
            previousField = currentFieldId;
            currentFieldId = fieldRequestValue;
            if (currentFieldId > 0 && currentFieldId < 65) {
                currentGameMode = 3;
                SetFieldExitMode(2);
                scriptModels = 0;
                clearThird = 0;
                clearSecond = 0;
                blackStart = 0;
                theClearOpacity = 0x3f800000;
                SetBackgroundColour((int)&blackStart, oneGraphics);
                ClearScreen(oneGraphics);
                FlipFieldScreen();
                oneGraphics->flipOn = 0;
                ClearScreen(oneGraphics);
                return 0;
            }
            return 1;
        }
        if (previousModule == 13) {
            previousModule = 1;
            previousField = currentFieldId;
            currentFieldId = fieldRequestValue;
            if (currentFieldId > 0 && currentFieldId < 65) {
                currentGameMode = 3;
                SetFieldExitMode(2);
                scriptModels = 0;
                clearThird = 0;
                clearSecond = 0;
                blackStart = 0;
                theClearOpacity = 0x3f800000;
                SetBackgroundColour((int)&blackStart, oneGraphics);
                ClearScreen(oneGraphics);
                FlipFieldScreen();
                oneGraphics->flipOn = 0;
                ClearScreen(oneGraphics);
                return 0;
            }
            return 1;
        }
        if (fadeMode != 3 && fadeMode) {
            previousModule = 1;
            previousField = currentFieldId;
            currentFieldId = fieldRequestValue;
            if (currentFieldId > 0 && currentFieldId < 65) {
                currentGameMode = 3;
                SetFieldExitMode(2);
                scriptModels = 0;
                clearThird = 0;
                clearSecond = 0;
                blackStart = 0;
                theClearOpacity = 0x3f800000;
                SetBackgroundColour((int)&blackStart, oneGraphics);
                ClearScreen(oneGraphics);
                FlipFieldScreen();
                oneGraphics->flipOn = 0;
                ClearScreen(oneGraphics);
                return 0;
            }
            return 1;
        }
        if (!fadeMode && !fieldLeaveState) {
            fadeMode = 3;
            leaveFadeMode = 3;
            fadeAmount = 0;
            screenChangeStep = 1;
            fieldLeaveState = 1;
        } else if (!fadeMode) {
            previousModule = 1;
            previousField = currentFieldId;
            currentFieldId = fieldRequestValue;
            if (currentFieldId > 0 && currentFieldId < 65) {
                currentGameMode = 3;
                SetFieldExitMode(2);
                scriptModels = 0;
                clearThird = 0;
                clearSecond = 0;
                blackStart = 0;
                theClearOpacity = 0x3f800000;
                SetBackgroundColour((int)&blackStart, oneGraphics);
                ClearScreen(oneGraphics);
                FlipFieldScreen();
                oneGraphics->flipOn = 0;
                ClearScreen(oneGraphics);
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
