#include "game.h"

/* WHAT IT DOES: Turns a pixel with 6 bits of green into one with 5 bits of green.
 * HOW: Moves red and green down by a bit. The lowest bit of green is not cut off, so it falls
 *      on the highest bit of blue.
 * Entry: the pixel.
 * Exit: the pixel with 5 bits for each part. */
/* @implements 0x0063F050 ff7 Convert565To555 */
int Convert565To555(u16 pixel)
{
    return (pixel & 0xf800) >> 1 | (pixel & 0x7e0) >> 1 | pixel & 0x1f;
}

/* WHAT IT DOES: Changes the texture pages without palettes when the screen has 5 bits of green,
 *      as their pixels are kept with 6.
 * HOW: Pixels of 0 get the colour black of the screen, and the darkest grey 0x821 becomes
 *      0x403. The other pixels go through Convert565To555. On a screen with 6 bits nothing is
 *      done.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063F085 ff7 ConvertTilePagesTo555 */
void ConvertTilePagesTo555(void)
{
    int pixel;
    int thisPage;
    int black;
    u16 *pixels;
    s16 theBlackPixel;

    if (screenIs565) {
    } else {
        black = -0x1000000;
        theBlackPixel = PackScreenColour(black, GetGraphicsState());
        for (thisPage = 0; thisPage < 42; thisPage++) {
            if (*(int *)((char *)tilePages[thisPage] + 12) && *(u16 *)((char *)tilePages[thisPage] + 26) == 2) {
                pixels = (u16 *)*(int *)((char *)tilePages[thisPage] + 4);
                for (pixel = 0; pixel < 0x10000; pixel++) {
                    if (!pixels[pixel]) {
                        pixels[pixel] = theBlackPixel;
                        continue;
                    }
                    if (pixels[pixel] == 0x821) {
                        pixels[pixel] = 0x403;
                    } else {
                        pixels[pixel] = Convert565To555(pixels[pixel]);
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: Takes memory for the 42 texture pages of the background.
 * HOW: Pages 0 to 25 have one byte for a pixel and use palettes, 26 to 41 have two bytes. When
 *      the tiles are read ready made the pixels are taken later.
 * Entry: nothing.
 * Exit: 1, or 0 when there is no memory. */
/* @implements 0x0063F194 ff7 AllocTilePages */
int AllocTilePages(void)
{
    u16 page;

    splashHeightShift = 0;
    for (page = 0; page < 42; page++) {
        tilePages[page] = (int)AllocateClearedMemory(1, 28, tilePageSourceName, 89);
        if (!tilePages[page]) {
            return 0;
        }
        *(int *)((char *)tilePages[page] + 4) = 0;
        if (!tilesComeReady) {
            if (page < 26) {
                *(int *)((char *)tilePages[page] + 4) = (int)AllocateClearedMemory(0x10000, 1, "C:\\FF7\\field\\src\\ad_tile.cpp", 97);
                *(s16 *)((char *)tilePages[page] + 26) = 1;
            } else {
                *(int *)((char *)tilePages[page] + 4) = (int)AllocateClearedMemory(0x10000, 2, "C:\\FF7\\field\\src\\ad_tile.cpp", 102);
                *(s16 *)((char *)tilePages[page] + 26) = 2;
            }
            if (!*(int *)((char *)tilePages[page] + 4)) {
                return 0;
            }
        }
        *(int *)((char *)tilePages[page] + 12) = 0;
        *(int *)((char *)tilePages[page] + 16) = 0;
        *(int *)((char *)tilePages[page] + 20) = 0;
        *(s16 *)((char *)tilePages[page] + 24) = 0;
    }
    return 1;
}

/* WHAT IT DOES: Gives the texture pages and their pixels back.
 * HOW: Goes through the 42 pages and frees the pixels of each before the page itself.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063F335 ff7 FreeTilePages */
void FreeTilePages(void)
{
    u16 page;

    for (page = 0; page < 42; page++) {
        if (tilePages[page]) {
            if (*(int *)((char *)tilePages[page] + 4)) {
                FreeMemory(*(int *)((char *)tilePages[page] + 4), "C:\\FF7\\field\\src\\ad_tile.cpp", 128);
                *(int *)((char *)tilePages[page] + 4) = 0;
            }
            FreeMemory(tilePages[page], "C:\\FF7\\field\\src\\ad_tile.cpp", 131);
            tilePages[page] = 0;
        }
    }
}

/* WHAT IT DOES: Frees the textures and drawing lists made from the pages, and the pages
 *      themselves.
 * HOW: Does nothing when the background is drawn without textures. A page that became a texture
 *      gives its pixels back with the texture; the pixels of the others are freed on their own.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063F407 ff7 FreeTilePageTextures */
void FreeTilePageTextures(void)
{
    u16 page;

    if (!fieldUsesHardware) {
    } else {
        for (page = 0; page < 42; page++) {
            if (tilePages[page]) {
                if (*(int *)((char *)tilePages[page] + 12)) {
                    if (*(int *)((char *)tilePages[page] + 8)) {
                        FreeSprite((DrawingList *)*(int *)((char *)tilePages[page] + 8));
                        *(int *)((char *)tilePages[page] + 8) = 0;
                    }
                    ReleaseTextureImage(*(int *)tilePages[page]);
                    *(int *)((char *)tilePages[page] + 4) = 0;
                    *(int *)((char *)tilePages[page] + 12) = 0;
                } else if (*(int *)((char *)tilePages[page] + 4)) {
                    FreeMemory(*(int *)((char *)tilePages[page] + 4), "C:\\FF7\\field\\src\\ad_tile.cpp", 163);
                    *(int *)((char *)tilePages[page] + 4) = 0;
                }
                FreeMemory(tilePages[page], "C:\\FF7\\field\\src\\ad_tile.cpp", 168);
                tilePages[page] = 0;
            }
        }
    }
}

/* WHAT IT DOES: Writes the red, green and blue of the field's palettes as text to the file
 *      pal.tst. Nothing is known to call it.
 * HOW: Takes 256 colours for each palette. The headline is written with 16 bytes, two more than
 *      it has.
 * Entry: the number of palettes.
 * Exit: 1, or 0 when the file could not be opened. */
/* @implements 0x0063F592 ff7 WritePaletteTestFile */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int WritePaletteTestFile(int count)
{
    u16 colour;
    u16 palette;
    void *fileAt;
    int thisResult;
    int line[120];

    thisResult = 1;
    fileAt = OpenFieldDataFile("pal.tst", paletteTestMode);
    if (!fileAt) {
        return 0;
    }
    WriteFileBytes(fileAt, "Palette Data\n", 16);
    for (palette = 0; palette < count; palette++) {
        sprintf((int)line, (int)paletteTestHeadline, palette);
        WriteFileBytes(fileAt, (char *)line, strlen((const char *)line));
        for (colour = 0; colour < 256; colour++) {
            sprintf((int)line, (int)paletteTestLine, paletteColours[palette * 256 + colour].red, paletteColours[palette * 256 + colour].green, paletteColours[palette * 256 + colour].blue);
            WriteFileBytes(fileAt, (char *)line, strlen((const char *)line));
        }
    }
    CloseFieldDataFile(fileAt);
    return 1;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Fills the image record of a texture page without palettes: 256 by 256 pixels of
 *      16 bits in the format of the screen.
 * HOW: The masks of red, green and blue are those of the screen; with 5 bits of green the top
 *      bit is the alpha.
 * Entry: the image record.
 * Exit: nothing. */
/* @implements 0x0063F778 ff7 InitDirectPageImage */
void InitDirectPageImage(TextureImage *image)
{
    int thisBlueMask;
    int greenMask;
    TextureImage *pixelFormat;
    int myRedMask;
    int alphaMask;
    int myBitsPerPixel;

    pixelFormat = (TextureImage *)((int)image + 60);
    myBitsPerPixel = 16;
    myRedMask = screenRedMask;
    greenMask = screenGreenMask;
    thisBlueMask = screenBlueMask;
    if (screenIs565) {
        alphaMask = 0;
    } else {
        alphaMask = 0x8000;
    }
    SetPixelFormatMasks(myBitsPerPixel, myRedMask, greenMask, thisBlueMask, alphaMask, pixelFormat);
    *(float *)&image->unknownOrHeight = 0.0f;
    image->hasClearColour = 1;
    *(float *)&image->hasSeeThroughColour = 0.0f;
    image->bitsPerIndex = 4;
    image->paletteIsIndexed = 8;
    image->paletteSize = 0.0f;
    image->coloursPerPalette = 8;
    *(int *)&image->paletteColours = 16;
    *(int *)&image->bitsPerPixel = 32;
    image->keepsBlack = 1;
    pixelFormat->versionOrWidth = 256;
    pixelFormat->unknownOrHeight = 256;
    *(int *)&pixelFormat->hasClearColour = 512;
    pixelFormat->isPaletted = 0;
}

/* WHAT IT DOES: Fills the image record of a texture page with palettes: 256 by 256 pixels of 8
 *      bits and all palettes of the field.
 * HOW: Two palettes are added behind those of the field: one that is all black and one that is
 *      white at half strength. Each palette also tells whether its colour 0 stands for no
 *      pixel; for the two added ones it does.
 * Entry: the image record.
 * Exit: nothing. */
/* @implements 0x0063F873 ff7 InitPalettedPageImage */
void InitPalettedPageImage(TextureImage *image)
{
    int thisBlueMask;
    u16 colour;
    u16 thePalette;
    int greenMaskHeld;
    TextureImage *pixelFormat;
    int myRedMask;
    int alphaMask;
    int myBitsPerPixel;

    pixelFormat = (TextureImage *)((int)image + 60);
    myBitsPerPixel = 8;
    myRedMask = screenRedMask;
    greenMaskHeld = screenGreenMask;
    thisBlueMask = screenBlueMask;
    if (screenIs565) {
        alphaMask = 0;
    } else {
        alphaMask = 0x8000;
    }
    SetPixelFormatMasks(myBitsPerPixel, myRedMask, greenMaskHeld, thisBlueMask, alphaMask, pixelFormat);
    image->unknownOrHeight = 1;
    image->hasPaletteFlags = 1;
    image->hasClearColour = 1;
    *(float *)&image->hasSeeThroughColour = 0.0f;
    image->bitsPerIndex = 4;
    image->paletteIsIndexed = 8;
    image->paletteSize = 0.0f;
    image->coloursPerPalette = 8;
    *(int *)&image->paletteColours = 8;
    image->paletteCount = paletteCount + 2;
    image->paletteLength = 256;
    image->sourceBits = 8;
    *(int *)&image->bitsPerPixel = 32;
    pixelFormat->versionOrWidth = 256;
    pixelFormat->unknownOrHeight = 256;
    *(int *)&pixelFormat->hasClearColour = 512;
    pixelFormat->isPaletted = 1;
    pixelFormat->bitsPerIndex = 8;
    pixelFormat->paletteIsIndexed = 0;
    *(void **)&pixelFormat->paletteSize = (void *)((paletteCount + 2) * 256);
    pixelFormat->paletteColours = (PaletteColour *)AllocateMemory((int)*(void **)&pixelFormat->paletteSize * 4, "C:\\FF7\\field\\src\\ad_tile.cpp", 300);
    image->paletteFlags = (int)AllocateMemory(paletteCount + 2, "C:\\FF7\\field\\src\\ad_tile.cpp", 302);
    for (thePalette = 0; thePalette < paletteCount; thePalette++) {
        *(u8 *)((char *)image->paletteFlags + thePalette) = paletteHasBlack[thePalette];
    }
    *(u8 *)((char *)image->paletteFlags + paletteCount) = 1;
    *(u8 *)((char *)image->paletteFlags + paletteCount + 1) = 1;
    for (thePalette = 0; thePalette < paletteCount; thePalette++) {
        for (colour = 0; colour < 256; colour++) {
            pixelFormat->paletteColours[thePalette * 256 + colour].red = paletteColours[thePalette * coloursPerPalette + colour].red;
            pixelFormat->paletteColours[thePalette * 256 + colour].green = paletteColours[thePalette * coloursPerPalette + colour].green;
            pixelFormat->paletteColours[thePalette * 256 + colour].blue = paletteColours[thePalette * coloursPerPalette + colour].blue;
            pixelFormat->paletteColours[thePalette * 256 + colour].alpha = paletteColours[thePalette * coloursPerPalette + colour].alpha;
        }
    }
    for (thePalette = 0; thePalette < 2; thePalette++) {
        if (!thePalette) {
            for (colour = 0; colour < 256; colour++) {
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].red = 0;
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].green = 0;
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].blue = 0;
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].alpha = 255;
            }
        } else {
            for (colour = 0; colour < 256; colour++) {
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].red = 255;
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].green = 255;
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].blue = 255;
                pixelFormat->paletteColours[(paletteCount + thePalette) * 256 + colour].alpha = 128;
            }
        }
    }
}

/* WHAT IT DOES: Empties the drawing lists of all texture pages for a new frame, and stops the
 *      rain.
 * HOW: Pages that did not become a texture are passed over. The marks that a page got tiles are
 *      cleared too.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x0063FE0B ff7 ResetTilePages */
void ResetTilePages(void)
{
    u16 page;

    for (page = 0; page < 42; page++) {
        if (*(int *)((char *)tilePages[page] + 12)) {
            ForgetSpriteBlocks((DrawingList *)*(int *)((char *)tilePages[page] + 8));
            ResetSprite((DrawingList *)*(int *)((char *)tilePages[page] + 8));
            *(int *)((char *)tilePages[page] + 16) = 0;
            *(int *)((char *)tilePages[page] + 20) = 0;
        }
    }
    ResetFieldRain();
}

/* WHAT IT DOES: Draws the tiles that were gathered on a range of texture pages.
 * HOW: Pages that are not used or that got no tiles in this frame are left out.
 * Entry: the graphics record, the first page, the page after the last.
 * Exit: nothing. */
/* @implements 0x0063FEBE ff7 DrawTilePages */
void DrawTilePages(GraphicsState *graphicsState, s16 firstPage, u16 endPage)
{
    u16 page;

    for (page = firstPage; page < endPage; page++) {
        if (*(int *)((char *)tilePages[page] + 12) && *(int *)((char *)tilePages[page] + 20)) {
            DrawSpriteBlocks((DrawingList *)*(int *)((char *)tilePages[page] + 8), graphicsState);
        }
    }
}

/* WHAT IT DOES: Makes a texture and a drawing list from each texture page that is used.
 * HOW: The number of a page says how it is mixed with what lies behind it. With palettes: pages
 *      0 to 14 solid, 15 to 23 added, 24 and 25 half and half. Without: 26 to 32 solid, 33 to
 *      39 added, 40 and 41 half and half. One flag for loading differs between the screens of
 *      640 and of 320 pixels.
 * Entry: the graphics record, the options for loading, which are changed.
 * Exit: 1, or 0 when a drawing list could not be made. */
/* @implements 0x0063FF3D ff7 CreateTilePageTextures */
int CreateTilePageTextures(GraphicsState *graphicsState, GraphicsLoadOptions *loadOptions)
{
    u16 page;
    int blendMode;
    int theUnusedZero;

    theUnusedZero = 0;
    ConvertTilePagesTo555();
    for (page = 0; page < 42; page++) {
        if (*(int *)((char *)tilePages[page] + 12)) {
            theUnusedZero = 0;
            if (*(u16 *)((char *)tilePages[page] + 26) == 1) {
                if (page >= 15) {
                    if (page >= 24) {
                        blendMode = 0;
                    } else {
                        blendMode = 1;
                    }
                    InitBlendLoadOptions(blendMode, loadOptions);
                    if (fieldScreenMode == 2) {
                        loadOptions->imageFlags |= 0x40;
                    } else {
                        loadOptions->imageFlags |= 0x20;
                    }
                } else {
                    InitBlendLoadOptions(4, loadOptions);
                    loadOptions->flags |= 0x20;
                    if (fieldScreenMode == 2) {
                        loadOptions->imageFlags |= 0x40;
                    } else {
                        loadOptions->imageFlags |= 0x20;
                    }
                }
            } else if (page >= 33) {
                if (page >= 40) {
                    blendMode = 0;
                } else {
                    blendMode = 1;
                }
                InitBlendLoadOptions(blendMode, loadOptions);
                loadOptions->flags |= 0x24;
                if (fieldScreenMode == 2) {
                    loadOptions->imageFlags |= 0x40;
                } else {
                    loadOptions->imageFlags |= 0x20;
                }
            } else {
                InitBlendLoadOptions(4, loadOptions);
                loadOptions->flags |= 0x24;
                if (fieldScreenMode == 2) {
                    loadOptions->imageFlags |= 0x40;
                } else {
                    loadOptions->imageFlags |= 0x20;
                }
            }
            *(int *)tilePages[page] = (int)NewTextureImage();
            if (*(u16 *)((char *)tilePages[page] + 26) == 1) {
                InitPalettedPageImage((TextureImage *)*(int *)tilePages[page]);
            } else {
                InitDirectPageImage((TextureImage *)*(int *)tilePages[page]);
            }
            *(int *)((char *)*(int *)tilePages[page] + 212) = *(int *)((char *)tilePages[page] + 4);
            loadOptions->readyImage = (TextureImage *)*(int *)tilePages[page];
            if ((page >= 15 && *(u16 *)((char *)tilePages[page] + 26) == 1) || (page >= 33 && *(u16 *)((char *)tilePages[page] + 26) == 2)) {
                *(int *)&loadOptions->readyImage->hasSeeThroughColour = 1;
            }
            *(int *)((char *)tilePages[page] + 8) = (int)CreateSprite(1, 12, loadOptions, 0, (SoftwareRenderer *)graphicsState->spriteKit);
            if (!*(int *)((char *)tilePages[page] + 8)) {
                *(int *)((char *)tilePages[page] + 8) = 0;
                return 0;
            }
            if (fieldScreenMode == 2) {
                loadOptions->imageFlags &= ~0x40;
            } else {
                loadOptions->imageFlags &= ~0x20;
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Puts the see-through tiles of the second layer at once on their drawing lists,
 *      at twice their size. Nothing is known to call it.
 * HOW: Takes each such tile once; the marks for it are not cleared here.
 * Entry: the view.
 * Exit: always 1. */
/* @implements 0x006402B8 ff7 DrawMixedLayer2Tiles */
int DrawMixedLayer2Tiles(s16 viewX, s16 viewY)
{
    s16 y;
    u16 tileNow;
    int textureHeightHere;
    int textureWidth;
    GraphicsState *graphicsState;
    s16 theX;

    graphicsState = GetGraphicsState();
    textureWidth = 0x3d800000;
    textureHeightHere = 0x3d800000;
    for (tileNow = 0; tileNow < layer2TileCount; tileNow++) {
        if (*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x103c) && !*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1048)) {
            *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1040) = 1;
            *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1048) = 1;
            theX = (*(s16 *)((char *)layer2Tiles + tileNow * 4188) + 160 - viewX) * 2;
            y = (*(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) + 120 - viewY) * 2 + 16;
            ((int (*)(int, float, float, int, int, int, int, int, int, int, int, int))AddFieldQuad)(*(int *)((char *)tilePages[*(u16 *)((char *)layer2Tiles + tileNow * 4188 + 0x1058)] + 8), (float)theX, (float)y, *(int *)((char *)layer2Tiles + tileNow * 4188 + 4), *(int *)((char *)layer2Tiles + tileNow * 4188 + 16), *(int *)((char *)layer2Tiles + tileNow * 4188 + 20), textureWidth, textureHeightHere, *(u16 *)((char *)layer2Tiles + tileNow * 4188 + 48), 0x42000000, 0x42000000, *(u16 *)((char *)tilePages[*(u16 *)((char *)layer2Tiles + tileNow * 4188 + 0x1058)] + 26));
            *(int *)((char *)tilePages[*(u16 *)((char *)layer2Tiles + tileNow * 4188 + 0x1058)] + 20) = 1;
        }
    }
    return 1;
}

/* WHAT IT DOES: Puts the visible tiles of the second layer on the lists of their texture pages.
 * HOW: Goes through the tiles in their order and takes those that lie in the view and whose
 *      state is shown. Some fields shift the layers by a few rows; that shift is added while
 *      the view is 8 or less down. On the one graphics driver with its own pages, tiles with
 *      the white palette are left out. See-through tiles go to another page than solid ones.
 * Entry: the view.
 * Exit: always 1. */
/* @implements 0x00640507 ff7 QueueLayer2Tiles */
int QueueLayer2Tiles(s16 viewX, s16 viewY)
{
    u16 index;
    s16 oneScreenY;
    u16 tileNow;
    int textureHeightHere;
    int textureWidth;
    s16 shiftX;
    s16 shiftY;
    s16 theScreenX;

    textureWidth = 0x3d800000;
    textureHeightHere = 0x3d800000;
    shiftX = (320 - viewX) * fieldPixelScale;
    shiftY = (224 - viewY) * fieldPixelScale;
    if (layerShiftY > 0 && viewY <= 8) {
        shiftY -= layerShiftY * fieldPixelScale;
    }
    for (index = 0; index < layer2TileCount; index++) {
        tileNow = *(s16 *)((char *)layer2Order + index * 4);
        if (*(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) > viewY - 256 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) < viewY && (*(s16 *)((char *)layer2Tiles + tileNow * 4188) > viewX - 336 && (*(s16 *)((char *)layer2Tiles + tileNow * 4188) < viewX && (!*(u8 *)((char *)layer2Tiles + tileNow * 4188 + 52) || *(u8 *)((char *)layer2Tiles + tileNow * 4188 + 53) & tileGroupStates[*(u8 *)((char *)layer2Tiles + tileNow * 4188 + 52)]))))) {
            *(int *)((char *)layer2Tiles + tileNow * 4188 + 0x1040) = 1;
            theScreenX = *(s16 *)((char *)layer2Tiles + tileNow * 4188) * fieldPixelScale + shiftX;
            oneScreenY = *(s16 *)((char *)layer2Tiles + tileNow * 4188 + 2) * fieldPixelScale + shiftY;
            if (fieldDriverKind && *(u16 *)((char *)layer2Tiles + tileNow * 4188 + 48) == paletteCount + 1) {
                continue;
            }
            if (!*(int *)((char *)layer2Tiles + tileNow * 4188 + 0x103c)) {
                QueueTile((float)theScreenX, (float)oneScreenY, *(int *)((char *)layer2Tiles + tileNow * 4188 + 4), *(int *)((char *)layer2Tiles + tileNow * 4188 + 16), *(int *)((char *)layer2Tiles + tileNow * 4188 + 20), (void *)*(u16 *)((char *)layer2Tiles + tileNow * 4188 + 48), *(u16 *)((char *)layer2Tiles + tileNow * 4188 + 0x1056));
            } else {
                QueueTile((float)theScreenX, (float)oneScreenY, *(int *)((char *)layer2Tiles + tileNow * 4188 + 4), *(int *)((char *)layer2Tiles + tileNow * 4188 + 16), *(int *)((char *)layer2Tiles + tileNow * 4188 + 20), (void *)*(u16 *)((char *)layer2Tiles + tileNow * 4188 + 48), *(u16 *)((char *)layer2Tiles + tileNow * 4188 + 0x1058));
            }
        }
    }
    return 1;
}

/* WHAT IT DOES: Puts the visible tiles of the first layer on the lists of their texture pages.
 * HOW: All of them lie at the depth 0.9997, behind the models. The shift of some fields is
 *      added while the view is 6 or less down.
 * Entry: the view.
 * Exit: always 1. */
/* @implements 0x006408F4 ff7 QueueLayer1Tiles */
int QueueLayer1Tiles(s16 viewX, s16 viewY)
{
    u16 index;
    s16 oneScreenY;
    u16 tileNow;
    int textureHeightHere;
    int textureWidth;
    s16 shiftX;
    s16 shiftY;
    s16 theScreenX;

    textureWidth = 0x3d800000;
    textureHeightHere = 0x3d800000;
    shiftX = (320 - viewX) * fieldPixelScale;
    shiftY = (224 - viewY) * fieldPixelScale;
    if (layerShiftY > 0 && viewY <= 6) {
        shiftY -= layerShiftY * fieldPixelScale;
    }
    for (index = 0; index < layer1TileCount; index++) {
        tileNow = *(s16 *)((char *)layer1Order + index * 4);
        *(int *)((char *)layer1Tiles + tileNow * 4188 + 0x1044) = 1;
        if (*(s16 *)((char *)layer1Tiles + tileNow * 4188 + 2) > viewY - 256 && (*(s16 *)((char *)layer1Tiles + tileNow * 4188 + 2) < viewY && (*(s16 *)((char *)layer1Tiles + tileNow * 4188) > viewX - 336 && *(s16 *)((char *)layer1Tiles + tileNow * 4188) < viewX))) {
            theScreenX = *(s16 *)((char *)layer1Tiles + tileNow * 4188) * fieldPixelScale + shiftX;
            oneScreenY = *(s16 *)((char *)layer1Tiles + tileNow * 4188 + 2) * fieldPixelScale + shiftY;
            QueueTile((float)theScreenX, (float)oneScreenY, 0x3f7fec57, *(int *)((char *)layer1Tiles + tileNow * 4188 + 16), *(int *)((char *)layer1Tiles + tileNow * 4188 + 20), (void *)*(u16 *)((char *)layer1Tiles + tileNow * 4188 + 48), *(u16 *)((char *)layer1Tiles + tileNow * 4188 + 0x1056));
        }
    }
    return 1;
}

/* WHAT IT DOES: Does nothing. Nothing is known to call it.
 * HOW: The function only gives its result.
 * Entry: nothing.
 * Exit: always 1. */
/* @implements 0x00640B58 ff7 TileStepStub */
int TileStepStub(void)
{
    return 1;
}

/* WHAT IT DOES: Moves the middle of the screen when the shift of the screen has changed, as it
 *      does while the screen shakes.
 * HOW: Compares the shift with that of the frame before, stores it and sets the middle of the
 *      view, times the size of a pixel of the field.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x00640B62 ff7 ApplyFieldScreenShift */
void ApplyFieldScreenShift(void)
{
    if (lastScreenShiftX != screenShiftX || lastScreenShiftY != screenShiftY) {
        lastScreenShiftX = screenShiftX;
        lastScreenShiftY = screenShiftY;
        PsxSetScreenCentre(screenShiftX * fieldPixelScale, screenShiftY * fieldPixelScale);
    }
}

/* WHAT IT DOES: Gathers the visible tiles of all four layers and puts them on the drawing lists
 *      of their texture pages.
 * HOW: Takes the layers in the order 3, 1, 2, 4. The third and the fourth have their own view.
 * Entry: the view.
 * Exit: always 1. */
/* @implements 0x00640BCD ff7 BuildFieldTileLists */
int BuildFieldTileLists(s16 viewX, s16 viewY)
{
    QueueLayer3Tiles(layer3ViewX, layer3ViewY);
    if (layer1Loaded) {
        QueueLayer1Tiles(viewX, viewY);
    }
    if (layer2Loaded) {
        QueueLayer2Tiles(viewX, viewY);
    }
    QueueLayer4Tiles(layer4ViewX, layer4ViewY);
    WriteQueuedTiles();
    return 1;
}

/* WHAT IT DOES: Puts the tiles of the third layer, mostly a sky or another far background, on
 *      the lists of their texture pages.
 * HOW: The layer repeats: a tile outside the view is moved by the layer's width or height to
 *      the other side. A depth of 0xFFF or more puts the layer behind everything. Tiles whose
 *      state is hidden are left out; whether a tile is in the view is not looked at again.
 * Entry: the view of this layer.
 * Exit: 1, or 0 when there is no third layer; layer3Drawn is 1. */
/* @implements 0x00640C40 ff7 QueueLayer3Tiles */
int QueueLayer3Tiles(s16 viewX, s16 viewY)
{
    u16 index;
    s16 curY;
    float thisDepth;
    u16 ownTile;
    int textureHeightHere;
    int textureWidth;
    s16 shiftX;
    s16 shiftY;
    s16 theX;

    if (!layer3Loaded) {
        return 0;
    }
    textureWidth = 0x3e000000;
    textureHeightHere = 0x3e000000;
    shiftX = (320 - viewX) * fieldPixelScale;
    shiftY = (224 - viewY) * fieldPixelScale;
    if (layer3Depth >= 0xfff) {
        thisDepth = 0.9998f;
    } else {
        thisDepth = FieldDepthToZ((PsxTurnMatrix *)&fieldCamera[0].x, layer3Depth, 0, 0);
    }
    for (index = 0; index < layer3TileCount; index++) {
        ownTile = *(s16 *)((char *)layer3Order + index * 4);
        theX = layer3Tiles[ownTile].x;
        curY = layer3Tiles[ownTile].y;
        if (curY <= viewY - 256 || curY >= viewY) {
            if (curY < viewY - 112) {
                curY += fieldTriggers->layer3Height;
            } else {
                curY -= fieldTriggers->layer3Height;
            }
        }
        if (theX <= viewX - 352 || theX >= viewX) {
            if (theX < viewX - 160) {
                theX += fieldTriggers->layer3Width;
            } else {
                theX -= fieldTriggers->layer3Width;
            }
        }
        if (!layer3Tiles[ownTile].stateGroup || layer3Tiles[ownTile].stateMask & tileGroupStates[layer3Tiles[ownTile].stateGroup]) {
            layer3Tiles[ownTile].drawn = 1;
            theX = theX * fieldPixelScale + shiftX;
            curY = curY * fieldPixelScale + shiftY;
            if (!layer3Tiles[ownTile].blends) {
                QueueTile((float)theX, (float)curY, *(int *)&thisDepth, *(int *)((char *)layer3Tiles + ownTile * 4188 + 16), *(int *)((char *)layer3Tiles + ownTile * 4188 + 20), (void *)layer3Tiles[ownTile].palette, layer3Tiles[ownTile].page);
            } else {
                QueueTile((float)theX, (float)curY, *(int *)&thisDepth, *(int *)((char *)layer3Tiles + ownTile * 4188 + 16), *(int *)((char *)layer3Tiles + ownTile * 4188 + 20), (void *)layer3Tiles[ownTile].palette, layer3Tiles[ownTile].blendPage);
            }
        }
    }
    layer3Drawn = 1;
    return 1;
}

/* WHAT IT DOES: Puts the tiles of the fourth layer, mostly light or mist in front, on the lists
 *      of their texture pages.
 * HOW: The layer repeats like the third one. Tiles that are still outside the view across, or
 *      whose state is hidden, are left out, and on the one graphics driver with its own pages
 *      those with the white palette.
 * Entry: the view of this layer.
 * Exit: 1, or 0 when there is no fourth layer; layer4Drawn is 1. */
/* @implements 0x00641003 ff7 QueueLayer4Tiles */
int QueueLayer4Tiles(s16 viewX, s16 viewY)
{
    u16 index;
    s16 curY;
    float thisDepth;
    u16 ownTile;
    int textureHeightHere;
    int textureWidth;
    s16 shiftX;
    s16 shiftY;
    s16 theX;

    if (!layer4Loaded) {
        return 0;
    }
    textureWidth = 0x3e000000;
    textureHeightHere = 0x3e000000;
    shiftX = (320 - viewX) * fieldPixelScale;
    shiftY = (224 - viewY) * fieldPixelScale;
    thisDepth = FieldDepthToZ((PsxTurnMatrix *)&fieldCamera[0].x, layer4Depth, 0, 0);
    for (index = 0; index < layer4TileCount; index++) {
        ownTile = *(s16 *)((char *)layer4Order + index * 4);
        theX = layer4Tiles[ownTile].x;
        curY = layer4Tiles[ownTile].y;
        if (curY <= viewY - 256 || curY >= viewY) {
            if (curY < viewY) {
                curY += fieldTriggers->layer4Height;
            } else {
                curY -= fieldTriggers->layer4Height;
            }
        }
        if (theX <= viewX - 352 || theX >= viewX) {
            if (theX < viewX - 160) {
                theX += fieldTriggers->layer4Width;
            } else {
                theX -= fieldTriggers->layer4Width;
            }
        }
        if (theX > viewX - 352 && (theX < viewX && (!layer4Tiles[ownTile].stateGroup || layer4Tiles[ownTile].stateMask & tileGroupStates[layer4Tiles[ownTile].stateGroup]))) {
            layer4Tiles[ownTile].drawn = 1;
            theX = theX * fieldPixelScale + shiftX;
            curY = curY * fieldPixelScale + shiftY;
            if (fieldDriverKind && layer4Tiles[ownTile].palette == paletteCount + 1) {
                continue;
            }
            if (!layer4Tiles[ownTile].blends) {
                QueueTile((float)theX, (float)curY, *(int *)&thisDepth, *(int *)((char *)layer4Tiles + ownTile * 4188 + 16), *(int *)((char *)layer4Tiles + ownTile * 4188 + 20), (void *)layer4Tiles[ownTile].palette, layer4Tiles[ownTile].page);
            } else {
                QueueTile((float)theX, (float)curY, *(int *)&thisDepth, *(int *)((char *)layer4Tiles + ownTile * 4188 + 16), *(int *)((char *)layer4Tiles + ownTile * 4188 + 20), (void *)layer4Tiles[ownTile].palette, layer4Tiles[ownTile].blendPage);
            }
        }
    }
    layer4Drawn = 1;
    return 1;
}
