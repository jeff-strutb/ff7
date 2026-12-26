/* The attack "koudan 2": the attacker shoots three balls of light at the target, which burst there in a flash, sparks and pieces that fly off. */
#include "../m_hado/attack_effects.h"

#define BALL_FRAMES 15
#define PIECE_FRAMES 16
#define ATTACK_FRAMES 50

extern u8 koudan2_textures[];
extern SpriteAnimation koudan2_ball_head;
extern SpriteAnimation koudan2_ball_swinging;
extern SpriteAnimation koudan2_ball_second_core;
extern SpriteAnimation koudan2_ball_second_shell;
extern SpriteAnimation koudan2_ball_tail_first;
extern SpriteAnimation koudan2_ball_tail_second;
extern SpriteAnimation koudan2_ball_tail_third;
extern SpriteAnimation koudan2_ball_tail_fourth;
extern SpriteAnimation koudan2_ball_tail_fifth;
extern SpriteAnimation koudan2_ball_tail_sixth;
extern SpriteAnimation koudan2_ball_tail_seventh;
extern SpriteAnimation koudan2_ball_tail_eighth;
extern SpriteAnimation koudan2_ball_tail_ninth;
extern SpriteAnimation koudan2_ball_tail_unused;
extern TintedSpriteRequest koudan2_piece_request;
extern SpriteFrameRequest koudan2_spark_request;
extern LongAnimation *koudan2_spark_animations[3];
extern SpriteFrameRequest koudan2_ball_request;
extern void *koudan2_packet_pointer;

extern void Koudan2PacketBufferTask(void);
extern void DrawKoudan2Flash(void);
extern void StartKoudan2OnTarget(s32 target, s32 attacker);

/* One sprite of the ball: what it looks like, then its size. */
#define DRAW_PART(look, size) \
    koudan2_ball_request.animation = &look; \
    PlaceScaledBillboard(&point, size, 0); \
    koudan2_packet_pointer = DrawEffectSpriteFrame(&koudan2_ball_request, battle_frame->depths, 12, koudan2_packet_pointer)

/*
 * @routine m_koudan2 801B00BC DrawKoudan2Piece
 * WHAT IT DOES: Draws one piece that flies off and moves it.
 * HOW: A sprite that faces the camera, always the same picture of its animation. It gets larger all the time, and its light comes and goes once in
 *      its 16 frames.
 * Entry: nothing; the running task has the place, the step, the size in valueD and the picture in stepD. Exit: the effect's packet pointer moves
 *      on.
 */
void DrawKoudan2Piece(void)
{
    MovingEffectTask *piece;

    piece = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&piece->place, piece->valueD, 0);
    koudan2_piece_request.frame = piece->stepD;
    koudan2_piece_request.colour.r = koudan2_piece_request.colour.g = koudan2_piece_request.colour.b = rsin(piece->frame * 128) * 80 >> 12;
    koudan2_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&koudan2_piece_request, battle_frame->depths, 12, koudan2_packet_pointer);
    if (!battle_paused) {
        piece->valueD += 0x180;
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        piece->frame++;
        if (piece->frame == PIECE_FRAMES) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_koudan2 801B01E4 DrawKoudan2Spark
 * WHAT IT DOES: Draws one spark at the target and moves it.
 * HOW: A sprite that faces the camera, played once from its first picture to its last.
 * Entry: nothing; the running task has the place, the step and, in stepD, which of three sprites it is. Exit: the effect's packet pointer moves
 *      on.
 */
void DrawKoudan2Spark(void)
{
    MovingEffectTask *spark;

    spark = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&spark->place, 0x2000, 0);
    koudan2_spark_request.frame = spark->frame;
    koudan2_spark_request.animation = (SpriteAnimation *)koudan2_spark_animations[spark->stepD];
    koudan2_packet_pointer = DrawEffectSpriteFrame(&koudan2_spark_request, battle_frame->depths, 12, koudan2_packet_pointer);
    if (!battle_paused) {
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
        spark->frame++;
        if (spark->frame >= koudan2_spark_animations[spark->stepD]->frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_koudan2 801B0308 DrawKoudan2Ball
 * WHAT IT DOES: Draws one ball of light with its tail and moves it on.
 * HOW: Eleven sprites, each with an animation of its own. Number i stands at (6 - i) sixths of the way from the origin of the battle to the ball's
 *      place, so the last ones lie on the other side of the origin. The second has two more sprites with it, and its own one changes its size
 *      from frame to frame. There is code for a twelfth, but the loop ends before it. The ball ends after 15 frames.
 * Entry: nothing; the running task has the place and the step. Exit: the effect's packet pointer moves on.
 */
void DrawKoudan2Ball(void)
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
            DRAW_PART(koudan2_ball_head, 0x1000);
            break;
        case 1:
            DRAW_PART(koudan2_ball_swinging, (rsin(ball->frame * 0x400) * 0x800 >> 12) + 0x2000);
            DRAW_PART(koudan2_ball_second_core, 0x1000);
            DRAW_PART(koudan2_ball_second_shell, 0x1000);
            break;
        case 2:
            DRAW_PART(koudan2_ball_tail_first, 0x1000);
            break;
        case 3:
            DRAW_PART(koudan2_ball_tail_second, 0x1000);
            break;
        case 4:
            DRAW_PART(koudan2_ball_tail_third, 0x1000);
            break;
        case 5:
            DRAW_PART(koudan2_ball_tail_fourth, 0x1000);
            break;
        case 6:
            DRAW_PART(koudan2_ball_tail_fifth, 0x1000);
            break;
        case 7:
            DRAW_PART(koudan2_ball_tail_sixth, 0x1000);
            break;
        case 8:
            DRAW_PART(koudan2_ball_tail_seventh, 0x1000);
            break;
        case 9:
            DRAW_PART(koudan2_ball_tail_eighth, 0x1000);
            break;
        case 10:
            DRAW_PART(koudan2_ball_tail_ninth, 0x1000);
            break;
        case 11:
            DRAW_PART(koudan2_ball_tail_unused, 0x1000);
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
 * @routine m_koudan2 801B07FC RunKoudan2
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Frame 0 starts to fade the stage to black. The frames 0, 3 and 6 start a ball each, which reaches the target in 15 frames. Frame 20 shows the
 *      hit, frame 25 starts the flash with its sound. The frames 19 to 37 start three sparks each and the frames 19 to 27 three pieces each, up to
 *      800 away from the target's middle on every axis; a spark flies off with 120 a frame and a piece with 60, in any direction. Frame 40 starts to
 *      light the stage again, and frame 50 is the end.
 * Entry: nothing; the running task has the start in place, the target's middle in step and the target's number. Exit: nothing.
 */
void RunKoudan2(void)
{
    SVECTOR turn;
    SVECTOR unusedPlace;        /* never used; the original keeps room for it */
    SVECTOR way;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            FadeStageBrightness(0x1000, 10);
        }
        if (task->frame < 9 && task->frame % 3 == 0) {
            started = &effect_tasks[StartEffectTask(DrawKoudan2Ball)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / BALL_FRAMES;
            started->step.vy = (task->step.vy - task->place.vy) / BALL_FRAMES;
            started->step.vz = (task->step.vz - task->place.vz) / BALL_FRAMES;
        }
        if (task->frame == 20) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 25) {
            started = &effect_tasks[StartEffectTask(DrawKoudan2Flash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            PlayBattleSoundAtActor(393, task->target, 64);
        }
        if (task->frame > 18 && task->frame < 38) {
            for (i = 0; i < 3; i++) {
                started = &effect_tasks[StartEffectTask(DrawKoudan2Spark)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
                started->place.vx += rand() % 1600 - 800;
                started->place.vy += rand() % 1600 - 800;
                started->place.vz += rand() % 1600 - 800;
                started->stepD = rand() % 3;
                angle = rand() % 0x1000;
                way.vx = rcos(angle) * 120 >> 12;
                way.vy = rsin(angle) * 120 >> 12;
                way.vz = 0;
                turn.vx = turn.vz = 0;
                turn.vy = rand() % 0x1000;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&way, &started->step, &flag);
            }
        }
        if (task->frame > 18 && task->frame < 28) {
            for (i = 0; i < 3; i++) {
                started = &effect_tasks[StartEffectTask(DrawKoudan2Piece)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
                started->place.vx += rand() % 1600 - 800;
                started->place.vy += rand() % 1600 - 800;
                started->place.vz += rand() % 1600 - 800;
                started->stepD = rand() % 7;
                started->valueD = rand() % 3 * 0x800 + 0x1000;
                angle = rand() % 0x1000;
                way.vx = rcos(angle) * 60 >> 12;
                way.vy = rsin(angle) * 60 >> 12;
                way.vz = 0;
                turn.vx = turn.vz = 0;
                turn.vy = rand() % 0x1000;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&way, &started->step, &flag);
            }
        }
        if (task->frame == 40) {
            FadeStageBrightness(0, 10);
        }
        task->frame++;
        if (task->frame == ATTACK_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_koudan2 801B0F30 StartKoudan2OnTarget
 * WHAT IT DOES: Starts the balls of light at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKoudan2OnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunKoudan2)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_koudan2 801B0FF0 StartKoudan2Targets
 * WHAT IT DOES: Starts the attack with the three balls of light.
 * HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the attack on each target, 4 frames apart, and
 *      plays the sound.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKoudan2Targets(s32 targets, s32 attacker)
{
    StartEffectTask(Koudan2PacketBufferTask);
    EffectTexturesLoad(koudan2_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKoudan2OnTarget);
    PlayBattleSoundAtActor(392, attacker, 64);
}
