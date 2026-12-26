/* A light that circles a model. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

/* What the effect keeps for a model: where on its way the light is, and the shape of the way. */
typedef struct {
    s16 angle;                      /* 0x00  256 is once round */
    s16 timer;                      /* 0x02 */
    s16 step;                       /* 0x04  see below */
    s16 speed;                      /* 0x06  added to the angle at every call */
    s16 r, g, b;                    /* 0x08  4096 is full */
    s16 pause;                      /* 0x0E  the calls between two rounds */
    s16 reach;                      /* 0x10  how far off the light still falls on something */
    s16 shift_x, shift_y;           /* 0x12  the radius across, 4096 shifted right by this */
    s16 shift_z;                    /* 0x16  how far it goes up and down, likewise */
    s16 shift_turns;                /* 0x18  how much slower it goes up and down than round */
    s16 height;                     /* 0x1A  of the middle of the way */
} CirclingLight;

/* CirclingLight.step */
#define LIGHT_WAITS 0
#define LIGHT_FIRST_ROUND 1
#define LIGHT_WAITS_SHORTLY 2
#define LIGHT_SECOND_ROUND 3

#define WHOLE_WAY 0x120             /* a little more than once round */

extern SinCos sine_table[];

s32 ModelLampLight(Model *model, u8 *data);
void ModelPartDraw(ModelPart *part);

#define GET_WORD(p, n) (((p)[(n) + 3] << 24) | (((p)[(n) + 2] << 16) & 0xFF0000) | (((p)[(n) + 1] << 8) & 0xFF00) | (p)[n])

/*
 * @routine field 800B9B0C ModelCirclingLight
 * WHAT IT DOES: Effect 13: lets a light circle a model and shine on it.
 * HOW: Set up, it puts the parts off and picks the size and speed of the way. Small models of one and of four parts
 *      are known by the numbers of their points and shaded polygons and get values of their own. Then every call
 *      draws the parts as they are, works out where the light is, turns that into the view, and has effect 5 draw
 *      the lit model. A model of four parts hides two of them for that. The light goes round twice with a wait of
 *      ten calls between, then waits longer; while it waits it is dark.
 * Entry: the model, the effect's bytes: 0 and the model's number; or 1, the number and the view's matrix. Exit: 1
 *        when it is set up, 0 while it runs.
 */
s32 ModelCirclingLight(Model *model, u8 *data)
{
    CirclingLight *light = (CirclingLight *)&model_effect_state.kept[data[1]];
    u8 *lamp;

    switch (data[0]) {
    case 0: {
        ModelPart *parts;
        s32 unused[2];          /* never touched, but it takes its place on the stack */
        s32 i;
        s16 speed;

        parts = (ModelPart *)(model->data + model->parts_at);
        for (i = 0; i < model->parts; i++) {
            parts[i].on = 0;
        }
        speed = 16;
        do { } while (0);       /* gives no code, but keeps the line before it apart from those behind it, as in the original */
        light->pause = 100;
        light->reach = 2048;
        light->angle = 0;
        light->timer = 0;
        light->step = LIGHT_WAITS;
        light->r = 0;
        light->g = 0;
        light->b = 0;
        light->speed = speed;
        light->shift_x = 4;
        light->shift_y = 4;
        light->shift_z = 5;
        light->shift_turns = 0;
        light->height = 0;
        if (model->parts == 1) {
            if (parts[0].points == 54 && parts[0].quads_g == 48) {
                light->speed = 32;
                light->reach = 1024;
                light->pause = 16;
                light->shift_z = 9;
            } else if (parts[0].points == 30 && parts[0].quads_g >= 27) {
                light->reach = 512;
                light->shift_x = 7;
                light->shift_y = 7;
                light->shift_z = 6;
                light->height = 16;
            } else if ((parts[0].points == 34 && (parts[0].tris_g == 62 || parts[0].tris_g == 63 || parts[0].tris_g == 59))
                || (parts[0].points == 33 && parts[0].tris_g == 54)) {
                light->reach = 224;
                light->shift_x = 6;
                light->shift_y = 6;
                light->shift_z = 7;
            } else if (parts[0].points == 72 && parts[0].tris_g == 140) {
                light->speed = 32;
            } else if (parts[0].points == 40 && parts[0].tris_g == 36) {
                light->speed = 12;
                light->reach = 1024;
                light->shift_x = 7;
                light->shift_y = 7;
                light->shift_z = 7;
            }
        } else if (model->parts == 4) {
            if (parts[0].points == 24 && parts[1].points == 32) {
                light->speed = 24;
                light->reach = 1024;
                light->shift_x = 5;
                light->shift_y = 5;
                light->shift_z = 6;
                light->height = 40;
            } else if (parts[0].points == 16 && parts[1].points == 34) {
                light->speed = 16;
                light->reach = 1024;
                light->shift_x = 6;
                light->shift_y = 6;
                light->shift_z = 5;
                light->height = 16;
            } else if (parts[0].points == 36 && parts[1].points == 36) {
                light->speed = 8;
                light->reach = 2048;
                light->shift_x = 6;
                light->shift_y = 6;
                light->shift_z = 5;
                light->height = 64;
            }
        } else if (model->parts == 2 || model->parts == 3) {
            light->speed = 24;
            light->reach = 1024;
            light->shift_x = 5;
            light->shift_y = 5;
            light->shift_z = 5;
            light->height = 16;
        }
        return 1;
    }
    case 1:
        lamp = model_effect_state.data;
        if (model->on != 0) {
            ModelPart *parts;
            MATRIX *matrices;
            SVECTOR *place, *seen;
            MATRIX *view;
            s32 size, reach;
            s32 i;

            parts = (ModelPart *)(model->data + model->parts_at);
            matrices = model->matrices;
            for (i = 0; i < model->parts; i++) {
                MATRIX *bone = &matrices[parts[i].bone];

                gte_SetRotMatrix(bone);
                gte_SetTransMatrix(bone);
                ModelPartDraw(&parts[i]);
            }
            place = (SVECTOR *)0x1F800200;
            seen = (SVECTOR *)0x1F800208;
            view = (MATRIX *)0x1F800210;
            if (model->scale > 512) {
                size = model->scale / 512;
            } else {
                size = 1;
            }
            place->vx = (sine_table[(u8)light->angle].cos >> light->shift_x) * size;
            place->vy = (-sine_table[(u8)light->angle].sin >> light->shift_y) * size;
            place->vz = ((sine_table[(light->angle >> light->shift_turns) & 0xFF].sin >> light->shift_z) + light->height) * size;
            place->vx += model->x;
            place->vy += model->y;
            place->vz += model->z;
            view->m[0][0] = GET_SHORT(data, 2);
            view->m[0][1] = GET_SHORT(data, 4);
            view->m[0][2] = GET_SHORT(data, 6);
            view->m[1][0] = GET_SHORT(data, 8);
            view->m[1][1] = GET_SHORT(data, 10);
            view->m[1][2] = GET_SHORT(data, 12);
            view->m[2][0] = GET_SHORT(data, 14);
            view->m[2][1] = GET_SHORT(data, 16);
            view->m[2][2] = GET_SHORT(data, 18);
            view->t[0] = GET_WORD(data, 20);
            view->t[1] = GET_WORD(data, 24);
            view->t[2] = GET_WORD(data, 28);
            gte_SetRotMatrix(view);
            gte_SetTransMatrix(view);
            gte_ldv0(place);
            gte_rt();
            gte_stsv(seen);
            reach = light->reach * size;
            PUT_SHORT(lamp, 0, seen->vx);
            PUT_SHORT(lamp, 2, seen->vy);
            PUT_SHORT(lamp, 4, seen->vz);
            lamp[6] = reach;
            lamp[7] = reach >> 8;
            PUT_SHORT(lamp, 8, light->r);
            PUT_SHORT(lamp, 10, light->g);
            PUT_SHORT(lamp, 12, light->b);
            PUT_SHORT(lamp, 14, 192);
            PUT_SHORT(lamp, 16, 192);
            PUT_SHORT(lamp, 18, 192);
            for (i = 0; i < model->parts; i++) {
                parts[i].on = 1;
            }
            if (model->parts == 4) {
                if (parts[0].points == 24 && parts[1].points == 32) {
                    parts[3].on = 0;
                    parts[0].on = 0;
                } else if (parts[0].points == 16 && parts[1].points == 34) {
                    parts[2].on = 0;
                    parts[0].on = 0;
                } else if (parts[0].points == 36 && parts[1].points == 36) {
                    parts[1].on = 0;
                    parts[0].on = 0;
                }
            }
            ModelLampLight(model, lamp);
            for (i = 0; i < model->parts; i++) {
                parts[i].on = 0;
            }
            switch (light->step) {
            case LIGHT_WAITS:
                if (++light->timer >= light->pause) {
                    light->r = 1024;
                    light->g = 1024;
                    light->b = 1024;
                    light->angle = 0;
                    light->step = LIGHT_FIRST_ROUND;
                }
                break;
            case LIGHT_FIRST_ROUND:
                if ((light->angle += light->speed) >= WHOLE_WAY) {
                    light->timer = 0;
                    light->r = 0;
                    light->g = 0;
                    light->b = 0;
                    light->step = LIGHT_WAITS_SHORTLY;
                }
                break;
            case LIGHT_WAITS_SHORTLY:
                if (++light->timer >= 10) {
                    light->r = 1024;
                    light->g = 1024;
                    light->b = 1024;
                    light->angle = 0;
                    light->step = LIGHT_SECOND_ROUND;
                }
                break;
            case LIGHT_SECOND_ROUND:
                if ((light->angle += light->speed) >= WHOLE_WAY) {
                    light->timer = 0;
                    light->r = 0;
                    light->g = 0;
                    light->b = 0;
                    light->step = LIGHT_WAITS;
                }
                break;
            }
        }
        break;
    }
    return 0;
}
