/* film.h: what a PlayStation film is made of. For movie/ only.
 *
 *   str.c    the disc's sectors: which hold a picture's pieces, and which sound
 *   mdec.c   a picture: its codes unpacked, and the console's picture chip
 *   xa.c     a sector of sound, as the console's drive decoded it
 *   sharp.c  a picture drawn anew at four times its size; sharp_tables.h has what it learnt of every film
 *   grain.c  the grain of film that lies over such a picture */
#ifndef FF7_MOV_FILM_H
#define FF7_MOV_FILM_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

enum {
    SECTOR = 2352,                               /* a raw one, with its marks */
    DISC_RATE = 150,                             /* sectors a second, at the drive's double speed */
    SOUND_RATE = 44100,
    SECTOR_FRAMES = SOUND_RATE / DISC_RATE,      /* frames of sound in the time of a sector */
    CAMERA = 40                                  /* bytes before a picture's codes: the field's camera */
};

/* ---- sectors ---- */
typedef struct str_picture {
    const uint8_t *data;                         /* good until the next one */
    size_t size;
    int number, w, h;
    int64_t end;                                 /* sectors of the film read when it was whole */
} str_picture;

/* sound: a sector of it came by. at is its place in the film */
typedef void (*str_sound)(void *user, const uint8_t *sector, int64_t at);

typedef struct str {
    FILE *f;
    int64_t at;                                  /* the next sector */
    int have, next;                              /* in block */
    int last;                                    /* the number of the last picture */
    uint8_t *data;
    size_t cap;
    uint8_t block[16][SECTOR];
} str;

int  str_open(str *s, const char *path);         /* 0: not a file of raw sectors */
void str_close(str *s);
/* the next whole picture; 0 at the film's end */
int  str_next(str *s, str_picture *p, str_sound sound, void *user);
/* a file that is not a stream of pictures, as its bytes; the caller frees it. 0: it could not be read */
uint8_t *str_file(const char *path, size_t *size);

/* ---- a picture ---- */
void mdec_init(void);
/* the codes at data, w x h of them a multiple of 16, to RGBA8. 0 when they are damaged or of another
 * kind: what is left of the picture is not touched */
int  mdec_picture(const uint8_t *data, size_t size, int w, int h, uint8_t *rgba);

/* ---- sound ---- */
typedef struct xa {
    int left, right;                             /* the drive's volume, 128 as it is */
    int old[2][2];
    int16_t ring[2][32];                         /* the last frames at 37,800 a second */
    unsigned put, six;
    double soft[2][2];                           /* the emphasis filter: its last input and output */
} xa;
enum { XA_FRAMES = 2352 };                       /* one sector: 2016 frames, at 44,100 */

void xa_init(xa *x, int left, int right);
/* a sector to XA_FRAMES stereo frames; 0 for a kind of sound no film has */
int  xa_sector(xa *x, const uint8_t *sector, int16_t *out);
#endif
