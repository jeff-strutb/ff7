/* actions.h: the game's sixteen buttons, and the one way to press them.
 *
 * The bits are the game's own (src/main/pad.cpp). Whatever the player holds, a key, a controller's button
 * or a place on the glass, becomes these bits and goes to pad_press; the game reads the sum of them all. */
#ifndef FF7_ACTIONS_H
#define FF7_ACTIONS_H
#ifdef __cplusplus
extern "C" {
#endif

enum {
    ACT_CAMERA    = 0x0001,                      /* the PlayStation's L2 */
    ACT_TARGET    = 0x0002,                      /* R2 */
    ACT_PAGE_UP   = 0x0004,                      /* L1 */
    ACT_PAGE_DOWN = 0x0008,                      /* R1 */
    ACT_MENU      = 0x0010,                      /* triangle */
    ACT_OK        = 0x0020,                      /* circle in Japan, cross elsewhere */
    ACT_CANCEL    = 0x0040,
    ACT_SWITCH    = 0x0080,                      /* square */
    ACT_ASSIST    = 0x0100,                      /* select */
    ACT_START     = 0x0800,
    ACT_UP        = 0x1000,
    ACT_RIGHT     = 0x2000,
    ACT_DOWN      = 0x4000,
    ACT_LEFT      = 0x8000
};

/* who presses: each source has its own bits, so that one letting go does not let go for another */
enum { BY_KEYS, BY_CONTROLLERS, BY_TOUCH, BY_SOURCES };

/* What the source holds now, all of it: it stays so until the source says something else (0: nothing).
 * A press that is over before the game has looked is seen by it all the same, once.
 * The game's thread only, as from ff7_event. While the pause menu is open nothing is pressed. */
void pad_press(int source, unsigned actions);

#ifdef __cplusplus
}
#endif
#endif
