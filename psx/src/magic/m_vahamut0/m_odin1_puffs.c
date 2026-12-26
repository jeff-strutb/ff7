/* The same code as magic/m_odin1/puffs.c, with the addresses of m_vahamut0 (tools/clone.py). */
#include "ff7.h"
#define PUFFS 500
typedef struct {
    s16 state;                  /* 00: -1 ends it; for a puff of the whirl the frame of the whirl it began in */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
} LancePuff;
typedef void (*LancePuffRoutine)(LancePuff *puff);
extern LancePuffRoutine spark_routines[PUFFS];
extern void ClearBahamutZeroSparks(void);

/*
 * @routine m_vahamut0 801B24A4 ClearBahamutZeroSparks
 * WHAT IT DOES: Empties the list of sparks.
 * HOW: A place is free when it has no routine.
 * Entry: nothing. Exit: nothing.
 */
void ClearBahamutZeroSparks(void)
{
    s32 i;

    for (i = 0; i < PUFFS; i++) {
        spark_routines[i] = 0;
    }
}
