/* The things out of the toy box that fall on the targets: a question mark, a fat chocobo and a Hell House. */
#include "toy_box.h"

#define DROP_HEIGHT 3500
#define DROP_SPEED 583                  /* a sixth of the height */
#define DRAW_FLAG_100 0x100             /* not known */

/*
 * @routine m_toybox 801B075C DropToyBoxModelTask
 * WHAT IT DOES: Drops one thing on the targets and shows the hit on each of them.
 * HOW: It falls for six frames, makes its sound on the ground, shows the hits in frame 16 and ends in frame 26. The request for its model is made in
 *      the fast RAM.
 * Entry: nothing; the running task holds the thing, a global its model. Exit: the packet pointer moves on.
 */
void DropToyBoxModelTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ToyDropTask *task;
    ModelDrawRequest *request;
    s32 actor;

    task = (ToyDropTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->turn;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy + task->height;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->flags = DRAW_OWN_SHADE | DRAW_FLAG_100;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    request->model = toy_box_falling_model;
    toy_box_packet = DrawEffectModel(request, battle_frame->depths, 12, toy_box_packet);
    if (task->frame >= END_FRAME) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == HIT_FRAME) {
            for (actor = 0; actor < ACTORS; actor++) {
                if (1 << actor & toy_box_targets) {
                    ShowTargetHit(actor);
                }
            }
        }
        if (task->frame < DROP_FRAMES) {
            task->height += task->speed;
        }
        if (task->frame == DROP_FRAMES) {
            PlayEffectSound(32, GetSoundPan(&task->place), 166);
        }
        task->frame++;
    }
}

/*
 * @routine m_toybox 801B0A40 DrawToyBoxDropPuffTask
 * WHAT IT DOES: Draws one puff of dust that a fallen thing threw up, and moves it.
 * HOW: An animated sprite of twelve pictures that faces the camera.
 * Entry: nothing; the running task holds the puff. Exit: the packet pointer moves on.
 */
void DrawToyBoxDropPuffTask(void)
{
    ToyPuffTask *task;

    task = (ToyPuffTask *)&effect_tasks[current_effect_task];
    toy_box_drop_puff_request.frame = task->frame;
    PlaceScaledBillboard(&task->place, task->size, 0);
    toy_box_packet = DrawEffectSpriteFrame(&toy_box_drop_puff_request, battle_frame->depths, 12, toy_box_packet);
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
 * @routine m_toybox 801B0D30 StartToyBoxDropPuffsTask
 * WHAT IT DOES: Throws up dust when a thing has fallen.
 * HOW: Frames 6 to 9 each start twelve puffs in random level directions, between two rings round the middle of the targets, that drift
 *      outwards. The task ends in frame 26.
 * Entry: nothing; the running task holds the rings, the size and the speed. Exit: nothing.
 */
void StartToyBoxDropPuffsTask(void)
{
    VECTOR way;
    ToyDustTask *task;
    ToyPuffTask *puff;
    s32 distance;
    s32 speed;
    s32 i;

    task = (ToyDustTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= DROP_FRAMES && task->frame <= DROP_FRAMES + 3) {
            for (i = 0; i < 12; i++) {
                puff = (ToyPuffTask *)&effect_tasks[StartEffectTask(DrawToyBoxDropPuffTask)];
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = 0;
                way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&way, &way);
                distance = task->spread + rand() % (task->radius - task->spread + 100);
                puff->place.vx = task->place.vx + (distance * way.vx >> 12);
                puff->place.vy = task->place.vy;
                puff->place.vz = task->place.vz + (distance * way.vz >> 12);
                puff->size = task->puffSize;
                speed = task->speed + rand() % 32;
                puff->stepX = speed * way.vx >> 12;
                puff->stepZ = speed * way.vz >> 12;
            }
        }
        if (task->frame >= END_FRAME) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_toybox 801B111C SetUpToyBoxQuestionTask
 * WHAT IT DOES: Drops the question mark on the middle of the targets, with its dust and its sound.
 * HOW: It is turned at random. The task ends itself.
 * Entry: nothing; the targets are kept. Exit: nothing.
 */
void SetUpToyBoxQuestionTask(void)
{
    SVECTOR middle;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    task->state = -1;
    GetTargetsCentre(toy_box_targets, &middle);
    middle.vy = 0;
    task = START_TASK(DropToyBoxModelTask);
    task->place = middle;
    task->stepX = rand() % 0x1000;
    task->valueB = (1700 << 12) / 1050;
    task->stepC = -DROP_HEIGHT;
    task->valueD = DROP_SPEED;
    toy_box_falling_model = toy_box_question_model;
    task = START_TASK(StartToyBoxDropPuffsTask);
    task->place = middle;
    task->stepX = 2600;
    task->stepY = 1700;
    task->valueB = (LARGEST_DUST << 12) / 350;
    task->valueC = LARGEST_DUST * 100 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toy_box_targets), 133);
}

/*
 * @routine m_toybox 801B1278 SetUpToyBoxFatChocoboTask
 * WHAT IT DOES: Drops the fat chocobo on the middle of the targets, with its dust and its sound.
 * HOW: It is turned at random. The task ends itself.
 * Entry: nothing; the targets are kept. Exit: nothing.
 */
void SetUpToyBoxFatChocoboTask(void)
{
    SVECTOR middle;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    task->state = -1;
    GetTargetsCentre(toy_box_targets, &middle);
    middle.vy = 0;
    task = START_TASK(DropToyBoxModelTask);
    task->place = middle;
    task->stepX = rand() % 0x1000;
    task->valueB = (1500 << 12) / 1400;
    task->stepC = -DROP_HEIGHT;
    task->valueD = DROP_SPEED;
    toy_box_falling_model = toy_box_chocobo_model;
    task = START_TASK(StartToyBoxDropPuffsTask);
    task->place = middle;
    task->stepX = 2300;
    task->stepY = 1400;
    task->valueB = (LARGEST_DUST << 12) / 350;
    task->valueC = LARGEST_DUST * 100 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toy_box_targets), 133);
}

/*
 * @routine m_toybox 801B13D4 SetUpToyBoxHellHouseTask
 * WHAT IT DOES: Drops the Hell House on the middle of the targets, with its dust and its sound.
 * HOW: It is turned at random. It is smaller than the others, and so is its dust. The task ends itself.
 * Entry: nothing; the targets are kept. Exit: nothing.
 */
void SetUpToyBoxHellHouseTask(void)
{
    SVECTOR middle;
    ShownEffectTask *task;

    task = RUNNING_TASK;
    task->state = -1;
    GetTargetsCentre(toy_box_targets, &middle);
    middle.vy = 0;
    task = START_TASK(DropToyBoxModelTask);
    task->place = middle;
    task->stepX = rand() % 0x1000;
    task->valueB = (900 << 12) / 800;
    task->stepC = -DROP_HEIGHT;
    task->valueD = DROP_SPEED;
    toy_box_falling_model = toy_box_house_model;
    task = START_TASK(StartToyBoxDropPuffsTask);
    task->place = middle;
    task->stepX = 1400;
    task->stepY = 900;
    task->valueB = (900 << 12) / 350;
    task->valueC = 900 * 100 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toy_box_targets), 133);
}
