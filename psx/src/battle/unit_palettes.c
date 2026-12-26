/* The palettes of the units: kept as they came from the models, and tinted afresh for each picture. */
#include "battle_effects.h"
#include "gte.h"

#define ROWS 3                          /* palettes of one unit */
#define COLOURS 16
#define UNITS 10
#define PALETTES_Y 480                  /* where they stand in the picture memory */

/* A picture file, as Sony's library reads it. */
typedef struct {
    u32 mode;                           /* 0x00 */
    RECT *paletteArea;                  /* 0x04 */
    u32 *palette;                       /* 0x08 */
    RECT *pictureArea;                  /* 0x0C */
    u32 *picture;                       /* 0x10 */
} TIM_IMAGE;

/* One colour on its way through the geometry processor. */
typedef struct {
    u8 red, green, blue, pad3;          /* 0x0 */
    u8 mixedRed, mixedGreen, mixedBlue, pad7; /* 0x4 */
    s16 clear;                          /* 0x8  the bit that lets the picture behind shine through */
    s32 share;                          /* 0xC  how much of the other colour, 0x1000 is all */
} ColourWork;

/* The palettes of one unit. */
typedef struct {
    u16 colours[ROWS][COLOURS];         /* 0x0 */
} UnitPalettes;                         /* 0x60 bytes */

extern volatile u8 effectLoadRunning;
extern RECT keptPaletteAreas[];
extern RECT tintedPaletteAreas[];
extern UnitPalettes tintedPalettes[];
extern UnitPalettes keptPalettes[];

extern s32 OpenTIM(void *file);
extern TIM_IMAGE *ReadTIM(TIM_IMAGE *image);
extern void SetFarColor(s32 red, s32 green, s32 blue);
extern void ImageQueueLoad(RECT *area, void *picture);

void TintOneActorPalettes(u8 unit);

/*
 * @routine battle 800C610C WaitForEffectLoad
 * WHAT IT DOES: Waits until a file that is being loaded is there, and shows pictures meanwhile.
 * HOW: Asks after each picture.
 * Entry: nothing. Exit: nothing.
 */
void WaitForEffectLoad(void)
{
    while (effectLoadRunning != 0) {
        CheckEffectThread();
    }
}

/*
 * @routine battle 800C614C KeepActorPalettes
 * WHAT IT DOES: Keeps the palettes of a unit's model.
 * HOW: Copies the first 96 bytes of the palettes of its picture file.
 * Entry: the picture file, the unit. Exit: nothing.
 */
void KeepActorPalettes(u8 *file, u8 unit)
{
    TIM_IMAGE image;
    s32 i;
    u32 *kept = (u32 *)&keptPalettes[unit];

    OpenTIM(file);
    ReadTIM(&image);
    for (i = 0; i < ROWS * COLOURS / 2; i++) {
        *kept++ = *image.palette++;
    }
}

/*
 * @routine battle 800C61C0 LoadGuestPalettes
 * WHAT IT DOES: Loads the palettes of one character's model beside those of the units.
 * HOW: Only when character 6 is in the party.
 * Entry: nothing. Exit: nothing.
 */
void LoadGuestPalettes(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (shown_actors[i].character == 6) {
            keptPaletteAreas[0].x = 16;
            keptPaletteAreas[0].y = PALETTES_Y;
            keptPaletteAreas[0].w = COLOURS;
            keptPaletteAreas[0].h = ROWS;
            ImageQueueLoad(&keptPaletteAreas[0], &keptPalettes[i]);
        }
    }
}

/*
 * @routine battle 800C627C TintActorPalettes
 * WHAT IT DOES: Tints the palettes of all units and loads them.
 * HOW: 30 rows, three for each of the ten units.
 * Entry: nothing. Exit: nothing.
 */
void TintActorPalettes(void)
{
    s32 i;

    for (i = 0; i < UNITS; i++) {
        TintOneActorPalettes(i);
    }
    tintedPaletteAreas[0].x = 0;
    tintedPaletteAreas[0].y = PALETTES_Y;
    tintedPaletteAreas[0].w = COLOURS;
    tintedPaletteAreas[0].h = UNITS * ROWS;
    ImageQueueLoad(&tintedPaletteAreas[0], tintedPalettes);
}

/*
 * @routine battle 800C62F4 TintOneActorPalettes
 * WHAT IT DOES: Works out a unit's palettes with its colour and how clear it is.
 * HOW: Each colour but the first is moved towards the unit's colour by the geometry processor, and keeps the bit that lets
 *      the picture behind shine through.
 * Entry: the unit. Exit: tintedPalettes.
 */
void TintOneActorPalettes(u8 unit)
{
    ColourWork *work = (ColourWork *)0x1F800020;
    s16 row;
    s16 i;
    u16 colour;

    SetFarColor(battleModels[unit].red, battleModels[unit].green, battleModels[unit].blue);
    work->share = battleModels[unit].transparency;
    for (row = 0; row < ROWS; row++) {
        for (i = 1; i < COLOURS; i++) {
            colour = keptPalettes[unit].colours[row][i];
            work->clear = -0x8000;
            work->blue = (colour & 0x7C00) >> 7;
            work->green = (colour & 0x3E0) >> 2;
            work->red = (colour & 0x1F) << 3;
            gte_ldrgb(&work->red);
            gte_lddp(work->share);
            gte_dpcs();
            gte_strgb(&work->mixedRed);
            work->mixedBlue >>= 3;
            work->mixedGreen >>= 3;
            work->mixedRed >>= 3;
            tintedPalettes[unit].colours[row][i] =
                work->mixedRed + (work->clear + (work->mixedBlue << 10) + (work->mixedGreen << 5));
        }
    }
}
