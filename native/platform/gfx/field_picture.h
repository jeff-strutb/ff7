/* field_picture.h: how a field's picture fills a wide window (field_picture.cpp) */
#ifndef FF7_FIELD_PICTURE_H
#define FF7_FIELD_PICTURE_H
#include "gfx.h"
void MeasureFieldPicture(void);
int FieldViewReach(void);
void MoveFieldRows(int cut);
void BeginFieldPicture(void);
void EndFieldPicture(void);
void BeginFieldModel(int model);              /* what is drawn until the end is this one of the field's models */
void EndFieldModel(void);
extern int field_model_drawn;                 /* 1 meanwhile: its corners go to SeeFieldModel */
void SeeFieldModel(const gfx_vtx *v, int count);
int LeaveFieldPicture(void);
int FilmMayBegin(void);
int IsFilmAwaited(void);
int film_waits(void);                         /* a film is asked for or has been read, and does not play yet */
extern int field_picture_on;                  /* 1 between BeginFieldPicture and EndFieldPicture */
int film_place(gfx_view_t *at);               /* movie_seam.cpp: where the film opened last is drawn; 0: it covers no screen */
/* how much larger what lies there must be to reach two edges of the window, without losing any of it */
static inline float film_zoom(const gfx_view_t *at)
{
    const float across = (gfx_view.x1 - gfx_view.x0) / (at->x1 - at->x0), down = (gfx_view.y1 - gfx_view.y0) / (at->y1 - at->y0);
    const float zoom = across < down ? across : down;
    return zoom > 1 ? zoom : 1;
}
int film_from_disc(void);                     /* platform/movie/movie_seam.cpp: one plays, and it is not one in memory */
#endif
