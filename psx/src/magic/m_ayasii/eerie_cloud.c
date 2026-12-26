/* The cloud of eerie light: pictures that appear at random round the targets. */
#include "../m_altema/battle_calls.h"

#define PICTURES 222
#define PICTURES_A_FRAME 4

/* One picture of the ring of pictures. */
typedef struct {
    SVECTOR place;              /* 00 */
    s16 size;                   /* 08 */
    s16 unk0A[3];               /* 0A */
} CloudPicture;

/* The task that starts the pictures. */
typedef struct {
    s16 state;                  /* 00 */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: the middle of the targets */
    s16 reach;                  /* 0C: how far pictures start from the middle, along x and z */
    s16 width;                  /* 0E */
    s16 above;                  /* 10 */
    s16 height;                 /* 12 */
    s16 size;                   /* 14 */
    s16 unk16[5];               /* 16 */
} CloudTask;

extern u8 eerie_textures[];
extern SpriteFrameRequest eerie_picture_request;
extern void *eerie_packet;
extern MovingEffectTask *eerie_buffer_task;
extern s32 eerie_targets;
extern s32 eerie_next_picture;
extern CloudPicture eerie_pictures[];

extern void EerieCloudPacketBufferTask(void);

/*
 * @routine m_ayasii 801B0074 DrawEeriePictures
 * WHAT IT DOES: Draws the four pictures that were started in one frame.
 * HOW: All four are sprites that face the camera and show the picture of the task's frame. It ends after eleven frames.
 * Entry: nothing; the running task holds the number of its first picture. Exit: the packet pointer moves on.
 */
void DrawEeriePictures(void)
{
    MovingEffectTask *task;
    s32 number;
    s32 i;

    task = &effect_tasks[current_effect_task];
    eerie_picture_request.frame = task->frame;
    number = task->valueD;
    for (i = 0; i < PICTURES_A_FRAME; i++) {
        PlaceScaledBillboard(&eerie_pictures[number].place, eerie_pictures[number].size, -(eerie_pictures[number].size >> 2));
        eerie_packet = DrawEffectSpriteFrame(&eerie_picture_request, battle_frame->depths, 12, eerie_packet);
        number++;
        if (number >= PICTURES) {
            number = 0;
        }
    }
    if (task->frame >= 11) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_ayasii 801B0190 RunEerieCloud
 * WHAT IT DOES: Runs the cloud: starts its pictures and hits the targets.
 * HOW: From frame 2 to 32 four pictures start in each frame, at random places round the targets and with random sizes. The hit comes in
 *      frame 40 and the end in frame 48.
 * Entry: nothing; the running task holds the size of the space. Exit: nothing.
 */
void RunEerieCloud(void)
{
    CloudTask *task;
    MovingEffectTask *pictures;
    s32 size;
    s32 scale;
    s32 number;
    s32 i;

    if (!battle_paused) {
        task = (CloudTask *)&effect_tasks[current_effect_task];
        if (task->frame > 1 && task->frame < 33) {
            number = eerie_next_picture;
            pictures = &effect_tasks[StartEffectTask(DrawEeriePictures)];
            pictures->valueD = number;
            for (i = 0; i < PICTURES_A_FRAME; i++) {
                scale = rand() % 0x1000 + 0x800;
                eerie_pictures[number].place.vx = task->place.vx + rand() % task->width - task->reach;
                eerie_pictures[number].place.vy = task->place.vy - rand() % task->height + task->above;
                eerie_pictures[number].place.vz = task->place.vz + rand() % task->width - task->reach;
                size = task->size * scale >> 12;
                eerie_pictures[number].size = size;
                number++;
                if (number >= PICTURES) {
                    number = 0;
                }
            }
            eerie_next_picture = number;
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & eerie_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 48) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_ayasii 801B0428 BeginEerieCloud
 * WHAT IT DOES: Starts the cloud's task, one frame after the effect's start.
 * HOW: Its place is the middle of the targets, at a fixed height. The space for the pictures follows from that height.
 * Entry: nothing. Exit: the task that ran it ends.
 */
void BeginEerieCloud(void)
{
    CloudTask *tasks;
    CloudTask *task;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    number = StartEffectTask(RunEerieCloud);
    tasks = (CloudTask *)effect_tasks;
    task = &tasks[number];
    GetTargetsCentre(eerie_targets, &task->place);
    task->place.vy = -0x540;
    task->reach = 0x8C0;
    task->width = task->reach * 2;
    task->above = -(task->place.vy >> 1);
    task->height = task->above * 2 + task->above;
    task->above += task->above;
    task->size = 0x27D2;
}

/*
 * @routine m_ayasii 801B04E4 StartEerieCloud
 * WHAT IT DOES: Starts the eerie cloud.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, and plays the sound from the targets' side.
 * Entry: the targets as bits. Exit: the targets are kept for the hit.
 */
void StartEerieCloud(s32 targets)
{
    eerie_buffer_task = &effect_tasks[StartEffectTask(EerieCloudPacketBufferTask)];
    EffectTexturesLoad(eerie_textures, 0, 0, 0);
    StartEffectTask(BeginEerieCloud);
    eerie_targets = targets;
    eerie_next_picture = 0;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 162);
}
