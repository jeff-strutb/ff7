/* What the opcode files about moving models, message windows, sums, layers and movies share: the records of
 * field_loop.h as the scripts reach them, and the opcodes' way to their arguments.
 *
 * An opcode returns GO_ON when the next one may run in the same turn, and TURN_OVER when the entity's turn is over. One that
 * waits does not move the script's place on, so it runs again in the next turn. */
#ifndef SCRIPT_OPCODES_H
#define SCRIPT_OPCODES_H

#include "field_loop.h"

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

/* What moves a model. */
enum { MOVE_FREE, MOVE_WALK, MOVE_JUMP = 3, MOVE_LADDER_UP, MOVE_LADDER_ACROSS };

/* How far that is. */
enum { MOVE_BEGINS, MOVE_GOES_ON, MOVE_DONE };

/* How a model turns or shifts. */
enum { TURN_NONE, TURN_EVEN, TURN_SMOOTH, TURN_DONE };

/* Which way round a model turns. */
enum { WAY_UP, WAY_DOWN, WAY_SHORT };

#define NOBODY 255          /* no entity, no model, no member */
#define GO_ON 0             /* what an opcode returns */
#define TURN_OVER 1

extern u8 *fieldScript;
extern u16 scriptPlace[];
extern u8 currentEntity;
extern u8 currentOpcode;
extern FieldState *fieldState;
extern FieldModelState *scriptModels;
extern FieldModelState field_models[];
extern u8 entityModel[];
extern u8 script_trace;
extern u8 fieldParty[];
extern u8 characterEntity[];
extern u8 modelAnimState[];
extern s16 modelAnimSpeed[];
extern ModelEntry *model_entries;
extern ModelSet *model_set;

/* The place in its script where the running entity stands, and the n-th byte behind its opcode. */
#define PLACE scriptPlace[currentEntity]
#define ARGUMENT(n) (*(fieldScript + PLACE + n))

/* The model of an entity: its number and its record. */
#define MODEL_OF(entity) entityModel[entity]
#define RECORD_OF(entity) scriptModels[entityModel[entity]]
#define MODEL MODEL_OF(currentEntity)
#define MODEL_RECORD RECORD_OF(currentEntity)

/* The animations in the file of the model of an entity. */
#define MODEL_FILE_OF(entity) model_set->models[model_entries[MODEL_OF(entity)].model]
#define ANIMATIONS_OF(entity) ((Animation *)(MODEL_FILE_OF(entity).animationsAt + MODEL_FILE_OF(entity).data))

/* The makers' trace of the scripts, on the screen or in a file. It is off in the game. */
#ifdef JAPAN                    /* that release was built without it */
#define TRACE_ON 0
#define TRACE_OPCODE(name, arguments)
#else
#define TRACE_ON (script_trace & 3)
#define TRACE_OPCODE(name, arguments) if (TRACE_ON) { ScriptTraceOpcode(name, arguments); }
#endif

void ScriptTraceOpcode(u8 *name, s32 arguments);
u8 ReadFieldArgumentByte(s16 kind, s16 at);
void WriteFieldVariableByte(s16 kind, s16 at, u8 value);
s16 ReadFieldArgumentWord(s16 kind, s16 at);
void WriteFieldVariableWord(s16 kind, s16 at, s16 value);

#endif
