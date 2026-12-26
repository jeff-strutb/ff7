/* The limit break Big Shot: a ball grows at the muzzle of the gun while sparks gather there. The hit throws fragments and sparks from the
 * target. */
#include "../m_heatbu/special_effects.h"

#define CHARGE_FRAMES 22
#define SHOT_SOUND 40
#define LOOKS 3
#define FRAGMENTS 50
#define SPARKS 30

/* The running task of a spark or a fragment. */
typedef struct {
    s16 look;                   /* 00: which of three requests draws it; -1 ends the task */
    s16 frame;                  /* 02 */
    u8 unk04[4];                /* 04 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
    s16 size;                   /* 18 */
    u8 unk1A[6];                /* 1A */
} ShotPiece;

/* How a fragment turns, one record for each task there can be. */
typedef struct {
    s16 turnX, turnY, turnZ;    /* 00 */
    s16 unk06;                  /* 06 */
    s16 spinX, spinY, spinZ;    /* 08 */
    s16 unk0E;                  /* 0E */
} FragmentSpin;

#define RUNNING_PIECE ((ShotPiece *)&effect_tasks[current_effect_task])
#define SHOT_PIECES ((ShotPiece *)effect_tasks)

extern MATRIX big_shot_ball_matrix;
extern ModelDrawRequest big_shot_ball_request;
extern SVECTOR big_shot_ball_turn;
extern SVECTOR big_shot_ball_light_turn;
extern VECTOR big_shot_ball_light_scale;
extern SpriteRectRequest big_shot_charge_spark_requests[LOOKS];
extern SpriteRectRequest big_shot_fragment_requests[LOOKS];
extern SpriteRectRequest big_shot_spark_requests[LOOKS];
extern FragmentSpin big_shot_fragment_spins[];
extern void *big_shot_packet_pointer;

/*
 * @routine m_hvshot 801B0028 DrawBigShotBall
 * WHAT IT DOES: Draws the ball that grows at the muzzle.
 * HOW: The same model is drawn twice, solid and half clear, and the two turn against each other. The ball grows for 22 frames. In the last
 *      one the screen goes white.
 * Entry: nothing; the running task has the attacker in place.vy. Exit: nothing.
 */
void DrawBigShotBall(void)
{
    ShownEffectTask *task;
    VECTOR scale;
    MATRIX seen;
    VECTOR unusedScale;
    SVECTOR unusedTurn;
    s32 time;

    task = RUNNING_TASK;
    time = task->frame;
    if (time < CHARGE_FRAMES) {
        scale.vx = scale.vy = scale.vz = time * 0xE00 / CHARGE_FRAMES + 512;
        if (!battle_paused) {
            big_shot_ball_turn.vz += 640;
            big_shot_ball_light_turn.vz -= 448;
        }
        RotMatrixYXZ(&big_shot_ball_turn, &big_shot_ball_matrix);
        ScaleMatrix(&big_shot_ball_matrix, &scale);
        CompMatrix(&actorWeapons[task->place.vy].matrix, &big_shot_ball_matrix, &seen);
        SetRotMatrix(&seen);
        SetTransMatrix(&seen);
        big_shot_ball_request.flags = 0;
        big_shot_packet_pointer = DrawEffectModel(&big_shot_ball_request, battle_frame->depths, 12, big_shot_packet_pointer);
        RotMatrixYXZ(&big_shot_ball_light_turn, &big_shot_ball_matrix);
        ScaleMatrix(&big_shot_ball_matrix, &scale);
        CompMatrix(&actorWeapons[task->place.vy].matrix, &big_shot_ball_matrix, &seen);
        ScaleMatrix(&seen, &big_shot_ball_light_scale);
        SetRotMatrix(&seen);
        big_shot_ball_request.flags = DRAW_HALF_CLEAR;
        big_shot_packet_pointer = DrawEffectModel(&big_shot_ball_request, battle_frame->depths, 12, big_shot_packet_pointer);
        if (time == CHARGE_FRAMES - 1) {
            FadeScreenToWhite(1);
            task->state = -1;
        }
    } else {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_hvshot 801B0258 DrawBigShotChargeSpark
 * WHAT IT DOES: Moves and draws one spark that flies to the muzzle.
 * HOW: The spark gets bright over four frames and lasts eight.
 * Entry: nothing; the running task is a ShotPiece. Exit: nothing.
 */
void DrawBigShotChargeSpark(void)
{
    ShotPiece *spark;
    s32 time;

    spark = RUNNING_PIECE;
    time = spark->frame;
    if (time < 4) {
        big_shot_charge_spark_requests[spark->look].colour.r = big_shot_charge_spark_requests[spark->look].colour.g = big_shot_charge_spark_requests[spark->look].colour.b = time * 128 / 4;
    } else {
        time -= 4;
        if (time < 4) {
            big_shot_charge_spark_requests[spark->look].colour.r = big_shot_charge_spark_requests[spark->look].colour.g = big_shot_charge_spark_requests[spark->look].colour.b = 128;
        } else {
            spark->look = -1;
            return;
        }
    }
    PlaceScaledBillboard(&spark->place, spark->size, 0);
    big_shot_packet_pointer = DrawEffectSprite(&big_shot_charge_spark_requests[spark->look], battle_frame->depths, 12, big_shot_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
    }
}

/*
 * @routine m_hvshot 801B03C0 DrawBigShotFragment
 * WHAT IT DOES: Moves and draws one fragment of the hit.
 * HOW: The fragment tumbles and falls faster by 10 each frame. It is solid for 14 frames, then half clear and darker for eight. It ends
 *      sooner when it reaches the ground.
 * Entry: nothing; the running task is a ShotPiece, and its record in the global table has the turn. Exit: nothing.
 */
void DrawBigShotFragment(void)
{
    ShotPiece *fragment;
    MATRIX matrix;
    VECTOR scale;
    s32 flag;
    s32 time;

    fragment = RUNNING_PIECE;
    time = fragment->frame;
    if (time < 14) {
        big_shot_fragment_requests[fragment->look].colour.r = big_shot_fragment_requests[fragment->look].colour.g = big_shot_fragment_requests[fragment->look].colour.b = 128;
        big_shot_fragment_requests[fragment->look].colour.cd = 44;
    } else {
        time -= 14;
        if (time < 8) {
            big_shot_fragment_requests[fragment->look].colour.r = big_shot_fragment_requests[fragment->look].colour.g = big_shot_fragment_requests[fragment->look].colour.b =
                time * -128 / 8 + 128;
            big_shot_fragment_requests[fragment->look].colour.cd = 46;
        } else {
            fragment->look = -1;
            return;
        }
    }
    RotMatrixYXZ((SVECTOR *)&big_shot_fragment_spins[current_effect_task], &matrix);
    scale.vx = scale.vy = scale.vz = fragment->size;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&fragment->place, (VECTOR *)matrix.t, &flag);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    big_shot_packet_pointer = DrawEffectSprite(&big_shot_fragment_requests[fragment->look], battle_frame->depths, 12, big_shot_packet_pointer);
    if (!battle_paused) {
        fragment->frame++;
        fragment->place.vx += fragment->step.vx;
        fragment->place.vy += fragment->step.vy;
        fragment->place.vz += fragment->step.vz;
        fragment->step.vy += 10;
        big_shot_fragment_spins[current_effect_task].turnX += big_shot_fragment_spins[current_effect_task].spinX;
        big_shot_fragment_spins[current_effect_task].turnY += big_shot_fragment_spins[current_effect_task].spinY;
        big_shot_fragment_spins[current_effect_task].turnZ += big_shot_fragment_spins[current_effect_task].spinZ;
        if (fragment->place.vy > 0) {
            fragment->look = -1;
        }
    }
}

/*
 * @routine m_hvshot 801B0680 DrawBigShotSpark
 * WHAT IT DOES: Moves and draws one spark of the hit.
 * HOW: The spark is bright for 14 frames and gets darker over eight. It ends sooner when it reaches the ground.
 * Entry: nothing; the running task is a ShotPiece. Exit: nothing.
 */
void DrawBigShotSpark(void)
{
    ShotPiece *spark;
    s32 time;

    spark = RUNNING_PIECE;
    time = spark->frame;
    if (time < 14) {
        big_shot_spark_requests[spark->look].colour.r = big_shot_spark_requests[spark->look].colour.g = big_shot_spark_requests[spark->look].colour.b = 128;
    } else {
        time -= 14;
        if (time < 8) {
            big_shot_spark_requests[spark->look].colour.r = big_shot_spark_requests[spark->look].colour.g = big_shot_spark_requests[spark->look].colour.b =
                time * -128 / 8 + 128;
        } else {
            spark->look = -1;
            return;
        }
    }
    PlaceScaledBillboard(&spark->place, spark->size, 0);
    big_shot_packet_pointer = DrawEffectSprite(&big_shot_spark_requests[spark->look], battle_frame->depths, 12, big_shot_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        spark->place.vx += spark->step.vx;
        spark->place.vy += spark->step.vy;
        spark->place.vz += spark->step.vz;
        if (spark->place.vy > 0) {
            spark->look = -1;
        }
    }
}

/*
 * @routine m_hvshot 801B07F8 RunBigShot
 * WHAT IT DOES: Runs Big Shot on one target frame by frame.
 * HOW: Frame 0 starts the ball with the sound. Two sparks a frame gather at the muzzle in frames 0 to 13, each from a random direction.
 *      Frame 22 brings the screen back from white, tells the battle of the hit, and throws 50 fragments and 30 sparks away from the
 *      attacker. The task ends 22 frames later.
 * Entry: nothing; the running task has the target in place.vx and the attacker in place.vy. Exit: nothing.
 */
void RunBigShot(void)
{
    ShownEffectTask *task;
    ShotPiece *piece;
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    MATRIX muzzle;
    VECTOR spot;
    s32 flag;
    s32 time;
    s32 index;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        time = task->frame;
        if (time < 0) {
        } else if (time < CHARGE_FRAMES) {
            if (time == 0) {
                piece = &SHOT_PIECES[StartEffectTask(DrawBigShotBall)];
                ((ShownEffectTask *)piece)->place.vx = task->place.vx;
                ((ShownEffectTask *)piece)->place.vy = task->place.vy;
                PlayEffectSound(32, GetSoundPan(&battleModels[task->place.vy].place), SHOT_SOUND);
            }
            if (time < 14) {
                MakeMatrixRelative(&battle_camera_matrix, &actorWeapons[task->place.vy].matrix, &muzzle);
                for (i = 0; i < 2; i++) {
                    piece = &SHOT_PIECES[StartEffectTask(DrawBigShotChargeSpark)];
                    way.vx = way.vy = 0;
                    way.vz = -(rand() % 1000 + 1000);
                    turn.vx = (rand() & 0x3FF) - 512;
                    turn.vy = (rand() & 0x3FF) - 512;
                    turn.vz = 0;
                    RotMatrixYXZ(&turn, &matrix);
                    matrix.t[0] = matrix.t[1] = matrix.t[2] = -180;
                    CompMatrix(&muzzle, &matrix, &matrix);
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTrans(&way, &spot, &flag);
                    piece->place.vx = spot.vx;
                    piece->place.vy = spot.vy;
                    piece->place.vz = spot.vz;
                    piece->step.vx = (matrix.t[0] - spot.vx) / 8;
                    piece->step.vy = (matrix.t[1] - spot.vy) / 8;
                    piece->step.vz = (matrix.t[2] - spot.vz) / 8;
                    piece->look = rand() % LOOKS;
                    piece->size = 0x1000;
                }
            }
        } else {
            time -= CHARGE_FRAMES;
            if (time < 7) {
                if (time == 0) {
                    FadeScreenFromWhite(2);
                    ShowTargetHit(task->place.vx);
                    for (i = 0; i < FRAGMENTS; i++) {
                        index = StartEffectTask(DrawBigShotFragment);
                        piece = &SHOT_PIECES[index];
                        GetActorBonePosition(task->place.vx, battleModels[task->place.vx].centerPart, &piece->place);
                        way.vx = way.vy = 0;
                        way.vz = -100 - rand() % 200;
                        turn.vx = (rand() & 0x7FF) - 0x400;
                        turn.vy = battleModels[task->place.vy].turn.vy + (rand() & 0x7FF) + 0x400;
                        turn.vz = 0;
                        RotMatrixYXZ(&turn, &matrix);
                        ApplyMatrixSV(&matrix, &way, &piece->step);
                        piece->size = rand() % 0x1800 + 0x800;
                        piece->look = rand() % LOOKS;
                        big_shot_fragment_spins[index].turnX = rand() & 0xFFF;
                        big_shot_fragment_spins[index].turnY = rand() & 0xFFF;
                        big_shot_fragment_spins[index].turnZ = rand() & 0xFFF;
                        big_shot_fragment_spins[index].spinX = rand() % 150 + 50;
                        big_shot_fragment_spins[index].spinY = rand() % 150 + 50;
                        big_shot_fragment_spins[index].spinZ = rand() % 150 + 50;
                    }
                    for (i = 0; i < SPARKS; i++) {
                        piece = &SHOT_PIECES[StartEffectTask(DrawBigShotSpark)];
                        GetActorBonePosition(task->place.vx, battleModels[task->place.vx].centerPart, &piece->place);
                        way.vx = way.vy = 0;
                        way.vz = -500 - rand() % 300;
                        turn.vx = (rand() & 0x7FF) - 0x400;
                        turn.vy = battleModels[task->place.vy].turn.vy + (rand() & 0x7FF) + 0x400;
                        turn.vz = 0;
                        RotMatrixYXZ(&turn, &matrix);
                        ApplyMatrixSV(&matrix, &way, &piece->step);
                        piece->size = rand() % 0x1800 + 0x800;
                        piece->look = rand() % LOOKS;
                    }
                }
            } else {
                time -= 7;
                if (time < 15) {
                } else {
                    task->state = -1;
                }
            }
        }
        task->frame++;
    }
}
