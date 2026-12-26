/* The spell Ice 2: three crystals draw together at each target, then three stand there and fade. */
#include "../m_hado/attack_effects.h"

#define FAST_RAM 0x1F800000
#define CLEAR 128                       /* the fade both kinds of crystals have while they are fully there */

/* The task of the spell at one target, and of one crystal. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; of a standing crystal, how many frames longer than five it stays */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR turn;               /* 08: of a crystal */
    SVECTOR place;              /* 10 */
    s16 unk18[4];               /* 18 */
} Ice2Task;

/* What a crystal is drawn with, in the fast RAM. */
#define FAST_SCALE ((VECTOR *)FAST_RAM)
#define FAST_MATRIX ((MATRIX *)(FAST_RAM + 0x10))

#define RUNNING ((Ice2Task *)&effect_tasks[current_effect_task])
#define START(run) ((Ice2Task *)&effect_tasks[StartEffectTask(run)])

extern s16 actionTargets;
extern u8 ice2_textures[];
extern ModelDrawRequest ice2_gathering_request;
extern ModelDrawRequest ice2_crystal_request;
extern void *ice2_next_packet;

extern void SwitchIce2PacketBuffer(void);

/*
 * @routine m_brizara 801B0000 DrawIce2Gathering
 * WHAT IT DOES: Draws a crystal that turns and gets smaller until it is gone.
 * HOW: It gets smaller by the same amount in each frame. Its fade goes from 0 to 128 in the first five frames and stays there. Ends at 15.
 * Entry: nothing; the running task holds place and turn. Exit: the packet pointer moves on.
 */
void DrawIce2Gathering(void)
{
    Ice2Task *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    task = RUNNING;
    matrix = FAST_MATRIX;
    scale = FAST_SCALE;
    scale->vx = scale->vy = scale->vz = task->frame * -0xC00 / 15 + 0xC00;
    frame = task->frame;
    if (frame < 5) {
        ice2_gathering_request.fade = frame * CLEAR / 5;
    } else {
        frame -= 5;
        if (frame < 10) {
            ice2_gathering_request.fade = CLEAR;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->turn, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    ice2_next_packet = DrawEffectModel(&ice2_gathering_request, battle_frame->depths, 12, ice2_next_packet);
    if (!battle_paused) {
        task->frame++;
        task->turn.vx += 256;
        task->turn.vy += 128;
        task->turn.vz += 64;
    }
}

/*
 * @routine m_brizara 801B01C8 DrawIce2Crystal
 * WHAT IT DOES: Draws a crystal that grows, stands and fades.
 * HOW: It grows for five frames and stands for five more and the number in its state. Then its fade goes from 128 to 0 in five frames, and it ends.
 * Entry: nothing; the running task holds place, turn and how long it stands. Exit: the packet pointer moves on.
 */
void DrawIce2Crystal(void)
{
    Ice2Task *task;
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    task = RUNNING;
    matrix = FAST_MATRIX;
    scale = FAST_SCALE;
    frame = task->frame;
    if (frame < 5) {
        ice2_crystal_request.fade = CLEAR;
        scale->vx = scale->vy = scale->vz = frame * 0x800 / 5;
    } else {
        frame -= 5;
        if (frame < task->state + 5) {
            ice2_crystal_request.fade = CLEAR;
            scale->vx = scale->vy = scale->vz = 0x800;
        } else {
            frame -= task->state + 5;
            if (frame < 5) {
                scale->vx = scale->vy = scale->vz = 0x800;
                ice2_crystal_request.fade = frame * -CLEAR / 5 + CLEAR;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    RotMatrixYXZ(&task->turn, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = task->place.vx;
    matrix->t[1] = task->place.vy;
    matrix->t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    ice2_next_packet = DrawEffectModel(&ice2_crystal_request, battle_frame->depths, 12, ice2_next_packet);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_brizara 801B03A4 RunIce2
 * WHAT IT DOES: Runs the spell at one target.
 * HOW: Three crystals with different turns begin to get smaller at frame 0. At 15, 17 and 19 three others come with the same turns, all to begin
 *      fading at about the same time. The battle is told of the hit at 25, where the task ends.
 * Entry: nothing; the running task holds the target and its place. Exit: nothing.
 */
void RunIce2(void)
{
    Ice2Task *task;
    Ice2Task *crystal;

    task = RUNNING;
    if (!battle_paused) {
        if (task->frame == 0) {
            crystal = START(DrawIce2Gathering);
            crystal->place = task->place;
            crystal->turn.vx = crystal->turn.vy = crystal->turn.vz = 0;
            crystal = START(DrawIce2Gathering);
            crystal->place = task->place;
            crystal->turn.vx = crystal->turn.vy = 0x200;
            crystal->turn.vz = -0x200;
            crystal = START(DrawIce2Gathering);
            crystal->place = task->place;
            crystal->turn.vx = crystal->turn.vy = -0x200;
            crystal->turn.vz = 0x200;
        }
        if (task->frame == 15) {
            crystal = START(DrawIce2Crystal);
            crystal->state = 4;
            crystal->place = task->place;
            crystal->turn.vx = crystal->turn.vy = crystal->turn.vz = 0;
        }
        if (task->frame == 17) {
            crystal = START(DrawIce2Crystal);
            crystal->state = 2;
            crystal->place = task->place;
            crystal->turn.vx = crystal->turn.vy = 0x200;
            crystal->turn.vz = -0x200;
        }
        if (task->frame == 19) {
            crystal = START(DrawIce2Crystal);
            crystal->state = 0;
            crystal->place = task->place;
            crystal->turn.vx = crystal->turn.vy = -0x200;
            crystal->turn.vz = 0x200;
        }
        if (task->frame == 25) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 25) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_brizara 801B0634 StartIce2OnTarget
 * WHAT IT DOES: Starts the spell at one target, for the battle's round over the targets.
 * HOW: The task gets the target's number and the middle of its body.
 * Entry: the target's number. Exit: nothing.
 */
void StartIce2OnTarget(s32 target)
{
    Ice2Task *task;

    task = START(RunIce2);
    task->target = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
}

/*
 * @routine m_brizara 801B0714 StartIce2Effect
 * WHAT IT DOES: Starts the spell.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, has the battle start the spell at every target, all at once, and plays
 *      its sound from the targets' side of the picture. The battle calls it.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartIce2Effect(s32 targets, s32 attacker)
{
    EffectTexturesLoad(ice2_textures, 0, 0, 0);
    StartEffectTask(SwitchIce2PacketBuffer);
    ForEachTarget(targets, attacker, 0, StartIce2OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(actionTargets), 29);
}
