/* snow_slope.h: the whole slope of the snowboard game (gfx/snow_slope.cpp). */
#ifndef FF7_SNOW_SLOPE_H
#define FF7_SNOW_SLOPE_H

void DrawWholeSlope(void);                       /* the ground, into the slope's lists */
void DrawWholeSlopeThings(void);                 /* what stands on the ground that was drawn last */
int  DrawFaintTriangle(int first, int second, int third, int firstColour, int secondColour, int thirdColour);
                                                 /* a face of a model that stands far away; 0: it is drawn as ever */
void DrawFaintSlope(void);                       /* what of both one can see through, after all the rest */
int  IsSnowboardAhead(void);                     /* things are only looked at: no sound */

#endif
