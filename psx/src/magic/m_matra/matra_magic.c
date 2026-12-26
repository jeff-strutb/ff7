/* The enemy skill Matra Magic: missiles leave the attacker one after the other, turn, and wind their way into the targets. */
#include "matra_magic.h"

#define MISSILES 28
#define TRAIL_PLACES 6

/* The missiles that every target gets. */
#define MISSILES_EACH 8

/* Missile.state */
#define MISSILE_FREE -1
#define MISSILE_NEW 0
#define MISSILE_LEAVES 1
#define MISSILE_TURNS 2
#define MISSILE_FLIES 3
#define MISSILE_ARRIVED 4
#define MISSILE_TRAIL_ENDS 5
#define MISSILE_GONE 6
#define MISSILE_PAUSED 99

/* matra_magic_round */
#define ROUND_RUNS 0
#define ROUND_BEGINS 1
#define ROUNDS_OVER 2

typedef struct {
    s32 state;                  /* 00 */
    s32 speed;                  /* 04 */
    s32 swing;                  /* 08: how far from its straight way the missile goes */
    s32 speedChange;            /* 0C */
    s32 swingChange;            /* 10 */
    s32 lastDistance;           /* 14: to the goal, squared */
    s32 passFrames;                  /* 18 */
    u8 unk1C[8];                /* 1C */
    SVECTOR place;              /* 24 */
    SVECTOR goal;               /* 2C: pad is the goal's size */
    SVECTOR end;                /* 34 */
    VECTOR startWay;            /* 3C: pad is the angle of the swing */
    VECTOR side;                /* 4C: which way it swings; pad is the step of that angle */
    VECTOR way;                 /* 5C: pad is what that step loses */
    s32 hitDistance;            /* 6C: squared */
    s32 trailNext;              /* 70 */
    s32 trailOldest;            /* 74 */
    SVECTOR trail[TRAIL_PLACES]; /* 78: a ring; pad is 1 where a place is in use */
    u8 unkA8[0x30];             /* A8 */
} Missile;

typedef struct {
    s32 actor;                  /* 00 */
    SVECTOR place;              /* 04: pad is the size */
    s32 shots;                  /* 0C: missiles sent to it */
    s32 unk10;                  /* 10 */
} MissileTarget;

extern u8 matra_magic_textures[];
extern VECTOR matra_magic_forward;
extern s32 *matra_magic_packet_task;
extern s32 matra_magic_target_count;
extern s32 matra_magic_attacker;
extern s32 matra_magic_end_frame;
extern SVECTOR matra_magic_origin;
extern s16 matra_magic_reach;
extern s16 matra_magic_spare_a;
extern s16 matra_magic_spare_b;
extern Missile matra_magic_missiles[];
extern MissileTarget matra_magic_targets[];
extern s32 matra_magic_target_order[];
extern s32 matra_magic_order_at;
extern s32 matra_magic_round;

extern void MatraMagicPacketBufferTask(void);
extern void DrawMatraMagicBlast(void);

/*
 * @routine m_matra 801B0574 FlyMatraMagicMissile
 * WHAT IT DOES: Flies one missile and draws it with its trail.
 * HOW: A missile goes through states. It leaves the attacker for 12 frames, bent away from its way. Then it is turned to a random place in the target
 *      and winds towards it, faster and faster. It has arrived when it is near or gets no nearer. Then it makes a blast, some with the sound, and the
 *      trail gets shorter until nothing is left. The trail is a ring of 6 places, drawn from the oldest to the newest, with the missile's model at
 *      the end. After frame 55 it is given up. While the battle is paused the missile is drawn but does not move.
 * Entry: nothing; the running task holds the missile's number in place.vx, and 1 in place.vy when the blast plays the sound. Exit: the packet pointer
 *        moves on.
 */
void FlyMatraMagicMissile(void)
{
    SVECTOR step;
    SVECTOR spareStep;          /* never used; the original keeps room for it */
    SVECTOR point;
    SVECTOR sparePoint;         /* never used; the original keeps room for it */
    VECTOR way;
    VECTOR spareWay;            /* never used; the original keeps room for it */
    MATRIX turn;
    MovingEffectTask *task;
    MovingEffectTask *blast;
    Missile *missile;
    MissileTrailWork *work;
    s16 state;
    s16 frame;
    s32 number;                 /* an angle, a distance, or the number of a place in the trail */
    s32 other;                  /* the swing, or the number of another place */
    s32 moved;
    s32 oldest;
    s32 section;
    s32 sections;
    s32 i;

    task = &effect_tasks[current_effect_task];
    missile = &matra_magic_missiles[task->place.vx];
    work = (MissileTrailWork *)0x1F800000;
    frame = task->frame;
    if (battle_paused) {
        state = MISSILE_PAUSED;
    } else {
        state = missile->state;
    }
    moved = 0;
    switch (state) {
    case MISSILE_NEW:
        missile->state = MISSILE_LEAVES;
        missile->speed = matra_magic_reach / 10;
        missile->swing = matra_magic_reach + (matra_magic_reach >> 1);
    case MISSILE_LEAVES:
        step.vx = missile->speed * missile->side.vx >> 12;
        step.vy = missile->speed * missile->side.vy >> 12;
        step.vz = missile->speed * missile->side.vz >> 12;
        missile->place.vx += step.vx;
        missile->place.vy += step.vy;
        missile->place.vz += step.vz;
        number = (frame + 1) * 170;
        other = rsin(number) * missile->swing >> 12;
        point.vx = missile->place.vx + (other * -missile->startWay.vx >> 12);
        point.vy = missile->place.vy + (other * -missile->startWay.vy >> 12);
        point.vz = missile->place.vz + (other * -missile->startWay.vz >> 12);
        moved = 1;
        if (frame == 11) {
            missile->state = MISSILE_TURNS;
        }
        break;
    case MISSILE_TURNS:
        missile->state = MISSILE_FLIES;
        missile->speed = 603;
        missile->speedChange = rand() % 14 + 16;
        missile->swingChange = rand() % 12 + 12;
        missile->passFrames = 0;
        missile->way.vx = missile->goal.vx - missile->place.vx;
        missile->way.vy = missile->goal.vy - missile->place.vy;
        missile->way.vz = missile->goal.vz - missile->place.vz;
        missile->lastDistance = VectorNormal(&missile->way, &missile->way);
        number = AngleBetweenVectors(&missile->startWay, &missile->way, &way);
        BuildAxisAngleMatrix(number, &turn, &way);
        ApplyMatrixLV(&turn, &missile->side, &missile->side);
        missile->swing = number * 2 + (number >> 1);
        missile->side.pad = 0x1000 / (rand() % 8 + 10);
        missile->startWay.pad = missile->side.pad;
        missile->way.pad = rand() % 8 + 6;
    case MISSILE_FLIES:
        step.vx = missile->speed * missile->way.vx >> 12;
        step.vy = missile->speed * missile->way.vy >> 12;
        step.vz = missile->speed * missile->way.vz >> 12;
        missile->place.vx += step.vx;
        missile->place.vy += step.vy;
        missile->place.vz += step.vz;
        other = rsin(missile->startWay.pad) * missile->swing >> 12;
        point.vx = missile->place.vx + (other * missile->side.vx >> 12);
        point.vy = missile->place.vy + (other * missile->side.vy >> 12);
        point.vz = missile->place.vz + (other * missile->side.vz >> 12);
        missile->speed += missile->speedChange;
        missile->swing += missile->swingChange;
        missile->startWay.pad += missile->side.pad;
        missile->side.pad -= missile->way.pad;
        moved = 1;
        way.vx = missile->goal.vx - missile->place.vx;
        way.vy = missile->goal.vy - missile->place.vy;
        way.vz = missile->goal.vz - missile->place.vz;
        number = VectorNormal(&way, &way);
        if (missile->hitDistance > number || missile->lastDistance < number) {
            missile->state = MISSILE_ARRIVED;
            missile->end = point;
        }
        missile->lastDistance = number;
        break;
    case MISSILE_ARRIVED:
        missile->state = MISSILE_TRAIL_ENDS;
        missile->speed = frame;
        blast = &effect_tasks[StartEffectTask(DrawMatraMagicBlast)];
        if (task->place.vy) {
            PlayEffectSound(41, GetSoundPan(&blast->place), 250);
        }
        blast->place = missile->end;
        blast->step.vx = (missile->goal.pad << 12) / 300;
    case MISSILE_TRAIL_ENDS:
        other = missile->trailOldest;
        missile->trail[other].pad = 0;
        other++;
        if (other >= TRAIL_PLACES) {
            other = 0;
        }
        if (other == missile->trailNext) {
            missile->state = MISSILE_GONE;
        }
        missile->trailOldest = other;
        break;
    case MISSILE_GONE:
        task->state = -1;
        missile->state = MISSILE_FREE;
    }
    if (moved) {
        number = missile->trailNext;
        other = missile->trailOldest;
        missile->trail[number] = point;
        missile->trail[number].pad = 1;
        number++;
        if (number >= TRAIL_PLACES) {
            number = 0;
        }
        if (number == other) {
            missile->trail[other].pad = 0;
            other++;
            if (other >= TRAIL_PLACES) {
                other = 0;
            }
        }
        missile->trailNext = number;
        missile->trailOldest = other;
    }
    oldest = missile->trailOldest;
    work->end = missile->trail[oldest];
    work->start = work->end;
    work->start.vx -= 100;
    work->start.vy -= 100;
    work->start.vz -= 100;
    work->sectionColour = 0xC0C0C;
    work->colour = 0xC0C0C;
    PlaceMatraMagicTrailSection(work, 12, 0);
    number = oldest;
    for (sections = 0;; number++) {
        if (number >= TRAIL_PLACES) {
            number = 0;
        }
        other = number + 1;
        if (other >= TRAIL_PLACES) {
            other = 0;
        }
        if (!missile->trail[other].pad) {
            break;
        }
        sections++;
    }
    number = oldest;
    for (section = 1;; number++, section++) {
        if (number >= TRAIL_PLACES) {
            number = 0;
        }
        other = number + 1;
        if (other >= TRAIL_PLACES) {
            other = 0;
        }
        if (!missile->trail[other].pad) {
            break;
        }
        work->start = missile->trail[number];
        work->end = missile->trail[other];
        for (i = 0; i < 4; i++) {
            work->previousScreen[i] = work->screen[i];
        }
        work->previousDepth = work->depth;
        work->previousColour = work->sectionColour;
        PlaceMatraMagicTrailSection(work, 48, 0);
        DrawMatraMagicTrailPiece(work, section, sections, 0);
        if (section == sections && missile->state < MISSILE_ARRIVED) {
            DrawMatraMagicMissile(work);
        }
    }
    if (frame >= 55) {
        task->state = -1;
        missile->state = MISSILE_FREE;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_matra 801B1558 LaunchMatraMagicMissiles
 * WHAT IT DOES: Launches the missiles and waits for the end.
 * HOW: One missile leaves in every frame when the next record is free. It goes round by round: in each round every target gets one, in an order that
 *      is mixed anew. The first and the fourth missile to a target play the sound. A missile gets a random goal inside its target, the way there, and
 *      a random direction across that way to swing in; its trail is emptied. When every target has got 8, a count begins: the targets are hit at 15
 *      and the task ends at 20. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the next missile's number in valueC. Exit: the missiles.
 */
void LaunchMatraMagicMissiles(void)
{
    VECTOR way;
    VECTOR side;
    MATRIX turn;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 value;                  /* a distance squared, then an angle, then a count */
    s32 kept;                   /* a target's number, then the missile's */
    s32 width;                  /* the number of another place in the order, then the double size of the target */
    s32 radius;                 /* how many are not mixed yet, then the target's size, then a count */
    s32 target;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (matra_magic_round == ROUND_BEGINS) {
            switch (matra_magic_target_count) {
            case 0:
                break;
            case 1:
                matra_magic_target_order[0] = 0;
                break;
            case 2:
                i = rand() % 2;
                matra_magic_target_order[0] = i;
                matra_magic_target_order[1] = i + 1 & 1;
                break;
            default:
                for (i = 0; i < matra_magic_target_count; i++) {
                    matra_magic_target_order[i] = i;
                }
                for (i = 0; i < matra_magic_target_count; i++) {
                    radius = matra_magic_target_count - i;
                    if (radius <= 1) {
                        break;
                    }
                    width = rand() % radius + i;
                    kept = matra_magic_target_order[i];
                    matra_magic_target_order[i] = matra_magic_target_order[width];
                    matra_magic_target_order[width] = kept;
                }
            }
            matra_magic_order_at = matra_magic_round = ROUND_RUNS;
        }
        if (matra_magic_round == ROUND_RUNS && matra_magic_missiles[task->valueC].state == MISSILE_FREE) {
            kept = task->valueC;
            task->valueC++;
            if (task->valueC >= MISSILES) {
                task->valueC = 0;
            }
            started = &effect_tasks[StartEffectTask(FlyMatraMagicMissile)];
            started->place.vx = kept;
            target = matra_magic_target_order[matra_magic_order_at];
            radius = matra_magic_targets[target].place.pad;
            width = radius * 2;
            value = radius >> 1;
            value *= value;
            matra_magic_targets[target].shots++;
            if (matra_magic_targets[target].shots == 1 || matra_magic_targets[target].shots == 4) {
                started->place.vy = 1;
            } else {
                started->place.vy = 0;
            }
            matra_magic_missiles[kept].state = MISSILE_NEW;
            matra_magic_missiles[kept].place = matra_magic_origin;
            matra_magic_missiles[kept].goal = matra_magic_missiles[kept].end = matra_magic_targets[target].place;
            matra_magic_missiles[kept].goal.vx += rand() % width - radius;
            matra_magic_missiles[kept].goal.vy += rand() % width - radius;
            matra_magic_missiles[kept].goal.vz += rand() % width - radius;
            matra_magic_missiles[kept].goal.pad = radius;
            matra_magic_missiles[kept].hitDistance = value;
            matra_magic_missiles[kept].trailNext = 0;
            matra_magic_missiles[kept].trailOldest = 0;
            value = rand() % 0x1000;
            way.vx = matra_magic_missiles[kept].goal.vx - matra_magic_origin.vx;
            way.vy = matra_magic_missiles[kept].goal.vy - matra_magic_origin.vy;
            way.vz = matra_magic_missiles[kept].goal.vz - matra_magic_origin.vz;
            side.vx = -way.vy - way.vz;
            side.vy = way.vx - way.vz;
            side.vz = way.vx + way.vy;
            VectorNormal(&way, &way);
            VectorNormal(&side, &side);
            BuildAxisAngleMatrix(value, &turn, &way);
            ApplyMatrixLV(&turn, &side, &side);
            matra_magic_missiles[kept].startWay = way;
            matra_magic_missiles[kept].side = side;
            for (value = 0; value < TRAIL_PLACES; value++) {
                matra_magic_missiles[kept].trail[value].pad = 0;
            }
            matra_magic_order_at++;
            if (matra_magic_order_at >= matra_magic_target_count) {
                radius = 0;
                for (i = 0; i < matra_magic_target_count; i++) {
                    if (matra_magic_targets[i].shots >= MISSILES_EACH) {
                        radius++;
                    }
                }
                if (radius >= matra_magic_target_count) {
                    matra_magic_round = ROUNDS_OVER;
                } else {
                    matra_magic_round = ROUND_BEGINS;
                }
            }
        }
        if (matra_magic_round == ROUNDS_OVER) {
            if (matra_magic_end_frame == 15) {
                for (i = 0; i < matra_magic_target_count; i++) {
                    ShowTargetHit(matra_magic_targets[i].actor);
                }
            }
            matra_magic_end_frame++;
        }
        if (matra_magic_end_frame >= 20) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_matra 801B1D54 SetUpMatraMagic
 * WHAT IT DOES: Sets the enemy skill Matra Magic up.
 * HOW: Finds the place and the size of every target, starts the task that launches the missiles, and keeps the attacker's place and size. The sizes
 *      have a limit. The task ends at once.
 * Entry: nothing; targets and attacker are in globals. Exit: the targets' records, the start of the missiles and how far they go out there.
 */
void SetUpMatraMagic(void)
{
    s32 actor;
    s32 radius;
    s32 i;

    effect_tasks[current_effect_task].state = -1;
    for (i = 0; i < matra_magic_target_count; i++) {
        actor = matra_magic_targets[i].actor;
        GetActorBonePosition(actor, battleModels[actor].centerPart, &matra_magic_targets[i].place);
        radius = battleModels[actor].bodyRadius + 140;
        if (radius > 1266) {
            radius = 1266;
        }
        matra_magic_targets[i].place.pad = radius;
        matra_magic_targets[i].shots = 0;
    }
    effect_tasks[StartEffectTask(LaunchMatraMagicMissiles)].valueC = 0;
    GetActorBonePosition(matra_magic_attacker, battleModels[matra_magic_attacker].centerPart, &matra_magic_origin);
    matra_magic_origin.pad = battleModels[matra_magic_attacker].bodyRadius;
    matra_magic_reach = matra_magic_origin.pad + 500;
    if (matra_magic_reach > 1900) {
        matra_magic_reach = 1900;
    }
}

/*
 * @routine m_matra 801B1F38 BeginMatraMagic
 * WHAT IT DOES: Begins the enemy skill Matra Magic.
 * HOW: Starts the task that changes the packet buffer, loads the textures, frees all missiles, puts the targets into a list, turns a direction by the
 *      attacker's own turn, starts the task that sets the effect up and plays the sound.
 * Entry: the targets as bits, the attacker. Exit: the list, the attacker and the counts in globals.
 */
void BeginMatraMagic(s32 targets, s32 attacker)
{
    SVECTOR turn;
    MATRIX matrix;
    s32 count;
    s32 i;

    matra_magic_packet_task = (s32 *)&effect_tasks[StartEffectTask(MatraMagicPacketBufferTask)];
    EffectTexturesLoad(matra_magic_textures, 0, 0, 0);
    for (i = 0; i < MISSILES; i++) {
        matra_magic_missiles[i].state = MISSILE_FREE;
    }
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            matra_magic_targets[count].actor = i;
            count++;
        }
    }
    matra_magic_target_count = count;
    matra_magic_attacker = attacker;
    matra_magic_end_frame = 0;
    matra_magic_missile_scale = 0x400;
    matra_magic_spare_a = 0;
    matra_magic_spare_b = 0;
    matra_magic_round = ROUND_BEGINS;
    turn.vx = 0;
    turn.vy = battleModels[attacker].turn.vy;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &matra_magic_forward, &matra_magic_forward);
    StartEffectTask(SetUpMatraMagic);
    PlayEffectSound(40, GetTargetsSoundPan(targets), 130);
}
