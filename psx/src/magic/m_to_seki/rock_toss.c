/* Rock Toss: the attacker throws a rock at each target. It breaks into 20 loose pieces and a cloud of dust. */
#include "../m_raise/spell_calls.h"

#define PIECES 20
#define FLIGHT_FRAMES 20

/* The number of the part a thrown thing leaves from. */
#define attachPart15 unk036[4]

typedef struct { u8 bytes[0x4000]; } PacketBuffer;

extern s16 effect_task_count;
extern u8 rock_toss_textures[];
extern LongAnimation rock_toss_puff_animation;
extern SpriteFrameRequest rock_toss_puff_request;
extern ModelDrawRequest rock_toss_rock_request;
extern VECTOR rock_toss_rock_scale;
extern SVECTOR rock_toss_rock_turn;
extern SVECTOR rock_toss_piece_turn;
extern SVECTOR rock_toss_piece_places[];
extern SVECTOR rock_toss_piece_steps[];
extern PacketBuffer rock_toss_packet_buffers[];
extern void *rock_toss_packet_pointer;

extern void *DrawBrokenRockModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet, SVECTOR *places, MATRIX *view, MATRIX *own);

/*
 * @routine m_to_seki 801B1158 PrepareRockTossPieces
 * WHAT IT DOES: Gives the 20 pieces of the rock their start and a random way to fly.
 * HOW: Every piece starts in the middle. Its step is 600 long, turned about two axes by random angles.
 * Entry: nothing. Exit: the tables of places and steps.
 */
void PrepareRockTossPieces(void)
{
    MATRIX matrix;
    SVECTOR turn;
    SVECTOR offset;
    s16 i;

    for (i = 0; i < PIECES; i++) {
        rock_toss_piece_places[i].vx = rock_toss_piece_places[i].vy = rock_toss_piece_places[i].vz = 0;
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = 600;
        turn.vx = rand();
        turn.vy = rand();
        turn.vz = 0;
        RotMatrixYXZ(&turn, &matrix);
        ApplyMatrixSV(&matrix, &offset, &rock_toss_piece_steps[i]);
    }
}

/*
 * @routine m_to_seki 801B1214 MoveRockTossPieces
 * WHAT IT DOES: Moves the 20 pieces of the broken rock on by one frame.
 * HOW: Adds its step to the place of each.
 * Entry: nothing. Exit: the table of places.
 */
void MoveRockTossPieces(void)
{
    s16 i;

    for (i = 0; i < PIECES; i++) {
        rock_toss_piece_places[i].vx += rock_toss_piece_steps[i].vx;
        rock_toss_piece_places[i].vy += rock_toss_piece_steps[i].vy;
        rock_toss_piece_places[i].vz += rock_toss_piece_steps[i].vz;
    }
}

/*
 * @routine m_to_seki 801B12E0 RockTossPacketBufferTask
 * WHAT IT DOES: Gives Rock Toss the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers. It ends when fewer than two effects' tasks are left.
 * Entry: nothing. Exit: the packet pointer of the effect.
 */
void RockTossPacketBufferTask(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    rock_toss_packet_pointer = &rock_toss_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_to_seki 801B1340 DrawRockTossPuff
 * WHAT IT DOES: Draws one puff of dust and moves it on.
 * HOW: A sprite that faces the camera. Its step shrinks to three quarters in each frame. It ends after the sprite's last picture.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawRockTossPuff(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&puff->place, 0x2000, 0);
    rock_toss_puff_request.frame = puff->frame;
    DRAW_SPRITE(&rock_toss_puff_request, rock_toss_packet_pointer);
    if (!battle_paused) {
        puff->step.vx = puff->step.vx * 192 / 256;
        puff->step.vy = puff->step.vy * 192 / 256;
        puff->step.vz = puff->step.vz * 192 / 256;
        puff->place.vx += puff->step.vx;
        puff->place.vy += puff->step.vy;
        puff->place.vz += puff->step.vz;
        puff->frame++;
        if (puff->frame == rock_toss_puff_animation.frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_to_seki 801B1498 RunTossedRock
 * WHAT IT DOES: Draws the thrown rock and moves it on; at the target it breaks.
 * HOW: For 20 frames the rock turns and flies in an arc, which is a sine added to the straight way. Then its triangles are drawn as loose
 *      pieces that fly apart, half clear and darker by 16 each frame. The task ends after frame 28.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void RunTossedRock(void)
{
    MATRIX own;
    MATRIX pieceTurn;
    MATRIX view;
    MovingEffectTask *rock;
    s16 broken;

    rock = &effect_tasks[current_effect_task];
    if (rock->frame < FLIGHT_FRAMES) {
        rock_toss_rock_turn.vx = -rock->frame * 128;
        RotMatrixYXZ(&rock_toss_rock_turn, &own);
        ScaleMatrix(&own, &rock_toss_rock_scale);
        own.t[0] = rock->place.vx;
        own.t[1] = rock->place.vy - (rsin(rock->frame * 102) * 2000 >> 12);
        own.t[2] = rock->place.vz;
        CompMatrix(&battle_camera_matrix, &own, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        DRAW_MODEL(&rock_toss_rock_request, rock_toss_packet_pointer);
    } else {
        broken = rock->frame - FLIGHT_FRAMES;
        rock_toss_rock_request.flags = DRAW_HALF_CLEAR;
        rock_toss_rock_request.fade = 128 - broken * 16;
        RotMatrixYXZ(&rock_toss_rock_turn, &own);
        ScaleMatrix(&own, &rock_toss_rock_scale);
        own.t[0] = rock->place.vx;
        own.t[1] = rock->place.vy;
        own.t[2] = rock->place.vz;
        CompMatrix(&battle_camera_matrix, &own, &view);
        rock_toss_piece_turn.vx = broken * 256;
        RotMatrixYXZ(&rock_toss_piece_turn, &pieceTurn);
        rock_toss_packet_pointer = DrawBrokenRockModel(&rock_toss_rock_request, battle_frame->depths, 12, rock_toss_packet_pointer, rock_toss_piece_places, &view, &pieceTurn);
    }
    if (!battle_paused) {
        if (rock->frame < FLIGHT_FRAMES) {
            rock->place.vx += rock->step.vx;
            rock->place.vy += rock->step.vy;
            rock->place.vz += rock->step.vz;
        } else {
            MoveRockTossPieces();
        }
        rock->frame++;
        if (rock->frame == 28) {
            rock->state = -1;
        }
    }
}

/*
 * @routine m_to_seki 801B173C RunRockToss
 * WHAT IT DOES: Runs Rock Toss at one target.
 * HOW: Frame 0 throws the rock, which takes 20 frames to the target, and leaves a puff at the attacker. In frame 20 ten puffs fly off the
 *      target in random directions, the battle is told of the hit and a sound is played. The task ends after 30 frames.
 * Entry: nothing; the running task holds where the rock starts in place, the target's place in step, and the target. Exit: nothing.
 */
void RunRockToss(void)
{
    SVECTOR offset;
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(RunTossedRock)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / FLIGHT_FRAMES;
            started->step.vy = (task->step.vy - task->place.vy) / FLIGHT_FRAMES;
            started->step.vz = (task->step.vz - task->place.vz) / FLIGHT_FRAMES;
            started = &effect_tasks[StartEffectTask(DrawRockTossPuff)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = 0;
            started->step.vy = -80;
            started->step.vz = 0;
        }
        if (task->frame == FLIGHT_FRAMES) {
            for (i = 0; i < 10; i++) {
                started = &effect_tasks[StartEffectTask(DrawRockTossPuff)];
                started->place.vx = task->step.vx;
                started->place.vy = task->step.vy;
                started->place.vz = task->step.vz;
                offset.vx = 0;
                offset.vy = 0;
                offset.vz = 400;
                turn.vx = rand();
                turn.vy = rand();
                turn.vz = 0;
                RotMatrixYXZ(&turn, &matrix);
                ApplyMatrixSV(&matrix, &offset, &started->step);
            }
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(20, task->target, 0);
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_to_seki 801B198C TossRockAtTarget
 * WHAT IT DOES: Starts the rock at one target.
 * HOW: Starts the task that runs the throw, with the places of a part of the attacker and a part of the target.
 * Entry: target, attacker. Exit: nothing.
 */
void TossRockAtTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunRockToss)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart15, &task->place);
    GetActorBonePosition(target, battleModels[target].attachPart10, &task->step);
    task->otherActor = attacker;
    task->target = target;
}

/*
 * @routine m_to_seki 801B1A58 StartRockTossOnTargets
 * WHAT IT DOES: Starts Rock Toss at all targets.
 * HOW: Starts the task that changes the packet buffer, loads the textures, throws at one target after the other, plays the sound and
 *      prepares the pieces.
 * Entry: targets, attacker. Exit: nothing.
 */
void StartRockTossOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(RockTossPacketBufferTask);
    EffectTexturesLoad(rock_toss_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, TossRockAtTarget);
    PlayBattleSoundAtActor(355, attacker, 0);
    PrepareRockTossPieces();
}
