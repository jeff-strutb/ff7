/* The spell Fire 2: a column of flames on the target. */
#include "../m_faiga/fire_and_ice.h"

#define LARGEST_COLUMN 0x7FFF

/* The flames on one target. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 size;                   /* 0C */
    s16 unk0E[9];               /* 0E */
} ColumnTask;

extern u8 fire2_textures[];
extern s32 fire2_flames_model[];
extern SVECTOR fire2_flames_turn;
extern s16 fire2_texture_scrolls[];
extern MATRIX fire2_flames_matrix;
extern void *fire2_packet_pointer;

extern void Fire2PacketBufferTask(void);

/*
 * @routine m_faira 801B0020 DrawFire2Flames
 * WHAT IT DOES: Draws the flames of Fire 2 on one target.
 * HOW: One model whose texture moves by a table of four steps and changes its page every eight frames. It gets brighter over 8 frames, stays so for 8
 *      and fades in 8 more.
 * Entry: nothing; the running task has the place and the size. Exit: the packet pointer moves on.
 */
void DrawFire2Flames(void)
{
    ColumnTask *task;
    MATRIX matrix;
    VECTOR unused;
    VECTOR scale;
    ModelDrawRequest *request;

    task = THIS_TASK(ColumnTask);
    request = WORK_REQUEST;
    RotMatrixYXZ(&fire2_flames_turn, &fire2_flames_matrix);
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&fire2_flames_matrix, &scale);
    fire2_flames_matrix.t[0] = task->place.vx;
    fire2_flames_matrix.t[1] = task->place.vy;
    fire2_flames_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &fire2_flames_matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request->model = fire2_flames_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = fire2_texture_scrolls[task->frame & 3];
    if (task->frame < 8) {
        request->fade = (task->frame + 1) * 14;
    } else if (task->frame < 16) {
        request->fade = MIDDLE_BRIGHTNESS;
    } else if (task->frame < 24) {
        request->fade = MIDDLE_BRIGHTNESS - (task->frame - 15) * 14;
    } else {
        task->state = -1;
        return;
    }
    request->texturePage = (task->frame >> 3 & 1) | 0x20;
    request->palette = 0;
    DRAW_MODEL(request, fire2_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_faira 801B020C StartFire2OnTarget
 * WHAT IT DOES: Starts the flames of Fire 2 on one target and tells the battle of the hit.
 * HOW: They stand on the ground below the target's middle part, as large as its body.
 * Entry: the target. Exit: nothing.
 */
void StartFire2OnTarget(s32 target)
{
    ColumnTask *task;
    s32 radius;

    task = NEW_TASK(ColumnTask, DrawFire2Flames);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->place.vy = 0;
    radius = GetActorScaledRadius(target);
    if (radius > LARGEST_COLUMN) {
        radius = LARGEST_COLUMN;
    }
    task->size = radius;
    ShowTargetHit(target);
}

/*
 * @routine m_faira 801B031C StartFire2OnTargets
 * WHAT IT DOES: Starts the spell Fire 2 on all its targets at once.
 * HOW: Loads the textures, starts the task that changes the packet buffers, then the flames, and plays the sound from the targets' side.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartFire2OnTargets(s32 targets, s32 attacker)
{
    EffectTexturesLoad(fire2_textures, 0, 0, 0);
    StartEffectTask(Fire2PacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartFire2OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 10);
}
