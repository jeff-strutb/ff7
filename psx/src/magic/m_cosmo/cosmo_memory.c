/* The limit break Cosmo Memory: a ball of light grows over Red XIII, with rays drawn into it and lights and star clouds round it; it goes off with a
 * wave towards the targets, and a pillar of light breaks out among them. */
#include "../m_conf/effect_draws.h"

#define ROCK_KINDS 4
#define SMALL_ROCKS 2           /* the first two kinds */
#define STARS_BRIGHT 16

/* One rock that flies up. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 unk0C[4];               /* 0C */
    s16 turn;                   /* 14 */
    s16 kind;                   /* 16 */
    s16 unk18[4];               /* 18 */
} RockTask;

extern u8 cosmo_textures[];
extern s32 cosmo_ball_model_1[];
extern s32 cosmo_ball_model_2[];
extern s32 cosmo_wave_still_model[];
extern s32 cosmo_pillar_still_model[];
extern s32 cosmo_burst_frames;
extern s16 cosmo_screen_red;
extern s16 cosmo_screen_green;
extern s16 cosmo_screen_blue;
extern TintedSpriteRequest cosmo_burst_request;
extern TintedSpriteRequest cosmo_glint_request;
extern ModelDrawRequest cosmo_rock_request;
extern s32 *cosmo_rock_models[];
extern SVECTOR cosmo_flash_turn;
extern ModelDrawRequest cosmo_flash_request;
extern SVECTOR cosmo_ring_turn;
extern ModelDrawRequest cosmo_ring_request;
extern s16 cosmo_wave_brightness;
extern ModelDrawRequest cosmo_wave_request;
extern SVECTOR cosmo_wave_turn;
extern s32 *cosmo_wave_models[];
extern ModelDrawRequest cosmo_pillar_request;
extern SVECTOR cosmo_pillar_turn;
extern s32 *cosmo_pillar_models[];
extern ModelDrawRequest cosmo_ray_request;
extern VECTOR cosmo_ray_scale;
extern SVECTOR cosmo_ray_turn;
extern ModelDrawRequest cosmo_ball_request;
extern TintedSpriteRequest cosmo_ball_sprite_request;
extern SVECTOR cosmo_ball_turn;
extern s16 cosmo_ball_size;
extern TintedSpriteRequest cosmo_light_request;
extern s16 cosmo_lights_size;
extern ModelDrawRequest cosmo_stars_request;
extern SVECTOR cosmo_stars_turn;
extern VECTOR cosmo_stars_outer_scale;
extern s16 cosmo_stars_brightness;
extern MATRIX cosmo_aim_matrix;
extern s16 cosmo_targets;
extern SVECTOR cosmo_targets_center;
extern void *cosmo_packet_pointer;

extern void CosmoMemoryPacketBufferTask(void);

/*
 * @routine m_cosmo 801B0094 FlashCosmoMemoryScreenTask
 * WHAT IT DOES: Lights up the whole picture at the hit and lets the light die away.
 * HOW: Adds a colour to the picture. Green and blue fade in 24 frames, red more slowly. The task ends after 60 frames.
 * Entry: nothing; the running task counts the frames. Exit: the battle's packet pointer moves on.
 */
void FlashCosmoMemoryScreenTask(void)
{
    MovingEffectTask *flash;

    flash = RUNNING;
    battle_packet_pointer = AddScreenColour(cosmo_screen_red, cosmo_screen_green, cosmo_screen_blue);
    if (!battle_paused) {
        if (flash->frame < 24) {
            cosmo_screen_green -= 10;
            cosmo_screen_blue -= 10;
        }
        cosmo_screen_red -= 4;
        flash->frame++;
        if (flash->frame == 60) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B0174 CosmoMemoryBurstDraw
 * WHAT IT DOES: Draws one burst at the foot of the pillar of light.
 * HOW: An animated sprite at four times its size that faces the camera, one picture for each frame. The task ends behind the last picture.
 * Entry: nothing; the running drawing task holds the place. Exit: the battle's packet pointer moves on.
 */
void CosmoMemoryBurstDraw(void)
{
    MovingEffectTask *burst;

    burst = RUNNING_DRAW;
    PlaceScaledBillboard(&burst->place, 0x4000, 0);
    cosmo_burst_request.frame = burst->frame;
    DRAW_SPRITE(&cosmo_burst_request, battle_packet_pointer);
    if (!battle_paused) {
        burst->frame++;
        if (burst->frame >= cosmo_burst_frames) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B0230 CosmoMemoryGlintDraw
 * WHAT IT DOES: Draws the glint where a ray has reached the ball of light.
 * HOW: A sprite with one picture for the first frame and another for the rest. It gets darker and ends after 8 frames.
 * Entry: nothing; the running drawing task holds the place. Exit: the battle's packet pointer moves on.
 */
void CosmoMemoryGlintDraw(void)
{
    MovingEffectTask *glint;

    glint = RUNNING_DRAW;
    PlaceScaledBillboard(&glint->place, 0x2000, 0);
    cosmo_glint_request.frame = glint->frame ? 1 : 0;
    cosmo_glint_request.colour.r = cosmo_glint_request.colour.g = cosmo_glint_request.colour.b = 128 - glint->frame * 16;
    DRAW_SPRITE(&cosmo_glint_request, battle_packet_pointer);
    if (!battle_paused) {
        glint->frame++;
        if (glint->frame == 8) {
            glint->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B0310 DrawCosmoMemoryRockTask
 * WHAT IT DOES: Draws one rock that flies up at the pillar of light and moves it on.
 * HOW: One of four models; the first two are drawn at half their size, the others at twice. It rises and turns, and ends after 10 frames.
 * Entry: nothing; the running task is the rock. Exit: the packet pointer moves on.
 */
void DrawCosmoMemoryRockTask(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR turn;
    RockTask *rock;

    rock = (RockTask *)RUNNING;
    scale.vx = scale.vy = scale.vz = rock->kind < SMALL_ROCKS ? 0x800 : 0x2000;
    turn.vx = turn.vy = 0;
    turn.vz = rock->turn;
    RotMatrix(&turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = rock->place.vx;
    matrix.t[1] = rock->place.vy;
    matrix.t[2] = rock->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    cosmo_rock_request.model = cosmo_rock_models[rock->kind];
    DRAW_MODEL(&cosmo_rock_request, cosmo_packet_pointer);
    if (!battle_paused) {
        rock->place.vy -= 400;
        rock->turn += 256;
        rock->frame++;
        if (rock->frame == 10) {
            rock->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B0470 DrawCosmoMemoryFlashTask
 * WHAT IT DOES: Draws the flash when the ball of light goes off.
 * HOW: A model that is turned towards the targets and gets larger with each frame while it fades to black. The task ends after 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawCosmoMemoryFlashTask(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *flash;

    flash = RUNNING;
    RotMatrixYXZ(&cosmo_flash_turn, &matrix);
    MulMatrix0(&cosmo_aim_matrix, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = flash->frame * 1500;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = flash->place.vx;
    matrix.t[1] = flash->place.vy;
    matrix.t[2] = flash->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    cosmo_flash_request.fade = flash->frame * 256;
    DRAW_MODEL(&cosmo_flash_request, cosmo_packet_pointer);
    if (!battle_paused) {
        flash->frame++;
        if (flash->frame == 30) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B05CC DrawCosmoMemoryRingTask
 * WHAT IT DOES: Draws one of the rings that run out over the ground from the pillar of light.
 * HOW: A model that gets larger with each frame while it fades to black. The task ends after 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawCosmoMemoryRingTask(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *ring;

    ring = RUNNING;
    RotMatrixYXZ(&cosmo_ring_turn, &matrix);
    scale.vx = scale.vy = scale.vz = ring->frame * 2000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    cosmo_ring_request.fade = ring->frame * 256;
    DRAW_MODEL(&cosmo_ring_request, cosmo_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 30) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B070C DrawCosmoMemoryWaveTask
 * WHAT IT DOES: Draws the wave that runs from the ball of light to the targets.
 * HOW: Two models in one place, turned towards the targets: one stays, of the other eight follow each other. Both get narrower, and fade to black in
 *      the last 8 of the 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawCosmoMemoryWaveTask(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *wave;

    wave = RUNNING;
    RotMatrixYXZ(&cosmo_wave_turn, &matrix);
    MulMatrix0(&cosmo_aim_matrix, &matrix, &matrix);
    scale.vx = scale.vz = 0x5000 - wave->frame * 600;
    scale.vy = 0x4000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = wave->place.vx;
    matrix.t[1] = wave->place.vy;
    matrix.t[2] = wave->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    cosmo_wave_request.fade = 0x1000 - cosmo_wave_brightness * 256;
    cosmo_wave_request.model = cosmo_wave_still_model;
    DRAW_MODEL(&cosmo_wave_request, cosmo_packet_pointer);
    cosmo_wave_request.model = cosmo_wave_models[wave->frame % 8];
    DRAW_MODEL(&cosmo_wave_request, cosmo_packet_pointer);
    if (!battle_paused) {
        if (wave->frame >= 22) {
            cosmo_wave_brightness--;
        }
        wave->frame++;
        if (wave->frame == 30) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B0918 DrawCosmoMemoryBlastTask
 * WHAT IT DOES: Draws the pillar of light among the targets, throws up rocks and bursts round its foot and shakes the camera.
 * HOW: Two models in one place that get wider and fade to black: one stays, of the other eight follow each other. In each frame one rock, up to frame
 *      50, and four bursts start on the circle of its edge. The point the camera looks at goes up and down by turns. The task ends after 60 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the camera's target.
 */
void DrawCosmoMemoryBlastTask(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *pillar;
    RockTask *started;
    s16 i;
    s16 radius;
    s16 angle;

    pillar = RUNNING;
    RotMatrixYXZ(&cosmo_pillar_turn, &matrix);
    scale.vx = scale.vz = pillar->frame * 400 + 0x1000;
    scale.vy = 0x7F00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = pillar->place.vx;
    matrix.t[1] = pillar->place.vy;
    matrix.t[2] = pillar->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    cosmo_pillar_request.fade = pillar->frame * 68;
    cosmo_pillar_request.model = cosmo_pillar_models[pillar->frame % 8];
    DRAW_MODEL(&cosmo_pillar_request, cosmo_packet_pointer);
    cosmo_pillar_request.model = cosmo_pillar_still_model;
    DRAW_MODEL(&cosmo_pillar_request, cosmo_packet_pointer);
    if (!battle_paused) {
        radius = pillar->frame * 70 + 400;
        if (pillar->frame < 50) {
            started = (RockTask *)START(DrawCosmoMemoryRockTask);
            angle = rand() % 0x1000;
            started->place.vx = pillar->place.vx + (rsin(angle) * radius >> 12);
            started->place.vz = pillar->place.vz + (rcos(angle) * radius >> 12);
            started->place.vy = 0;
            started->kind = rand() % ROCK_KINDS;
            started->turn = rand() % 0x1000;
        }
        for (i = 0; i < 4; i++) {
            started = (RockTask *)START_DRAW(CosmoMemoryBurstDraw);
            angle = rand() % 0x1000;
            started->place.vx = pillar->place.vx + (rsin(angle) * radius >> 12);
            started->place.vz = pillar->place.vz + (rcos(angle) * radius >> 12);
            started->place.vy = 0;
        }
        camera_target.vy += 64 - pillar->frame % 2 * 128;
        pillar->frame++;
        if (pillar->frame == 60) {
            pillar->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B0CDC DrawCosmoMemoryRayTask
 * WHAT IT DOES: Draws one ray that is drawn into the ball of light and moves it on.
 * HOW: A model that points the way it flies. After 9 frames it ends and leaves a glint in its place.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void DrawCosmoMemoryRayTask(void)
{
    MATRIX matrix;
    MATRIX direction;
    MATRIX view;
    MovingEffectTask *glint;
    MovingEffectTask *ray;

    ray = RUNNING;
    BuildDirectionMatrix(&ray->step, &direction);
    RotMatrixYXZ(&cosmo_ray_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &cosmo_ray_scale);
    matrix.t[0] = ray->place.vx;
    matrix.t[1] = ray->place.vy;
    matrix.t[2] = ray->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&cosmo_ray_request, cosmo_packet_pointer);
    if (!battle_paused) {
        ray->place.vx += ray->step.vx;
        ray->place.vy += ray->step.vy;
        ray->place.vz += ray->step.vz;
        ray->frame++;
        if (ray->frame == 9) {
            glint = START_DRAW(CosmoMemoryGlintDraw);
            glint->place.vx = ray->place.vx;
            glint->place.vy = ray->place.vy;
            glint->place.vz = ray->place.vz;
            ray->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B0E80 DrawCosmoMemoryBallTask
 * WHAT IT DOES: Draws the ball of light and sends the rays into it.
 * HOW: Two models and a sprite with two pictures by turns, all at one size. It grows until frame 120 and shrinks quickly until frame 150, where it
 *      ends. In each of the frames 20 to 109 one ray starts 4000 away, in a direction by chance, and gets there in 10 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the ball's size.
 */
void DrawCosmoMemoryBallTask(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR point;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *ray;
    MovingEffectTask *ball;

    ball = RUNNING;
    scale.vx = scale.vy = scale.vz = cosmo_ball_size;
    RotMatrixYXZ(&cosmo_ball_turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ball->place.vx;
    matrix.t[1] = ball->place.vy;
    matrix.t[2] = ball->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    cosmo_ball_request.model = cosmo_ball_model_1;
    DRAW_MODEL(&cosmo_ball_request, cosmo_packet_pointer);
    cosmo_ball_request.model = cosmo_ball_model_2;
    DRAW_MODEL(&cosmo_ball_request, cosmo_packet_pointer);
    PlaceScaledBillboard(&ball->place, cosmo_ball_size, 0);
    cosmo_ball_sprite_request.frame = ball->frame % 2;
    DRAW_SPRITE(&cosmo_ball_sprite_request, cosmo_packet_pointer);
    if (!battle_paused) {
        if (ball->frame >= 20 && ball->frame < 110) {
            ray = START(DrawCosmoMemoryRayTask);
            point.vx = 0;
            point.vy = 0;
            point.vz = 4000;
            turn.vx = rand() % 0x1000;
            turn.vy = rand() % 0x1000;
            turn.vz = 0;
            RotMatrixYXZ(&turn, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&point, &point, &flag);
            ray->place.vx = ball->place.vx + point.vx;
            ray->place.vy = ball->place.vy + point.vy;
            ray->place.vz = ball->place.vz + point.vz;
            ray->step.vx = -point.vx / 10;
            ray->step.vy = -point.vy / 10;
            ray->step.vz = -point.vz / 10;
        }
        if (ball->frame < 120) {
            cosmo_ball_size += 64;
        } else {
            cosmo_ball_size -= 256;
        }
        ball->frame++;
        if (ball->frame == 150) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B11F4 DrawCosmoMemoryLightsTask
 * WHAT IT DOES: Draws the lights that circle round the ball of light.
 * HOW: Three circles of 16 lights, a third of a turn apart, that turn together. Each light is worked out in the circle and then turned and scaled
 *      into its place. The circles get wider for 40 frames and narrower after it. The task ends after 120 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the circles' size.
 */
void DrawCosmoMemoryLightsTask(void)
{
    MATRIX matrix;
    MATRIX view;                /* never used; the original keeps room for it */
    VECTOR scale;
    SVECTOR point;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *lights;
    s16 light;
    s16 circle;
    s16 angle;

    lights = RUNNING;
    scale.vx = scale.vy = scale.vz = cosmo_lights_size;
    angle = lights->frame * 128;
    for (circle = 0; circle < 3; circle++) {
        for (light = 0; light < 16; light++) {
            point.vx = rcos(light * 256 + angle) * 600 >> 12;
            point.vy = rsin(light * 256 + angle) * 600 >> 12;
            point.vz = 0;
            turn.vx = lights->frame * 64;
            turn.vy = circle * 0x555;
            turn.vz = 0;
            RotMatrix(&turn, &matrix);
            ScaleMatrix(&matrix, &scale);
            matrix.t[0] = lights->place.vx;
            matrix.t[1] = lights->place.vy;
            matrix.t[2] = lights->place.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&point, &point, &flag);
            PlaceScaledBillboard(&point, 0x1000, 0);
            DRAW_SPRITE(&cosmo_light_request, cosmo_packet_pointer);
        }
    }
    if (!battle_paused) {
        if (lights->frame < 40) {
            cosmo_lights_size += 128;
        } else {
            cosmo_lights_size -= 72;
        }
        lights->frame++;
        if (lights->frame == 120) {
            lights->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B1440 DrawCosmoMemoryStarsTask
 * WHAT IT DOES: Draws the three discs of stars that are drawn into the ball of light.
 * HOW: One model three times along a slanting axis that turns slowly; each spins at a speed of its own, and the outer two are smaller. They come out
 *      of black in 16 frames and shrink to nothing. The task ends after 120 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the discs' brightness.
 */
void DrawCosmoMemoryStarsTask(void)
{
    MATRIX spin;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR place;
    SVECTOR spare;              /* never used; the original keeps room for it */
    SVECTOR turn;
    s32 flag;
    s16 disc;
    MovingEffectTask *stars;

    stars = RUNNING;
    SetFarColor(0, 0, 0);
    cosmo_stars_request.fade = 0x1000 - cosmo_stars_brightness * 256;
    for (disc = 0; disc < 3; disc++) {
        scale.vx = scale.vy = scale.vz = 0x1000 - stars->frame * 40;
        place.vx = 0;
        place.vy = 0;
        place.vz = (disc - 1) * 800;
        turn.vz = 0;
        turn.vy = stars->frame * 16 + 0x400;
        turn.vx = stars->frame * 16;
        RotMatrixYXZ(&turn, &matrix);
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = stars->place.vx;
        matrix.t[1] = stars->place.vy;
        matrix.t[2] = stars->place.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&place, &place, &flag);
        cosmo_stars_turn.vy = stars->frame * ((disc + 1) * 16 + 32);
        RotMatrix(&cosmo_stars_turn, &spin);
        turn.vz = 0;
        turn.vy = stars->frame * 16 + 0x400;
        turn.vx = stars->frame * 16;
        RotMatrixYXZ(&turn, &matrix);
        MulMatrix0(&matrix, &spin, &matrix);
        scale.vx = scale.vy = scale.vz = 0x7F00 - stars->frame * 270;
        ScaleMatrix(&matrix, &scale);
        if (disc != 1) {
            ScaleMatrix(&matrix, &cosmo_stars_outer_scale);
        }
        matrix.t[0] = place.vx;
        matrix.t[1] = place.vy;
        matrix.t[2] = place.vz;
        CompMatrix(&battle_camera_matrix, &matrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        DRAW_MODEL(&cosmo_stars_request, cosmo_packet_pointer);
    }
    if (!battle_paused) {
        if (stars->frame < STARS_BRIGHT) {
            cosmo_stars_brightness++;
        }
        stars->frame++;
        if (stars->frame == 120) {
            stars->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B174C DirectCosmoMemoryTask
 * WHAT IT DOES: Runs Cosmo Memory: starts every part in its frame.
 * HOW: Frame 20 the discs of stars and the ball of light, 50 the circling lights, 135 the flash, 140 the wave with its sound, 170 the light on the
 *      whole picture and the pillar with two sounds, 170 to 195 a ring every five frames. The targets are hit in frame 230. In frame 250 the stage
 *      gets its light back and the task ends. It stands still while the battle is paused.
 * Entry: nothing; the running task holds the ball's place. Exit: the parts run as tasks.
 */
void DirectCosmoMemoryTask(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *started;
    s16 i;
    MovingEffectTask *task;

    task = RUNNING;
    if (!battle_paused) {
        if (task->frame == 20) {
            started = START(DrawCosmoMemoryStarsTask);
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
        }
        if (task->frame == 20) {
            started = START(DrawCosmoMemoryBallTask);
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
        }
        if (task->frame == 50) {
            started = START(DrawCosmoMemoryLightsTask);
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
        }
        if (task->frame == 135) {
            started = START(DrawCosmoMemoryFlashTask);
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
        }
        if (task->frame >= 170 && task->frame < 200 && task->frame % 5 == 0) {
            started = START(DrawCosmoMemoryRingTask);
            started->place.vx = cosmo_targets_center.vx;
            started->place.vy = cosmo_targets_center.vy;
            started->place.vz = cosmo_targets_center.vz;
        }
        if (task->frame == 140) {
            started = START(DrawCosmoMemoryWaveTask);
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            PLAY_FROM(40, &started->place, 386);
        }
        if (task->frame == 170) {
            StartEffectTask(FlashCosmoMemoryScreenTask);
        }
        if (task->frame == 170) {
            started = START(DrawCosmoMemoryBlastTask);
            started->place.vx = cosmo_targets_center.vx;
            started->place.vy = cosmo_targets_center.vy;
            started->place.vz = cosmo_targets_center.vz;
            PLAY_FROM(40, &started->place, 525);
            PLAY_FROM(41, &started->place, 602);
        }
        if (task->frame == 230) {
            for (i = 0; i < ACTORS; i++) {
                if (cosmo_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 250) {
            FadeStageBrightness(0, 12);
            cinematicEffectActive = 0;
            task->state = -1;
        }
    }
}

/*
 * @routine m_cosmo 801B1B54 StartCosmoMemory
 * WHAT IT DOES: Starts Cosmo Memory.
 * HOW: Starts the task for the drawing buffers and the one that runs the effect, 1000 above the attacker. Works out the matrix that turns the flash
 *      and the wave towards the targets. The stage goes dark, and two sounds begin.
 * Entry: targets as bits, attacker. Exit: the targets, their middle and that matrix; the menu's text is hidden.
 */
void StartCosmoMemory(s32 targets, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;

    StartEffectTask(CosmoMemoryPacketBufferTask);
    cosmo_targets = targets;
    GetTargetsCentre(targets, &cosmo_targets_center);
    task = START(DirectCosmoMemoryTask);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart10, &task->place);
    task->place.vy -= 1000;
    way.vx = cosmo_targets_center.vx - task->place.vx;
    way.vy = 0;
    way.vz = cosmo_targets_center.vz - task->place.vz;
    BuildDirectionMatrix(&way, &cosmo_aim_matrix);
    task->otherActor = attacker;
    EffectTexturesLoad(cosmo_textures, 0, 0, 0);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 16);
    PLAY_FROM(40, &task->place, 296);
    PLAY_FROM(41, &task->place, 426);
    cinematicEffectActive = 1;
}
