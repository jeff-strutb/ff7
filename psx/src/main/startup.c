/* What runs before the game itself. The original's second routine was not made from C: Sony's
 * library brings it. It is written here in C so that it can be read. */
#include "ff7.h"

extern u32 cleared_memory[];
extern u32 stack_size;
extern u32 ram_size;
extern u32 cleared_memory_end[];
extern void InitHeap(u32 *heap, u32 size);
extern void RunMainMode(void);

/*
 * @routine main 800110B8 StartNothing
 * WHAT IT DOES: Nothing. The compiler calls it at the start of the main routine.
 * HOW: An empty routine.
 * Entry: nothing. Exit: nothing.
 */
void StartNothing(void)
{
}

/*
 * @routine main 800110C0 ProgramStart
 * WHAT IT DOES: Starts the program: the console's own program jumps here.
 * HOW: Clears the memory after the program's data, puts the stack at the end of the 2 MB, gives what
 *      lies between the program and the stack to the library as free memory, and calls the main
 *      routine. The original also sets $gp, $sp and $fp, which C cannot say.
 * Entry: nothing. Exit: never.
 */
void ProgramStart(void)
{
    u32 *p;
    u32 free;

    for (p = cleared_memory; p < cleared_memory_end; p++) {
        *p = 0;
    }
    free = ((u32)cleared_memory_end << 3) >> 3;
    InitHeap((u32 *)(free | 0x80000000) + 1, ram_size - stack_size - free);
    RunMainMode();
}
