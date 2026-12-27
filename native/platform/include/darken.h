/* darken.h: the drawings that take light away (gfx/darken.cpp) */
#ifndef FF7_DARKEN_H
#define FF7_DARKEN_H
#define BLEND_DARKEN 2                           /* the blend mode: the picture less the drawing */
#define PASS_DARKEN 4                            /* the pass of DrawDrawingSets and DrawPrimitiveSprites that draws them */
#define KIND_DARKEN 8                            /* what it adds to an entry's kind, as 4 is for the other blended ones */

/* The blend mode of an entry of a list of drawings, 0 to 6. */
int DrawingBlend(const void *requests, int entry, int flags);
/* Gives a picture that takes light away the colours it had before the PC game painted it anew. */
void RepaintDarkening(const char *picture, TextureImage *image);
/* Takes a colour away from the stage behind the actors, in the next picture. */
void DarkenStage(int red, int green, int blue);
void DrawStageDarkening(void);                   /* when the stage has been drawn */
#endif
