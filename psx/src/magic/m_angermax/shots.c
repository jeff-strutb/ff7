/* The course of the limit break Angermax and the fire at the weapon. */
#include "angermax.h"

#define NO_TARGET 255

/* A corner of a texture: how far from the left, how far down. */
#define UV(u, v) ((u) | (v) << 8)

#define setUV(p, n, place) (*(s16 *)&(p)->u##n = (place))

extern u8 angermax_textures[];
extern SVECTOR angermax_glow_corner_0;
extern SVECTOR angermax_glow_corner_1;
extern SVECTOR angermax_glow_corner_2;
extern SVECTOR angermax_glow_corner_3;
extern MATRIX angermax_glow_matrix;
extern SVECTOR angermax_glow_turn;
extern SVECTOR angermax_glow_place;
extern GlowWork *angermax_glow_work;
extern MATRIX angermax_muzzle_matrix_a;
extern MATRIX angermax_muzzle_matrix_b;
extern ModelDrawRequest angermax_muzzle_request_a;
extern ModelDrawRequest angermax_muzzle_request_b;
extern MATRIX *angermax_muzzle_work;
extern s32 angermax_shot_target;
extern s16 angermax_shot_frames[];

extern void AngermaxPacketBufferTask(void);

/*
 * @routine m_angermax 801B06B8 DrawAngermaxWeaponGlow
 * WHAT IT DOES: Draws a glow beside the attacker's weapon, for one frame. Nothing in the program starts it.
 * HOW: Puts a place into the space of the weapon, relative to the camera, and turns a square at random there. It is lighter when the task's state is
 *      0.
 * Entry: nothing; the running task's state gives the light. Exit: the packet pointer moves on when the square can be seen.
 */
void DrawAngermaxWeaponGlow(void)
{
    MATRIX screen;
    s32 cue;
    s32 flag;
    MovingEffectTask *task;
    POLY_FT4 *packet;
    s32 depth;

    task = &effect_tasks[current_effect_task];
    MakeMatrixRelative(&battle_camera_matrix, &actor_weapons[angermax_attacker].matrix, &angermax_glow_work->matrix);
    ApplyMatrixSV(&angermax_glow_work->matrix, &angermax_glow_place, &angermax_glow_work->place);
    angermax_glow_turn.vy = rand() & 0x3FF;
    RotMatrixYXZ(&angermax_glow_turn, &angermax_glow_matrix);
    angermax_glow_matrix.t[0] = angermax_glow_work->place.vx + angermax_glow_work->matrix.t[0];
    angermax_glow_matrix.t[2] = angermax_glow_work->place.vz + angermax_glow_work->matrix.t[2];
    CompMatrix(&battle_camera_matrix, &angermax_glow_matrix, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    packet = battle_packet_pointer;
    depth = RotAverage4(&angermax_glow_corner_0, &angermax_glow_corner_1, &angermax_glow_corner_2, &angermax_glow_corner_3, (u32 *)&packet->x0, (u32 *)&packet->x1,
                        (u32 *)&packet->x2, (u32 *)&packet->x3, &cue, &flag);
    if (depth > 0) {
        *(u32 *)&packet->tag = 0x9000000;
        if (task->state == 0) {
            *(u32 *)&packet->r0 = 0x2E808080;
        } else {
            *(u32 *)&packet->r0 = 0x2E202020;
        }
        packet->clut = 0x78C7;
        packet->tpage = 58;
        setUV(packet, 0, UV(0, 0xC0));
        setUV(packet, 1, UV(0x3F, 0xC0));
        setUV(packet, 2, UV(0, 0xFF));
        setUV(packet, 3, UV(0x3F, 0xFF));
        AddPrim(&battle_frame->depths[depth >> 2], packet);
        battle_packet_pointer = packet + 1;
    }
    task->state = -1;
}

/*
 * @routine m_angermax 801B08C0 DrawAngermaxMuzzleFlash
 * WHAT IT DOES: Draws the fire at the weapon for one frame.
 * HOW: Two models, each with a matrix of its own that is put into the space of the weapon.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends.
 */
void DrawAngermaxMuzzleFlash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&actor_weapons[angermax_attacker].matrix, &angermax_muzzle_matrix_a, angermax_muzzle_work);
    SetRotMatrix(angermax_muzzle_work);
    SetTransMatrix(angermax_muzzle_work);
    angermax_packet = DrawEffectModel(&angermax_muzzle_request_a, battle_frame->depths, 12, angermax_packet);
    CompMatrix(&actor_weapons[angermax_attacker].matrix, &angermax_muzzle_matrix_b, angermax_muzzle_work);
    SetRotMatrix(angermax_muzzle_work);
    SetTransMatrix(angermax_muzzle_work);
    angermax_packet = DrawEffectModel(&angermax_muzzle_request_b, battle_frame->depths, 12, angermax_packet);
    task->state = -1;
}

/*
 * @routine m_angermax 801B09F0 RunAngermax
 * WHAT IT DOES: Runs the attack: one shot after the other at the targets of a list.
 * HOW: A table gives the frame of each shot. A shot plays its sound from the target's side, lights the weapon, starts the
 *      hit and sends the battle the message that it hit. The value 255 in the list ends the attack.
 * Entry: nothing; the running task counts frames and shots. Exit: nothing.
 */
void RunAngermax(void)
{
    AngermaxTask *task;
    EffectMessage *message;

    task = (AngermaxTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 8) {
            PlayEffectSound(40, GetSoundPan(&battleModels[angermax_attacker].place), 273);
        }
        if (task->frame == angermax_shot_frames[task->shot]) {
            angermax_shot_target = effectTargetList[task->shot];
            if (angermax_shot_target != NO_TARGET) {
                StartEffectTask(DrawAngermaxMuzzleFlash);
                StartAngermaxBurst(angermax_shot_target);
                message = NewEffectMessage(10);
                message->target = angermax_shot_target;
                message->number = task->shot++;
                PlayEffectSound(41, GetSoundPan(&battleModels[angermax_shot_target].place), 15);
            } else {
                PlayEffectSound(40, 64, 0);
                task->shot = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_angermax 801B0BEC StartAngermax
 * WHAT IT DOES: Starts the limit break Angermax.
 * HOW: Sends the pictures to the texture memory and starts the task for the drawing memory and the one for the course.
 * Entry: the targets as bits, the attacker's number. Exit: both are kept.
 */
void StartAngermax(s32 targets, s32 attacker)
{
    angermax_targets = targets;
    angermax_attacker = attacker;
    EffectTexturesLoad(angermax_textures, 0, 0, 0);
    StartEffectTask(AngermaxPacketBufferTask);
    effect_tasks[StartEffectTask(RunAngermax)].state = 0;
}
