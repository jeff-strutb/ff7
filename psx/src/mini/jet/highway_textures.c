/* The same code as mini/highway/textures.c, with the addresses of jet (tools/clone.py). */
#include "ff7.h"
typedef struct {
    u32 mode;
    RECT *clutPlace;
    u32 *clut;
    RECT *pixelPlace;
    u32 *pixels;
} TimImage;
extern s32 LoadImage(RECT *place, u32 *data);
extern s32 OpenTIM(u32 *file);
extern TimImage *ReadTIM(TimImage *image);
extern void LoadCoasterPictureFile(u32 *file);

/*
 * @routine jet 800A27F0 LoadCoasterPictureFile
 * WHAT IT DOES: loads a picture file into the picture memory.
 * HOW: all its pictures one after another, each palette before its picture.
 * Entry: file = the file. Exit: nothing.
 */
void LoadCoasterPictureFile(u32 *file)
{
    TimImage image;

    OpenTIM(file);
    while (ReadTIM(&image)) {
        if (image.clut) {
            LoadImage(image.clutPlace, image.clut);
        }
        if (image.pixels) {
            LoadImage(image.pixelPlace, image.pixels);
        }
    }
}
