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
/* Sets how a list without a picture is laid over what is there: 0 mixed by its opacity, 1 added, 2 taken away.
 * Answers the colour for that much of it, 0 to 255. */
int CoverColour(DrawingList *list, int amount, int blend = BLEND_DARKEN);
/* Draws a list of the ground of the world map as bright as the PlayStation does. Both have the same pictures and the
 * same light, but there 128 is a picture's full colour and here 255: so it is laid over itself once more. */
void DrawBright(DrawingList *list, GraphicsState *graphics);
extern int reelShades;                           /* the list of the shades over the slot reels (menu/menu_graphics.cpp) */
void DrawStageDarkening(void);                   /* when the stage has been drawn */
#endif
