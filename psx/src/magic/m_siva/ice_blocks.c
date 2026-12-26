/* Shiva: the blocks of ice that grow round the targets and burst, and the smoke that rises from them. */
#include "shiva.h"

/* A side of a block, as far as its pieces need it. */
typedef struct {
    s16 points[3];              /* 00: their distance in bytes from the first point */
    u8 unk06[14];               /* 06 */
} IceTriangle;

/*
 * @routine m_siva 801B3644 PrepareShivaIcePieces
 * WHAT IT DOES: Makes the list of pieces a block of ice will burst into.
 * HOW: One for each triangle: its middle is the piece's place, it flies off the way the triangle faces, and it is given a turn at random.
 * Entry: the block's mesh, the first free place in the list. Exit: the place behind the block's last piece.
 */
s32 PrepareShivaIcePieces(s32 *mesh, s32 piece)
{
    IceTriangle *face;
    u8 *points;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s32 count;
    s32 i;

    points = (u8 *)(mesh + 1);
    face = (IceTriangle *)(points + *mesh);
    count = *(s16 *)face;
    face = (IceTriangle *)((u8 *)face + 4);
    for (i = 0; i < count; i++) {
        corner0 = (SVECTOR *)(points + face->points[0]);
        corner1 = (SVECTOR *)(points + face->points[1]);
        corner2 = (SVECTOR *)(points + face->points[2]);
        shiva_ice_pieces[piece].place.vx = (corner0->vx + corner1->vx + corner2->vx) / 3;
        shiva_ice_pieces[piece].place.vy = (corner0->vy + corner1->vy + corner2->vy) / 3;
        shiva_ice_pieces[piece].place.vz = (corner0->vz + corner1->vz + corner2->vz) / 3;
        shiva_ice_side_work->side0.vx = corner1->vx - corner0->vx;
        shiva_ice_side_work->side0.vy = corner1->vy - corner0->vy;
        shiva_ice_side_work->side0.vz = corner1->vz - corner0->vz;
        shiva_ice_side_work->side1.vx = corner2->vx - corner1->vx;
        shiva_ice_side_work->side1.vy = corner2->vy - corner1->vy;
        shiva_ice_side_work->side1.vz = corner2->vz - corner1->vz;
        OuterProduct0(&shiva_ice_side_work->side0, &shiva_ice_side_work->side1, &shiva_ice_side_work->facing);
        shiva_ice_pieces[piece].step.vx = -shiva_ice_side_work->facing.vx * 96 >> 12;
        shiva_ice_pieces[piece].step.vy = -shiva_ice_side_work->facing.vy * 96 >> 12;
        shiva_ice_pieces[piece].step.vz = -shiva_ice_side_work->facing.vz * 96 >> 12;
        shiva_ice_pieces[piece].turn.vx = shiva_ice_pieces[piece].turn.vy = shiva_ice_pieces[piece].turn.vz = 0;
        shiva_ice_pieces[piece].turnStep.vx = rand() % 256 - 128;
        shiva_ice_pieces[piece].turnStep.vy = rand() % 256 - 128;
        shiva_ice_pieces[piece].turnStep.vz = rand() % 256 - 128;
        piece++;
        face++;
    }
    return piece;
}

/*
 * @routine m_siva 801B3938 MoveShivaIcePieces
 * WHAT IT DOES: Moves the pieces of one block of ice and makes their matrices.
 * HOW: Their steps lose an eighth in each frame. All pieces of a block have the same turn; the one each was given is not used.
 * Entry: the block's mesh, its first piece, a matrix with the turn, the matrix of the block's space. Exit: the pieces' matrices.
 */
void MoveShivaIcePieces(s32 *mesh, s32 first, MATRIX *turned, MATRIX *space)
{
    u8 *points;
    s16 *faces;
    s32 count;
    s32 i;

    points = (u8 *)(mesh + 1);
    faces = (s16 *)(points + *mesh);
    count = *faces;
    for (i = first; i < first + count; i++) {
        if (!battle_paused) {
            shiva_ice_pieces[i].place.vx += shiva_ice_pieces[i].step.vx;
            shiva_ice_pieces[i].place.vy += shiva_ice_pieces[i].step.vy;
            shiva_ice_pieces[i].place.vz += shiva_ice_pieces[i].step.vz;
            shiva_ice_pieces[i].step.vx = shiva_ice_pieces[i].step.vx * 0xE00 >> 12;
            shiva_ice_pieces[i].step.vy = shiva_ice_pieces[i].step.vy * 0xE00 >> 12;
            shiva_ice_pieces[i].step.vz = shiva_ice_pieces[i].step.vz * 0xE00 >> 12;
        }
        turned->t[0] = shiva_ice_pieces[i].place.vx;
        turned->t[1] = shiva_ice_pieces[i].place.vy;
        turned->t[2] = shiva_ice_pieces[i].place.vz;
        CompMatrix(space, turned, &shiva_ice_piece_matrices[i]);
    }
}

/*
 * @routine m_siva 801B3B10 DrawShivaIceBlockTask
 * WHAT IT DOES: Draws one block of ice: it grows, stands, bursts and fades.
 * HOW: Five frames to its full size, whole up to frame 24, and in pieces for the 30 frames after that.
 * Entry: the running task: in state which block it is, the turn and its growth, the matrix, the first piece. Exit: nothing.
 */
void DrawShivaIceBlockTask(void)
{
    ShivaTask *task;
    s32 frame;
    s32 part;

    task = SHIVA_TASK;
    shiva_ice_request.model = shiva_ice_meshes[task->state];
    frame = task->frame;
    if (frame < 25) {
        if (frame < 5) {
            part = (frame << 12) / 5;
            shiva_ice_block_work->scale.vx = shiva_ice_block_work->scale.vy = shiva_ice_block_work->scale.vz = part * ICE_SCALE >> 12;
        } else {
            shiva_ice_block_work->scale.vx = shiva_ice_block_work->scale.vy = shiva_ice_block_work->scale.vz = ICE_SCALE;
        }
        CompMatrix(&shiva_view_matrix, task->matrix, &shiva_ice_block_work->matrix);
        ScaleMatrix(&shiva_ice_block_work->matrix, &shiva_ice_block_work->scale);
        SetRotMatrix(&shiva_ice_block_work->matrix);
        SetTransMatrix(&shiva_ice_block_work->matrix);
        battle_packet_pointer = DrawShivaIceMesh(&shiva_ice_request, battle_frame->depths, 12, battle_packet_pointer);
    } else {
        frame -= 25;
        if (frame < 30) {
            part = (frame << 12) / 30;
            if (!frame) {
                shiva_ice_block_work->scale.vx = shiva_ice_block_work->scale.vy = shiva_ice_block_work->scale.vz = ICE_SCALE;
                ScaleMatrix(task->matrix, &shiva_ice_block_work->scale);
            }
            RotMatrixYXZ(&task->place, &shiva_ice_block_work->matrix);
            if (!battle_paused) {
                task->place.vx += task->step.vx;
                task->place.vy += task->step.vy;
                task->place.vz += task->step.vz;
            }
            CompMatrix(&shiva_view_matrix, task->matrix, &shiva_ice_block_work->space);
            MoveShivaIcePieces(shiva_ice_meshes[task->state], task->firstPiece, &shiva_ice_block_work->matrix, &shiva_ice_block_work->space);
            SetFarColor(0, 0, 0);
            shiva_ice_request.fade = part;
            battle_packet_pointer = DrawShivaIcePieces(&shiva_ice_request, battle_frame->depths, 12, battle_packet_pointer, &shiva_ice_piece_matrices[task->firstPiece]);
        } else {
            task->state = -1;
            return;
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_siva 801B3E00 StartShivaIceBlocksTask
 * WHAT IT DOES: Starts the four blocks of ice.
 * HOW: Each stands at a place of its own and leans the way that place lies. Their pieces follow one another in one list.
 * Entry: the running task, which ends. Exit: nothing.
 */
void StartShivaIceBlocksTask(void)
{
    ShivaTask *task;
    ShivaTask *block;
    s32 piece;
    s32 i;

    task = SHIVA_TASK;
    if (!battle_paused) {
        piece = 0;
        for (i = 0; i < ICE_BLOCKS; i++) {
            block = NEW_SHIVA_TASK(DrawShivaIceBlockTask);
            block->state = i;
            block->place.vx = block->place.vy = block->place.vz = 0;
            block->step.vx = rand() % 256 - 128;
            block->step.vy = rand() % 256 - 128;
            block->step.vz = rand() % 256 - 128;
            BuildDirectionMatrix(&shiva_ice_places[i], &shiva_ice_matrices[i]);
            shiva_ice_matrices[i].t[0] = shiva_ice_places[i].vx;
            shiva_ice_matrices[i].t[1] = shiva_ice_places[i].vy;
            shiva_ice_matrices[i].t[2] = shiva_ice_places[i].vz;
            block->matrix = &shiva_ice_matrices[i];
            block->firstPiece = piece;
            piece = PrepareShivaIcePieces(shiva_ice_meshes[i], piece);
        }
        task->state = -1;
    }
}

/*
 * @routine m_siva 801B3FD4 DrawShivaSmokeTask
 * WHAT IT DOES: Draws one cloud of smoke.
 * HOW: A sprite that stands upright along its own matrix and turns to the viewer, one picture for each frame. It ends with the last picture.
 * Entry: the running task: the matrix, the size. Exit: nothing.
 */
void DrawShivaSmokeTask(void)
{
    ShivaTask *task;

    task = SHIVA_TASK;
    CompMatrix(&shiva_view_matrix, task->matrix, &shiva_smoke_work->matrix);
    OrthonormalizeFromSecondColumn(&shiva_smoke_work->matrix);
    shiva_smoke_work->scale.vx = shiva_smoke_work->scale.vy = shiva_smoke_work->scale.vz = task->size;
    ScaleMatrix(&shiva_smoke_work->matrix, &shiva_smoke_work->scale);
    SetRotMatrix(&shiva_smoke_work->matrix);
    SetTransMatrix(&shiva_smoke_work->matrix);
    shiva_smoke_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&shiva_smoke_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= shiva_smoke_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_siva 801B40F0 SpreadShivaSmokeTask
 * WHAT IT DOES: Lets smoke rise round the blocks of ice for 15 frames.
 * HOW: One cloud at each block in each frame, up to 800 units beside it, with a size of its own.
 * Entry: the running task. Exit: nothing.
 */
void SpreadShivaSmokeTask(void)
{
    ShivaTask *task;
    ShivaTask *smoke;
    s32 i;

    task = SHIVA_TASK;
    if (!battle_paused) {
        for (i = 0; i < ICE_BLOCKS; i++) {
            smoke = NEW_SHIVA_TASK(DrawShivaSmokeTask);
            shiva_smoke_start_work->point.vx = shiva_ice_places[i].vx + (rand() % 1600 - 800);
            shiva_smoke_start_work->point.vy = 0;
            shiva_smoke_start_work->point.vz = shiva_ice_places[i].vz + (rand() % 1600 - 800);
            BuildDirectionMatrix(&shiva_smoke_start_work->point, &shiva_smoke_matrices[shiva_smoke_count]);
            RotMatrixYXZ(&shiva_smoke_turn, &shiva_smoke_start_work->matrix);
            MulMatrix(&shiva_smoke_matrices[shiva_smoke_count], &shiva_smoke_start_work->matrix);
            shiva_smoke_matrices[shiva_smoke_count].t[0] = shiva_smoke_start_work->point.vx;
            shiva_smoke_matrices[shiva_smoke_count].t[1] = shiva_smoke_start_work->point.vy;
            shiva_smoke_matrices[shiva_smoke_count].t[2] = shiva_smoke_start_work->point.vz;
            smoke->matrix = &shiva_smoke_matrices[shiva_smoke_count];
            smoke->size = rand() % 0x2000 + 0x4000;
            shiva_smoke_count++;
        }
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        }
    }
}
