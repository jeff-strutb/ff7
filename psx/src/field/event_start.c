/* Starting the scripts of a field, and what is done with them in every picture. */
#include "ff7.h"
#include "event_records.h"

typedef struct { u8 unk00[1]; } FieldWindow;

extern u8 script_error_flag;
extern u8 closeWindowsPending;
extern s16 sound_command;
extern u8 openWindowCount;
extern FieldWindow fieldWindows[];
extern u8 tempVars[];
extern s16 storedPalettes[][16];
extern u8 scriptModelCount;

void ResetFieldEvents(void);
void RunEntityStartScripts(void);
void RunEntityScripts(void);
void CreateFieldPointer(void);
void UpdateFieldPointer(u32 *ot);
void ClearSoundCommand(void);
void InitFieldMessages(void);
void CloseAllFieldWindows(void);
void DebugWindowsInit(void);
void DebugWindowsLayout(void);
void DrawFieldWindows(FieldWindow *windows, s32 count, u32 *ot, s32 buffer);
void RunSoundCommand(void);

/*
 * @routine field 800BA534 InitFieldEvents
 * WHAT IT DOES: Gets the scripts of a new field ready to run.
 * HOW: Keeps the three pointers the scripts work with, makes sure the script is of version 2.5, resets the windows and
 *      all that belongs to the entities, and runs the start script of each entity. Unless the music is locked, the
 *      record of the sound command is cleared and command 242 goes to the sound driver. Button 0x100 on the second
 *      pad stops the scripts for the monitor.
 * Entry: the field's state, its models, its script. Exit: nothing. A wrong version ends in SystemError.
 */
void InitFieldEvents(FieldState *state, FieldModelState *models, FieldScript *script)
{
    fieldState = state;
    scriptModels = models;
    fieldScript = script;
    script_error_flag = 0;
    closeWindowsPending = 1;
    script_monitor_forced = 0;
    if ((state->keysHeld >> 16) & 0x100) {
        script_error_flag = 1;
        script_run_mode = EVENTS_STOPPED;
    }
    if (script->version < 2) {
        SystemError('K', 10);
    }
    if (script->version >= 3 || script->revision >= 6) {
        SystemError('K', 12);
    }
    if (script->revision < 5) {
        SystemError('K', 11);
    }
    InitFieldMessages();
    ResetFieldEvents();
    RunEntityStartScripts();
    if (musicLocked == 0) {
        ClearSoundCommand();
        sound_command = 242;
        RunSoundCommand();
    }
}

/*
 * @routine field 800BA65C RunFieldEvents
 * WHAT IT DOES: Runs the scripts of all entities for one picture and draws the windows and the pointing hand.
 * HOW: In the first picture of a field it closes all windows, gets the pointing hand ready and checks the script's
 *      version once more. The scripts stand still while the monitor has stopped them, or while it waits for the next
 *      step. In the Japanese release there is no monitor: the version is not checked again and the scripts always run.
 * Entry: the ordering table. Exit: nothing.
 */
void RunFieldEvents(u32 *ot)
{
    if (closeWindowsPending != 0) {
        CloseAllFieldWindows();
        CreateFieldPointer();
#ifdef JAPAN
        closeWindowsPending = 0;
    }
    RunEntityScripts();
#else
        DebugWindowsInit();
        DebugWindowsLayout();
        script_error_flag = 0;
        script_monitor_forced = 0;
        closeWindowsPending = 0;
        if (fieldScript->revision < 5) {
            SystemError('K', 11);
        }
        if (fieldScript->version < 2) {
            SystemError('K', 10);
        }
        if (fieldScript->version >= 3 || fieldScript->revision >= 6) {
            SystemError('K', 12);
        }
    }
    if (script_run_mode != EVENTS_STOPPED && (script_run_mode != EVENTS_BY_STEP || script_step_wanted != 0)) {
        RunEntityScripts();
    }
#endif
    if (openWindowCount != 0) {
        DrawFieldWindows(fieldWindows, 4, ot, fieldState->buffer ^ 1);
    }
    UpdateFieldPointer(ot);
}

/*
 * @routine field 800BA7C4 ResetFieldEvents
 * WHAT IT DOES: Resets all that the scripts of a field change.
 * HOW: The field's state, the 256 variables that last as long as the field, the scripts that wait for each entity, the
 *      entities, the models, the locks of the ground, the background's groups, the kept colours and the lines. A
 *      model's speed and the two radii about it follow from the script's scale.
 * Entry: nothing. Exit: nothing.
 */
void ResetFieldEvents(void)
{
    s32 i, j;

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
    fieldState->animsStopped = 0;
    fieldState->menuOff = 0;
    fieldState->clearedPart = 0;
    fieldState->encountersOff = 0;
    fieldState->gatewaysOff = 0;
    fieldState->scriptFlag = 0;
    fieldState->fieldMusic = 0;
    fieldState->battleMusic = 0;
    fieldState->clearedValue = 0;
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
    fieldState->shakeXRunning = 0;
    fieldState->shakeYRunning = 0;
    fieldState->shakeXSize = 0;
    fieldState->shakeYSize = 0;
    fieldState->shakeXSteps = 0;
    fieldState->shakeYSteps = 0;
    fieldState->shakeXStep = 0;
    fieldState->shakeYStep = 0;
    fieldState->backgroundMovie = 0;
    fieldState->scrollMode = 0;
    fieldState->scale = fieldScript->scale;
    for (i = 0; i < 256; i++) {
        tempVars[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < fieldScript->entityCount; j++) {
            waitingScriptPlace[j][i] = 0;
            script_request_state[j][i] = 0;
            requestAsker[j][i] = NOTHING;
            entityScriptNumber[j][i] = 0;
        }
    }
    for (i = 0; i < fieldScript->entityCount; i++) {
        entityPriority[i] = 7;
        entityModel[i] = NOTHING;
        entityWait[i] = 0;
        partyGatherStep[i] = 0;
        entityLine[i] = NOTHING;
#ifndef JAPAN
        script_traced_entities[i] = 0;
#endif
    }
    for (i = 0; i < fieldScript->modelCount; i++) {
        scriptModels[i].modelNumber = 0;
        scriptModels[i].x = 0;
        scriptModels[i].y = 0;
        scriptModels[i].z = 0;
        scriptModels[i].triangle = 0;
        scriptModels[i].goalTriangle = 0;
        scriptModels[i].moveDirection = 0;
        scriptModels[i].direction = 0;
        scriptModels[i].turnMode = 0;
        scriptModels[i].turnSteps = 0;
        scriptModels[i].turnStep = 0;
        scriptModels[i].turnFrom = 0;
        scriptModels[i].turnTo = 0;
        scriptModels[i].offsetX = 0;
        scriptModels[i].offsetY = 0;
        scriptModels[i].offsetZ = 0;
        scriptModels[i].offsetFromX = 0;
        scriptModels[i].offsetFromY = 0;
        scriptModels[i].offsetFromZ = 0;
        scriptModels[i].offsetToX = 0;
        scriptModels[i].offsetToY = 0;
        scriptModels[i].offsetToZ = 0;
        scriptModels[i].offsetSteps = 0;
        scriptModels[i].offsetStep = 0;
        scriptModels[i].offsetMode = 0;
        scriptModels[i].anim = 0;
        scriptModels[i].animSpeed = 16;
        scriptModels[i].goalX = 0;
        scriptModels[i].goalY = 0;
        scriptModels[i].goalZ = 0;
        scriptModels[i].animFrame = 0;
        scriptModels[i].lastFrame = 0;
        scriptModels[i].visible = 0;
        scriptModels[i].moveSpeed = fieldState->scale * 0x400 / 512;
        scriptModels[i].moveMode = 0;
        scriptModels[i].moveRange = 0;
        scriptModels[i].moveState = 0;
        scriptModels[i].talked = 0;
        scriptModels[i].touched = 0;
        scriptModels[i].solidOff = 0;
        scriptModels[i].talkOff = 0;
        scriptModels[i].keepsFacing = 0;
        scriptModels[i].solidRadius = fieldState->scale * 30 / 512;
        scriptModels[i].talkRadius = fieldState->scale * 80 / 512;
        modelIdleAnim[i] = 0;
        modelAnimState[i] = 0;
        modelAnimSpeed[i] = 16;
        idleAnimSpeed[i] = 16;
        scriptModels[i].effectState = 0;
        scriptModels[i].effectStep = 0;
        scriptModels[i].effectArgs = 0;
        scriptModels[i].blinkOff = 0;
        scriptModels[i].blinkWait = 0;
    }
    for (i = 0; i < 64; i++) {
        fieldState->tileGroupStates[i] = 0;
    }
    for (i = 0; i < 64; i++) {
        fieldState->triangleLocks[i] = 0;
    }
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 16; j++) {
            storedPalettes[i][j] = 0;
        }
    }
    for (i = 0; i < 32; i++) {
        watch_lines[i].pressed = 0;
        watch_lines[i].pushed = 0;
        watch_lines[i].crossed = 0;
        watch_lines[i].touching = 0;
        watch_lines[i].entered = 0;
        watch_lines[i].left = 0;
        watch_lines[i].active = 0;
        watch_lines[i].entity = 0;
        watch_lines[i].slideOff = 0;
        watch_lines[i].startX = 0;
        watch_lines[i].startY = 0;
        watch_lines[i].startZ = 0;
        watch_lines[i].endX = 0;
        watch_lines[i].endY = 0;
        watch_lines[i].endZ = 0;
    }
    fieldLineCount = 0;
    for (i = 0; i < 9; i++) {
        characterEntity[i] = NOTHING;
    }
    partyGatherEntity = NOTHING;
    savedGame.savedStartFlags |= 3;
    pointerHidden = 0;
}

/*
 * @routine field 800BAF54 RunEntityStartScripts
 * WHAT IT DOES: Runs the start script of every entity of the field, before the field is shown.
 * HOW: Reads the place of the entity's first script from the table behind the names and the music, runs its opcodes
 *      until one is 0, and leaves the entity at the opcode after that. The monitor, which the
 *      Japanese release does not have, gets the entity's name.
 * Entry: nothing. Exit: nothing; scriptPlace holds where each entity goes on.
 */
void RunEntityStartScripts(void)
{
    s16 skip;

    scriptModelCount = 0;
    for (currentEntity = 0; currentEntity < fieldScript->entityCount; currentEntity++) {
#ifndef JAPAN
        if (script_trace_choice & (MONITOR_WINDOWS | MONITOR_PRINTS)) {
            TextCopyLine(script_trace_line, actor_title);
            TextAppend(script_trace_line, fieldScript->entityNames[currentEntity]);
            if (script_trace_choice & MONITOR_WINDOWS) {
                DebugWindowSetLine(4, 0, script_trace_line);
            }
            if (script_trace_choice & MONITOR_PRINTS) {
                ScriptTracePrint(script_trace_line);
            }
        }
#endif
        skip = fieldScript->musicCount * 4;
        scriptPlace[currentEntity] = ((u8 *)fieldScript)[fieldScript->entityCount * 8 + currentEntity * 64 + skip + 32];
        scriptPlace[currentEntity] |= ((u8 *)fieldScript + (fieldScript->entityCount * 8 + currentEntity * 64 + 32))[skip + 1] << 8;
        while ((currentOpcode = ((u8 *)fieldScript)[scriptPlace[currentEntity]]) != 0) {
            opcode_handlers[currentOpcode]();
        }
        scriptPlace[currentEntity]++;
    }
    currentEntity = 0;
}

/*
 * @routine field 800BB1B4 RemoveUnusedModels
 * WHAT IT DOES: Leaves only those main characters on the field that are in the party.
 * HOW: Marks the models of the party's three members as in use. Then every entity whose model is not in use loses it;
 *      the model is hidden, and can be walked through and not spoken to.
 * Entry: nothing. Exit: nothing.
 */
void RemoveUnusedModels(void)
{
    s16 i, j;
    s16 character, entity, model;

    for (i = 0; i < 3; i++) {
        character = savedGame.fieldParty[i];
        if (character != NOTHING) {
            entity = characterEntity[character];
            if (entity != NOTHING) {
                model = entityModel[entity];
                if (model != NOTHING && model < model_list->count) {
                    model_entries[model].on = 1;
                }
            }
        }
    }
    for (i = 0; i < model_list->count; i++) {
        if (model_entries[i].on == 0) {
            for (j = 0; j < fieldScript->entityCount; j++) {
                if (entityModel[j] == i) {
                    entityModel[j] = NOTHING;
                    scriptModels[i].visible = 0;
                    scriptModels[i].solidOff = 1;
                    scriptModels[i].talkOff = 1;
                }
            }
        }
    }
}
