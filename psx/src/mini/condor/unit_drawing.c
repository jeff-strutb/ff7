/* The drawing of the units, of the ring of units for hire and of the shade behind the list of units. */
#include "condor.h"
#include "gte.h"

#define FACE_WORK ((FortFaceWork *)0x1F800000)

#define gte_RotTrans(from, to, flag) \
    { gte_ldv0(from); gte_rtv0tr(); gte_stlvnl(to); gte_stflg(flag); }

/* Turns and draws the faces of a model that look at the camera. Gives the record it works in, which keeps the depth of
 * the last face. */
extern __inline__ FortFaceWork *DrawFortFaces(FortModel *model, u32 *ot, s32 buffer)
{
    FortFace *face;
    POLY_G3 *poly;
    FortFaceWork *work;
    s32 count;
    s32 i;

    face = model->faces;
    work = FACE_WORK;
    work->ot = ot;
    count = model->count;
    for (i = 0; i < count; i++, face++) {
        poly = &face->polys[buffer];
        gte_ldv3(&face->points[0], &face->points[1], &face->points[2]);
        gte_rtpt();
        gte_nclip();
        gte_stopz(&work->facing);
        if (work->facing > 0) {
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            gte_avsz3();
            gte_stotz(&work->depth);
            addPrim(&work->ot[work->depth], poly);
        }
    }
    return work;
}

/* The same for a shaded model, with the library's call. */
extern __inline__ void DrawShadedFaces(FortShadedModel *model, u32 *ot, s32 buffer)
{
    FortShadedFace *face;
    POLY_GT3 *poly;
    s32 count;
    s32 i;
    s32 p;
    s32 depth;
    s32 flag;

    face = model->faces;
    count = model->count;
    for (i = 0; i < count; i++, face++) {
        poly = &face->polys[buffer];
        if (RotAverageNclip3(&face->points[0], &face->points[1], &face->points[2], &poly->x0, &poly->x1, &poly->x2,
                             &p, &depth, &flag) > 0) {
            AddPrim(&ot[depth], poly);
        }
    }
}

/*
 * @routine condor 800A037C DrawFortListShade
 * WHAT IT DOES: Draws the shade that lies behind the list of units.
 * HOW: Sets the four corners from the size of the list, turns them as the camera does and adds the polygon of this
 *      draw buffer, then the draw mode it needs, to the same place of the list of packets.
 * Entry: the list of packets, the draw buffer's number. Exit: nothing.
 */
void DrawFortListShade(u32 *ot, s32 buffer)
{
    SVECTOR turn;
    SVECTOR place;
    VECTOR scale;
    MATRIX matrix;
    s32 flag;
    s32 p;
    s32 depth;
    FortBuffer *packets;
    FortShade *shade;
    POLY_F4 *poly;

    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    place.vx = fort_list_x - 256;
    place.vy = fort_list_y - 512;
    place.vz = 0;
    scale.vx = fort_camera_distance;
    scale.vy = fort_camera_distance;
    scale.vz = fort_camera_distance;
    PushMatrix();
    packets = fort_current_buffer;
    packets->shadeCorners[0].vx = packets->shadeCorners[2].vx = -32;
    packets->shadeCorners[1].vx = packets->shadeCorners[3].vx = fort_list_width * 2;
    packets->shadeCorners[0].vy = packets->shadeCorners[1].vy = -8;
    packets->shadeCorners[2].vy = packets->shadeCorners[3].vy = fort_list_height * 2;
    packets->shadeCorners[0].vz = packets->shadeCorners[1].vz = packets->shadeCorners[2].vz =
        packets->shadeCorners[3].vz = fort_camera_distance * 2;
    RotMatrix(&turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    RotTrans(&place, matrix.t, &flag);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    shade = &packets->shade;
    poly = &shade->polys[buffer];
    RotAverageNclip4(&packets->shadeCorners[0], &packets->shadeCorners[1], &packets->shadeCorners[2],
                     &packets->shadeCorners[3], &poly->x0, &poly->x1, &poly->x2, &poly->x3, &p, &depth, &flag);
    AddPrim(&ot[depth], poly);
    AddPrim(&ot[depth], shade);
    PopMatrix();
}

/*
 * @routine condor 800A0548 DrawFortUnits
 * WHAT IT DOES: Draws the units, their shots and the markers.
 * HOW: Each model is turned by the tilt of the ground first and then about its own axis. Units outside the view are
 *      left out. The unit that fades is drawn with the shaded model. Slots 67 and 68 are markers with shaded models of
 *      their own. While the list of units is open the shade behind it is drawn too. A bug of the original: the
 *      pointer to the camera's matrix is never set.
 * Entry: the list of packets, the draw buffer's number. Exit: nothing.
 */
void DrawFortUnits(u32 *ot, s32 buffer)
{
    MATRIX ground;
    MATRIX own;
    SVECTOR turn;
    SVECTOR origin;
    SVECTOR unused;
    s32 flag;
    MATRIX *camera;
    MATRIX *groundMatrix;
    MATRIX *ownMatrix;
    FortUnit *unit;
    s16 i;

    PushMatrix();
    groundMatrix = &ground;
    ownMatrix = &own;
    fort_camera_turn.vx = 0;
    fort_camera_turn.vy = 0;
    fort_camera_turn.vz = 0;
    fort_second_turn.vx = 0;
    fort_second_turn.vy = 0;
    fort_second_turn.vz = 0;
    fort_camera_place.vx = 0;
    fort_camera_place.vy = 0;
    fort_camera_place.vz = 0;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    origin.vx = 0;
    origin.vy = 0;
    origin.vz = 0;
    RotMatrix(&fort_camera_turn, camera);
    TransMatrix(camera, &fort_camera_place);
    SetRotMatrix(camera);
    SetTransMatrix(camera);
    unit = fort_units;
    for (i = 0; i < 40; unit++, i++) {
        if (unit->flags && fort_drawn_view_y + 240 >= unit->y && unit->y >= fort_drawn_view_y && fort_drawn_view_x + 320 >= unit->x &&
            unit->x >= fort_view_x) {
            PushMatrix();
            turn.vy = unit->turnY;
            RotMatrix(&unit->tilt, groundMatrix);
            gte_RotTrans(&unit->place, groundMatrix->t, &flag);
            gte_SetRotMatrix(groundMatrix);
            gte_SetTransMatrix(groundMatrix);
            RotMatrix(&turn, ownMatrix);
            MulRotMatrix(ownMatrix);
            ScaleMatrix(ownMatrix, &unit->scale);
            gte_RotTrans(&origin, ownMatrix->t, &flag);
            gte_SetRotMatrix(ownMatrix);
            gte_SetTransMatrix(ownMatrix);
            if (unit->fadeTime && fading_fort_unit == i) {
                DrawShadedFaces(&fort_fading_model, ot, buffer);
            } else {
                DrawFortFaces(&fort_models[i], ot, buffer);
            }
            PopMatrix();
        }
    }
    for (i = 40; i < 52; i++) {
        unit = &fort_units[i];
        if (unit->flags) {
            PushMatrix();
            turn.vy = unit->turnY;
            RotMatrix(&unit->tilt, groundMatrix);
            gte_RotTrans(&unit->place, groundMatrix->t, &flag);
            gte_SetRotMatrix(groundMatrix);
            gte_SetTransMatrix(groundMatrix);
            RotMatrix(&turn, ownMatrix);
            MulRotMatrix(ownMatrix);
            ScaleMatrix(ownMatrix, &unit->scale);
            gte_RotTrans(&origin, ownMatrix->t, &flag);
            gte_SetRotMatrix(ownMatrix);
            gte_SetTransMatrix(ownMatrix);
            DrawFortFaces(&fort_models[i], ot, buffer);
            PopMatrix();
        }
    }
    for (i = 67; i < UNIT_SLOTS; i++) {
        unit = &fort_units[i];
        if (unit->flags) {
            PushMatrix();
            turn.vy = unit->turnY;
            RotMatrix(&unit->tilt, groundMatrix);
            gte_RotTrans(&unit->place, groundMatrix->t, &flag);
            gte_SetRotMatrix(groundMatrix);
            gte_SetTransMatrix(groundMatrix);
            RotMatrix(&turn, ownMatrix);
            MulRotMatrix(ownMatrix);
            ScaleMatrix(ownMatrix, &unit->scale);
            gte_RotTrans(&origin, ownMatrix->t, &flag);
            gte_SetRotMatrix(ownMatrix);
            gte_SetTransMatrix(ownMatrix);
            switch (i) {
            case 68:
                DrawShadedFaces(&fort_second_marker_model, ot, buffer);
                break;
            case 67:
                DrawShadedFaces(&fort_first_marker_model, ot, buffer);
                break;
            default:
                DrawFortFaces(&fort_models[i], ot, buffer);
                break;
            }
            PopMatrix();
        }
    }
    if (fort_state == FORT_SHOWS_LIST) {
        DrawFortListShade(ot, buffer);
    }
    PopMatrix();
}

/*
 * @routine condor 800A115C DrawHireWheel
 * WHAT IT DOES: Draws the ring of units that can be hired, while one is being chosen.
 * HOW: The ring has a matrix of its own, and the eleven slots from 52 on are drawn on it. The deepest place used is
 *      kept. A unit that comes in a group shows up to three more pictures, slots 64 to 66; a table gives each its
 *      model, 0 for none, and its place. Last comes the picture behind the ring. A bug of the original: the pointer
 *      to the camera's matrix is never set.
 * Entry: the list of packets, the draw buffer's number. Exit: fort_draw_depth is the deepest place.
 */
void DrawHireWheel(u32 *ot, s32 buffer)
{
    MATRIX ground;
    MATRIX own;
    SVECTOR turn;
    SVECTOR origin;
    SVECTOR ringPlace;
    s16 group[27] = {
        2, 34, 21, 1, 12, 21, 0, 0, 0,
        1, 12, 21, 0, 0, 0, 2, 34, 24,
        0, 0, 0, 2, 34, 21, 1, 12, 24
    };
    s32 flag;
    MATRIX *camera;
    MATRIX *groundMatrix;
    MATRIX *ownMatrix;
    FortUnit *unit;
    FortFaceWork *work;
    POLY_FT4 *back;
    s16 i;
    s32 part;
    s32 at;

    if (fort_state == FORT_HIRES) {
        PushMatrix();
        fort_camera_turn.vx = 0;
        fort_camera_turn.vy = 0;
        fort_camera_turn.vz = 0;
        fort_second_turn.vx = 0;
        fort_second_turn.vy = 0;
        fort_second_turn.vz = 0;
        fort_camera_place.vx = 0;
        fort_camera_place.vy = 0;
        fort_camera_place.vz = 0;
        turn.vx = 0;
        turn.vy = 0;
        turn.vz = 0;
        origin.vx = 0;
        origin.vy = 0;
        origin.vz = 0;
        RotMatrix(&fort_camera_turn, camera);
        TransMatrix(camera, &fort_camera_place);
        SetRotMatrix(camera);
        SetTransMatrix(camera);
        ringPlace.vx = 0;
        ringPlace.vy = 0;
        ringPlace.vz = hire_ring_height;
        PushMatrix();
        RotMatrix(&hire_ring_turn, hire_ring_matrix);
        ScaleMatrix(hire_ring_matrix, &hire_ring_scale);
        groundMatrix = &ground;
        ownMatrix = &own;
        gte_RotTrans(&ringPlace, hire_ring_matrix->t, &flag);
        gte_SetRotMatrix(hire_ring_matrix);
        gte_SetTransMatrix(hire_ring_matrix);
        for (i = 52; i < 63; i++) {
            unit = &fort_units[i];
            if (unit->flags) {
                PushMatrix();
                turn.vy = unit->turnY;
                RotMatrix(&unit->tilt, groundMatrix);
                gte_RotTrans(&unit->place, groundMatrix->t, &flag);
                gte_SetRotMatrix(groundMatrix);
                gte_SetTransMatrix(groundMatrix);
                RotMatrix(&turn, ownMatrix);
                MulRotMatrix(ownMatrix);
                ScaleMatrix(ownMatrix, &unit->scale);
                gte_RotTrans(&origin, ownMatrix->t, &flag);
                gte_SetRotMatrix(ownMatrix);
                gte_SetTransMatrix(ownMatrix);
                work = DrawFortFaces(&fort_models[i], ot, buffer);
                if (work->depth > fort_draw_depth) {
                    fort_draw_depth = work->depth;
                }
                PopMatrix();
            }
        }
        PopMatrix();
        part = 0;
        if (hire_group) {
            for (i = 64; i < 67; i++) {
                unit = &fort_units[i];
                at = (hire_group - 1) * 9 + part * 3;
                part++;
                if (unit->flags && group[at]) {
                    unit->place.vx = group[at + 1];
                    unit->place.vy = group[at + 2];
                    PushMatrix();
                    turn.vy = unit->turnY;
                    RotMatrix(&unit->tilt, groundMatrix);
                    gte_RotTrans(&unit->place, groundMatrix->t, &flag);
                    gte_SetRotMatrix(groundMatrix);
                    gte_SetTransMatrix(groundMatrix);
                    RotMatrix(&turn, ownMatrix);
                    MulRotMatrix(ownMatrix);
                    ScaleMatrix(ownMatrix, &unit->scale);
                    gte_RotTrans(&origin, ownMatrix->t, &flag);
                    gte_SetRotMatrix(ownMatrix);
                    gte_SetTransMatrix(ownMatrix);
                    DrawFortFaces(&fort_models[i], ot, buffer);
                    PopMatrix();
                }
            }
        }
        PopMatrix();
        back = &fort_current_buffer->ringBack;
        back->u0 = 0;
        back->v0 = 48;
        back->u1 = 95;
        back->v1 = 48;
        back->u2 = 0;
        back->v2 = 111;
        back->u3 = 95;
        back->v3 = 111;
        back->x0 = 160;
        back->y0 = 136;
        back->x1 = 255;
        back->y1 = 136;
        back->x2 = 160;
        back->y2 = 199;
        back->x3 = 255;
        back->y3 = 199;
        AddPrim(&fort_current_buffer->ot[0], back);
    }
}
