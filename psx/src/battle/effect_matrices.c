/* Places and turns for the effects: where a part of a unit is, and matrices that face the camera or point along a
 * way. */
#include "battle_actions.h"

extern MATRIX billboard_matrix;

extern void SetDrawMode(DR_MODE *mode, s32 onScreen, s32 dither, s32 page, RECT *window);

/*
 * @routine battle 800D3994 GetActorBonePosition
 * WHAT IT DOES: Gives the place in the battle of a part of a unit.
 * HOW: The parts are kept as the camera sees them, so the camera's place and turn are taken off again.
 * Entry: the unit, the part, where the place goes. Exit: nothing.
 */
void GetActorBonePosition(s32 unit, s32 part, SVECTOR *place)
{
    MATRIX back;

    place->vx = battleModels[unit].parts[part].m.t[0] - battle_camera_matrix.m.t[0];
    place->vy = battleModels[unit].parts[part].m.t[1] - battle_camera_matrix.m.t[1];
    place->vz = battleModels[unit].parts[part].m.t[2] - battle_camera_matrix.m.t[2];
    TransposeMatrix(&battle_camera_matrix.m, &back);
    ApplyMatrixSV(&back, place, place);
}

/*
 * @routine battle 800D3A6C ViewMatrixToWorldPos
 * WHAT IT DOES: Gives the place in the battle that a matrix as seen by the camera stands for.
 * HOW: As GetActorBonePosition, for any matrix.
 * Entry: the matrix, where the place goes. Exit: nothing.
 */
void ViewMatrixToWorldPos(MATRIX *m, SVECTOR *place)
{
    MATRIX back;

    place->vx = m->t[0] - battle_camera_matrix.m.t[0];
    place->vy = m->t[1] - battle_camera_matrix.m.t[1];
    place->vz = m->t[2] - battle_camera_matrix.m.t[2];
    TransposeMatrix(&battle_camera_matrix.m, &back);
    ApplyMatrixSV(&back, place, place);
}

/*
 * @routine battle 800D41FC MakeMatrixRelative
 * WHAT IT DOES: Works out a matrix as seen from another one, mostly the camera.
 * HOW: Takes the distance, turns it back, and turns the matrix back too.
 * Entry: the matrix seen from, the matrix, where the result goes. Exit: nothing.
 */
void MakeMatrixRelative(MATRIX *base, MATRIX *m, MATRIX *result)
{
    result->t[0] = m->t[0] - base->t[0];
    result->t[1] = m->t[1] - base->t[1];
    result->t[2] = m->t[2] - base->t[2];
    TransposeMatrix(base, result);
    ApplyMatrixLV(result, (VECTOR *)result->t, (VECTOR *)result->t);
    MulMatrix(result, m);
}

/*
 * @routine battle 800D4284 PlaceBillboard
 * WHAT IT DOES: Sets the place of a matrix for a picture that faces the camera at a point.
 * HOW: The point goes through the camera. It can be moved along the line to the camera, so that the picture stands
 *      in front of what is there. The turn and scale of the matrix stay.
 * Entry: the point, how far to move it (less than 0 is nearer), the matrix. Exit: the matrix.
 */
MATRIX *PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *m)
{
    VECTOR way;
    s32 flag;

    SetRotMatrix(&battle_camera_matrix.m);
    SetTransMatrix(&battle_camera_matrix.m);
    RotTrans(place, (VECTOR *)m->t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)m->t, &way);
        m->t[0] += nearer * way.vx >> 12;
        m->t[1] += nearer * way.vy >> 12;
        m->t[2] += nearer * way.vz >> 12;
    }
    return m;
}

/*
 * @routine battle 800D4368 PlaceScaledBillboard
 * WHAT IT DOES: Makes everything ready to draw a scaled picture that faces the camera at a point.
 * HOW: As PlaceBillboard, with a matrix of its own that holds only the scale, and hands it to the geometry processor.
 * Entry: the point, the scale, how far to move it. Exit: the matrix, which the next call writes over.
 */
MATRIX *PlaceScaledBillboard(SVECTOR *place, s32 scale, s32 nearer)
{
    VECTOR way;
    s32 flag;

    billboard_matrix.m[0][0] = billboard_matrix.m[1][1] = billboard_matrix.m[2][2] = scale;
    SetRotMatrix(&battle_camera_matrix.m);
    SetTransMatrix(&battle_camera_matrix.m);
    RotTrans(place, (VECTOR *)billboard_matrix.t, &flag);
    if (nearer != 0) {
        VectorNormal((VECTOR *)billboard_matrix.t, &way);
        billboard_matrix.t[0] += nearer * way.vx >> 12;
        billboard_matrix.t[1] += nearer * way.vy >> 12;
        billboard_matrix.t[2] += nearer * way.vz >> 12;
    }
    SetRotMatrix(&billboard_matrix);
    SetTransMatrix(&billboard_matrix);
    return &billboard_matrix;
}

/*
 * @routine battle 800D4484 ChangeTexturePage
 * WHAT IT DOES: Sets the texture page and the kind of half clear drawing for what follows in the drawing list.
 * HOW: Makes a packet for it in the free memory.
 * Entry: the place in the drawing list, the page. Exit: nothing.
 */
void ChangeTexturePage(u32 *order, u16 page)
{
    DR_MODE *mode;

    mode = battle_packet_pointer;
    SetDrawMode(mode, 0, 1, page, NULL);
    AddPrim(order, mode);
    battle_packet_pointer = mode + 1;
}

/*
 * @routine battle 800D44E8 BuildDirectionMatrix
 * WHAT IT DOES: Builds a turn whose third axis points along a way.
 * HOW: The first axis is square to it and level; the second is worked out from the two. The value set at the start
 *      for the second axis is written over.
 * Entry: the way, where the matrix goes. Exit: nothing; only the turn is set.
 */
void BuildDirectionMatrix(SVECTOR *way, MATRIX *m)
{
    VECTOR first;
    VECTOR second = { 0, -0x1000, 0 };
    VECTOR third;

    third.vx = way->vx;
    third.vy = way->vy;
    third.vz = way->vz;
    VectorNormal(&third, &third);
    first.vx = third.vz;
    first.vy = 0;
    first.vz = -third.vx;
    VectorNormal(&first, &first);
    OuterProduct12(&third, &first, &second);
    VectorNormal(&second, &second);
    m->m[0][0] = first.vx;
    m->m[1][0] = first.vy;
    m->m[2][0] = first.vz;
    m->m[0][1] = second.vx;
    m->m[1][1] = second.vy;
    m->m[2][1] = second.vz;
    m->m[0][2] = third.vx;
    m->m[1][2] = third.vy;
    m->m[2][2] = third.vz;
}

/*
 * @routine battle 800D461C OrthonormalizeFromSecondColumn
 * WHAT IT DOES: Makes a turn right again from its second axis.
 * HOW: Keeps the way of the second axis, takes a first axis square to it, and works out the third from the two; all
 *      get the length 1.
 * Entry: the matrix. Exit: nothing.
 */
void OrthonormalizeFromSecondColumn(MATRIX *m)
{
    VECTOR first;
    VECTOR second;
    VECTOR third;

    second.vx = m->m[0][1];
    second.vy = m->m[1][1];
    second.vz = m->m[2][1];
    VectorNormal(&second, &second);
    m->m[0][1] = second.vx;
    m->m[1][1] = second.vy;
    m->m[2][1] = second.vz;
    first.vx = second.vy;
    first.vy = -second.vx;
    first.vz = 0;
    VectorNormal(&first, &first);
    m->m[0][0] = first.vx;
    m->m[1][0] = first.vy;
    m->m[2][0] = first.vz;
    OuterProduct12(&first, &second, &third);
    VectorNormal(&third, &third);
    m->m[0][2] = third.vx;
    m->m[1][2] = third.vy;
    m->m[2][2] = third.vz;
}
