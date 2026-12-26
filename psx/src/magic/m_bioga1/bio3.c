/* Bio3 on single targets: a mass of slime swells over the target, blobs of it wobble around, and fumes rise. */
#include "../m_hado/attack_effects.h"

#define BLOBS 4
#define SHAPES 16                       /* of the mass, one for each frame */
#define SHAPE_POINTS 326
#define FADE_ROWS 15
#define FADE_COLOURS 16
#define MOST_SCALE 0x7FFF               /* what a matrix can hold */
#define HIT_FRAME 30

/* The frames in which a blob and the mass come, stay and go. */
#define BLOB_COMES 5
#define MASS_COMES 10
#define STAYS 20
#define GOES 10

typedef struct {
    s16 state;                  /* 00: -1 ends the task; of a blob its number */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    s16 size;                   /* 10: 0x1000 is 1 */
    s16 rise;                   /* 12: how far a fume goes up in a frame */
    s16 unk14[6];               /* 14 */
} Bio3Task;

#define BIO3_TASK(number) ((Bio3Task *)&effect_tasks[number])

extern u8 actionEffectWaiting;
extern u8 bio3_textures[];
extern u16 bio3_fade_colours[];
extern SVECTOR bio3_mass_points[SHAPE_POINTS];
extern SVECTOR *bio3_mass_shapes[SHAPES];
extern ModelDrawRequest bio3_blob_request;
extern s32 *bio3_blob_models[BLOBS];
extern s32 *bio3_blob_rest_models[BLOBS];
extern MATRIX bio3_blob_matrix;
extern ModelDrawRequest bio3_mass_request;
extern MATRIX bio3_mass_matrix;
extern u16 bio3_fade_rows[FADE_ROWS][FADE_COLOURS];
extern u8 bio3_packet_buffer[];
extern void *bio3_packet_pointer;

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *m);
extern s32 GetActorScaledRadius(s32 actor);

extern void RunBio3Fume(void);

/*
 * @routine m_bioga1 801B0020 RunBio3Blob
 * WHAT IT DOES: Draws one blob of slime that wobbles.
 * HOW: Its width and height swing round 1.125, each at its own speed, so it is never round. A wave runs over its points and moves them sideways from
 *      their places in a second copy of the model. It grows in 5 frames, stays for 20 and shrinks in 10. While the battle is paused it is drawn but
 *      does not go on.
 * Entry: nothing; the running task holds the place, the size and, where others have their state, the number of the blob. Exit: the packet pointer
 *        moves on.
 */
void RunBio3Blob(void)
{
    Bio3Task *blob;
    SVECTOR *points;
    SVECTOR *rest;
    s32 frame;
    s32 count;
    s32 scale;
    s32 i;

    blob = BIO3_TASK(current_effect_task);
    bio3_blob_matrix.m[0][0] = (rsin((blob->frame + blob->state * 3) * 273) * 512 >> 12) + 0x1200;
    bio3_blob_matrix.m[1][1] = (rsin((blob->frame + blob->state * 3) * 409) * 512 >> 12) + 0x1200;
    frame = blob->frame;
    if (frame < BLOB_COMES) {
        bio3_blob_matrix.m[0][0] = bio3_blob_matrix.m[0][0] * blob->frame / BLOB_COMES;
        bio3_blob_matrix.m[1][1] = bio3_blob_matrix.m[1][1] * blob->frame / BLOB_COMES;
    } else {
        frame -= BLOB_COMES;
        if (frame >= STAYS) {
            frame -= STAYS;
            if (frame < GOES) {
                bio3_blob_matrix.m[0][0] = bio3_blob_matrix.m[0][0] * (GOES - frame) / GOES;
                bio3_blob_matrix.m[1][1] = bio3_blob_matrix.m[1][1] * (GOES - frame) / GOES;
            } else {
                blob->state = -1;
                return;
            }
        }
    }
    scale = bio3_blob_matrix.m[0][0] * blob->size >> 12;
    bio3_blob_matrix.m[0][0] = scale <= MOST_SCALE ? scale : MOST_SCALE;
    scale = bio3_blob_matrix.m[1][1] * blob->size >> 12;
    bio3_blob_matrix.m[1][1] = scale <= MOST_SCALE ? scale : MOST_SCALE;
    points = (SVECTOR *)(bio3_blob_models[blob->state] + 1);
    rest = (SVECTOR *)(bio3_blob_rest_models[blob->state] + 1);
    count = *bio3_blob_models[blob->state] / 8;
    for (i = 0; i < count; i++) {
        points[i].vx = rest[i].vx + (rsin(i * 500 + blob->frame * 300) * 50 >> 12);
        points[i].vy = rest[i].vy + (rcos(0) * 0 >> 12);
    }
    PlaceBillboard(&blob->place, 0, &bio3_blob_matrix);
    SetRotMatrix(&bio3_blob_matrix);
    SetTransMatrix(&bio3_blob_matrix);
    bio3_blob_request.model = bio3_blob_models[blob->state];
    bio3_packet_pointer = DrawEffectModel(&bio3_blob_request, battle_frame->depths, 12, bio3_packet_pointer);
    if (!battle_paused) {
        blob->frame++;
    }
}

/*
 * @routine m_bioga1 801B03B0 RunBio3Mass
 * WHAT IT DOES: Draws the mass of slime over the target.
 * HOW: Its points come from a list of 16 shapes, a new one in every frame. Its size swings a little; it grows in 10 frames, stays for 20 and shrinks
 *      in 10. While the battle is paused it is drawn but keeps its shape.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void RunBio3Mass(void)
{
    Bio3Task *mass;
    MATRIX *matrix;
    VECTOR *scale;
    SVECTOR *from;
    SVECTOR *to;
    s32 unused[2];              /* never touched, but it takes its place on the stack */
    s32 frame;
    s32 size;
    s32 grown;
    s32 bounded;
    s32 now;
    s32 i;

    matrix = (MATRIX *)0x1F800000;
    scale = (VECTOR *)(matrix + 1);
    mass = BIO3_TASK(current_effect_task);
    size = (rsin(mass->frame * 273) * 256 >> 13) + 0xE80;
    frame = mass->frame;
    if (frame < MASS_COMES) {
        grown = frame * 0x1000 / MASS_COMES;
    } else {
        frame -= MASS_COMES;
        if (frame < STAYS) {
            grown = 0x1000;
        } else {
            frame -= STAYS;
            if (frame < GOES) {
                grown = frame * -0x1000 / GOES + 0x1000;
            } else {
                mass->state = -1;
                return;
            }
        }
    }
    bounded = (size * grown >> 12) * mass->size >> 12;
    if (bounded > MOST_SCALE) {
        bounded = MOST_SCALE;
    }
    scale->vx = scale->vy = scale->vz = bounded;
    if (!battle_paused) {
        for (i = 0, to = bio3_mass_points, from = bio3_mass_shapes[mass->frame & (SHAPES - 1)]; i < SHAPE_POINTS; i++) {
            *to = *from;
            to++;
            from++;
        }
    }
    bio3_mass_matrix.t[0] = mass->place.vx;
    bio3_mass_matrix.t[1] = mass->place.vy;
    bio3_mass_matrix.t[2] = mass->place.vz;
    CompMatrix(&battle_camera_matrix, &bio3_mass_matrix, matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    bio3_packet_pointer = DrawEffectModel(&bio3_mass_request, battle_frame->depths, 12, bio3_packet_pointer);
    if (!battle_paused) {
        /* Both ways are the same. The original still works out the product that the remainder by 15 begins with. */
        now = mass->frame;
        if (now * 4 % 15 == 0) {
            mass->frame = now + 1;
        } else {
            mass->frame = now + 1;
        }
    }
}

/*
 * @routine m_bioga1 801B0778 RunBio3FumeSource
 * WHAT IT DOES: Lets the fumes rise around the target.
 * HOW: One cloud on the ground in each of 30 frames, at a random place, with a random size and speed. The place and the size grow with the target's
 *      body. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the place and the size. Exit: nothing.
 */
void RunBio3FumeSource(void)
{
    Bio3Task *task;
    Bio3Task *fume;
    s32 size;

    task = BIO3_TASK(current_effect_task);
    if (!battle_paused) {
        fume = BIO3_TASK(StartEffectTask(RunBio3Fume));
        fume->place.vx = task->place.vx + ((rand() % 2000 - 1000) * task->size >> 12);
        fume->place.vy = 0;
        fume->place.vz = task->place.vz + ((rand() % 2000 - 1000) * task->size >> 12);
        size = (rand() % 0xA00 + 0x1000) * task->size >> 12;
        fume->size = size <= MOST_SCALE ? size : MOST_SCALE;
        fume->rise = rand() % 140 + 10;
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_bioga1 801B0958 RunBio3Effect
 * WHAT IT DOES: Runs Bio3 on one target frame by frame.
 * HOW: The first frame starts the mass and the fumes. The frames 0, 2, 4 and 6 start a blob each, up to 1024 from the target's middle. Frame 30 tells
 *      the battle of the hit and ends the task. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the target, its middle and its size. Exit: nothing.
 */
void RunBio3Effect(void)
{
    Bio3Task *task;
    Bio3Task *made;

    task = BIO3_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            made = BIO3_TASK(StartEffectTask(RunBio3Mass));
            made->place = task->place;
            made->size = task->size;
        }
        if (task->frame >= 0 && task->frame < BLOBS * 2 && task->frame % 2 == 0) {
            made = BIO3_TASK(StartEffectTask(RunBio3Blob));
            made->state = task->frame / 2;
            made->place.vx = task->place.vx + rand() % 0x800 - 0x400;
            made->place.vy = task->place.vy + rand() % 0x800 - 0x400;
            made->place.vz = task->place.vz + rand() % 0x800 - 0x400;
            made->size = task->size;
        }
        if (task->frame == 0) {
            made = BIO3_TASK(StartEffectTask(RunBio3FumeSource));
            made->place = task->place;
            made->size = task->size;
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
 * @routine m_bioga1 801B0B94 StartBio3OnTarget
 * WHAT IT DOES: Starts Bio3 on one target.
 * HOW: The task takes the target's middle and the size of its body.
 * Entry: the target. Exit: nothing.
 */
void StartBio3OnTarget(s32 target)
{
    Bio3Task *task;

    task = BIO3_TASK(StartEffectTask(RunBio3Effect));
    task->target = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->size = GetActorScaledRadius(target);
}

/*
 * @routine m_bioga1 801B0C24 Bio3PacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. The second buffer is the place of the textures, which are not
 *      needed any more once they are loaded. It ends itself when fewer than two effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void Bio3PacketBufferTask(void)
{
    Bio3Task *task;

    task = BIO3_TASK(current_effect_task);
    bio3_packet_pointer = task->frame == 0 ? bio3_packet_buffer : bio3_textures;
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_bioga1 801B0C8C StartBio3Effect
 * WHAT IT DOES: Starts Bio3 on its targets.
 * HOW: When the effect does not wait for its data any more, it loads the textures. Before that it makes 15 palettes from the first one of the
 *      textures, each moved on by one more colour with the darkest colour behind; nothing is known to read them. Then it starts all targets in the
 *      same frame and plays the sound from their direction.
 * Entry: the targets as bits, the number of the action. Exit: nothing.
 */
void StartBio3Effect(s32 targets, s32 action)
{
    u16 *colours;
    s32 i, j;

    StartEffectTask(Bio3PacketBufferTask);
    if (!actionEffectWaiting) {
        colours = bio3_fade_colours;
        for (i = 0; i < FADE_ROWS; i++) {
            bio3_fade_rows[i][0] = 0;
            for (j = 1; j < FADE_COLOURS; j++) {
                if (j - i >= 2) {
                    bio3_fade_rows[i][j] = colours[j - i];
                } else {
                    bio3_fade_rows[i][j] = colours[1];
                }
            }
        }
        EffectTexturesLoad(bio3_textures, 0, 0, 0);
    }
    ForEachTarget(targets, action, 0, StartBio3OnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 90);
}
