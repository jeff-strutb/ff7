/* The snowboard game's sky, its fades, the points at the end, and two helpers that draw marks on the course. */
#include "ff7.h"
#include "gte.h"
#include "snobo.h"
#include "snobo_gte_single.h"

/* what the triangle's helper keeps in the fast RAM */
typedef struct {
    s32 piece;
    s32 unk04[15];
    MATRIX turn;
} MarkWork;

/* the ground's colour below the sky, in two bands */
typedef struct {
    s16 y;
    s16 height;
    u32 upper;
    u32 lower;
} SkyBand;

extern SVECTOR axis_ends[6];
extern u8 axis_colours[3][4];
extern SkyBand sky_bands[2];

/* The later graphics chips have a bit of the drawing mode elsewhere than the first one. */
#define IS_NEW_CHIP (GetGraphType() == 1 || GetGraphType() == 2)

/* The command that sets a texture page and allows drawing on the picture that is shown. */
#define GET_PAGE_MODE(page) (IS_NEW_CHIP ? 0xE1000800 | (page) & 0x27FF : 0xE1000200 | (page) & 0x9FF)

/*
 * @routine snobo 800A5964 DrawMatrixAxes
 * WHAT IT DOES: Draws the three axes of a matrix as three lines, each in its own colour. Nothing is known to call it.
 * HOW: The ends of the lines are in axis_ends, the colours in axis_colours.
 * Entry: the matrix. Exit: three packets are linked in, before everything else.
 */
void DrawMatrixAxes(MATRIX *matrix)
{
    SVECTOR point;
    s32 depth;
    SVECTOR *end;
    LINE_F2 *line;
    u32 *table;
    s32 i;

    gte_SetRot(matrix);
    gte_SetTrans(matrix);
    line = (LINE_F2 *)snowboard_packet;
    end = axis_ends;
    for (i = 0; i < 3; i++, line++) {
        setlen(line, 3);
        setcode(line, 0x40);
        line->r0 = axis_colours[i][0];
        line->g0 = axis_colours[i][1];
        line->b0 = axis_colours[i][2];
        point.vx = end->vx;
        point.vy = end->vy;
        point.vz = end->vz;
        end++;
        gte_LoadV0(&point);
        gte_rtps();
        gte_StoreXY(&line->x0);
        gte_StoreDepth(&depth);
        point.vx = end->vx;
        point.vy = end->vy;
        point.vz = end->vz;
        end++;
        gte_LoadV0(&point);
        gte_rtps();
        gte_StoreXY(&line->x1);
        gte_StoreDepth(&depth);
        table = snowboard_order_table;
        LINK_PACKET(table, 0, line);
    }
    snowboard_packet = (u32 *)line;
}

/*
 * @routine snobo 800A5B3C DrawMarkedTriangle
 * WHAT IT DOES: Draws a triangle of the piece the rider is on, in three pale colours. Nothing is known to
 *               call it.
 * HOW: The piece's matrix is made as for drawing the slope.
 * Entry: the fast RAM, the three corners. Exit: the packet is linked in near the front.
 */
void DrawMarkedTriangle(MarkWork *work, SVECTOR *corner)
{
    CoursePart *part;
    ShadedTriangle *packet;
    Place *place;
    s32 angle;

    part = course_part;
    work->piece = piece_in_part;
    angle = part->angles[work->piece];
    SET_TURN(&work->turn, angle);
    place = &part->places[work->piece];
    work->turn.t[0] = place->x - piece_origin.vx;
    work->turn.t[1] = place->y - piece_origin.vy;
    work->turn.t[2] = place->z - piece_origin.vz;
    gte_SetRot(&snowboard_view);
    TURN_MATRIX(&work->turn, &work->turn);
    gte_SetTrans(&snowboard_view);
    gte_LoadLongV0(work->turn.t);
    gte_rt();
    gte_StoreLong(work->turn.t);
    gte_SetRot(&work->turn);
    gte_SetTrans(&work->turn);
    packet = (ShadedTriangle *)snowboard_packet;
    packet->tag = 0x06000000;
    packet->colour0 = 0x30F08080;
    packet->colour1 = 0x0080F080;
    packet->colour2 = 0x008080F0;
    gte_LoadV3(corner, corner + 1, corner + 2);
    gte_rtpt();
    gte_StoreXY3(&packet->xy0, &packet->xy1, &packet->xy2);
    AddPrim(&snowboard_order_table[1], packet);
    snowboard_packet = (u32 *)(packet + 1);
}

/*
 * @routine snobo 800A5E80 DrawSnowboardSky
 * WHAT IT DOES: Draws the sky.
 * HOW: On a piece with flag 2, in a cave, it is one box in a dark colour. Elsewhere it is a row of pictures 64 wide,
 *      which moves with the camera's turn: the picture is 1024 wide over four pages. Below come two bands that go
 *      from one colour to another. Everything goes behind the slope.
 * Entry: the camera's turns. Exit: the packets are linked in.
 */
void DrawSnowboardSky(void)
{
    u32 *packet;
    u32 *last;
    FlatBox *box;
    SkyBand *band;
    s16 value;
    u8 u;
    s32 top;
    s16 page;
    s32 y;
    s32 count;

    packet = snowboard_packet;
    last = &snowboard_order_table[0xFFF];
    if (course_part->pieceFlags[piece_in_part] & 2) {
        box = (FlatBox *)packet;
        box->tag = 0x03000000;
        box->colour = 0x6006203C;
        box->xy = 0xFF88FF60;
        box->size = 0x00F00140;
        LINK_PACKET(last, 0, box);
        snowboard_packet = (u32 *)(box + 1);
        return;
    }
    value = rider_camera.angle.vx;
    if (value >= 0x800) {
        value |= 0xF000;
    }
    top = -(value >> 2) - 64;
    value = 0x400 - (rider_camera.angle.vy >> 2) & 0x3FF;
    u = value & 0xC0;
    page = value >> 8;
    value = -((value & 0x3F) + 160);
    for (;;) {
        packet[0] = 0x04000000;
        packet[1] = 0x65000000;
        packet[2] = top << 16 | (u16)value;
        packet[3] = u | 0x78000000;
        packet[4] = 0x00600040;
        LINK_PACKET(last, 0, packet);
        packet += 5;
        setlen(packet, 1);
        packet[1] = GET_PAGE_MODE(page + 5);
        LINK_PACKET(last, 0, packet);
        packet += 2;
        value += 64;
        if (value >= 160) {
            break;
        }
        u += 64;
        if (u == 0) {
            page = page + 1 & 3;
        }
    }
    top += 96;
    band = sky_bands;
    count = 2;
    while (--count != -1) {
        packet[0] = 0x08000000;
        packet[1] = packet[3] = band->upper;
        packet[5] = packet[7] = band->lower;
        y = top + band->y << 16;
        packet[2] = y | 0xFF60;
        packet[4] = y | 0xA0;
        y += band->height << 16;
        packet[6] = y | 0xFF60;
        packet[8] = y | 0xA0;
        LINK_PACKET(last, 0, packet);
        packet += 9;
        band++;
    }
    snowboard_packet = packet;
}

/*
 * @routine snobo 800A61EC ShadeSnowboardScreen
 * WHAT IT DOES: Lays a grey over the whole picture that is added to it, which makes it lighter.
 * HOW: The grey is put into all three colours of a box of 320 by 240 pixels that mixes with what lies below. The
 *      packet that sets the mixing to adding is linked in after it and so is drawn before it; its bits depend on the
 *      graphics chip.
 * Entry: the grey, the place in the ordering table. Exit: the box and the packet with its mode are linked in.
 */
void ShadeSnowboardScreen(s32 shade, u32 *orderTable)
{
    FlatBox *box;
    DR_MODE *mode;

    shade |= shade << 16 | shade << 8;
    box = (FlatBox *)snowboard_packet;
    box->tag = 0x03000000;
    box->colour = shade | 0x62000000;
    box->xy = 0xFF88FF60;
    box->size = 0x00F00140;
    AddPrim(orderTable, box);
    box++;
    mode = (DR_MODE *)box;
    SetDrawMode(mode, 1, 0, IS_NEW_CHIP ? 0x80 : 0x20, 0);
    AddPrim(orderTable, mode);
    snowboard_packet = (u32 *)(mode + 1);
}

/*
 * @routine snobo 800A62C4 FillSnowboardScreen
 * WHAT IT DOES: Fills the whole picture with a colour.
 * HOW: It is one box of 320 by 240 pixels, which covers what lies below. Of the colour only the lower three bytes are
 *      used.
 * Entry: the colour, the place in the ordering table. Exit: the box is linked in.
 */
void FillSnowboardScreen(u32 colour, u32 *orderTable)
{
    FlatBox *box;

    box = (FlatBox *)snowboard_packet;
    box->tag = 0x03000000;
    box->colour = colour & 0xFFFFFF | 0x61000000;
    box->xy = 0xFF88FF60;
    box->size = 0x00F00140;
    AddPrim(orderTable, box);
    box++;
    snowboard_packet = (u32 *)box;
}

/*
 * @routine snobo 800A633C CheckRacePoints
 * WHAT IT DOES: Counts the points once, when the rider gets to piece 278 of the course.
 * HOW: The counting sets a mark, and with the mark set it is not done again. The start of a race clears the mark.
 * Entry: nothing. Exit: the points are in the globals.
 */
void CheckRacePoints(void)
{
    if (are_points_counted == 0 && piece_in_course == 278) {
        CountRacePoints();
    }
}

/*
 * @routine snobo 800A637C CountRacePoints
 * WHAT IT DOES: Works out the points of a race.
 * HOW: 30 for a race without a mistake, one less for each. 30 for a time of two minutes, one less for every two
 *      seconds more. One for each balloon, up to 40. The time holds a digit in every four bits; its ten minutes
 *      are counted as 3600 seconds each.
 * Entry: the race's counts. Exit: the four values mistake_points to total_points.
 */
void CountRacePoints(void)
{
    u32 time;
    s32 points;
    s32 balloons;

    points = 30 - mistake_count;
    if (points < 0) {
        points = 0;
    }
    mistake_points = points;
    time = race_time.all;
    points = (time >> 16 & 0xF) + (time >> 20 & 0xF) * 10 + (time >> 24 & 0xF) * 60 + (time >> 28) * 3600 - 120;
    points >>= 1;
    points = 30 - points;
    if (points > 30) {
        points = 30;
    } else if (points < 0) {
        points = 0;
    }
    time_points = points;
    balloons = balloon_count;
    if (balloons > 40) {
        balloons = 40;
    }
    balloon_points = balloons;
    are_points_counted = 1;
    are_points_counted_copy = 1;
    total_points = mistake_points + points + balloons;
}
