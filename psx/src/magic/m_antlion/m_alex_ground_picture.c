/* The same code as magic/m_alex/ground_picture.c, with the addresses of m_antlion (tools/clone.py). */
#include "ff7.h"
extern MATRIX whirlsand_space;
extern SVECTOR whirlsand_turn;
extern MATRIX ground_picture_view;
extern MATRIX ground_picture_place;
extern RECT ground_picture_area;
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
void TakeWhirlsandGroundPicture(MATRIX *matrix, RECT *area);

/*
 * @routine m_antlion 801B1F10 TakeWhirlsandGround
 * WHAT IT DOES: Makes the picture of the ground at the place of the effect.
 * HOW: Looks straight down on it. When the effect is turned round, the picture's place along z is
 *      not negated.
 * Entry: nothing. Exit: nothing.
 */
void TakeWhirlsandGround(void)
{
    MATRIX matrix;

    ground_picture_place.m[0][0] = ground_picture_place.m[2][2] = whirlsand_space.m[0][0];
    if (whirlsand_turn.vy) {
        ground_picture_place.t[2] = whirlsand_space.t[2];
    } else {
        ground_picture_place.t[2] = -whirlsand_space.t[2];
    }
    CompMatrix(&ground_picture_view, &ground_picture_place, &matrix);
    TakeWhirlsandGroundPicture(&matrix, &ground_picture_area);
}
