/* The greens thrown to a chocobo in battle: they fly to it, bounce once, lie still and fade away. */
#include "../effect.h"

#define FLIGHT 15                       /* frames until they come down */
#define BOUNCE 4
#define REST 10
#define FADING 10
#define PUFFS 5                         /* of dust, where they touch the ground */
#define PUFF_DISTANCE 100
#define GREENS_FLAGS 0x180
#define UNDER_GROUND ((u32 *)&battle_frame->layers[8])

/* Working memory of the flying greens. */
typedef struct {
    SVECTOR place;              /* 00: of a puff of dust */
    MATRIX matrix;              /* 08 */
} GreensWork;

/* Where the greens fly. It lies in the same working memory. */
typedef struct {
    SVECTOR from;               /* 00 */
    SVECTOR to;                 /* 08 */
} GreensWay;

/* What ActorState leaves out. It starts 0x10 bytes into an actor's record; the numbers count from the record's start. */
typedef struct {
    u8 unk010[2];
    s16 bodyRadius;             /* 012 */
    u8 unk014[0x14C];
    SVECTOR turn;               /* 160 */
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA3E];           /* 16E: and the head of the next record */
} GreensActor;

extern MATRIX battle_camera_matrix;
extern GreensActor actor_bodies[];

extern s32 gysahl_greens_model[];
extern s32 krakka_greens_model[];
extern s32 tantal_greens_model[];
extern s32 pahsana_greens_model[];
extern s32 curiel_greens_model[];
extern s32 mimett_greens_model[];
extern s32 reagan_greens_model[];
extern s32 sylkis_greens_model[];
extern ModelDrawRequest greens_request;
extern ModelDrawRequest greens_shadow_request;
extern MATRIX greens_shadow_matrix;
extern GreensWork *greens_work;
extern GreensWay *greens_way;
extern s32 *greens_model;
extern void *greens_packets;

extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
extern void StartDustPuff(SVECTOR *place, s32 width, s32 height);
extern void PlayEffectSound(s32 kind, s32 pan, ...);
extern s32 GetSoundPan(SVECTOR *place);
extern void ShowTargetHit(s32 target);

extern void StartThrownGreens(s32 targets, s32 user);

/*
 * @routine m_veget 801B0000 StartGysahlGreensEffect
 * WHAT IT DOES: Starts the throw of Gysahl Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartGysahlGreensEffect(s32 targets, s32 user)
{
    greens_model = gysahl_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B0030 StartKrakkaGreensEffect
 * WHAT IT DOES: Starts the throw of Krakka Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartKrakkaGreensEffect(s32 targets, s32 user)
{
    greens_model = krakka_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B0060 StartTantalGreensEffect
 * WHAT IT DOES: Starts the throw of Tantal Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartTantalGreensEffect(s32 targets, s32 user)
{
    greens_model = tantal_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B0090 StartPahsanaGreensEffect
 * WHAT IT DOES: Starts the throw of Pahsana Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartPahsanaGreensEffect(s32 targets, s32 user)
{
    greens_model = pahsana_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B00C0 StartCurielGreensEffect
 * WHAT IT DOES: Starts the throw of Curiel Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartCurielGreensEffect(s32 targets, s32 user)
{
    greens_model = curiel_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B00F0 StartMimettGreensEffect
 * WHAT IT DOES: Starts the throw of Mimett Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartMimettGreensEffect(s32 targets, s32 user)
{
    greens_model = mimett_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B0120 StartReaganGreensEffect
 * WHAT IT DOES: Starts the throw of Reagan Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartReaganGreensEffect(s32 targets, s32 user)
{
    greens_model = reagan_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B0150 StartSylkisGreensEffect
 * WHAT IT DOES: Starts the throw of Sylkis Greens.
 * HOW: Sets their model and starts the throw to every target.
 * Entry: the targets, one bit each, and the actor who throws. Exit: the greens' tasks run.
 */
void StartSylkisGreensEffect(s32 targets, s32 user)
{
    greens_model = sylkis_greens_model;
    StartThrownGreens(targets, user);
}

/*
 * @routine m_veget 801B0180 RunThrownGreens
 * WHAT IT DOES: Moves and draws the greens that fly to one target.
 * HOW: The model is drawn at its place, and a second time as its shadow at height 0, under all else on the ground. The greens fly for 15 frames,
 *      then bounce for 4 with a quarter of their speed, lie for 10 and fade for 10. Each time they touch the ground five puffs of dust go up around
 *      them. At the end the hit is shown. While the battle is paused they are drawn but do not move.
 * Entry: nothing; the running task is the greens: state is the actor they fly to, target what is added to the fall in a frame, and valueC to valueD
 *        their turn. Exit: the packet pointer moves on.
 */
void RunThrownGreens(void)
{
    MovingEffectTask *greens;
    s32 frame, i, angle;

    greens = &effect_tasks[current_effect_task];
    if (greens->frame == 0) {
        greens_request.model = greens_model;
        greens_request.flags = GREENS_FLAGS;
        greens_request.fade = 0;
        greens_shadow_request.fade = 0;
    }
    RotMatrix((SVECTOR *)&greens->valueC, &greens_work->matrix);
    greens_work->matrix.t[0] = greens_shadow_matrix.t[0] = greens->place.vx;
    greens_work->matrix.t[1] = greens->place.vy;
    greens_work->matrix.t[2] = greens_shadow_matrix.t[2] = greens->place.vz;
    CompMatrix(&battle_camera_matrix, &greens_work->matrix, &greens_work->matrix);
    SetRotMatrix(&greens_work->matrix);
    SetTransMatrix(&greens_work->matrix);
    SetFarColor(0, 0, 0);
    greens_packets = DrawEffectModel(&greens_request, battle_frame->depths, 12, greens_packets);
    greens_shadow_matrix.t[1] = 0;
    CompMatrix(&battle_camera_matrix, &greens_shadow_matrix, &greens_work->matrix);
    SetRotMatrix(&greens_work->matrix);
    SetTransMatrix(&greens_work->matrix);
    greens_packets = DrawEffectModel(&greens_shadow_request, UNDER_GROUND, 0, greens_packets);
    if (!battle_paused) {
        frame = greens->frame;
        if (frame < FLIGHT) {
            greens->place.vx += greens->step.vx;
            greens->place.vy += greens->step.vy;
            greens->place.vz += greens->step.vz;
            greens->step.vy += greens->target;
        } else {
            frame -= FLIGHT;
            if (frame < BOUNCE) {
                if (frame == 0) {
                    greens->step.vx = greens->step.vx / 4;
                    greens->step.vy = -60;
                    greens->step.vz = greens->step.vz / 4;
                    for (i = 0; i < PUFFS; i++) {
                        angle = i * 0x1000 / PUFFS + rand() % (0x1000 / PUFFS);
                        greens_work->place.vx = greens->place.vx + (rsin(angle) * PUFF_DISTANCE >> 12);
                        greens_work->place.vy = 0;
                        greens_work->place.vz = greens->place.vz + (rcos(angle) * PUFF_DISTANCE >> 12);
                        StartDustPuff(&greens_work->place, 0x1000, 0x1000);
                    }
                    PlayEffectSound(32, GetSoundPan(&greens->place), 204);
                }
                greens->place.vx += greens->step.vx;
                greens->place.vy += greens->step.vy;
                greens->place.vz += greens->step.vz;
                greens->step.vy += 30;
            } else {
                frame -= BOUNCE;
                if (frame < REST) {
                    if (frame == 0) {
                        for (i = 0; i < PUFFS; i++) {
                            angle = i * 0x1000 / PUFFS + rand() % (0x1000 / PUFFS);
                            greens_work->place.vx = greens->place.vx + (rsin(angle) * PUFF_DISTANCE >> 12);
                            greens_work->place.vy = 0;
                            greens_work->place.vz = greens->place.vz + (rcos(angle) * PUFF_DISTANCE >> 12);
                            StartDustPuff(&greens_work->place, 0x1000, 0x1000);
                        }
                        greens->place.vy = 0;
                    }
                } else {
                    frame -= REST;
                    if (frame < FADING) {
                        if (frame == 0) {
                            greens_request.flags |= DRAW_HALF_CLEAR;
                        }
                        greens_request.fade = greens_shadow_request.fade = frame * 0x1000 / FADING;
                    } else {
                        ShowTargetHit(greens->state);
                        greens->state = -1;
                        return;
                    }
                }
            }
        }
        greens->frame++;
    }
}

/*
 * @routine m_veget 801B06C4 ThrowGreensToTarget
 * WHAT IT DOES: Starts the greens on their way to one target.
 * HOW: They start at the middle of the actor who throws and come down on the ground 300 units in front of the target's body. They rise by 200 in the
 *      first frame, and the fall is chosen so that they reach the ground in time.
 * Entry: the target and the actor who throws. Exit: the greens' task runs.
 */
void ThrowGreensToTarget(s32 target, s32 user)
{
    MovingEffectTask *greens;

    greens = &effect_tasks[StartEffectTask(RunThrownGreens)];
    greens->state = target;
    GetActorBonePosition(user, battleModels[user].centerPart, &greens_way->from);
    greens->place = greens_way->from;
    greens_way->to.vx = actor_bodies[target].x - (rsin(actor_bodies[target].turn.vy) * (actor_bodies[target].bodyRadius + 300) >> 12);
    greens_way->to.vy = 0;
    greens_way->to.vz = actor_bodies[target].z - (rcos(actor_bodies[target].turn.vy) * (actor_bodies[target].bodyRadius + 300) >> 12);
    greens->step.vx = (greens_way->to.vx - greens_way->from.vx) / 16;
    greens->step.vy = -200;
    greens->step.vz = (greens_way->to.vz - greens_way->from.vz) / 16;
    greens->target = (2800 - greens_way->from.vy) / 98;
    greens->valueC = greens->stepC = greens->valueD = 0;
}
