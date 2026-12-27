/* swirl_feed.h: the swirl before a battle as the PlayStation draws it (gfx/swirl_feed.cpp). Each picture is made of
 * the one before it, turned, larger and laid over itself, so it runs together; at every fifth step it is added
 * and the whole grows brighter, until it is white or the end darkens it. */
#ifndef FF7_SWIRL_FEED_H
#define FF7_SWIRL_FEED_H
void BeginSwirlFeed(void);
/* half a step: the swirl's own numbers, and whether the step is a bright one */
void DrawSwirlFeed(int turn, int size, int brightness, int isBright);
void EndSwirlFeed(void);
void KeepSwirlFeed(void);                        /* before a quick save */
#endif
