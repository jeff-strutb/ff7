/* The same code as magic/m_aeroga/wind_streaks.c, with the addresses of m_bacume (tools/clone.py). */
#include "ff7.h"
#define STREAKS 200
typedef struct {
    s16 used;                   /* 00 */
    s16 age;                    /* 02 */
    SVECTOR from;               /* 04 */
    SVECTOR to;                 /* 0C */
} WindStreak;
extern WindStreak vacuum_streaks[STREAKS];

/*
 * @routine m_bacume 801B031C NewVacuumStreak
 * WHAT IT DOES: Finds a place for a new streak.
 * HOW: Takes the first free one of the table and marks it.
 * Entry: nothing. Exit: the streak, or 0 when all are in use.
 */
WindStreak *NewVacuumStreak(void)
{
    s32 i;

    for (i = 0; i < STREAKS; i++) {
        if (!vacuum_streaks[i].used) {
            vacuum_streaks[i].used = 1;
            return &vacuum_streaks[i];
        }
    }
    return 0;
}
