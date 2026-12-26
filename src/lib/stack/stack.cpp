#include "game.h"

/* WHAT IT DOES: Frees a stack of pointers.
 * HOW: Frees the values, then the record.
 * Entry: the stack; 0 is allowed.
 * Exit: nothing. */
/* @implements 0x0069E230 ff7 FreePointerStack */
void FreePointerStack(PointerStack *stackArg)
{
    if (stackArg) {
        FreeMemory((int)stackArg->items, "C:\\lib\\src\\stack\\stack.cpp", 12);
        FreeMemory((int)stackArg, "C:\\lib\\src\\stack\\stack.cpp", 13);
    }
}

/* WHAT IT DOES: Makes a stack for a number of pointers.
 * HOW: Takes the record and cleared room for the values.
 * Entry: number of values.
 * Exit: returns the empty stack, or 0. */
/* @implements 0x0069E264 ff7 MakePointerStack */
PointerStack *MakePointerStack(int valueTotal)
{
    PointerStack *record;

    record = (PointerStack *)AllocateClearedMemory(1, 12, "C:\\lib\\src\\stack\\stack.cpp", 21);
    if (record) {
        record->capacity = valueTotal;
        record->usedCount = 0;
        record->items = (int *)AllocateClearedMemory(valueTotal, 4, "C:\\lib\\src\\stack\\stack.cpp", 26);
        if (!record->items) {
            FreePointerStack(record);
            record = 0;
        }
    }
    return record;
}

/* WHAT IT DOES: Puts a value on a stack.
 * HOW: Stores it in the next slot; a full stack only writes an error to the log. Nothing in the
 *      program calls it.
 * Entry: the value, the stack.
 * Exit: nothing. */
/* @implements 0x0069E2D4 ff7 PushPointerStack */
void PushPointerStack(int value, PointerStack *stack)
{
    if (stack && stack->capacity) {
        if (stack->usedCount < stack->capacity) {
            stack->items[stack->usedCount] = value;
            stack->usedCount++;
        } else {
            LogText("ERROR: STACK OVERFLOW \n");
        }
    }
}

/* WHAT IT DOES: Moves a stack up by one and leaves the value that is there.
 * HOW: Raises the count, so that the slot's old value, room for a matrix for instance, is on
 *      top. A full stack only writes an error to the log.
 * Entry: the stack.
 * Exit: nothing. */
/* @implements 0x0069E324 ff7 PushStackSlot */
void PushStackSlot(PointerStack *stack)
{
    if (stack && stack->capacity) {
        if (stack->usedCount < stack->capacity) {
            stack->usedCount++;
        } else {
            LogText("ERROR: STACK OVERFLOW \n");
        }
    }
}

/* WHAT IT DOES: Takes the top value off a stack.
 * HOW: Lowers the count; the value stays in its slot. An empty stack writes an error to the
 *      log.
 * Entry: the stack.
 * Exit: returns the value, or 0. */
/* @implements 0x0069E362 ff7 PopPointerStack */
int PopPointerStack(PointerStack *stack)
{
    int topValue;

    topValue = 0;
    if (stack) {
        if (stack->usedCount > 0) {
            stack->usedCount--;
            topValue = stack->items[stack->usedCount];
        } else {
            LogText("ERROR: STACK UNDERFLOW \n");
        }
    }
    return topValue;
}

/* WHAT IT DOES: Returns the top value of a stack without taking it.
 * HOW: Reads the slot below the count.
 * Entry: the stack.
 * Exit: returns the value, or 0 when the stack is empty. */
/* @implements 0x0069E3B3 ff7 PeekPointerStack */
Matrix4 *PeekPointerStack(PointerStack *stack)
{
    Matrix4 *topValue;

    topValue = 0;
    if (stack && stack->usedCount > 0) {
        topValue = (Matrix4 *)stack->items[stack->usedCount - 1];
    }
    return topValue;
}
