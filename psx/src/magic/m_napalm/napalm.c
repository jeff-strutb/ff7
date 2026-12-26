/* Napalm, an attack of an enemy: smoke at the launcher, a missile with a trail that flies to the target, and there a dome of fire that opens with
 * a ring, black smoke and glowing fragments. */
#include "../m_raise/spell_calls.h"

#define FLIGHT_FRAMES 10
#define EXPLOSION_FRAMES 30
#define SMOKE_A_FRAME 4
#define TRAIL_PIECES 12
#define FRAGMENTS 20

/* A model's data: how many bytes of corners it has, then the corners. */
typedef struct {
    s16 cornerBytes;            /* 00 */
    s16 unk02;                  /* 02 */
    SVECTOR corners[1];         /* 04 */
} CornerModel;

extern s16 currentDrawTask;

extern s32 ratan2(s32 y, s32 x);

extern SVECTOR napalm_dome_first_corners[];
extern SVECTOR napalm_dome_last_corners[];
extern CornerModel napalm_dome_model;
extern s32 napalm_dome_inner_model[];
extern s32 napalm_dome_shade_model[];
extern s32 napalm_black_smoke_picture_count;
extern SpriteFrameRequest napalm_smoke_request;
extern LongAnimation *napalm_smoke_animations[];
extern s16 napalm_smoke_sizes[];
extern TintedSpriteRequest napalm_black_smoke_request;
extern VECTOR napalm_missile_scale;
extern ModelDrawRequest napalm_missile_request;
extern SVECTOR napalm_missile_turn;
extern SpriteFrameRequest napalm_flame_request;
extern SpriteFrameRequest napalm_trail_request;
extern TintedSpriteRequest napalm_fragment_request;
extern s16 napalm_dome_light;
extern ModelDrawRequest napalm_dome_request;
extern void *napalm_packet_pointer;

extern void RandomPointOnSphere(s32 distance, s16 spread, SVECTOR *point);
extern void DrawNapalmRing(void);

/*
 * @routine m_napalm 801B04C8 DrawNapalmSmokePuff
 * WHAT IT DOES: Draws one puff of light smoke and moves it on.
 * HOW: An animated sprite that faces the camera, one of two kinds with a size of its own. Only the first kind moves. It ends with its last picture.
 * Entry: nothing; the running task holds place and step, and the kind in stepD. Exit: the packet pointer moves on.
 */
void DrawNapalmSmokePuff(void)
{
    MovingEffectTask *puff;

    puff = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&puff->place, napalm_smoke_sizes[puff->stepD], 0);
    napalm_smoke_request.frame = puff->frame;
    napalm_smoke_request.animation = (SpriteAnimation *)napalm_smoke_animations[puff->stepD];
    DRAW_SPRITE(&napalm_smoke_request, napalm_packet_pointer);
    if (!battle_paused) {
        if (puff->stepD == 0) {
            puff->place.vx += puff->step.vx;
            puff->place.vy += puff->step.vy;
            puff->place.vz += puff->step.vz;
        }
        puff->frame++;
        if (puff->frame == napalm_smoke_animations[puff->stepD]->frames) {
            puff->state = -1;
        }
    }
}

/*
 * @routine m_napalm 801B060C DrawNapalmBlackSmoke
 * WHAT IT DOES: Draws one cloud of the black smoke round the dome of fire.
 * HOW: An animated sprite that faces the camera and gets darker in every frame. It ends with its last picture.
 * Entry: nothing; the running drawing task holds the place. Exit: the battle's packet pointer moves on.
 */
void DrawNapalmBlackSmoke(void)
{
    MovingEffectTask *cloud;

    cloud = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&cloud->place, 0x1800, 0);
    napalm_black_smoke_request.frame = cloud->frame;
    napalm_black_smoke_request.colour.r = napalm_black_smoke_request.colour.g = napalm_black_smoke_request.colour.b = 64 - cloud->frame * 4;
    DRAW_SPRITE(&napalm_black_smoke_request, battle_packet_pointer);
    if (!battle_paused) {
        cloud->frame++;
        if (cloud->frame >= napalm_black_smoke_picture_count) {
            cloud->state = -1;
        }
    }
}

/*
 * @routine m_napalm 801B06F0 RunNapalmSideSmoke
 * WHAT IT DOES: Lets a trail of smoke puffs go out to one side of the launcher.
 * HOW: Moves an unseen point that falls faster and faster and leaves a puff of the second kind there in each of 10 frames.
 * Entry: nothing; the running task holds place and step. Exit: a task more.
 */
void RunNapalmSideSmoke(void)
{
    MovingEffectTask *point;
    MovingEffectTask *puff;

    point = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        point->place.vx += point->step.vx;
        point->place.vy += point->step.vy;
        point->place.vz += point->step.vz;
        point->step.vy += 10;
        puff = &effect_tasks[StartEffectTask(DrawNapalmSmokePuff)];
        puff->place.vx = point->place.vx;
        puff->place.vy = point->place.vy;
        puff->place.vz = point->place.vz;
        puff->stepD = 1;
        point->frame++;
        if (point->frame == 10) {
            point->state = -1;
        }
    }
}

/*
 * @routine m_napalm 801B07D4 DrawNapalmMissile
 * WHAT IT DOES: Draws the missile with its flame and its trail, and moves it on.
 * HOW: The model is tilted and turned the way it flies. The flame at its place changes between three pictures. The trail is 12 sprites in a row
 *      behind the missile; the space between them is 80 in one frame and 160 in the next. It ends after 10 frames.
 * Entry: nothing; the running task holds place, step and its turn in valueC. Exit: the packet pointer moves on.
 */
void DrawNapalmMissile(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR place;
    SVECTOR step;
    MovingEffectTask *missile;
    s16 i;

    missile = &effect_tasks[current_effect_task];
    napalm_missile_turn.vx = -0x400;
    napalm_missile_turn.vy = -0x400;
    napalm_missile_turn.vz = 0;
    RotMatrix(&napalm_missile_turn, &matrix);
    RotMatrixY(missile->valueC, &matrix);
    ScaleMatrix(&matrix, &napalm_missile_scale);
    matrix.t[0] = missile->place.vx;
    matrix.t[1] = missile->place.vy;
    matrix.t[2] = missile->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&napalm_missile_request, napalm_packet_pointer);
    PlaceScaledBillboard(&missile->place, 0x2000, 0);
    napalm_flame_request.frame = missile->frame % 3;
    DRAW_SPRITE(&napalm_flame_request, napalm_packet_pointer);
    place.vx = missile->place.vx;
    place.vy = missile->place.vy;
    place.vz = missile->place.vz;
    step.vx = -rsin(missile->valueC) * (missile->frame % 2 * 80 + 80) >> 12;
    step.vz = -rcos(missile->valueC) * (missile->frame % 2 * 80 + 80) >> 12;
    for (i = 0; i < TRAIL_PIECES; i++) {
        PlaceScaledBillboard(&place, 0x2000, 0);
        napalm_trail_request.frame = i >> 1;
        DRAW_SPRITE(&napalm_trail_request, napalm_packet_pointer);
        place.vx += step.vx;
        place.vz += step.vz;
    }
    if (!battle_paused) {
        missile->place.vx += missile->step.vx;
        missile->place.vy += missile->step.vy;
        missile->place.vz += missile->step.vz;
        missile->frame++;
        if (missile->frame == FLIGHT_FRAMES) {
            missile->state = -1;
        }
    }
}

/*
 * @routine m_napalm 801B0B10 DrawNapalmFragment
 * WHAT IT DOES: Draws one glowing fragment thrown up at the target and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
 *      bounces off the ground and gets darker in its last 8 frames. It ends after 30 frames.
 * Entry: nothing; the running task holds place, step, the turn in stepC and the picture in stepD. Exit: the battle's packet pointer moves on.
 */
void DrawNapalmFragment(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *piece;
    s16 light;
    s16 i;

    piece = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    light = piece->frame < 22 ? 8 : 30 - piece->frame;
    turn.vx = turn.vy = 0;
    turn.vz = piece->stepC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&piece->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    napalm_fragment_request.frame = piece->stepD;
    napalm_fragment_request.colour.cd = light == 8 ? 0x2C : 0x2E;
    napalm_fragment_request.colour.r = napalm_fragment_request.colour.g = napalm_fragment_request.colour.b = light << 4;
    DRAW_SPRITE(&napalm_fragment_request, battle_packet_pointer);
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        if (piece->place.vy > 0) {
            piece->place.vy = 0;
            piece->step.vy *= -1;
        }
        piece->step.vy += 20;
        piece->stepC += 0x200;
        piece->frame++;
        if (piece->frame == 30) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_napalm 801B0E74 DrawNapalmExplosion
 * WHAT IT DOES: Draws the dome of fire at the target and changes its shape.
 * HOW: Three models lie in each other, turn and grow; the last has its own shade and shows more as the light goes down. Each corner of the first
 *      one goes on a straight line from its place in one model to its place in another. For 22 frames 4 clouds of black smoke start on a growing
 *      circle. The point the camera looks at shakes up and down. The light goes down after frame 22; the dome ends after 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
 */
void DrawNapalmExplosion(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR unused[3];          /* never used; the original keeps room for it */
    VECTOR scale;
    MovingEffectTask *dome;
    MovingEffectTask *cloud;
    SVECTOR *from;
    SVECTOR *to;
    SVECTOR *corners;
    SVECTOR *near;
    SVECTOR *far;
    SVECTOR *corner;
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
    napalm_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    napalm_dome_request.fade = napalm_dome_light << 4;
    napalm_dome_request.model = (s32 *)&napalm_dome_model;
    DRAW_MODEL(&napalm_dome_request, napalm_packet_pointer);
    napalm_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    napalm_dome_request.model = napalm_dome_inner_model;
    DRAW_MODEL(&napalm_dome_request, napalm_packet_pointer);
    napalm_dome_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    napalm_dome_request.model = napalm_dome_shade_model;
    napalm_dome_request.fade = 0x1000 - napalm_dome_light * 512;
    DRAW_MODEL(&napalm_dome_request, napalm_packet_pointer);
    if (!battle_paused) {
        from = napalm_dome_first_corners;
        to = napalm_dome_last_corners;
        corners = napalm_dome_model.corners;
        count = napalm_dome_model.cornerBytes / 8;
        for (i = 0; i < count; i++) {
            near = &from[i];
            far = &to[i];
            corner = &corners[i];
            corner->vx = near->vx + (far->vx - near->vx) * dome->frame / EXPLOSION_FRAMES;
            corner->vy = near->vy + (far->vy - near->vy) * dome->frame / EXPLOSION_FRAMES;
            corner->vz = near->vz + (far->vz - near->vz) * dome->frame / EXPLOSION_FRAMES;
        }
        if (dome->frame < 22) {
            distance = dome->frame * 80;
            for (i = 0; i < SMOKE_A_FRAME; i++) {
                angle = rand() % 0x1000;
                cloud = &drawTasks[StartDrawTask(DrawNapalmBlackSmoke)];
                cloud->place.vx = dome->place.vx + (rcos(angle) * distance >> 12);
                cloud->place.vz = dome->place.vz + (rsin(angle) * distance >> 12);
                cloud->place.vy = -150;
                cloud->stepD = 2;
            }
        }
        camera_target.vy += dome->frame % 2 * 16 - 8;
        if (dome->frame > 22) {
            napalm_dome_light--;
        }
        dome->frame++;
        if (dome->frame == EXPLOSION_FRAMES) {
            dome->state = -1;
        }
    }
}

/*
 * @routine m_napalm 801B12D8 RunNapalmEffect
 * WHAT IT DOES: Runs Napalm on one target frame by frame.
 * HOW: Smoke goes out from the launcher in all directions for 10 frames, 4 puffs a frame, and in frame 5 a trail to each side. The missile leaves
 *      in frame 10. Frame 20 opens the dome with a ring and throws up 20 fragments with a sound. Frame 40 tells the battle of the hit. The task
 *      ends at 55.
 * Entry: nothing; the running task has the launcher's place, and the target's middle where others have their step. Exit: nothing.
 */
void RunNapalmEffect(void)
{
    MATRIX unusedMatrix;        /* these three are never used; the original keeps room for them */
    VECTOR unusedScale;
    SVECTOR unusedTurn;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;
    s32 aside;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame < 10) {
            for (i = 0; i < SMOKE_A_FRAME; i++) {
                piece = &effect_tasks[StartEffectTask(DrawNapalmSmokePuff)];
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
                piece = &effect_tasks[StartEffectTask(RunNapalmSideSmoke)];
                piece->place.vx = task->place.vx;
                piece->place.vy = task->place.vy;
                piece->place.vz = task->place.vz;
                aside = i * 600 - 300;
                piece->step.vx = rsin(angle + aside) * 150 >> 12;
                piece->step.vz = rcos(angle + aside) * 150 >> 12;
                piece->step.vy = -rand() % 50 - 50;
            }
        }
        if (task->frame == 10) {
            piece = &effect_tasks[StartEffectTask(DrawNapalmMissile)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->step.vx = (task->step.vx - task->place.vx) / FLIGHT_FRAMES;
            piece->step.vy = (task->step.vy - task->place.vy) / FLIGHT_FRAMES;
            piece->step.vz = (task->step.vz - task->place.vz) / FLIGHT_FRAMES;
            piece->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
        }
        if (task->frame == 40) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 20) {
            piece = &effect_tasks[StartEffectTask(DrawNapalmExplosion)];
            piece->place.vx = task->step.vx;
            piece->place.vy = 0;
            piece->place.vz = task->step.vz;
            piece = &effect_tasks[StartEffectTask(DrawNapalmRing)];
            piece->place.vx = task->step.vx;
            piece->place.vy = -300;
            piece->place.vz = task->step.vz;
            for (i = 0; i < FRAGMENTS; i++) {
                piece = &effect_tasks[StartEffectTask(DrawNapalmFragment)];
                piece->place.vx = task->step.vx;
                piece->place.vz = task->step.vz;
                piece->place.vy = 0;
                RandomPointOnSphere(-250, 100, &piece->step);
                piece->stepD = rand() % 7;
            }
            PlayBattleSoundAtActor(374, task->target, 64);
        }
        task->frame++;
        if (task->frame == 55) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_napalm 801B17AC StartNapalmOnTarget
 * WHAT IT DOES: Starts Napalm on one target.
 * HOW: Keeps the place of the attacker's launcher and the target's middle. The attacker gives a sound.
 * Entry: target, attacker. Exit: one task more.
 */
void StartNapalmOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunNapalmEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    PlayBattleSoundAtActor(130, attacker, 64);
}
