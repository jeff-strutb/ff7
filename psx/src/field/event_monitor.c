/* The monitor of the scripts: what an entity does, line by line in a window, for the makers of the game.
 * Only the American release has it. */
#ifndef JAPAN
#include "ff7.h"
#include "event_records.h"

extern FieldState field_state;
extern SVECTOR (*ground_corners)[3];
extern s16 fieldScrollX;
extern s16 fieldScrollY;
extern u8 script_monitor_entity;
extern u32 free_memory;
extern u8 played_frames;

/* The windows the monitor writes to. */
#define WINDOW_ACTOR 4

#define TEXT script_trace_line
#define NUMBER script_trace_text

#define WINDOWS_ARE_ON (script_monitor_forced | (script_trace_choice & MONITOR_WINDOWS))
#define MODEL_OF(who) scriptModels[entityModel[who]]
#define LINE_OF(who) watch_lines[entityLine[who]]
#define CORNER(n) ground_corners[field_models[field_state.playerSlot].triangle][n]

#define START(text) TextCopyLine(TEXT, text)
#define ADD(text) TextAppend(TEXT, text)
#define ADD_1_DIGIT(value) TextHexDigit(value, NUMBER); TextAppend(TEXT, NUMBER)
#define ADD_2_DIGITS(value) TextHexByte(value, NUMBER); TextAppend(TEXT, NUMBER)
#define ADD_4_DIGITS(value) TextHexWord(value, NUMBER); TextAppend(TEXT, NUMBER)

#define PRINT() \
    if (script_trace_choice & MONITOR_PRINTS) { \
        ScriptTracePrint(TEXT); \
    }
#define SHOW(line) \
    if (WINDOWS_ARE_ON) { \
        DebugWindowSetLine(window, line, TEXT); \
    } \
    PRINT()
#define SHOW_COLORED(line, color) \
    if (WINDOWS_ARE_ON) { \
        DebugWindowSetLine(window, line, TEXT); \
        DebugWindowLineColor(window, line, color); \
    } \
    PRINT()

/* A letter for something that is so, else another. */
#define ADD_EITHER(is, yes, no) \
    if (is) { \
        ADD(yes); \
    } else { \
        ADD(no); \
    }

/*
 * @us-routine field 800BC9FC ScriptMonitorShow
 * WHAT IT DOES: Writes what is known about an entity to a window of the monitor.
 * HOW: Lines 0 to 7 are the entity's: its name; the level it runs at and the script; its model with the way it looks,
 *      or its line; the place; triangle; animation; what is on or off, with the radii; the speeds. Window 4 stops
 *      there. The others go on with the view's place, the corners of the triangle the player stands on, the model's
 *      shift, the first variable and the party, the free memory, coloured by how little is left, and the characters
 *      that can be used. The same lines can be printed.
 * Entry: the window, the entity. Exit: nothing.
 */
void ScriptMonitorShow(s16 window, s16 entity)
{
    if (window == WINDOW_ACTOR) {
        if (script_trace_choice & MONITOR_ONE_ENTITY && script_traced_entities[entity] == 0) {
            return;
        }
        script_monitor_entity = entity;
        if (script_traced_entities[entity] != 0) {
            DebugWindowColor(WINDOW_ACTOR, 127, 1, 127);
        } else {
            DebugWindowColor(WINDOW_ACTOR, 7, 15, 31);
        }
        START(actor_title);
    } else {
        START("ctrl:");
    }
    ADD(fieldScript->entityNames[entity]);
    SHOW(0);
    START("RqLv=");
    ADD_1_DIGIT(entityPriority[entity]);
    ADD(" Tg=");
    switch (entityScriptNumber[entity][entityPriority[entity]]) {
    case 0:
        ADD("dft");
        break;
    case 1:
        ADD("tlk");
        break;
    case 2:
        ADD("psh");
        break;
    default:
        ADD_2_DIGITS(entityScriptNumber[entity][entityPriority[entity]]);
        break;
    }
    SHOW(1);
    if (entityModel[entity] == NOTHING) {
        if (entityLine[entity] == NOTHING) {
            START("Abst");
            if (WINDOWS_ARE_ON) {
                DebugWindowLineColor(window, 2, 6);
            }
        } else {
            START("line=");
            ADD_2_DIGITS(entityLine[entity]);
            ADD_EITHER(LINE_OF(entity).active, " on", " off");
            if (WINDOWS_ARE_ON) {
                DebugWindowLineColor(window, 2, 3);
            }
        }
    } else {
        START("man=");
        ADD_2_DIGITS(entityModel[entity]);
        ADD(" dir=");
        ADD_2_DIGITS(MODEL_OF(entity).direction);
        if (WINDOWS_ARE_ON) {
            DebugWindowLineColor(window, 2, 2);
        }
    }
    SHOW(2);
    if (entityModel[entity] != NOTHING) {
        START("X=");
        ADD_4_DIGITS(MODEL_OF(entity).x >> 12);
        ADD(" Y=");
        ADD_4_DIGITS(MODEL_OF(entity).y >> 12);
        SHOW_COLORED(3, 1);
        START("Z=");
        ADD_4_DIGITS(MODEL_OF(entity).z >> 12);
        ADD(" I=");
        ADD_4_DIGITS(MODEL_OF(entity).triangle);
        SHOW(4);
        TextHexDigit(modelAnimState[entityModel[entity]], TEXT);
        ADD("am");
        ADD_2_DIGITS(MODEL_OF(entity).anim);
        ADD(".");
        ADD_4_DIGITS(MODEL_OF(entity).animFrame);
        ADD(".");
        ADD_2_DIGITS(MODEL_OF(entity).lastFrame);
        SHOW_COLORED(5, 7);
        if (MODEL_OF(entity).visible != 0) {
            START("V");
        } else {
            START(".");
        }
        ADD_EITHER(MODEL_OF(entity).talkOff != 0, ".", "T");
        ADD_EITHER(MODEL_OF(entity).solidOff != 0, ".", "S");
        ADD(":TR");
        ADD_2_DIGITS(MODEL_OF(entity).talkRadius);
        ADD(".SR");
        ADD_2_DIGITS(MODEL_OF(entity).solidRadius);
        SHOW(6);
        START("MS");
        ADD_4_DIGITS(MODEL_OF(entity).moveSpeed);
        ADD(" AS");
        ADD_4_DIGITS(MODEL_OF(entity).animSpeed);
        SHOW_COLORED(7, 7);
    } else if (entityLine[entity] != NOTHING) {
        START("AX");
        ADD_4_DIGITS(LINE_OF(entity).startX);
        ADD(" AY");
        ADD_4_DIGITS(LINE_OF(entity).startY);
        SHOW(3);
        START("AZ");
        ADD_4_DIGITS(LINE_OF(entity).startZ);
        SHOW(4);
        START("BX");
        ADD_4_DIGITS(LINE_OF(entity).endX);
        ADD(" BY");
        ADD_4_DIGITS(LINE_OF(entity).endY);
        SHOW(5);
        START("BZ");
        ADD_4_DIGITS(LINE_OF(entity).endZ);
        SHOW(6);
        DebugWindowSetLine(window, 7, "");
    } else if (WINDOWS_ARE_ON) {
        DebugWindowSetLine(window, 3, "");
        DebugWindowSetLine(window, 4, "");
        DebugWindowSetLine(window, 5, "");
        DebugWindowSetLine(window, 6, "");
        DebugWindowSetLine(window, 7, "");
    }
    if (window == WINDOW_ACTOR) {
        return;
    }
    START("SX");
    ADD_4_DIGITS(fieldScrollX);
    ADD(" SY");
    ADD_4_DIGITS(fieldScrollY);
    SHOW_COLORED(8, 3);
    START("B-R    X=");
    ADD_4_DIGITS(CORNER(0).vx);
    SHOW_COLORED(9, 2);
    START("Y=");
    ADD_4_DIGITS(CORNER(0).vy);
    ADD(" Z=");
    ADD_4_DIGITS(CORNER(0).vz);
    SHOW(10);
    START("R-G    X=");
    ADD_4_DIGITS(CORNER(1).vx);
    SHOW_COLORED(11, 4);
    START("Y=");
    ADD_4_DIGITS(CORNER(1).vy);
    ADD(" Z=");
    ADD_4_DIGITS(CORNER(1).vz);
    SHOW(12);
    START("G-B    X=");
    ADD_4_DIGITS(CORNER(2).vx);
    SHOW_COLORED(13, 3);
    START("Y=");
    ADD_4_DIGITS(CORNER(2).vy);
    ADD(" Z=");
    ADD_4_DIGITS(CORNER(2).vz);
    SHOW(14);
    START("Offset X=");
    ADD_4_DIGITS(MODEL_OF(entity).offsetX);
    SHOW_COLORED(15, 2);
    START("Y=");
    ADD_4_DIGITS(MODEL_OF(entity).offsetY);
    ADD(" Z=");
    ADD_4_DIGITS(MODEL_OF(entity).offsetZ);
    SHOW(16);
    START("SF");
    ADD_4_DIGITS(savedGame.savedVars[0] | savedGame.savedVars[1] << 8);
    if (fieldState->playerLocked != 0) {
        ADD_EITHER(scriptLocksPlayer != 0, ".", "/");
    } else {
        ADD_EITHER(scriptLocksPlayer != 0, "+", "*");
    }
    ADD("B");
    ADD_1_DIGIT(savedGame.partyMembers[0]);
    ADD_1_DIGIT(savedGame.partyMembers[1]);
    ADD_1_DIGIT(savedGame.partyMembers[2]);
    ADD_EITHER(fieldState->encountersOff != 0, ">", "*");
    SHOW_COLORED(17, 6);
    START("DP ");
    ADD_4_DIGITS(free_memory >> 16);
    ADD(" ");
    ADD_4_DIGITS(free_memory & 0xFFFF);
    if (musicLocked != 0) {
        ADD("M");
    }
    if (WINDOWS_ARE_ON) {
        DebugWindowSetLine(window, 18, TEXT);
        if (free_memory >= 0x801B0000) {
            if (played_frames & 0x10) {
                DebugWindowLineColor(window, 18, 5);
            } else {
                DebugWindowLineColor(window, 18, 3);
            }
        }
        if (free_memory >= 0x801AE000) {
            DebugWindowLineColor(window, 18, 5);
        } else if (free_memory >= 0x801AB000) {
            DebugWindowLineColor(window, 18, 4);
        } else if (free_memory >= 0x801A8000) {
            DebugWindowLineColor(window, 18, 1);
        } else if (free_memory >= 0x801A4000) {
            DebugWindowLineColor(window, 18, 3);
        } else if (free_memory >= 0x801A0000) {
            DebugWindowLineColor(window, 18, 2);
        } else if (free_memory >= 0x80198000) {
            DebugWindowLineColor(window, 18, 0);
        } else {
            DebugWindowLineColor(window, 18, 7);
        }
    }
    PRINT();
    TextHexDigit(savedGame.fieldParty[0], NUMBER);
    START(NUMBER);
    ADD_1_DIGIT(savedGame.fieldParty[1]);
    ADD_1_DIGIT(savedGame.fieldParty[2]);
    ADD_EITHER(savedGame.availableCharacters & 1, "C", ".");
    ADD_EITHER(savedGame.availableCharacters & 2, "B", ".");
    ADD_EITHER(savedGame.availableCharacters & 4, "T", ".");
    ADD_EITHER(savedGame.availableCharacters & 8, "E", ".");
    ADD_EITHER(savedGame.availableCharacters & 0x10, "R", ".");
    ADD_EITHER(savedGame.availableCharacters & 0x20, "Y", ".");
    ADD_EITHER(savedGame.availableCharacters & 0x40, "K", ".");
    ADD_EITHER(savedGame.availableCharacters & 0x80, "V", ".");
    ADD_EITHER(savedGame.availableCharacters & 0x100, "D", ".");
    ADD_EITHER(savedGame.availableCharacters & 0x200, "U", ".");
    ADD_EITHER(savedGame.availableCharacters & 0x400, "F", ".");
    SHOW_COLORED(19, 0);
}

#endif
