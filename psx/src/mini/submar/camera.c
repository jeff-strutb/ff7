/* The camera of the submarine game. */
#include "ff7.h"
#include "gte.h"
#include "submar.h"
#include "submar_gte.h"

/* The camera's part of the fast RAM. */
typedef struct {
    SVECTOR angles;
    VECTOR place;
} CameraWork;

#define CAMERA_WORK ((CameraWork *)0x1F800000)

/* The sine and the cosine of an angle as one word: the cosine is the upper half. */
#define SINE_COSINE(angle) (*(u32 *)&sin_cos_rows[((angle) + 0x1000) & 0xFFF])

/*
 * @routine submar 800A1BE8 UpdateSubCamera
 * WHAT IT DOES: Works out the camera's matrix from the player's place and view.
 * HOW: The angles are those of the view, of the submarine's lean and of the camera, taken backwards. The place is
 *      turned by the matrix and becomes its shift, and the camera stands back by its offset.
 * Entry: the player. Exit: sub_camera_matrix, which the geometry processor holds too.
 */
void UpdateSubCamera(void)
{
    s32 y, z;

    CAMERA_WORK->angles.vx = -player_sub.viewRot.vx - player_sub.turnRate.vx;
    if (player_sub.keepsPitch == 0) {
        CAMERA_WORK->angles.vx -= player_sub.cameraRot.vx;
    }
    CAMERA_WORK->angles.vy = -player_sub.cameraRot.vy - player_sub.viewRot.vy - player_sub.turnRate.vy;
    CAMERA_WORK->angles.vz = -player_sub.cameraRot.vz - player_sub.viewRot.vz - player_sub.turnRate.vz;
    SubCameraTurnMatrix(&CAMERA_WORK->angles, &sub_camera_matrix);
    CAMERA_WORK->place.vx = player_sub.pos.vx >> 12;
    CAMERA_WORK->place.vy = player_sub.pos.vy >> 12;
    CAMERA_WORK->place.vz = player_sub.pos.vz >> 12;
    gte_SetRotMatrix(&sub_camera_matrix);
    gte_ldlvl(&CAMERA_WORK->place);
    gte_rtir();
    gte_stlvnl(&CAMERA_WORK->place);
    sub_camera_matrix.t[0] = -CAMERA_WORK->place.vx;
    y = CAMERA_WORK->place.vy;
    z = CAMERA_WORK->place.vz;
    sub_camera_matrix.t[1] = -y;
    sub_camera_matrix.t[2] = player_sub.cameraOffset - z;
    gte_SetTransMatrix(&sub_camera_matrix);
}

/*
 * @routine submar 800A1DA0 SubCameraTurnMatrix
 * WHAT IT DOES: Makes the matrix of three turns, one after the other.
 * HOW: The turn about y goes column by column through the turn about x, and the result through the turn about z. The
 *      columns stay in registers until the last step.
 * Entry: the three angles, 4096 to a full turn; the matrix to fill. Exit: the matrix.
 */
void SubCameraTurnMatrix(SVECTOR *angles, MATRIX *matrix)
{
    u32 pair;

    {
        s32 cosine;
        s32 sine;

        pair = SINE_COSINE(angles->vx);
        cosine = pair >> 16;
        sine = pair & 0xFFFF;
        gte_ldR11R12(4096);
        gte_ldR13R21_0();
        pair = (-sine << 16) | cosine;
        gte_ldR22R23(pair);
        pair = sine << 16;
        gte_ldR31R32(pair);
        gte_ldR33(cosine);
    }
    {
        s32 cosine;
        s32 sine;
        s32 negative;                /* first both values, then the sine taken backwards */

        negative = SINE_COSINE(angles->vy);
        cosine = (u32)negative >> 16;
        sine = negative & 0xFFFF;
        negative = -sine;
        gte_ldVXYZ0(cosine, negative);
        gte_rtv0();
        gte_ldVXY1(4096 << 16);
        gte_ldVZ1_0();
        gte_ldVXY2(sine);
        gte_ldVZ2(cosine);
    }
    gte_getcolumn();
    gte_rtv1();
    gte_packcolumn();
    gte_ldcolumn0();
    gte_getcolumn();
    gte_rtv2();
    gte_packcolumn();
    gte_ldcolumn1();
    gte_getcolumn();
    gte_packcolumn();
    gte_ldcolumn2();
    {
        s32 cosine;
        s32 sine;

        pair = SINE_COSINE(angles->vz);
        cosine = pair >> 16;
        sine = pair & 0xFFFF;
        pair = (-sine << 16) | cosine;
        gte_ldR11R12(pair);
        pair = sine << 16;
        gte_ldR13R21(pair);
        gte_ldR22R23(cosine);
        gte_ldR31R32_0();
        gte_ldR33(4096);
    }
    gte_rtv0();
    gte_getcolumn();
    gte_rtv1();
    gte_stcolumn0(matrix);
    gte_getcolumn();
    gte_rtv2();
    gte_stcolumn1(matrix);
    gte_getcolumn();
    gte_stcolumn2(matrix);
}
