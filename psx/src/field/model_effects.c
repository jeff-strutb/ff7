/* The drawing effects that a script puts on a model: which one runs, and those that keep something from picture to
 * picture. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

/* The last value of each part of a fade: bit is set in reached once it is there. */
#define FADE(value, step, end, bit) \
    value += step; \
    if (step >= 0 ? value >= end : value <= end) { \
        value = end; \
        reached |= bit; \
    }

/* A word into four bytes for an effect, low byte first. */
#define PUT_WORD(p, n, value) \
    (p)[n] = (value); \
    (p)[(n) + 1] = (value) >> 8; \
    (p)[(n) + 2] = (value) >> 16; \
    (p)[(n) + 3] = (value) >> 24

extern s8 own_drawing_state[];                                 /* for each model: how far effect 13 is, -1 when it is off */
extern s32 (**model_effect_routines)(Model *model, void *data);    /* the effects by their number */

void ModelPartDraw(ModelPart *part);
s32 ModelLight(Model *model, u8 *data);
s32 ModelTint(Model *model, u8 *data);
s32 ModelLimitTint(Model *model, u8 *data);

/*
 * @routine field 800AFDE4 ModelEffectsClear
 * WHAT IT DOES: Forgets the drawing effects of all models.
 * HOW: Writes how many calls the table holds, then clears that many behind the first entry. This is one entry too
 *      many: the last lies in the bytes for the next effect.
 * Entry: nothing. Exit: nothing.
 */
void ModelEffectsClear(void)
{
    EffectCall *calls = model_effect_state.calls;
    s32 count = 16;
    s32 i;

    calls[0].step = count;
    for (i = 0; i < count; i++) {
        calls[i + 1].step = 0;
        calls[i + 1].model = 0;
    }
}

/*
 * @routine field 800AFE1C ModelEffectRun
 * WHAT IT DOES: Runs the drawing effect of a model for one picture.
 * HOW: Effects 0 to 4 and 10 are done once, with the script's own bytes. Effect 5, a light at a place, first has
 *      that place turned into the view. Effects 6 to 9, 11 and 12 go on: the first time the script's bytes set them
 *      up, then two bytes run them until they say that they are over. Effect 13 gets the number of the model and
 *      the view as bytes and draws the model itself; with 2 as the script's first byte it is taken off, and the
 *      parts it hid are shown and drawn. While effect 13 is on, it takes the place of any other. Effect -1 shows
 *      all parts again.
 * Entry: the model, the script's bytes, the model's number, the matrix of the view. Exit: 1 when the effect is over.
 */
s32 ModelEffectRun(Model *model, u8 *data, s32 number, MATRIX *view)
{
    if ((own_drawing_state[number] == 1 || own_drawing_state[number] == 2) && model->effect != 13) {
        model->effect = 13;
        own_drawing_state[number] = -1;
    }
    if (model->effect == -1) {
        ModelPart *part = (ModelPart *)(model->data + model->parts_at);
        s32 i;

        for (i = 0; i < model->parts; i++) {
            part[i].on = 1;
        }
        return 1;
    }
    switch (model->effect) {
    case 0:
        data[3] = number;
        model_effect_routines[model->effect](model, data);
        model->effect = -1;
        return 1;
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12: {
        EffectCall *calls = model_effect_state.calls;

        if (data[0] == 0) {
            calls[number + 1].step = 0;
            calls[number + 1].model = number;
            data[1] = number;
            return model_effect_routines[model->effect](model, data);
        }
        if (calls[number + 1].step == 1) {
            return model_effect_routines[model->effect](model, &calls[number + 1]);
        }
        if (data[0] == 1) {
            calls[number + 1].step = 1;
            calls[number + 1].model = number;
            return model_effect_routines[model->effect](model, &calls[number + 1]);
        }
        return 1;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 10:
        model_effect_routines[model->effect](model, data);
        model->effect = -1;
        return 1;
    case 5: {
        SVECTOR *place = (SVECTOR *)0x1F800200;
        SVECTOR *seen = (SVECTOR *)0x1F800208;
        u8 *to = model_effect_state.data;

        place->vx = GET_SHORT(data, 0);
        place->vy = GET_SHORT(data, 2);
        place->vz = GET_SHORT(data, 4);
        gte_SetRotMatrix(view);
        gte_SetTransMatrix(view);
        gte_ldv0(place);
        gte_rt();
        gte_stsv(seen);
        PUT_SHORT(to, 0, seen->vx);
        PUT_SHORT(to, 2, seen->vy);
        PUT_SHORT(to, 4, seen->vz);
        PUT_SHORT(to, 6, GET_SHORT(data, 6));
        PUT_SHORT(to, 8, GET_SHORT(data, 8));
        PUT_SHORT(to, 10, GET_SHORT(data, 10));
        PUT_SHORT(to, 12, GET_SHORT(data, 12));
        PUT_SHORT(to, 14, GET_SHORT(data, 14));
        PUT_SHORT(to, 16, GET_SHORT(data, 16));
        PUT_SHORT(to, 18, GET_SHORT(data, 18));
        model_effect_routines[model->effect](model, to);
        model->effect = -1;
        return 1;
    }
    case 13: {
        u8 *to = model_effect_state.data;
        EffectCall *calls = model_effect_state.calls;

        if (data[0] == 2) {
            ModelPart *part = (ModelPart *)(model->data + model->parts_at);
            MATRIX *matrices = model->matrices;
            MATRIX *bone;
            s32 i;

            own_drawing_state[number] = -1;
            model->effect = -1;
            calls[number + 1].step = 0;
            for (i = 0; i < model->parts; i++) {
                bone = &matrices[part[i].bone];
                part[i].on = 1;
                gte_SetRotMatrix(bone);
                gte_SetTransMatrix(bone);
                ModelPartDraw(&part[i]);
            }
            return 0;
        }
        if (calls[number + 1].step == 1) {
            own_drawing_state[number] = 2;
            to[0] = 1;
        } else if (own_drawing_state[number] == -1) {
            own_drawing_state[number] = 1;
            to[0] = 0;
        } else if (own_drawing_state[number] == 1) {
            own_drawing_state[number] = 2;
            calls[number + 1].step = 1;
            calls[number + 1].model = number;
            to[0] = 1;
        }
        to[1] = number;
        PUT_SHORT(to, 2, view->m[0][0]);
        PUT_SHORT(to, 4, view->m[0][1]);
        PUT_SHORT(to, 6, view->m[0][2]);
        PUT_SHORT(to, 8, view->m[1][0]);
        PUT_SHORT(to, 10, view->m[1][1]);
        PUT_SHORT(to, 12, view->m[1][2]);
        PUT_SHORT(to, 14, view->m[2][0]);
        PUT_SHORT(to, 16, view->m[2][1]);
        PUT_SHORT(to, 18, view->m[2][2]);
        PUT_SHORT(to, 14, view->m[2][0]);
        PUT_SHORT(to, 16, view->m[2][1]);
        PUT_SHORT(to, 18, view->m[2][2]);
        PUT_WORD(to, 20, view->t[0]);
        PUT_WORD(to, 24, view->t[1]);
        PUT_WORD(to, 28, view->t[2]);
        model_effect_routines[model->effect](model, to);
        return 0;
    }
    }
    return 1;
}

/*
 * @routine field 800B480C ModelTintFade
 * WHAT IT DOES: Effect 6: adds a colour to a model and lets it move to an end value.
 * HOW: Set up, it keeps the colour, the end and the step of each part. Then every call paints the model with the
 *      colour as it is and takes one step. It is over one picture after all three parts have reached their ends.
 *      A first byte other than 0 or 1 leaves the result open.
 * Entry: the model, the effect's bytes: 0 and the model's number, then nine shorts and the byte that says whether
 *        polygons outside the picture are painted; or 1 and the number. Exit: 0 while it goes on, 1 when it is set
 *        up or over.
 */
s32 ModelTintFade(Model *model, u8 *data)
{
    TintFade *fade = &model_effect_state.kept[data[1]].tint;
    u8 *to;
    s32 reached;

    switch (data[0]) {
    case 0:
        fade->r = GET_SHORT(data, 2);
        fade->g = GET_SHORT(data, 4);
        fade->b = GET_SHORT(data, 6);
        fade->end_r = GET_SHORT(data, 8);
        fade->end_g = GET_SHORT(data, 10);
        fade->end_b = GET_SHORT(data, 12);
        fade->step_r = GET_SHORT(data, 14);
        fade->step_g = GET_SHORT(data, 16);
        fade->step_b = GET_SHORT(data, 18);
        fade->all = data[20];
        fade->done = 0;
        return 1;
    case 1:
        to = model_effect_state.data;
        PUT_SHORT(to, 0, fade->r);
        PUT_SHORT(to, 2, fade->g);
        PUT_SHORT(to, 4, fade->b);
        to[6] = fade->all;
        reached = 0;
        ModelTint(model, to);
        if (fade->done == 0) {
            FADE(fade->r, fade->step_r, fade->end_r, 1);
            FADE(fade->g, fade->step_g, fade->end_g, 2);
            FADE(fade->b, fade->step_b, fade->end_b, 4);
            if (reached == 7) {
                fade->done++;
            }
            return 0;
        }
        return 1;
    }
}

/*
 * @routine field 800B4B04 ModelLightKeep
 * WHAT IT DOES: Effect 7: gives a model lights of its own, for as long as the script wants.
 * HOW: Set up, it keeps the colours and directions. Then every call lights the model with them.
 * Entry: the model, the effect's bytes: 0 and the model's number, then the colour everywhere, three colours and
 *        nine shorts of directions; or 1 and the number. Exit: 1 when it is set up, else 0: it never ends.
 */
s32 ModelLightKeep(Model *model, u8 *data)
{
    LightSet *lights = &model_effect_state.kept[data[1]].lights;
    u8 *to;

    switch (data[0]) {
    case 0:
        lights->back[0] = data[2];
        lights->back[1] = data[3];
        lights->back[2] = data[4];
        lights->colors[0] = data[5];
        lights->colors[1] = data[6];
        lights->colors[2] = data[7];
        lights->colors[3] = data[8];
        lights->colors[4] = data[9];
        lights->colors[5] = data[10];
        lights->colors[6] = data[11];
        lights->colors[7] = data[12];
        lights->colors[8] = data[13];
        lights->directions[0] = GET_SHORT(data, 14);
        lights->directions[1] = GET_SHORT(data, 16);
        lights->directions[2] = GET_SHORT(data, 18);
        lights->directions[3] = GET_SHORT(data, 20);
        lights->directions[4] = GET_SHORT(data, 22);
        lights->directions[5] = GET_SHORT(data, 24);
        lights->directions[6] = GET_SHORT(data, 26);
        lights->directions[7] = GET_SHORT(data, 28);
        lights->directions[8] = GET_SHORT(data, 30);
        return 1;
    case 1:
        to = model_effect_state.data;
        to[0] = lights->back[0];
        to[1] = lights->back[1];
        to[2] = lights->back[2];
        to[3] = lights->colors[0];
        to[4] = lights->colors[1];
        to[5] = lights->colors[2];
        to[6] = lights->colors[3];
        to[7] = lights->colors[4];
        to[8] = lights->colors[5];
        to[9] = lights->colors[6];
        to[10] = lights->colors[7];
        to[11] = lights->colors[8];
        PUT_SHORT(to, 12, lights->directions[0]);
        PUT_SHORT(to, 14, lights->directions[1]);
        PUT_SHORT(to, 16, lights->directions[2]);
        PUT_SHORT(to, 18, lights->directions[3]);
        PUT_SHORT(to, 20, lights->directions[4]);
        PUT_SHORT(to, 22, lights->directions[5]);
        PUT_SHORT(to, 24, lights->directions[6]);
        PUT_SHORT(to, 26, lights->directions[7]);
        PUT_SHORT(to, 28, lights->directions[8]);
        ModelLight(model, to);
        break;
    }
    return 0;
}

/*
 * @routine field 800B4EAC ModelLimitTintFade
 * WHAT IT DOES: Effect 8: adds a colour to what lies beyond a limit; colour and limit move to end values.
 * HOW: Like effect 6, with the limit as a fourth part.
 * Entry: the model, the effect's bytes: 0 and the model's number, then twelve shorts and the byte that says how it
 *        is painted; or 1 and the number. Exit: 0 while it goes on, 1 when it is set up or over.
 */
s32 ModelLimitTintFade(Model *model, u8 *data)
{
    LimitFade *fade = &model_effect_state.kept[data[1]].limit;
    u8 *to;
    s32 reached;

    switch (data[0]) {
    case 0:
        fade->r = GET_SHORT(data, 2);
        fade->g = GET_SHORT(data, 4);
        fade->b = GET_SHORT(data, 6);
        fade->limit = GET_SHORT(data, 8);
        fade->end_r = GET_SHORT(data, 10);
        fade->end_g = GET_SHORT(data, 12);
        fade->end_b = GET_SHORT(data, 14);
        fade->end_limit = GET_SHORT(data, 16);
        fade->step_r = GET_SHORT(data, 18);
        fade->step_g = GET_SHORT(data, 20);
        fade->step_b = GET_SHORT(data, 22);
        fade->step_limit = GET_SHORT(data, 24);
        fade->how = data[26];
        fade->done = 0;
        return 1;
    case 1:
        to = model_effect_state.data;
        PUT_SHORT(to, 0, fade->r);
        PUT_SHORT(to, 2, fade->g);
        PUT_SHORT(to, 4, fade->b);
        PUT_SHORT(to, 6, fade->limit);
        to[8] = fade->how;
        reached = 0;
        ModelLimitTint(model, to);
        if (fade->done == 0) {
            FADE(fade->r, fade->step_r, fade->end_r, 1);
            FADE(fade->g, fade->step_g, fade->end_g, 2);
            FADE(fade->b, fade->step_b, fade->end_b, 4);
            FADE(fade->limit, fade->step_limit, fade->end_limit, 8);
            if (reached == 15) {
                fade->done++;
            }
            return 0;
        }
        return 1;
    }
}
