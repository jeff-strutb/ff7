/* quick.h: the quick save. One, beside the game's own saves: everything the game has in memory, so that it
 * goes on from the very frame. The game's thread only, between two frames of the display (the pause menu). */
#ifndef FF7_QUICK_H
#define FF7_QUICK_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct quick_member {
    int id;                                      /* 0 Cloud .. 8 Cid, 9 young Cloud, 10 Sephiroth; -1: nobody */
    uint8_t name[12];                            /* in the game's letters, ends with 0xFF */
    int level, hp, hp_most, mp, mp_most;
} quick_member;

typedef struct quick_info {
    quick_member party[3];
    uint8_t place[32];                           /* the last place with a name, in the game's letters */
    uint32_t gil, seconds;                       /* the money, the time played */
    int number;                                  /* counts the quick saves */
    int japanese;                                /* the language of the names */
} quick_info;

/* 0: there is none; 1: it can be loaded; -1: another build of the program made it, so it cannot */
int quick_there(void);
int quick_get(quick_info *q);                    /* what it holds; 0: there is none */
/* 0 on the title and before a game has begun, and where the menu did not open at the top of a round */
int quick_can_save(void);
int quick_save(void);                            /* 1: saved; 0: it could not be written */
/* 1: the game goes on from the quick save, from the next round of its main loop on: close the menu.
 * 0: it could not be loaded, and nothing has changed */
int quick_load(void);

#ifdef __cplusplus
}
#endif
#endif
