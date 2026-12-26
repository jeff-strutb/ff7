/* The enemy skill Aqualung: bubbles that rise around the targets while the stage turns blue. */
#include "../m_altema/battle_calls.h"

#define BUBBLES 222
#define BUBBLES_A_FRAME 2
#define LARGEST 0x7000
#define DARKEST 0xC00

/* One bubble of the ring of bubbles. */
typedef struct {
    SVECTOR place;              /* 00 */
    s16 fullSize;               /* 08 */
    s16 size;                   /* 0A */
    s16 growth;                 /* 0C */
    s16 shrinking;              /* 0E */
} Bubble;

/* The task that starts the bubbles. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: the middle of the targets */
    s16 reach;                  /* 0C: how far bubbles start from the middle, along x and z */
    s16 width;                  /* 0E */
    s16 above;                  /* 10 */
    s16 height;                 /* 12 */
    s16 size;                   /* 14 */
    s16 unk16[5];               /* 16 */
} BubbleSourceTask;

extern u8 aqualung_textures[];
extern SpriteFrameRequest aqualung_bubble_request;
extern void *aqualung_packet;
extern MovingEffectTask *aqualung_buffer_task;
extern s32 aqualung_targets;
extern s32 aqualung_next_bubble;
extern Bubble aqualung_bubbles[];

extern void AqualungPacketBufferTask(void);

/*
 * @routine m_aqua 801B0074 DrawAqualungBubbles
 * WHAT IT DOES: Draws the two bubbles that were started in one frame, and lets them grow and shrink.
 * HOW: They grow for six frames, have their full size in the seventh and shrink after it. All are sprites that face the camera.
 * Entry: nothing; the running task holds the number of its first bubble. Exit: the packet pointer moves on.
 */
void DrawAqualungBubbles(void)
{
    MovingEffectTask *task;
    s32 number;
    s32 i;

    task = &effect_tasks[current_effect_task];
    number = task->valueD;
    for (i = 0; i < BUBBLES_A_FRAME; i++) {
        PlaceScaledBillboard(&aqualung_bubbles[number].place, aqualung_bubbles[number].size, -(aqualung_bubbles[number].size >> 2));
        aqualung_packet = DrawEffectSpriteFrame(&aqualung_bubble_request, battle_frame->depths, 12, aqualung_packet);
        if (!battle_paused) {
            if (task->frame < 6) {
                aqualung_bubbles[number].size += aqualung_bubbles[number].growth;
                if (aqualung_bubbles[number].size > LARGEST) {
                    aqualung_bubbles[number].size = LARGEST;
                }
            } else if (task->frame >= 7) {
                aqualung_bubbles[number].size -= aqualung_bubbles[number].shrinking;
                if (aqualung_bubbles[number].size < 0) {
                    aqualung_bubbles[number].size = 0;
                }
            } else {
                aqualung_bubbles[number].size = aqualung_bubbles[number].fullSize;
            }
        }
        number++;
        if (number >= BUBBLES) {
            number = 0;
        }
    }
    if (task->frame >= 13) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_aqua 801B0254 RunAqualung
 * WHAT IT DOES: Runs Aqualung: starts bubbles, colours the stage and hits the targets.
 * HOW: From frame 2 to 32 two bubbles start in each frame, at random places round the targets. The stage goes to a dark blue in the first
 *      eight frames and comes back from frame 40 on, the frame of the hit. Frame 48 ends it.
 * Entry: nothing; the running task holds the size of the space. Exit: the stage's colour and fade are set.
 */
void RunAqualung(void)
{
    BubbleSourceTask *task;
    MovingEffectTask *bubbles;
    s32 size;
    s32 scale;
    s32 number;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = (BubbleSourceTask *)&effect_tasks[current_effect_task];
        if (task->frame > 1 && task->frame < 33) {
            number = aqualung_next_bubble;
            bubbles = &effect_tasks[StartEffectTask(DrawAqualungBubbles)];
            bubbles->valueD = number;
            for (i = 0; i < BUBBLES_A_FRAME; i++) {
                scale = rand() % 0x1000 + 0x800;
                aqualung_bubbles[number].place.vx = task->place.vx + rand() % task->width - task->reach;
                aqualung_bubbles[number].place.vy = task->place.vy - rand() % task->height + task->above;
                aqualung_bubbles[number].place.vz = task->place.vz + rand() % task->width - task->reach;
                size = task->size * scale >> 12;
                aqualung_bubbles[number].fullSize = size;
                aqualung_bubbles[number].size = 0;
                aqualung_bubbles[number].growth = size / 6;
                aqualung_bubbles[number].shrinking = size / 6;
                number++;
                if (number >= BUBBLES) {
                    number = 0;
                }
            }
            aqualung_next_bubble = number;
        }
        if (task->frame < 8) {
            stage_colour_red.red = stage_colour_red.green = 0;
            stage_colour_red.blue = 48;
            level = task->frame * 384;
        } else if (task->frame >= 40) {
            level = DARKEST - (task->frame - 40) * 384;
            if (level < 0) {
                level = 0;
            }
        } else {
            level = DARKEST;
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & aqualung_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 48) {
            level = 0;
            stage_colour_red.blue = 0;
            task->state = -1;
        }
        stage_colour_red.level = level;
        task->frame++;
    }
}

/*
 * @routine m_aqua 801B05C4 SetUpAqualung
 * WHAT IT DOES: Starts the task that starts the bubbles, one frame after the skill's start.
 * HOW: Its place is the middle of the targets, at a fixed height. The space for the bubbles follows from that height.
 * Entry: nothing. Exit: the task that ran it ends.
 */
void SetUpAqualung(void)
{
    BubbleSourceTask *tasks;
    BubbleSourceTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    number = StartEffectTask(RunAqualung);
    tasks = (BubbleSourceTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(aqualung_targets, &task->place);
    task->place.vy = -0x600;
    task->reach = 0xA00;
    task->width = task->reach * 2;
    task->above = -(task->place.vy >> 1);
    task->height = task->above * 2 + task->above;
    task->above += task->above;
    task->size = 0xBB3;
}

/*
 * @routine m_aqua 801B0680 BeginAqualung
 * WHAT IT DOES: Starts the enemy skill Aqualung.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, and plays the sound from the targets' side.
 * Entry: the targets as bits. Exit: the targets are kept for the hit.
 */
void BeginAqualung(s32 targets)
{
    aqualung_buffer_task = &effect_tasks[StartEffectTask(AqualungPacketBufferTask)];
    EffectTexturesLoad(aqualung_textures, 0, 0, 0);
    StartEffectTask(SetUpAqualung);
    aqualung_targets = targets;
    aqualung_next_bubble = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 157);
}
