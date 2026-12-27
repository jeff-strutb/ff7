/* model_touch.h: the two effects on a field's models that the PC version lost (gfx/model_touch.cpp) */
#ifndef FF7_MODEL_TOUCH_H
#define FF7_MODEL_TOUCH_H
enum { TOUCH_MIX = 11, TOUCH_CUT = 12 };         /* the script's numbers: colours by depth; cut off at a plane */
void KeepModelTouch(int model, int effect, const unsigned char *bytes);     /* the bytes as the script gives them */
/* What is drawn until the end is the model with this effect. view: the field's view, turns in rows. */
void BeginModelTouch(int model, int effect, const float *view);
void EndModelTouch(void);
#endif
