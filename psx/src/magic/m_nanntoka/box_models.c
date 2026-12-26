/* What comes out of Pandora's Box: the question mark, the meteors, the stars behind them and the light of the opening box. */
#include "pandora.h"

extern s32 pandoras_box_question_mark_model[];
extern s32 pandoras_box_light_model[];
extern s32 pandoras_box_stars_model[];
extern s32 *pandoras_box_meteor_models[];

/*
 * @routine m_nanntoka 801B0E10 DrawPandorasBoxQuestionMark
 * WHAT IT DOES: Draws the question mark that rises and goes away from the player.
 * HOW: It moves in from the left until it is in the middle and turns for its first 60 frames. It ends after 135.
 * Entry: nothing; the running task holds the place, the angle and its step in valueC and stepC, and the size in valueE. Exit: the packet pointer
 *        moves on.
 */
void DrawPandorasBoxQuestionMark(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *mark;

    mark = RUNNING_TASK;
    turn.vx = 0x400;
    turn.vy = mark->valueC;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = mark->place.vx;
    matrix.t[1] = mark->place.vy;
    matrix.t[2] = mark->place.vz;
    scale.vx = scale.vy = scale.vz = mark->valueE;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = pandoras_box_question_mark_model;
    FAST_REQUEST->flags = DRAW_OWN_SHADE;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    DRAW_MODEL(FAST_REQUEST, pandoras_box_packet_pointer);
    if (mark->frame >= 135) {
        mark->state = -1;
    }
    if (!battle_paused) {
        if (mark->place.vx < 0) {
            mark->place.vx += 2;
        }
        mark->place.vy -= 3;
        mark->place.vz += 80;
        if (mark->frame < 60) {
            mark->valueC += mark->stepC;
        }
        mark->frame++;
    }
}

/*
 * @routine m_nanntoka 801B0FAC DrawPandorasBoxMeteor
 * WHAT IT DOES: Draws one of the three meteors and moves it on.
 * HOW: It flies straight and turns about two axes. It ends after 65 frames.
 * Entry: nothing; the running task holds place and step, two angles with their steps from valueC on, the size in valueE and the model in valueF.
 * Exit: the packet pointer moves on.
 */
void DrawPandorasBoxMeteor(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *meteor;

    meteor = RUNNING_TASK;
    turn.vx = meteor->valueC;
    turn.vy = meteor->valueD;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = meteor->place.vx;
    matrix.t[1] = meteor->place.vy;
    matrix.t[2] = meteor->place.vz;
    scale.vx = scale.vy = scale.vz = meteor->valueE;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = pandoras_box_meteor_models[meteor->valueF];
    FAST_REQUEST->flags = 0;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 128;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    DRAW_MODEL(FAST_REQUEST, pandoras_box_packet_pointer);
    if (meteor->frame >= 65) {
        meteor->state = -1;
    }
    if (!battle_paused) {
        meteor->place.vx += meteor->stepX;
        meteor->place.vy += meteor->stepY;
        meteor->place.vz += meteor->stepZ;
        meteor->valueC += meteor->stepC;
        meteor->valueD += meteor->stepD;
        meteor->frame++;
    }
}

/*
 * @routine m_nanntoka 801B1154 DrawPandorasBoxStars
 * WHAT IT DOES: Draws one of the two layers of stars behind everything.
 * HOW: A half clear model that turns about two axes for 201 frames. The first layer that ends starts the tiles of the breaking picture and has the
 *      picture copied for them.
 * Entry: nothing; the running task holds the place, the angle about the line of sight in stepX with its step in stepY, the one about the upright
 *        axis in stepZ with its step in valueB, and the size in valueC. Exit: the packet pointer moves on.
 */
void DrawPandorasBoxStars(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *stars;

    stars = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = stars->stepZ;
    turn.vz = stars->stepX;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = stars->place.vx;
    matrix.t[1] = stars->place.vy;
    matrix.t[2] = stars->place.vz;
    scale.vx = scale.vy = scale.vz = stars->valueC;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = pandoras_box_stars_model;
    FAST_REQUEST->flags = DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 48;
    FAST_REQUEST->texturePage = 32;
    FAST_REQUEST->palette = 0;
    DRAW_MODEL(FAST_REQUEST, pandoras_box_packet_pointer);
    if (stars->frame >= 201) {
        stars->state = -1;
        if (pandoras_box_tiles_wait) {
            StartEffectTask(RunPandorasBoxTiles);
            pandoras_box_tiles_wait = 0;
            CopyPandorasBoxPicture(6);
        }
    }
    if (!battle_paused) {
        stars->stepX += stars->stepY;
        stars->stepZ += stars->valueB;
        stars->frame++;
    }
}

/*
 * @routine m_nanntoka 801B12F4 DrawPandorasBoxLight
 * WHAT IT DOES: Draws the light that shines out of the opening box.
 * HOW: Stands at a fixed place on the screen. It grows for 20 frames, stays until 30, and gets smaller to its end after 50.
 * Entry: nothing; the running task holds the size in valueC and its step in stepC. Exit: the packet pointer moves on.
 */
void DrawPandorasBoxLight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *light;

    light = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = -170;
    matrix.t[1] = -130;
    matrix.t[2] = 512;
    scale.vx = scale.vy = scale.vz = light->valueC;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = pandoras_box_light_model;
    FAST_REQUEST->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    DRAW_MODEL(FAST_REQUEST, pandoras_box_packet_pointer);
    if (light->frame >= 50) {
        light->state = -1;
    }
    if (!battle_paused) {
        if (light->frame < 20) {
            light->valueC += light->stepC;
        }
        if (light->frame == 30) {
            light->stepC = light->valueC / 20;
        }
        if (light->frame > 30) {
            light->valueC -= light->stepC;
        }
        light->frame++;
    }
}
