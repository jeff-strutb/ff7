/* The same code as magic/m_odin1/puffs.c, with the addresses of m_siva (tools/clone.py). */
#include "ff7.h"
#define PUFFS 500
typedef struct {
    s16 state;                  /* 00: -1 ends it; for a puff of the whirl the frame of the whirl it began in */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
} LancePuff;
typedef void (*LancePuffRoutine)(LancePuff *puff);
extern LancePuffRoutine shiva_glitter_routines[PUFFS];
extern void ClearShivaGlitters(void);

/*
 * @routine m_siva 801B25C4 ClearShivaGlitters
 * WHAT IT DOES: Empties the list of glitter.
 * HOW: A place is free when it has no routine.
 * Entry: nothing. Exit: nothing.
 */
void ClearShivaGlitters(void)
{
    s32 i;

    for (i = 0; i < PUFFS; i++) {
        shiva_glitter_routines[i] = 0;
    }
}
