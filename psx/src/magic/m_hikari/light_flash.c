/* The enemy attack whose program is called hikari, light: a flash at the attacker, a darkened stage, and explosions on each target. */
#include "../m_heatbu/special_effects.h"

#define FLASH_SOUND 107
#define EXPLOSION_SOUND 149

extern u8 hikari_textures_1[];
extern s32 hikari_flash_frames;
extern u8 hikari_textures_2[];
extern SpriteFrameRequest hikari_flash_request;
extern void *hikari_packet_pointer;
extern s16 hikari_display_flags[];

extern void HikariPacketBufferTask(void);
extern void DrawHikariExplosion(void);
void RunHikari(void);

/*
 * @routine m_hikari 801B006C DrawHikariFlash
 * WHAT IT DOES: Draws the flash at the attacker.
 * HOW: Shows one picture of its sprite each frame and ends the task after the last.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHikariFlash(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x1800, 0);
    hikari_flash_request.frame = task->frame;
    hikari_packet_pointer = DrawEffectSpriteFrame(&hikari_flash_request, battle_frame->depths, 12, hikari_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == hikari_flash_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hikari 801B01E0 RunHikari
 * WHAT IT DOES: Runs the attack on one target frame by frame.
 * HOW: Frame 0 starts the flash, 100 before the attacker. In frames 2 and 3 the stage is dark and every actor halts. The screen goes
 *      white from frame 4 on and comes back from 20 on. Frame 30 tells the battle of the hit, and two explosions a frame open at random
 *      places around the target in frames 31 to 34. The task ends at 40.
 * Entry: nothing; the running task has the place the flash comes from, a second place where others have their step, and the target in stepD.
 * Exit: nothing.
 */
void RunHikari(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    SVECTOR ahead;
    MATRIX aim;
    s32 flag;
    s16 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = START_TASK(DrawHikariFlash);
            piece->stepX = 0;
            piece->stepY = ratan2(task->stepX - task->place.vx, task->stepZ - task->place.vz);
            ahead.vx = ahead.vy = 0;
            ahead.vz = 100;
            RotMatrixYXZ((SVECTOR *)&piece->stepX, &aim);
            aim.t[0] = aim.t[1] = aim.t[2] = 0;
            SetRotMatrix(&aim);
            SetTransMatrix(&aim);
            RotTransSV(&ahead, &ahead, &flag);
            piece->place.vx = task->place.vx + ahead.vx;
            piece->place.vy = task->place.vy + ahead.vy;
            piece->place.vz = task->place.vz + ahead.vz;
        }
        if (task->frame == 2) {
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            stage_fade_level = STAGE_DARK;
            for (i = 0; i < ACTORS; i++) {
                hikari_display_flags[i] = battleModels[i].displayFlags;
                battleModels[i].displayFlags |= ACTOR_HALTED;
            }
        }
        if (task->frame == 4) {
            stage_fade_level = 0;
            FadeScreenToWhite(15);
            for (i = 0; i < ACTORS; i++) {
                battleModels[i].displayFlags = hikari_display_flags[i];
            }
        }
        if (task->frame == 20) {
            FadeScreenFromWhite(15);
        }
        if (task->frame == 30) {
            ShowTargetHit(task->stepD);
            PlayBattleSoundAtActor(EXPLOSION_SOUND, task->stepD, SOUND_IN_THE_MIDDLE);
        }
        if (task->frame > 30 && task->frame < 35) {
            for (i = 0; i < 2; i++) {
                piece = START_TASK(DrawHikariExplosion);
                GetActorBonePosition(task->stepD, battleModels[task->stepD].centerPart, &piece->place);
                piece->place.vx += rand() % 1000 - 500;
                piece->place.vy += rand() % 1000 - 500;
                piece->place.vz += rand() % 1000 - 500;
            }
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hikari 801B0610 StartHikariOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The flash comes from the attacker's body part 9.
 * Entry: target: the actor that is hit. attacker: the actor who attacks. Exit: nothing.
 */
void StartHikariOnTarget(s32 target, s32 attacker)
{
    ShownEffectTask *task;

    task = START_TASK(RunHikari);
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    task->stepD = target;
}

/*
 * @routine m_hikari 801B0698 StartHikariTasks
 * WHAT IT DOES: Loads the textures and starts the attack on every target.
 * HOW: Four frames lie between one target and the next.
 * Entry: targets: the mask of the targets. attacker: the actor who attacks. Exit: nothing.
 */
void StartHikariTasks(s32 targets, s32 attacker)
{
    StartEffectTask(HikariPacketBufferTask);
    EffectTexturesLoad(hikari_textures_1, 0, 0, 0);
    EffectTexturesLoad(hikari_textures_2, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartHikariOnTarget);
    PlayBattleSoundAtActor(FLASH_SOUND, attacker, SOUND_IN_THE_MIDDLE);
}
