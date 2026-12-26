/* Resist: sparks leave the target in all directions and bend towards the sky. */
#include "../m_raise/spell_calls.h"

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR turn;               /* 10 */
    s16 speed;                  /* 18: with 4 bits of fraction */
    s16 size;                   /* 1A */
    s16 spin;                   /* 1C */
    s16 unk1E;                  /* 1E */
} ResistTask;

/* Working memory in the fast RAM. */
#define SPARK_WAY ((SVECTOR *)0x1F800000)
#define SPARK_MATRIX ((MATRIX *)0x1F800008)

extern u8 resist_textures[];
extern SVECTOR resist_spark_turn;
extern s32 resist_sparks_a_frame;
extern s32 resist_target_count;

extern void ResistPacketBufferTask(void);

/*
 * @routine m_resist 801B0010 DrawResistSpark
 * WHAT IT DOES: Draws one spark and moves it on.
 * HOW: A round light that fades in frames 13 to 16 and then ends. It flies where its turn points; it loses three sixteenths of its speed each frame,
 *      and its turn comes as much nearer to straight up.
 * Entry: nothing; the running task holds place, turn, speed, size and spin. Exit: the battle's packet pointer moves on.
 */
void DrawResistSpark(void)
{
    SpriteRectRequest request = { -128, -128, 0, 0, 255, 255, { 128, 128, 128, 0x2E }, 172, 0x3FF0 };
    ResistTask *spark;
    SVECTOR *way;
    MATRIX *matrix;
    s32 frame;

    matrix = SPARK_MATRIX;
    spark = (ResistTask *)&effect_tasks[current_effect_task];
    way = SPARK_WAY;
    frame = spark->frame;
    if (frame < 13) {
        request.colour.r = request.colour.g = request.colour.b = 128;
    } else {
        frame -= 13;
        if (frame < 4) {
            request.colour.r = request.colour.g = request.colour.b = frame * -128 / 4 + 128;
        } else {
            spark->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&spark->place, spark->size, 0);
    DRAW_SPRITE_RECT(&request, battle_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        way->vx = spark->speed;
        way->vy = 0;
        way->vz = 0;
        RotMatrixYXZ(&spark->turn, matrix);
        ApplyMatrixSV(matrix, way, way);
        spark->place.vx += way->vx >> 4;
        spark->place.vy += way->vy >> 4;
        spark->place.vz += way->vz >> 4;
        spark->speed -= spark->speed * 3 >> 4;
        spark->turn.vz += (-0x400 - spark->turn.vz) * 3 >> 4;
        spark->turn.vx += spark->spin;
    }
}

/*
 * @routine m_resist 801B0218 RunResist
 * WHAT IT DOES: Runs Resist at one target.
 * HOW: In the first 10 frames a few sparks start in every frame, spread evenly round the target from a random angle on, each with a size, a speed and
 *      a spin of its own. In frame 10 the target is treated as hit and the task ends.
 * Entry: nothing; the running task holds the place and the target. Exit: the turn of the next spark in a global.
 */
void RunResist(void)
{
    ResistTask *task;
    ResistTask *spark;
    s32 i;

    task = (ResistTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 10) {
            resist_spark_turn.vy = rand() & 0xFFF;
            for (i = 0; i < resist_sparks_a_frame; i++) {
                spark = (ResistTask *)&effect_tasks[StartEffectTask(DrawResistSpark)];
                spark->place = task->place;
                spark->size = rand() % 768 + 256;
                spark->turn = resist_spark_turn;
                spark->speed = (rand() % 400 + 100) * 16;
                spark->spin = rand() % 100 - 50;
                resist_spark_turn.vy += 0x1000 / resist_sparks_a_frame;
            }
        } else {
            ShowTargetHit(task->target);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_resist 801B044C StartResistOnTarget
 * WHAT IT DOES: Starts Resist at one target.
 * HOW: Starts the task that runs it, on the ground under the target's middle. With 4 targets or more each plays the sound for itself.
 * Entry: target. Exit: nothing.
 */
void StartResistOnTarget(s32 target)
{
    ResistTask *task;

    task = (ResistTask *)&effect_tasks[StartEffectTask(RunResist)];
    task->target = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->place.vy = 0;
    if (resist_target_count > 3) {
        PlayEffectSound(32, GetSoundPan(&task->place), 128);
    }
}

/*
 * @routine m_resist 801B0564 StartResistEffect
 * WHAT IT DOES: Starts Resist at all targets.
 * HOW: Loads the textures and starts the task that changes the packet buffer. One target gets 6 sparks a frame, more get 3 each. Up to 3 targets are
 *      treated at once and share one sound; with more there is a pause of 10 frames between two.
 * Entry: targets, caster. Exit: the number of targets and of sparks in globals.
 */
void StartResistEffect(s32 targets, s32 caster)
{
    EffectTexturesLoad(resist_textures, 0, 0, 0);
    StartEffectTask(ResistPacketBufferTask);
    resist_target_count = CountTargets(targets);
    resist_sparks_a_frame = resist_target_count == 1 ? 6 : 3;
    ForEachTarget(targets, caster, resist_target_count <= 3 ? 0 : 10, StartResistOnTarget);
    if (resist_target_count <= 3) {
        PlayEffectSound(32, GetTargetsSoundPan(targets), 128);
    }
}
