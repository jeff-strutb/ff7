/* Trine: two shapes turn against each other over the targets while the stage goes dark. */
#include "../m_raise/spell_calls.h"

/* The request for the model is made afresh in the fast RAM each time. */
#define FAST_REQUEST ((ModelDrawRequest *)0x1F800000)

/* What the size grows by in each of the first 18 frames, to end at width / 750 of the model's own size. */
#define GROW_FRAMES 18
#define GROWTH(width) (((width) << 12) / 750 / GROW_FRAMES)

#define FADE_FRAME 44
#define LAST_FRAME 60

/* The colour the stage fades to, and how far. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all the way */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

extern u8 trine_textures[];
extern s32 trine_model[];
extern void *trine_packet_pointer;
extern s32 *trine_packet_buffer_task;
extern s32 trine_targets;

extern void TrinePacketBufferTask(void);

/*
 * @routine m_trainn 801B0074 RunTrineLargeModel
 * WHAT IT DOES: Draws Trine's large shape, darkens the stage and tells the battle of the hits.
 * HOW: The shape turns about two axes, grows for 18 frames and gets darker from frame 44 on. The stage fades to dark yellow in the first
 *      eight frames and back in the last eight. In frame 49 every target is hit. The task ends in frame 60.
 * Entry: nothing; the running task holds the place, the three angles in stepX, stepZ and valueC, each followed by how fast it grows, and
 *        the size in valueD. Exit: the packet pointer moves on; the stage's colour and level.
 */
void RunTrineLargeModel(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;
    s16 level;
    s32 i;

    task = RUNNING_TASK;
    turn.vx = task->stepX;
    turn.vy = task->stepZ;
    turn.vz = task->valueC;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = FAST_REQUEST;
    request->model = trine_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= FADE_FRAME) {
        request->fade -= (task->frame - FADE_FRAME) * 10;
        if (request->fade < 0) {
            request->fade = 0;
        }
    }
    DRAW_MODEL(request, trine_packet_pointer);
    if (task->frame < 8) {
        STAGE_FADE->red = STAGE_FADE->green = 48;
        STAGE_FADE->blue = 0;
        level = task->frame * 384;
    } else if (task->frame >= 52) {
        level = 0xC00 - (task->frame - 52) * 384;
        if (level < 0) {
            level = 0;
        }
    } else {
        level = 0xC00;
    }
    if (task->frame >= LAST_FRAME) {
        level = 0;
        STAGE_FADE->red = STAGE_FADE->green = level;
        task->state = -1;
    }
    STAGE_FADE->level = level;
    if (!battle_paused) {
        if (task->frame == 49) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & trine_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        if (task->frame < GROW_FRAMES) {
            task->valueD += task->stepD;
        }
        task->frame++;
    }
}

/*
 * @routine m_trainn 801B0354 DrawTrineSmallModel
 * WHAT IT DOES: Draws Trine's small shape.
 * HOW: The same model as the large one, which turns the other way. It grows for 18 frames, gets darker from frame 44 on and ends in frame 60.
 * Entry: nothing; the running task holds the place, the three angles in stepX, stepZ and valueC, each followed by how fast it grows, and
 *        the size in valueD. Exit: the packet pointer moves on.
 */
void DrawTrineSmallModel(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *task;
    ModelDrawRequest *request;

    task = RUNNING_TASK;
    turn.vx = task->stepX;
    turn.vy = task->stepZ;
    turn.vz = task->valueC;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = FAST_REQUEST;
    request->model = trine_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (task->frame >= FADE_FRAME) {
        request->fade -= (task->frame - FADE_FRAME) * 10;
        if (request->fade < 0) {
            request->fade = 0;
        }
    }
    DRAW_MODEL(request, trine_packet_pointer);
    if (task->frame >= LAST_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepX += task->stepY;
        task->stepZ += task->valueB;
        task->valueC += task->stepC;
        if (task->frame < GROW_FRAMES) {
            task->valueD += task->stepD;
        }
        task->frame++;
    }
}

/*
 * @routine m_trainn 801B054C SetUpTrine
 * WHAT IT DOES: Puts Trine's two shapes over the targets.
 * HOW: A task that ends at once. Both shapes stand 896 above the middle of the targets and turn opposite ways; one grows to more than
 *      twice the size of the other.
 * Entry: nothing. Exit: nothing.
 */
void SetUpTrine(void)
{
    ShownEffectTask *task;
    ShownEffectTask *small;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(RunTrineLargeModel);
    GetTargetsCentre(trine_targets, &task->place);
    task->place.vy = -896;
    task->stepX = 0;
    task->stepY = -40;
    task->stepZ = 0;
    task->valueB = 8;
    task->valueC = 0;
    task->stepC = -40;
    task->valueD = 0;
    task->stepD = GROWTH(1728);
    small = START_TASK(DrawTrineSmallModel);
    small->place = task->place;
    small->stepX = 0;
    small->stepY = 40;
    small->stepZ = 0;
    small->valueB = -8;
    small->valueC = 0;
    small->stepC = 40;
    small->valueD = 0;
    small->stepD = GROWTH(720);
}

/*
 * @routine m_trainn 801B0658 BeginTrine
 * WHAT IT DOES: Begins Trine.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that places the shapes and plays the sound.
 * Entry: the targets as bits. Exit: they are kept in a global.
 */
void BeginTrine(s32 targets)
{
    trine_packet_buffer_task = (s32 *)&effect_tasks[StartEffectTask(TrinePacketBufferTask)];
    EffectTexturesLoad(trine_textures, 0, 0, 0);
    StartEffectTask(SetUpTrine);
    trine_targets = targets;
    PlayEffectSound(32, GetTargetsSoundPan(targets), 160);
}
