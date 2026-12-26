/* The makers' trace of the field scripts: opcodes and values in a window.
 * Only the American release has it. */
#ifndef JAPAN
#include "ff7.h"
#include "field_script.h"

#define TO_WINDOW 1
#define TO_FILE 2

extern u8 script_trace_choice;
extern u8 script_traced_entities[];
extern u8 script_trace_line[];
extern u8 script_trace_text[];

void ScriptTracePrint(u8 *line);
void DebugWindowPrint(s16 window, u8 *line);
void DebugWindowSetLine(s16 window, s16 line, u8 *text);
void TextHexDigit(s32 digit, u8 *to);
void TextHexWord(s32 value, u8 *to);

/*
 * @us-routine field 800BEAD4 ScriptTraceOpcode
 * WHAT IT DOES: Traces an opcode: its name in the first line of window 3, its bytes in the lines below.
 * HOW: When the trace keeps to chosen entities, the others are passed over. The way to a file ends in an empty routine.
 * Entry: the name, the number of argument bytes. Exit: nothing.
 */
void ScriptTraceOpcode(u8 *name, s32 arguments)
{
    s32 end;
    s32 n;

    if ((script_trace_choice & 4) == 0 || script_traced_entities[currentEntity] != 0) {
        TextCopyLine(script_trace_line, "Word:");
        TextAppend(script_trace_line, name);
        if (script_trace & TO_WINDOW) {
            DebugWindowSetLine(3, 0, script_trace_line);
        }
        if (script_trace & TO_FILE) {
            ScriptTracePrint(script_trace_line);
        }
        end = arguments + 1;
        while (arguments != 0) {
            TextCopyLine(script_trace_line, "arg");
            n = end - arguments;
            TextHexDigit(n, script_trace_text);
            TextAppend(script_trace_line, script_trace_text);
            TextAppend(script_trace_line, "=");
            TextHexByte(ARGUMENT(n), script_trace_text);
            TextAppend(script_trace_line, script_trace_text);
            if (script_trace & TO_WINDOW) {
                DebugWindowSetLine(3, n, script_trace_line);
            }
            if (script_trace & TO_FILE) {
                ScriptTracePrint(script_trace_line);
            }
            arguments--;
        }
    }
}

/*
 * @us-routine field 800BECA4 ScriptTraceValue
 * WHAT IT DOES: Traces a value: a new line in window 2 with a title and the value in hexadecimal digits.
 * HOW: When the trace keeps to chosen entities, the others are passed over.
 * Entry: the title, the value, the number of digits: 1, 2, 4 or 0 for the title alone. Exit: nothing.
 */
void ScriptTraceValue(u8 *title, s32 value, s32 digits)
{
    if ((script_trace_choice & 4) == 0 || script_traced_entities[currentEntity] != 0) {
        TextCopyLine(script_trace_line, title);
        switch (digits) {
        case 1:
            TextHexDigit(value, script_trace_text);
            break;
        case 2:
            TextHexByte(value, script_trace_text);
            break;
        case 4:
            TextHexWord(value, script_trace_text);
            break;
        default:
            TextCopyLine(script_trace_text, "");
            break;
        }
        TextAppend(script_trace_line, script_trace_text);
        if (script_trace & TO_WINDOW) {
            DebugWindowPrint(2, script_trace_line);
        }
        if (script_trace & TO_FILE) {
            ScriptTracePrint(script_trace_line);
        }
    }
}

#endif
