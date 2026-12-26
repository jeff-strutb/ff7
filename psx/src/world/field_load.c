/* The same code as field/field_load.c, with the addresses of world (tools/clone.py). */
#include "ff7.h"
typedef struct { s16 w, h, x, y; s32 data_at; } TextureEntry;
typedef struct {
    u32 unk00;
    u8 count;                   /* 0x04 */
    u8 more_high;               /* 0x05 */
    u16 more_low;               /* 0x06 */
    TextureEntry entries[1];    /* 0x08 */
} Textures;
void LoadImage(RECT *rect, void *data);
void ModelTexturesSend(Textures *textures);

/*
 * @routine world 800C0808 ModelTexturesSend
 * WHAT IT DOES: Sends the pictures of a model file to video memory.
 * HOW: Each entry has its place and size, and the place of its data in the file.
 * Entry: the file's picture part. Exit: nothing.
 */
void ModelTexturesSend(Textures *textures)
{
    TextureEntry *entries = textures->entries;
    RECT rect;
    u32 count = textures->count;
    u32 i;

    for (i = 0; i < count; i++) {
        rect.x = entries[i].x;
        rect.y = entries[i].y;
        rect.w = entries[i].w;
        rect.h = entries[i].h;
        LoadImage(&rect, (u8 *)textures + entries[i].data_at);
    }
}
