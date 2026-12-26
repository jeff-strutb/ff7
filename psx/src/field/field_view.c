/* The view on a field: scrolling, shaking, and where the layers of the background stand. */
#include "ff7.h"
#include "field_loop.h"

extern FieldState field_state;
extern FieldTriggers *field_lines;
extern FieldCamera *model_view;
extern FieldModelState field_models[];
extern FieldBuffer field_buffers[];
extern u8 random_numbers[];
extern volatile s16 moviePlaying;
extern s16 player_model;
extern s16 scriptScrolls;
extern s16 fieldScrollX;
extern s16 fieldScrollY;
extern s16 scroll_steps;
extern s16 scroll_step;
extern s16 scroll_from_x;
extern s16 scroll_from_y;
extern s16 scroll_to_x;
extern s16 scroll_to_y;
extern s32 screenCentreX;
extern s32 screenCentreY;
extern s16 pointerScreenX;
extern s16 pointerScreenY;
extern DVECTOR player_screen_place;
extern s32 player_screen_depth;
extern DVECTOR layer2_view;
extern DVECTOR layer3_view;
extern DVECTOR layer4_view;
extern DRAWENV scene_areas[];
extern DRAWENV layer3_areas[];
extern DRAWENV layer4_areas[];
extern DRAWENV after_layer3_areas[];
extern DRAWENV after_layer4_areas[];

s32 FieldCosine(u8 angle);
void PushMatrix(void);
void PopMatrix(void);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void SetGeomOffset(s32 x, s32 y);
void SetGeomScreen(s32 distance);
s32 RotTransPers(SVECTOR *v, DVECTOR *xy, s32 *p, s32 *flag);
void SetDrawEnv(DR_ENV *packet, DRAWENV *env);

/*
 * @routine field 800A4094 InterpolateLinear
 * WHAT IT DOES: Gives the value between two values after a number of even steps.
 * HOW: Multiplies first. When the values lie 0x80000 or more apart it divides first, so that nothing overflows.
 * Entry: first and last value, number of steps, step. Exit: the value.
 */
s32 InterpolateLinear(s32 from, s32 to, s32 steps, s32 step)
{
    s32 way = to - from;

    if (way > -0x80000 && way < 0x80000) {
        from += way * step / steps;
    } else {
        from += way / steps * step;
    }
    return from;
}

/*
 * @routine field 800A4134 InterpolateSmooth
 * WHAT IT DOES: Gives the value between two values with a slow start and a slow end.
 * HOW: Half a turn of the cosine, from -1 to 1, stands for the steps.
 * Entry: first and last value, number of steps, step. Exit: the value.
 */
s32 InterpolateSmooth(s32 from, s32 to, s32 steps, s32 step)
{
    u8 angle = (step << 12) / steps / 32 + 128;
    s32 way = to - from;

    from += (FieldCosine(angle) + 0x1000) * way / 0x2000;
    return from;
}

/*
 * @routine field 800A41CC ProjectFieldPoint
 * WHAT IT DOES: Turns a point of the field into a place on the screen.
 * HOW: Projects it with the view's matrix, the middle of the screen being 0, 0.
 * Entry: the point, where the place goes. Exit: the depth.
 */
s32 ProjectFieldPoint(SVECTOR *point, DVECTOR *place)
{
    s32 p, flag;
    s32 depth;

    PushMatrix();
    SetRotMatrix(&model_view->view);
    SetTransMatrix(&model_view->view);
    SetGeomOffset(0, 0);
    depth = RotTransPers(point, place, &p, &flag);
    PopMatrix();
    return depth;
}

/*
 * @routine field 800A424C UpdateFieldShake
 * WHAT IT DOES: Moves the shaking of the screen on by one picture, for one way.
 * HOW: Goes smoothly from one end to the next. The ends lie by turns on both sides, and a table of random bytes says
 *      how far. When it is turned off the screen first goes back to the middle.
 * Entry: the shake. Exit: its shift.
 */
void UpdateFieldShake(FieldShake *shake)
{
    if (shake->on == 1) {
        if (shake->running == 0) {
            shake->step = 0;
            shake->from = 0;
            shake->to = (s16)(random_numbers[shake->random] * shake->size) / 256;
            shake->random++;
            shake->running = 1;
        } else if (shake->step > shake->steps) {
            shake->step = 0;
            shake->from = shake->to;
            if (shake->from < 0) {
                shake->to = (s16)(random_numbers[shake->random] * shake->size) / 256;
            } else {
                shake->to = -(s16)(random_numbers[shake->random] * shake->size) / 256;
            }
            shake->random++;
        } else {
            shake->step++;
            shake->shift = InterpolateSmooth(shake->from, shake->to, shake->steps, shake->step);
        }
    } else if (shake->running == 1) {
        if (shake->step > shake->steps) {
            shake->step = 0;
            shake->from = shake->to;
            shake->to = 0;
            shake->random++;
            shake->running = 0;
        } else {
            shake->step++;
            shake->shift = InterpolateSmooth(shake->from, shake->to, shake->steps, shake->step);
        }
    } else if (shake->steps == shake->step) {
        shake->shift = 0;
    } else {
        shake->step++;
        shake->shift = InterpolateSmooth(shake->from, shake->to, shake->steps, shake->step);
    }
}

/*
 * @routine field 800A4430 StartFieldScroll
 * WHAT IT DOES: Begins what a script asked of the view: to follow the player, a model, or to go to a place.
 * HOW: Ways 1 to 3 go to a model, at once, evenly or smoothly; 4 to 6 to a place; 0 gives the view back to the player.
 *      Those that take time keep where they began.
 * Entry: the state's scroll members. Exit: scriptScrolls, 1 while a script moves the view, and the scroll's globals.
 */
void StartFieldScroll(void)
{
    if (field_state.scrollState == 0) {
        switch (field_state.scrollMode) {
        case 0:
            scriptScrolls = 0;
            fieldScrollX = 0;
            fieldScrollY = 0;
            field_state.scrollState = 2;
            break;
        case 1:
            scriptScrolls = 1;
            field_state.scrollState = 1;
            break;
        case 2:
        case 3:
            scriptScrolls = 1;
            scroll_steps = field_state.scrollSteps;
            scroll_step = 0;
            scroll_from_x = fieldScrollX;
            scroll_from_y = fieldScrollY;
            field_state.scrollState = 1;
            break;
        case 4:
            scriptScrolls = 1;
            fieldScrollX = field_state.scrollToX;
            fieldScrollY = field_state.scrollToY;
            field_state.scrollState = 2;
            break;
        case 5:
        case 6:
            scriptScrolls = 1;
            scroll_steps = field_state.scrollSteps;
            scroll_step = 0;
            scroll_from_x = fieldScrollX;
            scroll_from_y = fieldScrollY;
            scroll_to_x = field_state.scrollToX;
            scroll_to_y = field_state.scrollToY;
            field_state.scrollState = 1;
            break;
        case 7:
        case 8:
        case 9:
            break;
        }
    }
}

/*
 * @routine field 800A45D4 KeepViewOnDiagonal
 * WHAT IT DOES: Keeps the view on a diagonal of the picture, in fields that ask for it.
 * HOW: Drops the place on the line between two corners of the area the view may move in: kind 1 from the upper left to
 *      the lower right, kind 2 from the lower left to the upper right. Lengths are in 256ths.
 * Entry: the field's triggers, the place. Exit: the place is changed.
 */
void KeepViewOnDiagonal(FieldTriggers *triggers, DVECTOR *place)
{
    s32 way_x, way_y;
    s32 length;
    s32 along;

    if (triggers->cameraLine == 1) {
        along = -((triggers->cameraLeft + 160 - place->vx) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160))
                  + (triggers->cameraTop + 120 - place->vy) * (triggers->cameraBottom - 120 - (triggers->cameraTop + 120)));
        length = ((triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160))
                  + (triggers->cameraBottom - 120 - (triggers->cameraTop + 120)) * (triggers->cameraBottom - 120 - (triggers->cameraTop + 120))) >> 8;
        way_x = triggers->cameraRight - 160 - (triggers->cameraLeft + 160);
        way_y = triggers->cameraBottom - 120 - (triggers->cameraTop + 120);
        place->vx = (along * way_x / length >> 8) + (triggers->cameraLeft + 160);
        place->vy = (along * way_y / length >> 8) + (triggers->cameraTop + 120);
    }
    if (triggers->cameraLine == 2) {
        along = -((triggers->cameraLeft + 160 - place->vx) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160))
                  + (triggers->cameraBottom - 120 - place->vy) * (triggers->cameraTop + 120 - (triggers->cameraBottom - 120)));
        length = ((triggers->cameraRight - 160 - (triggers->cameraLeft + 160)) * (triggers->cameraRight - 160 - (triggers->cameraLeft + 160))
                  + (triggers->cameraTop - 120 - (triggers->cameraBottom - 120)) * (triggers->cameraTop + 120 - (triggers->cameraBottom - 120))) >> 8;
        way_x = triggers->cameraRight - 160 - (triggers->cameraLeft + 160);
        way_y = triggers->cameraTop + 120 - (triggers->cameraBottom - 120);
        place->vx = (along * way_x / length >> 8) + (triggers->cameraLeft + 160);
        place->vy = (along * way_y / length >> 8) + (triggers->cameraBottom - 120);
    }
}

/*
 * @routine field 800A47F8 KeepViewInsideField
 * WHAT IT DOES: Keeps the view inside the field's picture.
 * HOW: The middle of the screen stays 160 and 120 away from the camera's limits.
 * Entry: the place. Exit: the place is changed.
 */
void KeepViewInsideField(DVECTOR *place)
{
    if (place->vx > field_lines->cameraRight - 160) {
        place->vx = field_lines->cameraRight - 160;
    }
    if (place->vx < field_lines->cameraLeft + 160) {
        place->vx = field_lines->cameraLeft + 160;
    }
    if (place->vy > field_lines->cameraBottom - 120) {
        place->vy = field_lines->cameraBottom - 120;
    }
    if (place->vy < field_lines->cameraTop + 120) {
        place->vy = field_lines->cameraTop + 120;
    }
}

/*
 * @routine field 800A48B8 ProjectFollowedModel
 * WHAT IT DOES: Gives the place on the screen of the model that a script moves the view to.
 * HOW: Projects the model's place, raised by the height the view looks at.
 * Entry: where the place goes; the state's scroll model. Exit: nothing.
 */
void ProjectFollowedModel(DVECTOR *place)
{
    SVECTOR point;

    point.vx = field_models[field_state.scrollModel].x >> 12;
    point.vy = field_models[field_state.scrollModel].y >> 12;
    point.vz = (field_models[field_state.scrollModel].z >> 12) + field_state.focusHeight;
    ProjectFieldPoint(&point, place);
}

/*
 * @routine field 800A496C UpdateFieldScroll
 * WHAT IT DOES: Moves the view toward the model or the place a script chose.
 * HOW: The view is kept inside the picture when it goes to a model. The last step ends the scroll; way 1 stays with
 *      the model until something else is asked for.
 * Entry: what StartFieldScroll kept. Exit: fieldScrollX and fieldScrollY, the view.
 */
void UpdateFieldScroll(void)
{
    DVECTOR place;

    if (field_state.scrollState == 1) {
        switch (field_state.scrollMode) {
        case 0:
            break;
        case 1:
            ProjectFollowedModel(&place);
            KeepViewInsideField(&place);
            fieldScrollX = -place.vx;
            fieldScrollY = -place.vy;
            break;
        case 2:
            ProjectFollowedModel(&place);
            KeepViewInsideField(&place);
            fieldScrollX = InterpolateLinear(scroll_from_x, -place.vx, scroll_steps, scroll_step);
            fieldScrollY = InterpolateLinear(scroll_from_y, -place.vy, scroll_steps, scroll_step);
            if (scroll_steps == scroll_step) {
                field_state.scrollState = 2;
            } else {
                scroll_step++;
            }
            break;
        case 3:
            ProjectFollowedModel(&place);
            KeepViewInsideField(&place);
            fieldScrollX = InterpolateSmooth(scroll_from_x, -place.vx, scroll_steps, scroll_step);
            fieldScrollY = InterpolateSmooth(scroll_from_y, -place.vy, scroll_steps, scroll_step);
            if (scroll_steps == scroll_step) {
                field_state.scrollState = 2;
            } else {
                scroll_step++;
            }
            break;
        case 4:
            break;
        case 5:
            fieldScrollX = InterpolateLinear(scroll_from_x, scroll_to_x, scroll_steps, scroll_step);
            fieldScrollY = InterpolateLinear(scroll_from_y, scroll_to_y, scroll_steps, scroll_step);
            if (scroll_steps == scroll_step) {
                field_state.scrollState = 2;
            } else {
                scroll_step++;
            }
            break;
        case 6:
            fieldScrollX = InterpolateSmooth(scroll_from_x, scroll_to_x, scroll_steps, scroll_step);
            fieldScrollY = InterpolateSmooth(scroll_from_y, scroll_to_y, scroll_steps, scroll_step);
            if (scroll_steps == scroll_step) {
                field_state.scrollState = 2;
            } else {
                scroll_step++;
            }
            break;
        case 7:
        case 8:
        case 9:
            break;
        }
    }
}

/* Where a layer's 0, 0 lies in video memory. down is 232 for the second picture, which lies below the first. */
#define PLACE_LAYER(packet, area, x, y, down) \
    (area).ofs[0] = field_state.shakeX.shift + (x); \
    (area).ofs[1] = field_state.shakeY.shift + (y) + (down); \
    SetDrawEnv(&(packet), &(area))

/* What a layer shows ends here, in its own measure. */
#define LAYER_RIGHT(x) (320 + (x) - screenCentreX - field_state.shakeX.shift)
#define LAYER_BOTTOM(y) (232 + (y) - screenCentreY - field_state.shakeY.shift)

/*
 * @routine field 800A4BEC PlaceFieldLayers
 * WHAT IT DOES: Works out where the view stands and places the background's layers by it.
 * HOW: Layers 3 and 4 move by themselves and go with the view at a rate of their own; they repeat after their width
 *      and height. Unless a script moves the view, it follows the player: his place is projected and kept inside
 *      the picture, and the height it looks at may change over some pictures. Each layer's drawing area gets the
 *      shift, with the shake added. While a movie plays only the first area is placed, by the movie's camera or by
 *      the view.
 * Entry: the buffer of the picture. Exit: fieldScrollX and fieldScrollY the view; layer2_view, layer3_view and layer4_view
 *      the lower right corner of the screen in layers 1 and 2, 3 and 4; pointerScreenX and pointerScreenY the player on the
 *      screen; player_screen_place and player_screen_depth his place and depth before that.
 */
void PlaceFieldLayers(FieldBuffer *buffer)
{
    SVECTOR point;
    DVECTOR place;
    s16 layer3_x, layer3_y, layer4_x, layer4_y;

    field_lines->layer3X += field_state.layer3ScrollSpeedX;
    field_lines->layer3Y += field_state.layer3ScrollSpeedY;
    field_lines->layer3X = field_lines->layer3X % (field_lines->layer3Width * 16);
    field_lines->layer3Y = field_lines->layer3Y % (field_lines->layer3Height * 16);
    field_lines->layer4X += field_state.layer4ScrollSpeedX;
    field_lines->layer4Y += field_state.layer4ScrollSpeedY;
    field_lines->layer4X = field_lines->layer4X % (field_lines->layer4Width * 16);
    field_lines->layer4Y = field_lines->layer4Y % (field_lines->layer4Height * 16);
    SetGeomScreen(model_view->distance);
    if (moviePlaying == 0 || field_state.backgroundMovie != 0) {
        if (scriptScrolls == 0) {
            switch (field_state.focusMode) {
            case 0:
                break;
            case 1:
                field_state.focusHeight = (u8)InterpolateLinear(field_state.focusFrom, field_state.focusTo, field_state.focusSteps, field_state.focusStep);
                if (field_state.focusStep == field_state.focusSteps) {
                    field_state.focusMode = 3;
                } else {
                    field_state.focusStep++;
                }
                break;
            case 2:
                field_state.focusHeight = (u8)InterpolateSmooth(field_state.focusFrom, field_state.focusTo, field_state.focusSteps, field_state.focusStep);
                if (field_state.focusStep == field_state.focusSteps) {
                    field_state.focusMode = 3;
                } else {
                    field_state.focusStep++;
                }
                break;
            }
            point.vx = (field_models[player_model].x >> 12) + field_models[player_model].offsetX;
            point.vy = (field_models[player_model].y >> 12) + field_models[player_model].offsetY;
            point.vz = (field_models[player_model].z >> 12) + field_models[player_model].offsetZ + (field_state.scale * 128 >> 9);
            ProjectFieldPoint(&point, &place);
            pointerScreenX = place.vx + screenCentreX;
            pointerScreenY = place.vy + screenCentreY;
            point.vx = field_models[player_model].x >> 12;
            point.vy = field_models[player_model].y >> 12;
            point.vz = (field_models[player_model].z >> 12) + field_state.focusHeight;
            player_screen_depth = ProjectFieldPoint(&point, &place);
            player_screen_place.vx = place.vx;
            player_screen_place.vy = place.vy;
            KeepViewInsideField(&place);
            KeepViewOnDiagonal(field_lines, &place);
            pointerScreenX -= place.vx;
            pointerScreenY -= place.vy;
            layer3_x = (place.vx * field_lines->layer3RateX >> 8) + (field_lines->layer3X >> 4);
            layer3_y = (place.vy * field_lines->layer3RateY >> 8) + (field_lines->layer3Y >> 4);
            layer3_x = layer3_x % field_lines->layer3Width;
            layer3_y = layer3_y % field_lines->layer3Height;
            layer4_x = (place.vx * field_lines->layer4RateX >> 8) + (field_lines->layer4X >> 4);
            layer4_y = (place.vy * field_lines->layer4RateY >> 8) + (field_lines->layer4Y >> 4);
            layer4_x = layer4_x % field_lines->layer4Width;
            layer4_y = layer4_y % field_lines->layer4Height;
            if (buffer == field_buffers) {
                PLACE_LAYER(buffer->startEnv, scene_areas[0], screenCentreX - place.vx, screenCentreY - place.vy, 0);
                PLACE_LAYER(buffer->afterLayer3Env, after_layer3_areas[0], screenCentreX - place.vx, screenCentreY - place.vy, 0);
                PLACE_LAYER(buffer->afterLayer4Env, after_layer4_areas[0], screenCentreX - place.vx, screenCentreY - place.vy, 0);
                PLACE_LAYER(buffer->layer3Env, layer3_areas[0], screenCentreX - layer3_x, screenCentreY - layer3_y, 0);
                PLACE_LAYER(buffer->layer4Env, layer4_areas[0], screenCentreX - layer4_x, screenCentreY - layer4_y, 0);
            } else {
                PLACE_LAYER(field_buffers[1].startEnv, scene_areas[1], screenCentreX - place.vx, screenCentreY - place.vy, 232);
                PLACE_LAYER(field_buffers[1].afterLayer3Env, after_layer3_areas[1], screenCentreX - place.vx, screenCentreY - place.vy, 232);
                PLACE_LAYER(field_buffers[1].afterLayer4Env, after_layer4_areas[1], screenCentreX - place.vx, screenCentreY - place.vy, 232);
                PLACE_LAYER(field_buffers[1].layer3Env, layer3_areas[1], screenCentreX - layer3_x, screenCentreY - layer3_y, 232);
                PLACE_LAYER(field_buffers[1].layer4Env, layer4_areas[1], screenCentreX - layer4_x, screenCentreY - layer4_y, 232);
            }
            fieldScrollX = -place.vx;
            fieldScrollY = -place.vy;
            layer2_view.vx = LAYER_RIGHT(place.vx);
            layer2_view.vy = LAYER_BOTTOM(place.vy);
            layer3_view.vx = LAYER_RIGHT(layer3_x);
            layer3_view.vy = LAYER_BOTTOM(layer3_y);
            layer4_view.vx = LAYER_RIGHT(layer4_x);
            layer4_view.vy = LAYER_BOTTOM(layer4_y);
        } else {
            layer3_x = (-fieldScrollX * field_lines->layer3RateX >> 8) + (field_lines->layer3X >> 4);
            layer3_y = (-fieldScrollY * field_lines->layer3RateY >> 8) + (field_lines->layer3Y >> 4);
            layer3_x = layer3_x % field_lines->layer3Width;
            layer3_y = layer3_y % field_lines->layer3Height;
            layer4_x = (-fieldScrollX * field_lines->layer4RateX >> 8) + (field_lines->layer4X >> 4);
            layer4_y = (-fieldScrollY * field_lines->layer4RateY >> 8) + (field_lines->layer4Y >> 4);
            layer4_x = layer4_x % field_lines->layer4Width;
            layer4_y = layer4_y % field_lines->layer4Height;
            if (buffer == field_buffers) {
                scene_areas[0].ofs[0] = screenCentreX - model_view->x + fieldScrollX + field_state.shakeX.shift;
                scene_areas[0].ofs[1] = screenCentreY + model_view->y + fieldScrollY + field_state.shakeY.shift;
                SetDrawEnv(&buffer->startEnv, &scene_areas[0]);
                PLACE_LAYER(buffer->afterLayer3Env, after_layer3_areas[0], screenCentreX - model_view->x + fieldScrollX, screenCentreY + model_view->y + fieldScrollY, 0);
                PLACE_LAYER(buffer->afterLayer4Env, after_layer4_areas[0], screenCentreX - model_view->x + fieldScrollX, screenCentreY + model_view->y + fieldScrollY, 0);
                PLACE_LAYER(buffer->layer3Env, layer3_areas[0], screenCentreX - model_view->x - layer3_x, screenCentreY + model_view->y - layer3_y, 0);
                PLACE_LAYER(buffer->layer4Env, layer4_areas[0], screenCentreX - model_view->x - layer4_x, screenCentreY + model_view->y - layer4_y, 0);
            } else {
                scene_areas[1].ofs[0] = screenCentreX - model_view->x + fieldScrollX + field_state.shakeX.shift;
                scene_areas[1].ofs[1] = screenCentreY + model_view->y + fieldScrollY + field_state.shakeY.shift + 232;
                SetDrawEnv(&field_buffers[1].startEnv, &scene_areas[1]);
                PLACE_LAYER(field_buffers[1].afterLayer3Env, after_layer3_areas[1], screenCentreX - model_view->x + fieldScrollX, screenCentreY + model_view->y + fieldScrollY, 232);
                PLACE_LAYER(field_buffers[1].afterLayer4Env, after_layer4_areas[1], screenCentreX - model_view->x + fieldScrollX, screenCentreY + model_view->y + fieldScrollY, 232);
                PLACE_LAYER(field_buffers[1].layer3Env, layer3_areas[1], screenCentreX - model_view->x - layer3_x, screenCentreY + model_view->y - layer3_y, 232);
                PLACE_LAYER(field_buffers[1].layer4Env, layer4_areas[1], screenCentreX - model_view->x - layer4_x, screenCentreY + model_view->y - layer4_y, 232);
            }
            layer2_view.vx = 320 - fieldScrollX - screenCentreX - field_state.shakeX.shift;
            layer2_view.vy = 232 - fieldScrollY - screenCentreY - field_state.shakeY.shift;
            layer3_view.vx = LAYER_RIGHT(layer3_x);
            layer3_view.vy = LAYER_BOTTOM(layer3_y);
            layer4_view.vx = LAYER_RIGHT(layer4_x);
            layer4_view.vy = LAYER_BOTTOM(layer4_y);
        }
    } else if (field_state.movieCameraOff == 1) {
        if (buffer == field_buffers) {
            scene_areas[0].ofs[0] = screenCentreX + fieldScrollX;
            scene_areas[0].ofs[1] = screenCentreY + fieldScrollY;
            SetDrawEnv(&buffer->startEnv, &scene_areas[0]);
        } else {
            scene_areas[1].ofs[0] = screenCentreX + fieldScrollX;
            scene_areas[1].ofs[1] = screenCentreY + fieldScrollY + 232;
            SetDrawEnv(&field_buffers[1].startEnv, &scene_areas[1]);
        }
    } else if (buffer == field_buffers) {
        scene_areas[0].ofs[0] = screenCentreX - model_view->x;
        scene_areas[0].ofs[1] = screenCentreY + model_view->y;
        SetDrawEnv(&buffer->startEnv, &scene_areas[0]);
    } else {
        scene_areas[1].ofs[0] = screenCentreX - model_view->x;
        scene_areas[1].ofs[1] = screenCentreY + model_view->y + 232;
        SetDrawEnv(&field_buffers[1].startEnv, &scene_areas[1]);
    }
}
