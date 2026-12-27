/* typing.h: a name typed on a keyboard (platform/text/typing.cpp): a real one on any machine, or the phone's own.
 *
 * The naming screen is the one place in the game where the player writes. While it is open the keys are letters. */
#ifndef FF7_TYPING_H
#define FF7_TYPING_H
#ifdef __cplusplus
extern "C" {
#endif

/* a character (Unicode) the player has typed, 8 to take one away, 9 for the next page, 13 for the end */
void typing_character(int ch);
/* the naming screen shows itself anew: nothing waits, and Return ends the name until the hand is moved */
void typing_begin(void);
/* the naming screen: what was typed goes into the name; 1 when that was the end of it */
int  typing_step(void);
/* 1 while a Return that goes down now is the end of the name, and not the letter under the hand */
int  typing_return_ends(void);
/* the Latin letters that are not a kana yet, in the game's letters */
const unsigned char *typing_waiting(void);

#ifdef __cplusplus
}
#endif
#endif
