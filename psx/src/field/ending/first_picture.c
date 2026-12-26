/* The picture the game begins with. The Japanese release has none. */
#include "ff7.h"
#include "ending.h"

#define PACKED_PICTURE 0x80180000
#define PICTURE 0x80100000
#define WIDTH 640
#define HEIGHT 480
#define SECTOR 2048
#define SEEK 2                          /* the drive's command that goes to a place */
#define SPEED_TWICE 0x80

/* Sony's record of a file on the disc. */
typedef struct {
    u8 place[4];
    u32 size;
    u8 name[16];
} DiscFile;

extern u32 first_picture_lists[];                /* a drawing list, a mode and a tile for each picture */
extern DR_MODE first_picture_modes[];
extern TILE first_picture_tiles[];

s32 printf(const char *format, ...);
s32 CdSearchFile(DiscFile *file, const char *name);
s32 CdControlB(u8 command, void *data, u8 *result);
s32 CdRead(s32 sectors, void *to, s32 mode);
s32 CdReadSync(s32 mode, u8 *result);
s32 GetODE(void);
void FileUnpack(void *from, void *to);

/* Loads the lines the beam is not drawing: the odd or the even ones, with 16 bits a point. */
#define LOAD_LINES() \
    odd = GetODE() ^ 1; \
    lines = (u8 *)PICTURE + odd * (WIDTH * 2); \
    setRECT(&area, 0, 0, WIDTH, 1); \
    for (area.y = odd; area.y < HEIGHT; area.y += 2) { \
        LoadImage(&area, (u32 *)lines); \
        DrawSync(0); \
        lines += WIDTH * 4; \
    }

/* Takes a colour away from the part of the screen that has something on it. */
#define DARKEN_PICTURE() \
    ClearOTagR(&first_picture_lists[picture], 1); \
    SetTile(&first_picture_tiles[picture]); \
    SetSemiTrans(&first_picture_tiles[picture], 1); \
    setXY0(&first_picture_tiles[picture], 30, 200); \
    setWH(&first_picture_tiles[picture], 580, 74); \
    setRGB0(&first_picture_tiles[picture], red, green, blue); \
    AddPrim(&first_picture_lists[picture], &first_picture_tiles[picture]); \
    SetDrawMode(&first_picture_modes[picture], 1, 1, GetTPage(2, 2, 0, 0), 0); \
    AddPrim(&first_picture_lists[picture], &first_picture_modes[picture]); \
    DrawOTag(&first_picture_lists[picture])

#ifndef JAPAN
/*
 * @us-routine ending 800A0030 FirstPictureShow
 * WHAT IT DOES: Shows the publisher's picture when the console is switched on.
 * HOW: Reads the file by its name, again until it is read without a fault, and unpacks it. The picture comes up out of
 *      the dark in 127 steps, stays for 300 pictures and goes the same way. Its lines go into video memory every
 *      time, those the beam is not at. The first value of picture is not set.
 * Entry: nothing. Exit: nothing. Without the file a message goes to the makers' console.
 */
void FirstPictureShow(void)
{
    RECT area;
    DiscFile file;
    s32 picture;
    s32 left;
    s32 odd;
    s32 red;
    s32 green;
    s32 blue;
    s32 i;
    u8 *lines;

    ScreenSet(WIDTH, HEIGHT, 512, 0, 0, 0);
    do {
        switch (CdSearchFile(&file, "\\STARTUP\\SCEAP.LZS;1")) {
        case -1:
        case 0:
            printf("scea file read error\n");
            return;
        }
        CdControlB(SEEK, file.place, 0);
        CdRead((file.size + SECTOR - 1) / SECTOR, (void *)PACKED_PICTURE, SPEED_TWICE);
        do {
            left = CdReadSync(1, 0);
        } while (left > 0);
    } while (left != 0);
    FileUnpack((void *)PACKED_PICTURE, (void *)PICTURE);
    SetDispMask(1);
    for (red = green = blue = 254; red > 0; red -= 2, green -= 2, blue -= 2) {
        picture = !picture;
        ScreenShowNext(0);
        LOAD_LINES();
        DARKEN_PICTURE();
    }
    for (i = 0; i < 300; i++) {
        picture = !picture;
        ScreenShowNext(0);
        LOAD_LINES();
    }
    for (; red < 254; red += 2, green += 2, blue += 2) {
        picture = !picture;
        ScreenShowNext(0);
        LOAD_LINES();
        DARKEN_PICTURE();
    }
    SetDispMask(0);
}
#endif
