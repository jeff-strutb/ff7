/* snow_slope.h: the whole slope of the snowboard game (gfx/snow_slope.cpp). */
#ifndef FF7_SNOW_SLOPE_H
#define FF7_SNOW_SLOPE_H

void DrawWholeSlope(void);                       /* the ground, into the slope's lists */
void DrawWholeSlopeThings(void);                 /* what stands on the ground that was drawn last */
int  SlopeMist(int colour);                       /* a colour of the model that is drawn, in the mist it stands in */
int  IsSnowboardAhead(void);                     /* things are only looked at: no sound */

#endif
