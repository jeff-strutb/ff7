/* The enemy attack Electric Shock: the attacker gathers a charge, a bolt flies to the target, and there it glows, crackles and throws two rings
 * of sparks. */
#include "../m_dokufuki/battle_effect_calls.h"

#define BOLT_FRAMES 8
#define RING_SPARKS 16

/* A task of this attack. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04: the one that starts the attack has all targets here */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10: for a ring of sparks its turn */
    s16 nearer;                 /* 18: how much nearer to the camera it is drawn */
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} ShockTask;

#define SHOCK_TASKS ((ShockTask *)effect_tasks)

extern u8 electric_shock_textures[];
extern SpriteFrameRequest electric_shock_bolt_request;
extern SpriteRectRequest electric_shock_glow_request;
extern SpriteRectRequest electric_shock_ring_request;
extern TintedSpriteRequest electric_shock_crackle_request;
extern TintedSpriteRequest electric_shock_charge_request;
extern void *electric_shock_packets;

extern void StartElectricShockOnTarget(s32 target, s32 attacker);
extern void ElectricShockPacketBufferTask(void);

/*
 * @routine m_elecball 801B0020 DrawElectricShockBoltSpark
 * WHAT IT DOES: Draws one spark that the flying bolt leaves behind.
 * HOW: Only while it is in front of the camera. It ends after 5 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawElectricShockBoltSpark(void)
{
    ShockTask *spark;

    spark = &SHOCK_TASKS[current_effect_task];
    if (PlaceScaledBillboard(&spark->place, 0xD00, 0)->t[2] > 0) {
        electric_shock_bolt_request.frame = spark->frame;
        DRAW_SPRITE(&electric_shock_bolt_request, electric_shock_packets);
    }
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame >= 5) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_elecball 801B00E8 RunElectricShockBolt
 * WHAT IT DOES: Moves the bolt to the target.
 * HOW: It is not drawn itself; it leaves a spark at each place it comes to. It ends after 8 frames, at the target.
 * Entry: nothing; the running task holds the place and the step. Exit: one task more a frame.
 */
void RunElectricShockBolt(void)
{
    ShockTask *bolt;
    ShockTask *spark;

    bolt = &SHOCK_TASKS[current_effect_task];
    if (!battle_paused) {
        bolt->place.vx += bolt->step.vx;
        bolt->place.vy += bolt->step.vy;
        bolt->place.vz += bolt->step.vz;
        spark = &SHOCK_TASKS[StartEffectTask(DrawElectricShockBoltSpark)];
        spark->place = bolt->place;
        bolt->frame++;
        if (bolt->frame >= BOLT_FRAMES) {
            bolt->state = -1;
        }
    }
}

/*
 * @routine m_elecball 801B01C0 DrawElectricShockGlow
 * WHAT IT DOES: Draws the glow on the target.
 * HOW: It gets brighter for 20 frames and keeps its light for 20 more, while its size goes down to nothing. Then it ends.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawElectricShockGlow(void)
{
    ShockTask *glow;
    s32 size;
    s32 time;

    glow = &SHOCK_TASKS[current_effect_task];
    size = glow->frame * -0x3000 / 40 + 0x3000;
    time = glow->frame;
    if (time < 20) {
        electric_shock_glow_request.colour.r = electric_shock_glow_request.colour.g = electric_shock_glow_request.colour.b = time * 128 / 20;
    } else {
        time -= 20;
        if (time < 20) {
            electric_shock_glow_request.colour.r = electric_shock_glow_request.colour.g = electric_shock_glow_request.colour.b = 128;
        } else {
            glow->state = -1;
            return;
        }
    }
    if (PlaceScaledBillboard(&glow->place, size, glow->nearer)->t[2] > 0) {
        DRAW_TEXTURE_PART(&electric_shock_glow_request, electric_shock_packets);
    }
    if (!battle_paused) {
        glow->frame++;
    }
}

/*
 * @routine m_elecball 801B02FC DrawElectricShockSparkRing
 * WHAT IT DOES: Draws a ring of 16 sparks that turns round the target.
 * HOW: The sparks lie on a circle of 500 units that turns about all three axes. The ring gets brighter for 5 frames, keeps its light for 15 and
 *      goes dark in 5.
 * Entry: nothing; the running task holds the place and, where others have their step, the turn. Exit: the packet pointer moves on.
 */
void DrawElectricShockSparkRing(void)
{
    ShockTask *ring;
    SVECTOR place;
    SVECTOR unused;             /* never used; the original keeps room for it */
    MATRIX matrix;
    s32 time;
    s32 i;

    ring = &SHOCK_TASKS[current_effect_task];
    time = ring->frame;
    if (time < 5) {
        electric_shock_ring_request.colour.r = electric_shock_ring_request.colour.g = electric_shock_ring_request.colour.b = time * 128 / 5;
    } else {
        time -= 5;
        if (time < 15) {
            electric_shock_ring_request.colour.r = electric_shock_ring_request.colour.g = electric_shock_ring_request.colour.b = 128;
        } else {
            time -= 15;
            if (time < 5) {
                electric_shock_ring_request.colour.r = electric_shock_ring_request.colour.g = electric_shock_ring_request.colour.b = time * -128 / 5 + 128;
            } else {
                ring->state = -1;
                return;
            }
        }
    }
    for (i = 0; i < RING_SPARKS; i++) {
        place.vx = rsin(i * 0x1000 / RING_SPARKS) * 500 >> 12;
        place.vy = rcos(i * 0x1000 / RING_SPARKS) * 500 >> 12;
        place.vz = 0;
        RotMatrixYXZ(&ring->step, &matrix);
        ApplyMatrixSV(&matrix, &place, &place);
        place.vx += ring->place.vx;
        place.vy += ring->place.vy;
        place.vz += ring->place.vz;
        PlaceScaledBillboard(&place, 0x600, ring->nearer);
        DRAW_TEXTURE_PART(&electric_shock_ring_request, electric_shock_packets);
    }
    if (!battle_paused) {
        ring->step.vx += 80;
        ring->step.vy += 64;
        ring->step.vz += 80;
        ring->frame++;
    }
}

/*
 * @routine m_elecball 801B0518 DrawElectricShockCrackle
 * WHAT IT DOES: Draws the electricity that crackles on the target.
 * HOW: An animated sprite of 12 pictures that starts again. It gets brighter for 5 frames, keeps its light for 35 and goes dark in 5.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawElectricShockCrackle(void)
{
    ShockTask *crackle;
    s32 time;

    crackle = &SHOCK_TASKS[current_effect_task];
    time = crackle->frame;
    if (time < 5) {
        electric_shock_crackle_request.colour.r = electric_shock_crackle_request.colour.g = electric_shock_crackle_request.colour.b = time * 128 / 5;
    } else {
        time -= 5;
        if (time < 35) {
            electric_shock_crackle_request.colour.r = electric_shock_crackle_request.colour.g = electric_shock_crackle_request.colour.b = 128;
        } else {
            time -= 35;
            if (time < 5) {
                electric_shock_crackle_request.colour.r = electric_shock_crackle_request.colour.g = electric_shock_crackle_request.colour.b = time * -128 / 5 + 128;
            } else {
                crackle->state = -1;
                return;
            }
        }
    }
    electric_shock_crackle_request.frame = crackle->frame % 12;
    PlaceScaledBillboard(&crackle->place, 0x2000, crackle->nearer);
    DRAW_SPRITE(&electric_shock_crackle_request, electric_shock_packets);
    if (!battle_paused) {
        crackle->frame++;
    }
}

/*
 * @routine m_elecball 801B0694 RunElectricShockOnTarget
 * WHAT IT DOES: Runs the attack on one target frame by frame.
 * HOW: Frame 0 sends the bolt from the attacker with a sound. At frame 8 it arrives: the glow, two rings of sparks, one of them turned a quarter,
 *      the crackle and a second sound start, the battle is told of the hit, and the task ends.
 * Entry: nothing; the running task holds the target and the attacker. Exit: nothing.
 */
void RunElectricShockOnTarget(void)
{
    ShockTask *task;
    ShockTask *started;
    SVECTOR middle;
    SVECTOR unused;             /* never used; the original keeps room for it */

    task = &SHOCK_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &SHOCK_TASKS[StartEffectTask(RunElectricShockBolt)];
            GetActorBonePosition(task->attacker, battleModels[task->attacker].attachPart8, &started->place);
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &middle);
            started->step.vx = (middle.vx - started->place.vx) / BOLT_FRAMES;
            started->step.vy = (middle.vy - started->place.vy) / BOLT_FRAMES;
            started->step.vz = (middle.vz - started->place.vz) / BOLT_FRAMES;
            PlayEffectSound(32, GetSoundPan(&started->place), 80);
        }
        if (task->frame == BOLT_FRAMES) {
            started = &SHOCK_TASKS[StartEffectTask(DrawElectricShockGlow)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            started->nearer = -battleModels[task->target].bodyRadius;
            PlayEffectSound(32, GetSoundPan(&started->place), 75);
        }
        if (task->frame == BOLT_FRAMES) {
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &middle);
            started = &SHOCK_TASKS[StartEffectTask(DrawElectricShockSparkRing)];
            started->place = middle;
            started->nearer = -battleModels[task->target].bodyRadius;
            started->step.vx = started->step.vy = started->step.vz = 0;
            started = &SHOCK_TASKS[StartEffectTask(DrawElectricShockSparkRing)];
            started->place = middle;
            started->nearer = -battleModels[task->target].bodyRadius;
            started->step.vx = 0;
            started->step.vy = 0x400;
            started->step.vz = 0;
        }
        if (task->frame == BOLT_FRAMES) {
            started = &SHOCK_TASKS[StartEffectTask(DrawElectricShockCrackle)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &started->place);
            started->nearer = -battleModels[task->target].bodyRadius;
        }
        if (task->frame == BOLT_FRAMES) {
            ShowTargetHit(task->target);
        }
        if (task->frame >= BOLT_FRAMES) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_elecball 801B0BD0 DrawElectricShockCharge
 * WHAT IT DOES: Draws the charge that gathers on the attacker.
 * HOW: An animated sprite of 12 pictures. It gets brighter for 5 frames, keeps its light for 10 and goes dark in 5.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawElectricShockCharge(void)
{
    ShockTask *charge;
    s32 time;

    charge = &SHOCK_TASKS[current_effect_task];
    time = charge->frame;
    if (time < 5) {
        electric_shock_charge_request.colour.r = electric_shock_charge_request.colour.g = electric_shock_charge_request.colour.b = time * 128 / 5;
    } else {
        time -= 5;
        if (time < 10) {
            electric_shock_charge_request.colour.r = electric_shock_charge_request.colour.g = electric_shock_charge_request.colour.b = 128;
        } else {
            time -= 10;
            if (time < 5) {
                electric_shock_charge_request.colour.r = electric_shock_charge_request.colour.g = electric_shock_charge_request.colour.b = time * -128 / 5 + 128;
            } else {
                charge->state = -1;
                return;
            }
        }
    }
    electric_shock_charge_request.frame = charge->frame % 12;
    PlaceScaledBillboard(&charge->place, 0x1000, charge->nearer);
    DRAW_SPRITE(&electric_shock_charge_request, electric_shock_packets);
    if (!battle_paused) {
        charge->frame++;
    }
}

/*
 * @routine m_elecball 801B0D4C RunElectricShock
 * WHAT IT DOES: Runs Electric Shock frame by frame.
 * HOW: Frame 0 starts the charge on the attacker with a sound. Frame 15 starts the attack on all targets at once and ends the task.
 * Entry: nothing; the running task holds the targets and the attacker. Exit: nothing.
 */
void RunElectricShock(void)
{
    ShockTask *task;
    ShockTask *charge;

    task = &SHOCK_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            charge = &SHOCK_TASKS[StartEffectTask(DrawElectricShockCharge)];
            GetActorBonePosition(task->attacker, battleModels[task->attacker].attachPart8, &charge->place);
            charge->nearer = -battleModels[task->attacker].bodyRadius;
            PlayEffectSound(32, GetSoundPan(&charge->place), 319);
        }
        if (task->frame == 15) {
            ForEachTarget(task->target, task->attacker, 0, StartElectricShockOnTarget);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_elecball 801B0E98 StartElectricShock
 * WHAT IT DOES: Starts the attack Electric Shock.
 * HOW: Loads the textures and starts the task that changes the packet buffers and the timetable.
 * Entry: targets, attacker. Exit: the tasks run.
 */
void StartElectricShock(s32 targets, s32 attacker)
{
    ShockTask *task;

    EffectTexturesLoad(electric_shock_textures, 0, 0, 0);
    StartEffectTask(ElectricShockPacketBufferTask);
    task = &SHOCK_TASKS[StartEffectTask(RunElectricShock)];
    task->target = targets;
    task->attacker = attacker;
}
