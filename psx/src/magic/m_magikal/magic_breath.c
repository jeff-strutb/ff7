/* The enemy skill Magic Breath: balls of light fly out of the attacker's mouth to places over the targets, under a dark stage. */
#include "../m_raise/spell_calls.h"

/* The colour the stage goes to and how far. */
typedef struct {
    u8 r, g, b;                 /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0 the stage as it is, 0x1000 only the colour */
} StageColour;

#define STAGE ((StageColour *)&stage_colour_red)

extern u8 magic_breath_textures[];
extern s32 *magic_breath_packet_task;
extern s32 magic_breath_targets;
extern s32 magic_breath_attacker;
extern SVECTOR magic_breath_mouth;

extern void MagicBreathPacketBufferTask(void);
extern void DrawMagicBreathCloud(void);
extern void SetUpMagicBreath(void);

/*
 * @routine m_magikal 801B0214 RunMagicBreath
 * WHAT IT DOES: Starts the balls, changes the stage's light and hits the targets.
 * HOW: One ball starts in each of the frames 2 to 32. It goes to a random place over the targets and gets there in 17 frames, but falls in 9; its
 *      size is random. The stage goes dark over 8 frames and comes back from frame 47 on. Frame 45 hits the targets, and the task ends after frame
 *      55. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the middle of the targets, half the width of the balls' goals in step.vx and the whole in step.vy, how high
 *        they lie in step.vz and step.pad, and the balls' size in valueC. Exit: the stage's colour and how much of it is mixed in.
 */
void RunMagicBreath(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ball;
    s32 x, y, z;
    s32 part;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame > 1 && task->frame < 33) {
            for (i = 0; i < 1; i++) {
                ball = &effect_tasks[StartEffectTask(DrawMagicBreathCloud)];
                ball->place = magic_breath_mouth;
                x = task->place.vx + rand() % task->step.vy - task->step.vx;
                y = task->place.vy - rand() % task->step.pad + task->step.vz;
                z = task->place.vz + rand() % task->step.vy - task->step.vx;
                ball->step.vx = (x - magic_breath_mouth.vx) / 17;
                ball->step.vy = (y - magic_breath_mouth.vy) / 9;
                ball->step.vz = (z - magic_breath_mouth.vz) / 17;
                if (ball->step.vy > 0) {
                    ball->step.vy = -ball->step.vy;
                }
                ball->valueC = 0;
                part = rand() % 0x1000 + 0x800;
                ball->stepC = (task->valueC * part >> 12) / 11;
            }
        }
        if (task->frame < 8) {
            STAGE->r = STAGE->g = STAGE->b = 0;
            level = task->frame * 256;
        } else if (task->frame >= 47) {
            level = 0x800 - (task->frame - 47) * 256;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = 0x800;
        }
        if (task->frame == 45) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & magic_breath_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 55) {
            level = 0;
            task->state = -1;
        }
        STAGE->level = level;
        task->frame++;
    }
}

/*
 * @routine m_magikal 801B068C BeginMagicBreath
 * WHAT IT DOES: Begins the enemy skill Magic Breath.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that sets the effect up and plays the sound.
 * Entry: the targets as bits, the attacker. Exit: both in globals.
 */
void BeginMagicBreath(s32 targets, s32 attacker)
{
    magic_breath_packet_task = (s32 *)&effect_tasks[StartEffectTask(MagicBreathPacketBufferTask)];
    EffectTexturesLoad(magic_breath_textures, 0, 0, 0);
    StartEffectTask(SetUpMagicBreath);
    magic_breath_targets = targets;
    magic_breath_attacker = attacker;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 156);
}
