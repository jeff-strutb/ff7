/* What runs before the game itself. The original's second routine was not made from C: Sony's
 * library brings it. It is written here in C so that it can be read. */
#include "ff7.h"

extern u32 cleared_memory[];
extern u32 stack_size;
extern u32 ram_size;
extern u32 cleared_memory_end[];
extern s32 swirl_copy_area;                     /* the first of the small data, where $gp points */
extern void InitHeap(u32 *heap, u32 size);
extern void RunMainMode(void);

#define SET_STACK(top) __asm__ volatile("move $29,%0;move $30,$29" : : "r"(top))
#define SET_SMALL_DATA(start) __asm__ volatile("move $28,%0" : : "r"(start))
#define KEEP_RETURN(to) __asm__ volatile("sw $31,0(%0)" : : "r"(to) : "memory")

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
 * @behaves main 800110C0 ProgramStart
 * WHAT IT DOES: Starts the program: the console's own program jumps here.
 * HOW: Clears the memory after the program's data, puts the stack at the end of the 2 MB, gives what
 *      lies between the program and the stack to the library as free memory, and calls the main
 *      routine. The original is assembly. That it sets $gp, $sp and $fp, keeps where it came from in the
 *      first cleared word and stops the console at the end, C can only say with the instructions.
 * Entry: nothing. Exit: never.
 */
void ProgramStart(void)
{
    u32 *p;
    u32 top;
    u32 free;

    for (p = cleared_memory; p < cleared_memory_end; p++) {
        *p = 0;
    }
    top = ram_size;
    SET_STACK(top | 0x80000000);
    free = ((u32)cleared_memory_end << 3) >> 3;
    KEEP_RETURN(cleared_memory);
    SET_SMALL_DATA(&swirl_copy_area);
    InitHeap((u32 *)(free | 0x80000000) + 1, top - stack_size - free);
    RunMainMode();
    __asm__ volatile("break 0,1");
}
