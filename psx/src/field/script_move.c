/* Opcodes that let a model walk to a place or to another model, jump and climb. */
#include "ff7.h"
#include "script_opcodes.h"

#define WALK_ANIMATION 1
#define RUN_ANIMATION 2

/* Starts an animation of the running entity's model at its first frame and at the usual speed. */
#define SHOW_ANIMATION(animation) \
    MODEL_RECORD.anim = animation; \
    MODEL_RECORD.animSpeed = 16; \
    MODEL_RECORD.animFrame = 0; \
    number = model_entries[MODEL].model; \
    model = &model_set->models[number]; \
    animations = (Animation *)(model->data + model->animationsAt); \
    MODEL_RECORD.lastFrame = animations[field_models[MODEL].anim].frameCount - 1

s32 WalkToModelOfEntity(u8 entity);

/*
 * @routine field 800C6924 WalkToOpcode
 * WHAT IT DOES: Opcode A8, move: walks the entity's model to a place.
 * HOW: A model whose speed is more than three times the field's scale runs, a slower one walks. The program
 *      moves it; the opcode runs again each turn until it is there.
 * Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
 */
s32 WalkToOpcode(void)
{
    Model *model;
    Animation *animations;
    s32 number;

    TRACE_OPCODE("move", 5)
    if (MODEL == NOBODY) {
        PLACE += 6;
        return GO_ON;
    }
    MODEL_RECORD.moveRange = 0;
    MODEL_RECORD.keepsFacing = 0;
    MODEL_RECORD.goalX = ReadFieldArgumentWord(1, 2) << 12;
    MODEL_RECORD.goalY = ReadFieldArgumentWord(2, 4) << 12;
    if (MODEL_RECORD.moveSpeed > fieldState->scale * 3) {
        if (MODEL_RECORD.anim != RUN_ANIMATION) {
            SHOW_ANIMATION(RUN_ANIMATION);
        }
    } else {
        if (MODEL_RECORD.anim != WALK_ANIMATION) {
            SHOW_ANIMATION(WALK_ANIMATION);
        }
    }
    modelAnimState[MODEL] = ANIMATION_MOVE;
    if (MODEL_RECORD.moveMode == MOVE_WALK) {
        switch (MODEL_RECORD.moveState) {
        case MOVE_GOES_ON:
            return TURN_OVER;
        case MOVE_DONE:
            MODEL_RECORD.moveMode = MOVE_FREE;
            MODEL_RECORD.moveState = MOVE_BEGINS;
            modelAnimState[MODEL] = ANIMATION_FREE;
            PLACE += 6;
            return GO_ON;
        }
    }
    MODEL_RECORD.moveMode = MOVE_WALK;
    MODEL_RECORD.moveState = MOVE_BEGINS;
    return TURN_OVER;
}

/*
 * @routine field 800C6D64 WalkToKeepAnimationOpcode
 * WHAT IT DOES: Opcode AD, fmove: moves the entity's model to a place and leaves its animation as it is.
 * HOW: As opcode A8, but for the animation.
 * Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
 */
s32 WalkToKeepAnimationOpcode(void)
{
    TRACE_OPCODE("fmove", 5)
    if (MODEL == NOBODY) {
        PLACE += 6;
        return GO_ON;
    }
    MODEL_RECORD.moveRange = 0;
    MODEL_RECORD.keepsFacing = 0;
    MODEL_RECORD.goalX = ReadFieldArgumentWord(1, 2) << 12;
    MODEL_RECORD.goalY = ReadFieldArgumentWord(2, 4) << 12;
    if (MODEL_RECORD.moveMode == MOVE_WALK) {
        switch (MODEL_RECORD.moveState) {
        case MOVE_GOES_ON:
            return TURN_OVER;
        case MOVE_DONE:
            MODEL_RECORD.moveMode = MOVE_FREE;
            MODEL_RECORD.moveState = MOVE_BEGINS;
            PLACE += 6;
            return GO_ON;
        }
    }
    MODEL_RECORD.moveMode = MOVE_WALK;
    MODEL_RECORD.moveState = MOVE_BEGINS;
    return TURN_OVER;
}

/*
 * @routine field 800C6FD8 WalkToKeepFacingOpcode
 * WHAT IT DOES: Opcode A9, cmove: moves the entity's model to a place without turning it or changing its animation.
 * HOW: As opcode AD, with the model's facing kept until it is there.
 * Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
 */
s32 WalkToKeepFacingOpcode(void)
{
    TRACE_OPCODE("cmove", 5)
    if (MODEL == NOBODY) {
        PLACE += 6;
        return GO_ON;
    }
    MODEL_RECORD.moveRange = 0;
    MODEL_RECORD.keepsFacing = 1;
    MODEL_RECORD.goalX = ReadFieldArgumentWord(1, 2) << 12;
    MODEL_RECORD.goalY = ReadFieldArgumentWord(2, 4) << 12;
    if (MODEL_RECORD.moveMode == MOVE_WALK) {
        switch (MODEL_RECORD.moveState) {
        case MOVE_GOES_ON:
            return TURN_OVER;
        case MOVE_DONE:
            MODEL_RECORD.keepsFacing = 0;
            MODEL_RECORD.moveMode = MOVE_FREE;
            MODEL_RECORD.moveState = MOVE_BEGINS;
            PLACE += 6;
            return GO_ON;
        }
    }
    MODEL_RECORD.moveMode = MOVE_WALK;
    MODEL_RECORD.moveState = MOVE_BEGINS;
    return TURN_OVER;
}

/*
 * @routine field 800C728C KeepFacingOpcode
 * WHAT IT DOES: Opcode DB, fcfix: says whether the entity's model keeps its facing while it moves.
 * HOW: Notes the argument in the model's record.
 * Entry: nothing. Exit: goes on.
 */
s32 KeepFacingOpcode(void)
{
    TRACE_OPCODE("fcfix", 1)
    if (MODEL != NOBODY) {
        MODEL_RECORD.keepsFacing = ARGUMENT(1);
    }
    PLACE += 2;
    return GO_ON;
}

/*
 * @routine field 800C7354 JumpToOpcode
 * WHAT IT DOES: Opcode C0, jump: lets the entity's model jump to a place.
 * HOW: The arguments are the place, its triangle of the ground and the number of steps. The program moves the model.
 * Entry: nothing. Exit: goes on when the model has landed, else the turn is over.
 */
s32 JumpToOpcode(void)
{
    TRACE_OPCODE("jump", 8)
    if (MODEL == NOBODY) {
        PLACE += 11;
        return GO_ON;
    }
    if (MODEL_RECORD.moveMode == MOVE_JUMP) {
        switch (MODEL_RECORD.moveState) {
        case MOVE_GOES_ON:
            return TURN_OVER;
        case MOVE_DONE:
            MODEL_RECORD.moveMode = MOVE_FREE;
            MODEL_RECORD.moveState = MOVE_BEGINS;
            PLACE += 11;
            return GO_ON;
        }
    }
    MODEL_RECORD.moveMode = MOVE_JUMP;
    MODEL_RECORD.moveState = MOVE_BEGINS;
    MODEL_RECORD.goalX = ReadFieldArgumentWord(1, 3) << 12;
    MODEL_RECORD.goalY = ReadFieldArgumentWord(2, 5) << 12;
    MODEL_RECORD.goalTriangle = ReadFieldArgumentWord(3, 7);
    MODEL_RECORD.moveSteps = ReadFieldArgumentWord(4, 9);
    return TURN_OVER;
}

/*
 * @routine field 800C75F0 ClimbLadderOpcode
 * WHAT IT DOES: Opcode C2, lader: puts the entity's model on a ladder.
 * HOW: The arguments are the place of the other end and its triangle of the ground, the way the buttons work, the
 *      animation, the direction and what the usual speed is divided by. Of the four ways 0 and 1 are for ladders that
 *      go up and down, 2 and 3 for those that go across; the odd ones change the two buttons over. The program
 *      moves the model.
 * Entry: nothing. Exit: goes on when the model has left the ladder, else the turn is over.
 */
s32 ClimbLadderOpcode(void)
{
    Model *model;
    Animation *animations;

    TRACE_OPCODE("lader", 8)
    if (MODEL == NOBODY) {
        PLACE += 15;
        return GO_ON;
    }
    switch (MODEL_RECORD.moveMode) {
    case MOVE_LADDER_UP:
    case MOVE_LADDER_ACROSS:
        switch (MODEL_RECORD.moveState) {
        case MOVE_GOES_ON:
            return TURN_OVER;
        case MOVE_DONE:
            MODEL_RECORD.moveMode = MOVE_FREE;
            MODEL_RECORD.moveState = MOVE_BEGINS;
            PLACE += 15;
            return GO_ON;
        }
    }
    switch (ARGUMENT(11)) {
    case 0:
        MODEL_RECORD.moveMode = MOVE_LADDER_UP;
        MODEL_RECORD.moveRange = 0;
        break;
    case 1:
        MODEL_RECORD.moveMode = MOVE_LADDER_UP;
        MODEL_RECORD.moveRange = 1;
        break;
    case 2:
        MODEL_RECORD.moveMode = MOVE_LADDER_ACROSS;
        MODEL_RECORD.moveRange = 0;
        break;
    case 3:
        MODEL_RECORD.moveMode = MOVE_LADDER_ACROSS;
        MODEL_RECORD.moveRange = 1;
        break;
    }
    MODEL_RECORD.moveState = MOVE_BEGINS;
    MODEL_RECORD.goalX = ReadFieldArgumentWord(1, 3) << 12;
    MODEL_RECORD.goalY = ReadFieldArgumentWord(2, 5) << 12;
    MODEL_RECORD.goalZ = ReadFieldArgumentWord(3, 7) << 12;
    MODEL_RECORD.goalTriangle = ReadFieldArgumentWord(4, 9);
    MODEL_RECORD.anim = ARGUMENT(12);
    MODEL_RECORD.animSpeed = modelAnimSpeed[MODEL] / ARGUMENT(14);
    MODEL_RECORD.animFrame = 0;
    model = &model_set->models[model_entries[MODEL].model];
    animations = (Animation *)(model->data + model->animationsAt);
    MODEL_RECORD.lastFrame = animations[field_models[MODEL].anim].frameCount - 1;
    modelAnimState[MODEL] = ANIMATION_FREE;
    MODEL_RECORD.direction = ARGUMENT(13);
    return TURN_OVER;
}

/*
 * @routine field 800C7C3C WalkToPartyMemberOpcode
 * WHAT IT DOES: Opcode 2A, pmova: walks the entity's model to a member of the party.
 * HOW: The argument is the member's place in the party. An empty place gives an entity without a model.
 * Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
 */
s32 WalkToPartyMemberOpcode(void)
{
    u8 member;
    u8 entity;

    TRACE_OPCODE("pmova", 1)
    member = fieldParty[ARGUMENT(1)];
    if (member == NOBODY) {
        entity = NOBODY;
    } else {
        entity = characterEntity[member];
    }
    return WalkToModelOfEntity(entity);
}

/*
 * @routine field 800C7CE8 WalkToEntityOpcode
 * WHAT IT DOES: Opcode AA, mova: walks the entity's model to another entity's.
 * HOW: The argument is the other entity.
 * Entry: nothing. Exit: goes on when the model has arrived, else the turn is over.
 */
s32 WalkToEntityOpcode(void)
{
    TRACE_OPCODE("mova", 1)
    return WalkToModelOfEntity(ARGUMENT(1));
}

/*
 * @routine field 800C7D5C WalkToModelOfEntity
 * WHAT IT DOES: Walks the running entity's model to another entity's for an opcode.
 * HOW: The goal is where the other one stands in this turn. The walk ends as far off as the other's solid radius says.
 *      The animation, walk or run, is chosen by the speed once the model is on its way.
 * Entry: the other entity. Exit: goes on when the model has arrived or one of the two has none, else the turn is over.
 */
s32 WalkToModelOfEntity(u8 entity)
{
    Model *model;
    Animation *animations;
    s32 number;

    if (MODEL == NOBODY || MODEL_OF(entity) == NOBODY) {
        PLACE += 2;
        return GO_ON;
    }
    MODEL_RECORD.moveRange = RECORD_OF(entity).solidRadius;
    MODEL_RECORD.keepsFacing = 0;
    MODEL_RECORD.goalX = RECORD_OF(entity).x;
    MODEL_RECORD.goalY = RECORD_OF(entity).y;
    if (MODEL_RECORD.moveMode == MOVE_WALK) {
        switch (MODEL_RECORD.moveState) {
        case MOVE_GOES_ON:
            if (MODEL_RECORD.moveSpeed > fieldState->scale * 3) {
                if (MODEL_RECORD.anim != RUN_ANIMATION) {
                    SHOW_ANIMATION(RUN_ANIMATION);
                }
            } else {
                if (MODEL_RECORD.anim != WALK_ANIMATION) {
                    SHOW_ANIMATION(WALK_ANIMATION);
                }
            }
            modelAnimState[MODEL] = ANIMATION_MOVE;
            return TURN_OVER;
        case MOVE_DONE:
            MODEL_RECORD.moveMode = MOVE_FREE;
            modelAnimState[MODEL] = ANIMATION_FREE;
            PLACE += 2;
            return GO_ON;
        }
    }
    MODEL_RECORD.moveMode = MOVE_WALK;
    MODEL_RECORD.moveState = MOVE_BEGINS;
    return TURN_OVER;
}
