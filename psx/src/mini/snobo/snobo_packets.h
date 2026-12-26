/* A square with a picture on it as a packet of the snowboard game, in whole words, and what fills packets. */
#ifndef SNOBO_PACKETS_H
#define SNOBO_PACKETS_H

typedef struct {
    u32 tag;
    u32 colour;
    s32 xy0;
    u32 picture0;               /* place in the page, then the palette */
    s32 xy1;
    u32 picture1;               /* place in the page, then the page */
    s32 xy2;
    u32 picture2;
    s32 xy3;
    u32 picture3;
} PictureSquare;

/* Puts a grey into a word of a packet, with the command in the highest byte. */
#define SET_GREY(word, command, shade) { \
    u32 high = (shade) << 16; \
    u32 low = (shade) << 8 | (command) << 24; \
    (word) = high | low | (shade); \
}

#define PACK_XY(x, y) ((y) << 16 | (u16)(x))

/* The number of a texture page. The graphics chip of the first consoles has another order of the bits. */
#define GET_PAGE(kind, blend, x, y) ((GetGraphType() == 1 || GetGraphType() == 2) ? \
    ((kind) & 3) << 9 | ((blend) & 3) << 7 | ((y) & 0x300) >> 3 | ((x) & 0x3FF) >> 6 : \
    ((kind) & 3) << 7 | ((blend) & 3) << 5 | ((y) & 0x100) >> 4 | ((x) & 0x3FF) >> 6 | ((y) & 0x200) << 2)

#endif
