/* The rings of light that go round each target of the summon Hades. */
#include "hades.h"

#define RING_COLOURS 4
#define RING_FRAMES 22                  /* until it goes dark */
#define RING_SIZE 1250                  /* of the mesh */
#define WIDEST 1900
#define RINGS_AT_ONCE 1

extern s32 ring_mesh[];
extern u32 ring_colours[RING_COLOURS];

extern void ForEachTarget(s32 targets, s32 actor, s32 delay, void (*show)(s32 target));

/*
 * @routine m_hades 801B9A04 RunHadesTargetRing
 * WHAT IT DOES: A task that draws a ring which turns, gets wider and changes its colour.
 * HOW: The colour goes from one of four to the next in stepD frames. After 22 frames the ring keeps the colour it has and
 *      goes to black.
 * Entry: nothing; the running task holds place, angle (stepY) with its speed (valueB), width (valueC) with its step (stepC), the colour
 *        (valueD) and the frames for one colour (stepD). Exit: the task ends after 28 frames.
 */
void RunHadesTargetRing(void)
{
    SVECTOR turn;
    MATRIX view;
    VECTOR scale;
    ShownEffectTask *task;
    HadesWork *work;
    s32 next;
    s32 step;
    s32 part;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = task->stepY;
    turn.vz = 0;
    RotMatrix(&turn, &view);
    view.t[0] = task->place.vx;
    view.t[1] = task->place.vy;
    view.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueC;
    ScaleMatrix(&view, &scale);
    CompMatrix(&battle_camera_matrix, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    work = FAST_WORK;
    work->model = ring_mesh;
    work->shift = 12;
    work->order = battle_frame->depths;
    work->packet = battle_packet_pointer;
    if (task->frame < RING_FRAMES) {
        next = task->valueD + 1;
        step = task->frame % task->stepD;
        if (next >= RING_COLOURS) {
            next = 0;
        }
        part = 0x1000 / task->stepD * step;
        work->ringColour.word = ring_colours[task->valueD];
        work->nextRingColour.word = ring_colours[next];
        if (step == task->stepD - 1 && !battle_paused) {
            task->valueD++;
            if (task->valueD >= RING_COLOURS) {
                task->valueD = 0;
            }
        }
    } else {
        next = task->valueD + 1;
        step = RING_FRAMES % task->stepD;
        if (next >= RING_COLOURS) {
            next = 0;
        }
        part = 0x1000 / task->stepD * step;
        work->ringColour.word = ring_colours[task->valueD];
        work->nextRingColour.word = ring_colours[next];
        SetFarColor(work->nextRingColour.part.r, work->nextRingColour.part.g, work->nextRingColour.part.b);
        DpqColor(&work->ringColour.part, part, &work->ringColour.part);
        work->nextRingColour.part.r = work->nextRingColour.part.g = work->nextRingColour.part.b = 0;
        part = (task->frame - RING_FRAMES) * 682;
    }
    battle_packet_pointer = DrawHadesRing(work, part);
    if (task->frame >= 28) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->stepY += task->valueB;
        task->valueC += task->stepC;
        task->frame++;
    }
}

/*
 * @routine m_hades 801B9DD4 StartHadesRingOnActor
 * WHAT IT DOES: Puts one ring round an actor, as wide as the actor. Nothing is known to call it.
 * HOW: Height and width come partly by chance. It was written for several rings, each wider than the last.
 * Entry: the actor. Exit: nothing.
 */
void StartHadesRingOnActor(s32 actor)
{
    SVECTOR place;
    ShownEffectTask *ring;
    s32 radius;
    s32 scale;
    s32 height;
    s32 i;

    GetActorBonePosition(actor, battleModels[actor].centerPart, &place);
    radius = BODY_RADIUS(actor) + 0x100;
    if (radius > WIDEST) {
        radius = WIDEST;
    }
    scale = (radius << 12) / RING_SIZE;
    for (i = 0; i < RINGS_AT_ONCE; i++) {
        ring = START_TASK(RunHadesTargetRing);
        ring->place = place;
        ring->place.pad = rand() % 8 + 1;
        height = radius * (i + 1);
        ring->place.vy += rand() % height - (height >> 1);
        ring->stepY = 0;
        ring->valueB = rand() % 100 + 40;
        ring->valueC = scale * (rand() % 1536 + 0x800 + i * 256) >> 12;
        ring->stepC = ring->valueC / 20;
        ring->valueD = 0;
        ring->stepD = 5;
        ring->valueE = 0;
    }
}

/*
 * @routine m_hades 801BA020 RunHadesTargetRings
 * WHAT IT DOES: A task that puts five rings round a target, one in every eleven frames.
 * HOW: Each gets its height on the target, its angle and its speed by chance.
 * Entry: nothing; the running task holds the target's middle (place) and its size (valueC). Exit: the task ends after 44
 *        frames.
 */
void RunHadesTargetRings(void)
{
    ShownEffectTask *task;
    ShownEffectTask *ring;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame % 11 == 0) {
            ring = START_TASK(RunHadesTargetRing);
            ring->place = task->place;
            ring->place.vy += rand() % task->valueC - (task->valueC >> 1);
            ring->stepY = rand() % 4096;
            ring->valueB = rand() % 100 + 40;
            ring->valueC = 3604;
            ring->stepC = 180;
            ring->valueD = 0;
            ring->stepD = 5;
        }
        if (task->frame >= 44) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hades 801BA1EC StartHadesRingsOnTarget
 * WHAT IT DOES: Starts the rings round one target.
 * HOW: Notes the target's middle and its size, which is not let grow beyond 1900.
 * Entry: the target. Exit: nothing.
 */
void StartHadesRingsOnTarget(s32 target)
{
    ShownEffectTask *rings;
    s32 size;

    rings = START_TASK(RunHadesTargetRings);
    GetActorBonePosition(target, battleModels[target].centerPart, &rings->place);
    size = BODY_RADIUS(target) + 0x100;
    if (size > WIDEST) {
        size = WIDEST;
    }
    rings->valueC = size;
}

/*
 * @routine m_hades 801BA298 StartHadesTargetRings
 * WHAT IT DOES: A task that ends the rest of the summon and starts the rings round all targets.
 * HOW: In frame 1 it sends a message to the battle and sets the sign by which the summon's lasting tasks end. In frame 2 it has the
 *      battle start the rings, one target after the other.
 * Entry: nothing; the running task. Exit: the task ends with that.
 */
void StartHadesTargetRings(void)
{
    ShownEffectTask *task;

    if (!battle_paused) {
        task = RUNNING_TASK;
        if (task->frame == 1) {
            NewEffectMessage(2);
            summon_over |= 0x80000000;
        }
        if (task->frame == 2) {
            ForEachTarget(summon_targets, summon_caller, 2, StartHadesRingsOnTarget);
            task->state = -1;
        }
        task->frame++;
    }
}
