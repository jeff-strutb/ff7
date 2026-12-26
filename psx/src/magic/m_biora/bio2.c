/* The spell Bio 2: blobs of poison swell and ripple round the target while bubbles and fumes rise. */
#include "../m_hado/attack_effects.h"

#define BLOBS 4
#define BLOB_GROWS 5                    /* frames */
#define BLOB_STAYS 20
#define BLOB_SHRINKS 5
#define RIPPLE 50
#define BLOB_SPREAD 1600
#define BUBBLE_SPREAD 1200
#define FUME_SPREAD 2000
#define HIT_FRAME 20

typedef struct {
    s16 state;                  /* 00: -1 ends the task; for a blob it is the number of its model */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    s16 size;                   /* 10 */
    s16 rise;                   /* 12 */
    u8 unk14[0xC];              /* 14 */
} Bio2Task;

#define BIO2_TASKS ((Bio2Task *)effect_tasks)

extern u8 bio2_textures[];
extern ModelDrawRequest bio2_blob_request;
extern s32 *bio2_blob_models[BLOBS];
extern s32 *bio2_blob_rest_shapes[BLOBS];
extern MATRIX bio2_blob_matrix;
extern void *bio2_next_packet;

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);

extern void RunBio2Bubble(void);
extern void RunBio2Fume(void);
extern void Bio2PacketBufferTask(void);

/*
 * @routine m_biora 801B0020 RunBio2Blob
 * WHAT IT DOES: Draws one blob of poison with a surface that ripples.
 * HOW: Its width and height swing with a sine each. It grows for 5 frames, stays for 20 and shrinks for 5. Every point of the model is its place
 *      at rest plus a sine of its number and the frame. The height would ripple in the same way, but its share is multiplied by 0.
 * Entry: nothing; the running task holds the place and which model it is. Exit: the packet pointer moves on.
 */
void RunBio2Blob(void)
{
    Bio2Task *task;
    SVECTOR *points;
    SVECTOR *rest;
    s32 frame;
    s32 count;
    s32 i;

    task = &BIO2_TASKS[current_effect_task];
    bio2_blob_matrix.m[0][0] = (rsin((task->frame + task->state * 3) * 273) * 80 >> 12) + 0x1000;
    bio2_blob_matrix.m[1][1] = (rsin((task->frame + task->state * 3) * 409) * 80 >> 12) + 0x1000;
    frame = task->frame;
    if (frame < BLOB_GROWS) {
        bio2_blob_matrix.m[0][0] = bio2_blob_matrix.m[0][0] * task->frame / BLOB_GROWS;
        bio2_blob_matrix.m[1][1] = bio2_blob_matrix.m[1][1] * task->frame / BLOB_GROWS;
    } else {
        frame -= BLOB_GROWS;
        if (frame >= BLOB_STAYS) {
            frame -= BLOB_STAYS;
            if (frame >= BLOB_SHRINKS) {
                task->state = -1;
                return;
            }
            bio2_blob_matrix.m[0][0] = bio2_blob_matrix.m[0][0] * (BLOB_SHRINKS - frame) / BLOB_SHRINKS;
            bio2_blob_matrix.m[1][1] = bio2_blob_matrix.m[1][1] * (BLOB_SHRINKS - frame) / BLOB_SHRINKS;
        }
    }
    points = (SVECTOR *)(bio2_blob_models[task->state] + 1);
    rest = (SVECTOR *)(bio2_blob_rest_shapes[task->state] + 1);
    count = *bio2_blob_models[task->state] / 8;
    for (i = 0; i < count; i++) {
        points[i].vx = rest[i].vx + (rsin(i * 500 + task->frame * 300) * RIPPLE >> 12);
        points[i].vy = rest[i].vy + (rcos(0) * 0 >> 12);
    }
    PlaceBillboard(&task->place, 0, &bio2_blob_matrix);
    SetRotMatrix(&bio2_blob_matrix);
    SetTransMatrix(&bio2_blob_matrix);
    bio2_blob_request.model = bio2_blob_models[task->state];
    bio2_next_packet = DrawEffectModel(&bio2_blob_request, battle_frame->depths, 12, bio2_next_packet);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_biora 801B0588 RunBio2FumeSource
 * WHAT IT DOES: Lets fumes rise from the ground round the target.
 * HOW: Starts one at a random place every fourth frame, with a size and a speed of its own, and ends after 20 frames.
 * Entry: nothing; the running task holds the target's place. Exit: nothing.
 */
void RunBio2FumeSource(void)
{
    Bio2Task *task;
    Bio2Task *fume;

    task = &BIO2_TASKS[current_effect_task];
    if (!battle_paused) {
        if (!(task->frame % 4)) {
            fume = &BIO2_TASKS[StartEffectTask(RunBio2Fume)];
            fume->place.vx = task->place.vx + rand() % FUME_SPREAD - FUME_SPREAD / 2;
            fume->place.vy = 0;
            fume->place.vz = task->place.vz + rand() % FUME_SPREAD - FUME_SPREAD / 2;
            fume->size = rand() % 0x500 + 0x1000;
            fume->rise = rand() % 50 + 50;
        }
        task->frame++;
        if (task->frame >= 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_biora 801B0734 RunBio2Effect
 * WHAT IT DOES: Runs the spell at one target.
 * HOW: Four blobs come up in the first eight frames, one with each model, and a bubble every other frame until frame 20, all at random places
 *      round the target. The fumes start at frame 0. At frame 20 the battle is told of the hit and the task ends.
 * Entry: nothing; the running task holds the target and its place. Exit: nothing.
 */
void RunBio2Effect(void)
{
    SVECTOR unused;
    Bio2Task *task;
    Bio2Task *piece;

    task = &BIO2_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < BLOBS * 2 && !(task->frame % 2)) {
            piece = &BIO2_TASKS[StartEffectTask(RunBio2Blob)];
            piece->state = task->frame / 2;
            piece->place.vx = task->place.vx + rand() % BLOB_SPREAD - BLOB_SPREAD / 2;
            piece->place.vy = task->place.vy + rand() % BLOB_SPREAD - BLOB_SPREAD / 2;
            piece->place.vz = task->place.vz + rand() % BLOB_SPREAD - BLOB_SPREAD / 2;
        }
        if (task->frame >= 0 && task->frame < 20 && !(task->frame % 2)) {
            piece = &BIO2_TASKS[StartEffectTask(RunBio2Bubble)];
            piece->place.vx = task->place.vx + rand() % BUBBLE_SPREAD - BUBBLE_SPREAD / 2;
            piece->place.vy = task->place.vy + rand() % BUBBLE_SPREAD - BUBBLE_SPREAD / 2;
            piece->place.vz = task->place.vz + rand() % BUBBLE_SPREAD - BUBBLE_SPREAD / 2;
            piece->size = rand() % 0x1000 + 0x1000;
        }
        if (task->frame == 0) {
            BIO2_TASKS[StartEffectTask(RunBio2FumeSource)].place = task->place;
        }
        if (task->frame == HIT_FRAME) {
            ShowTargetHit(task->target);
        }
        if (task->frame == HIT_FRAME) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_biora 801B0A94 StartBio2OnTarget
 * WHAT IT DOES: Starts the spell at one target.
 * HOW: The task gets the middle of the target's body as its place. The sound comes from the middle of the picture.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartBio2OnTarget(s32 target, s32 attacker)
{
    Bio2Task *task;

    task = &BIO2_TASKS[StartEffectTask(RunBio2Effect)];
    task->target = target;
    task->attacker = attacker;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    PlayEffectSound(32, 64, 90);
}

/*
 * @routine m_biora 801B0B90 StartBio2
 * WHAT IT DOES: Starts the spell.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start the spell at every target in turn, four
 *      frames apart.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartBio2(s32 targets, s32 attacker)
{
    EffectTexturesLoad(bio2_textures, 0, 0, 0);
    StartEffectTask(Bio2PacketBufferTask);
    ForEachTarget(targets, attacker, 4, StartBio2OnTarget);
}
