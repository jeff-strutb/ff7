/* The enemy skill Dragon Force: rings of light close in on the target and open again while a light turns in the middle. */
#include "../m_dokufuki/battle_effect_calls.h"

#define RINGS 8
#define SHRINKING_RINGS 4

extern u8 dragon_force_textures[];
extern s32 dragon_force_light_model[];
extern SpriteFrameRequest dragon_force_light_request;
extern s32 *dragon_force_closing_models[];
extern s32 *dragon_force_opening_models[];
extern s16 dragon_force_ring_starts[];
extern void *dragon_force_packets;
extern MovingEffectTask *dragon_force_buffer_task;
extern s32 dragon_force_target;

extern void DragonForcePacketBufferTask(void);

/*
 * @routine m_dragonn 801B0074 DrawDragonForceFlatLight
 * WHAT IT DOES: Draws the turning light in the target's middle as a flat sprite.
 * HOW: Turned about the line of sight and laid a quarter of its size nearer to the camera. It grows for 12 frames, keeps its full size and
 *      shrinks from frame 40 on; it ends at 52. The model drawn by the next routine took its place: nothing is known to start this one.
 * Entry: nothing; the running task holds the place, the turn in stepX, the full size in stepZ and the size in valueC.
 * Exit: the packet pointer moves on.
 */
void DrawDragonForceFlatLight(void)
{
    ShownEffectTask *light;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    light = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = light->stepX;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = light->valueC;
    ScaleMatrix(&matrix, &scale);
    PlaceBillboard(&light->place, -(light->valueC >> 2), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_SPRITE(&dragon_force_light_request, dragon_force_packets);
    if (light->frame >= 52) {
        light->state = -1;
    }
    if (!battle_paused) {
        light->stepX += light->stepY;
        if (light->frame < 12) {
            light->valueC += light->valueB;
        } else if (light->frame >= 40) {
            light->valueC -= light->stepC;
        } else {
            light->valueC = light->stepZ;
        }
        light->frame++;
    }
}

/*
 * @routine m_dragonn 801B01D8 DrawDragonForceLight
 * WHAT IT DOES: Draws the turning light in the target's middle.
 * HOW: A half clear model, turned about the line of sight and laid a quarter of its size nearer to the camera. It grows for 12 frames, keeps its
 *      full size and shrinks from frame 40 on; it ends at 52.
 * Entry: nothing; the running task holds the place, the turn in stepX, the full size in stepZ and the size in valueC.
 * Exit: the packet pointer moves on.
 */
void DrawDragonForceLight(void)
{
    ShownEffectTask *light;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    light = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = light->stepX;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = light->valueC;
    ScaleMatrix(&matrix, &scale);
    PlaceBillboard(&light->place, -(light->valueC >> 2), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = dragon_force_light_model;
    FAST_REQUEST->flags = DRAW_HALF_CLEAR;
    FAST_REQUEST->fade = 0x80;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->texturePage = 0x20;
    FAST_REQUEST->palette = 0;
    DRAW_MODEL(FAST_REQUEST, dragon_force_packets);
    if (light->frame >= 52) {
        light->state = -1;
    }
    if (!battle_paused) {
        light->stepX += light->stepY;
        if (light->frame < 12) {
            light->valueC += light->valueB;
        } else if (light->frame >= 40) {
            light->valueC -= light->stepC;
        } else {
            light->valueC = light->stepZ;
        }
        light->frame++;
    }
}

/*
 * @routine m_dragonn 801B037C DrawDragonForceShrinking
 * WHAT IT DOES: Draws a ring of light that closes in on the target.
 * HOW: The ring turns about its axis and gets smaller. It comes out of the dark in the first 8 frames and ends at 12.
 * Entry: nothing; the running task holds the place, the turn in stepX, the size in stepZ and the model's number in valueD.
 * Exit: the packet pointer moves on.
 */
void DrawDragonForceShrinking(void)
{
    ShownEffectTask *ring;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    ring = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = ring->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    scale.vx = scale.vy = scale.vz = ring->stepZ;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = dragon_force_closing_models[ring->valueD];
    FAST_REQUEST->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    if (ring->frame < 8) {
        FAST_REQUEST->fade = 0x1000 - ring->frame * 512;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(FAST_REQUEST, dragon_force_packets);
    if (ring->frame >= 12) {
        ring->state = -1;
    }
    if (!battle_paused) {
        ring->stepX += ring->stepY;
        ring->stepZ -= ring->valueB;
        if (ring->stepZ < 0) {
            ring->stepZ = 0;
        }
        ring->frame++;
    }
}

/*
 * @routine m_dragonn 801B054C DrawDragonForceGrowing
 * WHAT IT DOES: Draws a ring of light that opens round the target.
 * HOW: The ring turns about its axis and gets larger. It goes dark from frame 4 on and ends at 12.
 * Entry: nothing; the running task holds the place, the turn in stepX, the size in stepZ and the model's number in valueD.
 * Exit: the packet pointer moves on.
 */
void DrawDragonForceGrowing(void)
{
    ShownEffectTask *ring;
    ModelDrawRequest *request;
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;

    ring = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = ring->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    scale.vx = scale.vy = scale.vz = ring->stepZ;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = FAST_REQUEST;
    request->model = dragon_force_opening_models[ring->valueD];
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (ring->frame >= 4) {
        request->fade = (ring->frame - 4) * 512;
        if (request->fade > 0x1000) {
            request->fade = 0x1000;
        }
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(request, dragon_force_packets);
    if (ring->frame >= 12) {
        ring->state = -1;
    }
    if (!battle_paused) {
        ring->stepX += ring->stepY;
        ring->stepZ += ring->valueB;
        ring->frame++;
    }
}

/*
 * @routine m_dragonn 801B0720 RunDragonForce
 * WHAT IT DOES: Runs Dragon Force frame by frame.
 * HOW: A table holds the frame each of the 8 rings starts at: four that close in, then four that open. Frame 55 tells the battle of the hit. It
 *      ends at 60.
 * Entry: nothing; the running task holds the place, the rings' values and how many have started in valueD. Exit: nothing.
 */
void RunDragonForce(void)
{
    ShownEffectTask *task;
    ShownEffectTask *ring;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == dragon_force_ring_starts[task->valueD] && task->valueD < RINGS) {
            if (task->valueD < SHRINKING_RINGS) {
                ring = START_TASK(DrawDragonForceShrinking);
                ring->place = task->place;
                ring->stepX = 0;
                ring->stepY = task->stepY;
                ring->stepZ = task->stepZ;
                ring->valueB = task->valueB;
                ring->valueD = task->valueD;
            } else {
                ring = START_TASK(DrawDragonForceGrowing);
                ring->place = task->place;
                ring->stepX = 0x200;
                ring->stepY = task->stepY;
                ring->stepZ = task->valueC;
                ring->valueB = task->stepC;
                ring->valueD = task->valueD - SHRINKING_RINGS;
            }
            task->valueD++;
        }
        if (task->frame == 55) {
            ShowTargetHit(dragon_force_target);
        }
        if (task->frame >= 60) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_dragonn 801B08E0 SetUpDragonForce
 * WHAT IT DOES: Sets up the rings and the light of Dragon Force.
 * HOW: One frame after the textures were loaded. Starts the task of the rings at the target's middle and the turning light at the same place.
 * Entry: nothing. Exit: two tasks more; the running one ends.
 */
void SetUpDragonForce(void)
{
    ShownEffectTask *task;
    ShownEffectTask *light;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(RunDragonForce);
    GetActorBonePosition(dragon_force_target, battleModels[dragon_force_target].centerPart, &task->place);
    task->stepX = 0;
    task->stepY = -288;
    task->stepZ = 0x1000;
    task->valueB = task->stepZ / 12;
    task->valueC = 0;
    task->stepC = task->stepZ / 12;
    task->valueD = 0;
    light = START_TASK(DrawDragonForceLight);
    light->place = task->place;
    light->stepX = 0;
    light->stepY = 32;
    light->stepZ = 0x1333;
    light->valueB = light->stepZ / 12;
    light->valueC = 0;
    light->stepC = light->stepZ / 12;
}

/*
 * @routine m_dragonn 801B0A54 BeginDragonForce
 * WHAT IT DOES: Starts Dragon Force.
 * HOW: Starts the task that changes the packet buffers, loads the textures and keeps the first of the targets.
 * Entry: targets, a bit for each actor. Exit: the tasks run and the sound plays.
 */
void BeginDragonForce(s32 targets)
{
    s32 actor;
    s32 found;

    dragon_force_buffer_task = &effect_tasks[StartEffectTask(DragonForcePacketBufferTask)];
    EffectTexturesLoad(dragon_force_textures, 0, 0, 0);
    for (actor = 0, found = 0; actor < ACTORS; actor++) {
        if (targets >> actor & 1) {
            found++;
            if (found == 1) {
                dragon_force_target = actor;
            }
        }
    }
    StartEffectTask(SetUpDragonForce);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 304);
}
