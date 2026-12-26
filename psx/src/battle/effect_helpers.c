/* What every effect program uses: messages to the battle, covers and light, a routine for each target, the middle of
 * the targets, and sounds. */
#include "battle_actions.h"

#define MESSAGES 16
#define UNITS_IN_MASK 10

/* What a message says. */
#define MESSAGE_HIT 4
#define MESSAGE_HIT_STOPPED 6
#define MESSAGE_LIST_HIT 10

#define LIST_END 255

/* Commands of the sound driver with more than two values. */
#define SOUND_THREE_VALUES 33
#define SOUND_FOUR_VALUES 34
#define SOUND_FIVE_VALUES 35

/* A task that fades the whole screen or the light of the stage. */
typedef struct {
    s16 state;                          /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s32 level;                          /* 0x04  the screen: 0x100 is one step; the stage: 0x10000 */
    s32 step;                           /* 0x08 */
    s32 change;                         /* 0x0C  the screen: its step; the stage: the pictures left */
    s32 unk10[4];                       /* 0x10 */
} FadeTask;                             /* 0x20 bytes */

/* A task that calls a routine for each target. */
typedef struct {
    s16 unit;                           /* 0x00  -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 targets;                        /* 0x04 */
    s16 value;                          /* 0x06 */
    s16 pause;                          /* 0x08 */
    s16 unk0A;                          /* 0x0A */
    void (*routine)(s32 unit, s32 value); /* 0x0C */
    s32 unk10[4];                       /* 0x10 */
} EachTargetTask;                       /* 0x20 bytes */

/* A task that says of one target after the other that it is hit. */
typedef struct {
    s16 unit;                           /* 0x00  the unit or the place in the list; -1 ends the task */
    s16 frame;                          /* 0x02 */
    s16 delay;                          /* 0x04 */
    s16 pause;                          /* 0x06 */
    s16 targets;                        /* 0x08 */
    s16 unk0A[11];                      /* 0x0A */
} HitMessagesTask;                      /* 0x20 bytes */

/* How the stage is drawn. */
typedef struct {
    u8 red, green, blue;                /* 0x0  the colour it fades to */
    u8 unk3;                            /* 0x3 */
    s16 level;                          /* 0x4  how far */
} StageFade;

extern u8 battle_paused;
extern u8 effectTargetList[];
extern StageFade stage_colour_red;
extern s16 barrier_targets;
extern s32 effect_message_next;
extern s32 effect_message_read;
extern FadeTask *screen_fade;
extern FadeTask *stage_fade;
extern s32 effect_message_kinds[];
extern EffectMessage effect_messages[];
extern u16 sound_command;
extern s32 sound_first_value[];

extern void RunSoundCommand(void);

/*
 * @routine battle 800D4FA8 NewEffectMessage
 * WHAT IT DOES: Takes the next place in the ring of messages that effects send to the battle.
 * HOW: Sixteen places; an old message that nobody has read is written over.
 * Entry: what the message says. Exit: the message, which the caller fills.
 */
EffectMessage *NewEffectMessage(s32 kind)
{
    s32 place;

    place = effect_message_next;
    effect_message_kinds[place] = kind;
    effect_message_next = (place + 1) & (MESSAGES - 1);
    return &effect_messages[place];
}

/*
 * @routine battle 800D4FF0 ReadEffectMessage
 * WHAT IT DOES: Reads the oldest message that an effect has sent.
 * HOW: Without a new one it gives the last again, and 0 for what it says.
 * Entry: where the message's address goes. Exit: what it says, 0 for nothing new.
 */
s32 ReadEffectMessage(EffectMessage **message)
{
    s32 kind;

    if (effect_message_next == effect_message_read) {
        *message = &effect_messages[(effect_message_next - 1) & (MESSAGES - 1)];
        return 0;
    }
    kind = effect_message_kinds[effect_message_read];
    *message = &effect_messages[effect_message_read];
    effect_message_read = (effect_message_read + 1) & (MESSAGES - 1);
    return kind;
}

/*
 * @routine battle 800D508C FadeScreenTask
 * WHAT IT DOES: A task that lays white over the screen and changes how strong it is.
 * HOW: Adds a grey to each picture. At full white its step is taken away and it stays; when the grey is gone the
 *      task ends. While the battle is halted nothing changes.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void FadeScreenTask(void)
{
    FadeTask *fade;
    u8 shade;

    fade = (FadeTask *)&effect_tasks[current_effect_task];
    if (!battle_paused && fade->change != 0) {
        fade->level += fade->change;
        if (fade->level <= 0) {
            fade->state = -1;
            screen_fade = NULL;
            return;
        }
        if (fade->level > 0xFFFF) {
            fade->level = 0xFFFF;
            fade->change = 0;
        }
    }
    shade = fade->level >> 8;
    battle_packet_pointer = AddScreenColour(shade, shade, shade);
}

/*
 * @routine battle 800D5138 FadeScreenToWhite
 * WHAT IT DOES: Takes the screen to full white over some pictures.
 * HOW: There is one task for it; it is started when it does not run yet.
 * Entry: the number of pictures. Exit: nothing.
 */
void FadeScreenToWhite(s32 frames)
{
    if (screen_fade == NULL) {
        screen_fade = (FadeTask *)&effect_tasks[StartEffectTask(FadeScreenTask)];
    }
    screen_fade->level = 0;
    screen_fade->change = 0x10000 / frames;
}

/*
 * @routine battle 800D51D4 FadeScreenFromWhite
 * WHAT IT DOES: Brings the screen back from white over some pictures.
 * HOW: Does nothing when no white lies over it.
 * Entry: the number of pictures. Exit: nothing.
 */
void FadeScreenFromWhite(s32 frames)
{
    if (screen_fade != NULL) {
        screen_fade->change = -screen_fade->level / frames;
    }
}

/*
 * @routine battle 800D5230 FadeStageTask
 * WHAT IT DOES: A task that changes the light of the stage.
 * HOW: Adds a step in each picture; it ends when its pictures are over.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void FadeStageTask(void)
{
    FadeTask *fade;

    fade = (FadeTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        fade->level += fade->step;
        stage_colour_red.level = fade->level >> 16;
        if (--fade->change == 0) {
            stage_fade = NULL;
            fade->state = -1;
        }
    }
}

/*
 * @routine battle 800D52A0 FadeStageBrightness
 * WHAT IT DOES: Moves the light of the stage to a level over some pictures.
 * HOW: While one such task runs, another one is not started.
 * Entry: the level, 0 is full light; the number of pictures. Exit: nothing.
 */
void FadeStageBrightness(s32 level, s32 frames)
{
    s32 start;

    if (stage_fade == NULL) {
        stage_fade = (FadeTask *)&effect_tasks[StartEffectTask(FadeStageTask)];
        start = stage_colour_red.level << 16;
        stage_fade->change = frames;
        stage_fade->level = start;
        stage_fade->step = ((level << 16) - start) / frames;
    }
}

/*
 * @routine battle 800D5350 RunForEachTarget
 * WHAT IT DOES: A task that calls a routine for one target after the other.
 * HOW: Looks for the next unit in the mask and calls. Without a pause it goes on in the same picture.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void RunForEachTarget(void)
{
    EachTargetTask *each;

    each = (EachTargetTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (each->frame == 0) {
            do {
                while (!(each->targets & 1 << each->unit)) {
                    each->unit++;
                }
                each->routine(each->unit, each->value);
                each->unit++;
                if (each->targets < 1 << each->unit) {
                    each->unit = -1;
                    return;
                }
            } while (each->pause == 0);
        }
        each->frame++;
        if (each->frame >= each->pause) {
            each->frame = 0;
        }
    }
}

/*
 * @routine battle 800D5444 ForEachTarget
 * WHAT IT DOES: Has a routine called for every target, one after the other with a pause between.
 * HOW: Fills a task for RunForEachTarget.
 * Entry: the mask of the targets, a value for the routine, the pause, the routine. Exit: nothing.
 */
void ForEachTarget(s32 targets, s32 value, s32 pause, void (*routine)(s32 unit, s32 value))
{
    EachTargetTask *each;

    each = (EachTargetTask *)&effect_tasks[StartEffectTask(RunForEachTarget)];
    each->unit = 0;
    each->targets = targets;
    each->value = value;
    each->pause = pause;
    each->routine = routine;
}

/*
 * @routine battle 800D54BC CountTargets
 * WHAT IT DOES: Counts the units in a mask.
 * HOW: Looks at ten bits.
 * Entry: the mask. Exit: how many.
 */
s32 CountTargets(s32 targets)
{
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < UNITS_IN_MASK; i++) {
        if (targets & 1 << i) {
            count++;
        }
    }
    return count;
}

/*
 * @routine battle 800D54EC GetTargetsCentre
 * WHAT IT DOES: Gives the middle of the places where several units stand.
 * HOW: The middle between the least and the most of x and of z, on the ground.
 * Entry: the mask of the units, where the place goes. Exit: the place.
 */
SVECTOR *GetTargetsCentre(s32 targets, SVECTOR *place)
{
    s32 leastX;
    s32 leastZ;
    s32 mostX;
    s32 mostZ;
    s32 i;
    Node *root;

    leastX = 0x7FFF;
    leastZ = 0x7FFF;
    mostX = -0x8000;
    mostZ = -0x8000;
    for (i = 0; i < UNITS_IN_MASK; i++) {
        if (targets & 1 << i) {
            root = &battleModels[i].root;
            if (root->place.vx < leastX) {
                leastX = root->place.vx;
            }
            if (root->place.vx > mostX) {
                mostX = root->place.vx;
            }
            if (root->place.vz < leastZ) {
                leastZ = root->place.vz;
            }
            if (root->place.vz > mostZ) {
                mostZ = root->place.vz;
            }
        }
    }
    place->vx = (leastX + mostX) / 2;
    place->vz = (leastZ + mostZ) / 2;
    place->vy = 0;
    return place;
}

/*
 * @routine battle 800D55A4 GetActorScaledRadius
 * WHAT IT DOES: Gives the radius of a unit's body, times 16.
 * HOW: The unit's scale counts.
 * Entry: the unit. Exit: the radius.
 */
s32 GetActorScaledRadius(s32 unit)
{
    return battleModels[unit].bodyRadius * (battleModels[unit].scale << 4) >> 12;
}

/*
 * @routine battle 800D55F4 PlayEffectSound
 * WHAT IT DOES: Gives a command to the sound driver.
 * HOW: The commands 33, 34 and 35 have three, four and five values, all others two.
 * Entry: the command, its values. Exit: nothing.
 */
void PlayEffectSound(s32 command, ...)
{
    s32 *values;
    u16 number;
    s32 count;
    s32 i;

    values = &command;
    number = command;
    sound_command = number;
    switch (number) {
    case SOUND_THREE_VALUES:
        count = 3;
        break;
    case SOUND_FOUR_VALUES:
        count = 4;
        break;
    case SOUND_FIVE_VALUES:
        count = 5;
        break;
    default:
        count = 2;
        break;
    }
    for (i = 1; i <= count; i++) {
        sound_first_value[i - 1] = values[i];
    }
    RunSoundCommand();
}

/*
 * @routine battle 800D56A8 GetSoundPan
 * WHAT IT DOES: Gives the side from which a sound at a point comes.
 * HOW: The place on the screen from left to right, 0 to 127.
 * Entry: the point. Exit: the side.
 */
s32 GetSoundPan(SVECTOR *place)
{
    DVECTOR screen;
    s32 cue;
    s32 flag;

    SetRotMatrix(&battle_camera_matrix.m);
    SetTransMatrix(&battle_camera_matrix.m);
    RotTransPers(place, &screen, &cue, &flag);
    if (screen.vx < 0) {
        screen.vx = 0;
    } else if (screen.vx >= 320) {
        screen.vx = 319;
    }
    return screen.vx * 128 / 320;
}

/*
 * @routine battle 800D574C GetTargetsSoundPan
 * WHAT IT DOES: Gives the side from which a sound at the middle of several units comes.
 * HOW: The two routines above.
 * Entry: the mask of the units. Exit: the side.
 */
s32 GetTargetsSoundPan(s32 targets)
{
    SVECTOR place;

    GetTargetsCentre(targets, &place);
    return GetSoundPan(&place);
}

/*
 * @routine battle 800D5774 ShowTargetHit
 * WHAT IT DOES: Tells the battle that an effect has hit a target.
 * HOW: A target that a barrier covers gets another message.
 * Entry: the target. Exit: the message.
 */
EffectMessage *ShowTargetHit(s32 unit)
{
    EffectMessage *message;

    if (barrier_targets & 1 << unit) {
        message = NewEffectMessage(MESSAGE_HIT_STOPPED);
    } else {
        message = NewEffectMessage(MESSAGE_HIT);
    }
    message->unit = unit;
    return message;
}

/*
 * @routine battle 800D57C0 RunHitMessages
 * WHAT IT DOES: A task that tells the battle of one target after the other that it is hit.
 * HOW: Waits, then sends a message at every pause and takes the target out of its mask, until none is left.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void RunHitMessages(void)
{
    HitMessagesTask *task;

    task = (HitMessagesTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= task->delay && (task->frame - task->delay) % task->pause == 0) {
            while (!(task->targets & 1 << task->unit)) {
                task->unit++;
            }
            NewEffectMessage(MESSAGE_HIT)->unit = task->unit;
            task->targets &= ~(1 << task->unit);
            if (task->targets == 0) {
                task->unit = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine battle 800D58D0 StartHitMessages
 * WHAT IT DOES: Has the battle told of several targets that they are hit, one after the other.
 * HOW: Fills a task for RunHitMessages.
 * Entry: the mask of the targets, the wait before the first, the pause between them. Exit: nothing.
 */
void StartHitMessages(s32 targets, s32 delay, s32 pause)
{
    HitMessagesTask *task;

    task = (HitMessagesTask *)&effect_tasks[StartEffectTask(RunHitMessages)];
    task->unit = 0;
    task->targets = targets;
    task->pause = pause;
    task->delay = delay;
}

/*
 * @routine battle 800D5938 HitListMessagesTask
 * WHAT IT DOES: A task that tells the battle of the units in the list effectTargetList that they are hit.
 * HOW: As RunHitMessages, with a message that also says the place in the list.
 * Entry: nothing. Exit: nothing. The list of effect tasks calls it.
 */
void HitListMessagesTask(void)
{
    HitMessagesTask *task;
    EffectMessage *message;
    s32 unit;

    task = (HitMessagesTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= task->delay && (task->frame - task->delay) % task->pause == 0) {
            unit = effectTargetList[task->unit];
            if (unit != LIST_END) {
                message = NewEffectMessage(MESSAGE_LIST_HIT);
                message->unit = unit;
                message->number = task->unit;
                task->unit++;
                if (effectTargetList[task->unit] == LIST_END) {
                    task->unit = -1;
                }
            } else {
                task->unit = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine battle 800D5A68 StartHitListMessages
 * WHAT IT DOES: Has the battle told of the units in the list effectTargetList that they are hit.
 * HOW: Fills a task for HitListMessagesTask.
 * Entry: the wait before the first, the pause between them. Exit: nothing.
 */
void StartHitListMessages(s32 delay, s32 pause)
{
    HitMessagesTask *task;

    task = (HitMessagesTask *)&effect_tasks[StartEffectTask(HitListMessagesTask)];
    task->unit = 0;
    task->pause = pause;
    task->delay = delay;
}
