/* The attack Electric Blast: lightning strikes all over the stage, then a ball of lightning with rings around it goes off over the middle, a blue
 * glow
 * lies over the whole screen, and all targets are hit at once. */
#include "../m_raise/spell_calls.h"

#define BALL_MODELS 8
#define BOLT_FRAMES 12                  /* the ball sends out one bolt in each of them */
#define STRIKE_FRAMES 28
#define BLAST_HEIGHT 1200

extern u8 electric_blast_textures[];
extern s32 electric_blast_upper_ring_model[];
extern s32 electric_blast_ground_ring_model[];
extern s32 electric_blast_ball_shell_model[];
extern s32 electric_blast_dome_model_1[];
extern s32 electric_blast_dome_model_2[];
extern SpriteFrameRequest electric_blast_bolt_request;
extern LongAnimation *electric_blast_bolt_animations[];
extern ModelDrawRequest electric_blast_dome_request;
extern SpriteFrameRequest electric_blast_dome_light_request;
extern SpriteFrameRequest electric_blast_lightning_request;
extern SpriteAnimation *electric_blast_lightning_animations[];
extern s16 electric_blast_lightning_pictures[STRIKE_FRAMES];
extern ModelDrawRequest electric_blast_ball_request;
extern s32 *electric_blast_ball_models[BALL_MODELS];
extern TintedSpriteRequest electric_blast_ball_light_request;
extern s16 electric_blast_bolt_turns[BOLT_FRAMES];
extern s16 electric_blast_ball_brightness;
extern ModelDrawRequest electric_blast_ring_request;
extern SVECTOR electric_blast_ring_turn;
extern s32 electric_blast_dome_brightness;
extern VECTOR electric_blast_dome_scale;
extern VECTOR electric_blast_ball_scale;
extern VECTOR electric_blast_ring_scale;
extern void *electric_blast_packet_pointer;
extern s16 electric_blast_targets;

extern s16 currentDrawTask;

extern void ElectricBlastPacketBufferTask(void);
extern void RunElectricBlastBlue(void);
extern void DrawElectricBlastDust(void);
extern void DrawElectricBlastStone(void);
extern void DrawElectricBlastFragment(void);

/*
 * @routine m_tbreath 801B04C0 DrawElectricBlastBolt
 * WHAT IT DOES: Draws one bolt that shoots out of the ball of lightning.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight and made three times as large. One of two
 *      animations runs, one picture for each frame, and the task ends with it.
 * Entry: nothing; the running drawing task holds the place, the turn in step and which animation in stepC. Exit: the packet pointer moves on.
 */
void DrawElectricBlastBolt(void)
{
    MATRIX turned;
    MATRIX size;
    SVECTOR unused;             /* the original keeps room for it */
    s32 flag;
    MovingEffectTask *bolt;
    s16 i;

    bolt = &drawTasks[currentDrawTask];
    for (i = 0; i < 3; i++) {
        size.m[0][i] = size.m[1][i] = size.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&bolt->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x3000;
    RotMatrixYXZ(&bolt->step, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    electric_blast_bolt_request.frame = bolt->frame;
    electric_blast_bolt_request.animation = (SpriteAnimation *)electric_blast_bolt_animations[bolt->stepC];
    DRAW_SPRITE(&electric_blast_bolt_request, battle_packet_pointer);
    if (!battle_paused) {
        bolt->frame++;
        if (bolt->frame == electric_blast_bolt_animations[bolt->stepC]->frames) {
            bolt->state = -1;
        }
    }
}

/*
 * @routine m_tbreath 801B071C DrawElectricBlastDome
 * WHAT IT DOES: Draws the dome of light that grows where lightning has struck.
 * HOW: Two models turn round the upright axis and grow all the time, with a sprite in the middle that changes between two sizes. The models get
 *      darker in the last eight of 28 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawElectricBlastDome(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *dome;

    dome = &effect_tasks[current_effect_task];
    electric_blast_dome_brightness = dome->frame < 20 ? 8 : 28 - dome->frame;
    turn.vx = turn.vz = 0;
    turn.vy = dome->frame << 6;
    RotMatrixYXZ(&turn, &matrix);
    electric_blast_dome_scale.vx = electric_blast_dome_scale.vy = electric_blast_dome_scale.vz = dome->frame * 600;
    ScaleMatrix(&matrix, &electric_blast_dome_scale);
    matrix.t[0] = dome->place.vx;
    matrix.t[1] = dome->place.vy;
    matrix.t[2] = dome->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    electric_blast_dome_request.fade = electric_blast_dome_brightness * 16;
    electric_blast_dome_request.model = electric_blast_dome_model_1;
    DRAW_MODEL(&electric_blast_dome_request, electric_blast_packet_pointer);
    electric_blast_dome_request.model = electric_blast_dome_model_2;
    DRAW_MODEL(&electric_blast_dome_request, electric_blast_packet_pointer);
    PlaceScaledBillboard(&dome->place, dome->frame % 2 * 0x400 + 0x1000, 0);
    DRAW_SPRITE(&electric_blast_dome_light_request, electric_blast_packet_pointer);
    if (!battle_paused) {
        dome->frame++;
        if (dome->frame == 28) {
            dome->state = -1;
        }
    }
}

/*
 * @routine m_tbreath 801B0948 DrawElectricBlastLightning
 * WHAT IT DOES: Draws one stroke of lightning that strikes the stage.
 * HOW: One of two animated sprites that face the camera. A list gives the picture for each of its 28 frames, so that the last ones come twice.
 * Entry: nothing; the running drawing task holds the place and, in stepC, which sprite. Exit: the packet pointer moves on.
 */
void DrawElectricBlastLightning(void)
{
    MovingEffectTask *strike;

    strike = &drawTasks[currentDrawTask];
    PlaceScaledBillboard(&strike->place, 0x2000, 0);
    electric_blast_lightning_request.frame = electric_blast_lightning_pictures[strike->frame];
    electric_blast_lightning_request.animation = electric_blast_lightning_animations[strike->stepC];
    DRAW_SPRITE(&electric_blast_lightning_request, battle_packet_pointer);
    if (!battle_paused) {
        strike->frame++;
        if (strike->frame == STRIKE_FRAMES) {
            strike->state = -1;
        }
    }
}

/*
 * @routine m_tbreath 801B0A2C DrawElectricBlastBall
 * WHAT IT DOES: Draws the ball of lightning and lets bolts shoot out of it.
 * HOW: A shell and one of eight models that change from frame to frame grow around a sprite. For 12 frames one bolt starts in each, in a direction
 *      from a list with a small random part. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the ball ends at
 *      30.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
 */
void DrawElectricBlastBall(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *ball;
    MovingEffectTask *bolt;

    ball = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = 0;
    RotMatrix(&turn, &matrix);
    electric_blast_ball_scale.vx = electric_blast_ball_scale.vy = electric_blast_ball_scale.vz = ball->frame * 0x400;
    ScaleMatrix(&matrix, &electric_blast_ball_scale);
    matrix.t[0] = ball->place.vx;
    matrix.t[1] = ball->place.vy;
    matrix.t[2] = ball->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    electric_blast_ball_request.model = electric_blast_ball_shell_model;
    electric_blast_ball_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    electric_blast_ball_request.fade = 0x1000 - electric_blast_ball_brightness * 128;
    DRAW_MODEL(&electric_blast_ball_request, electric_blast_packet_pointer);
    electric_blast_ball_request.model = electric_blast_ball_models[ball->frame % BALL_MODELS];
    electric_blast_ball_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    electric_blast_ball_request.fade = electric_blast_ball_brightness * 8;
    DRAW_MODEL(&electric_blast_ball_request, electric_blast_packet_pointer);
    PlaceScaledBillboard(&ball->place, 0x2000, 0);
    electric_blast_ball_light_request.colour.r = electric_blast_ball_light_request.colour.g = electric_blast_ball_light_request.colour.b = electric_blast_ball_brightness * 8;
    DRAW_SPRITE(&electric_blast_ball_light_request, electric_blast_packet_pointer);
    if (!battle_paused) {
        if (ball->frame < BOLT_FRAMES) {
            bolt = &drawTasks[StartDrawTask(DrawElectricBlastBolt)];
            bolt->place.vx = ball->place.vx;
            bolt->place.vy = ball->place.vy;
            bolt->place.vz = ball->place.vz;
            bolt->step.vx = bolt->step.vy = 0;
            bolt->step.vz = electric_blast_bolt_turns[ball->frame] * 340 + rand() % 200 - 100;
            bolt->stepC = rand() % 2;
        }
        camera_target.vy += 32 - ball->frame % 2 * 64;
        if (ball->frame > 14) {
            electric_blast_ball_brightness--;
        }
        ball->frame++;
        if (ball->frame == 30) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_tbreath 801B10E4 DrawElectricBlastGroundRing
 * WHAT IT DOES: Draws two rings that spread, one at the height of the ball and one on the ground, and lets puffs and stones fly up under them.
 * HOW: Both turn and get darker; the upper one is larger. Two puffs, three glows and in every second frame a stone start on a circle that grows with
 *      them. The two puffs are one task by mistake: the second round only gives it another place. The task ends after 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; tasks more.
 */
void DrawElectricBlastGroundRing(void)
{
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *ring;
    MovingEffectTask *piece;
    s16 distance;
    s16 angle;
    s16 i;

    ring = &effect_tasks[current_effect_task];
    electric_blast_ring_turn.vx = 0;
    electric_blast_ring_turn.vy = ring->frame << 6;
    electric_blast_ring_turn.vz = 0;
    RotMatrixYXZ(&electric_blast_ring_turn, &matrix);
    electric_blast_ring_scale.vx = electric_blast_ring_scale.vy = electric_blast_ring_scale.vz = ring->frame * 2000;
    ScaleMatrix(&matrix, &electric_blast_ring_scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    electric_blast_ring_request.fade = 128 - ring->frame * 6;
    electric_blast_ring_request.model = electric_blast_upper_ring_model;
    DRAW_MODEL(&electric_blast_ring_request, electric_blast_packet_pointer);
    RotMatrix(&electric_blast_ring_turn, &matrix);
    electric_blast_ring_scale.vx = electric_blast_ring_scale.vy = electric_blast_ring_scale.vz = ring->frame * 800;
    ScaleMatrix(&matrix, &electric_blast_ring_scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    electric_blast_ring_request.fade = 128 - ring->frame * 6;
    electric_blast_ring_request.model = electric_blast_ground_ring_model;
    DRAW_MODEL(&electric_blast_ring_request, electric_blast_packet_pointer);
    if (!battle_paused) {
        distance = ring->frame * 240;
        piece = &effect_tasks[StartEffectTask(DrawElectricBlastFragment)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 0x1000;
            piece->place.vx = rcos(angle) * distance >> 12;
            piece->place.vz = rsin(angle) * distance >> 12;
            piece->place.vy = 0;
            piece->stepC = rand() % 7;
        }
        if (!(ring->frame % 2)) {
            piece = &effect_tasks[StartEffectTask(DrawElectricBlastStone)];
            angle = rand() % 0x1000;
            piece->place.vx = rcos(angle) * distance >> 12;
            piece->place.vz = rsin(angle) * distance >> 12;
            piece->place.vy = 0;
            piece->stepC = rand() % 4;
            piece->valueC = rand() % 0x1000;
        }
        for (i = 0; i < 3; i++) {
            piece = &effect_tasks[StartEffectTask(DrawElectricBlastDust)];
            angle = rand() % 0x1000;
            piece->place.vx = rcos(angle) * distance >> 12;
            piece->place.vz = rsin(angle) * distance >> 12;
            piece->place.vy = 0;
        }
        ring->frame++;
        if (ring->frame == 20) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_tbreath 801B15C4 RunElectricBlast
 * WHAT IT DOES: Runs Electric Blast frame by frame.
 * HOW: In the first eight frames lightning strikes at a random place up to 3000 from the middle of the stage, each time with a dome. Frame 20 starts
 *      the ball and the rings with a sound, frame 32 the blue glow. Frame 48 makes the stage light again, frame 60 tells the battle of the hits, and
 *      the task ends at 70.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunElectricBlast(void)
{
    MATRIX unusedMatrix;        /* neither is used; the original keeps room for them */
    VECTOR unusedScale;
    MovingEffectTask *task;
    MovingEffectTask *part;
    MovingEffectTask *dome;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < 8) {
            part = &drawTasks[StartDrawTask(DrawElectricBlastLightning)];
            part->place.vx = rand() % 6000 - 3000;
            part->place.vy = 0;
            part->place.vz = rand() % 6000 - 3000;
            part->stepC = rand() % 2;
            dome = &effect_tasks[StartEffectTask(DrawElectricBlastDome)];
            dome->place.vx = part->place.vx;
            dome->place.vy = 0;
            dome->place.vz = part->place.vz;
        }
        if (task->frame == 20) {
            part = &effect_tasks[StartEffectTask(DrawElectricBlastBall)];
            part->place.vx = 0;
            part->place.vy = -BLAST_HEIGHT;
            part->place.vz = 0;
            part = &effect_tasks[StartEffectTask(DrawElectricBlastGroundRing)];
            part->place.vx = 0;
            part->place.vy = -BLAST_HEIGHT;
            part->place.vz = 0;
            PlayBattleSoundAtActor(356, -1, 64);
        }
        if (task->frame == 32) {
            StartEffectTask(RunElectricBlastBlue);
        }
        if (task->frame == 48) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame == 60) {
            for (i = 0; i < ACTORS; i++) {
                if (electric_blast_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 70) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_tbreath 801B1840 StartElectricBlastTask
 * WHAT IT DOES: Starts Electric Blast.
 * HOW: Starts the task that changes the packet buffers, loads the textures, keeps the targets and starts the one that runs the show. The stage goes
 *      black. The attacker's and the targets' places are given to the task, but nothing uses them.
 * Entry: the targets as bits, the attacker's number. Exit: the tasks run.
 */
void StartElectricBlastTask(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(ElectricBlastPacketBufferTask);
    EffectTexturesLoad(electric_blast_textures, 0, 0, 0);
    electric_blast_targets = targets;
    task = &effect_tasks[StartEffectTask(RunElectricBlast)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetTargetsCentre(targets, &task->step);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 16);
    PlayBattleSoundAtActor(371, -1, 64);
}
