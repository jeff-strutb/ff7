/* The smoke bomb, an item that helps the party to escape: puffs of smoke that fill the whole screen. */
#include "../effect_more.h"

#define SMOKE_FRAMES 30
#define PUFFS_A_FRAME 7

extern u8 smoke_bomb_textures[];
extern SpriteAnimation smoke_puff_animation;
extern MATRIX smoke_puff_matrix;
extern SpriteFrameRequest smoke_puff_request;
extern void *smoke_packet_pointer;

extern s32 ReadGeomScreen(void);

extern void SmokeBombPacketBufferTask(void);

/*
 * @routine m_smkball 801B0020 DrawSmokePuff
 * WHAT IT DOES: Draws one puff of smoke.
 * HOW: The place is one on the screen, not in the battle. It is taken four times as large and put four times as far away as the screen is, so that
 *      the puff comes out at that very place. It is drawn before all else, thus behind the battle. While the battle is paused it stands still.
 * Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
 */
void DrawSmokePuff(void)
{
    ShownEffectTask *puff;

    puff = RUNNING_TASK;
    smoke_puff_matrix.t[0] = puff->place.vx * 4;
    smoke_puff_matrix.t[1] = puff->place.vy * 4;
    smoke_puff_matrix.t[2] = ReadGeomScreen() * 4;
    SetRotMatrix(&smoke_puff_matrix);
    SetTransMatrix(&smoke_puff_matrix);
    smoke_puff_request.frame = puff->frame;
    smoke_packet_pointer = DrawEffectSpriteFrame(&smoke_puff_request, &battle_frame->behind, 0, smoke_packet_pointer);
    if (!battle_paused) {
        puff->frame++;
        if (puff->frame >= smoke_puff_animation.frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_smkball 801B0124 RunSmokeBomb
 * WHAT IT DOES: Makes the puffs of the smoke bomb.
 * HOW: Seven in each of 30 frames, all over the width of the screen and from 120 above its middle to 45 below it.
 * Entry: nothing; the running task counts the frames. Exit: new puff tasks.
 */
void RunSmokeBomb(void)
{
    ShownEffectTask *task;
    ShownEffectTask *puff;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame < SMOKE_FRAMES) {
            for (i = 0; i < PUFFS_A_FRAME; i++) {
                puff = START_TASK(DrawSmokePuff);
                puff->place.vx = rand() % 320 - 160;
                puff->place.vy = rand() % 166 - 120;
            }
        } else {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_smkball 801B02B0 StartSmokeBombTask
 * WHAT IT DOES: Starts the smoke bomb.
 * HOW: Loads the textures, starts the task of the packet buffers and the one that makes the puffs, and plays the sound in the middle.
 * Entry: nothing. Exit: the tasks run.
 */
void StartSmokeBombTask(void)
{
    EffectTexturesLoad(smoke_bomb_textures, 0, 0, 0);
    StartEffectTask(SmokeBombPacketBufferTask);
    StartEffectTask(RunSmokeBomb);
    PlayEffectSound(32, 64, 609);
}
