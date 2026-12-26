/* The attack Sound Wave: rings go from the attacker to the target, and there sparks fly out in a circle. */
#include "../effect_more.h"

/* An animation whose length is read as a whole word. */
typedef struct {
    u8 unk00[4];
    s32 frames;                 /* 04 */
} SpriteSequence;

#define RING_FRAMES 20                  /* a ring takes so long for its way */
#define FIRST_SPARK 16
#define WAVE_PART(actor) (battleModels[actor].unk02C[7])

extern SpriteSequence sound_wave_spark_animation;
extern SpriteFrameRequest sound_wave_spark_request;
extern ModelDrawRequest sound_wave_ring_request;
extern SVECTOR sound_wave_ring_turn;
extern void *sound_wave_packets;

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *m);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)(s32 target, s32 attacker));

extern void SoundWavePacketBufferTask(void);

/*
 * @routine m_onpa 801B0080 DrawSoundWaveSpark
 * WHAT IT DOES: Draws one spark that flies away from the target until its animation ends.
 * HOW: A sprite that faces the camera and moves up and to the side.
 * Entry: nothing; the running task has the place and the step and counts the frames. Exit: the effect's packet pointer moves on.
 */
void DrawSoundWaveSpark(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    sound_wave_spark_request.frame = task->frame;
    sound_wave_packets = DrawEffectSpriteFrame(&sound_wave_spark_request, battle_frame->depths, 12, sound_wave_packets);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->frame++;
        if (task->frame == sound_wave_spark_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_onpa 801B0158 DrawSoundWaveRing
 * WHAT IT DOES: Draws one ring of sound on its way to the target, for 20 frames.
 * HOW: The ring's model is turned into the direction it goes and gets larger in every frame.
 * Entry: nothing; the running task has the place, the step and the size in valueC, and counts the frames. Exit: the effect's packet pointer moves
 *        on.
 */
void DrawSoundWaveRing(void)
{
    MATRIX matrix;
    MATRIX view;
    MATRIX direction;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&task->step, &direction);
    RotMatrixYXZ(&sound_wave_ring_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    sound_wave_packets = DrawEffectModel(&sound_wave_ring_request, battle_frame->depths, 12, sound_wave_packets);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->valueC += 400;
        task->frame++;
        if (task->frame == RING_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_onpa 801B02D0 RunSoundWaveEffect
 * WHAT IT DOES: The timetable of the attack on one target.
 * HOW: A ring starts in each of the first ten frames. From frame 16 on a spark starts in each frame, one eighth of a turn further round the
 *      target. The battle hears of the hit at the end.
 * Entry: nothing; the running task has the attacker's place, the target's place in step and the target in valueD. Exit: the tasks it starts.
 */
void RunSoundWaveEffect(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 10) {
            made = &effect_tasks[StartEffectTask(DrawSoundWaveRing)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->step.vx = (task->step.vx - task->place.vx) / RING_FRAMES;
            made->step.vy = (task->step.vy - task->place.vy) / RING_FRAMES;
            made->step.vz = (task->step.vz - task->place.vz) / RING_FRAMES;
            made->valueC = 0x800;
        }
        if (task->frame >= FIRST_SPARK && task->frame <= 24) {
            made = &effect_tasks[StartEffectTask(DrawSoundWaveSpark)];
            made->step.vx = rcos((task->frame - FIRST_SPARK) * 0x200 - 0x400) * 60 >> 12;
            made->step.vy = rsin((task->frame - FIRST_SPARK) * 0x200 - 0x400) * 60 >> 12;
            made->place.vx = task->step.vx + made->step.vx * 10;
            made->place.vy = task->step.vy + made->step.vy * 10;
            made->place.vz = task->step.vz;
        }
        task->frame++;
        if (task->frame == 24) {
            ShowTargetHit(task->valueD);
            task->state = -1;
        }
    }
}

/*
 * @routine m_onpa 801B04DC StartSoundWaveOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The task gets the part of the attacker that the wave comes from and the middle of the target.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartSoundWaveOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    SVECTOR unused;

    task = &effect_tasks[StartEffectTask(RunSoundWaveEffect)];
    GetActorBonePosition(attacker, WAVE_PART(attacker), &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->valueD = target;
}

/*
 * @routine m_onpa 801B059C StartSoundWaveOnTargets
 * WHAT IT DOES: Starts the attack Sound Wave on all its targets.
 * HOW: The targets follow each other by four frames.
 * Entry: the targets as a set of bits, the attacker. Exit: nothing.
 */
void StartSoundWaveOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(SoundWavePacketBufferTask);
    ForEachTarget(targets, attacker, 4, StartSoundWaveOnTarget);
    PlayBattleSoundAtActor(280, attacker, 64);
}
