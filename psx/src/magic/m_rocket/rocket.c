/* An attack of an enemy that shoots a rocket: smoke at the muzzle and to its sides, the rocket with its fire, and at the target a dome of light with
 * a ring, clouds of dust and glowing fragments. */
#include "../m_dokufuki/battle_effect_calls.h"

#define FRAGMENTS 20
#define DUST_A_FRAME 4
#define MUZZLE_SMOKE_A_FRAME 4

/* A model begins with the size of its points in bytes; the points lie right behind it. */
#define POINT_BYTES(model) (*(s16 *)(model))
#define POINTS(model) ((SVECTOR *)((model) + 1))

/* The colour the stage fades to. */
typedef struct {
    u8 r;
    u8 g;
    u8 b;
} StageColour;

#define STAGE_COLOUR ((StageColour *)&stage_colour_red)

extern SVECTOR rocket_dome_first_shape[];
extern SVECTOR rocket_dome_last_shape[];
extern s32 rocket_dome_model[];
extern s32 rocket_dome_shell_model[];
extern s32 rocket_dome_shade_model[];
extern SpriteFrameRequest rocket_smoke_request;
extern LongAnimation *rocket_smoke_animations[];
extern s16 rocket_smoke_sizes[];
extern VECTOR rocket_scale;
extern ModelDrawRequest rocket_request;
extern SVECTOR rocket_model_turn;
extern SpriteFrameRequest rocket_fire_request;
extern s16 rocket_dome_light;
extern ModelDrawRequest rocket_dome_request;
extern void *rocket_packets;

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);
extern void DrawRocketBlackSmoke(void);
extern void DrawRocketFragment(void);
extern void DrawRocketRing(void);

/*
 * @routine m_rocket 801B04C8 DrawRocketSmokePuff
 * WHAT IT DOES: Draws one puff of smoke.
 * HOW: The kind in stepD chooses the animated sprite and its size. Only kind 0, the smoke at the muzzle, moves. It ends with its last picture.
 * Entry: nothing; the running task holds the place, the step and the kind. Exit: the packet pointer moves on.
 */
void DrawRocketSmokePuff(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&puff->place, rocket_smoke_sizes[puff->stepD], 0);
    rocket_smoke_request.frame = puff->frame;
    rocket_smoke_request.animation = (SpriteAnimation *)rocket_smoke_animations[puff->stepD];
    DRAW_SPRITE(&rocket_smoke_request, rocket_packets);
    if (!battle_paused) {
        if (puff->stepD < 1) {
            puff->place.vx += puff->step.vx;
            puff->place.vy += puff->step.vy;
            puff->place.vz += puff->step.vz;
        }
        puff->frame++;
        if (puff->frame == rocket_smoke_animations[puff->stepD]->frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_rocket 801B06F0 RunRocketSideSmoke
 * WHAT IT DOES: Leaves a row of puffs behind something unseen that is thrown to the side of the muzzle.
 * HOW: The place flies on and falls; each frame a puff of kind 1 starts there. It ends after 10 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: one task more.
 */
void RunRocketSideSmoke(void)
{
    MovingEffectTask *side;
    MovingEffectTask *puff;

    side = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        side->place.vx += side->step.vx;
        side->place.vy += side->step.vy;
        side->place.vz += side->step.vz;
        side->step.vy += 40;
        puff = &effect_tasks[StartEffectTask(DrawRocketSmokePuff)];
        puff->place.vx = side->place.vx;
        puff->place.vy = side->place.vy;
        puff->place.vz = side->place.vz;
        puff->step.vx = side->step.vx >> 1;
        puff->step.vy = side->step.vy >> 1;
        puff->step.vz = side->step.vz >> 1;
        puff->stepD = 1;
        side->frame++;
        if (side->frame == 10) {
            side->state = -1;
        }
    }
}

/*
 * @routine m_rocket 801B0810 DrawRocket
 * WHAT IT DOES: Draws the rocket with its fire, moves it on and leaves smoke behind it.
 * HOW: The model points the way it flies. It first rises and then falls. Each frame a puff of kind 3 starts at its place. It ends after 20 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on; one task more.
 */
void DrawRocket(void)
{
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    MovingEffectTask *rocket;
    MovingEffectTask *puff;

    rocket = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&rocket->step, &direction);
    RotMatrix(&rocket_model_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    ScaleMatrix(&matrix, &rocket_scale);
    matrix.t[0] = rocket->place.vx;
    matrix.t[1] = rocket->place.vy;
    matrix.t[2] = rocket->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&rocket_request, rocket_packets);
    PlaceScaledBillboard(&rocket->place, 0x2000, 0);
    rocket_fire_request.frame = rocket->frame % 3;
    DRAW_SPRITE(&rocket_fire_request, rocket_packets);
    if (!battle_paused) {
        puff = &effect_tasks[StartEffectTask(DrawRocketSmokePuff)];
        puff->place.vx = rocket->place.vx;
        puff->place.vy = rocket->place.vy;
        puff->place.vz = rocket->place.vz;
        puff->stepD = 3;
        rocket->place.vx += rocket->step.vx;
        rocket->place.vy += rocket->step.vy;
        rocket->place.vz += rocket->step.vz;
        rocket->step.vy += 30;
        rocket->frame++;
        if (rocket->frame == 20) {
            rocket->state = -1;
        }
    }
}

/*
 * @routine m_rocket 801B0D98 DrawRocketExplosion
 * WHAT IT DOES: Draws the dome of light that opens where the rocket hits.
 * HOW: Three models lie in each other, turn and grow. The points of the first go from one shape to another in 30 frames. For 22 frames 4 clouds of
 *      dust start on a growing circle. The point the camera looks at shakes up and down. The light goes down from frame 23 on; the dome ends at 30.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target and the first model's
 *        points are changed.
 */
void DrawRocketExplosion(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR unused[3];          /* never used; the original keeps room for it */
    VECTOR scale;
    MovingEffectTask *dome;
    MovingEffectTask *cloud;
    SVECTOR *firstShape;
    SVECTOR *lastShape;
    SVECTOR *points;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *point;
    s16 count;
    s16 distance;
    s16 angle;
    s16 i;

    dome = &effect_tasks[current_effect_task];
    turn.vy = dome->frame * 32;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = dome->frame * 400 + 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    rocket_dome_request.flags = 0;
    rocket_dome_request.model = rocket_dome_model;
    rocket_dome_request.fade = rocket_dome_light << 4;
    DRAW_MODEL(&rocket_dome_request, rocket_packets);
    rocket_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    rocket_dome_request.model = rocket_dome_shell_model;
    DRAW_MODEL(&rocket_dome_request, rocket_packets);
    rocket_dome_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    rocket_dome_request.model = rocket_dome_shade_model;
    rocket_dome_request.fade = 0x1000 - rocket_dome_light * 512;
    DRAW_MODEL(&rocket_dome_request, rocket_packets);
    if (!battle_paused) {
        firstShape = rocket_dome_first_shape;
        lastShape = rocket_dome_last_shape;
        points = POINTS(rocket_dome_model);
        count = POINT_BYTES(rocket_dome_model) / 8;
        for (i = 0; i < count; i++) {
            from = firstShape + i;
            to = lastShape + i;
            point = points + i;
            point->vx = from->vx + (to->vx - from->vx) * dome->frame / 30;
            point->vy = from->vy + (to->vy - from->vy) * dome->frame / 30;
            point->vz = from->vz + (to->vz - from->vz) * dome->frame / 30;
        }
        if (dome->frame < 22) {
            distance = dome->frame * 80;
            for (i = 0; i < DUST_A_FRAME; i++) {
                angle = rand() % 0x1000;
                cloud = &drawTasks[StartDrawTask(DrawRocketBlackSmoke)];
                cloud->place.vx = dome->place.vx + (rcos(angle) * distance >> 12);
                cloud->place.vz = dome->place.vz + (rsin(angle) * distance >> 12);
                cloud->place.vy = -150;
                cloud->stepD = 2;
            }
        }
        camera_target.vy += dome->frame % 2 * 16 - 8;
        if (dome->frame > 22) {
            rocket_dome_light--;
        }
        dome->frame++;
        if (dome->frame == 30) {
            dome->state = -1;
        }
    }
}

/*
 * @routine m_rocket 801B11FC RunRocketEffect
 * WHAT IT DOES: Runs the rocket attack on one target frame by frame.
 * HOW: For 10 frames smoke spreads from the muzzle, and in frame 5 two rows of smoke go to the sides. Frame 10 starts the rocket. Frame 30 opens the
 *      dome with a ring, throws up 20 fragments and makes the stage dark red, with a sound. Frame 50 tells the battle of the hit. The task ends at 60
 *      and the stage gets light again.
 * Entry: nothing; the running task has the place the rocket leaves from, and the target's middle where others have their step.
 * Exit: nothing.
 */
void RunRocketEffect(void)
{
    MATRIX unusedMatrix;        /* neither is used; the original keeps room for them */
    SVECTOR unusedPlaces[3];
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s32 aside;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 10) {
            for (i = 0; i < MUZZLE_SMOKE_A_FRAME; i++) {
                piece = &effect_tasks[StartEffectTask(DrawRocketSmokePuff)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                angle = rand() % 0x1000;
                piece->step.vx = rcos(angle) * 80 >> 12;
                piece->step.vz = rsin(angle) * 80 >> 12;
                piece->step.vy = -rand() % 80;
                piece->stepD = 0;
            }
        }
        if (task->frame == 5) {
            angle = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(RunRocketSideSmoke)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                aside = i * 600 - 300;
                piece->step.vx = rsin(angle + aside) * 150 >> 12;
                piece->step.vz = rcos(angle + aside) * 150 >> 12;
                piece->step.vy = -rand() % 200 - 200;
            }
        }
        if (task->frame == 10) {
            piece = &effect_tasks[StartEffectTask(DrawRocket)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->step.vx = (task->step.vx - task->place.vx) / 20;
            piece->step.vy = -300;
            piece->step.vz = (task->step.vz - task->place.vz) / 20;
        }
        if (task->frame == 50) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 30) {
            piece = &effect_tasks[StartEffectTask(DrawRocketExplosion)];
            piece->place.vx = task->step.vx;
            piece->place.vy = 0;
            piece->place.vz = task->step.vz;
            piece = &effect_tasks[StartEffectTask(DrawRocketRing)];
            piece->place.vx = task->step.vx;
            piece->place.vy = -300;
            piece->place.vz = task->step.vz;
            for (i = 0; i < FRAGMENTS; i++) {
                piece = &effect_tasks[StartEffectTask(DrawRocketFragment)];
                piece->place.vx = task->step.vx;
                piece->place.vz = task->step.vz;
                piece->place.vy = 0;
                RandomPointOnSphere(-250, 100, &piece->step);
                piece->stepD = rand() % 7;
            }
            FadeStageBrightness(0x1000, 10);
            STAGE_COLOUR->r = 32;
            STAGE_COLOUR->g = 0;
            STAGE_COLOUR->b = 0;
            PlayBattleSoundAtActor(374, task->target, 64);
        }
        task->frame++;
        if (task->frame == 60) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_rocket 801B16C4 StartRocketOnTarget
 * WHAT IT DOES: Starts the rocket at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartRocketOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunRocketEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}
