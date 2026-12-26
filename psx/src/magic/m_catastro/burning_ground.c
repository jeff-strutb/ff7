/* The ground under Catastrophe's targets: the stage is drawn into the texture memory once, and tiles with that picture are bent and burnt by
   the beam. The PC version has left this out. */
#include "catastrophe.h"

#define TILE_SIZE 0x300
#define BURN_RADIUS 2000
#define GROUND_COLOUR 0x3C808080        /* with the kind of the packet */

/* The place in the order for what lies on the ground. */
#define GROUND_ORDER ((u32 *)&battle_frame->layers[8])

/* Commands of the geometry processor, each instruction on its own. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_LoadCorner(a) gte_Address12(a); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_StorePoint(a) gte_Address12(a); GTE("swc2 $14,0($12)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_TransformOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0180001")

/*
 * @routine m_catastro 801B2020 DrawCatastropheGroundPicture
 * WHAT IT DOES: Draws the stage's ground, seen from above, into the texture memory.
 * HOW: The order is filled from its end: last comes the setting that puts the drawing back, first the offset and the area of the picture,
 *      then black, then the stage's model with its fade. The middle of the screen is moved while the model is worked out.
 * Entry: the place that is looked down at, its y is the height; the area in the texture memory. Exit: the packets are in the
 *        order, behind all else.
 */
void DrawCatastropheGroundPicture(SVECTOR *place, RECT *area)
{
    s32 offsetX;
    s32 offsetY;

    catastrophe_ground_view.t[0] = -place->vz / 4;
    catastrophe_ground_view.t[1] = -place->vx / 4;
    catastrophe_ground_view.t[2] = place->vy;
    SetDrawEnv(&ground_draw_environment, &battle_frames[battle_frame_side ^ 1].drawing);
    AddPrim(&battle_frame->behind, &ground_draw_environment);
    ReadGeomOffset(&offsetX, &offsetY);
    SetGeomOffset(area->w / 2, area->h / 2);
    SetRotMatrix(&catastrophe_ground_view);
    SetTransMatrix(&catastrophe_ground_view);
    stage_ground_request.model = stage_ground_model;
    stage_ground_request.fade = stage_colour_red.level;
    SetFarColor(stage_colour_red.red, stage_colour_red.green, stage_colour_red.blue);
    battle_packet_pointer = DrawEffectMesh(&stage_ground_request, &battle_frame->behind, 0, battle_packet_pointer);
    SetGeomOffset(offsetX, offsetY);
    black_tile.w = area->w;
    black_tile.h = area->h;
    AddPrim(&battle_frame->behind, &black_tile);
    SetDrawArea(&ground_draw_area, area);
    AddPrim(&battle_frame->behind, &ground_draw_area);
    ground_draw_offset[0] = area->x;
    ground_draw_offset[1] = area->y;
    SetDrawOffset(&ground_draw_offset_packet, ground_draw_offset);
    AddPrim(&battle_frame->behind, &ground_draw_offset_packet);
}

/*
 * @routine m_catastro 801B2278 PrepareCatastropheGround
 * WHAT IT DOES: Makes the ground ready: its picture, its tiles and its points.
 * HOW: The picture is taken from so high that a tile is eight dots wide in it. Each tile gets its four points and, for both of the battle's
 *      pictures, a drawing command with its eight by eight dots; the last tiles stop one dot earlier. All points lie flat at first.
 * Entry: the place of the ground, whose y is set to the height; the area in the texture memory. Exit: nothing.
 */
void PrepareCatastropheGround(SVECTOR *place, RECT *area)
{
    GroundTile *tile;
    POLY_GT4 *packet;
    s32 i;
    s32 j;
    s32 side;

    place->vy = ReadGeomScreen() * 24;
    DrawCatastropheGroundPicture(place, area);
    for (i = 0; i < GROUND_ROWS; i++) {
        for (j = 0; j < GROUND_TILES; j++) {
            tile = &burning_ground_tiles[i][j];
            tile->corners[0] = &burning_ground_points[i][j];
            tile->corners[1] = &burning_ground_points[i][j + 1];
            tile->corners[2] = &burning_ground_points[i + 1][j];
            tile->corners[3] = &burning_ground_points[i + 1][j + 1];
            for (side = 0; side < 2; side++) {
                packet = &tile->packets[side];
                packet->tag = 0x0C000000;
                setColour0(packet, GROUND_COLOUR);
                setColour1(packet, GROUND_COLOUR);
                setColour2(packet, GROUND_COLOUR);
                setColour3(packet, GROUND_COLOUR);
                packet->u0 = packet->u2 = j * 8;
                packet->u1 = packet->u3 = (j + 1) * 8 - (j >= GROUND_TILES - 1);
                packet->v0 = packet->v1 = i * 8;
                packet->v2 = packet->v3 = (i + 1) * 8 - (i >= GROUND_ROWS - 1);
                packet->tpage = 334;
            }
        }
    }
    for (i = 0; i < GROUND_ROWS + 1; i++) {
        for (j = 0; j < GROUND_TILES + 1; j++) {
            burning_ground_points[i][j].vz = (j - GROUND_TILES / 2) * TILE_SIZE;
            burning_ground_points[i][j].vx = (i - GROUND_ROWS / 2) * TILE_SIZE;
            burning_ground_points[i][j].vy = 0;
        }
    }
}

/*
 * @routine m_catastro 801B24C8 DrawCatastropheGround
 * WHAT IT DOES: Draws the ground.
 * HOW: Turns the four points of each tile to the screen, right into the tile's own packet for this picture. A tile with a point too far
 *      out is left out.
 * Entry: the place of the ground. Exit: the packets are in the order; the other picture's packets are next.
 */
void DrawCatastropheGround(SVECTOR *place)
{
    s32 i;
    s32 j;

    burning_ground_matrix.t[0] = place->vx;
    burning_ground_matrix.t[1] = place->vy;
    burning_ground_matrix.t[2] = place->vz;
    CompMatrix(&battle_camera_matrix, &burning_ground_matrix, &burning_ground_work->matrix);
    SetRotMatrix(&burning_ground_work->matrix);
    SetTransMatrix(&burning_ground_work->matrix);
    for (i = 0; i < GROUND_ROWS; i++) {
        for (j = 0; j < GROUND_TILES; j++) {
            gte_LoadCorners(burning_ground_tiles[i][j].corners[0], burning_ground_tiles[i][j].corners[1], burning_ground_tiles[i][j].corners[2]);
            gte_TransformThree();
            gte_StoreFlag(&burning_ground_work->flag);
            if (!(burning_ground_work->flag & TOO_FAR_OUT)) {
                gte_StorePoints(&burning_ground_tiles[i][j].packets[burning_ground_side].x0, &burning_ground_tiles[i][j].packets[burning_ground_side].x1,
                                &burning_ground_tiles[i][j].packets[burning_ground_side].x2);
                gte_LoadCorner(burning_ground_tiles[i][j].corners[3]);
                gte_TransformOne();
                gte_StorePoint(&burning_ground_tiles[i][j].packets[burning_ground_side].x3);
                addPrim(GROUND_ORDER, &burning_ground_tiles[i][j].packets[burning_ground_side]);
            }
        }
    }
    burning_ground_side ^= 1;
}

/*
 * @routine m_catastro 801B27BC BurnCatastropheGround
 * WHAT IT DOES: Burns the ground round the end of the beam.
 * HOW: The points within the radius are moved along y, the more the nearer they are, and get darker. A point only changes when this moves
 *      it farther than it is. Its shade goes to the corners of the four tiles that meet there, for both pictures. When the
 *      last tile of a row lies too far out, the number of rows is cut and not the number of tiles.
 * Entry: the end of the beam. Exit: the ground's points and colours are changed.
 */
void BurnCatastropheGround(SVECTOR *spot)
{
    s32 x;
    s32 z;
    s32 firstRow;
    s32 lastRow;
    s32 firstTile;
    s32 lastTile;
    s32 wayX;
    s32 wayZ;
    s32 part;
    s32 height;
    s32 shade;
    s32 i;
    s32 j;

    x = spot->vx;
    z = spot->vz - catastrophe_space.t[2];
    firstRow = (x - BURN_RADIUS) / TILE_SIZE + GROUND_ROWS / 2;
    if (firstRow < 1) {
        firstRow = 1;
    }
    lastRow = (x + BURN_RADIUS) / TILE_SIZE + GROUND_ROWS / 2;
    if (lastRow > GROUND_ROWS) {
        lastRow = GROUND_ROWS;
    }
    firstTile = (z - BURN_RADIUS) / TILE_SIZE + GROUND_TILES / 2;
    if (firstTile < 1) {
        firstTile = 1;
    }
    lastTile = (z + BURN_RADIUS) / TILE_SIZE + GROUND_TILES / 2;
    if (lastTile > GROUND_TILES) {
        lastRow = GROUND_TILES;
    }
    for (i = firstRow; i < lastRow; i++) {
        wayX = (i - GROUND_ROWS / 2) * TILE_SIZE - x;
        for (j = firstTile; j < lastTile; j++) {
            wayZ = (j - GROUND_TILES / 2) * TILE_SIZE - z;
            part = (SquareRoot0(wayX * wayX + wayZ * wayZ) << 12) / BURN_RADIUS;
            part = 0x1000 - part * part / 0x1000;
            height = part * 125 >> 10;
            if (burning_ground_points[i][j].vy < height) {
                shade = (part * -96 >> 12) + 128;
                shade |= shade << 16 | 0x3C000000 | shade << 8;
                burning_ground_points[i][j].vy = height;
                setColour0(&burning_ground_tiles[i][j].packets[0],
                setColour0(&burning_ground_tiles[i][j].packets[1],
                setColour1(&burning_ground_tiles[i][j - 1].packets[0],
                setColour1(&burning_ground_tiles[i][j - 1].packets[1],
                setColour2(&burning_ground_tiles[i - 1][j].packets[0],
                setColour2(&burning_ground_tiles[i - 1][j].packets[1],
                setColour3(&burning_ground_tiles[i - 1][j - 1].packets[0],
                setColour3(&burning_ground_tiles[i - 1][j - 1].packets[1], shade))))))));
            }
        }
    }
}

/*
 * @routine m_catastro 801B2AC4 RunCatastropheGround
 * WHAT IT DOES: Shows the ground for as long as Catastrophe needs it.
 * HOW: The first frame makes the ground ready at the depth of the targets' middle. Every frame draws it, 138 in all. Eight bytes of its
 *      stack are never used.
 * Entry: nothing; the running task holds the frame. Exit: nothing.
 */
void RunCatastropheGround(void)
{
    RECT area = {896, 0, 128, 256};
    s32 unused[2];
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (task->frame == 0) {
        burning_ground_place.vz = catastrophe_space.t[2];
        PrepareCatastropheGround(&burning_ground_place, &area);
        burning_ground_place.vy = 0;
    }
    DrawCatastropheGround(&burning_ground_place);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 138) {
            task->state = -1;
        }
    }
}
