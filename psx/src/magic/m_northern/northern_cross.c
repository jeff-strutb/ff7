/* Northern Cross: a rain of stars comes down on the targets out of the dark, the big ones burst, and flashes mark the hits. */
#include "../m_raise/spell_calls.h"

#define FALL_START -4000
#define FALL_FRAMES 30
#define SMALL_FLASH 0
#define HIT_FLASH 5

extern u8 northern_cross_textures[];
extern s16 currentDrawTask;
extern s32 northern_cross_burst_second_model[];
extern s32 northern_cross_burst_first_model[];
extern SpriteFrameRequest northern_cross_hit_request;
extern LongAnimation *northern_cross_hit_animations[];
extern ModelDrawRequest northern_cross_burst_request;
extern TintedSpriteRequest northern_cross_star_request;
extern ModelDrawRequest northern_cross_big_star_request;
extern VECTOR northern_cross_burst_scale;
extern void *northern_cross_packet_pointer;
extern SVECTOR northern_cross_centre;
extern s16 northern_cross_targets;

extern void NorthernCrossPacketBufferTask(void);

/*
 * @routine m_northern 801B008C DrawNorthernCrossHit
 * WHAT IT DOES: Draws one flash of a hit.
 * HOW: One of several animated pictures that face the camera; the first is drawn smaller. It ends with its animation.
 * Entry: nothing; the running drawing task holds the place, and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawNorthernCrossHit(void)
{
    MovingEffectTask *flash;

    flash = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&flash->place, flash->stepC == 0 ? 0x1800 : 0x2000, 0);
    northern_cross_hit_request.frame = flash->frame;
    northern_cross_hit_request.animation = (SpriteAnimation *)northern_cross_hit_animations[flash->stepC];
    DRAW_SPRITE(&northern_cross_hit_request, battle_packet_pointer);
    if (!battle_paused) {
        flash->frame++;
        if (flash->frame == northern_cross_hit_animations[flash->stepC]->frames) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_northern 801B018C DrawNorthernCrossBurst
 * WHAT IT DOES: Draws the burst of a big star that has come down.
 * HOW: Two models at the same place. They turn, grow and get darker for 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawNorthernCrossBurst(void)
{
    SVECTOR turn;
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *burst;

    burst = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = burst->frame << 8;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    northern_cross_burst_scale.vx = northern_cross_burst_scale.vy = northern_cross_burst_scale.vz = burst->frame * 512 + 0x1000;
    ScaleMatrix(&matrix, &northern_cross_burst_scale);
    matrix.t[0] = burst->place.vx;
    matrix.t[1] = burst->place.vy;
    matrix.t[2] = burst->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    northern_cross_burst_request.fade = 128 - burst->frame * 6;
    northern_cross_burst_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    northern_cross_burst_request.model = northern_cross_burst_first_model;
    DRAW_MODEL(&northern_cross_burst_request, northern_cross_packet_pointer);
    northern_cross_burst_request.model = northern_cross_burst_second_model;
    DRAW_MODEL(&northern_cross_burst_request, northern_cross_packet_pointer);
    if (!battle_paused) {
        burst->frame++;
        if (burst->frame == 20) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_northern 801B0334 DrawNorthernCrossStar
 * WHAT IT DOES: Draws one falling star.
 * HOW: A picture that faces the camera. It falls by 133 a frame and goes round the middle, one half of the stars each way. Its size goes up and
 *      down. It gets darker in the last 8 of its 30 frames.
 * Entry: nothing; the running task holds the middle of the circle, the angle in valueC, the way round in stepC and the radius in valueD. Exit: the
 *        packet pointer moves on.
 */
void DrawNorthernCrossStar(void)
{
    SVECTOR place;
    s16 light;
    MovingEffectTask *star;

    star = &effect_tasks[current_effect_task];
    light = star->frame < 22 ? 8 : 30 - star->frame;
    place.vx = rsin(star->valueC) * star->valueD >> 12;
    place.vz = rcos(star->valueC) * star->valueD >> 12;
    place.vx += star->place.vx;
    place.vz += star->place.vz;
    place.vy = star->place.vy;
    PlaceScaledBillboard(&place, (rsin(star->frame * 768) * 0x800 >> 12) + 0x1000, 0);
    northern_cross_star_request.colour.r = northern_cross_star_request.colour.g = northern_cross_star_request.colour.b = light * 16;
    DRAW_SPRITE(&northern_cross_star_request, battle_packet_pointer);
    if (!battle_paused) {
        star->place.vy += 133;
        star->valueC += 64 - star->stepC * 128;
        star->frame++;
        if (star->frame == FALL_FRAMES) {
            star->state = -1;
        }
    }
}

/*
 * @routine m_northern 801B04E8 DrawNorthernCrossBigStar
 * WHAT IT DOES: Draws one big falling star.
 * HOW: A model that tumbles and falls on the same way as the small ones. After 30 frames a burst takes its place.
 * Entry: nothing; the running task holds the middle of the circle, the angle in valueC, the way round in stepC and the radius in valueD. Exit: the
 *        packet pointer moves on.
 */
void DrawNorthernCrossBigStar(void)
{
    VECTOR scale;
    MATRIX view;
    MATRIX matrix;
    SVECTOR place;
    SVECTOR turn;
    MovingEffectTask *star;
    MovingEffectTask *burst;

    star = &effect_tasks[current_effect_task];
    place.vx = rsin(star->valueC) * star->valueD >> 12;
    place.vz = rcos(star->valueC) * star->valueD >> 12;
    place.vx += star->place.vx;
    place.vz += star->place.vz;
    place.vy = star->place.vy;
    turn.vx = star->frame << 8;
    turn.vy = star->frame << 9;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = place.vx;
    matrix.t[1] = place.vy;
    matrix.t[2] = place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&northern_cross_big_star_request, northern_cross_packet_pointer);
    if (!battle_paused) {
        star->place.vy += 133;
        star->valueC += 64 - star->stepC * 128;
        star->frame++;
        if (star->frame == FALL_FRAMES) {
            burst = &effect_tasks[StartEffectTask(DrawNorthernCrossBurst)];
            burst->place.vx = place.vx;
            burst->place.vy = place.vy;
            burst->place.vz = place.vz;
            star->state = -1;
        }
    }
}

/*
 * @routine m_northern 801B06FC RunNorthernCross
 * WHAT IT DOES: Runs Northern Cross frame by frame.
 * HOW: Two stars start in each of the first 30 frames, one for each way round, and a big one in every other frame from 15 on. Small flashes appear
 *      about every target from frame 21 to 59, and two larger ones in frames 68, 70 and 72. The battle is told of the hits at 70. At 80 the stage
 *      gets light again and the task ends.
 * Entry: nothing. Exit: the pieces have started.
 */
void RunNorthernCross(void)
{
    SVECTOR unused;             /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < 30) {
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawNorthernCrossStar)];
                piece->place.vx = northern_cross_centre.vx;
                piece->place.vy = FALL_START;
                piece->place.vz = northern_cross_centre.vz;
                piece->valueC = rand() % 0x1000;
                piece->valueD = rand() % 4000;
                piece->stepC = i;
            }
        }
        if (task->frame >= 15 && task->frame < 30 && task->frame % 2 == 0) {
            piece = &effect_tasks[StartEffectTask(DrawNorthernCrossBigStar)];
            piece->place.vx = northern_cross_centre.vx;
            piece->place.vy = FALL_START;
            piece->place.vz = northern_cross_centre.vz;
            piece->valueC = rand() % 0x1000;
            piece->valueD = rand() % 4000;
            piece->stepC = rand() & 1;
        }
        if (task->frame > 20 && task->frame < 60) {
            for (i = 0; i < ACTORS; i++) {
                if (northern_cross_targets >> i & 1) {
                    piece = &drawTasks[StartDrawTask(DrawNorthernCrossHit)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &piece->place);
                    piece->place.vx += rand() % 1000 - 500;
                    piece->place.vy += rand() % 1000 - 500;
                    piece->place.vz += rand() % 1000 - 500;
                    piece->stepC = SMALL_FLASH;
                }
            }
        }
        if (task->frame == 70) {
            for (i = 0; i < ACTORS; i++) {
                if (northern_cross_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (task->frame > 66 && task->frame < 74 && task->frame % 2 == 0) {
            for (i = 0; i < ACTORS; i++) {
                if (northern_cross_targets >> i & 1) {
                    piece = &drawTasks[StartDrawTask(DrawNorthernCrossHit)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &piece->place);
                    piece->place.vx += rand() % 1400 - 700;
                    piece->place.vy += rand() % 1400 - 700;
                    piece->place.vz += rand() % 1400 - 700;
                    piece->stepC = HIT_FLASH;
                    piece = &drawTasks[StartDrawTask(DrawNorthernCrossHit)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &piece->place);
                    piece->place.vx += rand() % 600 - 300;
                    piece->place.vy += rand() % 600 - 300;
                    piece->place.vz += rand() % 600 - 300;
                    piece->stepC = rand() % 4 + 1;
                }
            }
        }
        task->frame++;
        if (task->frame == 80) {
            FadeStageBrightness(0, 20);
            task->state = -1;
        }
    }
}

/*
 * @routine m_northern 801B0E10 StartNorthernCrossTask
 * WHAT IT DOES: Starts Northern Cross.
 * HOW: Loads the textures and starts the task that runs it and the one that changes the packet buffers. The stage gets dark in 20 frames and a sound
 *      plays. The stars come down about the middle of the targets.
 * Entry: targets, attacker. Exit: targets and their middle are kept; two tasks more.
 */
void StartNorthernCrossTask(s32 targets, s32 attacker)
{
    EffectTexturesLoad(northern_cross_textures, 0, 0, 0);
    northern_cross_targets = targets;
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &effect_tasks[StartEffectTask(RunNorthernCross)].place);
    GetTargetsCentre(targets, &northern_cross_centre);
    PlayBattleSoundAtActor(291, attacker, 64);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 20);
    StartEffectTask(NorthernCrossPacketBufferTask);
}
