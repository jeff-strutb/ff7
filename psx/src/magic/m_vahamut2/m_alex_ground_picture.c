/* The same code as magic/m_alex/ground_picture.c, with the addresses of m_vahamut2 (tools/clone.py). */
#include "ff7.h"
extern MATRIX neo_bahamut_space;
extern SVECTOR neo_bahamut_turn;
extern MATRIX ground_picture_view;
extern MATRIX ground_picture_place;
extern RECT ground_picture_area;
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
void TakeNeoBahamutGroundPictures(MATRIX *matrix, RECT *area);

/*
 * @routine m_vahamut2 801B2A1C PrepareNeoBahamutGroundPictures
 * WHAT IT DOES: Makes the picture of the ground at the place where the summon stands.
 * HOW: Looks straight down on it. When the summon is turned round, the picture's place along z is
 *      not negated.
 * Entry: nothing. Exit: nothing.
 */
void PrepareNeoBahamutGroundPictures(void)
{
    MATRIX matrix;

    ground_picture_place.m[0][0] = ground_picture_place.m[2][2] = neo_bahamut_space.m[0][0];
    if (neo_bahamut_turn.vy) {
        ground_picture_place.t[2] = neo_bahamut_space.t[2];
    } else {
        ground_picture_place.t[2] = -neo_bahamut_space.t[2];
    }
    CompMatrix(&ground_picture_view, &ground_picture_place, &matrix);
    TakeNeoBahamutGroundPictures(&matrix, &ground_picture_area);
}
