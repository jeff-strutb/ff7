/* What shows at a target when a blow of Omnislash lands: the cut, the streaks that fly out, the wave, the sparks and the ring on the ground. */
#include "omnislash.h"

extern s32 omnislash_spark_frame_count;                  /* how many pictures the animation of the sparks has */
extern ModelDrawRequest omnislash_cut_request;
extern ModelDrawRequest omnislash_last_cut_request;
extern ModelDrawRequest omnislash_streak_request;
extern VECTOR omnislash_streak_scale;
extern ModelDrawRequest omnislash_wave_request;
extern SpriteFrameRequest omnislash_spark_request;
extern ModelDrawRequest omnislash_target_ring_request;
extern SVECTOR omnislash_target_ring_turn;
extern VECTOR omnislash_target_ring_scale;

/*
 * @routine m_bushin2 801B0144 DrawOmnislashCut
 * WHAT IT DOES: Draws the cut of one of the first fourteen blows of Omnislash.
 * HOW: The model is turned as the blow was given. Its size comes nearer to the full one by a part of the rest each frame, and it fades to black in
 *      10 frames.
 * Entry: nothing; the running task has the full size, the part of it in hundredths, and the part of the rest. Exit: the packet pointer.
 */
void DrawOmnislashCut(void)
{
    MovingEffectTask *cut;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;

    cut = RUNNING_PART;
    RotMatrix(&cut->step, &matrix);
    scale.vx = scale.vy = scale.vz = cut->valueD * cut->stepD / 100;
    ScaleMatrix(&matrix, &scale);
    SET_PART_MATRIX(matrix, view, cut->place);
    SetFarColor(0, 0, 0);
    omnislash_cut_request.fade = cut->frame * 409;
    DRAW_MODEL(&omnislash_cut_request, omnislash_packet_pointer);
    if (!battle_paused) {
        cut->stepD += (100 - cut->stepD) / cut->valueC;
        cut->frame++;
        if (cut->frame == 10) {
            cut->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B02F0 DrawOmnislashLastCut
 * WHAT IT DOES: Draws one of the four crossed cuts of the last blow of Omnislash.
 * HOW: As the other cuts, but with a model of its own; the size runs to the full one in hundred-and-fiftieths and it fades to black in 15 frames.
 * Entry: nothing; the running task has the full size, the part of it, and the part of the rest. Exit: the battle's packet pointer.
 */
void DrawOmnislashLastCut(void)
{
    MovingEffectTask *cut;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;

    cut = RUNNING_PART;
    RotMatrix(&cut->step, &matrix);
    scale.vx = scale.vy = scale.vz = cut->valueD * cut->stepD / 150;
    ScaleMatrix(&matrix, &scale);
    SET_PART_MATRIX(matrix, view, cut->place);
    SetFarColor(0, 0, 0);
    omnislash_last_cut_request.fade = cut->frame * 273;
    DRAW_MODEL(&omnislash_last_cut_request, battle_packet_pointer);
    if (!battle_paused) {
        cut->stepD += (150 - cut->stepD) / cut->valueC;
        cut->frame++;
        if (cut->frame == 15) {
            cut->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B0494 DrawOmnislashStreak
 * WHAT IT DOES: Draws one streak of light that flies out from a blow, and moves it on.
 * HOW: The model points along its flight. Its length grows and shrinks again with half a sine wave over 10 frames, then the task ends.
 * Entry: nothing; the running task has the greatest length. Exit: the packet pointer.
 */
void DrawOmnislashStreak(void)
{
    MovingEffectTask *streak;
    MATRIX matrix;
    MATRIX view;

    streak = RUNNING_PART;
    BuildDirectionMatrix(&streak->step, &matrix);
    omnislash_streak_scale.vz = rsin(streak->frame * 204) * streak->valueD >> 12;
    ScaleMatrix(&matrix, &omnislash_streak_scale);
    SET_PART_MATRIX(matrix, view, streak->place);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&omnislash_streak_request, omnislash_packet_pointer);
    if (!battle_paused) {
        streak->place.vx += streak->step.vx;
        streak->place.vy += streak->step.vy;
        streak->place.vz += streak->step.vz;
        streak->frame++;
        if (streak->frame == 10) {
            streak->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B0F3C DrawOmnislashWave
 * WHAT IT DOES: Draws the wave that spreads from the target from the sixth blow on.
 * HOW: The model faces the camera. It grows by 0x2000 in each of the first 2 frames, then fades to black; the task ends after 8 frames.
 * Entry: nothing; the running task has the size and how far it is faded. Exit: the packet pointer.
 */
void DrawOmnislashWave(void)
{
    MATRIX unused[2];
    MovingEffectTask *wave;

    wave = RUNNING_PART;
    PlaceScaledBillboard(&wave->place, wave->valueD, 0);
    SetFarColor(0, 0, 0);
    omnislash_wave_request.fade = wave->stepD;
    DRAW_MODEL(&omnislash_wave_request, omnislash_packet_pointer);
    if (!battle_paused) {
        if (wave->frame < 2) {
            wave->valueD += 0x2000;
        }
        if (wave->frame >= 2) {
            wave->stepD += 680;
        }
        wave->frame++;
        if (wave->frame == 8) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B12E4 DrawOmnislashSpark
 * WHAT IT DOES: Draws one spark on a target until its animation ends.
 * HOW: A sprite that faces the camera and does not move.
 * Entry: nothing; the running task has the place and the size and counts the frames. Exit: the battle's packet pointer.
 */
void DrawOmnislashSpark(void)
{
    MovingEffectTask *spark;

    spark = RUNNING_PART;
    PlaceScaledBillboard(&spark->place, spark->valueD, 0);
    omnislash_spark_request.frame = spark->frame;
    DRAW_SPRITE(&omnislash_spark_request, battle_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame == omnislash_spark_frame_count) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B139C StartOmnislashSparks
 * WHAT IT DOES: Starts one spark per frame on a target for a number of frames.
 * HOW: The spark stands within the radius of the body along each axis, round the middle of the body.
 * Entry: nothing; the running task has the target, the number of frames and the size of the sparks. Exit: nothing.
 */
void StartOmnislashSparks(void)
{
    MovingEffectTask *task;
    MovingEffectTask *spark;
    s16 radius;

    task = RUNNING_PART;
    if (!battle_paused) {
        spark = START_PART(DrawOmnislashSpark);
        PUT_ON_ACTOR(spark, task->target);
        radius = battleModels[task->target].bodyRadius;
        spark->place.vx += rand() % radius * 2 - radius;
        spark->place.vy += rand() % radius * 2 - radius;
        spark->place.vz += rand() % radius * 2 - radius;
        spark->valueD = task->valueD;
        task->frame++;
        if (task->frame == task->valueC) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_bushin2 801B1BD0 DrawOmnislashTargetRing
 * WHAT IT DOES: Draws the ring on the ground below a target that was hit.
 * HOW: It turns by 128 a frame, widens with a quarter of a sine wave and fades to black in 16 frames.
 * Entry: nothing; the running task has the place and the full size. Exit: the packet pointer.
 */
void DrawOmnislashTargetRing(void)
{
    MovingEffectTask *ring;
    MATRIX matrix;
    MATRIX view;

    ring = RUNNING_PART;
    omnislash_target_ring_turn.vy = ring->frame * 128;
    RotMatrix(&omnislash_target_ring_turn, &matrix);
    omnislash_target_ring_scale.vx = omnislash_target_ring_scale.vz = rsin(ring->frame * 64) * ring->valueD >> 12;
    ScaleMatrix(&matrix, &omnislash_target_ring_scale);
    SET_PART_MATRIX(matrix, view, ring->place);
    SetFarColor(0, 0, 0);
    omnislash_target_ring_request.fade = ring->frame * 256;
    DRAW_MODEL(&omnislash_target_ring_request, omnislash_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 16) {
            ring->state = -1;
        }
    }
}
