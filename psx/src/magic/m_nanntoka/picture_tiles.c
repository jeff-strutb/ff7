/* The last picture of Pandora's Box breaks into tiles that fly at the player. */
#include "pandora.h"
#include "gte.h"

/* Where a picture's left and right edge are in the texture. */
typedef struct {
    u32 left;                   /* 00 */
    u32 right;                  /* 04 */
} PictureEdges;

extern PictureEdges pandoras_box_picture_edges[];
extern PictureTile pandoras_box_tiles[TILE_ROWS][TILE_COLUMNS];
extern SVECTOR pandoras_box_tile_turns[TILE_TURNS];
extern SVECTOR pandoras_box_tile_turn_steps[TILE_TURNS];

/* Two points, or a point in the texture and the halfword after it, set as one word. */
#define setPoint0(p, w) (*(u32 *)&(p)->x0 = (w))
#define setPoint1(p, w) (*(u32 *)&(p)->x1 = (w))
#define setPoint2(p, w) (*(u32 *)&(p)->x2 = (w))
#define setPoint3(p, w) (*(u32 *)&(p)->x3 = (w))
#define setTexture0(p, w) (*(u32 *)&(p)->u0 = (w))
#define setTexture1(p, w) (*(u32 *)&(p)->u1 = (w))
#define setTexture2(p, w) (*(u32 *)&(p)->u2 = (w))
#define setTexture3(p, w) (*(u32 *)&(p)->u3 = (w))

/*
 * @routine m_nanntoka 801B008C CopyPandorasBoxPicture
 * WHAT IT DOES: Copies the picture that was just drawn into the texture memory.
 * HOW: Four copy commands: the left 240 columns go to a page of their own, the 80 on the right in three parts under each other beside it, the way
 *      the tiles look for them.
 * Entry: which place in the order of depth the commands get. Exit: the packet pointer moves on.
 */
void CopyPandorasBoxPicture(s32 depth)
{
    PictureMove *move;
    RECT *shown;
    s16 left;
    s16 top;
    s16 upper;

    move = pandoras_box_packet_pointer;
    setlen(&move[0], 5);
    setcode(&move[0], 1);
    setlen(&move[1], 5);
    setcode(&move[1], 1);
    setlen(&move[2], 5);
    setcode(&move[2], 1);
    setlen(&move[3], 5);
    setcode(&move[3], 1);
    move[0].code[1] = 0x80000000;
    move[1].code[1] = 0x80000000;
    move[2].code[1] = 0x80000000;
    move[3].code[1] = 0x80000000;
    shown = (RECT *)&battle_frame->screen[0x5C];
    left = shown->x;
    move[0].fromX = left;
    move[1].fromX = move[2].fromX = move[3].fromX = left + 240;
    top = shown->y;
    move[0].width = 240;
    move[1].width = move[2].width = move[3].width = 80;
    move[0].fromY = move[1].fromY = top;
    upper = move[1].fromY;
    move[2].fromY = upper + 56;
    move[3].fromY = upper + 112;
    move[0].height = 168;
    move[1].height = move[2].height = move[3].height = 56;
    move[0].toX = move[1].toX = 768;
    move[2].toX = 848;
    move[3].toX = 928;
    move[0].toY = 0;
    move[1].toY = move[2].toY = move[3].toY = 168;
    addPrim(&battle_frame->depths[depth], &move[0]);
    addPrim(&battle_frame->depths[depth], &move[1]);
    addPrim(&battle_frame->depths[depth], &move[2]);
    addPrim(&battle_frame->depths[depth], &move[3]);
    pandoras_box_packet_pointer = move + 4;
}

/*
 * @routine m_nanntoka 801B0240 CutPandorasBoxTiles
 * WHAT IT DOES: Cuts the last picture into 21 rows of 40 tiles and gives each one its place, its flight and its part of the texture.
 * HOW: The tiles stand where they were on the screen, at four times the screen's distance. Those further out fly further out, all of them towards
 *      the player, the upper ones faster. The ten columns on the right are in another place of the texture, in three parts of seven rows. There
 *      are 15 turns that the tiles share; each next one may be faster.
 * Entry: nothing. Exit: the tiles and the turns.
 */
void CutPandorasBoxTiles(void)
{
    s32 middleX;
    s32 middleY;
    s32 distance;
    s32 column;
    s32 row;
    s32 page;
    s32 number;
    s32 most;
    s32 range;

    page = GetTPage(2, 0, 768, 0) << 16;
    distance = ReadGeomScreen() * 4;
    ReadGeomOffset(&middleX, &middleY);
    for (row = 0; row < TILE_ROWS; row++) {
        for (column = 0; column < TILE_COLUMNS; column++) {
            pandoras_box_tiles[row][column].z = distance;
            pandoras_box_tiles[row][column].x = column * 8 + 4 - middleX;
            pandoras_box_tiles[row][column].y = row * 8 + 4 - middleY;
            pandoras_box_tiles[row][column].turn = rand() % TILE_TURNS;
            number = rand();
            pandoras_box_tiles[row][column].stepY = (row - 24) * 2 - (number & 3);
            pandoras_box_tiles[row][column].stepX = (column - 20) * 2 - (column - 20 >> 1);
            number %= 5;
            pandoras_box_tiles[row][column].stepZ = -(((32 - row) << 1) * number);
            pandoras_box_tiles[row][column].corner0 = row << 11 | column << 3;
            pandoras_box_tiles[row][column].corner1 = pandoras_box_tiles[row][column].corner0 + 8 | page;
        }
    }
    row = 0;
    for (number = 21; row < 7; row++, number++) {
        column = 30;
        for (page = 0; column < TILE_COLUMNS; column++, page++) {
            pandoras_box_tiles[row][column].corner0 = number << 11 | page << 3;
            pandoras_box_tiles[row][column].corner1 &= 0xFFFF0000;
            pandoras_box_tiles[row][column].corner1 |= pandoras_box_tiles[row][column].corner0 + 8;
        }
    }
    row = 7;
    for (number = 21; row < 14; row++, number++) {
        column = 30;
        for (page = 10; column < TILE_COLUMNS; column++, page++) {
            pandoras_box_tiles[row][column].corner0 = number << 11 | page << 3;
            pandoras_box_tiles[row][column].corner1 &= 0xFFFF0000;
            pandoras_box_tiles[row][column].corner1 |= pandoras_box_tiles[row][column].corner0 + 8;
        }
    }
    row = 14;
    for (number = 21; row < 21; row++, number++) {
        column = 30;
        for (page = 20; column < TILE_COLUMNS; column++, page++) {
            pandoras_box_tiles[row][column].corner0 = number << 11 | page << 3;
            pandoras_box_tiles[row][column].corner1 &= 0xFFFF0000;
            pandoras_box_tiles[row][column].corner1 |= pandoras_box_tiles[row][column].corner0 + 8;
        }
    }
    for (row = 0; row < TILE_TURNS; row++) {
        pandoras_box_tile_turns[row].vx = pandoras_box_tile_turns[row].vy = pandoras_box_tile_turns[row].vz = 0;
        most = row * 48 + 72;
        range = most * 2;
        pandoras_box_tile_turn_steps[row].vx = rand() % range - most;
        pandoras_box_tile_turn_steps[row].vy = rand() % range - most;
        pandoras_box_tile_turn_steps[row].vz = rand() % range - most;
    }
}

/*
 * @routine m_nanntoka 801B079C DrawPandorasBoxTiles
 * WHAT IT DOES: Draws the tiles of the broken picture and moves them on.
 * HOW: The 15 turns go on first and give a matrix each. A tile is a square about its own middle. It falls a little faster in every frame and its
 *      speed towards the player goes down by a sixteenth. One that is too near or too far out is left out.
 * Entry: the working memory. Exit: the packet pointer moves on.
 */
void DrawPandorasBoxTiles(TileWork *work)
{
    POLY_FT4 *packet;
    s32 row;
    s32 column;
    s32 number;

    work->corners[0].vx = -16;
    work->corners[0].vy = -16;
    work->corners[0].vz = 0;
    work->corners[1].vx = 16;
    work->corners[1].vy = -16;
    work->corners[1].vz = 0;
    work->corners[2].vx = -16;
    work->corners[2].vy = 16;
    work->corners[2].vz = 0;
    work->corners[3].vx = 16;
    work->corners[3].vy = 16;
    work->corners[3].vz = 0;
    for (row = 0; row < TILE_TURNS; row++) {
        RotMatrix(&pandoras_box_tile_turns[row], &work->turned[row]);
        if (!battle_paused) {
            pandoras_box_tile_turns[row].vx += pandoras_box_tile_turn_steps[row].vx;
            pandoras_box_tile_turns[row].vy += pandoras_box_tile_turn_steps[row].vy;
            pandoras_box_tile_turns[row].vz += pandoras_box_tile_turn_steps[row].vz;
        }
    }
    packet = pandoras_box_packet_pointer;
    for (row = 0; row < TILE_ROWS; row++) {
        for (column = 0; column < TILE_COLUMNS; column++) {
            work->matrix.t[0] = pandoras_box_tiles[row][column].x * 4;
            work->matrix.t[1] = pandoras_box_tiles[row][column].y * 4;
            work->matrix.t[2] = pandoras_box_tiles[row][column].z;
            gte_SetRotMatrix(&work->turned[pandoras_box_tiles[row][column].turn]);
            gte_SetTransMatrix(&work->matrix);
            gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
            gte_rtpt();
            if (!battle_paused) {
                number = pandoras_box_tiles[row][column].stepZ;
                pandoras_box_tiles[row][column].x += pandoras_box_tiles[row][column].stepX;
                pandoras_box_tiles[row][column].y += pandoras_box_tiles[row][column].stepY;
                pandoras_box_tiles[row][column].z += number;
                pandoras_box_tiles[row][column].stepY += 5;
                number -= number >> 4;
                pandoras_box_tiles[row][column].stepZ = number;
            }
            gte_stflg(&work->flag);
            if (work->flag & TOO_FAR_OUT) {
                continue;
            }
            gte_stsxy3(&packet->x0, &packet->x1, &packet->x2);
            gte_ldv0(&work->corners[3]);
            gte_rtps();
            number = pandoras_box_tiles[row][column].corner0;
            setColour0(packet, 0x808080);
            setTexture0(packet, number);
            setTexture1(packet, pandoras_box_tiles[row][column].corner1);
            setTexture2(packet, number + 0x800);
            setTexture3(packet, number + 0x808);
            gte_stsxy(&packet->x3);
            setPolyFT4(packet);
            addPrim(&battle_frame->depths[4], packet);
            packet++;
        }
    }
    pandoras_box_packet_pointer = packet;
}

/*
 * @routine m_nanntoka 801B0BF8 RunPandorasBoxTiles
 * WHAT IT DOES: Runs the tiles of the broken picture.
 * HOW: They are gone after 30 frames.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void RunPandorasBoxTiles(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    DrawPandorasBoxTiles((TileWork *)0x1F800000);
    if (task->frame >= 30) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_nanntoka 801B0C74 DrawPandorasBoxFullPicture
 * WHAT IT DOES: Draws one of ten pictures over the whole screen, half clear. Nothing known starts it.
 * HOW: 170 quads two lines high, one for each line of the screen, so that they cover each other by half. Each takes its line out of a picture 119
 *      lines high. The step to the lower corners goes into the halfword after the texture's place, where it has no effect. It ends after 10
 *      frames, a picture for each.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawPandorasBoxFullPicture(void)
{
    ShownEffectTask *task;
    POLY_FT4 *packet;
    s32 left;
    s32 right;
    s32 i;
    s32 line;
    s32 leftEdge;
    s32 rightEdge;
    s32 pictureLeft;
    s32 pictureRight;

    task = RUNNING_TASK;
    packet = pandoras_box_packet_pointer;
    pictureLeft = pandoras_box_picture_edges[task->frame].left;
    pictureRight = pandoras_box_picture_edges[task->frame].right;
    left = 0;
    right = 320;
    for (i = 0; i < 170; i++) {
        line = i * 7 / 10 << 8;
        setColour0(packet, 0x606060);
        setPoint0(packet, left);
        setPoint1(packet, right);
        setPoint2(packet, left + 0x20000);
        setPoint3(packet, right + 0x20000);
        left += 0x10000;
        right += 0x10000;
        leftEdge = pictureLeft + line;
        rightEdge = pictureRight + line;
        setTexture0(packet, leftEdge);
        setTexture1(packet, rightEdge);
        setTexture2(packet, leftEdge + 0x10000);
        setTexture3(packet, rightEdge + 0x10000);
        setlen(packet, 9);
        setcode(packet, 0x2E);
        addPrim(&battle_frame->depths[4], packet);
        packet++;
    }
    pandoras_box_packet_pointer = packet;
    if (task->frame >= 9) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}
