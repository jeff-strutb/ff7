/* Opcodes that start and end the scripts of entities.
 *
 * Every entity has 32 scripts and runs one of them at a level, 0 the most urgent, 7 the one it always has. A script of
 * a lower number breaks into the one that runs; the place of that one is kept and it goes on afterwards. */
#include "ff7.h"
#include "field_script.h"

#define LOWEST 7

/* Byte n of the entry for one script in the file's table of places. */
#define SCRIPT_START(entity, script) \
    ((u8 *)fieldScript)[fieldScript->entity_count * 8 + entity * 64 + script * 2 + extra + 0x20]
#define SCRIPT_START_HIGH(entity, script) \
    ((u8 *)fieldScript + (fieldScript->entity_count * 8 + entity * 64 + 0x20) + script * 2)[extra + 1]

extern u8 script_trace_text[];
extern u8 entityPriority[];
extern u8 requestAsker[][8];
extern u8 script_request_state[][8];
extern u8 entityScriptNumber[][8];
extern u16 waitingScriptPlace[][8];
extern u16 entityWait[];
extern u8 fieldParty[];
extern u8 characterEntity[];

s32 HandleScriptRequest(s16 way, u8 entity, u8 level, u8 script);

/*
 * @routine field 800C2F7C RequestScriptOpcode
 * WHAT IT DOES: Opcode 01, req: asks an entity for a script and goes on whatever comes of it.
 * HOW: The second argument is the level in its upper three bits and the script in its lower five.
 * Entry: nothing. Exit: as HandleScriptRequest has it.
 */
s32 RequestScriptOpcode(void)
{
    u8 script;
    u8 level;
    u8 entity;

    TRACE_OPCODE("req", 2)
    entity = ARGUMENT(1);
    level = ARGUMENT(2) >> 5;
    script = ARGUMENT(2) & 0x1F;
    return HandleScriptRequest(REQUEST_ONLY, entity, level, script);
}

/*
 * @routine field 800C2FFC RequestScriptWaitStartOpcode
 * WHAT IT DOES: Opcode 02, reqsw: asks an entity for a script and waits until it is taken.
 * HOW: The second argument is the level in its upper three bits and the script in its lower five.
 * Entry: nothing. Exit: as HandleScriptRequest has it.
 */
s32 RequestScriptWaitStartOpcode(void)
{
    u8 script;
    u8 level;
    u8 entity;

    TRACE_OPCODE("reqsw", 2)
    entity = ARGUMENT(1);
    level = ARGUMENT(2) >> 5;
    script = ARGUMENT(2) & 0x1F;
    return HandleScriptRequest(REQUEST_WAIT_START, entity, level, script);
}

/*
 * @routine field 800C307C RequestScriptWaitEndOpcode
 * WHAT IT DOES: Opcode 03, reqew: asks an entity for a script and waits until it has ended.
 * HOW: The second argument is the level in its upper three bits and the script in its lower five.
 * Entry: nothing. Exit: as HandleScriptRequest has it.
 */
s32 RequestScriptWaitEndOpcode(void)
{
    u8 script;
    u8 level;
    u8 entity;

    TRACE_OPCODE("reqew", 2)
    entity = ARGUMENT(1);
    level = ARGUMENT(2) >> 5;
    script = ARGUMENT(2) & 0x1F;
    return HandleScriptRequest(REQUEST_WAIT_END, entity, level, script);
}

/*
 * @routine field 800C30FC RequestPartyScriptOpcode
 * WHAT IT DOES: Opcode 04, preq: asks a member of the party for a script and goes on whatever comes of it.
 * HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
 * Entry: nothing. Exit: as HandleScriptRequest has it.
 */
s32 RequestPartyScriptOpcode(void)
{
    u8 script;
    u8 level;
    u8 character;
    u8 entity;

    TRACE_OPCODE("preq", 2)
    character = fieldParty[ARGUMENT(1)];
    if (character == NOBODY) {
        entity = NOBODY;
    } else {
        entity = characterEntity[character];
    }
    level = ARGUMENT(2) >> 5;
    script = ARGUMENT(2) & 0x1F;
    return HandleScriptRequest(REQUEST_ONLY, entity, level, script);
}

/*
 * @routine field 800C31E4 RequestPartyScriptWaitStartOpcode
 * WHAT IT DOES: Opcode 05, prqsw: asks a member of the party for a script and waits until it is taken.
 * HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
 * Entry: nothing. Exit: as HandleScriptRequest has it.
 */
s32 RequestPartyScriptWaitStartOpcode(void)
{
    u8 script;
    u8 level;
    u8 character;
    u8 entity;

    TRACE_OPCODE("prqsw", 2)
    character = fieldParty[ARGUMENT(1)];
    if (character == NOBODY) {
        entity = NOBODY;
    } else {
        entity = characterEntity[character];
    }
    level = ARGUMENT(2) >> 5;
    script = ARGUMENT(2) & 0x1F;
    return HandleScriptRequest(REQUEST_WAIT_START, entity, level, script);
}

/*
 * @routine field 800C32CC RequestPartyScriptWaitEndOpcode
 * WHAT IT DOES: Opcode 06, prqew: asks a member of the party for a script and waits until it has ended.
 * HOW: Finds the entity of the character in that place of the party. The rest is as with an entity's number.
 * Entry: nothing. Exit: as HandleScriptRequest has it.
 */
s32 RequestPartyScriptWaitEndOpcode(void)
{
    u8 script;
    u8 level;
    u8 character;
    u8 entity;

    TRACE_OPCODE("prqew", 2)
    character = fieldParty[ARGUMENT(1)];
    if (character == NOBODY) {
        entity = NOBODY;
    } else {
        entity = characterEntity[character];
    }
    level = ARGUMENT(2) >> 5;
    script = ARGUMENT(2) & 0x1F;
    return HandleScriptRequest(REQUEST_WAIT_END, entity, level, script);
}

/*
 * @routine field 800C33B4 HandleScriptRequest
 * WHAT IT DOES: Asks another entity to run a script, in one of the three ways the scripts have.
 * HOW: At the level the entity runs now the request is refused. At a less urgent one the script is put down as
 *      waiting there. At a more urgent one it starts at once: the present place is kept, a walk or a jump that a script
 *      began ends, and so does a wait. For the third way the request notes who asks, and the script's end marks it.
 * Entry: the way, the entity or 255 for none, the level, the script.
 * Exit: goes on, 3 bytes further, or the turn is over and the opcode comes again.
 */
s32 HandleScriptRequest(s16 way, u8 entity, u8 level, u8 script)
{
    s16 extra;

    if (entity == NOBODY) {
        TRACE_VALUE("rqew=no one", 0, 0)
        PLACE += 3;
        return GO_ON;
    }
#ifndef JAPAN
    if (TRACE_ON) {
        TextCopyLine(script_trace_text, "rq=");
        TextAppend(script_trace_text, &fieldScript->names[entity * 8]);
        TextAppend(script_trace_text, "/");
        ScriptTraceValue(script_trace_text, script, 2);
    }
#endif
    switch (way) {
    case REQUEST_ONLY:
    case REQUEST_WAIT_START:
        break;
    case REQUEST_WAIT_END:
        if (requestAsker[entity][level] == currentEntity) {
            switch (script_request_state[entity][level]) {
            case REQUEST_RUNS:
                TRACE_VALUE("rqew=wait", 0, 0)
                return TURN_OVER;
            case REQUEST_DONE:
                TRACE_VALUE("rqew=end", 0, 0)
                script_request_state[entity][level] = 0;
                requestAsker[entity][level] = NOBODY;
                PLACE += 3;
                return GO_ON;
            }
        }
        break;
    }
    if (entityPriority[entity] == level) {
        switch (way) {
        case REQUEST_ONLY:
            PLACE += 3;
            TRACE_VALUE("rq=skip", 0, 0)
            return GO_ON;
        case REQUEST_WAIT_START:
        case REQUEST_WAIT_END:
            TRACE_VALUE("rqw=busy", 0, 0)
            return TURN_OVER;
        }
    } else if (entityPriority[entity] < level) {
        if (waitingScriptPlace[entity][level] != 0) {
            switch (way) {
            case REQUEST_ONLY:
                PLACE += 3;
                TRACE_VALUE("rq=skip", 0, 0)
                return GO_ON;
            case REQUEST_WAIT_START:
            case REQUEST_WAIT_END:
                TRACE_VALUE("rqw=busy", 0, 0)
                return TURN_OVER;
            }
        } else {
            extra = fieldScript->extra_count * 4;
            waitingScriptPlace[entity][level] = SCRIPT_START(entity, script);
            waitingScriptPlace[entity][level] |= SCRIPT_START_HIGH(entity, script) << 8;
            TRACE_VALUE("rq=send", 0, 0)
            switch (way) {
            case REQUEST_ONLY:
            case REQUEST_WAIT_START:
                PLACE += 3;
                return GO_ON;
            case REQUEST_WAIT_END:
                requestAsker[entity][level] = currentEntity;
                script_request_state[entity][level] = REQUEST_RUNS;
                return TURN_OVER;
            }
        }
    } else {
        if (script_request_state[entity][level] == 0) {
            entityScriptNumber[entity][level] = script;
            waitingScriptPlace[entity][entityPriority[entity]] = scriptPlace[entity];
            extra = fieldScript->extra_count * 4;
            scriptPlace[entity] = SCRIPT_START(entity, script);
            scriptPlace[entity] |= SCRIPT_START_HIGH(entity, script) << 8;
            entityPriority[entity] = level;
            if (entityModel[entity] != NOBODY) {
                scriptModels[entityModel[entity]].scripted = 0;
            }
            entityWait[entity] = 0;
            TRACE_VALUE("rq=send", 0, 0)
            switch (way) {
            case REQUEST_ONLY:
            case REQUEST_WAIT_START:
                PLACE += 3;
                return GO_ON;
            case REQUEST_WAIT_END:
                requestAsker[entity][level] = currentEntity;
                script_request_state[entity][level] = REQUEST_RUNS;
                return TURN_OVER;
            }
        } else {
            TRACE_VALUE("rqw=busy*", 0, 0)
        }
    }
    return TURN_OVER;
}

/*
 * @routine field 800C3A20 EndScriptOpcode
 * WHAT IT DOES: Opcode 00, ret: ends the present script.
 * HOW: Marks the script as done for one who waits, then goes on with the next level that has a script waiting. The
 *      lowest level never ends: there the opcode comes again and again.
 * Entry: nothing. Exit: goes on, or the turn is over on the lowest level.
 */
s32 EndScriptOpcode(void)
{
    TRACE_OPCODE("ret", 0)
    if (entityPriority[currentEntity] >= LOWEST) {
        return TURN_OVER;
    }
    if (script_request_state[currentEntity][entityPriority[currentEntity]] == REQUEST_RUNS) {
        script_request_state[currentEntity][entityPriority[currentEntity]] = REQUEST_DONE;
    }
    do {
        entityPriority[currentEntity]++;
        if ((PLACE = waitingScriptPlace[currentEntity][entityPriority[currentEntity]]) != 0) {
            break;
        }
    } while (entityPriority[currentEntity] < LOWEST);
    waitingScriptPlace[currentEntity][entityPriority[currentEntity]] = 0;
    TRACE_VALUE("ret=", entityPriority[currentEntity], 2)
    return GO_ON;
}

/*
 * @routine field 800C3C34 ReturnToScriptOpcode
 * WHAT IT DOES: Opcode 07, retto: ends the present script and goes on with another one at a given level.
 * HOW: The argument is the level in its upper three bits and the script in its lower five. Each level passed on the way
 *      is marked as done, and what waited there is forgotten.
 * Entry: nothing. Exit: goes on.
 */
s32 ReturnToScriptOpcode(void)
{
    s16 extra;
    s16 script;
    u8 level;

    TRACE_OPCODE("retto", 1)
    level = ARGUMENT(1) >> 5;
    script = ARGUMENT(1) & 0x1F;
    while (entityPriority[currentEntity] < level - 1 && entityPriority[currentEntity] < LOWEST) {
        if (script_request_state[currentEntity][entityPriority[currentEntity]] == REQUEST_RUNS) {
            script_request_state[currentEntity][entityPriority[currentEntity]] = REQUEST_DONE;
        }
        entityPriority[currentEntity]++;
        waitingScriptPlace[currentEntity][entityPriority[currentEntity]] = 0;
    }
    entityScriptNumber[currentEntity][level] = script;
    extra = fieldScript->extra_count * 4;
    PLACE = SCRIPT_START(currentEntity, script);
    PLACE |= SCRIPT_START_HIGH(currentEntity, script) << 8;
    entityPriority[currentEntity] = level;
    TRACE_VALUE("ret=", entityPriority[currentEntity], 2)
    return GO_ON;
}
