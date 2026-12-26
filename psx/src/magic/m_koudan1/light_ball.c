/* The attack "koudan 1": the attacker shoots a ball of light at the target, where it bursts in a flash and sparks. */
#include "../m_hado/attack_effects.h"

#define BALL_FRAMES 20
#define FLASH_FRAMES 15
#define ATTACK_FRAMES 40

extern u8 koudan1_textures[];
extern SpriteAnimation koudan1_ball_head;
extern SpriteAnimation koudan1_ball_swinging;
extern SpriteAnimation koudan1_ball_second_core;
extern SpriteAnimation koudan1_ball_second_shell;
extern SpriteAnimation koudan1_ball_tail_first;
extern SpriteAnimation koudan1_ball_tail_second;
extern SpriteAnimation koudan1_ball_tail_third;
extern SpriteAnimation koudan1_ball_tail_fourth;
extern SpriteAnimation koudan1_ball_tail_fifth;
extern SpriteAnimation koudan1_ball_tail_sixth;
extern SpriteAnimation koudan1_ball_tail_seventh;
extern SpriteAnimation koudan1_ball_tail_eighth;
extern SpriteAnimation koudan1_ball_tail_ninth;
extern SpriteAnimation koudan1_ball_tail_unused;
extern SpriteFrameRequest koudan1_spark_request;
extern LongAnimation *koudan1_spark_animations[3];
extern SpriteFrameRequest koudan1_ball_request;
extern ModelDrawRequest koudan1_flash_request;
extern SVECTOR koudan1_flash_turn;
extern void *koudan1_packet_pointer;
extern s16 koudan1_running_targets;

extern void Koudan1PacketBufferTask(void);

/* One sprite of the ball: what it looks like, then its size. */
#define DRAW_PART(look, size) \
    koudan1_ball_request.animation = &look; \
    PlaceScaledBillboard(&point, size, 0); \
    koudan1_packet_pointer = DrawEffectSpriteFrame(&koudan1_ball_request, battle_frame->depths, 12, koudan1_packet_pointer)

/*
 * @routine m_koudan1 801B00BC DrawKoudan1Spark
 * WHAT IT DOES: Draws one spark at the target.
 * HOW: A sprite that faces the camera, played once from its first picture to its last.
 * Entry: nothing; the running task has the place and, in stepD, which of three sprites it is. Exit: the effect's packet pointer moves on.
 */
void DrawKoudan1Spark(void)
{
    MovingEffectTask *spark;

    spark = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&spark->place, 0x2000, 0);
    koudan1_spark_request.frame = spark->frame;
    koudan1_spark_request.animation = (SpriteAnimation *)koudan1_spark_animations[spark->stepD];
    koudan1_packet_pointer = DrawEffectSpriteFrame(&koudan1_spark_request, battle_frame->depths, 12, koudan1_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame >= koudan1_spark_animations[spark->stepD]->frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_koudan1 801B01B0 DrawKoudan1Ball
 * WHAT IT DOES: Draws the ball of light with its tail and moves it on.
 * HOW: Eleven sprites, each with an animation of its own. Number i stands at (6 - i) sixths of the way from the origin of the battle to the ball's
 *      place, so the last ones lie on the other side of the origin. The second has two more sprites with it, and its own one changes its size
 *      from frame to frame. There is code for a twelfth, but the loop ends before it. The ball ends after 20 frames.
 * Entry: nothing; the running task has the place and the step. Exit: the effect's packet pointer moves on.
 */
void DrawKoudan1Ball(void)
{
    SVECTOR point;
    MovingEffectTask *ball;
    s16 i;

    ball = &effect_tasks[current_effect_task];
    for (i = 0; i < 11; i++) {
        point.vx = ball->place.vx * (6 - i) / 6;
        point.vy = ball->place.vy * (6 - i) / 6;
        point.vz = ball->place.vz * (6 - i) / 6;
        switch (i) {
        case 0:
            DRAW_PART(koudan1_ball_head, 0x1000);
            break;
        case 1:
            DRAW_PART(koudan1_ball_swinging, (rsin(ball->frame * 0x400) * 0x800 >> 12) + 0x2000);
            DRAW_PART(koudan1_ball_second_core, 0x1000);
            DRAW_PART(koudan1_ball_second_shell, 0x1000);
            break;
        case 2:
            DRAW_PART(koudan1_ball_tail_first, 0x1000);
            break;
        case 3:
            DRAW_PART(koudan1_ball_tail_second, 0x1000);
            break;
        case 4:
            DRAW_PART(koudan1_ball_tail_third, 0x1000);
            break;
        case 5:
            DRAW_PART(koudan1_ball_tail_fourth, 0x1000);
            break;
        case 6:
            DRAW_PART(koudan1_ball_tail_fifth, 0x1000);
            break;
        case 7:
            DRAW_PART(koudan1_ball_tail_sixth, 0x1000);
            break;
        case 8:
            DRAW_PART(koudan1_ball_tail_seventh, 0x1000);
            break;
        case 9:
            DRAW_PART(koudan1_ball_tail_eighth, 0x1000);
            break;
        case 10:
            DRAW_PART(koudan1_ball_tail_ninth, 0x1000);
            break;
        case 11:
            DRAW_PART(koudan1_ball_tail_unused, 0x1000);
            break;
        }
    }
    if (!battle_paused) {
        ball->place.vx += ball->step.vx;
        ball->place.vy += ball->step.vy;
        ball->place.vz += ball->step.vz;
        ball->frame++;
        if (ball->frame == BALL_FRAMES) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_koudan1 801B052C DrawKoudan1Flash
 * WHAT IT DOES: Draws the flash where the ball bursts.
 * HOW: The model always faces the camera: its place goes through the camera's matrix, and only its size and a fixed turn are left of the matrix
 *      it is drawn with. It grows and goes to black, and ends after 15 frames.
 * Entry: nothing; the running task has the place. Exit: the effect's packet pointer moves on.
 */
void DrawKoudan1Flash(void)
{
    MATRIX size;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *flash;
    s16 i;

    flash = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&flash->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = flash->frame * 800 + 0x1000;
    RotMatrixYXZ(&koudan1_flash_turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    SetFarColor(0, 0, 0);
    koudan1_flash_request.fade = flash->frame * 256;
    koudan1_packet_pointer = DrawEffectModel(&koudan1_flash_request, battle_frame->depths, 12, koudan1_packet_pointer);
    if (!battle_paused) {
        flash->frame++;
        if (flash->frame == FLASH_FRAMES) {
            flash->state = -1;
        }
    }
}

/*
 * @routine m_koudan1 801B06A4 RunKoudan1
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Frame 0 starts the ball, which reaches the target in 20 frames. Frame 20 shows the hit and starts the flash with its sound. The frames 19 to
 *      27 start three sparks each, one of each kind, up to 800 away from the target's middle on every axis. Frame 40 is the end, and the last
 *      target's end lets the stage get light again.
 * Entry: nothing; the running task has the start in place, the target's middle in step and the target's number. Exit: nothing.
 */
void RunKoudan1(void)
{
    SVECTOR unusedTurn;         /* never used; the original keeps room for these four */
    SVECTOR unusedPlace;
    SVECTOR unusedWay;
    MATRIX unusedMatrix;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            started = &effect_tasks[StartEffectTask(DrawKoudan1Ball)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / BALL_FRAMES;
            started->step.vy = (task->step.vy - task->place.vy) / BALL_FRAMES;
            started->step.vz = (task->step.vz - task->place.vz) / BALL_FRAMES;
        }
        if (task->frame == 20) {
            ShowTargetHit(task->target);
            started = &effect_tasks[StartEffectTask(DrawKoudan1Flash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            PlayBattleSoundAtActor(393, task->target, 64);
        }
        if (task->frame > 18 && task->frame < 28) {
            for (i = 0; i < 3; i++) {
                started = &effect_tasks[StartEffectTask(DrawKoudan1Spark)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
                started->place.vx += rand() % 1600 - 800;
                started->place.vy += rand() % 1600 - 800;
                started->place.vz += rand() % 1600 - 800;
                started->stepD = i;
            }
        }
        task->frame++;
        if (task->frame == ATTACK_FRAMES) {
            if (--koudan1_running_targets == 0) {
                FadeStageBrightness(0, 10);
            }
            task->state = -1;
        }
    }
}

/*
 * @routine m_koudan1 801B09F0 StartKoudan1OnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The ball leaves from the attacker's part for attacks and goes to the target's middle. The target is counted, so that the last one can
 *      give the stage its light back.
 * Entry: the target's number, the attacker's number. Exit: the count is one higher.
 */
void StartKoudan1OnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunKoudan1)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    koudan1_running_targets++;
}

/*
 * @routine m_koudan1 801B0AC4 StartKoudan1Targets
 * WHAT IT DOES: Starts the attack with the ball of light.
 * HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the attack on each target, 4 frames apart, plays
 *      the sound and fades the stage three quarters of the way to black.
 * Entry: the targets as bits, the attacker's number. Exit: the count of running targets is 0.
 */
void StartKoudan1Targets(s32 targets, s32 attacker)
{
    StartEffectTask(Koudan1PacketBufferTask);
    EffectTexturesLoad(koudan1_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKoudan1OnTarget);
    PlayBattleSoundAtActor(392, attacker, 64);
    koudan1_running_targets = 0;
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xC00, 10);
}
