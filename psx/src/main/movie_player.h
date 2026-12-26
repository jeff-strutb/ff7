/* The movies: the table of a disc's movies, the head of a picture as it comes from the disc, and the player. */
#ifndef MOVIE_PLAYER_H
#define MOVIE_PLAYER_H

#include "ff7.h"

/* Where a movie comes from. */
#define MOVIE_FROM_DISC 0               /* with sound, picture after picture */
#define MOVIE_NONE 1
#define MOVIE_ENDLESS 2                 /* a short one that is read as a whole and starts over */
#define MOVIE_ONCE 3                    /* the same, but it ends */

#define RING_SECTORS 36                 /* the buffer of the sectors */
#define RING_BYTES 0x12000
#define STRIP_WIDTH 16                  /* a picture is worked out in strips of 16 points */
#define PATIENCE 0x800000               /* so often a sector is asked for */
#define STREAM_MODE 0x1E0

/* A row of the table that is read from the disc. */
typedef struct {
    /* 0x00 */ s32 sector;
    /* 0x04 */ s32 size;
    /* 0x08 */ u16 x;                   /* on the screen */
    /* 0x0A */ u16 y;
    /* 0x0C */ u16 w;                   /* of a movie from the disc: the volume of its left and right side */
    /* 0x0E */ u16 h;
    /* 0x10 */ u16 frames;
    /* 0x12 */ u16 kind;
} Movie;                                            /* 0x14 bytes */

/* The head of each sector of a movie. */
typedef struct {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 type;
    /* 0x04 */ u16 sector;
    /* 0x06 */ u16 sectors;
    /* 0x08 */ u32 frame;
    /* 0x0C */ u32 size;
    /* 0x10 */ u16 w;
    /* 0x12 */ u16 h;
    /* 0x14 */ u32 codeCountAndMark;
    /* 0x18 */ u32 scaleAndVersion;
} FrameHead;

typedef struct {
    /* 0x00 */ s32 x;                   /* of the picture on the screen */
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 w;
    /* 0x0C */ s32 h;
    /* 0x10 */ u32 frames;
    /* 0x14 */ u32 *codes[2];           /* two pictures, unpacked as far as the picture chip wants it */
    /* 0x1C */ u32 *pixels;             /* one strip */
    /* 0x20 */ s32 current;             /* which of the two */
    /* 0x24 */ s32 isOver;
    /* 0x28 */ s32 is24Bit;
    /* 0x2C */ RECT strip;              /* the strip in the video memory */
    /* 0x34 */ s16 left;                /* the edges of the picture in the video memory */
    /* 0x36 */ s16 top;
    /* 0x38 */ s16 right;
    /* 0x3A */ s16 bottom;
    /* 0x3C */ u16 kind;
} MoviePlayer;

extern MoviePlayer movie_player;
extern Movie movie_table[];
extern FrameHead movie_first_head[];
extern FrameHead *movie_frame_head;           /* the head of the picture that plays */
extern u32 movie_kept_head[];                /* the head as it was in the last picture */
extern u16 movie_kept_colours;                  /* in that: whether the picture has 24 bits */
extern u32 *movie_kept_head_pointer;
extern s32 movie_sector_waits;                  /* a sector came while the library was busy */
extern u8 *movie_file;                  /* a movie that is in memory as a whole */
extern s32 movie_colours_now;                  /* the picture's kind of colours, */
extern s32 movie_colours_next;                  /* the one that comes next */
extern s32 movie_colours_change;                  /* and whether it still has to be taken over */
extern s32 movie_sound_fades;                  /* the sound has been faded out at the end */
extern u32 movie_file_frame;                  /* the next picture of a movie in memory */
extern u32 movie_last_frame;                  /* the number of the last picture */
extern s32 movie_strips_done;                  /* the picture is complete */
extern s32 movie_from_memory;                  /* a movie plays from memory, */
extern s32 movie_from_memory_too;                  /* and the same for the field */
extern DRAWENV *shown_scene_area;
extern DISPENV *shown_display;

void DecDCTReset(s32 mode);
void DecDCTin(u32 *codes, s32 mode);
void DecDCTout(u32 *pixels, s32 words);
void DecDCTvlc(u32 *from, u32 *codes);
void DecDCToutCallback(void (*routine)(void));
void StSetRing(void *ring, s32 sectors);
void StUnSetRing(void);
void StSetStream(s32 mode, s32 first, s32 last, void (*routine)(void), void (*other)(void));
void StSetMask(s32 mask, s32 first, s32 last);
void StRingStatus(s16 *free, s16 *used);
s32 StGetNext(u32 **frame, FrameHead **head);
s32 StGetBackloc(void *place);
void StFreeRing(u32 *frame);
void StCdInterrupt(void);
void LoadImage(RECT *area, u32 *pixels);
s32 ClearImage(RECT *area, u8 r, u8 g, u8 b);
s32 DrawSync(s32 mode);

void MovieTableRead(void);
void *MovieStart(u8 *to, s32 movie);
s32 MoviePlay(void);
void MovieStop(void);
void MovieReadOn(void *place);
void MovieArrived(void);
u32 *MovieNextFrame(void);
s32 MovieUnpackNext(void);
void MovieStripDone(void);
void MovieWaitStrips(void);
void MovieStripDoneMemory(void);

#endif
