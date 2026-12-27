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
int film_from_disc(void);                     /* platform/movie/movie_seam.cpp: one plays, and it is not one in memory */
#endif
