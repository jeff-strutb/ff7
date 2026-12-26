/* Barret's limit break Mindblow: a ball of energy grows at the gun, and sparks burst from the target. */
#include "../m_mizu/effect_calls.h"

#define CHARGE_FRAMES 22
#define BURST_FRAMES 7
#define REST_FRAMES 15

typedef struct {
    s16 state;                  /* 00: -1 ends the task; for a spark the number of its picture */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
    s16 size;                   /* 18 */
    u8 unk1A[6];                /* 1A */
} MindblowTask;

#define MINDBLOW_TASKS ((MindblowTask *)effect_tasks)

extern MATRIX mindblow_ball_matrix;
extern ModelDrawRequest mindblow_ball_request;
extern SVECTOR mindblow_inner_ball_turn;
extern SVECTOR mindblow_outer_ball_turn;
extern VECTOR mindblow_outer_ball_scale;
extern TintedSpriteRequest mindblow_charge_spark_request;
extern TintedSpriteRequest mindblow_burst_spark_request;
extern void *mindblow_packet_pointer;

/*
 * @routine m_m_break 801B0028 DrawMindblowBall
 * WHAT IT DOES: Draws the ball of energy at the gun.
 * HOW: Two models, one in the other, that turn opposite ways; the outer one is half clear and lies a little nearer. They grow for 22 frames, then the
 *      screen goes white for one frame and the task ends.
 * Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
 */
void DrawMindblowBall(void)
{
    VECTOR scale;
    MATRIX view;
    s32 spare[6];               /* never used; the original keeps room for it */
    MindblowTask *ball;
    s32 frame;

    ball = &MINDBLOW_TASKS[current_effect_task];
    frame = ball->frame;
    if (frame < CHARGE_FRAMES) {
        scale.vx = scale.vy = scale.vz = frame * 448 / CHARGE_FRAMES + 64;
        if (!battle_paused) {
            mindblow_inner_ball_turn.vz += 0x280;
            mindblow_outer_ball_turn.vz -= 0x1C0;
        }
        RotMatrixYXZ(&mindblow_inner_ball_turn, &mindblow_ball_matrix);
        ScaleMatrix(&mindblow_ball_matrix, &scale);
        CompMatrix(&actorWeapons[ball->attacker].matrix, &mindblow_ball_matrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        mindblow_ball_request.flags = 0;
        DRAW_MODEL(&mindblow_ball_request, mindblow_packet_pointer);
        RotMatrixYXZ(&mindblow_outer_ball_turn, &mindblow_ball_matrix);
        ScaleMatrix(&mindblow_ball_matrix, &scale);
        CompMatrix(&actorWeapons[ball->attacker].matrix, &mindblow_ball_matrix, &view);
        ScaleMatrix(&view, &mindblow_outer_ball_scale);
        SetRotMatrix(&view);
        mindblow_ball_request.flags = DRAW_HALF_CLEAR;
        mindblow_packet_pointer = DrawEffectModel(&mindblow_ball_request, battle_frame->depths - 4, 12, mindblow_packet_pointer);
        if (frame == CHARGE_FRAMES - 1) {
            FadeScreenToWhite(1);
            ball->state = -1;
        }
    } else {
        ball->state = -1;
    }
    if (!battle_paused) {
        ball->frame++;
    }
}

/*
 * @routine m_m_break 801B0258 DrawMindblowChargeSpark
 * WHAT IT DOES: Draws one spark that flies into the ball and moves it on.
 * HOW: The sprite gets lighter in four frames and ends after eight, when it has reached the ball.
 * Entry: nothing; the running task holds place, step, size and picture. Exit: the packet pointer moves on.
 */
void DrawMindblowChargeSpark(void)
{
    MindblowTask *spark;
    s32 frame;

    spark = &MINDBLOW_TASKS[current_effect_task];
    frame = spark->frame;
    if (frame < 4) {
        mindblow_charge_spark_request.colour.r = mindblow_charge_spark_request.colour.g = mindblow_charge_spark_request.colour.b = frame * 128 / 4;
    } else {
        frame -= 4;
        if (frame < 4) {
            mindblow_charge_spark_request.colour.r = mindblow_charge_spark_request.colour.g = mindblow_charge_spark_request.colour.b = 128;
        } else {
            spark->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&spark->place, spark->size, 0);
    mindblow_charge_spark_request.frame = spark->state;
    DRAW_SPRITE(&mindblow_charge_spark_request, mindblow_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
    }
}

/*
 * @routine m_m_break 801B0370 DrawMindblowBurstSpark
 * WHAT IT DOES: Draws one spark that bursts from the target and moves it on.
 * HOW: The sprite gets darker over ten frames from frame 5 on. Its step gets a sixteenth shorter in each frame. It ends after 15 frames or
 *      when it goes below the ground.
 * Entry: nothing; the running task holds place, step, size and picture. Exit: the packet pointer moves on.
 */
void DrawMindblowBurstSpark(void)
{
    MindblowTask *spark;
    s32 frame;

    spark = &MINDBLOW_TASKS[current_effect_task];
    frame = spark->frame;
    if (frame < 5) {
        mindblow_burst_spark_request.colour.r = mindblow_burst_spark_request.colour.g = mindblow_burst_spark_request.colour.b = 128;
    } else {
        frame -= 5;
        if (frame < 10) {
            mindblow_burst_spark_request.colour.r = mindblow_burst_spark_request.colour.g = mindblow_burst_spark_request.colour.b = frame * -128 / 10 + 128;
        } else {
            spark->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&spark->place, spark->size, 0);
    mindblow_burst_spark_request.frame = spark->state;
    DRAW_SPRITE(&mindblow_burst_spark_request, mindblow_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
        spark->step.vx = spark->step.vx * 0xF00 >> 12;
        spark->step.vy = spark->step.vy * 0xF00 >> 12;
        spark->step.vz = spark->step.vz * 0xF00 >> 12;
        if (spark->place.vy > 0) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_m_break 801B04E8 RunMindblow
 * WHAT IT DOES: Runs Mindblow at one target.
 * HOW: Frame 0 starts the ball with its sound. Frames 0 to 13 start two sparks each at random places round the gun; they reach the ball in eight
 *      frames. In frame 22 the screen comes back from white and the target is hit, and frames 22 to 24 start 20 sparks each that burst from
 *      it to the attacker's side. The task ends 15 frames after the burst.
 * Entry: nothing; the running task holds target and attacker. Exit: nothing.
 */
void RunMindblow(void)
{
    SVECTOR turn;
    SVECTOR out;
    MATRIX matrix;
    MATRIX gun;
    VECTOR moved;
    s32 flag;
    MindblowTask *task;
    MindblowTask *piece;
    s32 frame;
    s32 i;

    task = &MINDBLOW_TASKS[current_effect_task];
    if (!battle_paused) {
        frame = task->frame;
        if (frame >= 0) {
            if (frame < CHARGE_FRAMES) {
                if (frame == 0) {
                    piece = &MINDBLOW_TASKS[StartEffectTask(DrawMindblowBall)];
                    piece->target = task->target;
                    piece->attacker = task->attacker;
                    PlayEffectSound(32, GetSoundPan(&battleModels[task->attacker].place), 40);
                }
                if (frame < 14) {
                    MakeMatrixRelative(&battle_camera_matrix, &actorWeapons[task->attacker].matrix, &gun);
                    i = 0;
                    while (1) {
                        piece = &MINDBLOW_TASKS[StartEffectTask(DrawMindblowChargeSpark)];
                        out.vx = out.vy = 0;
                        out.vz = -(rand() % 1000 + 1000);
                        turn.vx = (rand() & 0x3FF) - 0x200;
                        turn.vy = (rand() & 0x3FF) - 0x200;
                        turn.vz = 0;
                        RotMatrixYXZ(&turn, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = -180;
                        CompMatrix(&gun, &matrix, &matrix);
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTrans(&out, &moved, &flag);
                        piece->place.vx = moved.vx;
                        piece->place.vy = moved.vy;
                        piece->place.vz = moved.vz;
                        piece->step.vx = (matrix.t[0] - moved.vx) / 8;
                        piece->step.vy = (matrix.t[1] - moved.vy) / 8;
                        piece->step.vz = (matrix.t[2] - moved.vz) / 8;
                        piece->state = rand() % 3;
                        piece->size = 0x1000;
                        i++;
                        if (i >= 2) {
                            break;
                        }
                    }
                }
            } else {
                frame -= CHARGE_FRAMES;
                if (frame < BURST_FRAMES) {
                    if (frame == 0) {
                        FadeScreenFromWhite(2);
                        ShowTargetHit(task->target);
                    }
                    if (frame < 3) {
                        i = 0;
                        while (1) {
                            piece = &MINDBLOW_TASKS[StartEffectTask(DrawMindblowBurstSpark)];
                            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
                            out.vx = out.vy = 0;
                            out.vz = -300 - rand() % 500;
                            turn.vx = (rand() & 0x3FF) - 0x200;
                            turn.vy = battleModels[task->attacker].turn.vy + (rand() & 0x3FF) - 0x200;
                            turn.vz = 0;
                            RotMatrixYXZ(&turn, &matrix);
                            ApplyMatrixSV(&matrix, &out, &piece->step);
                            piece->size = rand() % 0x800 + 0x800;
                            piece->state = rand() % 3;
                            i++;
                            if (i >= 20) {
                                break;
                            }
                        }
                    }
                } else {
                    frame -= BURST_FRAMES;
                    if (frame >= REST_FRAMES) {
                        task->state = -1;
                    }
                }
            }
        }
        task->frame++;
    }
}
