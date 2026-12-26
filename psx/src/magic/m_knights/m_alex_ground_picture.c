/* The same code as magic/m_alex/ground_picture.c, with the addresses of m_knights (tools/clone.py). */
#include "ff7.h"
extern MATRIX knights_space;
extern SVECTOR knights_space_turn;
extern MATRIX ground_picture_view;
extern MATRIX ground_picture_place;
extern RECT ground_picture_area;
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
void TakeKnightsGroundPicture(MATRIX *matrix, RECT *area);

/*
 * @routine m_knights 801B3350 PhotographKnightsGround
 * WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
 * HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
 *      not negated.
 * Entry: nothing. Exit: nothing.
 */
void PhotographKnightsGround(void)
{
    MATRIX matrix;

    ground_picture_place.m[0][0] = ground_picture_place.m[2][2] = knights_space.m[0][0];
    if (knights_space_turn.vy) {
        ground_picture_place.t[2] = knights_space.t[2];
    } else {
        ground_picture_place.t[2] = -knights_space.t[2];
    }
    CompMatrix(&ground_picture_view, &ground_picture_place, &matrix);
    TakeKnightsGroundPicture(&matrix, &ground_picture_area);
}
