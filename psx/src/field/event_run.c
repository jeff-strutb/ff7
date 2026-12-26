/* Running the scripts of a field: whose turn it is, and which scripts the player's steps ask for. */
#include "ff7.h"
#include "event_records.h"

extern u8 played_hours;
extern u8 played_minutes;
extern u8 played_seconds;
extern u8 played_frames;
extern u8 countdown_hours;
extern u8 countdown_minutes;
extern u8 countdown_seconds;
extern u8 countdown_frames;
extern u8 script_trace;
extern s32 script_steps_done;

/* The clocks go on by themselves. */
#define PLAY_SECONDS (*(volatile u32 *)&savedGame.playSeconds)
#define COUNTDOWN_TIME (*(volatile u32 *)&savedGame.countdownTime)

void UpdateScriptedAnims(void);
s32 RequestEntityScript(s16 entity, s16 level, s16 script);
void ScriptMonitorShow(s16 window, s16 entity);
void ScriptTraceValue(u8 *text, s32 a, s32 b);

/* script_trace, where the trace of the scripts goes. */
#define TRACE_ON_SCREEN 1
#define TRACE_ANYWHERE 3            /* to the screen or to a file */
#ifdef JAPAN                        /* that release was built without the trace */
#define TRACE_VALUE(title, value, digits)
#else
#define TRACE_VALUE(title, value, digits) if (script_trace & TRACE_ANYWHERE) { ScriptTraceValue(title, value, digits); }
#endif

/* The scripts of an entity by the way they are asked for; 0 is its start and what it goes on with. */
#define SCRIPT_TALK 1               /* the player speaks to the model, or presses the button at the line */
#define SCRIPT_PUSH 2               /* the player walks into the model, or against the line */
#define SCRIPT_CROSS 3
#define SCRIPT_TOUCH 4
#define SCRIPT_ENTER 5
#define SCRIPT_LEAVE 6

/* One opcode at a time, for the marked entities when only those are watched. */
#define ENTITY_IS_WATCHED (!(script_trace_choice & MONITOR_ONE_ENTITY) || script_traced_entities[currentEntity] != 0)
#define STEPS_OPCODES (script_run_mode == EVENTS_BY_STEP && script_trace & TRACE_ON_SCREEN && ENTITY_IS_WATCHED)

/*
 * @routine field 800BB3A8 RunEntityScripts
 * WHAT IT DOES: Runs the scripts of all entities for one picture.
 * HOW: First it writes the time played and the countdown as hours, minutes and seconds where the scripts can read them;
 *      beside the first it counts the pictures of the second, beside the second it counts down from 30. Then models
 *      that were spoken to or walked into and lines that the player used ask their entities for a script. Talking
 *      starts nothing while the player is locked, and only one model is heard in a picture. Last every entity runs up
 *      to eight opcodes; one that returns something else than 0 ends its turn. An entity that is walking to or from
 *      the others of the party waits, but for the one that gathers them. The monitor can go by one entity or by
 *      one opcode at a time; the Japanese release has no monitor.
 * Entry: nothing. Exit: nothing.
 */
void RunEntityScripts(void)
{
    u16 whole, seconds;
    s16 minutes;
    s32 count, steps, i, asked;

    asked = 0;
    whole = PLAY_SECONDS / 3600;
    if (whole > 255) {
        whole = 255;
    }
    played_hours = whole;
    whole = PLAY_SECONDS % 3600;
    minutes = whole / 60;
    played_minutes = minutes;
    seconds = whole % 60;
    if (played_seconds != seconds) {
        played_seconds = seconds;
        played_frames = 0;
    } else {
        played_frames++;
    }
    whole = COUNTDOWN_TIME / 3600;
    if (whole > 255) {
        whole = 255;
    }
    countdown_hours = whole;
    whole = COUNTDOWN_TIME % 3600;
    minutes = whole / 60;
    countdown_minutes = minutes;
    seconds = whole % 60;
    if (countdown_seconds != seconds) {
        countdown_seconds = seconds;
        countdown_frames = 30;
    } else if (countdown_frames != 0) {
        countdown_frames--;
    }
    count = fieldScript->modelCount;
    for (i = 0; i < count; i++) {
        if (scriptModels[i].talked != 0) {
            if (fieldState->playerLocked == 0 && asked == 0) {
                RequestEntityScript(scriptModels[i].entity, 1, SCRIPT_TALK);
                asked = 1;
            }
            scriptModels[i].talked = 0;
        }
        if (scriptModels[i].touched != 0) {
            RequestEntityScript(scriptModels[i].entity, 1, SCRIPT_PUSH);
            scriptModels[i].touched = 0;
        }
    }
    for (i = 0; i < fieldLineCount; i++) {
        if (watch_lines[i].pressed != 0) {
            if (fieldState->playerLocked == 0) {
                RequestEntityScript(watch_lines[i].entity, 1, SCRIPT_TALK);
            }
            watch_lines[i].pressed = 0;
        }
        if (watch_lines[i].pushed != 0) {
            RequestEntityScript(watch_lines[i].entity, 1, SCRIPT_PUSH);
            watch_lines[i].pushed = 0;
        }
        if (watch_lines[i].crossed != 0) {
            RequestEntityScript(watch_lines[i].entity, 1, SCRIPT_CROSS);
            watch_lines[i].crossed = 0;
        }
        if (watch_lines[i].entered != 0) {
            RequestEntityScript(watch_lines[i].entity, 1, SCRIPT_ENTER);
            watch_lines[i].entered = 0;
        }
        if (watch_lines[i].left != 0) {
            RequestEntityScript(watch_lines[i].entity, 1, SCRIPT_LEAVE);
            watch_lines[i].left = 0;
        }
        if (watch_lines[i].touching != 0) {
            RequestEntityScript(watch_lines[i].entity, 1, SCRIPT_TOUCH);
        }
    }
    count = fieldScript->entityCount;
    do {
        if (currentEntity >= fieldScript->entityCount) {
            currentEntity = 0;
        }
#ifndef JAPAN
        if (script_trace_choice & (MONITOR_WINDOWS | MONITOR_PRINTS)) {
            ScriptMonitorShow(4, currentEntity);
        }
#endif
        if (partyGatherStep[currentEntity] != 0 && partyGatherEntity != currentEntity) {
            goto next;
        }
        steps = 8;
        do {
#ifndef JAPAN
            if (STEPS_OPCODES) {
                for (i = 1; i < 9; i++) {
                    DebugWindowSetLine(3, i, "");
                }
            }
#endif
            currentOpcode = ((u8 *)fieldScript)[scriptPlace[currentEntity]];
            if (opcode_handlers[currentOpcode]() != 0) {
#ifndef JAPAN
                if (STEPS_OPCODES) {
                    currentEntity++;
                    goto done;
                }
#endif
                goto next;
            }
#ifndef JAPAN
            if (STEPS_OPCODES) {
                if (++script_steps_done >= 8) {
                    script_steps_done = 0;
                    currentEntity++;
                }
                goto done;
            }
#endif
        } while (--steps != 0);
next:
        currentEntity++;
        count--;
#ifndef JAPAN
        if (script_run_mode == EVENTS_BY_STEP && script_trace_choice & MONITOR_WINDOWS && ENTITY_IS_WATCHED) {
            break;
        }
#endif
    } while (count != 0);
#ifndef JAPAN
done:
    if (script_run_mode == EVENTS_BY_STEP) {
        script_step_wanted = 0;
    }
#endif
    UpdateScriptedAnims();
}

#define ANIM_IS_OVER(who) (scriptModels[who].animFrame >> 4 >= scriptModels[who].lastFrame)

/* modelAnimState, what the animation of a model does. */
#define ANIM_IDLES 0
#define ANIM_REPEATS 1
#define ANIM_PLAYS_AND_STAYS 2
#define ANIM_STAYS 3
#define ANIM_STAYED 4
#define ANIM_PLAYS_AND_IDLES 5
#define ANIM_ENDS_AND_STAYS 6

/*
 * @routine field 800BBBCC UpdateScriptedAnims
 * WHAT IT DOES: Sees to the animations of the models when they come to their end.
 * HOW: A model that idles gets the animation it stands with, which repeats. Others repeat, stop at their last picture,
 *      or go back to idling, as the state of the animation says. The model the player moves is left alone until the
 *      player is locked.
 * Entry: nothing. Exit: nothing.
 */
void UpdateScriptedAnims(void)
{
    s32 i;
    s32 number;
    Model *model;
    Animation *animations;

    for (i = 0; i < fieldScript->entityCount; i++) {
        if (entityModel[i] != NOTHING && (fieldState->playerSlot != entityModel[i] || fieldState->playerLocked != 0)) {
            switch (modelAnimState[entityModel[i]]) {
            case ANIM_IDLES:
                if (scriptModels[entityModel[i]].anim != modelIdleAnim[entityModel[i]]) {
                    scriptModels[entityModel[i]].anim = modelIdleAnim[entityModel[i]];
                    scriptModels[entityModel[i]].animSpeed = idleAnimSpeed[entityModel[i]];
                    scriptModels[entityModel[i]].animFrame = 0;
                    number = model_entries[entityModel[i]].model;
                    model = &model_set->models[number];
                    animations = (Animation *)(model->animationsAt + model->data);
                    scriptModels[entityModel[i]].lastFrame = animations[field_models[entityModel[i]].anim].frameCount - 1;
                } else {
                    number = model_entries[entityModel[i]].model;
                    model = &model_set->models[number];
                    animations = (Animation *)(model->animationsAt + model->data);
                    scriptModels[entityModel[i]].lastFrame = animations[field_models[entityModel[i]].anim].frameCount - 1;
                    if (ANIM_IS_OVER(entityModel[i])) {
                        scriptModels[entityModel[i]].animFrame = 0;
                    }
                }
                break;
            case ANIM_REPEATS:
                if (ANIM_IS_OVER(entityModel[i])) {
                    scriptModels[entityModel[i]].animFrame = 0;
                }
                break;
            case ANIM_PLAYS_AND_STAYS:
                if (ANIM_IS_OVER(entityModel[i])) {
                    modelAnimState[entityModel[i]] = ANIM_STAYED;
                    scriptModels[entityModel[i]].animFrame = scriptModels[entityModel[i]].lastFrame << 4;
                }
                break;
            case ANIM_STAYS:
            case ANIM_STAYED:
                scriptModels[entityModel[i]].animFrame = scriptModels[entityModel[i]].lastFrame << 4;
                break;
            case ANIM_PLAYS_AND_IDLES:
                if (ANIM_IS_OVER(entityModel[i])) {
                    modelAnimState[entityModel[i]] = ANIM_IDLES;
                }
                break;
            case ANIM_ENDS_AND_STAYS:
                if (ANIM_IS_OVER(entityModel[i])) {
                    modelAnimState[entityModel[i]] = ANIM_STAYS;
                }
                break;
            }
        }
    }
}

/*
 * @routine field 800BBF74 RequestEntityScript
 * WHAT IT DOES: Asks an entity to run one of its scripts at a given level.
 * HOW: When the entity is busy with something less urgent and nothing waits at that level, its present place is put
 *      aside and it goes on at the script's start. A script that is empty is not started. A walk of the entity's
 *      model ends, and with it its animation. The monitor gets a line for the request and one for the answer.
 * Entry: the entity, the level, where a lower one is more urgent, the script. Exit: 0 when the entity does something
 *        as urgent or more, else not 0.
 */
s32 RequestEntityScript(s16 entity, s16 level, s16 script)
{
    u16 place;
    s16 skip;

#ifndef JAPAN
    if (script_trace & TRACE_ANYWHERE) {
        switch (script) {
        case SCRIPT_TALK:
            TextCopyLine(script_trace_text, "Talk=");
            break;
        case SCRIPT_PUSH:
            TextCopyLine(script_trace_text, "Push=");
            break;
        case SCRIPT_CROSS:
            TextCopyLine(script_trace_text, "Acrs=");
            break;
        case SCRIPT_TOUCH:
            TextCopyLine(script_trace_text, "Toch=");
            break;
        case SCRIPT_ENTER:
            TextCopyLine(script_trace_text, "TochON =");
            break;
        case SCRIPT_LEAVE:
            TextCopyLine(script_trace_text, "TochOFF=");
            break;
        }
        TextAppend(script_trace_text, fieldScript->entityNames[entity]);
        ScriptTraceValue(script_trace_text, 0, 0);
    }
#endif
    if (entityPriority[entity] > level) {
        if (script_request_state[entity][level] == 0) {
            skip = fieldScript->musicCount * 4;
            place = ((u8 *)fieldScript)[script * 2 + (fieldScript->entityCount * 8 + entity * 64) + skip + 32];
            place |= ((u8 *)fieldScript + (fieldScript->entityCount * 8 + entity * 64 + 32) + script * 2)[skip + 1] << 8;
            if (((u8 *)fieldScript)[place] != 0) {
                entityScriptNumber[entity][level] = script;
                waitingScriptPlace[entity][entityPriority[entity]] = scriptPlace[entity];
                scriptPlace[entity] = place;
                entityPriority[entity] = level;
                if (entityModel[entity] != NOTHING) {
                    if (scriptModels[entityModel[entity]].moveMode == 1) {
                        scriptModels[entityModel[entity]].anim = 0;
                        scriptModels[entityModel[entity]].animFrame = 0;
                        scriptModels[entityModel[entity]].lastFrame = 0;
                    }
                    scriptModels[entityModel[entity]].moveMode = 0;
                }
                entityWait[entity] = 0;
                TRACE_VALUE("=recieved", 0, 0)
                return 1;
            } else {
                TRACE_VALUE("=ret", 0, 0)
                return 1;
            }
        }
    } else {
        TRACE_VALUE("=ignored", 0, 0)
        return 0;
    }
}
