/* @build old late G8 */
/* Keeps parts of video memory while a menu runs, and loads the portraits of the characters. */
#include "menu_records.h"

#define CHARACTER_COUNT 9
#define IN_COLUMN 5                     /* five portraits stand one below the other */
#define PORTRAIT_WIDTH 24
#define PORTRAIT_HEIGHT 48
#define ALL_X 832                       /* the portraits of all characters, and their palettes */
#define ALL_Y 256
#define ALL_PALETTE_X 384
#define PARTY_X 960                     /* the portraits of the party, and their palettes */
#define PARTY_Y 312
#define PALETTE_X 256
#define PALETTE_Y 493

/* A picture as Sony's library reads it from a file. */
typedef struct {
    /* 0x00 */ u32 mode;
    /* 0x04 */ RECT *paletteArea;
    /* 0x08 */ u8 *palette;             /* 0: the file has none */
    /* 0x0C */ RECT *pixelArea;
    /* 0x10 */ u8 *pixels;
} TimImage;

extern s32 portrait_files[];                /* pairs of words: where a portrait lies on the disc, its length */

extern void OpenTIM(void *file);
extern TimImage *ReadTIM(TimImage *image);

void PictureFileLoad(void *file, s32 x, s32 y, s32 paletteX, s32 paletteY);

/*
 * @routine main 80025B8C MenuPictureAreaStore
 * WHAT IT DOES: Keeps the part of video memory that the pictures of the menus' items take.
 * HOW: Reads 48 by 120 from 832, 388.
 * Entry: where to. Exit: nothing.
 */
void MenuPictureAreaStore(u8 *to)
{
    RECT area;

    SET_RECT(area, 832, 388, 48, 120);
    StoreImage(&area, to);
}

/*
 * @routine main 80025BD0 MenuPictureAreaLoad
 * WHAT IT DOES: Gives back what MenuPictureAreaStore kept.
 * HOW: Writes the same part of video memory.
 * Entry: where from. Exit: nothing.
 */
void MenuPictureAreaLoad(u8 *from)
{
    RECT area;

    SET_RECT(area, 832, 388, 48, 120);
    LoadImage(&area, from);
}

/*
 * @routine main 80025C14 AllPalettesStore
 * WHAT IT DOES: Keeps the nine palettes in video memory where those of all portraits go.
 * HOW: Reads nine lines from 384, 0.
 * Entry: where to. Exit: nothing.
 */
void AllPalettesStore(u8 *to)
{
    RECT area;

    SET_RECT(area, ALL_PALETTE_X, 0, 256, CHARACTER_COUNT);
    StoreImage(&area, to);
}

/*
 * @routine main 80025C54 AllPalettesLoad
 * WHAT IT DOES: Gives back what AllPalettesStore kept.
 * HOW: Writes the same nine lines.
 * Entry: where from. Exit: nothing.
 */
void AllPalettesLoad(u8 *from)
{
    RECT area;

    SET_RECT(area, ALL_PALETTE_X, 0, 256, CHARACTER_COUNT);
    LoadImage(&area, from);
}

/*
 * @routine main 80025C94 PartyPalettesLoad
 * WHAT IT DOES: Puts the palettes of the party's portraits into video memory.
 * HOW: Writes three lines from 256, 493.
 * Entry: where from. Exit: nothing.
 */
void PartyPalettesLoad(u8 *from)
{
    RECT area;

    SET_RECT(area, PALETTE_X, PALETTE_Y, 256, PARTY_SIZE);
    LoadImage(&area, from);
}

/*
 * @routine main 80025CD4 PartyPalettesStore
 * WHAT IT DOES: Keeps the palettes of the party's portraits.
 * HOW: Reads the same three lines.
 * Entry: where to. Exit: nothing.
 */
void PartyPalettesStore(u8 *to)
{
    RECT area;

    SET_RECT(area, PALETTE_X, PALETTE_Y, 256, PARTY_SIZE);
    StoreImage(&area, to);
}

/*
 * @routine main 80025D14 PictureFileLoad
 * WHAT IT DOES: Puts the pictures of a file into video memory at places given by the caller.
 * HOW: The places in the file are written over, for the palette and for the picture.
 * Entry: the file, the picture's place, the palette's place. Exit: nothing.
 */
void PictureFileLoad(void *file, s32 x, s32 y, s32 paletteX, s32 paletteY)
{
    TimImage image;

    OpenTIM(file);
    while (ReadTIM(&image)) {
        if (image.palette) {
            image.paletteArea->x = paletteX;
            image.paletteArea->y = paletteY;
            LoadImage(image.paletteArea, image.palette);
            DrawSync(0);
        }
        if (image.pixels) {
            image.pixelArea->x = x;
            image.pixelArea->y = y;
            LoadImage(image.pixelArea, image.pixels);
            DrawSync(0);
        }
    }
}

/*
 * @routine main 80025DF8 PortraitsLoadAll
 * WHAT IT DOES: Loads the portraits of all nine characters.
 * HOW: Reads one file after the other and puts them into two columns of five.
 * Entry: nothing. Exit: nothing.
 */
void PortraitsLoadAll(void)
{
    RECT unused;                        /* the frame has room for it, nothing uses it */
    u32 file[0x400];
    s32 i;

    for (i = 0; i < CHARACTER_COUNT; i++) {
        DiscReadWait(portrait_files[i * 2], portrait_files[i * 2 + 1], file, 0);
        PictureFileLoad(file, i / IN_COLUMN * PORTRAIT_WIDTH + ALL_X, i % IN_COLUMN * PORTRAIT_HEIGHT + ALL_Y,
                      ALL_PALETTE_X, i);
        DrawSync(0);
    }
}

/*
 * @routine main 80025ED4 PortraitsPutParty
 * WHAT IT DOES: Puts the portraits of the party where the menus take them from.
 * HOW: Copies picture and palette of each member inside video memory, then keeps the palettes. The test for
 * an empty place never holds, since the place's byte has no sign.
 * Entry: nothing. Exit: nothing.
 */
void PortraitsPutParty(void)
{
    RECT area;
    s32 i;
    s32 character;

    DrawSync(0);
    for (i = 0; i < PARTY_SIZE; i++) {
        character = party_members[i];
        if (character != -1) {
            SET_RECT(area, ALL_X, ALL_Y, PORTRAIT_WIDTH, PORTRAIT_HEIGHT);
            if (character >= IN_COLUMN) {
                area.x = ALL_X + PORTRAIT_WIDTH;
            } else {
                area.x = ALL_X;
            }
            area.y += character % IN_COLUMN * PORTRAIT_HEIGHT;
            MoveImage(&area, PARTY_X, i * PORTRAIT_HEIGHT + PARTY_Y);
            DrawSync(0);
            SET_RECT(area, ALL_PALETTE_X, character, 256, 1);
            MoveImage(&area, PALETTE_X, i + PALETTE_Y);
            DrawSync(0);
        }
    }
    PartyPalettesStore(party_palettes[0]);
    DrawSync(0);
}

/*
 * @routine main 80026034 PortraitsNothing
 * WHAT IT DOES: Does nothing. Nothing is known to reach it.
 * HOW: Returns at once.
 * Entry: nothing. Exit: nothing.
 */
void PortraitsNothing(void)
{
}
