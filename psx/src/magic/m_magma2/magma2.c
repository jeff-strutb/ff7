/* The second kind of the enemy attack Magma: one large fountain of drops for all targets, with more red and a stronger shaking. */
#include "../m_raise/spell_calls.h"

#define DROPS 300
#define FOUNTAIN_FRAMES 60
#define FADE_FRAMES 16
#define FALL_SPEED 20                   /* added to a drop's step in every frame */
#define RED_STEP 8

/* One drop of the fountain. */
typedef struct {
    s16 used;                   /* 00 */
    s16 fadeFrame;              /* 02: 0 until it begins to fall */
    s16 size;                   /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
} MagmaDrop;

extern u8 magma2_textures[];
extern TintedSpriteRequest magma2_drop_request;
extern s16 magma2_screen_red;
extern s16 magma2_targets;
extern SVECTOR magma2_fountain_place;
extern void *magma2_packet_pointer;
extern MagmaDrop magma2_drops[];

extern void Magma2PacketBufferTask(void);
extern MagmaDrop *TakeMagma2Drop(void);

/*
 * @routine m_magma2 801B0118 RunMagma2Fountain
 * WHAT IT DOES: Draws and moves the drops of the fountain and starts new ones.
 * HOW: In the first 60 frames new drops start, thirteen in the first one and then fewer. Each begins at the attacker's part, moved by the angle and
 *      the distance of the drop before it; for the first drop of a frame these two are not set. Its step to the side is random, its step up gets
 *      weaker with time and swings a little, and later drops are smaller. A drop falls faster in every frame. When it stops rising it begins to fade,
 *      and is gone 16 frames later. After the last one the task ends. While the battle is paused the drops are drawn but do not move.
 * Entry: nothing; the running task holds the frame. Exit: the packet pointer moves on.
 */
void RunMagma2Fountain(void)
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
        if (magma2_drops[i].used == 1) {
            magma2_drop_request.colour.r = magma2_drop_request.colour.g = magma2_drop_request.colour.b = 128 - magma2_drops[i].fadeFrame * 8;
            PlaceScaledBillboard(&magma2_drops[i].place, magma2_drops[i].size, 0);
            DRAW_SPRITE(&magma2_drop_request, magma2_packet_pointer);
        }
    }
    if (!battle_paused) {
        if (task->frame < FOUNTAIN_FRAMES) {
            for (i = 0; i < (FOUNTAIN_FRAMES - task->frame) / 5 + 1; i++) {
                drop = TakeMagma2Drop();
                if (drop) {
                    drop->place.vx = magma2_fountain_place.vx + (rcos(angle) * distance >> 12);
                    drop->place.vz = magma2_fountain_place.vz + (rsin(angle) * distance >> 12);
                    drop->place.vy = magma2_fountain_place.vy;
                    angle = rand() % 0x1000;
                    distance = rand() % 200;
                    drop->step.vx = rcos(angle) * distance >> 12;
                    drop->step.vz = rsin(angle) * distance >> 12;
                    drop->step.vy = (rsin(task->frame * 0x400) * 20 >> 12) - 350 + task->frame * 2;
                    size = rand() % 4 * 0x200 + 0x1800;
                    drop->size = size - task->frame * 30;
                }
            }
        }
        i = 0;
        alive = 0;
        for (drop = magma2_drops; i < DROPS; i++) {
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
 * @routine m_magma2 801B0578 RunMagma2
 * WHAT IT DOES: Runs the attack against all targets.
 * HOW: The screen gets redder in the first 16 frames and goes back from frame 65 on; the red is drawn while the battle is paused too. The first frame
 *      starts the fountain, frame 60 shows the hit on every target, and the task ends at 80. Every frame moves the point the camera looks at up or
 *      down by 64.
 * Entry: nothing; the targets are in a global. Exit: the battle's packet pointer moves on.
 */
void RunMagma2(void)
{
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(magma2_screen_red, 0, 0);
    if (!battle_paused) {
        if (task->frame == 0) {
            StartEffectTask(RunMagma2Fountain);
        }
        if (task->frame < 16) {
            magma2_screen_red += RED_STEP;
        }
        if (task->frame > 64) {
            magma2_screen_red -= RED_STEP;
        }
        if (task->frame == FOUNTAIN_FRAMES) {
            for (i = 0; i < ACTORS; i++) {
                if (magma2_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        camera_target.vy += 64 - task->frame % 2 * 128;
        task->frame++;
        if (task->frame == 80) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_magma2 801B0718 StartMagma2Task
 * WHAT IT DOES: Starts this kind of Magma.
 * HOW: Starts the task for the drawing memory, loads the textures, plays the sound, frees all drops, keeps the place of the attacker's part for the
 *      fountain and starts the attack.
 * Entry: the targets as bits, the attacker. Exit: targets and place in globals.
 */
void StartMagma2Task(s32 targets, s32 attacker)
{
    s16 i;

    magma2_targets = targets;
    StartEffectTask(Magma2PacketBufferTask);
    EffectTexturesLoad(magma2_textures, 0, 0, 0);
    PlayBattleSoundAtActor(357, attacker, 64);
    for (i = 0; i < DROPS; i++) {
        magma2_drops[i].used = 0;
    }
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &magma2_fountain_place);
    StartEffectTask(RunMagma2);
}
