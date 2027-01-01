/* sharp.h: a film's picture drawn anew at four times its size. For movie/ only. */
#ifndef FF7_MOV_SHARP_H
#define FF7_MOV_SHARP_H
#include <stdint.h>

enum { SHARP_TIMES = 4 };
typedef struct sharp sharp;

/* For the film of this name, whose pictures are w x h, so many a second. 0: there are no numbers for it, or no memory */
sharp *sharp_new(const char *film, int w, int h, int rate);
void   sharp_free(sharp *s);
#ifdef FF7_FILM_COMPUTE
/* Before the first movie: the best of the nets that this machine keeps up with (film_gpu.h: 0 none, 1 the light one, 2
 * the full one), which then draws every film until another is selected. */
void sharp_calibrate(const char *opening, const char *ending);
int sharp_select(int quality);                   /* 0: it cannot be had here */
int sharp_quality(void);                         /* -1: none was selected yet */
/* How long the full net takes for a picture of 320 x 224, in ms; 0: it is not known. The two wide films of the ending and
 * the few films that show 30 pictures a second get the light net where that is too long. sharp_calibrate finds it out;
 * the next launches are told. */
int  sharp_pace(void);
void sharp_set_pace(int ms);
/* the player's choice in the pause menu (movie_seam.cpp): 1, films are drawn anew, or 0. It is kept */
void film_restore(int on);
void sharp_shutdown(void);
/* the graphics device gave up during the film: the small net draws on, and may be too slow */
int sharp_failed(const sharp *s);
#endif
/* a picture as mdec_picture made it, and how coarse the disc says it was rounded. No rgba: it is not there */
typedef struct sharp_seen { const uint8_t *rgba; int scale; } sharp_seen;
/* how many pictures before and behind it a picture is drawn from: 0, or up to SHARP_AHEAD */
enum { SHARP_AHEAD = 2 };
int    sharp_ahead(const sharp *s);
/* The picture near[0] to RGBA8 of SHARP_TIMES the width and height, from it and those round it, near[-sharp_ahead]
 * to near[sharp_ahead]. id counts the pictures shown, so that what was drawn last can be told, and what was given
 * before is not looked at again. Its number on the disc, from 1, says which table is for it. Other threads do most of
 * it; it is done when this returns. */
void   sharp_picture(sharp *s, const sharp_seen *near, int64_t id, int number, uint8_t *out);
#endif
