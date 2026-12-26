/* The enemy skill ????: a model falls on the target and throws up dust. */
#include "question_marks.h"

#define MODEL_TURN 2750
#define MODEL_SIZE 3510
#define DUST_SIZE 7021
#define FALL_FRAMES 6

/* The task of the model that falls. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: on the ground */
    s16 size;                   /* 0C */
    s16 unk0E;                  /* 0E */
    s16 height;                 /* 10: over the ground, less than 0 */
    s16 heightStep;             /* 12 */
    u8 unk14[0xC];              /* 14 */
} FallingModelTask;

/* The task of one cloud of dust, and the one that starts the clouds. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 size;                   /* 0C */
    s16 unk0E;                  /* 0E */
    s16 stepX;                  /* 10 */
    s16 stepZ;                  /* 12 */
    u8 unk14[0xC];              /* 14 */
} DustTask;

extern u8 question_marks_textures[];
extern s32 question_marks_model[];
extern SpriteFrameRequest question_marks_dust_request;
extern void *question_marks_packet_pointer;
extern MovingEffectTask *question_marks_packet_task;
extern s32 question_marks_target;

extern void QuestionMarksPacketBufferTask(void);

/*
 * @routine m_hatena 801B0A90 DropQuestionMarks
 * WHAT IT DOES: Drops the model of the skill ???? on the target, draws it and shows the hit.
 * HOW: The model falls for 6 frames and then the sound of the blow plays. The hit is shown at frame 18 and the task ends at 24.
 * Entry: nothing; the running task holds the model. Exit: the packet pointer moves on.
 */
void DropQuestionMarks(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    FallingModelTask *task;
    ModelDrawWork *work;

    task = (FallingModelTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = MODEL_TURN;
    turn.vz = 0;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy + task->height;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    work = (ModelDrawWork *)0x1F800000;
    work->model = question_marks_model;
    work->order = battle_frame->depths;
    work->depthShift = 12;
    work->packet = question_marks_packet_pointer;
    question_marks_packet_pointer = DrawQuestionMarksModel(work);
    if (task->frame >= 24) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 18) {
            ShowTargetHit(question_marks_target);
        }
        if (task->frame < FALL_FRAMES) {
            task->height += task->heightStep;
        }
        if (task->frame == FALL_FRAMES) {
            PlayEffectSound(32, GetSoundPan(&task->place), 166);
        }
        task->frame++;
    }
}

/*
 * @routine m_hatena 801B0C50 DrawQuestionMarksDust
 * WHAT IT DOES: Draws one cloud of dust of the skill ???? and moves it.
 * HOW: Shows one picture of the sprite each frame and ends at frame 11.
 * Entry: nothing; the running task holds the cloud. Exit: the packet pointer moves on.
 */
void DrawQuestionMarksDust(void)
{
    DustTask *task;

    task = (DustTask *)&effect_tasks[current_effect_task];
    question_marks_dust_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, task->size, 0);
    question_marks_packet_pointer = DrawEffectSpriteFrame(&question_marks_dust_request, battle_frame->depths, 12, question_marks_packet_pointer);
    if (task->frame >= 11) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->place.vx += task->stepX;
        task->place.vz += task->stepZ;
        task->frame++;
    }
}

/*
 * @routine m_hatena 801B0D2C StartQuestionMarksDust
 * WHAT IT DOES: Throws up dust when the model of the skill ???? lands.
 * HOW: Frames 6 to 9 each start 20 clouds in random level directions, 600 to 999 from the middle, that drift outwards. The task ends at frame 24.
 * Entry: nothing; the running task holds the place and the size of a cloud. Exit: nothing.
 */
void StartQuestionMarksDust(void)
{
    VECTOR way;
    DustTask *task;
    DustTask *cloud;
    s32 distance;
    s32 speed;
    s32 i;

    task = (DustTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 6 && task->frame <= 9) {
            for (i = 0; i < 20; i++) {
                cloud = (DustTask *)&effect_tasks[StartEffectTask(DrawQuestionMarksDust)];
                way.vx = rand() % 1800 - 900;
                way.vy = 0;
                way.vz = rand() % 1800 - 900;
                VectorNormal(&way, &way);
                distance = rand() % 400 + 600;
                cloud->place.vx = task->place.vx + (distance * way.vx >> 12);
                cloud->place.vy = 0;
                cloud->place.vz = task->place.vz + (distance * way.vz >> 12);
                cloud->size = task->size;
                speed = rand() % 32 + 100;
                cloud->stepX = speed * way.vx >> 12;
                cloud->stepZ = speed * way.vz >> 12;
            }
        }
        if (task->frame >= 24) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hatena 801B0F60 SetUpQuestionMarks
 * WHAT IT DOES: Sets up the two tasks of the skill ????: the model that falls on the target and the dust.
 * HOW: Ends itself at once. Both stand on the ground under the target; the model begins 3500 above it and falls by 583 a frame.
 * Entry: nothing; the target is kept in a global. Exit: nothing.
 */
void SetUpQuestionMarks(void)
{
    FallingModelTask *model;
    DustTask *dust;

    model = (FallingModelTask *)&effect_tasks[current_effect_task];
    model->state = -1;
    model = (FallingModelTask *)&effect_tasks[StartEffectTask(DropQuestionMarks)];
    GetActorBonePosition(question_marks_target, battleModels[question_marks_target].centerPart, &model->place);
    model->place.vy = 0;
    model->size = MODEL_SIZE;
    model->height = -3500;
    model->heightStep = 583;
    dust = (DustTask *)&effect_tasks[StartEffectTask(StartQuestionMarksDust)];
    dust->place = model->place;
    dust->size = DUST_SIZE;
}

/*
 * @routine m_hatena 801B105C BeginQuestionMarks
 * WHAT IT DOES: Starts the tasks of the skill ????, takes its target and plays its sound.
 * HOW: The first task changes the packet buffer each frame. The first actor of the mask is the target.
 * Entry: the mask of the targets. Exit: the task of the packet buffer, the target.
 */
void BeginQuestionMarks(s32 targets)
{
    s32 i;
    s32 found;

    question_marks_packet_task = &effect_tasks[StartEffectTask(QuestionMarksPacketBufferTask)];
    EffectTexturesLoad(question_marks_textures, 0, 0, 0);
    for (i = 0, found = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            found++;
            if (found == 1) {
                question_marks_target = i;
            }
        }
    }
    StartEffectTask(SetUpQuestionMarks);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 133);
}
