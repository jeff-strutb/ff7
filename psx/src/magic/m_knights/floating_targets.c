/* The targets sink into the crater with the ground, fall, and float until the summon is over. */
#include "knights.h"

#define FRAMES_ON_CRATER 39
#define FRAMES_FALLING 30
#define FRAMES_FLOATING 955
#define FRAMES_WAITING 75               /* back at the depth, out of sight */
#define LOWEST 25000

typedef struct {
    s16 actor;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: where the actor stood */
    s16 angle;                  /* 0C: where in its swing it begins */
    s16 speed;                  /* 0E */
    s16 depth;                  /* 10: the height it floats at */
    u8 unk12[10];
    s16 flags;                  /* 1C: what the actor's flags were */
    u8 unk1E[2];
} FloatingTargetTask;

extern ModelDrawRequest target_shadow_request;
extern EffectWork *target_work;
extern FloatingTargetTask *knights_target_tasks[TARGET_COUNT];

extern void ViewMatrixToWorldPos(MATRIX *matrix, SVECTOR *place);

/*
 * @routine m_knights 801B4694 MoveKnightsTarget
 * WHAT IT DOES: Moves one target through the summon: down with the ground, falling, floating, and back to its place.
 * HOW: For 39 frames it stands on the crater's wall and this task draws the shadow. For thirty frames it falls faster and faster.
 *      Then it floats up and down by 50, with its middle where its feet stood. An actor that shares its place with another takes the
 *      other's swing and height, so both move as one. For the last 75 frames it is out of sight.
 * Entry: nothing; the running task holds the actor. Exit: the actor's place and flags; both are put back at the end.
 */
void MoveKnightsTarget(void)
{
    FloatingTargetTask *task;
    ShownActor *actor;
    s32 angle;
    s32 depth;
    s32 frame;
    s32 x;
    s32 z;

    task = (FloatingTargetTask *)&effect_tasks[current_effect_task];
    actor = &SHOWN_ACTORS[task->actor];
    if (!battle_paused) {
        if (!task->frame) {
            task->place = actor->place;
            task->flags = actor->flags;
            actor->flags |= ACTOR_WITHOUT_SHADOW;
            ViewMatrixToWorldPos(&actor->bones[actor->centerPart].matrix, &target_work->turn);
            task->depth = task->place.vy - target_work->turn.vy;
        }
        if (!(knights_sharing_targets >> task->actor & 1)) {
            angle = task->angle;
            depth = task->depth;
        } else {
            angle = knights_target_tasks[knights_shared_with[task->actor]]->angle;
            depth = knights_target_tasks[knights_shared_with[task->actor]]->depth;
        }
        frame = task->frame;
        if (frame < FRAMES_ON_CRATER) {
            x = actor->place.vx - knights_space.t[0];
            z = actor->place.vz - knights_space.t[2];
            actor->place.vy = task->place.vy + GetKnightsCraterDepth(SquareRoot0(x * x + z * z) / 48);
            if (!(task->flags & ACTOR_WITHOUT_SHADOW)) {
                target_work->turn.vx = target_work->turn.vy = target_work->turn.vz = 0;
                RotMatrixYXZ(&target_work->turn, &target_work->matrix);
                if (actor->shadowOffset == -1) {
                    target_work->matrix.t[0] = target_work->matrix.t[1] = -task->place.vy;
                    target_work->matrix.t[2] = 0;
                } else {
                    target_work->matrix.t[0] = actor->bones[0].place.vx;
                    target_work->matrix.t[1] = -task->place.vy;
                    target_work->matrix.t[2] = actor->bones[0].place.vz + actor->shadowOffset;
                }
                target_work->scale.vx = actor->shadowWidth;
                target_work->scale.vy = 0;
                target_work->scale.vz = actor->shadowLength;
                ScaleMatrix(&target_work->matrix, &target_work->scale);
                CompMatrix(&actor->matrix, &target_work->matrix, &target_work->matrix);
                SetRotMatrix(&target_work->matrix);
                SetTransMatrix(&target_work->matrix);
                ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH], 0x20);
                battle_packet_pointer = DrawEffectModel(&target_shadow_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
                ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH], 0x40);
            }
        } else {
            frame -= FRAMES_ON_CRATER;
            if (frame < FRAMES_FALLING) {
                if (!frame) {
                    task->speed = 0;
                }
                actor->place.vy += task->speed;
                if (actor->place.vy > LOWEST) {
                    actor->place.vy = LOWEST;
                }
                task->speed += 50;
            } else {
                frame -= FRAMES_FALLING;
                if (frame < FRAMES_FLOATING) {
                    actor->place.vy = depth + (rsin(angle + frame * 0x80) * 50 >> 12);
                } else {
                    frame -= FRAMES_FLOATING;
                    if (frame >= FRAMES_WAITING) {
                        actor->place = task->place;
                        actor->flags = (actor->flags & ~(ACTOR_WITHOUT_SHADOW | ACTOR_OUT_OF_SIGHT)) | (task->flags & (ACTOR_WITHOUT_SHADOW | ACTOR_OUT_OF_SIGHT));
                        task->actor = -1;
                        return;
                    }
                    if (!frame) {
                        actor->place.vy = depth;
                        actor->flags |= ACTOR_OUT_OF_SIGHT;
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_knights 801B4B04 StartKnightsTargetTask
 * WHAT IT DOES: Makes one target sink and float.
 * HOW: Takes a free task, gives it the actor and a random place in the swing, and notes the task for the actor.
 * Entry: the actor. Exit: nothing.
 */
void StartKnightsTargetTask(s32 actor)
{
    FloatingTargetTask *task;

    task = (FloatingTargetTask *)&effect_tasks[StartEffectTask(MoveKnightsTarget)];
    task->actor = actor;
    task->angle = rand() & 0xFFF;
    knights_target_tasks[actor] = task;
}
