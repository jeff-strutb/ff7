/* model_touch.cpp: effects 11 and 12 of the field's scripts (psx/src/field/model_depth_mix.c, model_cut.c), done to
 * the corners as they are drawn. 11 adds a colour to what lies before a distance along an axis: it goes from one
 * colour there to another farther off. 12 presses what lies beyond a plane onto it, and leaves out the faces that lie
 * beyond with all their corners. */
#include <math.h>
#include <string.h>
#include "records.h"
#include "kept.h"
#include "model_touch.h"

enum { MODELS = 64, AXIS = 0xC, IN_VIEW = 0x10 };

typedef struct { short v[8]; unsigned char how; } Touch;       /* 11: colour, distance, twice; 12: way, distance */
static KEPT Touch s_touch[2][MODELS];

static const Touch *s_now;
static int s_effect;
static float s_view[16], s_back[9];              /* the turn back from the view */

void KeepModelTouch(int model, int effect, const unsigned char *bytes)
{
    Touch *t;
    if (model < 0 || model >= MODELS)
        return;
    t = &s_touch[effect == TOUCH_CUT][model];
    for (int i = 0; i < (effect == TOUCH_CUT ? 4 : 8); i++)
        t->v[i] = (short)(bytes[2 + i * 2] | bytes[3 + i * 2] << 8);
    if (effect == TOUCH_MIX)
        t->how = bytes[18];
}

void BeginModelTouch(int model, int effect, const float *view)
{
    const float *m = view;
    float det;
    if (model < 0 || model >= MODELS)
        return;
    memcpy(s_view, view, sizeof s_view);
    s_back[0] = m[5] * m[10] - m[6] * m[9], s_back[1] = m[2] * m[9] - m[1] * m[10], s_back[2] = m[1] * m[6] - m[2] * m[5];
    s_back[3] = m[6] * m[8] - m[4] * m[10], s_back[4] = m[0] * m[10] - m[2] * m[8], s_back[5] = m[2] * m[4] - m[0] * m[6];
    s_back[6] = m[4] * m[9] - m[5] * m[8], s_back[7] = m[1] * m[8] - m[0] * m[9], s_back[8] = m[0] * m[5] - m[1] * m[4];
    det = m[0] * s_back[0] + m[1] * s_back[3] + m[2] * s_back[6];
    if (det == 0)
        return;
    for (int i = 0; i < 9; i++)
        s_back[i] /= det;
    s_effect = effect;
    s_now = &s_touch[effect == TOUCH_CUT][model];
}

void EndModelTouch(void) { s_now = 0; }

static void to_view(float *seen, const Vertex *v)
{
    const float *m = dev_world.m;
    for (int i = 0; i < 3; i++)
        seen[i] = v->x * m[i] + v->y * m[4 + i] + v->z * m[8 + i] + m[12 + i];
}

static void to_field(float *place, const float *seen)
{
    float x = seen[0] - s_view[3], y = seen[1] - s_view[7], z = seen[2] - s_view[11];
    for (int i = 0; i < 3; i++)
        place[i] = x * s_back[i * 3] + y * s_back[i * 3 + 1] + z * s_back[i * 3 + 2];
}

static uint32_t with_mix(const float *seen, uint32_t argb, int twice)
{
    int axis = (s_now->how & AXIS) >> 2;
    float place[3], along, share, sign = 1;
    uint32_t out = argb & 0xff000000u;
    if (axis > 2 || s_now->v[7] == s_now->v[3])
        return argb;
    if (s_now->how & IN_VIEW) {
        sign = axis ? -1.0f : 1.0f;
        along = seen[axis] * sign;
        sign = axis == 2 ? -1.0f : 1.0f;         /* only the depth's two distances change their sign with it */
    } else {
        to_field(place, seen);
        along = place[axis];
    }
    share = along - sign * s_now->v[3];
    if (share >= 0)
        return argb;
    share /= sign * (s_now->v[7] - s_now->v[3]);
    for (int i = 0; i < 3; i++) {
        float mixed = s_now->v[i] + (s_now->v[4 + i] - s_now->v[i]) * share;
        float to = (float)(argb >> (16 - i * 8) & 255) + (twice ? mixed * 2 : mixed);
        out |= (uint32_t)(to < 0 ? 0 : to > 255 ? 255 : to) << (16 - i * 8);
    }
    return out;
}

/* 1 when the corner lay beyond the plane; it is put onto it */
static int press(float *seen)
{
    float way[3], place[3], length = 0, beyond;
    for (int i = 0; i < 3; i++)
        length += (float)s_now->v[i] * s_now->v[i];
    if (length == 0)
        return 0;
    length = sqrtf(length);
    to_field(place, seen);
    beyond = s_now->v[3];
    for (int i = 0; i < 3; i++) {
        way[i] = s_now->v[i] / length;
        beyond -= way[i] * place[i];
    }
    if (beyond <= 0)
        return 0;
    for (int i = 0; i < 3; i++)
        seen[i] += beyond * (way[0] * s_view[i * 4] + way[1] * s_view[i * 4 + 1] + way[2] * s_view[i * 4 + 2]);
    return 1;
}

int touches_models(void) { return s_now != 0; }

/* The corners v, as they are to be drawn, in the view. pressed gets a mark for each that was beyond the plane. */
void touch_vertices(const Vertex *v, int n, int textured, float (*seen)[3], uint32_t *argb, unsigned char *pressed)
{
    for (int i = 0; i < n; i++) {
        to_view(seen[i], &v[i]);
        pressed[i] = 0;
        argb[i] = v[i].argb;
        if (s_effect == TOUCH_CUT)
            pressed[i] = (unsigned char)press(seen[i]);
        else
            argb[i] = with_mix(seen[i], argb[i], textured);        /* 128 leaves a picture as it is there, 255 here */
    }
}
