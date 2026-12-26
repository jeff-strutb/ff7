/* An attack of an enemy that fires missiles one after the other: two missiles with fire and sparks behind them, and at the target a dome of light
 * with a ring, clouds of dust and glowing fragments. */
#include "../m_dokufuki/battle_effect_calls.h"

#define FRAGMENTS 20
#define DUST_A_FRAME 6
#define TAIL_PICTURES 12
#define SPARKS_A_FRAME 10
#define LAUNCH_FRAMES 6                 /* the missile rises before it flies at the target */
#define HALF_CLEAR_DOT 0x6A             /* the kind of a packet for one dot */

extern s32 missile_volley_dome_model[];
extern s32 missile_volley_dome_shade_model[];
extern s32 missile_volley_fire_frames;
extern TintedSpriteRequest missile_volley_fragment_request;
extern SVECTOR missile_volley_ring_turn;
extern ModelDrawRequest missile_volley_ring_request;
extern s16 missile_volley_dome_light;
extern ModelDrawRequest missile_volley_dome_request;
extern VECTOR volley_missile_scale;
extern ModelDrawRequest volley_missile_request;
extern SpriteFrameRequest volley_missile_fire_request;
extern SpriteFrameRequest volley_missile_tail_request;
extern void *missile_volley_packets;

extern MATRIX *RotMatrixY(s32 angle, MATRIX *m);
extern void SetTile1(TILE_1 *tile);

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);
extern void DrawMissileVolleySmoke(void);

/*
 * @routine m_rmissile 801B0640 DrawMissileVolleyFragment
 * WHAT IT DOES: Draws one glowing fragment thrown up by the missiles and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made twice as large. It falls,
 *      bounces off the ground and gets darker in its last 8 frames. It ends after 30 frames.
 * Entry: nothing; the running task holds the place, the step, the turn in stepC and the picture in valueD. Exit: the packet pointer moves on.
 */
void DrawMissileVolleyFragment(void)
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
    missile_volley_fragment_request.frame = piece->valueD;
    missile_volley_fragment_request.colour.cd = light == 8 ? 0x2C : 0x2E;
    missile_volley_fragment_request.colour.r = missile_volley_fragment_request.colour.g = missile_volley_fragment_request.colour.b = light << 4;
    DRAW_SPRITE(&missile_volley_fragment_request, battle_packet_pointer);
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
 * @routine m_rmissile 801B085C DrawMissileVolleyRing
 * WHAT IT DOES: Draws the ring that spreads from the place that was hit.
 * HOW: The ring grows from nothing and fades out in 15 frames. The far colour is the one that was set last.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawMissileVolleyRing(void)
{
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    RotMatrix(&missile_volley_ring_turn, &matrix);
    scale.vx = scale.vy = scale.vz = ring->frame * 1500;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    missile_volley_ring_request.fade = ring->frame * 256;
    DRAW_MODEL(&missile_volley_ring_request, missile_volley_packets);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 15) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_rmissile 801B0994 DrawMissileVolleyExplosion
 * WHAT IT DOES: Draws the dome of light that opens where the missiles hit.
 * HOW: Two domes turn against each other and grow; the outer one is drawn a second time with its own shade. For 22 frames 6 clouds of dust start
 *      on a growing circle. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the dome ends at 30.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
 */
void DrawMissileVolleyExplosion(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR unused[3];          /* never used; the original keeps room for it */
    VECTOR scale;
    MovingEffectTask *dome;
    MovingEffectTask *cloud;
    s16 distance;
    s16 angle;
    s16 i;

    dome = &effect_tasks[current_effect_task];
    turn.vy = dome->frame * 64;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = dome->frame * 300 + 0x1000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    missile_volley_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    missile_volley_dome_request.model = missile_volley_dome_model;
    missile_volley_dome_request.fade = missile_volley_dome_light << 3;
    DRAW_MODEL(&missile_volley_dome_request, missile_volley_packets);
    missile_volley_dome_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    missile_volley_dome_request.model = missile_volley_dome_shade_model;
    missile_volley_dome_request.fade = 0x1000 - missile_volley_dome_light * 512;
    DRAW_MODEL(&missile_volley_dome_request, missile_volley_packets);
    turn.vy = -dome->frame * 64;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = dome->frame * 280 + 0x800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    missile_volley_dome_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    missile_volley_dome_request.model = missile_volley_dome_model;
    missile_volley_dome_request.fade = missile_volley_dome_light << 3;
    DRAW_MODEL(&missile_volley_dome_request, missile_volley_packets);
    if (!battle_paused) {
        if (dome->frame < 22) {
            distance = dome->frame * 80;
            for (i = 0; i < DUST_A_FRAME; i++) {
                angle = rand() % 0x1000;
                cloud = &drawTasks[StartDrawTask(DrawMissileVolleySmoke)];
                cloud->place.vx = dome->place.vx + (rcos(angle) * distance >> 12);
                cloud->place.vz = dome->place.vz + (rsin(angle) * distance >> 12);
                cloud->place.vy = -150;
                cloud->valueD = 2;
            }
        }
        camera_target.vy += dome->frame % 2 * 16 - 8;
        if (dome->frame > 14) {
            missile_volley_dome_light--;
        }
        dome->frame++;
        if (dome->frame == 30) {
            dome->state = -1;
        }
    }
}

/*
 * @routine m_rmissile 801B0DA0 DrawVolleyMissile
 * WHAT IT DOES: Draws one missile with its fire and sparks and moves it on.
 * HOW: The missile is a model turned the way it flies. The fire is a sprite 100 behind it. From frame 6 on 12 pictures lie in a row behind that; the
 *      row is twice as long in every second frame. 10 dots of light show at random around the fire. In its first 6 frames the missile rises and
 *      goes on by a quarter of its step, then by the whole step. It ends after 20 frames.
 * Entry: nothing; the running task holds the place, the step, the angle in valueC and how fast it falls in stepD. Exit: the packet pointer moves on.
 */
void DrawVolleyMissile(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR fire;
    SVECTOR place;
    SVECTOR step;
    s32 flag;
    s32 cue;
    MovingEffectTask *missile;
    TILE_1 *spark;
    s32 depth;
    s16 i;

    missile = &effect_tasks[current_effect_task];
    turn.vx = -0x400;
    turn.vy = -0x400;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    RotMatrixY(missile->valueC, &matrix);
    ScaleMatrix(&matrix, &volley_missile_scale);
    matrix.t[0] = missile->place.vx;
    matrix.t[1] = missile->place.vy;
    matrix.t[2] = missile->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    DRAW_MODEL(&volley_missile_request, missile_volley_packets);
    turn.vy = missile->valueC;
    turn.vx = turn.vz = 0;
    fire.vx = fire.vy = 0;
    fire.vz = -100;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = missile->place.vx;
    matrix.t[1] = missile->place.vy;
    matrix.t[2] = missile->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&fire, &fire, &flag);
    PlaceScaledBillboard(&fire, 0x2000, 0);
    volley_missile_fire_request.frame = missile->frame % missile_volley_fire_frames;
    DRAW_SPRITE(&volley_missile_fire_request, missile_volley_packets);
    if (missile->frame >= LAUNCH_FRAMES) {
        place.vx = fire.vx;
        place.vy = fire.vy;
        place.vz = fire.vz;
        step.vx = -rsin(missile->valueC) * (missile->frame % 2 * 80 + 80) >> 12;
        step.vz = -rcos(missile->valueC) * (missile->frame % 2 * 80 + 80) >> 12;
        for (i = 0; i < TAIL_PICTURES; i++) {
            PlaceScaledBillboard(&place, 0x2000, 0);
            volley_missile_tail_request.frame = i >> 1;
            DRAW_SPRITE(&volley_missile_tail_request, missile_volley_packets);
            place.vx += step.vx;
            place.vz += step.vz;
        }
    }
    if (!battle_paused) {
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        for (i = 0; i < SPARKS_A_FRAME; i++) {
            place.vx = fire.vx + rand() % 400 - 200;
            place.vy = fire.vy + rand() % 400 - 200;
            place.vz = fire.vz + rand() % 400 - 200;
            spark = missile_volley_packets;
            SetTile1(spark);
            spark->code = HALF_CLEAR_DOT;
            depth = RotTransPers(&place, (u32 *)&spark->x0, &cue, &flag);
            if (depth > 0) {
                spark->r0 = 128;
                spark->g0 = 64;
                spark->b0 = 32;
                AddPrim(&battle_frame->depths[depth >> 2], spark);
                missile_volley_packets = spark + 1;
            }
        }
        if (missile->frame < LAUNCH_FRAMES) {
            missile->place.vx += missile->step.vx >> 2;
            missile->place.vy += (missile->step.vy >> 2) + missile->stepD;
            missile->place.vz += missile->step.vz >> 2;
            missile->stepD -= 5;
        }
        if (missile->frame >= LAUNCH_FRAMES) {
            missile->place.vx += missile->step.vx;
            missile->place.vy += missile->step.vy - 10;
            missile->place.vz += missile->step.vz;
        }
        missile->frame++;
        if (missile->frame == 20) {
            missile->state = -1;
        }
    }
}

/*
 * @routine m_rmissile 801B134C RunMissileVolley
 * WHAT IT DOES: Runs the volley on one target frame by frame.
 * HOW: Frames 0 and 5 start a missile, the second one 150 higher, each with a sound at the attacker. Frame 20 opens the dome with a ring and throws
 *      up 20 fragments with a sound at the target. Frame 50 tells the battle of the hit. The task ends at 60.
 * Entry: nothing; the running task has the place the missiles leave from, and the target's middle where others have their step.
 * Exit: nothing.
 */
void RunMissileVolley(void)
{
    MATRIX unusedMatrix;        /* neither is used; the original keeps room for them */
    SVECTOR unusedPlaces[3];
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame <= 5 && !(task->frame % 5)) {
            piece = &effect_tasks[StartEffectTask(DrawVolleyMissile)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy - task->frame * 30;
            piece->place.vz = task->place.vz;
            piece->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece->step.vx = (task->step.vx - task->place.vx) / 15;
            piece->step.vy = (task->step.vy - task->place.vy) / 15;
            piece->step.vz = (task->step.vz - task->place.vz) / 15;
            piece->stepD = 50;
            PlayBattleSoundAtActor(130, task->otherActor, 64);
        }
        if (task->frame == 50) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 20) {
            piece = &effect_tasks[StartEffectTask(DrawMissileVolleyExplosion)];
            piece->place.vx = task->step.vx;
            piece->place.vy = 0;
            piece->place.vz = task->step.vz;
            piece->valueD = 0;
            piece = &effect_tasks[StartEffectTask(DrawMissileVolleyRing)];
            piece->place.vx = task->step.vx;
            piece->place.vy = -300;
            piece->place.vz = task->step.vz;
            for (i = 0; i < FRAGMENTS; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMissileVolleyFragment)];
                piece->place.vx = task->step.vx;
                piece->place.vz = task->step.vz;
                piece->place.vy = 0;
                RandomPointOnSphere(-250, 100, &piece->step);
                piece->valueD = rand() % 7;
            }
            PlayBattleSoundAtActor(374, task->target, 64);
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_rmissile 801B1654 StartMissileVolleyOnTarget
 * WHAT IT DOES: Starts the volley at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number, and the
 *      attacker's.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartMissileVolleyOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunMissileVolley)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    task->otherActor = attacker;
}
