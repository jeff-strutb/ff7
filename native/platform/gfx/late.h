/* late.h: when the player's buttons are to be read for the next picture (late.c). All times are nanoseconds. */
#ifndef FF7_LATE_H
#define FF7_LATE_H
#include <stdint.h>
/* The display can take another picture now. interval: how long each is shown. shown: when the last one that is known
 * of was seen, and age: how long after its buttons were read that was; both 0 when nothing new is known.
 * Returns when to read them. */
uint64_t late_look(uint64_t now, uint64_t interval, uint64_t shown, uint64_t age);
void     late_given(uint64_t looked, uint64_t now);        /* they were read then, and now the picture was given away */
#endif
