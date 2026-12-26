/* What the files script_*.c share: the field's script file, what the program keeps of each entity, and the
 * opcodes' way to their arguments.
 *
 * An entity is a thing on the field with scripts of its own: a person, a line, a hidden director. Each frame every
 * entity runs opcodes from where it stands, eight at most. An opcode returns 0 when the next one may run at once
 * and 1 when the entity's turn is over. One that waits does not move the script's place on, so it runs again. */
#ifndef FIELD_SCRIPT_H
#define FIELD_SCRIPT_H

#include "field_models.h"

/* The script section of the field file, up to the entities' names. Behind the names, 8 bytes for each entity, come
 * the offsets of the extra blocks (music, tutorials), 4 bytes each, then for each entity the places of its 32 scripts,
 * 2 bytes each. All numbers have their low byte first and may lie at odd addresses. */
typedef struct {
    u8 unk00[2];
    u8 entity_count;        /* 0x02 */
    u8 unk03[3];
    u16 extra_count;        /* 0x06 */
    u8 unk08[0x20 - 8];
    u8 names[1];            /* 0x20 */
} ScriptFile;

/* The record of a model, FieldModel of field_models.h, as the scripts see it. 0x84 bytes. */
typedef struct {
    u8 unk00[0x57];
    u8 entity;              /* 0x57  whose model it is */
    u8 unk58[4];
    u8 visible;             /* 0x5C */
    u8 scripted;            /* 0x5D  0: no script moves it */
    u8 animation;           /* 0x5E */
    u8 unk5F;
    s16 animation_speed;    /* 0x60 */
    s16 frame;              /* 0x62  12.4 */
    s16 last_frame;         /* 0x64 */
    s16 model_number;       /* 0x66 */
    u8 unk68[0x84 - 0x68];
} ScriptModel;

/* The field's state, FieldState of field_models.h, as the scripts see it. */
typedef struct {
    u8 unk00;
    u8 command;             /* 0x01  what the main loop does next, 0: nothing */
    s16 command_map;        /* 0x02  the field, battle or game it does it with */
    s16 entry_x, entry_y;   /* 0x04  where the player stands in the new field */
    u8 unk08[0x22 - 8];
    s16 entry_triangle;     /* 0x22 */
    s16 entry_direction;    /* 0x24 */
    s16 load_state;         /* 0x26  2: the command is carried out */
    s16 model_count;        /* 0x28 */
    s16 player_model;       /* 0x2A */
    s16 stand_animation;    /* 0x2C */
    s16 walk_animation;     /* 0x2E */
    s16 run_animation;      /* 0x30 */
    u8 player_locked;       /* 0x32 */
    u8 unk33[4];
    u8 script_flag;         /* 0x37 */
    u8 map_hidden;          /* 0x38 */
    u8 movie_camera_off;    /* 0x39 */
    u8 background_movie;    /* 0x3A */
    u8 encounters_off;      /* 0x3B */
    u8 unk3C[0x44 - 0x3C];
    s32 battle_music;       /* 0x44  where the piece lies, 0: the one that plays goes on */
    s32 field_music;        /* 0x48 */
    u8 unk4C[0x68 - 0x4C];
    s32 keys_held;          /* 0x68  as the pad gives them */
    s32 unk6C;
    s32 keys_pressed;       /* 0x70 */
    s32 keys_released;      /* 0x74 */
    s32 mapped_keys_held;   /* 0x78  after the player's own settings */
    s32 unk7C;
    s32 mapped_keys_pressed;        /* 0x80 */
    s32 mapped_keys_released;       /* 0x84 */
    u8 unk88[0xF2 - 0x88];
    u8 game_argument;       /* 0xF2 */
} ScriptState;

/* What the animation of a model is doing. */
enum {
    ANIMATION_FREE,         /* stands, walks and runs as the program has it */
    ANIMATION_MOVE,         /* a script walks the model */
    ANIMATION_WAITED,       /* plays once and its script waits */
    ANIMATION_HELD,         /* stays on its last frame */
    ANIMATION_DONE,         /* has played, its script may go on */
    ANIMATION_ONCE,         /* plays once and nobody waits, then free */
    ANIMATION_ONCE_HELD     /* the same, then held */
};

/* How an entity asks another for a script. */
enum { REQUEST_ONLY = 1, REQUEST_WAIT_START, REQUEST_WAIT_END };

/* What became of a request somebody waits for. */
enum { REQUEST_RUNS = 1, REQUEST_DONE };

#define NOBODY 255          /* no entity, no model, no member */
#define GO_ON 0             /* what an opcode returns */
#define TURN_OVER 1

extern ScriptFile *fieldScript;
extern u16 scriptPlace[];
extern u8 currentEntity;
extern u8 currentOpcode;
extern ScriptState *fieldState;
extern ScriptModel *scriptModels;
extern u8 entityModel[];
extern u8 script_trace;

/* The place in its script where the running entity stands, and the n-th byte behind its opcode. */
#define PLACE scriptPlace[currentEntity]
#define ARGUMENT(n) (*((u8 *)fieldScript + PLACE + n))

/* The makers' trace of the scripts, on the screen or in a file. It is off in the game. */
#ifdef JAPAN                    /* that release was built without it */
#define TRACE_ON 0
#define TRACE_OPCODE(name, arguments)
#define TRACE_VALUE(title, value, digits)
#else
#define TRACE_ON (script_trace & 3)
#define TRACE_OPCODE(name, arguments) if (TRACE_ON) { ScriptTraceOpcode(name, arguments); }
#define TRACE_VALUE(title, value, digits) if (TRACE_ON) { ScriptTraceValue(title, value, digits); }
#endif

void ScriptTraceOpcode(u8 *name, s32 arguments);
void ScriptTraceValue(u8 *title, s32 value, s32 digits);
u8 ReadFieldArgumentByte(s16 kind, s16 at);
void WriteFieldVariableByte(s16 kind, s16 at, u8 value);
s16 ReadFieldArgumentWord(s16 kind, s16 at);
void WriteFieldVariableWord(s16 kind, s16 at, s16 value);
s32 GetScriptBlockOffset(s16 block);

void ScriptErrorShow(u8 *message);
void DebugWindowColor(s16 window, u8 red, u8 green, u8 blue);
void TextCopyLine(u8 *to, u8 *from);
void TextAppend(u8 *to, u8 *from);
void TextHexByte(s32 value, u8 *to);

#endif
