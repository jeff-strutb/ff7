/* The piece of ground the summon Neo Bahamut tears out: how it rises with the targets on it, hangs in the sky and flies to pieces. Its mesh is
 * the size of its points in bytes, the points, and a list of textured triangles and one of textured quads. Each list begins with its count.
 * A face names its points by their distance in bytes from the first one. */
#include "neo_bahamut.h"

#define PIECES 434                      /* the faces of the mesh */
#define RISE_FRAMES 45
#define CLIMB_FRAMES 100
#define HANG_FRAMES 320
#define BREAK_FRAMES 75
#define GONE_DISTANCE 25000             /* a piece that is this far away is not drawn any more */

typedef struct {
    s16 points[3];              /* 00 */
    u8 shade;                   /* 06 */
    u8 unk07;                   /* 07 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2;               /* 0C */
} TexturedTriangle;

typedef struct {
    s16 points[4];              /* 00 */
    u32 uv0;                    /* 08: with the palette */
    u16 uv1, uv2, uv3;          /* 0C */
    u8 shade;                   /* 12 */
    u8 unk13;                   /* 13 */
} TexturedQuad;

/* The drawing commands, with colours and texture places as words. */
typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
} PsxTexturedTriangle;

typedef struct {
    u32 tag, colour;
    u32 point0, uv0;
    u32 point1;
    u16 uv1, texturePage;
    u32 point2;
    u16 uv2, pad2;
    u32 point3;
    u16 uv3, pad3;
} PsxTexturedQuad;

/* The macros of this library version bring each address into $12, $13 or $14 on its own, and each word of
 * assembly is a statement of its own. They keep $15 for themselves too. */
#define GTE(word) __asm__ volatile(word : : : "$12", "$13", "$14", "$15", "memory")
#define gte_Address12(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address13(r) __asm__ volatile("move $13,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_Address14(r) __asm__ volatile("move $14,%0" : : "r"(r) : "$12", "$13", "$14", "$15", "memory")
#define gte_UseTurn(m) gte_Address12(m); \
    GTE("lw $13,0($12)"); GTE("lw $14,4($12)"); GTE("ctc2 $13,$0"); GTE("ctc2 $14,$1"); \
    GTE("lw $13,8($12)"); GTE("lw $14,12($12)"); GTE("lw $15,16($12)"); \
    GTE("ctc2 $13,$2"); GTE("ctc2 $14,$3"); GTE("ctc2 $15,$4")
#define gte_UsePlace(m) gte_Address12(m); \
    GTE("lw $13,20($12)"); GTE("lw $14,24($12)"); GTE("ctc2 $13,$5"); \
    GTE("lw $15,28($12)"); GTE("ctc2 $14,$6"); GTE("ctc2 $15,$7")
#define gte_LoadCorner(a) gte_Address12(a); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)")
#define gte_LoadCorners(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("lwc2 $0,0($12)"); GTE("lwc2 $1,4($12)"); GTE("lwc2 $2,0($13)"); \
    GTE("lwc2 $3,4($13)"); GTE("lwc2 $4,0($14)"); GTE("lwc2 $5,4($14)")
#define gte_StorePoint(a) gte_Address12(a); GTE("swc2 $14,0($12)")
#define gte_StorePoints(a, b, c) gte_Address12(a); gte_Address13(b); gte_Address14(c); \
    GTE("swc2 $12,0($12)"); GTE("swc2 $13,0($13)"); GTE("swc2 $14,0($14)")
#define gte_StoreAverageDepth(a) gte_Address12(a); GTE("swc2 $7,0($12)")
#define gte_StoreFlag(a) gte_Address12(a); GTE("cfc2 $13,$31"); GTE("nop"); GTE("sw $13,0($12)")
#define gte_TransformThree() GTE("nop"); GTE("nop"); GTE("cop2 0x0280030")
#define gte_TransformOne() GTE("nop"); GTE("nop"); GTE("cop2 0x0180001")
#define gte_AverageThree() GTE("nop"); GTE("nop"); GTE("cop2 0x158002D")
#define gte_AverageFour() GTE("nop"); GTE("nop"); GTE("cop2 0x168002E")

/* The face being drawn, in the fast RAM. */
typedef struct {
    SVECTOR corners[4];         /* 00: measured from its middle */
    SVECTOR middle;             /* 20 */
    s32 depth;                  /* 28 */
    s32 unk2C;                  /* 2C */
    s32 flag;                   /* 30 */
} PieceWork;

/* One face on its flight. */
typedef struct {
    s16 wait;                   /* 00: frames before it breaks away */
    s16 alwaysZero;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    SVECTOR turn;               /* 14 */
} FlyingPiece;

/* The middle of a face along one axis, and a corner measured from there. */
#define MIDDLE_OF_THREE(axis) block_piece_work->middle.axis = (corner0->axis + corner1->axis + corner2->axis) / 3
#define MIDDLE_OF_FOUR(axis) block_piece_work->middle.axis = (corner0->axis + corner1->axis + corner2->axis + corner3->axis) / 4
#define FROM_MIDDLE(n, corner) \
    block_piece_work->corners[n].vx = (corner)->vx - block_piece_work->middle.vx; \
    block_piece_work->corners[n].vy = (corner)->vy - block_piece_work->middle.vy; \
    block_piece_work->corners[n].vz = (corner)->vz - block_piece_work->middle.vz

/* The face that is being drawn, by the list it is in. */
#define TEXTURED_TRIANGLE ((TexturedTriangle *)face)
#define TEXTURED_QUAD ((TexturedQuad *)face)

extern s16 stage_fade_level;
extern s32 ground_block_points_size;
extern u8 ground_block_points[];
extern PieceWork *block_piece_work;
extern MATRIX *mesh_matrix_work;
extern ModelDrawRequest ground_block_request;
extern MATRIX ground_block_matrix;
extern TurnedWork *ground_block_work;
extern FlyingPiece block_pieces[PIECES];
extern MATRIX block_piece_matrices[PIECES];

/*
 * @routine m_vahamut2 801B0E54 DrawNeoBahamutBlockPieces
 * WHAT IT DOES: Draws a mesh whose faces each have a matrix of their own.
 * HOW: Goes through the list of triangles and the list of quads. The corners of a face are measured from its middle first, so that it turns
 *      round its middle, and then moved by the next matrix. A face is left out when a corner lies too far out; both sides are drawn. The depth
 *      of its middle gives its place in the order.
 * Entry: what to draw, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets, a matrix for each
 *        face. Exit: the place behind the last packet.
 */
void *DrawNeoBahamutBlockPieces(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, MATRIX *matrices)
{
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    SVECTOR *corner3;
    s32 count;
    s32 i;
    u32 colour;
    u16 texturePage;
    PsxTexturedTriangle *triangle;
    PsxTexturedQuad *quad;

    SetFarColor(0, 0, 0);
    points = (u8 *)(request->model + 1);
    face = points + *request->model;
    triangle = packet;
    count = *(s16 *)face;
    face += 2;
    texturePage = request->texturePage | (*(u16 *)face & 0x19F);
    face += 2;
    corner0 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[0]);
    corner1 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[1]);
    corner2 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[2]);
    for (i = 0; i < count; i++) {
        MIDDLE_OF_THREE(vx);
        MIDDLE_OF_THREE(vy);
        MIDDLE_OF_THREE(vz);
        FROM_MIDDLE(0, corner0);
        FROM_MIDDLE(1, corner1);
        FROM_MIDDLE(2, corner2);
        gte_UseTurn(matrices);
        gte_UsePlace(matrices);
        matrices++;
        gte_LoadCorners(&block_piece_work->corners[0], &block_piece_work->corners[1], &block_piece_work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_TRIANGLE[1].points[2]);
        gte_StoreFlag(&block_piece_work->flag);
        if (!(block_piece_work->flag & TOO_FAR_OUT)) {
            gte_AverageThree();
            triangle->tag = 0x07000000;
            gte_StoreAverageDepth(&block_piece_work->depth);
            addPrim(&order[block_piece_work->depth >> (14 - shift)], triangle);
            gte_StorePoints(&triangle->point0, &triangle->point1, &triangle->point2);
            triangle->texturePage = texturePage;
            colour = TEXTURED_TRIANGLE->shade;
            colour = colour | colour << 8 | colour << 16;
            triangle->colour = colour | 0x24000000;
            triangle->uv0 = TEXTURED_TRIANGLE->uv0;
            triangle->uv1 = TEXTURED_TRIANGLE->uv1;
            triangle->uv2 = TEXTURED_TRIANGLE->uv2;
            triangle++;
        }
        face += sizeof(TexturedTriangle);
    }
    quad = (PsxTexturedQuad *)triangle;
    count = *(s16 *)face;
    face += 4;
    corner0 = (SVECTOR *)(points + TEXTURED_QUAD->points[0]);
    corner1 = (SVECTOR *)(points + TEXTURED_QUAD->points[1]);
    corner2 = (SVECTOR *)(points + TEXTURED_QUAD->points[2]);
    corner3 = (SVECTOR *)(points + TEXTURED_QUAD->points[3]);
    for (i = 0; i < count; i++) {
        MIDDLE_OF_FOUR(vx);
        MIDDLE_OF_FOUR(vy);
        MIDDLE_OF_FOUR(vz);
        FROM_MIDDLE(0, corner0);
        FROM_MIDDLE(1, corner1);
        FROM_MIDDLE(2, corner2);
        FROM_MIDDLE(3, corner3);
        gte_UseTurn(matrices);
        gte_UsePlace(matrices);
        matrices++;
        gte_LoadCorners(&block_piece_work->corners[0], &block_piece_work->corners[1], &block_piece_work->corners[2]);
        gte_TransformThree();
        corner0 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[2]);
        corner3 = (SVECTOR *)(points + TEXTURED_QUAD[1].points[3]);
        gte_StoreFlag(&block_piece_work->flag);
        if (!(block_piece_work->flag & TOO_FAR_OUT)) {
            gte_StorePoints(&quad->point0, &quad->point1, &quad->point2);
            gte_LoadCorner(&block_piece_work->corners[3]);
            gte_TransformOne();
            quad->tag = 0x09000000;
            quad->texturePage = texturePage;
            colour = TEXTURED_QUAD->shade;
            colour = colour | colour << 8 | colour << 16;
            quad->colour = colour | 0x2C000000;
            quad->uv0 = TEXTURED_QUAD->uv0;
            quad->uv1 = TEXTURED_QUAD->uv1;
            quad->uv2 = TEXTURED_QUAD->uv2;
            quad->uv3 = TEXTURED_QUAD->uv3;
            gte_StorePoint(&quad->point3);
            gte_AverageFour();
            gte_StoreAverageDepth(&block_piece_work->depth);
            addPrim(&order[block_piece_work->depth >> (14 - shift)], quad);
            quad++;
        }
        face += sizeof(TexturedQuad);
    }
    return quad;
}

/*
 * @routine m_vahamut2 801B2AAC CutNeoBahamutBlock
 * WHAT IT DOES: Makes every face of the piece of ground ready to fly away.
 * HOW: A face starts at its middle. It goes away from the axis and up or down as its place says, with a random speed. The smaller its place along
 *      z is, the sooner it breaks away: the first at once, the last after 45 frames.
 * Entry: nothing. Exit: the pieces.
 */
void CutNeoBahamutBlock(void)
{
    FlyingPiece *piece;
    u8 *points;
    u8 *face;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    SVECTOR *corner3;
    s32 count;
    s32 i;
    s32 speed;

    points = ground_block_points;
    face = points + ground_block_points_size;
    piece = block_pieces;
    count = *(s16 *)face;
    face += 4;
    for (i = 0; i < count; i++) {
        corner0 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_TRIANGLE->points[2]);
        piece->place.vx = (corner0->vx + corner1->vx + corner2->vx) / 3;
        piece->place.vy = (corner0->vy + corner1->vy + corner2->vy) / 3;
        piece->place.vz = (corner0->vz + corner1->vz + corner2->vz) / 3;
        speed = rand() % 256 + 512;
        piece->step.vx = piece->place.vx * speed >> 12;
        piece->step.vy = (piece->place.vy - 1000) * speed >> 12;
        piece->step.vz = rand() % 100;
        piece->wait = (piece->place.vz + 4500) * 45 / 9000;
        piece->alwaysZero = 0;
        piece->turn.vx = 0;
        piece->turn.vy = 0;
        piece->turn.vz = 0;
        piece++;
        face += sizeof(TexturedTriangle);
    }
    count = *(s16 *)face;
    face += 4;
    for (i = 0; i < count; i++) {
        corner0 = (SVECTOR *)(points + TEXTURED_QUAD->points[0]);
        corner1 = (SVECTOR *)(points + TEXTURED_QUAD->points[1]);
        corner2 = (SVECTOR *)(points + TEXTURED_QUAD->points[2]);
        corner3 = (SVECTOR *)(points + TEXTURED_QUAD->points[3]);
        piece->place.vx = (corner0->vx + corner1->vx + corner2->vx + corner3->vx) / 4;
        piece->place.vy = (corner0->vy + corner1->vy + corner2->vy + corner3->vy) / 4;
        piece->place.vz = (corner0->vz + corner1->vz + corner2->vz + corner3->vz) / 4;
        speed = rand() % 256 + 512;
        piece->step.vx = piece->place.vx * speed >> 12;
        piece->step.vy = (piece->place.vy - 1000) * speed >> 12;
        piece->step.vz = rand() % 100;
        piece->wait = (piece->place.vz + 4500) * 45 / 9000;
        piece->alwaysZero = 0;
        piece->turn.vx = 0;
        piece->turn.vy = 0;
        piece->turn.vz = 0;
        piece++;
        face += sizeof(TexturedQuad);
    }
}

/*
 * @routine m_vahamut2 801B2E54 MoveNeoBahamutBlockPieces
 * WHAT IT DOES: Moves the faces of the piece of ground one frame further and works out their matrices.
 * HOW: A face waits for its frame, then flies: its speed gets a 32nd less in each frame, and 50 are added along z. One that has gone 25000 along z
 *      gets a matrix of zeros and is not seen any more. While the battle halts, only the matrices are worked out.
 * Entry: the space of the piece of ground. Exit: the pieces and their matrices.
 */
void MoveNeoBahamutBlockPieces(MATRIX *space)
{
    FlyingPiece *piece;
    MATRIX *matrix;
    s32 i;

    piece = block_pieces;
    matrix = block_piece_matrices;
    for (i = 0; i < PIECES; i++) {
        if (!battle_paused) {
            if (piece->wait > 0) {
                piece->wait--;
            } else if (piece->place.vz < GONE_DISTANCE) {
                piece->place.vx += piece->step.vx;
                piece->place.vy += piece->step.vy;
                piece->place.vz += piece->step.vz;
                piece->step.vx = piece->step.vx * 0xF80 >> 12;
                piece->step.vy = piece->step.vy * 0xF80 >> 12;
                piece->step.vz = (piece->step.vz * 0xF80 >> 12) + 50;
                piece->turn.vx += 18;
                piece->turn.vy += 564;
                piece->turn.vz += 1110;
            } else {
                matrix->m[0][0] = matrix->m[0][1] = matrix->m[0][2] = matrix->m[1][0] = matrix->m[1][1] = matrix->m[1][2] = matrix->m[2][0] =
                    matrix->m[2][1] = matrix->m[2][2] = 0;
                piece++;
                matrix++;
                continue;
            }
        }
        RotMatrixYXZ(&piece->turn, mesh_matrix_work);
        mesh_matrix_work->t[0] = piece->place.vx;
        mesh_matrix_work->t[1] = piece->place.vy;
        mesh_matrix_work->t[2] = piece->place.vz;
        CompMatrix(space, mesh_matrix_work, matrix);
        piece++;
        matrix++;
    }
}

/*
 * @routine m_vahamut2 801B3028 RunNeoBahamutGroundBlock
 * WHAT IT DOES: Draws the piece of ground from the frame it is torn out until its last faces are gone.
 * HOW: For 45 frames it rises and takes on the stage's own light, for 100 it climbs faster. For 320 frames it hangs in the sky and trembles in the
 *      last 45 of them. Then it tips over, trembling and sinking, while its faces break away one after the other; 30 frames later it is drawn far
 *      away and at a sixteenth of its size.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunNeoBahamutGroundBlock(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < RISE_FRAMES + CLIMB_FRAMES + HANG_FRAMES) {
        if (frame < RISE_FRAMES) {
            done = (frame << 12) / RISE_FRAMES;
            ground_block_request.fade = stage_fade_level + (-stage_fade_level * done >> 12);
            if (!battle_paused) {
                ground_block_matrix.t[1] -= 111;
            }
        } else {
            frame -= RISE_FRAMES;
            if (frame < CLIMB_FRAMES) {
                if (!frame) {
                    ground_block_matrix.t[1] = 0;
                    ground_block_request.fade = 0;
                }
                if (!battle_paused) {
                    ground_block_matrix.t[1] -= 200;
                }
            } else {
                frame -= CLIMB_FRAMES;
                if (frame < HANG_FRAMES) {
                    if (!frame) {
                        ground_block_matrix.t[1] = 0;
                    }
                    if (frame >= HANG_FRAMES - 45) {
                        ground_block_matrix.t[0] = frame & 1 ? 30 : -30;
                    }
                }
            }
        }
        CompMatrix(&neo_bahamut_view, &ground_block_matrix, &ground_block_work->matrix);
        SetRotMatrix(&ground_block_work->matrix);
        SetTransMatrix(&ground_block_work->matrix);
        SetFarColor(stage_colour_red, stage_colour_green, stage_colour_blue);
        battle_packet_pointer = DrawEffectModel(&ground_block_request, battle_frame->depths, 12, battle_packet_pointer);
    } else {
        frame -= RISE_FRAMES + CLIMB_FRAMES + HANG_FRAMES;
        if (frame < BREAK_FRAMES) {
            if (!frame) {
                CutNeoBahamutBlock();
            }
            if (frame < 30) {
                done = (frame << 12) / 30;
                ground_block_work->turn.vx = done * -64 >> 12;
                ground_block_work->turn.vy = 0;
                ground_block_work->turn.vz = done * 128 >> 12;
                RotMatrixYXZ(&ground_block_work->turn, &ground_block_work->matrix);
                ground_block_work->matrix.t[0] = frame & 1 ? 50 : -50;
                ground_block_work->matrix.t[1] = ground_block_work->matrix.t[2] = frame * 30;
                CompMatrix(&neo_bahamut_view, &ground_block_work->matrix, &ground_block_work->matrix);
            } else {
                if (frame == 30) {
                    ground_block_matrix.m[0][0] = ground_block_matrix.m[1][1] = ground_block_matrix.m[2][2] = 0x100;
                    ground_block_matrix.t[0] = -5000;
                    ground_block_matrix.t[1] = SKY_LEVEL;
                    ground_block_matrix.t[2] = 0;
                }
                CompMatrix(&neo_bahamut_view, &ground_block_matrix, &ground_block_work->matrix);
            }
            MoveNeoBahamutBlockPieces(&ground_block_work->matrix);
            battle_packet_pointer = DrawNeoBahamutBlockPieces(&ground_block_request, battle_frame->depths, 12, battle_packet_pointer, block_piece_matrices);
        } else {
            task->state = -1;
            return;
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}
