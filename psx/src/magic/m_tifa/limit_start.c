/* The way into Tifa's limit breaks: one routine for each blow, and what all of them need before they start. */
#include "tifa.h"

#define SPARKS_AT 0x9000                /* places in the program's big buffer */
#define PACKETS_AT 0x9960
#define OTHER_PACKETS_AT 0x14960

enum { BEAT_RUSH = 1, SOMERSAULT, WATERKICK, METEODRIVE, DOLPHIN_BLOW, METEOR_STRIKE, FINAL_HEAVEN };

extern s32 battle_frame_side;
extern u8 cinematicEffectActive;
extern s16 effect_task_count;
extern u8 tifa_big_buffer[];
extern u16 single_pixels[2];
extern RECT single_pixels_area;
extern u8 *tifa_buffer_address;
extern s32 *tifa_packet_buffer_task;                 /* the state and the frame of the task that sets the buffer, as one word */
extern s32 tifa_targets;
extern SVECTOR light_ring_outer_points[RING_POINTS];
extern SVECTOR light_ring_inner_points[RING_POINTS];

extern void ImageQueueLoad(RECT *area, u16 *picture);
extern s32 FirstOfTargets(s32 targets);
extern void StartTifaBlow(s32 targets, s32 actor, s32 blow);

/*
 * @routine m_tifa 801B0020 TifaPacketBufferTask
 * WHAT IT DOES: Gives the limit break its buffer for drawing commands, one of two by turns.
 * HOW: The two lie in the program's big buffer, behind the sparks. The task ends when no other effect task runs.
 * Entry: nothing. Exit: the packet pointer stands at the start of the buffer.
 */
void TifaPacketBufferTask(void)
{
    tifa_next_packet = !battle_frame_side ? tifa_buffer_address + PACKETS_AT : tifa_buffer_address + OTHER_PACKETS_AT;
    if (effect_task_count < 2) {
        *tifa_packet_buffer_task = -1;
    }
}

/*
 * @routine m_tifa 801B00B0 StartBeatRush
 * WHAT IT DOES: Starts Beat Rush.
 * HOW: The routine for all blows does it.
 * Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
 */
void StartBeatRush(s32 targets, s32 actor)
{
    StartTifaBlow(targets, actor, BEAT_RUSH);
}

/*
 * @routine m_tifa 801B00D0 StartSomersault
 * WHAT IT DOES: Starts Somersault.
 * HOW: The routine for all blows does it.
 * Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
 */
void StartSomersault(s32 targets, s32 actor)
{
    StartTifaBlow(targets, actor, SOMERSAULT);
}

/*
 * @routine m_tifa 801B00F0 StartWaterkick
 * WHAT IT DOES: Starts Waterkick.
 * HOW: The routine for all blows does it.
 * Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
 */
void StartWaterkick(s32 targets, s32 actor)
{
    StartTifaBlow(targets, actor, WATERKICK);
}

/*
 * @routine m_tifa 801B0110 StartMeteodrive
 * WHAT IT DOES: Starts Meteodrive.
 * HOW: The routine for all blows does it.
 * Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
 */
void StartMeteodrive(s32 targets, s32 actor)
{
    StartTifaBlow(targets, actor, METEODRIVE);
}

/*
 * @routine m_tifa 801B0130 StartDolphinBlow
 * WHAT IT DOES: Starts Dolphin Blow.
 * HOW: The routine for all blows does it.
 * Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
 */
void StartDolphinBlow(s32 targets, s32 actor)
{
    StartTifaBlow(targets, actor, DOLPHIN_BLOW);
}

/*
 * @routine m_tifa 801B0150 StartMeteorStrike
 * WHAT IT DOES: Starts Meteor Strike.
 * HOW: The routine for all blows does it.
 * Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
 */
void StartMeteorStrike(s32 targets, s32 actor)
{
    StartTifaBlow(targets, actor, METEOR_STRIKE);
}

/*
 * @routine m_tifa 801B0170 StartFinalHeaven
 * WHAT IT DOES: Starts Final Heaven.
 * HOW: The routine for all blows does it.
 * Entry: the targets as bits, Tifa's place among the actors. Exit: nothing.
 */
void StartFinalHeaven(s32 targets, s32 actor)
{
    StartTifaBlow(targets, actor, FINAL_HEAVEN);
}

/*
 * @routine m_tifa 801BCCD4 TifaBufferMessageTask
 * WHAT IT DOES: Sends the battle a message with the program's big buffer, five frames after it was started. Nothing known starts it.
 * HOW: The message is of kind 7, with the value 26.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void TifaBufferMessageTask(void)
{
    MovingEffectTask *task;
    EffectMessage *message;

    task = &effect_tasks[current_effect_task];
    if (task->frame >= 5) {
        message = NewEffectMessage(7);
        message->value = 26;
        message->data = tifa_big_buffer;
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_tifa 801BCD54 FirstOfTargets
 * WHAT IT DOES: Gives the first of the targets.
 * HOW: Counts the bits from the lowest up and keeps the place of the first one that is set. With no bit set the result is left to
 *      chance.
 * Entry: the targets as bits. Exit: the target's place among the actors.
 */
s32 FirstOfTargets(s32 targets)
{
    s32 i;
    s32 count;
    s32 first;

    for (i = 0, count = 0; i < FOLLOWERS; i++) {
        if (targets >> i & 1) {
            count++;
            if (count == 1) {
                first = i;
            }
        }
    }
    return first;
}

/*
 * @routine m_tifa 801BCD98 PrepareTifaLimits
 * WHAT IT DOES: Makes everything ready that all of the blows use.
 * HOW: Hands the pictures and two single pixels to the video memory and works out the points of the disc and of the two rings.
 * Entry: nothing. Exit: the addresses of the big buffer and of the sparks.
 */
void PrepareTifaLimits(void)
{
    tifa_buffer_address = tifa_big_buffer;
    hit_sparks = (Spark *)(tifa_buffer_address + SPARKS_AT);
    EffectTexturesLoad(tifa_big_buffer, 0, 0, 0);
    ImageQueueLoad(&single_pixels_area, single_pixels);
    MakeTifaCirclePoints(CIRCLE_POINTS, 256);
    MakeTifaRingPoints(RING_POINTS, 512, light_ring_outer_points);
    MakeTifaRingPoints(RING_POINTS, 384, light_ring_inner_points);
}

/*
 * @routine m_tifa 801BCE2C StartTifaBlow
 * WHAT IT DOES: Starts one of the seven blows.
 * HOW: Starts the task that gives out the buffers and then the timetable of the blow. In Final Heaven the menu text is hidden.
 * Entry: the targets as bits, Tifa's place among the actors, the blow, 1 to 7. Exit: the timetable's valueC is the first
 *        target.
 */
void StartTifaBlow(s32 targets, s32 actor, s32 blow)
{
    MovingEffectTask *task;

    tifa_packet_buffer_task = (s32 *)&effect_tasks[StartEffectTask(TifaPacketBufferTask)];
    switch (blow) {
    case 0:
        break;
    case BEAT_RUSH:
        task = &effect_tasks[StartEffectTask(DirectBeatRushTask)];
        break;
    case SOMERSAULT:
        task = &effect_tasks[StartEffectTask(DirectSomersaultTask)];
        break;
    case WATERKICK:
        task = &effect_tasks[StartEffectTask(DirectWaterkickTask)];
        break;
    case METEODRIVE:
        task = &effect_tasks[StartEffectTask(DirectMeteodriveTask)];
        break;
    case DOLPHIN_BLOW:
        task = &effect_tasks[StartEffectTask(DirectDolphinBlowTask)];
        break;
    case METEOR_STRIKE:
        task = &effect_tasks[StartEffectTask(DirectMeteorStrikeTask)];
        break;
    case FINAL_HEAVEN:
        task = &effect_tasks[StartEffectTask(DirectFinalHeavenTask)];
        cinematicEffectActive = 1;
        break;
    }
    task->valueC = FirstOfTargets(targets);
    task->stepC = blow;
    task->valueD = 0;
    tifa_targets = targets;
    tifa_actor = actor;
    trail_next_line = 0;
}
