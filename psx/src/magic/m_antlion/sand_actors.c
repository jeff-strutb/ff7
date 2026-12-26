/* What the pit of sand does to the actors: all sink with the ground, and the targets go round to its middle and vanish. */
/* @build new early */
#include "whirlsand.h"

#define PART_FADES 0x08                 /* a bit of a part's flags */

/* What a shadow is placed with. */
typedef struct {
    SVECTOR turn;               /* 00 */
    VECTOR scale;               /* 08 */
    MATRIX matrix;              /* 18 */
} ShadowWork;

/* What a target's place is worked out with. */
typedef struct {
    SVECTOR place;              /* 00 */
    SVECTOR result;             /* 08 */
    MATRIX matrix;              /* 10 */
} VictimWork;

/* The task of one actor. */
typedef struct {
    s16 actor;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: as they were before the effect */
    SVECTOR turn;               /* 0C */
    s16 displayFlags;           /* 14 */
    s16 unk16[5];               /* 16 */
} SandActorTask;

extern ModelDrawRequest whirlsand_shadow_request;
extern ShadowWork *whirlsand_shadow_work;
extern SVECTOR whirlsand_victim_turn;
extern VictimWork *whirlsand_victim_work;

/*
 * @routine m_antlion 801B30C4 PlaceWhirlsandActor
 * WHAT IT DOES: Puts an actor on the sand and draws its shadow there.
 * HOW: The shadow is drawn here because the battle's own would lie on the flat ground. It is left out when the actor had none before.
 * Entry: the actor, its task. Exit: the battle's packet pointer moves on.
 */
void PlaceWhirlsandActor(ActorBody *actor, SandActorTask *task)
{
    actor->place.vy = task->place.vy + GetWhirlsandDepth(&actor->place);
    if (!(task->displayFlags & ACTOR_NO_SHADOW)) {
        whirlsand_shadow_work->turn.vx = whirlsand_shadow_work->turn.vy = whirlsand_shadow_work->turn.vz = 0;
        RotMatrixYXZ(&whirlsand_shadow_work->turn, &whirlsand_shadow_work->matrix);
        if (actor->shadowOffsetZ == -1) {
            whirlsand_shadow_work->matrix.t[0] = whirlsand_shadow_work->matrix.t[1] = -task->place.vy;
            whirlsand_shadow_work->matrix.t[2] = 0;
        } else {
            whirlsand_shadow_work->matrix.t[0] = actor->firstPartX;
            whirlsand_shadow_work->matrix.t[1] = -task->place.vy;
            whirlsand_shadow_work->matrix.t[2] = actor->firstPartZ + actor->shadowOffsetZ;
        }
        whirlsand_shadow_work->scale.vx = actor->shadowScaleX;
        whirlsand_shadow_work->scale.vy = 0;
        whirlsand_shadow_work->scale.vz = actor->shadowScaleZ;
        ScaleMatrix(&whirlsand_shadow_work->matrix, &whirlsand_shadow_work->scale);
        CompMatrix(&actor->matrix, &whirlsand_shadow_work->matrix, &whirlsand_shadow_work->matrix);
        SetRotMatrix(&whirlsand_shadow_work->matrix);
        SetTransMatrix(&whirlsand_shadow_work->matrix);
        ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH], 32);
        battle_packet_pointer = DrawEffectModel(&whirlsand_shadow_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
        ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH], 64);
    }
}

/*
 * @routine m_antlion 801B325C RunWhirlsandBystander
 * WHAT IT DOES: Keeps an actor that is no target on the sand for as long as the pit is there.
 * HOW: Hides the battle's own shadow. The last frame puts the actor's height and its display flags back.
 * Entry: nothing; the running task holds the actor. Exit: nothing.
 */
void RunWhirlsandBystander(void)
{
    SandActorTask *task;
    ActorBody *actor;
    s32 n;

    task = (SandActorTask *)&effect_tasks[current_effect_task];
    actor = &battleModels[task->actor];
    if (!battle_paused) {
        if (!task->frame) {
            task->place = actor->place;
            task->displayFlags = actor->displayFlags;
            actor->displayFlags |= ACTOR_NO_SHADOW;
        } else {
            n = task->frame;
            if (n >= OPENING + OPEN + CLOSING) {
                task->actor = -1;
                return;
            }
            PlaceWhirlsandActor(actor, task);
            if (n == OPENING + OPEN + CLOSING - 1) {
                actor->place.vy = task->place.vy;
                actor->displayFlags = actor->displayFlags & ~(ACTOR_NO_SHADOW | ACTOR_HIDDEN)
                                    | task->displayFlags & (ACTOR_NO_SHADOW | ACTOR_HIDDEN);
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_antlion 801B338C RunWhirlsandVictim
 * WHAT IT DOES: Draws a target down to the middle of the pit.
 * HOW: From frame 15 on the target circles round the middle, faster and faster, and comes nearer to it for 60 frames; the first of them shows the
 *      hit. Then the target and its weapon fade away in 15 frames. At the end its place and its turn are put back and it is halted.
 * Entry: nothing; the running task holds the target. Exit: nothing.
 */
void RunWhirlsandVictim(void)
{
    SandActorTask *task;
    ActorBody *actor;
    ActorWeapon *weapon;
    s32 share;
    s32 nearer;
    s32 n;
    s32 i;

    task = (SandActorTask *)&effect_tasks[current_effect_task];
    actor = &battleModels[task->actor];
    weapon = &actor_weapons[task->actor];
    if (!battle_paused) {
        if (!task->frame) {
            task->place = actor->place;
            task->turn = actor->turn;
            task->displayFlags = actor->displayFlags;
            actor->displayFlags |= ACTOR_NO_SHADOW;
        } else {
            n = task->frame;
            if (n < 90) {
                PlaceWhirlsandActor(actor, task);
                if (n >= 15) {
                    n -= 15;
                    if (n < 60) {
                        if (!n) {
                            ShowTargetHit(task->actor);
                        }
                        share = (n << 12) / 60;
                        nearer = EaseWhirlsandShare(share, -767);
                        whirlsand_victim_turn.vy += share * 256 >> 12;
                        RotMatrix(&whirlsand_victim_turn, &whirlsand_victim_work->matrix);
                        whirlsand_victim_work->place.vx = task->place.vx * (0x1000 - nearer) >> 12;
                        whirlsand_victim_work->place.vy = 0;
                        whirlsand_victim_work->place.vz = (task->place.vz - whirlsand_space.t[2]) * (0x1000 - nearer) >> 12;
                        ApplyMatrixSV(&whirlsand_victim_work->matrix, &whirlsand_victim_work->place, &whirlsand_victim_work->result);
                        actor->place.vx = whirlsand_victim_work->result.vx;
                        actor->place.vz = whirlsand_victim_work->result.vz + whirlsand_space.t[2];
                        actor->turn.vy += 0x100;
                    } else {
                        n -= 60;
                        if (n < 15) {
                            share = (n << 12) / 15;
                            actor->red = actor->green = actor->blue = 0;
                            actor->transparency = share;
                            for (i = 0; i < actor->partCount; i++) {
                                actor->partFlags[i] |= PART_FADES;
                            }
                            for (i = 0; i < weapon->partCount; i++) {
                                weapon->partFlags[i] |= PART_FADES;
                            }
                            actor->turn.vy += 0x100;
                        }
                    }
                }
            } else {
                actor->place = task->place;
                actor->turn = task->turn;
                actor->displayFlags |= ACTOR_HALTED;
                task->actor = -1;
                return;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_antlion 801B3B24 StartWhirlsandActor
 * WHAT IT DOES: Starts the task of one actor.
 * HOW: Actors that are absent, hidden or halted get none. The others get the one for targets or the one for bystanders.
 * Entry: the actor's number. Exit: nothing.
 */
void StartWhirlsandActor(s32 actor)
{
    SandActorTask *task;

    if (battleModels[actor].displayFlags & ACTOR_PRESENT) {
        if (!(battleModels[actor].displayFlags & ACTOR_HIDDEN)) {
            if (!(battleModels[actor].displayFlags & ACTOR_HALTED)) {
                if (whirlsand_targets & 1 << actor) {
                    task = (SandActorTask *)&effect_tasks[StartEffectTask(RunWhirlsandVictim)];
                } else {
                    task = (SandActorTask *)&effect_tasks[StartEffectTask(RunWhirlsandBystander)];
                }
                task->actor = actor;
            }
        }
    }
}
