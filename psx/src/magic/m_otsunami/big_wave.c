/* The start of the attack with the great wave of water. The wave itself is the same as in m_gesui. */
#include "../effect_more.h"

#define ANGLES 0x1000
#define ATTACK_PART(actor) (battleModels[actor].unk02C[8])

extern u8 big_wave_textures[];
extern s16 big_wave_direction;
extern s16 big_wave_sines[ANGLES];
extern s16 big_wave_targets;

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);

extern void BigWavePacketBufferTask(void);
extern void RunBigWave(void);

/*
 * @routine m_otsunami 801B0BC8 StartBigWaveTask
 * WHAT IT DOES: Starts the attack with the great wave.
 * HOW: Sends the textures to video RAM, makes the table of sines and starts the task that runs the wave. The wave runs the other way when the
 *      attacker stands behind the targets.
 * Entry: the targets as a set of bits, the attacker. Exit: the targets are kept in a global.
 */
void StartBigWaveTask(s32 targets, s32 attacker)
{
    MovingEffectTask *task;
    s16 i;

    StartEffectTask(BigWavePacketBufferTask);
    EffectTexturesLoad(big_wave_textures, 0, 0, 0);
    big_wave_targets = targets;
    for (i = 0; i < ANGLES; i++) {
        big_wave_sines[i] = rsin(i);
    }
    task = &effect_tasks[StartEffectTask(RunBigWave)];
    GetActorBonePosition(attacker, ATTACK_PART(attacker), &task->place);
    GetTargetsCentre(targets, &task->step);
    if (task->place.vz > task->step.vz) {
        big_wave_direction *= -1;
    }
    PlayBattleSoundAtActor(306, attacker, 64);
}
