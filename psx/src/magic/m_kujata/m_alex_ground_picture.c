/* The same code as magic/m_alex/ground_picture.c, with the addresses of m_kujata (tools/clone.py). */
#include "ff7.h"
extern MATRIX summon_space;
extern SVECTOR summon_turn;
extern MATRIX ground_picture_view;
extern MATRIX ground_picture_place;
extern RECT ground_picture_area;
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
void DrawKjataGroundPicture(MATRIX *matrix, RECT *area);

/*
 * @routine m_kujata 801B75D8 PrepareKjataGroundPicture
 * WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
 * HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
 *      not negated.
 * Entry: nothing. Exit: nothing.
 */
void PrepareKjataGroundPicture(void)
{
    MATRIX matrix;

    ground_picture_place.m[0][0] = ground_picture_place.m[2][2] = summon_space.m[0][0];
    if (summon_turn.vy) {
        ground_picture_place.t[2] = summon_space.t[2];
    } else {
        ground_picture_place.t[2] = -summon_space.t[2];
    }
    CompMatrix(&ground_picture_view, &ground_picture_place, &matrix);
    DrawKjataGroundPicture(&matrix, &ground_picture_area);
}
