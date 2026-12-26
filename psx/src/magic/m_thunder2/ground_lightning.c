/* The attack Ground Lightning: lightning runs from the attacker over the ground to the target, where streaks, whirls, smoke and explosions follow. */
#include "../m_raise/spell_calls.h"

#define RUN_FRAMES 10                   /* the lightning needs to reach the target */
#define STREAKS 12
#define WHIRL_TURN 0x555                /* a third of the full turn */

typedef struct { u8 bytes[0xC000]; } PacketBuffer;

extern u8 ground_lightning_textures[];
extern TintedSpriteRequest ground_lightning_bolt_request;
extern SVECTOR ground_lightning_bolt_turn;
extern SVECTOR ground_lightning_flash_turn;
extern ModelDrawRequest ground_lightning_flash_request;
extern PacketBuffer ground_lightning_packet_buffers[2];
extern void *ground_lightning_packet_pointer;
extern SVECTOR ground_lightning_start_place;

extern s16 effect_task_count;

extern void DrawGroundLightningHit(void);
extern void DrawGroundLightningSmoke(void);
extern void DrawGroundLightningFragment(void);
extern void DrawGroundLightningSpark(void);
extern void DrawGroundLightningShockWave(void);
extern void StartGroundLightningOnTarget(s32 target, s32 attacker);

/*
 * @routine m_thunder2 801B0020 WaitForGroundLightningEnd
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame, and ends the effect.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. When no other effect task is left, it lets the stage get its
 *      light back and ends.
 * Entry: nothing; the running task has the buffer's number in frame. Exit: the packet pointer.
 */
void WaitForGroundLightningEnd(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    ground_lightning_packet_pointer = &ground_lightning_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        FadeStageBrightness(0, 10);
        task->state = -1;
    }
}

/*
 * @routine m_thunder2 801B06A8 DrawGroundLightningBolt
 * WHAT IT DOES: Draws one bolt from the attacker to a place on the way, and a flash on the ground there.
 * HOW: The bolt is a sprite that lies along the way and is stretched to its length. The flash is a model on the ground, turned along the way, and
 *      gets smaller. Both go out in four frames.
 * Entry: nothing; the running task holds the bolt's end in step and the picture in stepC. Exit: the packet pointers move on.
 */
void DrawGroundLightningBolt(void)
{
    MATRIX facing;
    MATRIX matrix;
    MATRIX view;
    SVECTOR way;
    VECTOR scale;
    MovingEffectTask *bolt;
    s16 length;

    bolt = &effect_tasks[current_effect_task];
    way.vx = bolt->step.vx - ground_lightning_start_place.vx;
    way.vy = bolt->step.vy - ground_lightning_start_place.vy;
    way.vz = bolt->step.vz - ground_lightning_start_place.vz;
    length = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
    BuildDirectionMatrix(&way, &facing);
    RotMatrix(&ground_lightning_bolt_turn, &matrix);
    MulMatrix0(&facing, &matrix, &matrix);
    scale.vx = (length << 12) / 2000;
    scale.vy = scale.vz = 0x2000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ground_lightning_start_place.vx;
    matrix.t[1] = ground_lightning_start_place.vy;
    matrix.t[2] = ground_lightning_start_place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    ground_lightning_bolt_request.colour.r = ground_lightning_bolt_request.colour.g = ground_lightning_bolt_request.colour.b = 128 - bolt->frame * 32;
    ground_lightning_bolt_request.frame = bolt->stepC;
    DRAW_SPRITE(&ground_lightning_bolt_request, battle_packet_pointer);
    way.vx = bolt->step.vx - ground_lightning_start_place.vx;
    way.vy = 0;
    way.vz = bolt->step.vz - ground_lightning_start_place.vz;
    BuildDirectionMatrix(&way, &facing);
    RotMatrixYXZ(&ground_lightning_flash_turn, &matrix);
    MulMatrix0(&facing, &matrix, &matrix);
    scale.vx = scale.vy = scale.vz = 0x1000 - bolt->frame * 512;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = bolt->step.vx;
    matrix.t[1] = 0;
    matrix.t[2] = bolt->step.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    ground_lightning_flash_request.fade = 96 - bolt->frame * 24;
    DRAW_MODEL(&ground_lightning_flash_request, ground_lightning_packet_pointer);
    if (!battle_paused) {
        bolt->frame++;
        if (bolt->frame == 4) {
            bolt->state = -1;
        }
    }
}

/*
 * @routine m_thunder2 801B0B50 MoveGroundLightning
 * WHAT IT DOES: Moves the lightning over the ground to the target and a little past it.
 * HOW: Each frame starts a bolt from the attacker to the place it has reached, then moves the place on. Every second frame throws up a glowing piece
 *      there. It ends after 14 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the tasks it starts.
 */
void MoveGroundLightning(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        started = &effect_tasks[StartEffectTask(DrawGroundLightningBolt)];
        started->step.vx = task->place.vx;
        started->step.vz = task->place.vz;
        started->step.vy = 0;
        started->stepC = task->frame % 4 + 3;
        task->place.vx += task->step.vx;
        task->place.vz += task->step.vz;
        if (!(task->frame % 2)) {
            started = &effect_tasks[StartEffectTask(DrawGroundLightningFragment)];
            started->place.vx = task->place.vx;
            started->place.vz = task->place.vz;
            started->place.vy = 0;
            angle = rand() % 0x1000;
            started->step.vx = rcos(angle) * 100 >> 12;
            started->step.vz = rsin(angle) * 100 >> 12;
            started->step.vy = -rand() % 200 - 100;
            started->stepC = rand() % 16 + 4;
        }
        task->frame++;
        if (task->frame == 14) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_thunder2 801B0D44 RunGroundLightning
 * WHAT IT DOES: Runs Ground Lightning at one target frame by frame.
 * HOW: Frame 0 starts the lightning on the ground, which needs ten frames to the target. Frame 10 lets twelve streaks fly up out of the ground there,
 *      spread over three quarters of a turn. Frames 12, 16 and 20 start a whirl each round the target, frames 11 to 13 two clouds of smoke with a
 *      sound, and frames 27 to 33 two explosions each. Frame 30 tells the battle of the hit. The task ends at 60.
 * Entry: nothing; the running task holds the target's middle in step and its number. Exit: the tasks it starts.
 */
void RunGroundLightning(void)
{
    SVECTOR way;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(MoveGroundLightning)];
            started->place.vx = ground_lightning_start_place.vx;
            started->place.vy = 0;
            started->place.vz = ground_lightning_start_place.vz;
            started->step.vx = (task->step.vx - ground_lightning_start_place.vx) / RUN_FRAMES;
            started->step.vz = (task->step.vz - ground_lightning_start_place.vz) / RUN_FRAMES;
            started->step.vy = 0;
        }
        if (task->frame == RUN_FRAMES) {
            for (i = 0; i < STREAKS; i++) {
                started = &drawTasks[StartDrawTask(DrawGroundLightningSpark)];
                started->place.vx = task->step.vx;
                started->place.vy = 0;
                started->place.vz = task->step.vz;
                angle = -rand() % 0x400;
                started->valueC = angle;
                way.vx = rcos(angle) * 160 >> 12;
                way.vy = rsin(angle) * 160 >> 12;
                way.vz = 0;
                turn.vx = turn.vz = 0;
                started->stepC = turn.vy = i * 256;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&way, &started->step, &flag);
            }
        }
        if (task->frame >= RUN_FRAMES && task->frame < 22 && !(task->frame % 4)) {
            angle = task->frame - RUN_FRAMES >> 2;
            started = &effect_tasks[StartEffectTask(DrawGroundLightningShockWave)];
            started->place.vx = task->step.vx + (rsin(angle * WHIRL_TURN) * 600 >> 12);
            started->place.vy = 0;
            started->place.vz = task->step.vz + (rcos(angle * WHIRL_TURN) * 600 >> 12);
        }
        if (task->frame > 10 && task->frame < 14) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawGroundLightningSmoke)];
                started->place.vx = task->step.vx + rand() % 1600 - 800;
                started->place.vy = -rand() % 500;
                started->place.vz = task->step.vz + rand() % 1600 - 800;
            }
            PlayBattleSoundAtActor(124, task->target, 0);
        }
        if (task->frame > 26 && task->frame < 34) {
            started = &drawTasks[StartDrawTask(DrawGroundLightningHit)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + -rand() % 500 - 200;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = rand() % 2 + 2;
            started = &drawTasks[StartDrawTask(DrawGroundLightningHit)];
            started->place.vx = task->step.vx + rand() % 1200 - 600;
            started->place.vy = task->step.vy + -rand() % 500 - 200;
            started->place.vz = task->step.vz + rand() % 1200 - 600;
            started->stepC = rand() % 2;
        }
        if (task->frame == 30) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_thunder2 801B13B8 StartGroundLightningOnTarget
 * WHAT IT DOES: Starts the lightning at one target.
 * HOW: Its task gets the middle of the target's body in step and the target's number. The place of one of the attacker's body parts goes into a
 *      global.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartGroundLightningOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunGroundLightning)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &ground_lightning_start_place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_thunder2 801B147C StartGroundLightningOnTargets
 * WHAT IT DOES: Starts the attack Ground Lightning.
 * HOW: Starts the task that changes the packet buffers, loads the textures and has the battle start the lightning to each target 4 frames apart. The
 *      sound comes from the attacker. The stage goes dark.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartGroundLightningOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(WaitForGroundLightningEnd);
    EffectTexturesLoad(ground_lightning_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartGroundLightningOnTarget);
    PlayBattleSoundAtActor(281, attacker, 0);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0xC00, 10);
}
