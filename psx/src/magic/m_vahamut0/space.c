/* Space, where the summon Bahamut ZERO waits: the Earth, the stars and clouds of gas behind it, the sun that comes out from behind the
 * Earth, and how the view turns round. */
#include "bahamut_zero.h"

#define SPACE_FRAMES 550

/* A picture of the sky, with its place on the screen. */
typedef struct {
    s16 x, y;                   /* 00 */
    s16 u, v;                   /* 04 */
    s16 width, height;          /* 08 */
    u32 colour;                 /* 0C: and the kind of the packet */
    s16 texturePage;            /* 10 */
    u16 palette;                /* 12 */
} SkyPicture;

typedef struct {
    s16 kind;                   /* 00: which animation, from 1 on */
    s16 distance;               /* 02: from the sun */
} LensFlare;

typedef struct {
    u8 unk00[8];                /* 00 */
    VECTOR ahead;               /* 08: where the camera looks, flat */
    MATRIX matrix;              /* 18 */
} HeadingWork;

extern ModelDrawRequest earth_request;
extern ModelDrawRequest earth_layer_request;
extern VECTOR earth_scale;
extern VECTOR earth_layer_scale;
extern ScaledWork *earth_work;
extern ModelDrawRequest stars_request;
extern MATRIX stars_matrix;
extern VECTOR stars_scale;
extern MATRIX *stars_work;
extern SkyPicture sky_pattern_picture;
extern SkyPicture nebula_pictures[3];
extern DVECTOR nebula_places[3];
extern HeadingWork *nebula_work;
extern ModelDrawRequest first_sun_request;
extern SVECTOR first_sun_place;
extern ModelDrawRequest second_sun_request;
extern SVECTOR second_sun_place;
extern LensFlare lens_flares[5];
extern ShadedSpriteRequest lens_flare_request;
extern CVECTOR lens_flare_colour;
extern SpriteAnimation *lens_flare_animations[4];
extern SVECTOR lens_flare_place;
extern MATRIX *lens_flare_matrix;
extern s32 sun_start_frame;
extern TurnedWork *view_turn_work;
extern s32 view_length;

extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);
extern MATRIX *ScaleMatrixL(MATRIX *m, VECTOR *scale);
extern void *DrawBahamutZeroBackdropSprite(SkyPicture *picture, u32 *order, void *packet);

/*
 * @routine m_vahamut0 801B2888 DrawBahamutZeroEarthTask
 * WHAT IT DOES: Draws the Earth and the layer over it that turns by itself.
 * HOW: Two models at three times their size. From frame 110 to 200 both are all black, so that only the shape stands before the stars; in the
 *      next 55 frames their colours come back.
 * Entry: nothing; the running task counts the frames and holds both turns (place and step). Exit: the packet pointer moves on.
 */
void DrawBahamutZeroEarthTask(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 110) {
        earth_request.fade = earth_layer_request.fade = 0;
    } else {
        frame -= 110;
        if (frame < 90) {
            earth_request.fade = earth_layer_request.fade = 0x1000;
        } else {
            frame -= 90;
            if (frame < 55) {
                done = (frame << 12) / 55;
                earth_request.fade = earth_layer_request.fade = 0x1000 - done;
            } else {
                frame -= 55;
                if (frame < 295) {
                    earth_request.fade = earth_layer_request.fade = 0;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
    }
    RotMatrixYXZ(&task->place, &earth_work->matrix);
    earth_work->matrix.t[0] = earth_work->matrix.t[1] = earth_work->matrix.t[2] = 0;
    ScaleMatrix(&earth_work->matrix, &earth_scale);
    CompMatrix(&bahamut_zero_view, &earth_work->matrix, &earth_work->matrix);
    SetRotMatrix(&earth_work->matrix);
    SetTransMatrix(&earth_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&earth_request, &battle_frame->depths[FARTHEST_DEPTH - 3], 0, battle_packet_pointer);
    RotMatrixYXZ(&task->step, &earth_work->matrix);
    earth_work->matrix.t[0] = earth_work->matrix.t[1] = earth_work->matrix.t[2] = 0;
    ScaleMatrix(&earth_work->matrix, &earth_layer_scale);
    CompMatrix(&bahamut_zero_view, &earth_work->matrix, &earth_work->matrix);
    SetRotMatrix(&earth_work->matrix);
    SetTransMatrix(&earth_work->matrix);
    battle_packet_pointer = DrawEffectModel(&earth_layer_request, &battle_frame->depths[FARTHEST_DEPTH - 4], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        task->place.vy += 0;
        task->step.vy -= 4;
    }
}

/*
 * @routine m_vahamut0 801B2AE8 DrawBahamutZeroStarsTask
 * WHAT IT DOES: Draws the stars for 550 frames.
 * HOW: A model behind everything else. It turns with the view but keeps its place before the camera.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroStarsTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    MulMatrix0(&bahamut_zero_view, &stars_matrix, stars_work);
    ScaleMatrixL(stars_work, &stars_scale);
    SetRotMatrix(stars_work);
    SetTransMatrix(&stars_matrix);
    battle_packet_pointer = DrawEffectModel(&stars_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= SPACE_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B2C9C DrawBahamutZeroNebulaeTask
 * WHAT IT DOES: Draws the pictures of the sky behind the stars' model for 550 frames: a pattern that fills the screen and three clouds of
 *               gas.
 * HOW: The way the camera looks is worked out as two angles, in units of half a degree of 2048 to the turn. The pattern of 256 by 256
 *      is laid six times beside itself and moved by the angles; the clouds are moved the same way and come round again every 768.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroNebulaeTask(void)
{
    MovingEffectTask *task;
    s32 angle;
    s32 across;
    s32 down;
    s32 x;
    s32 y;
    s32 i;
    s32 length;

    task = &effect_tasks[current_effect_task];
    nebula_work->matrix.m[0][0] = 0x1000;
    nebula_work->matrix.m[0][1] = 0;
    nebula_work->matrix.m[0][2] = 0;
    nebula_work->matrix.m[1][0] = 0;
    nebula_work->matrix.m[1][1] = bahamut_zero_view.m[1][1];
    nebula_work->matrix.m[1][2] = -bahamut_zero_view.m[1][2];
    nebula_work->matrix.m[2][0] = 0;
    nebula_work->matrix.m[2][1] = bahamut_zero_view.m[1][2];
    nebula_work->matrix.m[2][2] = bahamut_zero_view.m[1][1];
    MulMatrix2(&bahamut_zero_view, &nebula_work->matrix);
    angle = ratan2(nebula_work->matrix.m[2][2], nebula_work->matrix.m[0][2]);
    across = angle * 0x800 >> 12;
    nebula_work->ahead.vx = bahamut_zero_view.m[0][2];
    nebula_work->ahead.vy = 0;
    nebula_work->ahead.vz = bahamut_zero_view.m[2][2];
    view_length = VectorNormal(&nebula_work->ahead, &nebula_work->ahead);
    length = SquareRoot0(view_length);
    angle = ratan2(bahamut_zero_view.m[1][2], length);
    down = angle * 0x800 >> 12;
    x = across & 0xFF;
    y = down & 0xFF;
    sky_pattern_picture.x = -x;
    sky_pattern_picture.y = -y;
    battle_packet_pointer = DrawBahamutZeroBackdropSprite(&sky_pattern_picture, &battle_frame->depths[FARTHEST_DEPTH - 1], battle_packet_pointer);
    sky_pattern_picture.x += 256;
    battle_packet_pointer = DrawBahamutZeroBackdropSprite(&sky_pattern_picture, &battle_frame->depths[FARTHEST_DEPTH - 1], battle_packet_pointer);
    sky_pattern_picture.x += 256;
    battle_packet_pointer = DrawBahamutZeroBackdropSprite(&sky_pattern_picture, &battle_frame->depths[FARTHEST_DEPTH - 1], battle_packet_pointer);
    sky_pattern_picture.y += 256;
    battle_packet_pointer = DrawBahamutZeroBackdropSprite(&sky_pattern_picture, &battle_frame->depths[FARTHEST_DEPTH - 1], battle_packet_pointer);
    sky_pattern_picture.x -= 256;
    battle_packet_pointer = DrawBahamutZeroBackdropSprite(&sky_pattern_picture, &battle_frame->depths[FARTHEST_DEPTH - 1], battle_packet_pointer);
    sky_pattern_picture.x -= 256;
    battle_packet_pointer = DrawBahamutZeroBackdropSprite(&sky_pattern_picture, &battle_frame->depths[FARTHEST_DEPTH - 1], battle_packet_pointer);
    for (i = 0; i < 3; i++) {
        x = nebula_places[i].vx - across;
        x = (x % 768 + 768) % 768 - 128;
        y = nebula_places[i].vy - down;
        y = (y % 768 + 768) % 768 - 128;
        nebula_pictures[i].x = x;
        nebula_pictures[i].y = y;
        battle_packet_pointer = DrawBahamutZeroBackdropSprite(&nebula_pictures[i], &battle_frame->depths[FARTHEST_DEPTH - 2], battle_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= SPACE_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_vahamut0 801B3088 DrawBahamutZeroFirstSunTask
 * WHAT IT DOES: Draws the first glow of the sun as it comes out from behind the Earth.
 * HOW: A flat model turned to the camera. It moves up and to the side of the screen for 30 frames, softly, and stays for 80.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroFirstSunTask(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    matrix = PlaceBahamutZeroSprite(&first_sun_place, 0x2800, 0);
    frame = task->frame;
    if (frame < 30) {
        done = (frame << 12) / 30;
        done = EaseBahamutZeroProgress(done, 384);
        matrix->t[0] += (done * -500 >> 12) - 400;
        matrix->t[1] += (done * -700 >> 12) - 500;
    } else {
        frame -= 30;
        if (frame < 80) {
            matrix->t[0] -= 900;
            matrix->t[1] -= 1200;
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&first_sun_request, &battle_frame->depths[FARTHEST_DEPTH - 3], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B320C DrawBahamutZeroSecondSunTask
 * WHAT IT DOES: Draws the second glow of the sun.
 * HOW: Like the first, but larger and farther out. It moves for 60 frames and stays for 44.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroSecondSunTask(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 done;

    task = &effect_tasks[current_effect_task];
    matrix = PlaceBahamutZeroSprite(&second_sun_place, 0x3000, 0);
    frame = task->frame;
    if (frame < 60) {
        done = (frame << 12) / 60;
        done = EaseBahamutZeroProgress(done, 384);
        matrix->t[0] += (done * -1250 >> 12) - 1200;
        matrix->t[1] += (done * -1500 >> 12) - 3000;
    } else {
        frame -= 60;
        if (frame < 44) {
            matrix->t[0] -= 2450;
            matrix->t[1] -= 4500;
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&second_sun_request, &battle_frame->depths[FARTHEST_DEPTH - 3], 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B3398 DrawBahamutZeroLensFlareTask
 * WHAT IT DOES: Draws the row of light spots the sun makes in the lens.
 * HOW: Five sprites on a slanting line. They run out from the sun in three frames and go dark in 22.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawBahamutZeroLensFlareTask(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;
    s32 frame;
    s32 out;
    s32 dark;
    s32 across;
    s32 down;
    s32 x;
    s32 y;
    s32 i;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 3) {
        out = (frame << 12) / 3;
        dark = 0;
    } else {
        frame -= 3;
        if (frame < 22) {
            out = 0x1000;
            dark = (frame << 12) / 22;
        } else {
            task->state = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    DpqColor(&lens_flare_colour, dark, &lens_flare_request.colour);
    matrix = PlaceBahamutZeroSprite(&lens_flare_place, 0x2000, 0);
    lens_flare_matrix->t[2] = matrix->t[2];
    across = rsin(640);
    down = rcos(640);
    for (i = 0; i < 5; i++) {
        x = matrix->t[0] - 1700;
        lens_flare_matrix->t[0] = x + ((lens_flares[i].distance * across >> 12) * out >> 12);
        y = matrix->t[1] - 4500;
        lens_flare_matrix->t[1] = y + ((lens_flares[i].distance * down >> 12) * out >> 12);
        SetTransMatrix(lens_flare_matrix);
        lens_flare_request.animation = lens_flare_animations[lens_flares[i].kind - 1];
        battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&lens_flare_request, &battle_frame->behind, 0, battle_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_vahamut0 801B35F0 StartBahamutZeroSunTask
 * WHAT IT DOES: Starts the three parts of the sun.
 * HOW: The first glow at once, the second in frame 6, the spots in the lens in frame 23. Then it ends.
 * Entry: nothing; the running task counts the frames. Exit: sun_start_frame counts what has started.
 */
void StartBahamutZeroSunTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            StartEffectTask(DrawBahamutZeroFirstSunTask);
            sun_start_frame++;
        }
        if (task->frame == 6) {
            StartEffectTask(DrawBahamutZeroSecondSunTask);
            sun_start_frame++;
        }
        if (task->frame == 23) {
            StartEffectTask(DrawBahamutZeroLensFlareTask);
            sun_start_frame++;
        }
        if (sun_start_frame >= 3) {
            task->state = -1;
        }
        task->frame++;
    }
}
