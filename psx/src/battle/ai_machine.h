/* The machine that runs the battle scripts. */
#ifndef AI_MACHINE_H
#define AI_MACHINE_H

#define ALL_ACTORS 0x3FF
#define STACK_SIZE 512

/* Types of a value: the high half says what it is, the low half how large. */
#define TYPE_ADDRESS 0x10
#define TYPE_EACH 0x20
#define SIZE_WORD 2

/* What sort of operand it was. */
#define ONE_VALUE 0
#define ADDRESS 1
#define EACH_VALUE 2

/* It lies in the memory of the current attack. An operand has a value for each of the ten actors. */
typedef struct {
    s32 actor;                          /* 0x00 */
    s32 at;                             /* 0x04  the script's next byte */
    s32 top;                            /* 0x08  the stack grows down */
    s32 opcode;                         /* 0x0C */
    s32 size;                           /* 0x10  low half of the opcode */
    s32 group;                          /* 0x14  high half of the opcode */
    s32 kinds[2];                       /* 0x18  of the left and the right operand */
    s32 sizes[2];                       /* 0x20 */
    u16 masks[2];                       /* 0x28  the actors that have a value */
    u32 values[2][UNITS];               /* 0x2C */
    u8 stack[STACK_SIZE];               /* 0x7C */
} AiMachine;

#define LEFT 0
#define RIGHT 1

extern AiMachine *aiMachine;
extern u8 *aiScript;

extern u16 ReadAiScriptWord(void);
extern s32 FindAiVariableBlock(s32 actor, s32 address, s32 **block);
extern void WriteAiVariable(s32 actor, s32 size, s32 address, s32 value);
extern u32 ReadAiVariable(s32 actor, s32 size, s32 address);
extern void PushAiValue(s32 size, u32 value);
extern void PushAiOperand(s32 type);
extern s32 PopAiValue(s32 size);
extern s32 PopAiOperand(s32 place);
extern s32 PeekAiOperand(s32 place);
extern u32 CalculateAiValue(s32 left, s32 right);
extern s32 CompareAiValues(s32 left, s32 right);
extern s32 IsAiOperandTrue(s32 place);
extern s32 SpreadAiOperand(s32 place);

#endif
