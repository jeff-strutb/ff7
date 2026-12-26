/* The spell Wall: a barrier that grows small in front of the target, with two echoes behind it. */
#include "../effect.h"

/* An actor's record as far as the wall needs it. */
typedef struct {
    u8 unk000[0x12];
    s16 bodyRadius;             /* 012 */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[0x134];
    SVECTOR turn;               /* 160 */
    u8 unk168[0xA34];
} WallActor;

extern MATRIX battle_camera_matrix;

extern ModelDrawRequest wall_request;
extern ModelDrawRequest wall_echo_request;
extern void *wall_packets;
extern s32 wall_size;
extern s32 wall_darkness;

extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void ForEachTarget(s32 targets, s32 user, s32 pause, void (*start)());
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern void ShowTargetHit(s32 target);

extern void WallPacketBufferTask(void);

/*
 * @routine m_wall 801B0020 DrawWall
 * WHAT IT DOES: Draws the barrier in front of a target.
 * HOW: It shrinks from three times its size to 1 in 16 frames, comes out of the dark in the first 8, stays for 16 and goes dark in the last 8 of its
 *      32 frames. The spell's darkness is added to that. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the barrier: place, and step for its turn. Exit: the packet pointer moves on.
 */
void DrawWall(void)
{
    VECTOR scale;
    MATRIX matrix;
    MovingEffectTask *wall;
    s32 frame, size, fade;

    wall = &effect_tasks[current_effect_task];
    if (wall->frame < 16) {
        size = wall->frame * -0x2000 / 16 + 0x3000;
    } else {
        size = 0x1000;
    }
    scale.vx = scale.vy = scale.vz = size * wall_size >> 12;
    frame = wall->frame;
    if (frame < 8) {
        fade = 0x1000 - frame * 0x1000 / 8;
    } else {
        frame -= 8;
        if (frame < 16) {
            fade = 0;
        } else {
            frame -= 16;
            if (frame < 8) {
                fade = frame * 0x1000 / 8;
            }
        }
    }
    fade += (0x1000 - fade) * wall_darkness >> 12;
    RotMatrixYXZ(&wall->step, &matrix);
    matrix.t[0] = wall->place.vx;
    matrix.t[1] = wall->place.vy;
    matrix.t[2] = wall->place.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    wall_request.fade = fade;
    wall_packets = DrawEffectModel(&wall_request, battle_frame->depths, 12, wall_packets);
    if (!battle_paused) {
        wall->frame++;
        if (wall->frame >= 32) {
            wall->state = -1;
        }
    }
}

/*
 * @routine m_wall 801B0200 DrawWallEcho
 * WHAT IT DOES: Draws one echo of the barrier.
 * HOW: It shrinks like the barrier for 16 frames, but only comes out of the dark for 8 of them and goes back into it in the other 8. While the
 *      battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task is the echo: place, and step for its turn. Exit: the packet pointer moves on.
 */
void DrawWallEcho(void)
{
    VECTOR scale;
    MATRIX matrix;
    MovingEffectTask *echo;
    s32 frame, size, fade;

    echo = &effect_tasks[current_effect_task];
    size = echo->frame * -0x2000 / 16 + 0x3000;
    scale.vx = scale.vy = scale.vz = size * wall_size >> 12;
    frame = echo->frame;
    if (frame < 8) {
        fade = 0x1000 - frame * 0x1000 / 8;
    } else {
        frame -= 8;
        if (frame < 8) {
            fade = frame * 0x1000 / 8;
        }
    }
    fade += (0x1000 - fade) * wall_darkness >> 12;
    RotMatrixYXZ(&echo->step, &matrix);
    matrix.t[0] = echo->place.vx;
    matrix.t[1] = echo->place.vy;
    matrix.t[2] = echo->place.vz;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    wall_echo_request.fade = fade;
    wall_packets = DrawEffectModel(&wall_echo_request, battle_frame->depths, 12, wall_packets);
    if (!battle_paused) {
        echo->frame++;
        if (echo->frame >= 16) {
            echo->state = -1;
        }
    }
}

/*
 * @routine m_wall 801B03B4 RunWall
 * WHAT IT DOES: The timetable of the spell on one target.
 * HOW: The barrier begins in frame 0, its echoes in frames 4 and 8. In frame 16 the hit is shown and the timetable ends. Nothing happens while the
 *      battle is paused.
 * Entry: nothing; the running task is the timetable: valueC is the target. Exit: tasks of the barrier and its echoes.
 */
void RunWall(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            made = &effect_tasks[StartEffectTask(DrawWall)];
            made->step = task->step;
            made->place = task->place;
        }
        if (task->frame == 4) {
            made = &effect_tasks[StartEffectTask(DrawWallEcho)];
            made->step = task->step;
            made->place = task->place;
        }
        if (task->frame == 8) {
            made = &effect_tasks[StartEffectTask(DrawWallEcho)];
            made->step = task->step;
            made->place = task->place;
        }
        if (task->frame == 16) {
            ShowTargetHit(task->valueC);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_wall 801B056C StartWallOnTarget
 * WHAT IT DOES: Starts the timetable of the spell on one target.
 * HOW: The barrier stands in front of the target, as far from its middle as its body reaches, and is turned like it.
 * Entry: the target. Exit: the timetable's task runs.
 */
void StartWallOnTarget(s32 target)
{
    MovingEffectTask *task;
    WallActor *actor;

    task = &effect_tasks[StartEffectTask(RunWall)];
    actor = (WallActor *)&battleModels[target];
    GetActorBonePosition(target, actor->centerPart, &task->place);
    task->place.vx -= rsin(actor->turn.vy) * actor->bodyRadius >> 12;
    task->place.vz -= rcos(actor->turn.vy) * actor->bodyRadius >> 12;
    task->step = actor->turn;
    task->valueC = target;
}

/*
 * @routine m_wall 801B06D0 StartDarkWallTasks
 * WHAT IT DOES: Starts a barrier of the model's own size, nearly all dark, on the targets.
 * HOW: Sets size and darkness, starts the packet task and the timetable for every target, and plays the spell's sound. Nothing in the program
 *      calls it.
 * Entry: the targets, one bit each, and the actor who casts it. Exit: the spell's tasks run.
 */
void StartDarkWallTasks(s32 targets, s32 user)
{
    wall_size = 0x1000;
    wall_darkness = 0xD00;
    StartEffectTask(WallPacketBufferTask);
    ForEachTarget(targets, user, 0, StartWallOnTarget);
    PlayEffectSound(32, 64, 68);
}

/*
 * @routine m_wall 801B074C StartWallTasks
 * WHAT IT DOES: Starts the spell Wall: a barrier of one and a half times the model's size and half dark, on the targets.
 * HOW: Sets size and darkness, starts the packet task and the timetable for every target, and plays the spell's sound.
 * Entry: the targets, one bit each, and the actor who casts it. Exit: the spell's tasks run.
 */
void StartWallTasks(s32 targets, s32 user)
{
    wall_size = 0x1800;
    wall_darkness = 0x800;
    StartEffectTask(WallPacketBufferTask);
    ForEachTarget(targets, user, 0, StartWallOnTarget);
    PlayEffectSound(32, 64, 68);
}

/*
 * @routine m_wall 801B07C8 StartBrightWallTasks
 * WHAT IT DOES: Starts a bright barrier of twice the model's size on the targets, without a sound.
 * HOW: Sets size and darkness, starts the packet task and the timetable for every target. Nothing in the program calls it.
 * Entry: the targets, one bit each, and the actor who casts it. Exit: the spell's tasks run.
 */
void StartBrightWallTasks(s32 targets, s32 user)
{
    wall_size = 0x2000;
    wall_darkness = 0;
    StartEffectTask(WallPacketBufferTask);
    ForEachTarget(targets, user, 0, StartWallOnTarget);
}
