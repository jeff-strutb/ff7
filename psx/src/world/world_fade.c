/* The three layers laid over the picture of the world map: the fade, and two sheets of blown snow. */
#include "world_models.h"
#include "gpu_values.h"

/* A layer's place in the drawing list. The first of the three is a plain rectangle, a TILE, in the same space. */
extern SPRT fade_layer_sprites[2][3];
extern DR_MODE fade_layer_modes[2][3];
extern s32 fade_layer_steps[3];
extern s32 fade_layer_levels[3];
extern s32 fade_layer_most[3];
extern s32 fade_layer_hold_times[3];
extern u32 *world_ordering_table;

s32 GetWorldBufferIndex(void);
s32 VSync(s32);
s32 rsin(s32);
s32 rcos(s32);

void StartFadeLayerOut(s32);

/*
 * @routine world 800AF9DC ResetWorldFadeLayers
 * WHAT IT DOES: Makes the three layers for both picture buffers and sets the picture dark.
 * HOW: The first is a rectangle over the whole screen that is taken from the picture. The others are the textures at
 *      384,256 and 448,256 and are added to it; they are off. The most they reach is 255, 128 and 128.
 * Entry: nothing. Exit: the layers are ready.
 */
void ResetWorldFadeLayers(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fade_layer_sprites[i][0].x0 = fade_layer_sprites[i][0].y0 = 0;
        setlen(&fade_layer_sprites[i][0], 3);
        ((TILE *)&fade_layer_sprites[i][0])->w = 320;
        ((TILE *)&fade_layer_sprites[i][0])->h = 240;
        setcode(&fade_layer_sprites[i][0], 0x62);
        SetDrawMode(&fade_layer_modes[i][0], 0, 1, GetTPage(0, 2, 0, 0), NULL);
        setSprt(&fade_layer_sprites[i][1]);
        setSemiTrans(&fade_layer_sprites[i][1], 1);
        fade_layer_sprites[i][1].x0 = fade_layer_sprites[i][1].y0 = 0;
        fade_layer_sprites[i][1].u0 = fade_layer_sprites[i][1].v0 = 0;
        fade_layer_sprites[i][1].clut = GetClut(224, 480);
        fade_layer_sprites[i][1].w = 320;
        fade_layer_sprites[i][1].h = 240;
        setSprt(&fade_layer_sprites[i][2]);
        setSemiTrans(&fade_layer_sprites[i][2], 1);
        fade_layer_sprites[i][2].x0 = fade_layer_sprites[i][2].y0 = 0;
        fade_layer_sprites[i][2].u0 = fade_layer_sprites[i][2].v0 = 0;
        fade_layer_sprites[i][2].clut = GetClut(240, 480);
        fade_layer_sprites[i][2].w = 320;
        fade_layer_sprites[i][2].h = 240;
        SetDrawMode(&fade_layer_modes[i][1], 0, 1, GetTPage(0, 1, 384, 256), NULL);
        SetDrawMode(&fade_layer_modes[i][2], 0, 1, GetTPage(0, 1, 448, 256), NULL);
    }
    fade_layer_steps[0] = fade_layer_steps[1] = fade_layer_steps[2] = 0;
    fade_layer_hold_times[0] = fade_layer_hold_times[1] = fade_layer_hold_times[2] = 0;
    fade_layer_levels[0] = 255;
    fade_layer_levels[1] = fade_layer_levels[2] = 0;
    fade_layer_most[0] = 255;
    fade_layer_most[1] = fade_layer_most[2] = 128;
}

/*
 * @routine world 800AFCC8 UpdateWorldFadeLayers
 * WHAT IT DOES: One frame of the layers: moves their strength on and draws those that are not at 0.
 * HOW: The first one's step grows with its strength. A layer stops at 0 and at its most. When a layer's hold time
 *      runs out it fades away. The two sheets of snow go to and fro sideways with the screen's clock and up with
 *      their hold time.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldFadeLayers(void)
{
    s32 buffer;
    s32 i;

    buffer = GetWorldBufferIndex();
    for (i = 0; i < 3; i++) {
        fade_layer_sprites[buffer][i].r0 = fade_layer_sprites[buffer][i].g0 = fade_layer_sprites[buffer][i].b0 = fade_layer_levels[i];
        if (fade_layer_steps[i]) {
            fade_layer_levels[i] += i ? fade_layer_steps[i] : (fade_layer_levels[0] + 128) * fade_layer_steps[0] >> 8;
            if (fade_layer_levels[i] <= 0) {
                fade_layer_levels[i] = 0;
                fade_layer_steps[i] = 0;
            } else if (fade_layer_levels[i] >= fade_layer_most[i]) {
                fade_layer_levels[i] = fade_layer_most[i];
                fade_layer_steps[i] = 0;
            }
        }
        if (fade_layer_levels[i]) {
            addPrim(world_ordering_table, &fade_layer_sprites[buffer][i]);
            addPrim(world_ordering_table, &fade_layer_modes[buffer][i]);
        }
        if (fade_layer_hold_times[i]) {
            fade_layer_hold_times[i]--;
            if (!fade_layer_hold_times[i]) {
                StartFadeLayerOut(i);
            }
        }
    }
    fade_layer_sprites[buffer][1].u0 = rsin(VSync(-1) * 16 & 0xFFF) >> 3;
    fade_layer_sprites[buffer][1].v0 = fade_layer_hold_times[1] << 3;
    fade_layer_sprites[buffer][2].u0 = rcos(VSync(-1) * 16 & 0xFFF) >> 4;
    fade_layer_sprites[buffer][2].v0 = fade_layer_hold_times[2] << 2;
}

/*
 * @routine world 800AFFBC StartWorldFadeIn
 * WHAT IT DOES: Starts to brighten the picture.
 * HOW: Sets a falling step for the first layer, unless it is at 0 already, and how the layer is mixed.
 * Entry: the step, and the kind: 1 takes the layer from the picture, which goes to black, any other adds it, which
 *        goes to white. Exit: nothing.
 */
void StartWorldFadeIn(s32 step, s32 kind)
{
    s32 i;

    if (fade_layer_levels[0] > 0) {
        fade_layer_steps[0] = -step;
        for (i = 0; i < 2; i++) {
            SetDrawMode(&fade_layer_modes[i][0], 0, 1, GetTPage(0, kind == 1 ? 2 : 1, 384, 256), NULL);
        }
    } else {
        fade_layer_steps[0] = 0;
    }
}

/*
 * @routine world 800B0098 StartWorldFadeOut
 * WHAT IT DOES: Starts to darken the picture.
 * HOW: Sets a rising step for the first layer, unless it is at its most already, and how the layer is mixed.
 * Entry: the step, and the kind as for StartWorldFadeIn. Exit: nothing.
 */
void StartWorldFadeOut(s32 step, s32 kind)
{
    s32 i;

    if (fade_layer_levels[0] < fade_layer_most[0]) {
        fade_layer_steps[0] = step;
        for (i = 0; i < 2; i++) {
            SetDrawMode(&fade_layer_modes[i][0], 0, 1, GetTPage(0, kind == 1 ? 2 : 1, 384, 256), NULL);
        }
    } else {
        fade_layer_steps[0] = 0;
    }
}

/*
 * @routine world 800B017C StartFadeLayerIn
 * WHAT IT DOES: Has a layer come up.
 * HOW: Its step is 16, or 0 when it is at its most.
 * Entry: the layer. Exit: nothing.
 */
void StartFadeLayerIn(s32 layer)
{
    fade_layer_steps[layer] = fade_layer_levels[layer] < fade_layer_most[layer] ? 16 : 0;
}

/*
 * @routine world 800B01C4 StartFadeLayerOut
 * WHAT IT DOES: Has a layer go away.
 * HOW: Its step is -16, or 0 when it is at 0.
 * Entry: the layer. Exit: nothing.
 */
void StartFadeLayerOut(s32 layer)
{
    fade_layer_steps[layer] = fade_layer_levels[layer] > 0 ? -16 : 0;
}

/*
 * @routine world 800B0200 ShowSnowLayer
 * WHAT IT DOES: Shows a layer for some time.
 * HOW: Has it come up and sets its hold time to 100 frames; UpdateWorldFadeLayers lets it go after that.
 * Entry: the layer. Exit: nothing.
 */
void ShowSnowLayer(s32 layer)
{
    StartFadeLayerIn(layer);
    fade_layer_hold_times[layer] = 100;
}

/*
 * @routine world 800B0240 IsWorldFadeDone
 * WHAT IT DOES: Says whether the fade of the picture has ended.
 * HOW: The first layer's step is 0 then.
 * Entry: nothing. Exit: 1 or 0.
 */
s32 IsWorldFadeDone(void)
{
    return fade_layer_steps[0] == 0;
}
