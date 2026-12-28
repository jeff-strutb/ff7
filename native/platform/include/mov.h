/* mov.h: the game's films, played from the PlayStation disc's own sectors.
 *
 * tools/psxmovies.py copies them from the player's discs as they are, 2352 bytes a sector. Nothing is
 * converted: movie/str.c takes the sectors apart, movie/mdec.c unpacks and draws a picture as the
 * console's picture chip did, movie/xa.c decodes the sound as its drive did.
 *
 * A film from the disc goes at the disc's own pace, 150 sectors a second, whatever pictures it holds:
 * most are 15 a second, some a little quicker. As on the console a picture shows when the one after
 * it has come in. Only the first does so at once, where the console showed the field a while longer, and
 * the next few come a little early, so that the first does not stand still for that while. A few short films lie in memory as a whole, without sound; they have a rate.
 *
 * A thread stays a few pictures ahead. The sound goes to snd_stream_* as 44,100 stereo frames a
 * second, and the pictures follow what has been heard of it; a film without sound follows the host's
 * clock. How loud it is, is the sound driver's (commands 200 to 202).
 *
 * Field scripts and the field's camera wait on the number of the picture, so the picture changes
 * only in mov_advance: mov_frame, mov_picture and mov_camera all speak of the same one. */
#ifndef FF7_MOV_H
#define FF7_MOV_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct mov mov;

enum { MOV_FROM_DISC, MOV_ENDLESS = 2, MOV_ONCE = 3 };      /* the numbers of the disc's own table */

/* what the disc's table of films says of one */
typedef struct mov_setup {
    int kind;                                    /* MOV_*; the last two lie in memory */
    int frames;                                  /* the table's count: at this picture a film is over */
    int w, h, rate;                              /* in memory only: its size, and pictures a second */
    int left, right;                             /* how loud the drive plays each side, 128 as it is */
} mov_setup;

/* The film's file of raw sectors. 0: not there, or not a film. The film's thread makes the first picture; mov_start
 * waits for it, and mov_ready says whether it is there. */
mov  *mov_open(const char *path, const mov_setup *how);
/* the same, with picture number at, counted from 0, as the first to show: for a quick save */
mov  *mov_open_at(const char *path, const mov_setup *how, int64_t at);
int64_t mov_at(const mov *m);                    /* the picture shown, counted from 0 */
void  mov_finish(mov *m);                        /* it has been shown to its end */
void  mov_go_on(mov *m);                         /* the game stood still: that was no time of the film's */
void  mov_close(mov *m);
/* how many of its pictures so far were not ready when they were to show */
int   mov_late(mov *m, int *of);
void  mov_size(const mov *m, int *w, int *h);
int   mov_from_disc(const mov *m);
int   mov_ready(mov *m);
void  mov_start(mov *m);                         /* the first picture shows, and the sound starts */
void  mov_pause(mov *m, int paused);             /* picture and sound stand still */
/* Goes on to the picture due now; once in a step of the game. It goes on by one at a time, so that a
 * script waiting for a certain picture sees every one, unless it is more than a second behind. */
int   mov_advance(mov *m);
/* The number of the picture shown, from 1, as the disc counts. Once the film is over it is one more:
 * the console had read the next picture by then, and it is the number scripts go on to see. An
 * endless film counts on, through every round. */
int   mov_frame(const mov *m);
int   mov_done(const mov *m);                    /* the last picture has been shown for its time */
/* The size mov_picture's picture has: mov_size, or four times that where sharp.c drew it anew. It can change
 * within a film. FF7_PLAIN_FILMS=1 leaves every film at the size it has on the disc. */
void  mov_picture_size(const mov *m, int *w, int *h);
/* how long the film has run; it stands while the film does */
double mov_seconds(mov *m);
/* The picture shown as RGBA8, of mov_picture_size, top row first, good until mov_advance; 0 when it is the same as
 * last time. It is the caller's to read only. */
const uint8_t *mov_picture(mov *m);
/* the 40 bytes the picture shown brings along: the field's camera for it (nine 16-bit numbers of its
 * matrix, two bytes free, three 32-bit ones of its place), then flags. 0 for a film in memory */
const uint8_t *mov_camera(const mov *m);
#ifdef __cplusplus
}
#endif
#endif
