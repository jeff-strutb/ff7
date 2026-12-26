/* Diamond Flash, the attack of Diamond Weapon: light gathers at the weapon's body, shots fly to the targets with smoke and explosions, and a ball of
 * light with rings behind it follows them. */
#include "../m_gas/attack_calls.h"

#define ALL 0x1000                      /* the whole of a size or a fade */
#define SMOKE_REACH 2000                /* how near to the ball's way smoke is pushed aside */

/* The sound driver's command and its values as one record. */
typedef struct {
    s16 command;                /* 00 */
    s16 unk02;                  /* 02 */
    s32 pan;                    /* 04 */
    s32 sound;                  /* 08 */
} SoundOrder;

#define SOUND_ORDER (*(SoundOrder *)&sound_command)

/* Plays a sound with one of the sound driver's commands, from where the weapon stands. */
#define PLAY_FROM_ATTACKER(number, effect) \
    SOUND_ORDER.command = (number); \
    SOUND_ORDER.pan = GetSoundPan(&battleModels[diamond_flash_attacker].place); \
    SOUND_ORDER.sound = (effect); \
    RunSoundCommand()

extern u8 diamond_flash_textures[];
extern s32 diamond_flash_ball_model[];
extern s32 diamond_flash_ball_model_2[];
extern s32 diamond_flash_ball_model_3[];
extern s32 diamond_flash_wave_model[];
extern s32 diamond_flash_wave_model_2[];
extern SpriteSequence diamond_flash_explosion_animation;
extern s16 diamond_flash_smoke_parts;
extern ModelDrawRequest diamond_flash_burst_request;
extern SVECTOR diamond_flash_burst_turn;
extern ModelDrawRequest diamond_flash_charge_request;
extern ModelDrawRequest diamond_flash_spark_request;
extern SVECTOR diamond_flash_spark_turn;
extern VECTOR diamond_flash_line_scale;
extern ModelDrawRequest diamond_flash_line_request;
extern SVECTOR diamond_flash_line_turn;
extern TintedSpriteRequest diamond_flash_smoke_request;
extern SpriteSequence *diamond_flash_smoke_animations[];
extern VECTOR diamond_flash_shot_scale;
extern ModelDrawRequest diamond_flash_shot_request;
extern s32 *diamond_flash_shot_models[];
extern SpriteFrameRequest diamond_flash_explosion_request;
extern SVECTOR diamond_flash_ring_turn;
extern ModelDrawRequest diamond_flash_ring_request;
extern ModelDrawRequest diamond_flash_wave_request;
extern SVECTOR diamond_flash_wave_turn;
extern VECTOR diamond_flash_ball_scale;
extern ModelDrawRequest diamond_flash_ball_request;
extern TintedSpriteRequest diamond_flash_ball_sprite;
extern SVECTOR diamond_flash_ball_turn;
extern SVECTOR diamond_flash_line_place;
extern SVECTOR diamond_flash_smoke_push;
extern s32 diamond_flash_smoke_distance;
extern void *diamond_flash_packet_pointer;
extern s16 diamond_flash_targets;
extern s16 diamond_flash_attacker;
extern SVECTOR diamond_flash_source;
extern SVECTOR diamond_flash_smoke_middle;
extern MATRIX diamond_flash_direction;

extern MATRIX *RotMatrixZYX(SVECTOR *turn, MATRIX *m);
extern s32 SquareRoot0(s32 n);
extern void VectorNormalSS(SVECTOR *v, SVECTOR *unit);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void PlaceTurnedSprite(SVECTOR *place, SVECTOR *turn, s16 size, s32 nearer);
extern void DiamondFlashPacketBufferTask(void);

/*
 * @routine m_dia 801B04C8 DrawDiamondFlashBurst
 * WHAT IT DOES: Draws one burst of light at the weapon's body.
 * HOW: A model that faces the camera, 1000 nearer than its place. It grows and gets dark with a quarter of a sine wave, over 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawDiamondFlashBurst(void)
{
    MovingEffectTask *burst;

    burst = &effect_tasks[current_effect_task];
    PlaceTurnedSprite(&burst->place, &diamond_flash_burst_turn, rsin(burst->frame * 51) * 0x6000 >> 12, -1000);
    SetFarColor(0, 0, 0);
    diamond_flash_burst_request.fade = rsin(burst->frame * 51) * ALL >> 12;
    DRAW_MODEL(&diamond_flash_burst_request, diamond_flash_packet_pointer);
    if (!battle_paused) {
        burst->frame++;
        if (burst->frame == 20) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B05D4 DrawDiamondFlashCharge
 * WHAT IT DOES: Draws the light that gathers at the weapon's body.
 * HOW: Grows over 80 frames; it is brightest in the middle of that time and black at both ends.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawDiamondFlashCharge(void)
{
    MovingEffectTask *light;

    light = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&light->place, (s16)(rsin(light->frame * 12) * 0x6000 >> 12), -1000);
    SetFarColor(0, 0, 0);
    diamond_flash_charge_request.fade = ALL - (rsin(light->frame * 25) * ALL >> 12);
    DRAW_MODEL(&diamond_flash_charge_request, diamond_flash_packet_pointer);
    if (!battle_paused) {
        light->frame++;
        if (light->frame == 80) {
            light->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B06E4 DrawDiamondFlashSpark
 * WHAT IT DOES: Draws one spark that is drawn into the light, and moves it on.
 * HOW: Its size goes up and down again with a sine wave. Ends after 15 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void DrawDiamondFlashSpark(void)
{
    MovingEffectTask *spark;

    spark = &effect_tasks[current_effect_task];
    PlaceTurnedSprite(&spark->place, &diamond_flash_spark_turn, rsin(spark->frame * 68) * 0x800 >> 12, -1000);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&diamond_flash_spark_request, diamond_flash_packet_pointer);
    if (!battle_paused) {
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
        spark->frame++;
        if (spark->frame == 15) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B07F0 DrawDiamondFlashLine
 * WHAT IT DOES: Draws one line of light that comes in to the weapon's body.
 * HOW: The task's turn gives the side it comes from, its distance gets 533 less each frame. It comes out of the dark within its 15 frames.
 * Entry: nothing; the running task holds the turn (step) and the distance (stepD). Exit: the packet pointer moves on.
 */
void DrawDiamondFlashLine(void)
{
    MATRIX matrix;
    MATRIX turned;
    MATRIX view;
    MovingEffectTask *line;

    line = &effect_tasks[current_effect_task];
    RotMatrixZYX(&line->step, &turned);
    diamond_flash_line_place.vx = 0;
    diamond_flash_line_place.vy = 0;
    diamond_flash_line_place.vz = line->stepD;
    ApplyMatrixSV(&turned, &diamond_flash_line_place, &diamond_flash_line_place);
    diamond_flash_line_place.vx += diamond_flash_source.vx;
    diamond_flash_line_place.vy += diamond_flash_source.vy;
    diamond_flash_line_place.vz += diamond_flash_source.vz;
    RotMatrix(&diamond_flash_line_turn, &matrix);
    MulMatrix0(&turned, &matrix, &matrix);
    ScaleMatrix(&matrix, &diamond_flash_line_scale);
    matrix.t[0] = diamond_flash_line_place.vx;
    matrix.t[1] = diamond_flash_line_place.vy;
    matrix.t[2] = diamond_flash_line_place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    diamond_flash_line_request.fade = rcos(line->frame * 68) * ALL >> 12;
    DRAW_MODEL(&diamond_flash_line_request, diamond_flash_packet_pointer);
    if (!battle_paused) {
        line->stepD -= 533;
        line->frame++;
        if (line->frame == 15) {
            line->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B09E0 DrawDiamondFlashSmoke
 * WHAT IT DOES: Draws one cloud of smoke and moves it on.
 * HOW: One of two animated sprites, two frames for each picture. The step loses an eighth in each frame. Once the ball of light is on its way the
 *      cloud gets dark in 12 frames and is pushed away, the more the nearer it is to the ball's way; the depth does not count.
 * Entry: nothing; the running task holds place, step, sprite (stepC) and brightness (valueD). Exit: the packet pointer moves on.
 */
void DrawDiamondFlashSmoke(void)
{
    MovingEffectTask *cloud;

    cloud = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&cloud->place, 0x4000, 0);
    diamond_flash_smoke_request.animation = diamond_flash_smoke_animations[cloud->stepC];
    diamond_flash_smoke_request.frame = cloud->frame >> 1;
    diamond_flash_smoke_request.red = diamond_flash_smoke_request.green = diamond_flash_smoke_request.blue = cloud->valueD * 10;
    DRAW_SPRITE(&diamond_flash_smoke_request, diamond_flash_packet_pointer);
    if (!battle_paused) {
        cloud->step.vx -= cloud->step.vx / 8;
        cloud->step.vy -= cloud->step.vy / 8;
        cloud->step.vz -= cloud->step.vz / 8;
        cloud->place.vx += cloud->step.vx;
        cloud->place.vy += cloud->step.vy;
        cloud->place.vz += cloud->step.vz;
        if (diamond_flash_smoke_parts) {
            cloud->valueD--;
            if (cloud->valueD == 0) {
                cloud->state = -1;
                return;
            }
            diamond_flash_smoke_push.vx = cloud->place.vx - diamond_flash_smoke_middle.vx;
            diamond_flash_smoke_push.vy = cloud->place.vy - diamond_flash_smoke_middle.vy;
            diamond_flash_smoke_push.vz = 0;
            diamond_flash_smoke_distance = SquareRoot0(diamond_flash_smoke_push.vx * diamond_flash_smoke_push.vx + diamond_flash_smoke_push.vy * diamond_flash_smoke_push.vy);
            if (diamond_flash_smoke_distance == 0) {
                cloud->state = -1;
                return;
            }
            if (diamond_flash_smoke_distance < SMOKE_REACH) {
                diamond_flash_smoke_distance = (SMOKE_REACH - diamond_flash_smoke_distance) / 5;
                VectorNormalSS(&diamond_flash_smoke_push, &diamond_flash_smoke_push);
                cloud->place.vx += diamond_flash_smoke_push.vx * diamond_flash_smoke_distance >> 12;
                cloud->place.vy += diamond_flash_smoke_push.vy * diamond_flash_smoke_distance >> 12;
            }
        }
        cloud->frame++;
        if (cloud->frame >= diamond_flash_smoke_animations[cloud->stepC]->frames * 2) {
            cloud->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B0CC4 DrawDiamondFlashShot
 * WHAT IT DOES: Draws one shot and moves it on.
 * HOW: Three models over each other that point the way the shot flies; there are two kinds. It gets longer by a sine wave. Ends after 8 frames or
 *      when it goes into the ground.
 * Entry: nothing; the running task holds place, step and kind (stepC). Exit: the packet pointer moves on.
 */
void DrawDiamondFlashShot(void)
{
    MATRIX matrix;
    MATRIX view;
    MovingEffectTask *shot;
    s16 i;

    shot = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&shot->step, &matrix);
    diamond_flash_shot_scale.vz = (rsin(shot->frame * 128) * ALL >> 12) + ALL;
    ScaleMatrix(&matrix, &diamond_flash_shot_scale);
    matrix.t[0] = shot->place.vx;
    matrix.t[1] = shot->place.vy;
    matrix.t[2] = shot->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    for (i = 0; i < 3; i++) {
        diamond_flash_shot_request.model = diamond_flash_shot_models[shot->stepC * 3 + i];
        DRAW_MODEL(&diamond_flash_shot_request, diamond_flash_packet_pointer);
    }
    if (!battle_paused) {
        shot->place.vx += shot->step.vx;
        shot->place.vy += shot->step.vy;
        shot->place.vz += shot->step.vz;
        shot->frame++;
        if (shot->frame == 8 || shot->place.vy > 0) {
            shot->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B0EA0 DrawDiamondFlashExplosion
 * WHAT IT DOES: Draws one explosion among the targets and moves it on.
 * HOW: An animated sprite, one picture for each frame; every second one on average has palette 64 instead of its own. The step loses an eighth in
 *      each frame.
 * Entry: nothing; the running drawing task holds place, step and, in stepC, whether it has the other palette. Exit: the packet pointer moves on.
 */
void DrawDiamondFlashExplosion(void)
{
    MovingEffectTask *explosion;

    explosion = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&explosion->place, 0x2800, 0);
    diamond_flash_explosion_request.frame = explosion->frame;
    if (explosion->stepC) {
        diamond_flash_explosion_request.frame |= 0x8000;
        diamond_flash_explosion_request.palette = 64;
    }
    DRAW_SPRITE(&diamond_flash_explosion_request, battle_packet_pointer);
    if (!battle_paused) {
        explosion->step.vx -= explosion->step.vx / 8;
        explosion->step.vy -= explosion->step.vy / 8;
        explosion->step.vz -= explosion->step.vz / 8;
        explosion->place.vx += explosion->step.vx;
        explosion->place.vy += explosion->step.vy;
        explosion->place.vz += explosion->step.vz;
        explosion->frame++;
        if (explosion->frame >= diamond_flash_explosion_animation.frames) {
            explosion->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B1004 DrawDiamondFlashRing
 * WHAT IT DOES: Draws one ring that the ball of light leaves behind.
 * HOW: It stands across the way to the targets, is not seen in its first three frames, gets smaller by 600 a frame and darker with a sine wave.
 *      Ends after 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawDiamondFlashRing(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    if (ring->frame > 2) {
        RotMatrixYXZ(&diamond_flash_ring_turn, &matrix);
        MulMatrix0(&diamond_flash_direction, &matrix, &matrix);
        scale.vx = scale.vy = scale.vz = 0x6000 - ring->frame * 600;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = ring->place.vx;
        matrix.t[1] = ring->place.vy;
        matrix.t[2] = ring->place.vz;
        CompMatrix(&battle_camera_matrix, &matrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        SetFarColor(0, 0, 0);
        diamond_flash_ring_request.fade = rsin(ring->frame * 51) * ALL >> 12;
        DRAW_MODEL(&diamond_flash_ring_request, diamond_flash_packet_pointer);
    }
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 20) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B118C DrawDiamondFlashWave
 * WHAT IT DOES: Draws the wave the ball of light starts with.
 * HOW: Two models across the way to the targets. They get narrower by 450 a frame and grow along the way for six frames, and get half dark. Ends
 *      after 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawDiamondFlashWave(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *wave;

    wave = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&diamond_flash_wave_turn, &matrix);
    MulMatrix0(&diamond_flash_direction, &matrix, &matrix);
    scale.vx = scale.vz = 0x6000 - wave->frame * 450;
    scale.vy = (wave->frame <= 6 ? wave->frame : 6) * 1800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = wave->place.vx;
    matrix.t[1] = wave->place.vy;
    matrix.t[2] = wave->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    diamond_flash_wave_request.fade = rsin(wave->frame * 51) * 0x800 >> 12;
    diamond_flash_wave_request.model = diamond_flash_wave_model;
    DRAW_MODEL(&diamond_flash_wave_request, diamond_flash_packet_pointer);
    diamond_flash_wave_request.model = diamond_flash_wave_model_2;
    DRAW_MODEL(&diamond_flash_wave_request, diamond_flash_packet_pointer);
    if (!battle_paused) {
        wave->frame++;
        if (wave->frame == 20) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B1374 RunDiamondFlashBall
 * WHAT IT DOES: Draws the ball of light, moves it on and leaves a ring behind it in each frame.
 * HOW: Three models that point to the targets and a sprite over them with two pictures by turns. Ends after 6 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void RunDiamondFlashBall(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR way;                /* never used */
    MovingEffectTask *ball;
    MovingEffectTask *ring;

    ball = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&diamond_flash_ball_turn, &matrix);
    MulMatrix0(&diamond_flash_direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &diamond_flash_ball_scale);
    matrix.t[0] = ball->place.vx;
    matrix.t[1] = ball->place.vy;
    matrix.t[2] = ball->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    diamond_flash_ball_request.fade = rcos(ball->frame * 51) * 128 >> 12;
    diamond_flash_ball_request.model = diamond_flash_ball_model;
    DRAW_MODEL(&diamond_flash_ball_request, diamond_flash_packet_pointer);
    diamond_flash_ball_request.model = diamond_flash_ball_model_2;
    DRAW_MODEL(&diamond_flash_ball_request, diamond_flash_packet_pointer);
    diamond_flash_ball_request.model = diamond_flash_ball_model_3;
    DRAW_MODEL(&diamond_flash_ball_request, diamond_flash_packet_pointer);
    PlaceScaledBillboard(&ball->place, 0x4000, 0);
    diamond_flash_ball_sprite.red = diamond_flash_ball_sprite.green = diamond_flash_ball_sprite.blue = rsin(ball->frame * 51) * 128 >> 12;
    diamond_flash_ball_sprite.frame = ball->frame % 2;
    DRAW_SPRITE(&diamond_flash_ball_sprite, diamond_flash_packet_pointer);
    if (!battle_paused) {
        ball->place.vx += ball->step.vx;
        ball->place.vy += ball->step.vy;
        ball->place.vz += ball->step.vz;
        ring = &effect_tasks[StartEffectTask(DrawDiamondFlashRing)];
        ring->place.vx = ball->place.vx;
        ring->place.vy = ball->place.vy;
        ring->place.vz = ball->place.vz;
        ball->frame++;
        if (ball->frame == 6) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B1634 FlashDiamondFlashScreen
 * WHAT IT DOES: Lets the screen flash white.
 * HOW: Adds a grey to the whole screen that goes up and down again with a sine wave. Ends after 30 frames.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void FlashDiamondFlashScreen(void)
{
    MovingEffectTask *flash;
    s16 level;

    flash = &effect_tasks[current_effect_task];
    level = rsin(flash->frame * 68) * 255 >> 12;
    battle_packet_pointer = AddScreenColour(level, level, level);
    if (!battle_paused) {
        flash->frame++;
        if (flash->frame == 30) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B16DC RunDiamondFlash
 * WHAT IT DOES: Runs Diamond Flash frame by frame.
 * HOW: Light gathers at the weapon from frame 0 on, with sparks until 19 and lines from 10 to 24. From 30 to 59 four shots a frame leave a circle
 *      round the weapon's body for a circle round the targets, with explosions from 35 and smoke from 40 on. Frame 60 sends out the ball and its
 *      wave, bursts follow every five frames. The screen flashes in 70; all targets are hit in 80. The task ends at 90.
 * Entry: nothing; the running task holds the middle of the targets. Exit: nothing.
 */
void RunDiamondFlash(void)
{
    SVECTOR way;
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawDiamondFlashCharge)];
            piece->place.vx = diamond_flash_source.vx;
            piece->place.vy = diamond_flash_source.vy;
            piece->place.vz = diamond_flash_source.vz;
            PLAY_FROM_ATTACKER(40, 680);
        }
        if (task->frame >= 0 && task->frame < 20) {
            piece = &effect_tasks[StartEffectTask(DrawDiamondFlashSpark)];
            piece->place.vx = diamond_flash_source.vx;
            piece->place.vy = diamond_flash_source.vy;
            piece->place.vz = diamond_flash_source.vz;
            way.vx = 0;
            way.vy = 0;
            way.vz = 4000;
            turn.vx = rand() % 1600 - 800;
            turn.vy = rand() % 1600 - 800;
            turn.vz = 0;
            RotMatrix(&turn, &matrix);
            ApplyMatrixSV(&matrix, &way, &way);
            piece->place.vx += way.vx;
            piece->place.vy += way.vy;
            piece->place.vz += way.vz;
            piece->step.vx = -way.vx / 15;
            piece->step.vy = -way.vy / 15;
            piece->step.vz = -way.vz / 15;
        }
        if (task->frame >= 10 && task->frame < 25) {
            for (i = 0; i < 4; i++) {
                piece = &effect_tasks[StartEffectTask(DrawDiamondFlashLine)];
                piece->step.vx = rand() % 1600 - 800;
                piece->step.vy = 0;
                piece->step.vz = rand() % 4096;
                piece->stepD = 8000;
            }
        }
        if (task->frame >= 60 && task->frame < 75 && task->frame % 5 == 0) {
            piece = &effect_tasks[StartEffectTask(DrawDiamondFlashBurst)];
            piece->place.vx = diamond_flash_source.vx;
            piece->place.vy = diamond_flash_source.vy;
            piece->place.vz = diamond_flash_source.vz;
        }
        if (task->frame == 30) {
            PLAY_FROM_ATTACKER(41, 302);
        }
        if (task->frame >= 30 && task->frame < 60) {
            for (i = 0; i < 4; i++) {
                piece = &effect_tasks[StartEffectTask(DrawDiamondFlashShot)];
                angle = rand() % 4096;
                piece->place.vx = diamond_flash_source.vx + (rcos(angle) * 600 >> 12);
                piece->place.vy = diamond_flash_source.vy + (rsin(angle) * 600 >> 12);
                piece->place.vz = diamond_flash_source.vz;
                way.vx = task->place.vx + (rcos(angle) * 2000 >> 12);
                way.vy = 0;
                way.vz = task->place.vz - (rsin(angle) * 2000 >> 12);
                way.vx = way.vx - piece->place.vx;
                way.vy = way.vy - piece->place.vy;
                way.vz = way.vz - piece->place.vz;
                VectorNormalSS(&way, &way);
                piece->step.vx = way.vx * 1000 >> 12;
                piece->step.vy = way.vy * 1000 >> 12;
                piece->step.vz = way.vz * 1000 >> 12;
                piece->stepC = rand() % 2;
                piece->valueC = angle;
            }
        }
        if (task->frame >= 35 && task->frame < 50) {
            for (i = 0; i < 3; i++) {
                piece = &drawTasks[StartDrawTask(DrawDiamondFlashExplosion)];
                angle = rand() % 4096;
                way.vx = 0;
                way.vy = -rand() % 1200;
                way.vz = 0;
                turn.vx = rand() % 2048 - 1024;
                turn.vy = rand() % 4096;
                turn.vz = 0;
                RotMatrixYXZ(&turn, &matrix);
                ApplyMatrixSV(&matrix, &way, &way);
                piece->place.vx = task->place.vx + way.vx;
                piece->place.vy = task->place.vy + way.vy;
                piece->place.vz = task->place.vz + way.vz;
                piece->step.vx = way.vx / 4;
                piece->step.vy = way.vy / 4;
                piece->step.vz = way.vz / 4;
                piece->stepC = rand() % 2;
            }
        }
        if (task->frame >= 40 && task->frame < 55) {
            for (i = 0; i < 3; i++) {
                piece = &effect_tasks[StartEffectTask(DrawDiamondFlashSmoke)];
                angle = rand() % 4096;
                way.vx = 0;
                way.vy = -rand() % 1500;
                way.vz = 0;
                turn.vx = rand() % 2048 - 1024;
                turn.vy = rand() % 4096;
                turn.vz = 0;
                RotMatrixYXZ(&turn, &matrix);
                ApplyMatrixSV(&matrix, &way, &way);
                piece->place.vx = task->place.vx + way.vx;
                piece->place.vy = task->place.vy + way.vy;
                piece->place.vz = task->place.vz + way.vz;
                piece->step.vx = way.vx / 4;
                piece->step.vy = way.vy / 4;
                piece->step.vz = way.vz / 4;
                piece->stepC = rand() % 2;
                piece->valueD = 12;
            }
        }
        if (task->frame == 60) {
            piece = &effect_tasks[StartEffectTask(DrawDiamondFlashWave)];
            piece->place.vx = diamond_flash_source.vx;
            piece->place.vy = diamond_flash_source.vy;
            piece->place.vz = diamond_flash_source.vz;
            piece = &effect_tasks[StartEffectTask(RunDiamondFlashBall)];
            piece->place.vx = diamond_flash_source.vx;
            piece->place.vy = diamond_flash_source.vy;
            piece->place.vz = diamond_flash_source.vz;
            way.vx = 0;
            way.vy = 0;
            way.vz = 1200;
            ApplyMatrixSV(&diamond_flash_direction, &way, &piece->step);
        }
        if (task->frame == 60) {
            diamond_flash_smoke_middle.vx = task->place.vx;
            diamond_flash_smoke_middle.vy = -1000;
            diamond_flash_smoke_middle.vz = task->place.vz;
            diamond_flash_smoke_parts = 1;
        }
        if (task->frame == 70) {
            piece = &effect_tasks[StartEffectTask(FlashDiamondFlashScreen)];
            PLAY_FROM_ATTACKER(40, 374);
        }
        if (task->frame == 80) {
            sound_command = 41;
            sound_first_value = 0;
            sound_second_value = 0;
            RunSoundCommand();
            for (i = 0; i < ACTORS; i++) {
                if (diamond_flash_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 90) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_dia 801B22F0 StartDiamondFlash
 * WHAT IT DOES: Starts Diamond Flash.
 * HOW: Starts the task of the packet buffer and the timetable and loads the textures. Keeps the place of the weapon's body part the light gathers at,
 *      and as a matrix the way from there to 800 over the middle of the targets. The stage gets nearly black in 20 frames.
 * Entry: the targets as bits, the attacker. Exit: targets, attacker, place and way in globals.
 */
void StartDiamondFlash(s32 targets, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;
    s16 height;

    StartEffectTask(DiamondFlashPacketBufferTask);
    EffectTexturesLoad(diamond_flash_textures, 0, 0, 0);
    diamond_flash_attacker = attacker;
    diamond_flash_targets = targets;
    task = &effect_tasks[StartEffectTask(RunDiamondFlash)];
    task->otherActor = attacker;
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &diamond_flash_source);
    GetTargetsCentre(targets, &task->place);
    way.vx = task->place.vx - diamond_flash_source.vx;
    height = diamond_flash_source.vy + 800;
    way.vy = task->place.vy - height;
    way.vz = task->place.vz - diamond_flash_source.vz;
    BuildDirectionMatrix(&way, &diamond_flash_direction);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xE00, 20);
}
