/* The hammer out of the toy box: it grows beside the targets, swings down on all of them and throws up dust. */
#include "toy_box.h"

#define HAMMER_SIZE 1728
#define GROW_FRAMES 8

/*
 * @routine m_toybox 801B04EC DrawToyBoxHammerTask
 * WHAT IT DOES: Draws the hammer, swings it down and shows the hit on every target.
 * HOW: It stands to the side of the targets, a quarter turn from the way to the attacker. It grows for 8 frames, swings by a quarter turn in frames
 *      10 to 13, shows the hits in frame 16 and ends in frame 26. The request for its model is made in the fast RAM.
 * Entry: nothing; the running task holds the hammer. Exit: the packet pointer moves on.
 */
void DrawToyBoxHammerTask(void)
{
    SVECTOR turn;
    SVECTOR sideTurn;
    SVECTOR offset;
    MATRIX hammer;
    MATRIX side;
    VECTOR scale;
    ToyHammerTask *task;
    ModelDrawRequest *request;
    s32 actor;

    task = (ToyHammerTask *)&effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = task->swing;
    RotMatrix(&turn, &hammer);
    offset.vx = task->distance;
    offset.vy = 0;
    offset.vz = 0;
    sideTurn.vx = 0;
    sideTurn.vy = task->side + 0x400;
    sideTurn.vz = 0;
    RotMatrix(&sideTurn, &side);
    MulMatrix0(&side, &hammer, &hammer);
    ApplyMatrix(&side, &offset, (VECTOR *)hammer.t);
    hammer.t[0] += task->place.vx;
    hammer.t[1] += task->place.vy - task->height;
    hammer.t[2] += task->place.vz;
    scale.vx = scale.vy = scale.vz = task->size;
    ScaleMatrix(&hammer, &scale);
    CompMatrix(&battle_camera_matrix, &hammer, &hammer);
    SetRotMatrix(&hammer);
    SetTransMatrix(&hammer);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = toy_box_hammer_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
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
        if (task->frame >= 10 && task->frame < 14) {
            task->swing += task->swingStep;
        }
        if (task->frame < GROW_FRAMES) {
            task->size += task->growth;
        }
        task->frame++;
    }
}

/*
 * @routine m_toybox 801B0B1C StartToyBoxHammerPuffsTask
 * WHAT IT DOES: Throws up dust when the hammer comes down.
 * HOW: Frames 14 to 17 each start twelve puffs in random level directions, on a ring round the middle of the targets, that drift outwards. The
 *      task ends in frame 26.
 * Entry: nothing; the running task holds the ring, the size and the speed. Exit: nothing.
 */
void StartToyBoxHammerPuffsTask(void)
{
    VECTOR way;
    ToyDustTask *task;
    ToyPuffTask *puff;
    s32 distance;
    s32 speed;
    s32 i;

    task = (ToyDustTask *)&effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 14 && task->frame <= 17) {
            for (i = 0; i < 12; i++) {
                puff = (ToyPuffTask *)&effect_tasks[StartEffectTask(DrawToyBoxHammerPuffTask)];
                way.vx = rand() % 0x1000 - 0x800;
                way.vy = 0;
                way.vz = rand() % 0x1000 - 0x800;
                VectorNormal(&way, &way);
                distance = task->radius - task->spread + rand() % (task->spread * 2);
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
 * @routine m_toybox 801B0F40 SetUpToyBoxHammerTask
 * WHAT IT DOES: Sets the hammer up between the targets, with its dust and its sound.
 * HOW: The way to the attacker is an angle from a fixed axis; it is negative when the two turn the other way round. The task ends itself.
 * Entry: nothing; the targets and the attacker are kept. Exit: nothing.
 */
void SetUpToyBoxHammerTask(void)
{
    SVECTOR middle;
    VECTOR way;
    VECTOR axis;
    ShownEffectTask *task;
    s32 angle;

    task = RUNNING_TASK;
    task->state = -1;
    GetTargetsCentre(toy_box_targets, &middle);
    middle.vy = 0;
    GetActorBonePosition(toy_box_attacker, battleModels[toy_box_attacker].centerPart, &toy_box_attacker_place);
    way.vx = toy_box_attacker_place.vx - middle.vx;
    way.vy = 0;
    way.vz = toy_box_attacker_place.vz - middle.vz;
    VectorNormal(&way, &way);
    angle = AngleBetweenVectors(&toy_box_hammer_axis, &way, &axis);
    if (axis.vy < 0) {
        angle = -angle;
    }
    task = START_TASK(DrawToyBoxHammerTask);
    task->place = middle;
    task->stepX = 0;
    task->stepY = -256;
    task->stepZ = angle;
    task->valueB = 0;
    task->valueC = (HAMMER_SIZE << 12) / 750 / GROW_FRAMES;
    task->stepC = HAMMER_SIZE * 750 / 650;
    task->valueD = HAMMER_SIZE * 750 / 900;
    task = START_TASK(StartToyBoxHammerPuffsTask);
    task->place = middle;
    task->stepX = LARGEST_DUST / 2;
    task->stepY = LARGEST_DUST / 4;
    task->valueB = (LARGEST_DUST << 12) / 350;
    task->valueC = LARGEST_DUST * 55 / 600;
    PlayEffectSound(32, GetTargetsSoundPan(toy_box_targets), 164);
}
