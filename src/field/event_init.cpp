#include "game.h"

/* WHAT IT DOES: Opens the file of a field and hands its script to the events.
 * HOW: Keeps the name, takes the drawing settings of the field and cuts the last four letters,
 *      the extension, off the name before the file is loaded. A full path is built as well but
 *      not used.
 * Entry: the file's name.
 * Exit: 1, or 0 when there is no name or the file could not be loaded; fieldScript is set. */
/* @implements 0x0060B940 ff7 OpenFieldFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int OpenFieldFile(int fileName)
{
    int unused;
    int theNameLength;
    int path[64];

    if (!fileName) {
        return 0;
    }
    strcpy((char *)path, (const char *)fieldFolder);
    strcat((char *)path, (const char *)fileName);
    strcpy(openedFieldName, (const char *)fileName);
    LoadFieldDrawSettings(GetGraphicsState());
    theNameLength = strlen((const char *)openedFieldName);
    openedNameExtension[theNameLength] = 0;
    if (!LoadFieldFile((int)openedFieldName)) {
        return 0;
    }
    fieldScript = GetFieldSection(0);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Does nothing. Nothing is known to call it.
 * HOW: The function is empty.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060BA3A ff7 FieldEventStub */
void FieldEventStub(void)
{
}

/* WHAT IT DOES: Prepares the events of a field: the windows, the state of the field and the
 *      start scripts of all entities.
 * HOW: Does nothing without a script. The saved variables are only reset when the field is not
 *      ready yet, as at the start of the program.
 * Entry: the states of the field's models.
 * Exit: nothing. */
/* @implements 0x0060BA3F ff7 InitFieldEvents */
void InitFieldEvents(FieldModelState *models)
{
    int keys;

    keys = heldKeys >> 16;
    if (!fieldScript) {
    } else {
        fieldState = (FieldState *)&fieldStateBuffer;
        scriptModels = models;
        closeWindowsPending = 1;
        InitFieldMessages();
        ResetFieldEvents();
        if (resetVarsWished || (resetVarsWishedAlso || fieldFileLoaded)) {
            noFieldYet = 0;
            if (!fieldReady) {
                ResetSavedVars();
            }
        }
        FieldSectionStub((int)initEventMessage, 0);
        RunEntityStartScripts();
    }
}

/* WHAT IT DOES: Runs the scripts of all entities for one frame, and closes the windows of the
 *      field before when that is still to be done.
 * HOW: The upper halves of the buttons are read into variables that nothing uses.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060BAC8 ff7 RunFieldEvents */
void RunFieldEvents(void)
{
    int thisNewKeys;
    int keys;

    keys = fieldState->keysHeld >> 16;
    thisNewKeys = fieldState->keysPressed >> 16;
    if (closeWindowsPending) {
        CloseAllFieldWindows();
        closeWindowsPending = 0;
    }
    RunEntityScripts();
}

/* WHAT IT DOES: Clears what the scripts have saved, for a new game.
 * HOW: After a saved game was loaded only the colours of the fade and the camera of the movies
 *      are reset. Otherwise the 0x500 bytes of saved variables become 0, the party is Cloud
 *      alone, all choices of the menu are shown, the clocks stand at 0, and the player has no
 *      place of entry.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060BB0B ff7 ResetSavedVars */
void ResetSavedVars(void)
{
    int index;
    int unused[64];

    if (savedVarsLoaded) {
        fadeStartRed = 0;
        fadeStartGreen = 0;
        fadeStartBlue = 0;
        movieCameraOff = 0;
        savedVarsLoaded = 0;
    } else {
        musicLocked = 0;
        moviesLocked = 0;
        battlesLocked = 0;
        for (index = 0; index < 0x500; index++) {
            savedVars[index] = 0;
        }
        for (index = 0; index < 3; index++) {
            partyMembers[index] = 255;
            fieldParty[index] = 255;
        }
        partyMembers[0] = 0;
        availableCharacters = 1;
        fieldParty[0] = 0;
        mapName[0] = 255;
        visibleMenuItemsLow = 255;
        visibleMenuItemsHigh = 255;
        playSeconds = 0;
        countdownTime = 0;
        fadeStartRed = 0;
        fadeStartGreen = 0;
        fadeStartBlue = 0;
        movieCameraOff = 0;
        isPartyChanged = 0;
        entryX = 0x7fff;
        entryY = 0x7fff;
        entryTriangle = 0;
        entryDirection = 0;
    }
}

/* WHAT IT DOES: Puts the state of the field, its entities, models and lines to their values at
 *      the start of a field.
 * HOW: Clears the variables that last as long as the field, the waiting scripts, the 64 bytes
 *      of locked triangles and the 64 bytes of tile states. Every entity starts at the lowest
 *      priority 7 without a model or a line. The models are hidden and get a size of 30 and a
 *      talk distance of 80 parts of the field's scale / 512, and a walking speed of 1024.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060BC6A ff7 ResetFieldEvents */
void ResetFieldEvents(void)
{
    int entityNow;
    int index;

    fieldState->request = 0;
    fieldState->requestValue = 0;
    fieldState->requestState = 0;
    fieldState->modelCount = fieldScript->modelCount;
    fieldState->playerSlot = 0;
    fieldState->idleAnim = 0;
    fieldState->walkAnim = 1;
    fieldState->runAnim = 2;
    fieldState->playerLocked = 0;
    scriptLocksPlayer = 0;
    fieldState->modelsStandStill = 0;
    fieldState->menuOff = 0;
    fieldState->clearedByte = 0;
    fieldState->encountersOff = 0;
    fieldState->gatewaysOff = 0;
    fieldState->scriptFlag = 0;
    fieldState->mapHidden = 0;
    fieldState->fieldMusic = 0x157c0;
    fieldState->battleMusic = 0;
    fieldState->clearedWord = 0;
    fieldState->battleMode = 0;
    fieldState->battleModeHigh = 0;
    fieldState->encounterTable = 0;
    fieldState->focusSteps = 0;
    fieldState->focusStep = 0;
    fieldState->focusMode = 0;
    fieldState->focusFrom = 0;
    fieldState->focusTo = 0;
    fieldState->shakeXOn = 0;
    fieldState->shakeYOn = 0;
    fieldState->shakeXSwinging = 0;
    fieldState->shakeYSwinging = 0;
    fieldState->shakeXSize = 0;
    fieldState->shakeYSize = 0;
    fieldState->shakeXSteps = 0;
    fieldState->shakeYSteps = 0;
    fieldState->shakeXStep = 0;
    fieldState->shakeYStep = 0;
    fieldState->keysHeld = 0;
    fieldState->mappedKeysHeld = 0;
    fieldState->backgroundMovie = 0;
    fieldState->scrollMode = 0;
    fieldState->scale = *(s16 *)((char *)fieldScript + 8);
    for (index = 0; index < 256; index++) {
        tempVars[index] = 0;
    }
    for (index = 0; index < 8; index++) {
        for (entityNow = 0; entityNow < fieldScript->scriptEntityCount; entityNow++) {
            *(s16 *)((char *)waitingScriptPlace + entityNow * 16 + index * 2) = 0;
            *(u8 *)((char *)requestState + index + entityNow * 8) = 0;
            *(u8 *)((char *)requestAsker + index + entityNow * 8) = 255;
            *(u8 *)((char *)entityScriptNumber + index + entityNow * 8) = 0;
        }
    }
    for (index = 0; index < fieldScript->scriptEntityCount; index++) {
        entityPriority[index] = 7;
        entityModel[index] = 255;
        entityWait[index] = 0;
        partyGatherStep[index] = 0;
        entityLine[index] = 255;
    }
    for (index = 0; index < fieldScript->modelCount; index++) {
        scriptModels[index].modelNumber = 0;
        scriptModels[index].x = 0;
        scriptModels[index].y = 0;
        scriptModels[index].z = 0;
        scriptModels[index].triangle = 0;
        scriptModels[index].goalTriangle = 0;
        scriptModels[index].moveDirection = 0;
        scriptModels[index].direction = 0;
        scriptModels[index].turnMode = 0;
        scriptModels[index].turnSteps = 0;
        scriptModels[index].turnStep = 0;
        scriptModels[index].turnFrom = 0;
        scriptModels[index].turnTo = 0;
        scriptModels[index].offsetX = 0;
        scriptModels[index].offsetY = 0;
        scriptModels[index].offsetZ = 0;
        scriptModels[index].offsetFromX = 0;
        scriptModels[index].offsetFromY = 0;
        scriptModels[index].offsetFromZ = 0;
        scriptModels[index].offsetToX = 0;
        scriptModels[index].offsetToY = 0;
        scriptModels[index].offsetToZ = 0;
        scriptModels[index].offsetSteps = 0;
        scriptModels[index].offsetStep = 0;
        scriptModels[index].offsetMode = 0;
        scriptModels[index].anim = 0;
        scriptModels[index].animSpeed = 16;
        scriptModels[index].goalX = 0;
        scriptModels[index].goalY = 0;
        scriptModels[index].goalZ = 0;
        scriptModels[index].animFrame = 0;
        scriptModels[index].lastFrame = 0;
        scriptModels[index].visible = 0;
        scriptModels[index].moveSpeed = fieldState->scale * 0x400 / 512;
        scriptModels[index].moveMode = 0;
        scriptModels[index].moveRange = 0;
        scriptModels[index].moveState = 0;
        scriptModels[index].talkedTo = 0;
        scriptModels[index].touchedByPlayer = 0;
        scriptModels[index].solidOff = 0;
        scriptModels[index].talkOff = 0;
        scriptModels[index].keepsFacing = 0;
        scriptModels[index].solidRadius = fieldState->scale * 30 / 512;
        scriptModels[index].talkRadius = fieldState->scale * 80 / 512;
        modelIdleAnim[index] = 0;
        modelAnimState[index] = 0;
        modelAnimSpeed[index] = 16;
        idleAnimSpeed[index] = 16;
        scriptModels[index].effectState = 0;
        scriptModels[index].effectStep = 0;
        scriptModels[index].effectArgs = 0;
        scriptModels[index].blinkOff = 0;
        scriptModels[index].blinkWait = 0;
    }
    for (index = 0; index < 64; index++) {
        *(u8 *)((char *)fieldState + index + 242) = 0;
    }
    for (index = 0; index < 64; index++) {
        *(u8 *)((char *)fieldState + index + 178) = 0;
    }
    for (index = 0; index < 64; index++) {
        for (entityNow = 0; entityNow < 16; entityNow++) {
            *(s16 *)((char *)storedPalettes + index * 32 + entityNow * 2) = 0;
        }
    }
    for (index = 0; index < 32; index++) {
        fieldLines[index].pressed = 0;
        fieldLines[index].walkedAgainst = 0;
        fieldLines[index].crossed = 0;
        fieldLines[index].touching = 0;
        fieldLines[index].entered = 0;
        fieldLines[index].left = 0;
        fieldLines[index].active = 0;
        fieldLines[index].entity = 0;
        fieldLines[index].slideOff = 0;
        fieldLines[index].startX = 0;
        fieldLines[index].startY = 0;
        fieldLines[index].startZ = 0;
        fieldLines[index].endX = 0;
        fieldLines[index].endY = 0;
        fieldLines[index].endZ = 0;
    }
    fieldLineCount = 0;
    for (index = 0; index < 9; index++) {
        characterEntity[index] = 255;
    }
    partyGatherEntity = 255;
    savedStartFlags |= 3;
    pointerHidden = 0;
}

/* WHAT IT DOES: Runs the start script of every entity of the field, before the field is shown.
 * HOW: Reads the entity's first script offset from the table behind the names, runs its opcodes
 *      until one is 0, and leaves the entity's script at the opcode after that.
 * Entry: nothing.
 * Exit: scriptPlace holds where each entity goes on. */
/* @implements 0x0060C5F3 ff7 RunEntityStartScripts */
void RunEntityStartScripts(void)
{
    s16 extraTableSize;

    scriptModelCount = 0;
    for (currentEntity = 0; currentEntity < fieldScript->scriptEntityCount; currentEntity++) {
        extraTableSize = *(u16 *)((char *)fieldScript + 6) * 4;
        scriptPlace[currentEntity] = ((u8 *)fieldScript)[fieldScript->scriptEntityCount * 8 + currentEntity * 64 + extraTableSize + 32];
        scriptPlace[currentEntity] |= ((u8 *)fieldScript + (fieldScript->scriptEntityCount * 8 + currentEntity * 64 + 32))[extraTableSize + 1] * 256;
        while ((currentOpcode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity])) != 0) {
            ((int (*)())fieldOpcodeHandlers[currentOpcode])();
        }
        scriptPlace[currentEntity]++;
    }
    currentEntity = 0;
}

/* WHAT IT DOES: Hides the models that no member of the party uses and takes them away from
 *      their entities. Nothing is known to call it.
 * HOW: Marks the models of the three members of the party as used. An entity whose model has no
 *      mark loses it, and the model can be neither walked into nor spoken to.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060C73B ff7 RemoveUnusedModels */
void RemoveUnusedModels(void)
{
    s16 place;
    s16 entity;
    s16 curPartyModel;
    s16 character;

    for (place = 0; place < 3; place++) {
        character = fieldParty[place];
        if (character != 255) {
            entity = characterEntity[character];
            if (entity != 255) {
                curPartyModel = entityModel[entity];
                if (curPartyModel != 255 && (curPartyModel < fieldModelCount && fieldModels)) {
                    fieldModels[curPartyModel].isUsed = 1;
                }
            }
        }
    }
    for (place = 0; place < fieldModelCount; place++) {
        if (!fieldModels[place].isUsed) {
            for (entity = 0; entity < fieldScript->scriptEntityCount; entity++) {
                if (entityModel[entity] == place) {
                    entityModel[entity] = 255;
                    scriptModels[place].visible = 0;
                    scriptModels[place].solidOff = 1;
                    scriptModels[place].talkOff = 1;
                }
            }
        }
    }
}

/* WHAT IT DOES: Runs the scripts of the field for one frame.
 * HOW: First it writes the played time and the countdown as hours, minutes and seconds where
 *      the scripts read them. Then it asks for the scripts of models and lines that the player
 *      met: 1 for talk and 2 for touch at a model; 1 for the button, 2 for walking against it,
 *      3 for crossing, 4 while on it, 5 for coming and 6 for going at a line. Only one model is
 *      spoken to in a frame. Then every entity runs up to 8 opcodes; an opcode that gives a
 *      number other than 0 ends the entity's turn. An entity that is being gathered with the
 *      party does not run. In field 169 the player is freed once after the screen mode was set.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060C8BD ff7 RunEntityScripts */
void RunEntityScripts(void)
{
    int thisOpcodesLeft;
    int index;
    int hasTalked;
    s16 minutesUsed;
    int count;
    u16 thisHours;
    u16 seconds;

    hasTalked = 0;
    thisHours = playSeconds / 0xe10;
    if (thisHours > 255) {
        thisHours = 255;
    }
    playHours = thisHours;
    thisHours = playSeconds % 0xe10;
    minutesUsed = thisHours / 60;
    playMinutes = minutesUsed;
    seconds = thisHours % 60;
    if (playSecondsShown != seconds) {
        playSecondsShown = seconds;
        playFrames = 0;
    } else {
        playFrames++;
    }
    thisHours = countdownTime / 0xe10;
    if (thisHours > 255) {
        thisHours = 255;
    }
    countdownHours = thisHours;
    thisHours = countdownTime % 0xe10;
    minutesUsed = thisHours / 60;
    countdownMinutes = minutesUsed;
    seconds = thisHours % 60;
    if (countdownSecondsShown[0] != seconds) {
        countdownSecondsShown[0] = seconds;
        countdownFrames = 30;
    } else if (countdownFrames) {
        countdownFrames--;
    }
    count = fieldScript->modelCount;
    for (index = 0; index < count; index++) {
        if (scriptModels[index].talkedTo) {
            if (!fieldState->playerLocked && !hasTalked) {
                RequestEntityScript(scriptModels[index].entity, 1, 1);
                hasTalked = 1;
            }
            scriptModels[index].talkedTo = 0;
        }
        if (scriptModels[index].touchedByPlayer) {
            RequestEntityScript(scriptModels[index].entity, 1, 2);
            scriptModels[index].touchedByPlayer = 0;
        }
    }
    for (index = 0; index < fieldLineCount; index++) {
        if (fieldLines[index].pressed) {
            if (!fieldState->playerLocked) {
                RequestEntityScript(fieldLines[index].entity, 1, 1);
            }
            fieldLines[index].pressed = 0;
        }
        if (fieldLines[index].walkedAgainst) {
            RequestEntityScript(fieldLines[index].entity, 1, 2);
            fieldLines[index].walkedAgainst = 0;
        }
        if (fieldLines[index].crossed) {
            RequestEntityScript(fieldLines[index].entity, 1, 3);
            fieldLines[index].crossed = 0;
        }
        if (fieldLines[index].entered) {
            RequestEntityScript(fieldLines[index].entity, 1, 5);
            fieldLines[index].entered = 0;
        }
        if (fieldLines[index].left) {
            RequestEntityScript(fieldLines[index].entity, 1, 6);
            fieldLines[index].left = 0;
        }
        if (fieldLines[index].touching) {
            RequestEntityScript(fieldLines[index].entity, 1, 4);
        }
    }
    count = fieldScript->scriptEntityCount;
    do {
        if (currentEntity >= fieldScript->scriptEntityCount) {
            currentEntity = 0;
        }
        if (partyGatherStep[currentEntity] && partyGatherEntity != currentEntity) {
            goto nextEntity;
        }
        thisOpcodesLeft = 8;
        do {
            currentOpcode = *(u8 *)((char *)fieldScript + scriptPlace[currentEntity]) & 0xff;
            if (((int (*)())fieldOpcodeHandlers[currentOpcode])()) {
                goto nextEntity;
            }
            thisOpcodesLeft--;
        } while (thisOpcodesLeft);
nextEntity:
        currentEntity++;
        count--;
    } while (count);
    UpdateScriptedAnims();
    if (fieldScreenModeSet && fieldNumber == 169) {
        playerLocked = 0;
    }
    fieldScreenModeSet = 0;
}

/* WHAT IT DOES: Decides for every model that a script moves what happens at the end of its
 *      animation.
 * HOW: State 0 plays the standing animation again and again; 1 repeats the animation; 2 plays
 *      it once and then holds the last frame as state 4; 3 and 4 hold the last frame; 5 plays
 *      it once and goes back to standing; 6 plays it once and goes to 3. The player's model is
 *      left out while the player may move.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060CD96 ff7 UpdateScriptedAnims */
void UpdateScriptedAnims(void)
{
    int unusedZero;
    int theEntity;

    unusedZero = 0;
    for (theEntity = 0; theEntity < fieldScript->scriptEntityCount; theEntity++) {
        if (entityModel[theEntity] != 255 && (fieldState->playerSlot != entityModel[theEntity] || fieldState->playerLocked)) {
            switch (modelAnimState[entityModel[theEntity]]) {
            case 0:
                if (scriptModels[entityModel[theEntity]].anim != modelIdleAnim[entityModel[theEntity]]) {
                    scriptModels[entityModel[theEntity]].anim = modelIdleAnim[entityModel[theEntity]];
                    scriptModels[entityModel[theEntity]].animSpeed = idleAnimSpeed[entityModel[theEntity]];
                    scriptModels[entityModel[theEntity]].animFrame = 0;
                    if (fieldModels) {
                        SetFieldModelAnim((FieldModelSlot *)((int)fieldModels + entityModel[theEntity] * 400), scriptModels[entityModel[theEntity]].anim);
                        scriptModels[entityModel[theEntity]].lastFrame = fieldModels[entityModel[theEntity]].scene->frameCount - 1;
                    }
                } else {
                    if (fieldModels) {
                        scriptModels[entityModel[theEntity]].lastFrame = fieldModels[entityModel[theEntity]].scene->frameCount - 1;
                    }
                    if (scriptModels[entityModel[theEntity]].animFrame >> 4 >= scriptModels[entityModel[theEntity]].lastFrame) {
                        scriptModels[entityModel[theEntity]].animFrame = 0;
                    }
                }
                break;
            case 1:
                if (scriptModels[entityModel[theEntity]].animFrame >> 4 >= scriptModels[entityModel[theEntity]].lastFrame) {
                    scriptModels[entityModel[theEntity]].animFrame = 0;
                }
                break;
            case 2:
                if (scriptModels[entityModel[theEntity]].animFrame >> 4 >= scriptModels[entityModel[theEntity]].lastFrame) {
                    modelAnimState[entityModel[theEntity]] = 4;
                    scriptModels[entityModel[theEntity]].animFrame = scriptModels[entityModel[theEntity]].lastFrame * 16;
                }
                break;
            case 3:
            case 4:
                scriptModels[entityModel[theEntity]].animFrame = scriptModels[entityModel[theEntity]].lastFrame * 16;
                break;
            case 5:
                if (scriptModels[entityModel[theEntity]].animFrame >> 4 >= scriptModels[entityModel[theEntity]].lastFrame) {
                    modelAnimState[entityModel[theEntity]] = 0;
                }
                break;
            case 6:
                if (scriptModels[entityModel[theEntity]].animFrame >> 4 >= scriptModels[entityModel[theEntity]].lastFrame) {
                    modelAnimState[entityModel[theEntity]] = 3;
                }
            }
        }
    }
}

/* WHAT IT DOES: Asks an entity to run one of its scripts at a given priority.
 * HOW: When the entity is busy with something less urgent and nothing waits at that priority,
 *      its present place is put aside and it goes on at the script's start. A script that is
 *      empty is not started. The movement of the entity's model ends; when it was walking its
 *      animation is set back to 0.
 * Entry: the entity, the priority (lower is more urgent), the script.
 * Exit: 0 when the entity does something as urgent or more, else 1, also when the script was
 *        not started. */
/* @implements 0x0060D20B ff7 RequestEntityScript */
int RequestEntityScript(s16 entity, s16 priority, s16 script)
{
    u8 theFirstOpcode;
    u16 scriptStart;
    int unused[32];
    s16 theExtraTableSize;

    if (entityPriority[entity] > priority) {
        if (!*(u8 *)((char *)requestState + entity * 8 + priority)) {
            theExtraTableSize = *(u16 *)((char *)fieldScript + 6) * 4;
            scriptStart = ((u8 *)fieldScript)[fieldScript->scriptEntityCount * 8 + entity * 64 + script * 2 + theExtraTableSize + 32];
            scriptStart |= ((u8 *)fieldScript + (fieldScript->scriptEntityCount * 8 + entity * 64 + 32) + script * 2)[theExtraTableSize + 1] * 256;
            theFirstOpcode = *(u8 *)((char *)fieldScript + scriptStart) & 0xff;
            if (theFirstOpcode) {
                *(u8 *)((char *)entityScriptNumber + entity * 8 + priority) = script;
                *(s16 *)((char *)waitingScriptPlace + entity * 16 + entityPriority[entity] * 2) = scriptPlace[entity];
                scriptPlace[entity] = scriptStart;
                entityPriority[entity] = priority;
                if (entityModel[entity] != 255) {
                    if (scriptModels[entityModel[entity]].moveMode == 1) {
                        scriptModels[entityModel[entity]].anim = 0;
                        scriptModels[entityModel[entity]].animFrame = 0;
                        scriptModels[entityModel[entity]].lastFrame = 0;
                    }
                    scriptModels[entityModel[entity]].moveMode = 0;
                }
                entityWait[entity] = 0;
                return 1;
            }
            return 1;
        }
    } else {
        return 0;
    }
    return 1;
}

/* WHAT IT DOES: Makes the picture of the pointing hand over the player's head and sets it to no
 *      place.
 * HOW: Sets both parts of the place to 0x7FFF, which stands for no place, and loads the sprite.
 * Entry: the graphics record, the options for loading.
 * Exit: nothing. */
/* @implements 0x0060D435 ff7 CreateFieldPointer */
void CreateFieldPointer(GraphicsState *graphicsState, GraphicsLoadOptions *loadOptions)
{
    pointerScreenX = 0x7fff;
    pointerScreenY = 0x7fff;
    pointerFrameBit = 0;
    LoadPointerSprite(graphicsState, loadOptions);
}

/* WHAT IT DOES: Turns the pointing hand on or off when its button was pressed, and draws it
 *      when it is on.
 * HOW: Setting 1 draws it only while the player may move, setting 2 always.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060D463 ff7 UpdateFieldPointer */
void UpdateFieldPointer(void)
{
    if (fieldState->mappedKeysPressed & 0x100) {
        pointerSetting ^= 1;
    }
    if ((pointerSetting == 1 && !fieldState->playerLocked) || pointerSetting & 2) {
        DrawFieldPointer();
    }
}

/* WHAT IT DOES: Turns the pointing hand on or off when its button was pressed, without drawing
 *      it.
 * HOW: Button bit 0x100 changes the lowest bit of the setting.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0060D4B9 ff7 ToggleFieldPointer */
void ToggleFieldPointer(void)
{
    if (fieldState->mappedKeysPressed & 0x100) {
        pointerSetting ^= 1;
    }
}

/* WHAT IT DOES: Puts the pointing hand on its drawing list.
 * HOW: Nothing is drawn while it is hidden, has no place or lies far outside. The place is held
 *      inside the picture of the field; slip: the limits down are worked out with the origin
 *      across. Past a line across the screen the hand is mirrored so that it lies left of its
 *      place, and above a line down the screen it hangs below its place, upside down.
 * Entry: nothing.
 * Exit: pointerQuadUsed is 1. */
/* @implements 0x0060D4E2 ff7 DrawFieldPointer */
void DrawFieldPointer(void)
{
    int myQuadList;
    float left;
    float topVal;
    int oneLeftBelow;
    float bottom;
    float thisRight;
    int thisTopRight;
    int theRightBelow;
    int myBottomRight;
    float myTextureLeft;
    float textureTop;
    int theTextureLeftBelow;
    float textureBottom;
    float textureRight;
    int ownTextureTopRight;
    int theTextureRightBelow;
    int textureBottomRight;
    int depth;
    int palette;

    if (pointerHidden) {
        return;
    }
    if (pointerScreenX == 0x7fff && pointerScreenY == 0x7fff) {
        return;
    }
    if (pointerScreenX < -100 || pointerScreenY < -100) {
        return;
    }
    if (pointerScreenX > fieldPixelScale * 320 + fieldOriginX) {
        pointerScreenX = fieldPixelScale * 320 + fieldOriginX;
    }
    if (pointerScreenX < fieldOriginX) {
        pointerScreenX = fieldOriginX;
    }
    if (pointerScreenY > fieldPixelScale * 224 + fieldOriginX) {
        pointerScreenY = fieldPixelScale * 224 + fieldOriginX;
    }
    if (pointerScreenY < fieldOriginX - 32) {
        pointerScreenY = fieldOriginX - 32;
    }
    if (pointerScreenX > pointerFlipX) {
        myTextureLeft = pointerTextureLeft + pointerTextureWidth;
        theTextureLeftBelow = *(int *)&myTextureLeft;
        textureRight = pointerTextureLeft;
        theTextureRightBelow = *(int *)&textureRight;
        left = (float)pointerScreenX - pointerSize;
        oneLeftBelow = *(int *)&left;
        thisRight = left + pointerSize;
        theRightBelow = *(int *)&thisRight;
    } else {
        myTextureLeft = pointerTextureLeft;
        theTextureLeftBelow = *(int *)&myTextureLeft;
        textureRight = pointerTextureLeft + pointerTextureWidth;
        theTextureRightBelow = *(int *)&textureRight;
        left = (float)pointerScreenX;
        oneLeftBelow = *(int *)&left;
        thisRight = left + pointerSize;
        theRightBelow = *(int *)&thisRight;
    }
    if (pointerScreenY < pointerFlipY) {
        textureTop = pointerTextureTop + pointerTextureHeight;
        textureBottom = pointerTextureTop;
        ownTextureTopRight = *(int *)&textureTop;
        textureBottomRight = *(int *)&textureBottom;
        topVal = (float)pointerScreenY + fieldTileSize;
        bottom = topVal + pointerSize;
        thisTopRight = *(int *)&topVal;
        myBottomRight = *(int *)&bottom;
    } else {
        textureTop = pointerTextureTop;
        textureBottom = pointerTextureTop + pointerTextureHeight;
        ownTextureTopRight = *(int *)&textureTop;
        textureBottomRight = *(int *)&textureBottom;
        topVal = (float)pointerScreenY - pointerSize + fieldTileSize;
        bottom = topVal + pointerSize;
        thisTopRight = *(int *)&topVal;
        myBottomRight = *(int *)&bottom;
    }
    pointerFrameBit ^= 1;
    myQuadList = pointerQuad;
    depth = 0x3727c5ac;
    palette = 1;
    AddFieldQuadFromRecord((FieldQuad *)&myQuadList);
    pointerQuadUsed = 1;
}
