/* The spell Esuna: sparks that fly out from the target and turn upwards. */
#include "../m_faiga/fire_and_ice.h"

/* A spark, or what sends sparks out from a target. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR turn;               /* 10: the way it flies */
    s16 speed;                  /* 18: in sixteenths */
    s16 size;                   /* 1A */
    s16 turnStep;               /* 1C: added to turn.vx in each frame */
    s16 unk1E;                  /* 1E */
} EsunaTask;

extern u8 esuna_textures[];
extern SpriteRectRequest esuna_spark_request;
extern SVECTOR esuna_spark_turn;
extern s32 esuna_sparks_per_frame;
extern s32 esuna_target_count;
extern void *esuna_packet_pointer;

extern void EsunaPacketBufferTask(void);

/*
 * @routine m_esna 801B0020 DrawEsunaSpark
 * WHAT IT DOES: Draws one spark of Esuna and moves it on.
 * HOW: It is bright for 13 frames and fades in four more. The way it goes is its turn put on a vector of its speed. The speed falls by an eighth in
 *      each frame and the turn about z comes closer to -0x400.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void DrawEsunaSpark(void)
{
    EsunaTask *task;
    SVECTOR *step;
    MATRIX *matrix;
    s32 age;

    task = THIS_TASK(EsunaTask);
    step = (SVECTOR *)0x1F800000;
    matrix = (MATRIX *)(step + 1);
    age = task->frame;
    if (age < 13) {
        esuna_spark_request.colour.r = esuna_spark_request.colour.g = esuna_spark_request.colour.b = MIDDLE_BRIGHTNESS;
    } else {
        age -= 13;
        if (age < 4) {
            esuna_spark_request.colour.r = esuna_spark_request.colour.g = esuna_spark_request.colour.b = age * -MIDDLE_BRIGHTNESS / 4 + MIDDLE_BRIGHTNESS;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceScaledBillboard(&task->place, task->size, 0);
    DRAW_SPRITE_RECT(&esuna_spark_request, esuna_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        step->vx = task->speed;
        step->vy = 0;
        step->vz = 0;
        RotMatrixYXZ(&task->turn, matrix);
        ApplyMatrixSV(matrix, step, step);
        task->place.vx += step->vx >> 4;
        task->place.vy += step->vy >> 4;
        task->place.vz += step->vz >> 4;
        task->speed -= task->speed >> 3;
        task->turn.vz += (-0x400 - task->turn.vz) >> 2;
        task->turn.vx += task->turnStep;
    }
}

/*
 * @routine m_esna 801B01E0 RunEsuna
 * WHAT IT DOES: Sends out the sparks from one target, then tells the battle of the hit.
 * HOW: For ten frames it starts six sparks, or three when there are several targets. They are spread evenly round a circle that starts at a random
 *      angle; speed, size and spin are random.
 * Entry: nothing; the running task holds the target and its place. Exit: nothing.
 */
void RunEsuna(void)
{
    EsunaTask *task;
    EsunaTask *spark;
    s32 i;

    task = THIS_TASK(EsunaTask);
    if (!battle_paused) {
        if (task->frame < 10) {
            esuna_spark_turn.vy = rand() & 0xFFF;
            for (i = 0; i < esuna_sparks_per_frame; i++) {
                spark = NEW_TASK(EsunaTask, DrawEsunaSpark);
                spark->place = task->place;
                spark->size = rand() % 0x800 + 0x800;
                spark->turn = esuna_spark_turn;
                spark->speed = (rand() % 400 + 100) * 16;
                spark->turnStep = rand() % 100 - 50;
                esuna_spark_turn.vy += 0x1000 / esuna_sparks_per_frame;
            }
        } else {
            ShowTargetHit(task->target);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_esna 801B0404 StartEsunaOnTarget
 * WHAT IT DOES: Starts Esuna at one target.
 * HOW: The task takes the place of the target's middle part, but on the ground. With more than three targets each one has the sound for itself.
 * Entry: the target. Exit: nothing.
 */
void StartEsunaOnTarget(s32 target)
{
    EsunaTask *task;

    task = NEW_TASK(EsunaTask, RunEsuna);
    task->target = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->place.vy = 0;
    if (esuna_target_count > 3) {
        PlayEffectSound(32, GetSoundPan(&task->place), 139);
    }
}

/*
 * @routine m_esna 801B051C StartEsunaOnTargets
 * WHAT IT DOES: Starts the spell Esuna.
 * HOW: A single target gets twice as many sparks. Up to three targets are done all at once and share one sound, more of them ten frames apart.
 * Entry: the targets as bits, the attacker. Exit: the number of targets and of sparks for each frame.
 */
void StartEsunaOnTargets(s32 targets, s32 attacker)
{
    EffectTexturesLoad(esuna_textures, 0, 0, 0);
    StartEffectTask(EsunaPacketBufferTask);
    esuna_target_count = CountTargets(targets);
    esuna_sparks_per_frame = esuna_target_count == 1 ? 6 : 3;
    ForEachTarget(targets, attacker, esuna_target_count <= 3 ? 0 : 10, StartEsunaOnTarget);
    if (esuna_target_count <= 3) {
        PlayEffectSound(32, GetTargetsSoundPan(targets), 139);
    }
}
