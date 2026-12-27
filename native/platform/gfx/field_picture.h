/* field_picture.h: how a field's picture fills a wide window (field_picture.cpp) */
#ifndef FF7_FIELD_PICTURE_H
#define FF7_FIELD_PICTURE_H
void MeasureFieldPicture(void);
int FieldViewReach(void);
void MoveFieldRows(int cut);
void BeginFieldPicture(void);
void EndFieldPicture(void);
int LeaveFieldPicture(void);
int FilmMayBegin(void);
int IsFilmAwaited(void);
int film_waits(void);                         /* a film is asked for or has been read, and does not play yet */
int film_from_disc(void);                     /* platform/movie/movie_seam.cpp: one plays, and it is not one in memory */
#endif
