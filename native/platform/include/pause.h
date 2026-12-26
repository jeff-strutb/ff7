/* pause.h: the pause menu (native/PAUSE.md), as the rest of the platform sees it. The game's thread only. */
#ifndef FF7_PAUSE_H
#define FF7_PAUSE_H
#ifdef __cplusplus
extern "C" {
#endif

/* The menu is wanted: it opens at the top of the game's next round (ff7_PeekMessageA), where nothing of the
 * game is half done; or, when no round comes within a third of a second, while a picture is shown. */
void pause_ask(void);
int  pause_is_open(void);
/* 1: it was opened at the top of a round, where a quick save is whole */
int  pause_in_round(void);
/* 1 on the title and before it: there is no game to hold */
int  pause_on_title(void);

/* the two places it opens from: each runs the whole menu, and returns when it is shut */
void pause_round(void);                          /* os/input.cpp, the top of a round */
void pause_shown(void);                          /* gfx/frame.c, after a frame's events */

#ifdef __cplusplus
}
#endif
#endif
