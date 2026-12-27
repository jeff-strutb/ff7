/* art.h: the game's menu pictures, drawn over the picture of the display: windows, letters, numbers, the hand
 * and the portraits, read from the player's menu\menu_us.lgp and kept apart from the game's own.
 *
 * Places are in the game's 640 x 480 space, laid as large as it fits into what is safe of the window; art_w
 * and art_h say how much of that space there is, from 0, 0 on: 640 x 480 or more to one side. */
#ifndef FF7_PAUSE_ART_H
#define FF7_PAUSE_ART_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

extern float art_w, art_h;
extern float art_finger;                         /* the least height of a line for a finger, 0 where there is no glass */

typedef struct box { float x, y, w, h; } box;

/* the letters' colours, by the game's numbers */
enum { INK_GREY, INK_BLUE, INK_RED, INK_PURPLE, INK_GREEN, INK_CYAN, INK_YELLOW, INK_WHITE };

int  art_open(void);                             /* reads the pictures; 0: they are not there */
void art_measure(int w, int h);                  /* the window's pixels, before anything is placed */
void art_place(float px, float py, float *x, float *y);      /* a place of the window in that space */
void art_begin(const uint32_t window[4]);
void art_end(void);

void  art_window(box b);                         /* the frame and the ground in the player's colours */
/* English words are drawn as language_say has them when the player wants Japanese. Returns where it ends. */
float art_text(float x, float y, const char *text, int ink);
float art_letters(float x, float y, const uint8_t *text, int most, int japanese, int ink);       /* in the game's letters, to 0xFF */
float art_width(const char *text);
void  art_number(float x, float y, unsigned n, int places, int zeros, int ink);  /* 12 to a place */
enum { SIGN_LV, SIGN_HP, SIGN_MP };
void  art_sign(float x, float y, int sign);
void  art_slash(float x, float y);
void  art_colon(float x, float y);
void  art_hand(float x, float y);
void  art_portrait(float x, float y, int who);   /* 80 x 96 */
void  art_slider(box b, float part);
void  art_disc(float x, float y, float r, int full, int held);           /* a ring for the thumb, or what it moves */
void  art_pause(box b, int held);                /* two bars */
/* for the pictures on the controls (touch/signs.c) */
enum { ART_WIN_A = 2, ART_WIN_B, ART_WIN_C, ART_WIN_D, ART_SLOTS = 17, ART_CHOCOBO, ART_RADAR };
int   art_pixels(int file, int palette, int x, int y, int w, int h, uint8_t *rgba, int stride);     /* 0: it is not there */
void  art_image(uint32_t texture, float x, float y, float w, float h, float u, float v, int faint);
void  art_opacity(float seen);                  /* 1 whole, 0 nothing: all that is drawn until the next call */
void  art_face(float x, float y, float w, float h, int who);             /* as much of a portrait as goes in */
void  art_window_held(box b, int held);          /* brighter under a finger */
void  art_shade(float x, float y, float w, float h);                     /* darker, for letters on a picture */
int   art_glass(void);                           /* 1: the machine is worked by touch */
#ifdef __cplusplus
}
#endif
#endif
