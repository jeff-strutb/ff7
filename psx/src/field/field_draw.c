/* Drawing the field's models, and the blinking of their eyes. */
#include "ff7.h"
#include "field_models.h"

extern volatile u16 screen_buffer;
extern FieldState field_state;
extern FieldModel field_models[];
extern ModelList *model_list;
extern ModelSet *model_set;
extern MATRIX *model_view;
extern MATRIX **fieldCameraSection;
extern MATRIX *movie_kept_head_pointer;
extern u8 model_buffer;
extern u32 *model_ot;
extern u8 blink_place;
extern u8 random_numbers[];
extern volatile s16 moviePlaying;

s32 ProjectFieldPoint(SVECTOR *place, SVECTOR *screen);
void ModelDraw(Model *model);
void ModelPose(Model *model, MATRIX *root, s32 animation, s32 frame);
s32 ModelEffectRun(Model *model, s32 data, s32 number, MATRIX *view);
void ModelFaceSet(Model *model, u8 *how);

/* How an eye looks, in fast RAM. The block of each keeps the 2 in a register through the loop that makes them blink. */
#define SET_EYE(n, look) { fast[n] = (look); }

/*
 * @routine field 800AAB24 FieldModelsDraw
 * WHAT IT DOES: Draws every model of the field and lets their eyes blink.
 * HOW: Four rounds over the models, each leaving out those that are off the screen. The first places the model and
 *      works out its matrices for the picture of its animation; models with certain drawing effects get them without
 *      the view, which is then put in alone. The second draws the polygons. The third runs the drawing effect a
 *      script started. The fourth shuts the eyes for a moment and picks by chance when they shut again.
 * Entry: the ordering table. Exit: nothing.
 */
void FieldModelsDraw(u32 *ot)
{
    u8 *fast = FAST_RAM;
    ModelEntry *entries;
    SVECTOR place;
    SVECTOR screen;
    MATRIX unit;
    MATRIX *to, *view;
    s32 i;
    s8 effect;

    model_buffer = screen_buffer;
    model_ot = ot;
    entries = model_list->entries;
    for (i = 0; i < field_state.model_count; i++) {
        if (entries[i].model != 255) {
            place.vx = (field_models[i].x >> 12) + field_models[i].offset_x;
            place.vy = (field_models[i].y >> 12) + field_models[i].offset_y;
            place.vz = (field_models[i].z >> 12) + field_models[i].offset_z - 10;
            model_set->models[entries[i].model].x = place.vx;
            model_set->models[entries[i].model].y = place.vy;
            model_set->models[entries[i].model].z = place.vz;
            if (ProjectFieldPoint(&place, &screen) < 0xF00) {
                model_set->models[entries[i].model].angle_z = field_models[i].facing;
                if (model_set->models[entries[i].model].effect == 4 || model_set->models[entries[i].model].effect == 8
                    || model_set->models[entries[i].model].effect == 9 || model_set->models[entries[i].model].effect == 11
                    || model_set->models[entries[i].model].effect == 12) {
                    SET_DIAGONAL(&unit, 4096);
                    FAST_WORD = 3;
                    ModelPose(&model_set->models[entries[i].model], &unit, field_models[i].animation, field_models[i].frame >> 4);
                    to = model_set->models[entries[i].model].matrices;
                    view = model_view;
                    COPY_8(to, view);
                } else {
                    FAST_WORD = 3;
                    ModelPose(&model_set->models[entries[i].model], model_view, field_models[i].animation, field_models[i].frame >> 4);
                }
            }
        }
    }
    for (i = 0; i < field_state.model_count; i++) {
        if (entries[i].model != 255) {
            place.vx = field_models[i].x >> 12;
            place.vy = field_models[i].y >> 12;
            place.vz = (field_models[i].z >> 12) - 10;
            if (ProjectFieldPoint(&place, &screen) < 0xF00) {
                effect = model_set->models[entries[i].model].effect;
                if (effect == 4 || effect == 8 || effect == 9 || effect == 11 || effect == 12) {
                    ModelDraw(&model_set->models[entries[i].model]);
                } else {
                    model_set->models[entries[i].model].effect = -1;
                    ModelDraw(&model_set->models[entries[i].model]);
                    model_set->models[entries[i].model].effect = effect;
                }
            }
        }
    }
    for (i = 0; i < field_state.model_count; i++) {
        if (entries[i].model != 255 && field_models[i].effect == 1) {
            place.vx = field_models[i].x >> 12;
            place.vy = field_models[i].y >> 12;
            place.vz = (field_models[i].z >> 12) - 10;
            if (ProjectFieldPoint(&place, &screen) < 0xF00) {
                if (ModelEffectRun(&model_set->models[entries[i].model], field_models[i].effect_data, entries[i].model, model_view) == 1) {
                    field_models[i].effect = 2;
                }
            }
        }
    }
    for (i = 0; i < field_state.model_count; i++) {
        if (entries[i].model != 255 && field_models[i].no_blink != 1) {
            if (field_models[i].blink_timer == 0) {
                SET_EYE(0, 2);
                SET_EYE(1, 2);
                fast[2] = 0;
                fast[3] = i;
                field_models[i].blink_timer = (random_numbers[blink_place++] & 0x1F) + 64;
            } else {
                SET_EYE(0, 1);
                SET_EYE(1, 1);
                fast[2] = 0;
                fast[3] = i;
                field_models[i].blink_timer--;
            }
            ModelFaceSet(&model_set->models[i], fast);
        }
    }
}

/*
 * @routine field 800AB2AC FieldModelsNothing
 * WHAT IT DOES: Nothing.
 * HOW: Empty.
 * Entry: nothing. Exit: nothing.
 */
void FieldModelsNothing(void)
{
}

/*
 * @routine field 800AB2B4 ModelViewSelect
 * WHAT IT DOES: Chooses the view the models are drawn with.
 * HOW: The matrix fieldCameraSection leads to; while moviePlaying is set, that of movie_kept_head_pointer, unless the state's byte 0x39 is 1.
 * Entry: nothing. Exit: model_view, the view's matrix.
 */
void ModelViewSelect(void)
{
    if (moviePlaying == 0 || field_state.movieCameraOff == 1) {
        model_view = *fieldCameraSection;
    } else {
        model_view = movie_kept_head_pointer;
    }
}
