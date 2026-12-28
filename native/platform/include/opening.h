/* opening.h: the picture behind the names of the opening, sharper than the six parts the game has of it
 * (platform/gfx/opening.c) */
#ifndef FF7_OPENING_H
#define FF7_OPENING_H
#ifdef __cplusplus
extern "C" {
#endif
int  opening_load(void);                         /* 1 when it is there; the first time takes a tenth of a second */
int  opening_due(void);                          /* this step shows it: 0 when the game's own must do */
void opening_draw(void);                         /* draws it if it is due */
void opening_free(void);
#ifdef __cplusplus
}
#endif
#endif
