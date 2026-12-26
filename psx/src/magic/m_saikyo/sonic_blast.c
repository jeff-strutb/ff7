/* The attack Sonic Blast: a ball of light with waves around it over the middle of the stage, rings on the ground with stones and clouds of dust
 * flying up, a glow over the whole screen, and one hit on all targets. */
#include "../m_raise/spell_calls.h"

#define WAVES_A_FRAME 4
#define BALL_PICTURES 8
#define BLAST_HEIGHT 1200

extern u8 sonic_blast_textures[];
extern s32 sonic_blast_upper_ring_model[];
extern s32 sonic_blast_ground_ring_model[];
extern s32 sonic_blast_ball_shell_model[];
extern TintedSpriteRequest sonic_blast_wave_request;
extern SpriteAnimation *sonic_blast_wave_animations[];
extern s16 sonic_blast_screen_light;
extern ModelDrawRequest sonic_blast_ball_request;
extern s32 *sonic_blast_ball_models[BALL_PICTURES];
extern TintedSpriteRequest sonic_blast_ball_sprite_request;
extern s16 sonic_blast_ball_light;
extern ModelDrawRequest sonic_blast_stone_request;
extern s32 *sonic_blast_stone_models[];
extern ModelDrawRequest sonic_blast_ring_request;
extern SVECTOR sonic_blast_ring_turn;
extern VECTOR sonic_blast_ball_scale;
extern VECTOR sonic_blast_stone_scale;
extern VECTOR sonic_blast_ring_scale;
extern void *sonic_blast_packets;
extern s16 sonic_blast_targets;

extern s16 currentDrawTask;

extern void SonicBlastPacketBufferTask(void);
extern void DrawSonicBlastDust(void);
extern void DrawSonicBlastFragment(void);

/*
 * @routine m_saikyo 801B008C DrawSonicBlastWave
 * WHAT IT DOES: Draws one wave that flies out of the ball and moves it on.
 * HOW: The place is taken through the camera's matrix, then the sprite is turned about the line of sight, a sixteenth of a turn in each frame. It
 *      gets darker from frame 4 on and ends after 12 frames.
 * Entry: nothing; the running drawing task holds the place, the step and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawSonicBlastWave(void)
{
    MATRIX size;
    MATRIX turned;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *wave;
    s16 light;
    s16 i;

    wave = &drawTasks[currentDrawTask];
    turn.vx = turn.vy = 0;
    turn.vz = wave->frame << 8;
    for (i = 0; i < 3; i++) {
        size.m[i][0] = size.m[i][1] = size.m[i][2] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&wave->place, (VECTOR *)size.t, &flag);
    size.m[0][0] = size.m[1][1] = size.m[2][2] = 0x1400;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&size, &turned);
    SetRotMatrix(&size);
    SetTransMatrix(&size);
    light = wave->frame < 4 ? 8 : 12 - wave->frame;
    sonic_blast_wave_request.animation = sonic_blast_wave_animations[wave->stepC];
    sonic_blast_wave_request.colour.r = sonic_blast_wave_request.colour.g = sonic_blast_wave_request.colour.b = light << 4;
    DRAW_SPRITE(&sonic_blast_wave_request, battle_packet_pointer);
    if (!battle_paused) {
        wave->place.vx += wave->step.vx;
        wave->place.vy += wave->step.vy;
        wave->place.vz += wave->step.vz;
        wave->frame++;
        if (wave->frame == 12) {
            wave->state = -1;
        }
    }
}

/*
 * @routine m_saikyo 801B0274 RunSonicBlastOrangeScreen
 * WHAT IT DOES: Lights the whole screen up in orange and takes the light away again.
 * HOW: The light grows by 15 a frame for 16 frames, stays for one and goes back by as much. The task ends after 32 frames.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void RunSonicBlastOrangeScreen(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(sonic_blast_screen_light, sonic_blast_screen_light >> 2, 0);
    if (!battle_paused) {
        if (task->frame < 16) {
            sonic_blast_screen_light += 15;
        }
        if (task->frame > 16) {
            sonic_blast_screen_light -= 15;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_saikyo 801B035C DrawSonicBlastBall
 * WHAT IT DOES: Draws the ball of light and lets waves fly out of it.
 * HOW: A shell and one of eight models that change from frame to frame grow around a sprite. For 12 frames 4 waves start in directions taken by
 *      chance. The point the camera looks at shakes up and down. The light goes down from frame 15 on; the ball ends at 30.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; drawing tasks more; the camera's target is changed.
 */
void DrawSonicBlastBall(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR way;
    s32 flag;
    MovingEffectTask *ball;
    MovingEffectTask *wave;
    s16 i;

    ball = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = 0;
    RotMatrix(&turn, &matrix);
    sonic_blast_ball_scale.vx = sonic_blast_ball_scale.vy = sonic_blast_ball_scale.vz = ball->frame * 0x400;
    ScaleMatrix(&matrix, &sonic_blast_ball_scale);
    matrix.t[0] = ball->place.vx;
    matrix.t[1] = ball->place.vy;
    matrix.t[2] = ball->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    sonic_blast_ball_request.model = sonic_blast_ball_shell_model;
    sonic_blast_ball_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    sonic_blast_ball_request.fade = 0x1000 - sonic_blast_ball_light * 128;
    DRAW_MODEL(&sonic_blast_ball_request, sonic_blast_packets);
    sonic_blast_ball_request.model = sonic_blast_ball_models[ball->frame % BALL_PICTURES];
    sonic_blast_ball_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    sonic_blast_ball_request.fade = sonic_blast_ball_light * 8;
    DRAW_MODEL(&sonic_blast_ball_request, sonic_blast_packets);
    PlaceScaledBillboard(&ball->place, 0x2000, 0);
    sonic_blast_ball_sprite_request.colour.r = sonic_blast_ball_sprite_request.colour.g = sonic_blast_ball_sprite_request.colour.b = sonic_blast_ball_light * 8;
    DRAW_SPRITE(&sonic_blast_ball_sprite_request, sonic_blast_packets);
    if (!battle_paused) {
        if (ball->frame < 12) {
            for (i = 0; i < WAVES_A_FRAME; i++) {
                wave = &drawTasks[StartDrawTask(DrawSonicBlastWave)];
                wave->place.vx = ball->place.vx;
                wave->place.vy = ball->place.vy;
                wave->place.vz = ball->place.vz;
                way.vy = 400;
                way.vx = way.vz = 0;
                turn.vx = rand() % 0x1000;
                turn.vz = rand() % 0x1000;
                turn.vy = 0;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&way, &wave->step, &flag);
                wave->stepC = rand() % 7;
            }
        }
        camera_target.vy += 32 - ball->frame % 2 * 64;
        if (ball->frame > 14) {
            sonic_blast_ball_light--;
        }
        ball->frame++;
        if (ball->frame == 30) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_saikyo 801B0810 DrawSonicBlastStone
 * WHAT IT DOES: Draws one stone that flies up from the ground and moves it on.
 * HOW: It goes 400 up and turns by a sixteenth in each frame, and gets darker. It ends after 15 frames.
 * Entry: nothing; the running task holds the place, the turn in valueC and which model it is in stepC. Exit: the packet pointer moves on.
 */
void DrawSonicBlastStone(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *stone;

    stone = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = 0;
    turn.vz = stone->valueC;
    RotMatrix(&turn, &matrix);
    sonic_blast_stone_scale.vx = sonic_blast_stone_scale.vy = sonic_blast_stone_scale.vz = 0x1000;
    ScaleMatrix(&matrix, &sonic_blast_stone_scale);
    matrix.t[0] = stone->place.vx;
    matrix.t[1] = stone->place.vy;
    matrix.t[2] = stone->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    sonic_blast_stone_request.fade = 128 - stone->frame * 8;
    sonic_blast_stone_request.model = sonic_blast_stone_models[stone->stepC];
    DRAW_MODEL(&sonic_blast_stone_request, sonic_blast_packets);
    if (!battle_paused) {
        stone->place.vy -= 400;
        stone->valueC += 256;
        stone->frame++;
        if (stone->frame == 15) {
            stone->state = -1;
        }
    }
}

/*
 * @routine m_saikyo 801B0A68 DrawSonicBlastGroundRing
 * WHAT IT DOES: Draws two rings that spread, one at the height of the ball and one on the ground, and lets dust and stones fly up under them.
 * HOW: Both turn and get darker; the upper one is larger. Two clouds, three pieces of dust and in every second frame a stone start on a circle that
 *      grows with them. The two clouds are one task by mistake: the second round only gives it another place. The task ends after 20 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; tasks more.
 */
void DrawSonicBlastGroundRing(void)
{
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *ring;
    MovingEffectTask *piece;
    s16 distance;
    s16 angle;
    s16 i;

    ring = &effect_tasks[current_effect_task];
    sonic_blast_ring_turn.vx = 0;
    sonic_blast_ring_turn.vy = ring->frame << 6;
    sonic_blast_ring_turn.vz = 0;
    RotMatrixYXZ(&sonic_blast_ring_turn, &matrix);
    sonic_blast_ring_scale.vx = sonic_blast_ring_scale.vy = sonic_blast_ring_scale.vz = ring->frame * 2000;
    ScaleMatrix(&matrix, &sonic_blast_ring_scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    sonic_blast_ring_request.fade = 128 - ring->frame * 6;
    sonic_blast_ring_request.model = sonic_blast_upper_ring_model;
    DRAW_MODEL(&sonic_blast_ring_request, sonic_blast_packets);
    RotMatrix(&sonic_blast_ring_turn, &matrix);
    sonic_blast_ring_scale.vx = sonic_blast_ring_scale.vy = sonic_blast_ring_scale.vz = ring->frame * 800;
    ScaleMatrix(&matrix, &sonic_blast_ring_scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    sonic_blast_ring_request.fade = 128 - ring->frame * 6;
    sonic_blast_ring_request.model = sonic_blast_ground_ring_model;
    DRAW_MODEL(&sonic_blast_ring_request, sonic_blast_packets);
    if (!battle_paused) {
        distance = ring->frame * 240;
        piece = &effect_tasks[StartEffectTask(DrawSonicBlastFragment)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 0x1000;
            piece->place.vx = rcos(angle) * distance >> 12;
            piece->place.vz = rsin(angle) * distance >> 12;
            piece->place.vy = 0;
            piece->stepC = rand() % 16;
        }
        if (!(ring->frame % 2)) {
            piece = &effect_tasks[StartEffectTask(DrawSonicBlastStone)];
            angle = rand() % 0x1000;
            piece->place.vx = rcos(angle) * distance >> 12;
            piece->place.vz = rsin(angle) * distance >> 12;
            piece->place.vy = 0;
            piece->stepC = rand() % 4;
            piece->valueC = rand() % 0x1000;
        }
        for (i = 0; i < 3; i++) {
            piece = &effect_tasks[StartEffectTask(DrawSonicBlastDust)];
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
 * @routine m_saikyo 801B0F3C RunSonicBlast
 * WHAT IT DOES: Runs Sonic Blast frame by frame.
 * HOW: Frame 0 starts the ball and the rings over the middle of the stage, with a sound. Frame 12 lights the screen up, frame 28 makes the stage
 *      light again, frame 40 tells the battle of the hits, and the task ends at 50.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunSonicBlast(void)
{
    MATRIX unusedMatrix;        /* neither is used; the original keeps room for them */
    VECTOR unusedScale;
    MovingEffectTask *task;
    MovingEffectTask *part;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            part = &effect_tasks[StartEffectTask(DrawSonicBlastBall)];
            part->place.vx = 0;
            part->place.vy = -BLAST_HEIGHT;
            part->place.vz = 0;
            part = &effect_tasks[StartEffectTask(DrawSonicBlastGroundRing)];
            part->place.vx = 0;
            part->place.vy = -BLAST_HEIGHT;
            part->place.vz = 0;
            PlayBattleSoundAtActor(356, -1, 64);
        }
        if (task->frame == 12) {
            StartEffectTask(RunSonicBlastOrangeScreen);
        }
        if (task->frame == 28) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (sonic_blast_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_saikyo 801B10A8 StartSonicBlastTask
 * WHAT IT DOES: Starts Sonic Blast.
 * HOW: Starts the task that changes the packet buffers, loads the textures, keeps the targets and starts the one that runs the show. The stage goes
 *      black. The attacker's and the targets' places are given to the task, but nothing uses them.
 * Entry: the targets as bits, the attacker's number. Exit: the tasks run.
 */
void StartSonicBlastTask(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(SonicBlastPacketBufferTask);
    EffectTexturesLoad(sonic_blast_textures, 0, 0, 0);
    sonic_blast_targets = targets;
    task = &effect_tasks[StartEffectTask(RunSonicBlast)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetTargetsCentre(targets, &task->step);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 16);
}
