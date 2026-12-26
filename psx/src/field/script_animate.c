/* Opcodes that play a part of an animation, wait for an animation and stop one. */
#include "ff7.h"
#include "script_opcodes.h"

#define OPCODE_ANIMATION_ONCE_HELD 0xAF
#define OPCODE_PART_ONCE 0xB0
#define OPCODE_PART_ONCE_HELD 0xB1

void StartScriptAnimation(void);

/*
 * @routine field 800C5E80 PlayAnimationHoldOpcode
 * WHAT IT DOES: Opcodes AF and BA, anim!: plays an animation once and leaves the model in its last frame.
 * HOW: Opcode BA waits for the end, AF does not. An entity without a model skips it.
 * Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
 */
s32 PlayAnimationHoldOpcode(void)
{
    TRACE_OPCODE("anim!", 2)
    if (MODEL == NOBODY) {
        PLACE += 3;
        return GO_ON;
    }
    switch (modelAnimState[MODEL]) {
    case ANIMATION_FREE:
    case ANIMATION_MOVE:
    case ANIMATION_HELD:
        StartScriptAnimation();
        if (currentOpcode == OPCODE_ANIMATION_ONCE_HELD) {
            modelAnimState[MODEL] = ANIMATION_ONCE_HELD;
            PLACE += 3;
            return GO_ON;
        }
        modelAnimState[MODEL] = ANIMATION_WAITED;
        break;
    case ANIMATION_DONE:
        modelAnimState[MODEL] = ANIMATION_HELD;
        PLACE += 3;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800C5FF4 PlayAnimationPartOpcode
 * WHAT IT DOES: Opcodes B0 and BB, canim: plays a part of an animation once.
 * HOW: The arguments are the animation, its first and last frame and what the usual speed is divided by. Both frames
 *      are divided by that too. The end is never past the last frame the model's file has. Opcode BB waits for the
 *      end, B0 does not.
 * Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
 */
s32 PlayAnimationPartOpcode(void)
{
    Animation *animations;
    s16 divisor;
    s16 end;
    s16 last;

    TRACE_OPCODE("canim", 4)
    if (MODEL == NOBODY) {
        PLACE += 5;
        return GO_ON;
    }
    switch (modelAnimState[MODEL]) {
    case ANIMATION_FREE:
    case ANIMATION_MOVE:
    case ANIMATION_HELD:
        divisor = ARGUMENT(4);
        MODEL_RECORD.anim = ARGUMENT(1);
        MODEL_RECORD.animSpeed = modelAnimSpeed[MODEL] / divisor;
        MODEL_RECORD.animFrame = ARGUMENT(2) / divisor * 16;
        animations = ANIMATIONS_OF(currentEntity);
        last = animations[field_models[MODEL].anim].frameCount - 1;
        end = ARGUMENT(3) / divisor;
        if (end > last) {
            MODEL_RECORD.lastFrame = last;
        } else {
            MODEL_RECORD.lastFrame = end;
        }
        if (currentOpcode == OPCODE_PART_ONCE) {
            modelAnimState[MODEL] = ANIMATION_ONCE;
            PLACE += 5;
            return GO_ON;
        }
        modelAnimState[MODEL] = ANIMATION_WAITED;
        break;
    case ANIMATION_DONE:
        modelAnimState[MODEL] = ANIMATION_FREE;
        PLACE += 5;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800C63CC PlayAnimationPartHoldOpcode
 * WHAT IT DOES: Opcodes B1 and BC, canm!: plays a part of an animation once and leaves the model in its last frame.
 * HOW: The arguments are the animation, its first and last frame and what the usual speed is divided by. Here only the
 *      last frame is divided by that too. The end is never past the last frame the model's file has. Opcode BC waits
 *      for the end, B1 does not.
 * Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
 */
s32 PlayAnimationPartHoldOpcode(void)
{
    Animation *animations;
    s16 divisor;
    s16 end;
    s16 last;

    TRACE_OPCODE("canm!", 4)
    if (MODEL == NOBODY) {
        PLACE += 5;
        return GO_ON;
    }
    switch (modelAnimState[MODEL]) {
    case ANIMATION_FREE:
    case ANIMATION_MOVE:
    case ANIMATION_HELD:
        divisor = ARGUMENT(4);
        MODEL_RECORD.anim = ARGUMENT(1);
        MODEL_RECORD.animSpeed = modelAnimSpeed[MODEL] / divisor;
        MODEL_RECORD.animFrame = ARGUMENT(2) * 16;
        animations = ANIMATIONS_OF(currentEntity);
        last = animations[field_models[MODEL].anim].frameCount - 1;
        end = ARGUMENT(3) / divisor;
        if (end > last) {
            MODEL_RECORD.lastFrame = last;
        } else {
            MODEL_RECORD.lastFrame = end;
        }
        if (currentOpcode == OPCODE_PART_ONCE_HELD) {
            modelAnimState[MODEL] = ANIMATION_ONCE_HELD;
            PLACE += 5;
            return GO_ON;
        }
        modelAnimState[MODEL] = ANIMATION_WAITED;
        break;
    case ANIMATION_DONE:
        modelAnimState[MODEL] = ANIMATION_HELD;
        PLACE += 5;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800C6748 WaitForAnimationOpcode
 * WHAT IT DOES: Opcode AC, animw: waits until the animation of the entity's model has played.
 * HOW: The turn is over as long as it plays once. A model whose animation is done is set free.
 * Entry: nothing. Exit: goes on, or the turn is over while the animation plays.
 */
s32 WaitForAnimationOpcode(void)
{
    TRACE_OPCODE("animw", 0)
    if (MODEL == NOBODY) {
        PLACE++;
        return GO_ON;
    }
    switch (modelAnimState[MODEL]) {
    case ANIMATION_WAITED:
    case ANIMATION_ONCE:
    case ANIMATION_ONCE_HELD:
        break;
    case ANIMATION_DONE:
        modelAnimState[MODEL] = ANIMATION_FREE;
    default:
        PLACE++;
        return GO_ON;
    }
    return TURN_OVER;
}

/*
 * @routine field 800C684C StopAnimationOpcode
 * WHAT IT DOES: Opcode DD, animb: stops the animation of the entity's model where it is.
 * HOW: The frame it shows becomes its last one, and the model is held on it.
 * Entry: nothing. Exit: goes on.
 */
s32 StopAnimationOpcode(void)
{
    TRACE_OPCODE("animb", 0)
    if (MODEL != NOBODY) {
        MODEL_RECORD.lastFrame = MODEL_RECORD.animFrame >> 4;
        modelAnimState[MODEL] = ANIMATION_HELD;
    }
    PLACE++;
    return GO_ON;
}
