/* The background of a field: 16 by 16 and 32 by 32 tiles in four layers. */
#include "ff7.h"
#include "field_loop.h"

/* The tile map holds runs of tiles in lists of three numbers: a height, or MODE or END; the first tile; the count. */
#define END 0x7FFF
#define MODE 0x7FFE             /* change the texture page */

typedef struct { s16 x, y; u8 u, v; u16 clut; } FirstLayerTile;
typedef struct { s16 x, y; u8 u, v; u16 clut; u16 page; u16 depth; u8 group, state; } SecondLayerTile;
typedef struct { s16 x, y; u8 u, v; u16 clut; u8 group, state; } BigTile;

typedef struct {
    s32 firstLayer;             /* 0x00  where the parts begin */
    s32 pages;                  /* 0x04 */
    s32 secondLayer;            /* 0x08 */
    s32 bigTiles;               /* 0x0C */
    s16 runs[1];                /* 0x10 */
} TileMap;

extern TileMap **tile_section;
extern BigTile *big_tile_source;
extern s16 layer2_mode_shift;
extern s16 layer2_mode_count;
extern s16 smallTileCount;
extern DVECTOR layer2_view;
extern DVECTOR layer3_view;
extern DVECTOR layer4_view;
extern FieldTriggers *field_lines;
extern FieldState field_state;

void SetDrawMode(DR_MODE *mode, s32 dfe, s32 dtd, s32 tpage, RECT *window);
void SetSprt(SPRT *sprite);
void SetSprt16(SPRT_16 *sprite);
void SetShadeTex(void *primitive, s32 on);
void SetSemiTrans(void *primitive, s32 on);

/*
 * @routine field 800A3020 BackgroundTilesMake
 * WHAT IT DOES: Makes the sprites of all the background's tiles for one of the two pictures.
 * HOW: Goes through the four layers of the tile map. Layer 1 changes its texture page between runs; in layer 2 every
 *      tile has a drawing mode of its own, and its depth is kept in the sprite's red and green, which do not show;
 *      layers 3 and 4 are of 32 by 32 and get the number of their first tile written into each run. The states in
 *      which a tile shows go to a list beside the sprites.
 * Entry: where the 16 by 16 sprites, the 32 by 32 sprites, the states and the drawing modes go.
 * Exit: layer2_mode_shift what to take off a tile's number for its mode, layer2_mode_count the modes before layer 3's and
 *      smallTileCount the tiles before layer 3's.
 */
void BackgroundTilesMake(SPRT_16 *tile, SPRT *big, TileState *state, DR_MODE *mode)
{
    s16 *run;
    FirstLayerTile *first;
    SecondLayerTile *second;
    u16 *page;
    s16 count = 0;
    s16 big_count = 0;
    s16 n;

    layer2_mode_shift = 0;
    layer2_mode_count = 0;
    run = (*tile_section)->runs;
    first = (FirstLayerTile *)((u8 *)*tile_section + (*tile_section)->firstLayer);
    page = (u16 *)((u8 *)*tile_section + (*tile_section)->pages);
    while (1) {
        if (run[0] == END) {
            run++;
            break;
        }
        if (run[0] == MODE) {
            SetDrawMode(mode, 0, 1, *page++, 0);
            layer2_mode_shift++;
            mode++;
        } else {
            n = run[2];
            while (n != 0) {
                SetSprt16(tile);
                SetShadeTex(tile, 1);
                SetSemiTrans(tile, 0);
                tile->r0 = 128;
                tile->g0 = 128;
                tile->b0 = 128;
                tile->x0 = first->x;
                tile->y0 = first->y;
                tile->u0 = first->u;
                tile->v0 = first->v;
                tile->clut = first->clut;
                first++;
                tile++;
                state++;
                n--;
                count++;
            }
        }
        run += 3;
    }
    layer2_mode_shift = count - layer2_mode_shift;
    second = (SecondLayerTile *)((u8 *)*tile_section + (*tile_section)->secondLayer);
    while (1) {
        if (run[0] == END) {
            run++;
            break;
        }
        n = run[2];
        while (n != 0) {
            SetDrawMode(mode, 0, 1, second->page, 0);
            layer2_mode_count++;
            SetSprt16(tile);
            SetShadeTex(tile, 1);
            mode++;
            if ((second->group & 0x80) == 0) {
                SetSemiTrans(tile, 0);
            } else {
                SetSemiTrans(tile, 1);
            }
            tile->r0 = second->depth;
            tile->g0 = second->depth >> 8;
            tile->b0 = 128;
            tile->x0 = second->x;
            tile->y0 = second->y;
            tile->u0 = second->u;
            tile->v0 = second->v;
            tile->clut = second->clut;
            state->group = second->group;
            state->state = second->state;
            second++;
            tile++;
            state++;
            n--;
            count++;
        }
        run += 3;
    }
    smallTileCount = count;
    big_tile_source = (BigTile *)((u8 *)*tile_section + (*tile_section)->bigTiles);
    while (1) {
        if (run[0] == END) {
            run++;
            break;
        }
        if (run[0] == MODE) {
            SetDrawMode(mode, 0, 1, *page, 0);
            mode++;
            page++;
        } else {
            run[1] = big_count;
            n = run[2];
            while (n != 0) {
                SetSprt(big);
                SetShadeTex(big, 1);
                if ((big_tile_source->group & 0x80) == 0) {
                    SetSemiTrans(big, 0);
                } else {
                    SetSemiTrans(big, 1);
                }
                big->r0 = 128;
                big->g0 = 128;
                big->b0 = 128;
                big->x0 = big_tile_source->x;
                big->y0 = big_tile_source->y;
                big->u0 = big_tile_source->u;
                big->v0 = big_tile_source->v;
                big->w = 32;
                big->h = 32;
                big->clut = big_tile_source->clut;
                state->group = big_tile_source->group;
                state->state = big_tile_source->state;
                big_tile_source++;
                big++;
                state++;
                n--;
                big_count++;
            }
        }
        run += 3;
    }
    while (1) {
        if (run[0] == END) {
            run++;
            break;
        }
        if (run[0] == MODE) {
            SetDrawMode(mode, 0, 1, *page, 0);
            mode++;
            page++;
        } else {
            run[1] = big_count;
            n = run[2];
            while (n != 0) {
                SetSprt(big);
                SetShadeTex(big, 1);
                if ((big_tile_source->group & 0x80) == 0) {
                    SetSemiTrans(big, 0);
                } else {
                    SetSemiTrans(big, 1);
                }
                big->r0 = 128;
                big->g0 = 128;
                big->b0 = 128;
                big->x0 = big_tile_source->x;
                big->y0 = big_tile_source->y;
                big->u0 = big_tile_source->u;
                big->v0 = big_tile_source->v;
                big->w = 32;
                big->h = 32;
                big->clut = big_tile_source->clut;
                state->group = big_tile_source->group;
                state->state = big_tile_source->state;
                big_tile_source++;
                big++;
                state++;
                n--;
                big_count++;
            }
        }
        run += 3;
    }
}

/*
 * @routine field 800A364C BackgroundTilesList
 * WHAT IT DOES: Lists the background's tiles that lie on the screen for drawing.
 * HOW: Layer 1 goes last in the table, behind everything. Tiles of layer 2 go each to its own depth, with the mode in
 *      front of them. Layers 3 and 4 have one depth each; tiles that left the screen come back in at the other side,
 *      a layer's width or height away. The drawing area of each lies around them, so that it can scroll by itself.
 *      A tile that belongs to a group shows only while the group is in its state. A list is drawn from its last entry
 *      to its first, so what is put in last comes first.
 * Entry: the buffer of the picture. Exit: the tiles of layers 3 and 4 may have moved.
 */
void BackgroundTilesList(FieldBuffer *buffer)
{
    s16 *run;
    s16 i, n;
    s32 states;                 /* the states of its group in which a tile shows */
    s32 depth;

    run = (*tile_section)->runs;
    while (1) {
        if (run[0] == END) {
            run++;
            break;
        }
        if (run[0] == MODE) {
            addPrim(&buffer->ot[0xFFF], &buffer->tileModes[run[1]]);
        } else if (run[0] > layer2_view.vy - 256 && run[0] < layer2_view.vy) {
            i = run[1];
            n = run[2];
            while (n != 0) {
                if (buffer->tiles[i].x0 > layer2_view.vx - 336 && buffer->tiles[i].x0 < layer2_view.vx) {
                    addPrim(&buffer->ot[0xFFF], &buffer->tiles[i]);
                }
                n--;
                i++;
            }
        }
        run += 3;
    }
    while (1) {
        if (run[0] == END) {
            run++;
            break;
        }
        if (run[0] > layer2_view.vy - 256 && run[0] < layer2_view.vy) {
            i = run[1];
            n = run[2];
            while (n != 0) {
                if (buffer->tiles[i].x0 > layer2_view.vx - 336 && buffer->tiles[i].x0 < layer2_view.vx) {
                    if ((buffer->tileStates[i].group & 0x3F) != 0) {
                        states = buffer->tileStates[i].state;
                        if (field_state.tileGroupStates[buffer->tileStates[i].group & 0x3F] & states) {
                            depth = buffer->tiles[i].r0 + (buffer->tiles[i].g0 << 8);
                            addPrim(&buffer->ot[depth], &buffer->tiles[i]);
                            addPrim(&buffer->ot[depth], &buffer->tileModes[i - layer2_mode_shift]);
                        }
                    } else {
                        depth = buffer->tiles[i].r0 + (buffer->tiles[i].g0 << 8);
                        addPrim(&buffer->ot[depth], &buffer->tiles[i]);
                        addPrim(&buffer->ot[depth], &buffer->tileModes[i - layer2_mode_shift]);
                    }
                }
                n--;
                i++;
            }
        }
        run += 3;
    }
    addPrim(&buffer->ot[field_state.layer3Depth], &buffer->afterLayer3Env);
    while (1) {
        if (run[0] == END) {
            addPrim(&buffer->ot[field_state.layer3Depth], &buffer->layer3Env);
            run++;
            break;
        }
        if (run[0] == MODE) {
            addPrim(&buffer->ot[field_state.layer3Depth], &buffer->tileModes[run[1] + layer2_mode_count]);
        } else {
            i = run[1];
            n = run[2];
            while (n != 0) {
                if (buffer->bigTiles[i].x0 <= layer3_view.vx - 352 || buffer->bigTiles[i].x0 >= layer3_view.vx) {
                    if (buffer->bigTiles[i].x0 < layer3_view.vx - 160) {
                        buffer->bigTiles[i].x0 += field_lines->layer3Width;
                    } else {
                        buffer->bigTiles[i].x0 -= field_lines->layer3Width;
                    }
                }
                if (buffer->bigTiles[i].y0 <= layer3_view.vy - 256 || buffer->bigTiles[i].y0 >= layer3_view.vy) {
                    if (buffer->bigTiles[i].y0 < layer3_view.vy - 112) {
                        buffer->bigTiles[i].y0 += field_lines->layer3Height;
                    } else {
                        buffer->bigTiles[i].y0 -= field_lines->layer3Height;
                    }
                }
                if ((buffer->tileStates[i + smallTileCount].group & 0x3F) != 0) {
                    states = buffer->tileStates[i + smallTileCount].state;
                    if (field_state.tileGroupStates[buffer->tileStates[i + smallTileCount].group & 0x3F] & states) {
                        addPrim(&buffer->ot[field_state.layer3Depth], &buffer->bigTiles[i]);
                    }
                } else {
                    addPrim(&buffer->ot[field_state.layer3Depth], &buffer->bigTiles[i]);
                }
                n--;
                i++;
            }
        }
        run += 3;
    }
    addPrim(&buffer->ot[field_state.layer4Depth], &buffer->afterLayer4Env);
    while (1) {
        if (run[0] == END) {
            addPrim(&buffer->ot[field_state.layer4Depth], &buffer->layer4Env);
            break;
        }
        if (run[0] == MODE) {
            addPrim(&buffer->ot[field_state.layer4Depth], &buffer->tileModes[run[1] + layer2_mode_count]);
        } else {
            i = run[1];
            n = run[2];
            while (n != 0) {
                if (buffer->bigTiles[i].x0 <= layer4_view.vx - 352 || buffer->bigTiles[i].x0 >= layer4_view.vx) {
                    if (buffer->bigTiles[i].x0 < layer4_view.vx - 160) {
                        buffer->bigTiles[i].x0 += field_lines->layer4Width;
                    } else {
                        buffer->bigTiles[i].x0 -= field_lines->layer4Width;
                    }
                }
                if (buffer->bigTiles[i].y0 <= layer4_view.vy - 256 || buffer->bigTiles[i].y0 >= layer4_view.vy) {
                    if (buffer->bigTiles[i].y0 < layer4_view.vy - 112) {
                        buffer->bigTiles[i].y0 += field_lines->layer4Height;
                    } else {
                        buffer->bigTiles[i].y0 -= field_lines->layer4Height;
                    }
                }
                if (buffer->bigTiles[i].x0 > layer4_view.vx - 352 && buffer->bigTiles[i].x0 < layer4_view.vx) {
                    if ((buffer->tileStates[i + smallTileCount].group & 0x3F) != 0) {
                        states = buffer->tileStates[i + smallTileCount].state;
                        if (field_state.tileGroupStates[buffer->tileStates[i + smallTileCount].group & 0x3F] & states) {
                            addPrim(&buffer->ot[field_state.layer4Depth], &buffer->bigTiles[i]);
                        }
                    } else {
                        addPrim(&buffer->ot[field_state.layer4Depth], &buffer->bigTiles[i]);
                    }
                }
                n--;
                i++;
            }
        }
        run += 3;
    }
}
