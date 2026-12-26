/* The enemy skill that roars at its targets: waves of sound, a light, and ripples that fly off the target. */
#include "../m_raise/spell_calls.h"

#define ATTACK_SOUND 96
#define WAVES 10
#define WAVE_FRAMES 20
#define END_FRAME 40

extern u8 war_cry_textures[];
extern TintedSpriteRequest war_cry_ripple_request;
extern void *war_cry_packet;

extern void WarCryPacketBufferTask(void);
extern void DrawWarCryRipple(void);
extern void DrawWarCryWave(void);
extern void DrawWarCryLight(void);
extern void RunWarCry(void);
extern void StartWarCryAtTarget(s32 target, s32 attacker);

/*
 * @routine m_toboe 801B008C DrawWarCryRipple
 * WHAT IT DOES: Draws one ripple that flies off the target.
 * HOW: An animated sprite that faces the camera, moves by its step and gets darker with each of its twelve frames.
 * Entry: nothing; the running task holds the place, the step and the size. Exit: the packet pointer moves on.
 */
void DrawWarCryRipple(void)
{
    MovingEffectTask *ripple;

    ripple = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&ripple->place, ripple->valueC, 0);
    war_cry_ripple_request.colour.r = war_cry_ripple_request.colour.g = war_cry_ripple_request.colour.b = 128 - ripple->frame * 10;
    DRAW_SPRITE(&war_cry_ripple_request, war_cry_packet);
    if (!battle_paused) {
        ripple->place.vx += ripple->step.vx;
        ripple->place.vy += ripple->step.vy;
        ripple->place.vz += ripple->step.vz;
        ripple->frame++;
        if (ripple->frame == 12) {
            ripple->state = -1;
        }
    }
}

/*
 * @routine m_toboe 801B0484 RunWarCry
 * WHAT IT DOES: Leads the attack on one target.
 * HOW: In each of the first ten frames a wave leaves the attacker, and takes 20 frames for its way. In frame 20 a light opens at the
 *      target, and for eight frames two ripples a frame fly off it in random directions. In frame 40 the battle is told that the target is hit.
 * Entry: nothing; the running task holds the attacker's place, the target's place where a step stands otherwise, and the target. Exit: nothing.
 */
void RunWarCry(void)
{
    MATRIX matrix;
    SVECTOR unused;
    SVECTOR turn;
    SVECTOR offset;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *part;
    EffectMessage *message;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < WAVES) {
            part = &effect_tasks[StartEffectTask(DrawWarCryWave)];
            part->place.vx = task->place.vx;
            part->place.vy = task->place.vy;
            part->place.vz = task->place.vz;
            part->step.vx = (task->step.vx - task->place.vx) / WAVE_FRAMES;
            part->step.vy = (task->step.vy - task->place.vy) / WAVE_FRAMES;
            part->step.vz = (task->step.vz - task->place.vz) / WAVE_FRAMES;
            part->valueC = 0x800;
        }
        if (task->frame == WAVE_FRAMES) {
            part = &effect_tasks[StartEffectTask(DrawWarCryLight)];
            part->place.vx = task->step.vx;
            part->place.vy = task->step.vy;
            part->place.vz = task->step.vz;
        }
        if (task->frame >= WAVE_FRAMES && task->frame < WAVE_FRAMES + 8) {
            for (i = 0; i < 2; i++) {
                part = &effect_tasks[StartEffectTask(DrawWarCryRipple)];
                part->place.vx = task->step.vx;
                part->place.vy = task->step.vy;
                part->place.vz = task->step.vz;
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = 160;
                turn.vx = rand() % 0x1000;
                turn.vy = rand() % 0x1000;
                turn.vz = 0;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &part->step, &flag);
                part->valueC = rand() % 4 * 0x400 + 0x1000;
            }
        }
        task->frame++;
        if (task->frame == END_FRAME) {
            message = NewEffectMessage(4);
            message->target = task->valueD;
            task->state = -1;
        }
    }
}

/*
 * @routine m_toboe 801B0820 StartWarCryOnTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that gives the effect its packets, loads the textures, and lets the attack start on each target, four frames apart. The
 *      attacker roars.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartWarCryOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(WarCryPacketBufferTask);
    EffectTexturesLoad(war_cry_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartWarCryAtTarget);
    PlayBattleSoundAtActor(ATTACK_SOUND, attacker, 64);
}
