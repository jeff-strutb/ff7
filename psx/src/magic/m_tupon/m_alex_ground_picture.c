/* The same code as magic/m_alex/ground_picture.c, with the addresses of m_tupon (tools/clone.py). */
#include "ff7.h"
extern MATRIX typhon_scene_matrix;
extern SVECTOR typhon_scene_turn;
extern MATRIX ground_picture_view;
extern MATRIX ground_picture_place;
extern RECT ground_picture_area;
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
void CopyTyphonGround(MATRIX *matrix, RECT *area);

/*
 * @routine m_tupon 801B4104 PrepareTyphonGroundPicture
 * WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
 * HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
 *      not negated.
 * Entry: nothing. Exit: nothing.
 */
void PrepareTyphonGroundPicture(void)
{
    MATRIX matrix;

    ground_picture_place.m[0][0] = ground_picture_place.m[2][2] = typhon_scene_matrix.m[0][0];
    if (typhon_scene_turn.vy) {
        ground_picture_place.t[2] = typhon_scene_matrix.t[2];
    } else {
        ground_picture_place.t[2] = -typhon_scene_matrix.t[2];
    }
    CompMatrix(&ground_picture_view, &ground_picture_place, &matrix);
    CopyTyphonGround(&matrix, &ground_picture_area);
}
