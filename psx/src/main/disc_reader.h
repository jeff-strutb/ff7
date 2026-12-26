/* The reading of the disc: the record of what is read, the numbers of its states, the globals of the reader
 * and the library routines it calls. */
#ifndef DISC_READER_H
#define DISC_READER_H

#include "ff7.h"

/* What the reader is doing. Each picture one step is taken, by the routine that belongs to the state. */
#define DISC_FREE 0
#define DISC_SEEK 1                     /* only moves the head */
#define DISC_SEEK_WAIT 2
#define DISC_READ 3
#define DISC_READ_WAIT_SEEK 4
#define DISC_READ_START 5
#define DISC_READ_WAIT 6
#define DISC_IS_CHANGED 7               /* the disc is stopped, so that the player can change it */
#define DISC_MOVIE_PLAYS 8
#define DISC_MOVIE_WAIT 9
#define DISC_MOVIE_READY 10
#define DISC_UNPACK 11                  /* reads a packed file and unpacks it as it comes in */
#define DISC_UNPACK_WAIT_SEEK 12
#define DISC_UNPACK_START 13
#define DISC_UNPACK_WAIT 14
#define DISC_END 16
#define DISC_DONE 17
#define DISC_IDLE_MUSIC 18
#define DISC_STOP 19
#define DISC_STOP_WAIT 20
#define DISC_STATES 21

/* The file with the disc's number. */
#ifdef JAPAN
#define DISC_NUMBER_FILE "\\MINT\\DISKNUM.CNF;1"
#else
#define DISC_NUMBER_FILE "\\MINT\\DISKINFO.CNF;1"
#endif

#define SECTOR_SIZE 2048
#define UNPACK_SECTORS 9                /* a packed file is read in parts of nine sectors */
#define DISC_TRIES 16                   /* a seek may fail so often before the disc is looked at anew */
#define DISC_PATIENCE 3600              /* and may take so many pictures, one minute */

/* Commands to the disc drive. */
#define CD_NOTHING 1                    /* only asks for the state */
#define CD_SET_PLACE 2
#define CD_SPIN 7
#define CD_STOP 8
#define CD_PAUSE 9
#define CD_SET_MODE 14
#define CD_SEEK 21
#define CD_DOUBLE_SPEED 0x80

/* Answers of the drive. */
#define CD_COMPLETE 2
#define CD_ERROR 5
#define CD_SHELL_OPEN 16

typedef struct { u8 minute, second, sector, track; } DiscPlace;
typedef struct { DiscPlace place; u32 size; char name[16]; } DiscFile;                  /* 0x18 bytes */
typedef struct { u8 left, leftToRight, right, rightToLeft; } DiscVolume;

typedef struct {
    /* 0x00 */ u32 state;
    /* 0x04 */ s32 disc;                /* the number of the disc in the drive */
    /* 0x08 */ DiscPlace place;
    /* 0x0C */ u32 sectors;             /* that are still to come */
    /* 0x10 */ s32 unk10[4];
    /* 0x20 */ void *buffer;
    /* 0x24 */ void (*done)(void);      /* called when all is read; may be none */
} DiscReader;                                       /* 0x28 bytes */

extern DiscReader disc_reader[];
extern s32 packed_sector[1];               /* the sector where the next part of a packed file begins */
extern s32 seek_errors[1];               /* how often the seek has failed */
extern DiscVolume disc_volume_sides;
extern u8 packed_part[];                 /* the parts of a packed file, and the file with the disc's number */
extern s32 disc_last_look[];                /* the picture in which the reader last looked */
extern s32 disc_wait_count;                  /* how many pictures it has waited */
extern u32 packed_part_sectors;                  /* sectors in the part that is read */
extern void (*disc_step_table[])(void);      /* the routine of every state */

s32 CdInit(void);
void CdSetDebug(s32 level);
void CdFlush(void);
void CdReset(s32 mode);
s32 CdControl(s32 command, void *data, u8 *result);
s32 CdControlB(s32 command, void *data, u8 *result);
s32 CdControlF(s32 command, void *data);
s32 CdSync(s32 mode, u8 *result);
s32 CdRead(s32 sectors, void *to, s32 mode);
s32 CdRead2(s32 mode);
s32 CdReadSync(s32 mode, u8 *result);
void CdSyncCallback(void (*routine)(void));
void CdReadyCallback(void (*routine)(void));
s32 CdDiskReady(s32 mode);
s32 CdGetDiskType(void);
void CdIntToPos(s32 sector, DiscPlace *place);
s32 CdSearchFile(DiscFile *file, char *name);
void CdMix(DiscVolume *volume);
s32 VSync(s32 mode);

void DiscStart(void);
void DiscReset(void);
void DiscSetVolume(s32 left, s32 leftToRight, s32 right, s32 rightToLeft);
void DiscBegin(s32 state, s32 sector, u32 size, void *to, void (*done)(void));
s32 DiscSeek(s32 sector, void (*done)(void));
s32 DiscSetPlace(s32 sector);
s32 DiscRead(s32 sector, u32 size, void *to, void (*done)(void));
s32 DiscReadPacked(s32 sector, u32 size, void *to, void (*done)(void));
s32 DiscSeekWait(s32 sector, void (*done)(void));
s32 DiscReadWait(s32 sector, u32 size, void *to, void (*done)(void));
s32 DiscReadPackedWait(s32 sector, u32 size, void *to, void (*done)(void));
void DiscBreakOff(void);
void DiscStop(void);
void DiscStopForChange(void);
s32 DiscCheckNew(void);
s32 DiscReadNumber(void);
s32 DiscGetState(void);
void DiscStepEnd(void);
s32 DiscStep(void);
void DiscErrorSound(s32 what);
void MovieDecoderReset(void);

/* The movies are elsewhere. */
void MovieTableRead(void);
void MovieStop(void);

#endif
