/* Heat Wave, an attack of an enemy on all targets: a ball of glowing air grows in the middle of the battle, a ring of dust runs over the ground,
 * stones, fragments and flames are thrown up, and the screen turns red. */
#include "../m_raise/spell_calls.h"

#define GROUND_FRAMES 20

extern u8 heat_wave_textures[];
extern s32 heat_wave_ball_shell_model[];
extern s16 heat_wave_red_level;
extern ModelDrawRequest heat_wave_ball_request;
extern s32 *heat_wave_ball_models[];
extern TintedSpriteRequest heat_wave_ball_light_request;
extern s16 heat_wave_ball_light;
extern VECTOR heat_wave_stone_scale;
extern ModelDrawRequest heat_wave_stone_request;
extern s32 *heat_wave_stone_models[];
extern TintedSpriteRequest heat_wave_fragment_request;
extern ModelDrawRequest heat_wave_ring_request;
extern TintedSpriteRequest heat_wave_dust_request;
extern VECTOR heat_wave_ball_scale;
extern void *heat_wave_packet_pointer;
extern s16 heat_wave_targets;

extern void HeatWavePacketBufferTask(void);
extern void DrawHeatWaveDust(void);

/*
 * @routine m_netsu 801B008C RunHeatWaveRedScreen
 * WHAT IT DOES: Lets the whole screen turn red and back.
 * HOW: The red grows by 15 in each of the first 16 frames and goes down as fast from frame 17 on. It ends after 32 frames.
 * Entry: nothing. Exit: the battle's packet pointer moves on.
 */
void RunHeatWaveRedScreen(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(heat_wave_red_level, 0, 0);
    if (!battle_paused) {
        if (task->frame < 16) {
            heat_wave_red_level += 15;
        }
        if (task->frame > 16) {
            heat_wave_red_level -= 15;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_netsu 801B016C DrawHeatWaveBall
 * WHAT IT DOES: Draws the ball of glowing air in the middle of the battle.
 * HOW: It grows by a quarter of its size in each frame. An outer shell with its own shade shows more as the light goes down, the inside is one of
 *      ten models by turns, and a sprite lies over them. The point the camera looks at shakes up and down. The light goes down from frame 15 on;
 *      the ball ends after 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; the camera's target is changed.
 */
void DrawHeatWaveBall(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *ball;

    ball = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = 0;
    RotMatrix(&turn, &matrix);
    heat_wave_ball_scale.vx = heat_wave_ball_scale.vy = heat_wave_ball_scale.vz = ball->frame * 0x400;
    ScaleMatrix(&matrix, &heat_wave_ball_scale);
    matrix.t[0] = ball->place.vx;
    matrix.t[1] = ball->place.vy;
    matrix.t[2] = ball->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    heat_wave_ball_request.model = heat_wave_ball_shell_model;
    heat_wave_ball_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    heat_wave_ball_request.fade = 0x1000 - heat_wave_ball_light * 128;
    DRAW_MODEL(&heat_wave_ball_request, heat_wave_packet_pointer);
    heat_wave_ball_request.model = heat_wave_ball_models[ball->frame % 10];
    heat_wave_ball_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    heat_wave_ball_request.fade = heat_wave_ball_light * 8;
    DRAW_MODEL(&heat_wave_ball_request, heat_wave_packet_pointer);
    PlaceScaledBillboard(&ball->place, 0x2000, 0);
    heat_wave_ball_light_request.colour.r = heat_wave_ball_light_request.colour.g = heat_wave_ball_light_request.colour.b = heat_wave_ball_light * 8;
    DRAW_SPRITE(&heat_wave_ball_light_request, heat_wave_packet_pointer);
    if (!battle_paused) {
        camera_target.vy += 32 - ball->frame % 2 * 64;
        if (ball->frame > 14) {
            heat_wave_ball_light--;
        }
        ball->frame++;
        if (ball->frame == 30) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_netsu 801B04EC DrawHeatWaveStone
 * WHAT IT DOES: Draws one stone that is torn up from the ground.
 * HOW: One of four models. It rises by 100 a frame, turns, and gets darker for 15 frames.
 * Entry: nothing; the running task holds the place, the turn in valueC and the model in stepC. Exit: the packet pointer moves on.
 */
void DrawHeatWaveStone(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *stone;

    stone = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = 0;
    turn.vz = stone->valueC;
    RotMatrix(&turn, &matrix);
    ScaleMatrix(&matrix, &heat_wave_stone_scale);
    matrix.t[0] = stone->place.vx;
    matrix.t[1] = stone->place.vy;
    matrix.t[2] = stone->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    heat_wave_stone_request.fade = 128 - stone->frame * 8;
    heat_wave_stone_request.model = heat_wave_stone_models[stone->stepC];
    DRAW_MODEL(&heat_wave_stone_request, heat_wave_packet_pointer);
    if (!battle_paused) {
        stone->place.vy -= 100;
        stone->valueC += 0x100;
        stone->frame++;
        if (stone->frame == 15) {
            stone->state = -1;
        }
    }
}

/*
 * @routine m_netsu 801B0644 DrawHeatWaveFragment
 * WHAT IT DOES: Draws one glowing fragment that flies up from the ground.
 * HOW: One of sixteen pictures that faces the camera. It rises by 300 a frame and gets darker for 15 frames.
 * Entry: nothing; the running task holds the place, and the picture in stepC. Exit: the packet pointer moves on.
 */
void DrawHeatWaveFragment(void)
{
    MovingEffectTask *piece;

    piece = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&piece->place, 0x2000, 0);
    heat_wave_fragment_request.frame = piece->stepC;
    heat_wave_fragment_request.colour.r = heat_wave_fragment_request.colour.g = heat_wave_fragment_request.colour.b = 128 - piece->frame * 8;
    DRAW_SPRITE(&heat_wave_fragment_request, heat_wave_packet_pointer);
    if (!battle_paused) {
        piece->place.vy -= 300;
        piece->frame++;
        if (piece->frame == 15) {
            piece->state = -1;
        }
    }
}

/*
 * @routine m_netsu 801B072C DrawHeatWaveGroundRing
 * WHAT IT DOES: Draws the ring that spreads from the ball and the dust that runs over the ground, and throws up what lies there.
 * HOW: The ring is a model that turns, the dust a sprite laid flat on the ground; both grow and get darker for 20 frames. In each frame two
 *      fragments, a stone and four flames start at random places on a circle that grows with them.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on; seven tasks more.
 */
void DrawHeatWaveGroundRing(void)
{
    VECTOR scale;
    SVECTOR turn;
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *ring;
    MovingEffectTask *piece;
    s16 distance;
    s16 angle;
    s16 i;

    ring = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = ring->frame << 6;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = ring->frame * 2000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    heat_wave_ring_request.fade = 128 - ring->frame * 6;
    DRAW_MODEL(&heat_wave_ring_request, heat_wave_packet_pointer);
    turn.vz = turn.vy = 0;
    turn.vx = 0x400;
    RotMatrix(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = ring->frame * 800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    heat_wave_dust_request.colour.r = heat_wave_dust_request.colour.g = heat_wave_dust_request.colour.b = 128 - ring->frame * 6;
    DRAW_SPRITE(&heat_wave_dust_request, heat_wave_packet_pointer);
    if (!battle_paused) {
        distance = ring->frame * 240;
        for (i = 0; i < 2; i++) {
            piece = &effect_tasks[StartEffectTask(DrawHeatWaveFragment)];
            angle = rand() % 0x1000;
            piece->place.vx = rcos(angle) * distance >> 12;
            piece->place.vz = rsin(angle) * distance >> 12;
            piece->place.vy = 0;
            piece->stepC = rand() % 16;
        }
        piece = &effect_tasks[StartEffectTask(DrawHeatWaveStone)];
        angle = rand() % 0x1000;
        piece->place.vx = rcos(angle) * distance >> 12;
        piece->place.vz = rsin(angle) * distance >> 12;
        piece->place.vy = 0;
        piece->stepC = rand() % 4;
        piece->valueC = rand() % 0x1000;
        for (i = 0; i < 4; i++) {
            piece = &effect_tasks[StartEffectTask(DrawHeatWaveDust)];
            angle = rand() % 0x1000;
            piece->place.vx = rcos(angle) * distance >> 12;
            piece->place.vz = rsin(angle) * distance >> 12;
            piece->place.vy = 0;
        }
        ring->frame++;
        if (ring->frame == GROUND_FRAMES) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_netsu 801B0BB0 RunHeatWaveEffect
 * WHAT IT DOES: Runs Heat Wave frame by frame.
 * HOW: Frame 0 starts the ball and the ring, 1200 above the middle of the battle. Frame 12 starts the red screen, frame 28 lets the stage get
 *      light again, and frame 35 tells the battle of the hit on each target. The task ends at 50.
 * Entry: nothing. Exit: the targets are told of the hit.
 */
void RunHeatWaveEffect(void)
{
    MATRIX unusedMatrix;        /* these two are never used; the original keeps room for them */
    VECTOR unusedScale;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawHeatWaveBall)];
            piece->place.vx = 0;
            piece->place.vy = -1200;
            piece->place.vz = 0;
            piece = &effect_tasks[StartEffectTask(DrawHeatWaveGroundRing)];
            piece->place.vx = 0;
            piece->place.vy = -1200;
            piece->place.vz = 0;
        }
        if (task->frame == 12) {
            StartEffectTask(RunHeatWaveRedScreen);
        }
        if (task->frame == 28) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame == 35) {
            for (i = 0; i < ACTORS; i++) {
                if (heat_wave_targets & 1 << i) {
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
 * @routine m_netsu 801B0D0C StartHeatWaveEffect
 * WHAT IT DOES: Starts Heat Wave.
 * HOW: Starts the task that changes the packet buffers and loads the textures. Its own task is given a place on the attacker and the middle of the
 *      targets, which nothing reads.
 * Entry: targets, attacker. Exit: the targets are kept; two tasks more.
 */
void StartHeatWaveEffect(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(HeatWavePacketBufferTask);
    EffectTexturesLoad(heat_wave_textures, 0, 0, 0);
    heat_wave_targets = targets;
    task = &effect_tasks[StartEffectTask(RunHeatWaveEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetTargetsCentre(targets, &task->step);
}
