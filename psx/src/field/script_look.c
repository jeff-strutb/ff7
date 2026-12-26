/* Opcodes that turn a model toward another one, at once or step by step. */
#include "ff7.h"
#include "script_opcodes.h"

/* Puts the place of an entity's model into a point, in whole units. */
#define SET_POINT(point, entity) \
    (point)->vx = RECORD_OF(entity).x >> 12, \
    (point)->vy = RECORD_OF(entity).y >> 12, \
    (point)->vz = RECORD_OF(entity).z >> 12

u8 GetFieldDirection(VECTOR *from, VECTOR *to, s32 *distance);
s32 FaceModelOfEntity(s16 entity);
s32 TurnToModelOfEntity(s16 entity);

/*
 * @routine field 800C814C FaceEntityOpcode
 * WHAT IT DOES: Opcode B6, dira: turns the entity's model toward another entity's at once.
 * HOW: The argument is the other entity.
 * Entry: nothing. Exit: the turn is over, or goes on when one of the two has no model.
 */
s32 FaceEntityOpcode(void)
{
    TRACE_OPCODE("dira", 1)
    return FaceModelOfEntity(ARGUMENT(1));
}

/*
 * @routine field 800C81C0 FacePartyMemberOpcode
 * WHAT IT DOES: Opcode 34, pdira: turns the entity's model toward a member of the party at once.
 * HOW: The argument is the member's place in the party. An empty place gives an entity without a model.
 * Entry: nothing. Exit: the turn is over, or goes on when one of the two has no model.
 */
s32 FacePartyMemberOpcode(void)
{
    u8 member;
    u8 entity;

    TRACE_OPCODE("pdira", 1)
    member = fieldParty[ARGUMENT(1)];
    if (member == NOBODY) {
        entity = NOBODY;
    } else {
        entity = characterEntity[member];
    }
    return FaceModelOfEntity(entity);
}

/*
 * @routine field 800C826C FaceModelOfEntity
 * WHAT IT DOES: Turns the running entity's model toward another entity's at once for an opcode.
 * HOW: Two models in one place are taken as one unit apart, for the direction divides by the distance. A turn that
 *      still runs is dropped.
 * Entry: the other entity. Exit: the turn is over, or goes on when one of the two has no model.
 */
s32 FaceModelOfEntity(s16 entity)
{
    VECTOR from, to;
    s32 distance;

    if (MODEL == NOBODY || MODEL_OF(entity) == NOBODY) {
        PLACE += 2;
        return GO_ON;
    }
    SET_POINT(&from, currentEntity);
    SET_POINT(&to, entity);
    if (from.vx == to.vx && from.vy == to.vy) {
        from.vx++;
    }
    MODEL_RECORD.direction = GetFieldDirection(&from, &to, &distance);
    MODEL_RECORD.turnMode = TURN_NONE;
    MODEL_RECORD.turnStep = 0;
    PLACE += 2;
    return TURN_OVER;
}

/*
 * @routine field 800C8514 TurnToEntityOpcode
 * WHAT IT DOES: Opcode AB, tura: turns the entity's model toward another entity's step by step.
 * HOW: The arguments are the other entity, the number of steps and the way round.
 * Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
 */
s32 TurnToEntityOpcode(void)
{
    TRACE_OPCODE("tura", 3)
    return TurnToModelOfEntity(ARGUMENT(1));
}

/*
 * @routine field 800C8588 TurnToPartyMemberOpcode
 * WHAT IT DOES: Opcode 35, ptura: turns the entity's model toward a member of the party step by step.
 * HOW: The arguments are the member's place in the party, the number of steps and the way round. An empty place gives an
 *      entity without a model.
 * Entry: nothing. Exit: goes on when the model has turned, else the turn is over.
 */
s32 TurnToPartyMemberOpcode(void)
{
    u8 member;
    u8 entity;

    TRACE_OPCODE("ptura", 3)
    member = fieldParty[ARGUMENT(1)];
    if (member == NOBODY) {
        entity = NOBODY;
    } else {
        entity = characterEntity[member];
    }
    return TurnToModelOfEntity(entity);
}

/*
 * @routine field 800C8634 TurnToModelOfEntity
 * WHAT IT DOES: Turns the running entity's model toward another entity's step by step for an opcode.
 * HOW: The turn is smooth and the program makes its steps. It is set up in the first turn, or when another number of
 *      steps is asked for. The end lies above 255 or below 0 when the way asked for passes 0: way 0 goes up,
 *      way 1 down, way 2 the shorter way.
 * Entry: the other entity. Exit: goes on when the model has turned or one of the two has none, else the turn is over.
 */
s32 TurnToModelOfEntity(s16 entity)
{
    VECTOR from, to;
    s32 distance;
    s16 way;

    if (MODEL == NOBODY || MODEL_OF(entity) == NOBODY) {
        PLACE += 4;
        return GO_ON;
    }
    if (MODEL_RECORD.turnMode == TURN_DONE) {
        MODEL_RECORD.turnMode = TURN_NONE;
        MODEL_RECORD.turnStep = 0;
        MODEL_RECORD.turnSteps = 0;
        PLACE += 4;
        return GO_ON;
    }
    if (MODEL_RECORD.turnStep == 0 || MODEL_RECORD.turnMode != TURN_SMOOTH || MODEL_RECORD.turnSteps != ARGUMENT(2)) {
        MODEL_RECORD.turnFrom = MODEL_RECORD.direction;
        MODEL_RECORD.turnMode = TURN_SMOOTH;
        MODEL_RECORD.turnSteps = ARGUMENT(2);
        SET_POINT(&from, currentEntity);
        SET_POINT(&to, entity);
        if (from.vx == to.vx && from.vy == to.vy) {
            from.vx++;
        }
        MODEL_RECORD.turnTo = GetFieldDirection(&from, &to, &distance);
        switch (ARGUMENT(3)) {
        case WAY_SHORT:
            way = MODEL_RECORD.turnTo - MODEL_RECORD.turnFrom;
            if (way < 0) {
                way = ~way;
                way++;
            }
            if (way > 128) {
                if (MODEL_RECORD.turnTo > MODEL_RECORD.turnFrom) {
                    MODEL_RECORD.turnTo -= 256;
                } else {
                    MODEL_RECORD.turnTo += 256;
                }
            }
            break;
        case WAY_DOWN:
            if (MODEL_RECORD.turnTo > MODEL_RECORD.direction) {
                MODEL_RECORD.turnTo -= 256;
            }
            break;
        case WAY_UP:
            if (MODEL_RECORD.turnTo < MODEL_RECORD.direction) {
                MODEL_RECORD.turnTo += 256;
            }
            break;
        }
    }
    return TURN_OVER;
}
