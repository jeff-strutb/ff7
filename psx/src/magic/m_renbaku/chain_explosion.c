/* Chain Explosion: explosions follow a point that swings through the targets from one side of the picture to the other. */
#include "../m_raise/spell_calls.h"

/* The explosions' places are a ring; SVECTOR.pad is the size of each. */
#define EXPLOSIONS 311

/* How many start at once. */
#define GROUP 4

extern SpriteFrameRequest chain_explosion_request;
extern void *chain_explosion_packets;
extern s32 chain_explosion_targets;
extern s32 chain_explosion_next;
extern SVECTOR chain_explosion_places[];
extern SVECTOR chain_explosion_point;
extern SVECTOR chain_explosion_line_point;
extern VECTOR chain_explosion_way;
extern VECTOR chain_explosion_side;
extern VECTOR chain_explosion_step;

/*
 * @routine m_renbaku 801B0074 DrawChainExplosionGroup
 * WHAT IT DOES: Draws four explosions and pulls them after the moving point.
 * HOW: Each goes towards the point, the faster the farther it is away. One picture for each frame, up to frame 7.
 * Entry: nothing; the running task holds the number of the first explosion in valueD. Exit: the places; the packet pointer moves on.
 */
void DrawChainExplosionGroup(void)
{
    VECTOR way;
    MovingEffectTask *group;
    s32 speed;
    s32 number;
    s32 i;

    group = &effect_tasks[current_effect_task];
    chain_explosion_request.frame = group->frame;
    number = group->valueD;
    for (i = 0; i < GROUP; i++) {
        if (!battle_paused) {
            way.vx = chain_explosion_point.vx - chain_explosion_places[number].vx;
            way.vy = chain_explosion_point.vy - chain_explosion_places[number].vy;
            way.vz = chain_explosion_point.vz - chain_explosion_places[number].vz;
            speed = VectorNormal(&way, &way);
            speed = SquareRoot0(speed) >> 5;
            chain_explosion_places[number].vx += speed * way.vx >> 12;
            chain_explosion_places[number].vy += speed * way.vy >> 12;
            chain_explosion_places[number].vz += speed * way.vz >> 12;
        }
        PlaceScaledBillboard(&chain_explosion_places[number], chain_explosion_places[number].pad, -(chain_explosion_places[number].pad >> 3));
        DRAW_SPRITE(&chain_explosion_request, chain_explosion_packets);
        number++;
        if (number >= EXPLOSIONS) {
            number = 0;
        }
    }
    if (group->frame >= 7) {
        group->state = -1;
    }
    if (!battle_paused) {
        group->frame++;
    }
}

/*
 * @routine m_renbaku 801B02D0 RunChainExplosion
 * WHAT IT DOES: Runs Chain Explosion.
 * HOW: In frames 2 to 34 four explosions a frame start at random places round the moving point, each with a size of its own; every fourth frame plays
 *      the sound. All targets are hit in frame 37. The point goes straight through the targets and swings to both sides with a sine wave. The task
 *      ends after frame 43.
 * Entry: nothing; the running task holds the place, the angle of the swing in stepX and its step in stepY, half the spread in stepZ and all of it in
 *        valueB, the size in valueC and the speed in valueD. Exit: the point and the explosions in globals.
 */
void RunChainExplosion(void)
{
    MATRIX spare;               /* never used; the original keeps room for it */
    SVECTOR spareToo;           /* never used; the original keeps room for it */
    ShownEffectTask *task;
    ShownEffectTask *group;
    s32 size;                   /* of an explosion, then of the swing */
    s32 number;                 /* of an explosion, then how far the swing goes */
    s32 i;                      /* a count, then the sine of the swing */

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame > 1 && task->frame < 35) {
            number = chain_explosion_next;
            group = START_TASK(DrawChainExplosionGroup);
            group->valueD = number;
            for (i = 0; i < GROUP; i++) {
                size = rand() % 0x1000 + 0x800;
                chain_explosion_places[number].vx = task->place.vx + rand() % task->valueB - task->stepZ;
                chain_explosion_places[number].vy = task->place.vy + rand() % task->valueB - task->stepZ;
                chain_explosion_places[number].vz = task->place.vz + rand() % task->valueB - task->stepZ;
                chain_explosion_places[number].pad = task->valueC * size >> 12;
                number++;
                if (number >= EXPLOSIONS) {
                    number = 0;
                }
            }
            chain_explosion_next = number;
            if (!(task->frame & 3)) {
                PlayEffectSound(32, GetSoundPan(&task->place), 124);
            }
        }
        if (task->frame == 37) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & chain_explosion_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 43) {
            task->state = -1;
        }
        chain_explosion_line_point.vx += chain_explosion_step.vx;
        chain_explosion_line_point.vy = 0;
        chain_explosion_line_point.vz += chain_explosion_step.vz;
        i = rsin(task->stepX);
        task->stepX += task->stepY;
        number = task->valueD * 8;
        size = number * i >> 12;
        task->place.vx = (size * chain_explosion_side.vx >> 12) + chain_explosion_line_point.vx;
        task->place.vz = (size * chain_explosion_side.vz >> 12) + chain_explosion_line_point.vz;
        chain_explosion_point = task->place;
        task->frame++;
    }
}

/*
 * @routine m_renbaku 801B067C SetUpChainExplosion
 * WHAT IT DOES: Sets Chain Explosion up.
 * HOW: Starts the task that runs it. Its way is the camera's line of sight through the middle of the targets, flat on the ground: it starts 3744
 *      before the middle and needs 30 frames to come as far behind it. The swing goes to the side of that way. This task ends at once.
 * Entry: nothing; the targets are in a global. Exit: the way, its side, its step and the point where it starts.
 */
void SetUpChainExplosion(void)
{
    SVECTOR start;
    MATRIX spare;               /* never used; the original keeps room for it */
    VECTOR spareToo;            /* never used; the original keeps room for it */
    ShownEffectTask *task;
    s32 distance;
    s32 speed;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(RunChainExplosion);
    GetTargetsCentre(chain_explosion_targets, &task->place);
    task->stepX = task->stepY = rand() % 60 + 200;
    task->stepZ = 864;
    task->valueB = task->stepZ * 2;
    task->valueC = 5898;
    distance = 3744;
    chain_explosion_way.vx = task->place.vx - camera_eye.vx;
    chain_explosion_way.vy = 0;
    chain_explosion_way.vz = task->place.vz - camera_eye.vz;
    VectorNormal(&chain_explosion_way, &chain_explosion_way);
    start.vx = task->place.vx - (distance * chain_explosion_way.vx >> 12);
    start.vy = task->place.vy;
    start.vz = task->place.vz - (distance * chain_explosion_way.vz >> 12);
    speed = distance * 2 / 30;
    task->valueD = speed;
    chain_explosion_side.vx = -chain_explosion_way.vz;
    chain_explosion_side.vy = 0;
    chain_explosion_side.vz = chain_explosion_way.vx;
    chain_explosion_step.vx = speed * chain_explosion_way.vx >> 12;
    chain_explosion_step.vy = 0;
    chain_explosion_step.vz = speed * chain_explosion_way.vz >> 12;
    chain_explosion_line_point = start;
    task->place = chain_explosion_line_point;
    chain_explosion_point = task->place;
}
