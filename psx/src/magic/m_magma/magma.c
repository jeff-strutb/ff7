/* The enemy attack Magma: the screen goes red, the ground shakes and a fountain of drops rises from the attacker. */
#include "../m_raise/spell_calls.h"

#define DROPS 300
#define FOUNTAIN_FRAMES 60
#define FADE_FRAMES 16
#define FALL_SPEED 20                   /* added to a drop's step in every frame */
#define RED_STEP 4

/* One drop of the fountain. */
typedef struct {
    s16 used;                   /* 00 */
    s16 fadeFrame;              /* 02: 0 until it begins to fall */
    s16 size;                   /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
} MagmaDrop;

extern u8 magma_textures[];
extern TintedSpriteRequest magma_drop_request;
extern s16 magma_screen_red;
extern SVECTOR magma_fountain_place;
extern void *magma_packet_pointer;
extern MagmaDrop magma_drops[];

extern void MagmaPacketBufferTask(void);
extern MagmaDrop *TakeMagmaDrop(void);
extern void StartMagmaOnTarget(s32 target, s32 attacker);

/*
 * @routine m_magma 801B0118 RunMagmaFountain
 * WHAT IT DOES: Draws and moves the drops of the fountain and starts new ones.
 * HOW: In the first 60 frames new drops start, thirteen in the first one and then fewer. Each begins at a random place within a circle round the
 *      attacker's part and gets a random step to the side; its step up gets weaker with time and swings a little, and later drops are smaller. A drop
 *      falls faster in every frame. When it stops rising it begins to fade, and is gone 16 frames later. After the last one the task ends. While the
 *      battle is paused the drops are drawn but do not move.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void RunMagmaFountain(void)
{
    MovingEffectTask *task;
    MagmaDrop *drop;
    s16 angle;
    s16 distance;
    s16 oldStep;
    s32 size;
    s16 alive;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < DROPS; i++) {
        if (magma_drops[i].used == 1) {
            magma_drop_request.colour.r = magma_drop_request.colour.g = magma_drop_request.colour.b = 128 - magma_drops[i].fadeFrame * 8;
            PlaceScaledBillboard(&magma_drops[i].place, magma_drops[i].size, 0);
            DRAW_SPRITE(&magma_drop_request, magma_packet_pointer);
        }
    }
    if (!battle_paused) {
        if (task->frame < FOUNTAIN_FRAMES) {
            for (i = 0; i < (FOUNTAIN_FRAMES - task->frame) / 5 + 1; i++) {
                drop = TakeMagmaDrop();
                if (drop) {
                    angle = rand() % 0x1000;
                    distance = rand() % 200;
                    drop->place.vx = magma_fountain_place.vx + (rcos(angle) * distance >> 12);
                    drop->place.vz = magma_fountain_place.vz + (rsin(angle) * distance >> 12);
                    drop->place.vy = magma_fountain_place.vy;
                    angle = rand() % 0x1000;
                    distance = rand() % 100;
                    drop->step.vx = rcos(angle) * distance >> 12;
                    drop->step.vz = rsin(angle) * distance >> 12;
                    drop->step.vy = (rsin(task->frame * 0x400) * 20 >> 12) - 350 + task->frame * 2;
                    size = rand() % 4 * 0x200 + 0xC00;
                    drop->size = size - task->frame * 30;
                }
            }
        }
        i = 0;
        alive = 0;
        for (drop = magma_drops; i < DROPS; i++) {
            if (drop->used == 1) {
                drop->place.vx += drop->step.vx;
                drop->place.vy += drop->step.vy;
                drop->place.vz += drop->step.vz;
                oldStep = drop->step.vy;
                drop->step.vy += FALL_SPEED;
                if (!drop->fadeFrame) {
                    if (oldStep < 0 && drop->step.vy >= 0) {
                        drop->fadeFrame = 1;
                    }
                } else {
                    drop->fadeFrame++;
                    if (drop->fadeFrame == FADE_FRAMES) {
                        drop->used = 0;
                    }
                }
                alive++;
            }
            drop++;
        }
        task->frame++;
        if (task->frame > FOUNTAIN_FRAMES && !alive) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_magma 801B05C0 RunMagma
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: The screen gets redder in the first 16 frames and goes back from frame 65 on; the red is drawn while the battle is paused too. The first frame
 *      starts the fountain, frame 60 shows the hit, and the task ends at 80. Every frame moves the point the camera looks at up or down by 32.
 * Entry: nothing; the running task holds the target in valueD. Exit: the battle's packet pointer moves on.
 */
void RunMagma(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(magma_screen_red, 0, 0);
    if (!battle_paused) {
        if (task->frame == 0) {
            StartEffectTask(RunMagmaFountain);
        }
        if (task->frame < 16) {
            magma_screen_red += RED_STEP;
        }
        if (task->frame > 64) {
            magma_screen_red -= RED_STEP;
        }
        if (task->frame == FOUNTAIN_FRAMES) {
            ShowTargetHit(task->valueD);
        }
        camera_target.vy += 32 - task->frame % 2 * 64;
        task->frame++;
        if (task->frame == 80) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_magma 801B07E0 StartMagmaTargets
 * WHAT IT DOES: Starts Magma.
 * HOW: Starts the task for the drawing memory, loads the textures, starts one attack for each target with four frames between them, plays the sound
 *      and frees all drops.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartMagmaTargets(s32 targets, s32 attacker)
{
    s16 i;

    StartEffectTask(MagmaPacketBufferTask);
    EffectTexturesLoad(magma_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartMagmaOnTarget);
    PlayBattleSoundAtActor(357, attacker, 64);
    for (i = 0; i < DROPS; i++) {
        magma_drops[i].used = 0;
    }
}
