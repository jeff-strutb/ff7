/* Pictures on their way to the picture memory: a list of transfers that is worked off once a frame, and the loading of
 * a picture file with its palette to a chosen place. */
#include "battle_actions.h"

#define PLACES 8

/* What a transfer does. */
#define TRANSFER_LOAD 0
#define TRANSFER_STORE 1
#define TRANSFER_MOVE 2
#define TRANSFER_CLEAR 3

typedef struct {
    s32 kind;                           /* 0x00 */
    RECT *area;                         /* 0x04 */
    void *data;                         /* 0x08 */
    s32 x, y;                           /* 0x0C  where a moved area goes */
} Transfer;                             /* 0x14 bytes */

/* A picture file, as Sony's library reads it. */
typedef struct {
    u32 mode;                           /* 0x00 */
    RECT *paletteArea;                  /* 0x04 */
    u32 *palette;                       /* 0x08 */
    RECT *pictureArea;                  /* 0x0C */
    u32 *picture;                       /* 0x10 */
} TIM_IMAGE;

/* The number of the texture page that holds a point of the picture memory. */
#define PAGE_OF(x, y) ((((y) & 0x300) >> 4) | (((x) & 0x3FF) >> 6))

extern Transfer *image_queue_end;
extern s32 tim_palette_place;
extern s32 tim_picture_place;
extern RECT tim_palette_areas[];
extern RECT tim_picture_areas[];
extern Transfer image_queue[];

extern s32 ClearImage(RECT *area, s32 red, s32 green, s32 blue);
extern s32 LoadImage(RECT *area, void *from);
extern s32 StoreImage(RECT *area, void *to);
extern s32 MoveImage(RECT *area, s32 x, s32 y);
extern s32 OpenTIM(void *file);
extern TIM_IMAGE *ReadTIM(TIM_IMAGE *image);

/*
 * @routine battle 800D2530 ImageQueueNothing
 * WHAT IT DOES: Nothing.
 * HOW: It is empty.
 * Entry: nothing. Exit: nothing. Nothing calls it.
 */
void ImageQueueNothing(void)
{
}

/*
 * @routine battle 800D2538 ImageQueueLoad
 * WHAT IT DOES: Asks for a picture to be loaded into the picture memory.
 * HOW: Adds a transfer to the list, which has no check for its end.
 * Entry: the area, the picture. Both must stay until the list is worked off. Exit: nothing.
 */
void ImageQueueLoad(RECT *area, void *picture)
{
    Transfer *transfer;

    transfer = image_queue_end;
    transfer->kind = TRANSFER_LOAD;
    transfer->area = area;
    transfer->data = picture;
    image_queue_end = transfer + 1;
}

/*
 * @routine battle 800D2564 ImageQueueStore
 * WHAT IT DOES: Asks for a part of the picture memory to be copied to the main memory.
 * HOW: Adds a transfer to the list.
 * Entry: the area, where it goes. Exit: nothing.
 */
void ImageQueueStore(RECT *area, void *to)
{
    Transfer *transfer;

    transfer = image_queue_end;
    transfer->kind = TRANSFER_STORE;
    transfer->area = area;
    transfer->data = to;
    image_queue_end = transfer + 1;
}

/*
 * @routine battle 800D2590 ImageQueueMove
 * WHAT IT DOES: Asks for a part of the picture memory to be copied to another place in it.
 * HOW: Adds a transfer to the list.
 * Entry: the area, the place it goes to. Exit: nothing. Nothing calls it.
 */
void ImageQueueMove(RECT *area, s32 x, s32 y)
{
    Transfer *transfer;

    transfer = image_queue_end;
    transfer->kind = TRANSFER_MOVE;
    transfer->area = area;
    transfer->x = x;
    transfer->y = y;
    image_queue_end = transfer + 1;
}

/*
 * @routine battle 800D25C0 ImageQueueClear
 * WHAT IT DOES: Asks for a part of the picture memory to be cleared.
 * HOW: Adds a transfer to the list.
 * Entry: the area. Exit: nothing.
 */
void ImageQueueClear(RECT *area)
{
    Transfer *transfer;

    transfer = image_queue_end;
    transfer->kind = TRANSFER_CLEAR;
    transfer->area = area;
    image_queue_end = transfer + 1;
}

/*
 * @routine battle 800D25E8 ImageQueueRun
 * WHAT IT DOES: Carries out the transfers that were asked for since the last picture.
 * HOW: Hands each one to Sony's library and empties the list.
 * Entry: nothing. Exit: nothing.
 */
void ImageQueueRun(void)
{
    Transfer *transfer;

    for (transfer = image_queue; transfer < image_queue_end; transfer++) {
        switch (transfer->kind) {
        case TRANSFER_LOAD:
            LoadImage(transfer->area, transfer->data);
            break;
        case TRANSFER_STORE:
            StoreImage(transfer->area, transfer->data);
            break;
        case TRANSFER_MOVE:
            MoveImage(transfer->area, transfer->x, transfer->y);
            break;
        case TRANSFER_CLEAR:
            ClearImage(transfer->area, 0, 0, 0);
            break;
        }
    }
    image_queue_end = image_queue;
}

/*
 * @routine battle 800D26F8 ImageQueueReset
 * WHAT IT DOES: Forgets the transfers that were asked for.
 * HOW: Sets the list to its start.
 * Entry: nothing. Exit: nothing. Nothing calls it.
 */
void ImageQueueReset(void)
{
    image_queue_end = image_queue;
}

/*
 * @routine battle 800D2710 TimPaletteLoad
 * WHAT IT DOES: Asks for the palette of a picture file to be loaded, away from its own place.
 * HOW: Copies the area to one of eight records that are used in turn, because the transfer comes later, and moves it.
 *      A palette can only begin at every sixteenth point.
 * Entry: the file, how far to move it. Exit: nothing.
 */
void TimPaletteLoad(void *file, s32 x, s32 y)
{
    TIM_IMAGE image;

    OpenTIM(file);
    ReadTIM(&image);
    if (image.paletteArea != NULL && image.palette != NULL) {
        tim_palette_areas[tim_palette_place] = *image.paletteArea;
        tim_palette_areas[tim_palette_place].x += x & ~0xF;
        tim_palette_areas[tim_palette_place].y = y + tim_palette_areas[tim_palette_place].y;
        ImageQueueLoad(&tim_palette_areas[tim_palette_place], image.palette);
        tim_palette_place = (tim_palette_place + 1) & (PLACES - 1);
    }
}

/*
 * @routine battle 800D2828 TimPictureLoad
 * WHAT IT DOES: Asks for the picture of a picture file to be loaded some texture pages further on.
 * HOW: Works out the page the file asks for and the one it goes to, and moves the area by the difference. The area is
 *      copied as in TimPaletteLoad.
 * Entry: the file, the number of pages. Exit: nothing.
 */
void TimPictureLoad(void *file, s32 pages)
{
    s32 page;
    s32 newPage;
    s32 pageX;
    s32 newPageX;
    s32 pageY;
    s32 newPageY;
    TIM_IMAGE image;

    OpenTIM(file);
    ReadTIM(&image);
    if (image.pictureArea != NULL && image.picture != NULL) {
        tim_picture_areas[tim_picture_place] = *image.pictureArea;
        page = PAGE_OF(image.pictureArea->x, image.pictureArea->y);
        newPage = page + pages;
        pageX = (page & 0xF) << 6;
        newPageX = (newPage & 0xF) << 6;
        tim_picture_areas[tim_picture_place].x = (newPageX + (tim_picture_areas[tim_picture_place].x - pageX)) & 0x3FF;
        pageY = (page & 0x30) << 4;
        newPageY = (newPage & 0x30) << 4;
        tim_picture_areas[tim_picture_place].y = (newPageY + (tim_picture_areas[tim_picture_place].y - pageY)) & 0x1FF;
        ImageQueueLoad(&tim_picture_areas[tim_picture_place], image.picture);
        tim_picture_place = (tim_picture_place + 1) & (PLACES - 1);
    }
}

/*
 * @routine battle 800D2980 EffectTexturesLoad
 * WHAT IT DOES: Asks for a picture file to be loaded, palette and picture, away from the places the file names.
 * HOW: Hands the two halves on.
 * Entry: the file, how many texture pages the picture moves, how far the palette moves. Exit: nothing.
 */
void EffectTexturesLoad(void *file, s16 pages, s16 paletteX, s16 paletteY)
{
    TimPaletteLoad(file, paletteX, paletteY);
    TimPictureLoad(file, pages);
}
