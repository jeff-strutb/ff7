/* The attack Kakusan: a ball of light at the attacker sends a cone of rays over all targets. */
#include "../m_jibaku2/attack_calls.h"

#define RAYS 20
#define RAY_FRAMES 40
#define FULL_LIGHT 8                    /* the light goes down by one in each of the last frames */

extern u8 kakusan_textures[];
extern s32 kakusan_flash_animation;
extern SpriteAnimation kakusan_ray_animation_a;
extern SpriteAnimation kakusan_ray_animation_b;
extern TintedSpriteRequest kakusan_disc_request;
extern s32 kakusan_disc_light;
extern TintedSpriteRequest kakusan_ray_request;
extern VECTOR kakusan_ray_scale;
extern s16 *kakusan_ray_picture_lists[];
extern TintedSpriteRequest kakusan_ball_sprite_request;
extern ModelDrawRequest kakusan_ball_model_request;
extern s32 *kakusan_ball_models[];
extern s16 kakusan_ball_light;
extern SVECTOR kakusan_ball_turn;
extern VECTOR kakusan_ball_scale;
extern SpriteFrameRequest kakusan_flash_request;
extern SVECTOR kakusan_flash_turn;
extern void *kakusan_packet_pointer;
extern s16 kakusan_targets;
extern SVECTOR kakusan_targets_center;
extern MATRIX kakusan_way_matrix;
extern s16 kakusan_distance;

extern void GetTargetsAimCentre(s16 targets, SVECTOR *center);
extern void KakusanPacketBufferTask(void);
extern void DrawKakusanSpark(void);

/*
 * @routine m_kakusan 801B0580 DrawKakusanDisc
 * WHAT IT DOES: Draws the disc of light on the ground under the ball.
 * HOW: A flat sprite with three pictures by turns. It gets darker in the last of its 40 frames.
 * Entry: nothing; the running task holds place and turn. Exit: the packet pointer moves on.
 */
void DrawKakusanDisc(void)
{
    MATRIX screen;
    MATRIX own;
    s32 flag;
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        screen.m[i][0] = screen.m[i][1] = screen.m[i][2] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = 0x2000;
    MulMatrix(&screen, &battle_camera_matrix);
    RotMatrixYXZ(&task->step, &own);
    MulMatrix(&screen, &own);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kakusan_disc_request.colour.r = kakusan_disc_request.colour.g = kakusan_disc_request.colour.b = kakusan_disc_light << 4;
    kakusan_disc_request.frame = task->frame % 3;
    kakusan_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusan_disc_request, battle_frame->depths, 12, kakusan_packet_pointer);
    if (!battle_paused) {
        if (task->frame > 32) {
            kakusan_disc_light--;
        }
        task->frame++;
        if (task->frame == RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kakusan 801B075C DrawKakusanRay
 * WHAT IT DOES: Draws one ray.
 * HOW: One of two sprites, turned a little away from the way to the targets and as long as three quarters of it. A table gives its pictures; at the
 *      end of the table the last four are shown over and over. It gets darker in the last eight of its 40 frames.
 * Entry: nothing; the running task holds place, turn (step), length (valueD), which sprite (stepC) and which picture (valueC). Exit: the packet
 *        pointer moves on.
 */
void DrawKakusanRay(void)
{
    VECTOR unusedScale;
    MATRIX world;
    MATRIX unusedMatrix;
    MATRIX screen;
    MovingEffectTask *task;
    s16 light;
    s16 pictures;

    task = &effect_tasks[current_effect_task];
    light = task->frame < 32 ? FULL_LIGHT : RAY_FRAMES - task->frame;
    RotMatrix(&task->step, &world);
    MulMatrix0(&kakusan_way_matrix, &world, &world);
    kakusan_ray_scale.vy = task->valueD;
    kakusan_ray_scale.vx = kakusan_ray_scale.vz = 0x3000;
    ScaleMatrix(&world, &kakusan_ray_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kakusan_ray_request.animation = task->stepC == 0 ? &kakusan_ray_animation_a : &kakusan_ray_animation_b;
    kakusan_ray_request.frame = kakusan_ray_picture_lists[task->stepC][task->valueC];
    kakusan_ray_request.colour.r = kakusan_ray_request.colour.g = kakusan_ray_request.colour.b = light * 16;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusan_ray_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        pictures = task->stepC == 0 ? 20 : 12;
        task->valueC++;
        if (task->valueC == pictures) {
            task->valueC -= 4;
        }
        task->frame++;
        if (task->frame == RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kakusan 801B0958 DrawKakusanBall
 * WHAT IT DOES: Draws the ball of light.
 * HOW: One of four models by turns and a sprite with two pictures over it. Both get darker in the last of the 40 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawKakusanBall(void)
{
    MATRIX screen;
    MATRIX world;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&kakusan_ball_turn, &world);
    ScaleMatrix(&world, &kakusan_ball_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kakusan_ball_model_request.fade = kakusan_ball_light << 4;
    kakusan_ball_model_request.model = kakusan_ball_models[task->frame % 4];
    kakusan_packet_pointer = DrawEffectModel(&kakusan_ball_model_request, battle_frame->depths, 12, kakusan_packet_pointer);
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    kakusan_ball_sprite_request.colour.r = kakusan_ball_sprite_request.colour.g = kakusan_ball_sprite_request.colour.b = kakusan_ball_light << 4;
    kakusan_ball_sprite_request.frame = task->frame % 2;
    kakusan_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kakusan_ball_sprite_request, battle_frame->depths, 12, kakusan_packet_pointer);
    if (!battle_paused) {
        if (task->frame > 32) {
            kakusan_ball_light--;
        }
        task->frame++;
        if (task->frame == RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kakusan 801B0B5C DrawKakusanFlash
 * WHAT IT DOES: Draws the flash that opens the attack.
 * HOW: A sprite that lies along the way to the targets, stretched to its length, one picture for each frame. It ends after the last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawKakusanFlash(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    RotMatrix(&kakusan_flash_turn, &world);
    MulMatrix0(&kakusan_way_matrix, &world, &world);
    scale.vx = (kakusan_distance << 12) / 2000;
    scale.vy = scale.vz = 0x4000;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    kakusan_flash_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&kakusan_flash_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == kakusan_flash_animation) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kakusan 801B0CB4 RunKakusan
 * WHAT IT DOES: Runs the attack against all targets.
 * HOW: Frame 0 starts twenty rays, the flash, the ball, and the disc on the ground, which is turned to the targets. Each of the first 40 frames
 *      starts a burst at every target, 400 to 800 from its middle in a random direction. Frame 40 marks and shows the hit on every target and plays
 *      the sound. Frame 50 gives the stage its light back and is the end.
 * Entry: nothing; the running task holds the ball's place. Exit: nothing.
 */
void RunKakusan(void)
{
    MATRIX matrix;
    SVECTOR way;
    SVECTOR turn;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            for (i = 0; i < RAYS; i++) {
                started = &effect_tasks[StartEffectTask(DrawKakusanRay)];
                started->place.vx = task->place.vx;
                started->place.vy = task->place.vy;
                started->place.vz = task->place.vz;
                started->valueD = kakusan_distance * 0x1800 / 2000;
                started->step.vx = rand() % 400 - 200;
                started->step.vy = rand() % 400 + 824;
                started->step.vz = 0x400;
                started->valueC = rand() % 8;
                started->stepC = i % 2;
            }
            started = &effect_tasks[StartEffectTask(DrawKakusanFlash)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started = &effect_tasks[StartEffectTask(DrawKakusanBall)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started = &effect_tasks[StartEffectTask(DrawKakusanDisc)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->place.vx = task->place.vx;
            started->place.vy = 0;
            started->place.vz = task->place.vz;
            started->step.vx = 0x400;
            started->step.vy = ratan2(kakusan_targets_center.vx - task->place.vx, kakusan_targets_center.vz - task->place.vz);
            started->step.vz = 0;
        }
        if (task->frame < RAY_FRAMES) {
            for (i = 0; i < ACTORS; i++) {
                if (kakusan_targets >> i & 1) {
                    started = &effect_tasks[StartEffectTask(DrawKakusanSpark)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &started->place);
                    way.vx = 0;
                    way.vy = 0;
                    way.vz = rand() % 400 + 400;
                    turn.vx = rand() % 0x1000;
                    turn.vy = rand() % 0x1000;
                    turn.vz = 0;
                    RotMatrix(&turn, &matrix);
                    ApplyMatrixSV(&matrix, &way, &way);
                    started->place.vx += way.vx;
                    started->place.vy += way.vy;
                    started->place.vz += way.vz;
                    started->stepC = 1;
                }
            }
        }
        if (task->frame == RAY_FRAMES) {
            for (i = 0; i < ACTORS; i++) {
                if (kakusan_targets >> i & 1) {
                    StartHitMarkScaled(i, 58, 0x1000);
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(149, -1, 64);
        }
        task->frame++;
        if (task->frame == 50) {
            FadeStageBrightness(0, 20);
            task->state = -1;
        }
    }
}

/*
 * @routine m_kakusan 801B1190 StartKakusanTask
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the drawing memory and sends the pictures to the texture memory. One task runs the attack for all targets, from the
 *      tenth part in the attacker's list. The way from there to the middle of the targets gives the rays' direction and length. Then it plays the
 *      sound and darkens the stage.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKakusanTask(s32 targets, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;

    StartEffectTask(KakusanPacketBufferTask);
    EffectTexturesLoad(kakusan_textures, 0, 0, 0);
    kakusan_targets = targets;
    task = &effect_tasks[StartEffectTask(RunKakusan)];
    GetActorBonePosition(attacker, actor_part_numbers[attacker].parts[9], &task->place);
    GetTargetsAimCentre(targets, &kakusan_targets_center);
    way.vx = kakusan_targets_center.vx - task->place.vx;
    way.vy = kakusan_targets_center.vy - task->place.vy;
    way.vz = kakusan_targets_center.vz - task->place.vz;
    BuildDirectionMatrix(&way, &kakusan_way_matrix);
    kakusan_distance = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
    PlayBattleSoundAtActor(305, attacker, 0);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xC00, 10);
}
