/* Cold Wave: a ring of cold spreads over the ground, throws up ice and mist, and the picture turns blue. */
#include "../m_raise/spell_calls.h"

extern u8 cold_wave_textures[];
extern s16 cold_wave_blue;
extern ModelDrawRequest cold_wave_stone_request;
extern s32 *cold_wave_stone_models[];
extern ModelDrawRequest cold_wave_ring_request;
extern TintedSpriteRequest cold_wave_shine_request;
extern VECTOR cold_wave_stone_scale;
extern VECTOR cold_wave_ring_scale;
extern void *cold_wave_packets;
extern s16 cold_wave_targets;

extern void ColdWavePacketBufferTask(void);
extern void DrawColdWaveBall(void);
extern void DrawColdWaveDust(void);
extern void DrawColdWaveFragment(void);

/*
 * @routine m_reiki 801B008C RunColdWaveBlueScreen
 * WHAT IT DOES: Turns the whole picture blue and back again.
 * HOW: The blue grows by 15 a frame for 16 frames and sinks the same way from frame 17 on. The task ends after 32 frames.
 * Entry: nothing; the running task counts the frames. Exit: the blue in a global; the battle's packet pointer moves on.
 */
void RunColdWaveBlueScreen(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(0, 0, cold_wave_blue);
    if (!battle_paused) {
        if (task->frame < 16) {
            cold_wave_blue += 15;
        }
        if (task->frame > 16) {
            cold_wave_blue -= 15;
        }
        task->frame++;
        if (task->frame == 32) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_reiki 801B04EC DrawColdWaveStone
 * WHAT IT DOES: Draws one stone and moves it on.
 * HOW: One of four models. It rises by 100 a frame, spins and gets darker. It ends after 15 frames.
 * Entry: nothing; the running task holds the place, the turn in valueC and the model's number in stepC. Exit: the packet pointer moves on.
 */
void DrawColdWaveStone(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    MovingEffectTask *stone;

    stone = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = 0;
    turn.vz = stone->valueC;
    RotMatrix(&turn, &matrix);
    cold_wave_stone_scale.vx = cold_wave_stone_scale.vy = cold_wave_stone_scale.vz = 0x1000;
    ScaleMatrix(&matrix, &cold_wave_stone_scale);
    matrix.t[0] = stone->place.vx;
    matrix.t[1] = stone->place.vy;
    matrix.t[2] = stone->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    cold_wave_stone_request.fade = 128 - stone->frame * 8;
    cold_wave_stone_request.model = cold_wave_stone_models[stone->stepC];
    DRAW_MODEL(&cold_wave_stone_request, cold_wave_packets);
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
 * @routine m_reiki 801B0744 DrawColdWaveGroundRing
 * WHAT IT DOES: Draws the ring of cold with the shine under it, and starts what flies up at its edge.
 * HOW: The ring is a model that turns, grows and gets darker; the shine is a sprite flat on the ground that grows with it. Every frame a cloud, a
 *      stone and four pieces of mist start at random places on the ring. The cloud's task is started before the loop that places two of them, so only
 *      one cloud appears, at the second place. The task ends after 20 frames.
 * Entry: nothing; the running task holds the place. Exit: both packet pointers move on.
 */
void DrawColdWaveGroundRing(void)
{
    SVECTOR turn;
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *ring;
    MovingEffectTask *started;
    s16 radius;
    s16 angle;
    s16 i;

    ring = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = ring->frame << 6;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    cold_wave_ring_scale.vx = cold_wave_ring_scale.vy = cold_wave_ring_scale.vz = ring->frame * 2000;
    ScaleMatrix(&matrix, &cold_wave_ring_scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    cold_wave_ring_request.fade = 128 - ring->frame * 6;
    DRAW_MODEL(&cold_wave_ring_request, cold_wave_packets);
    turn.vz = turn.vy = 0;
    turn.vx = 0x400;
    RotMatrix(&turn, &matrix);
    cold_wave_ring_scale.vx = cold_wave_ring_scale.vy = cold_wave_ring_scale.vz = ring->frame * 800;
    ScaleMatrix(&matrix, &cold_wave_ring_scale);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    cold_wave_shine_request.colour.r = cold_wave_shine_request.colour.g = cold_wave_shine_request.colour.b = 128 - ring->frame * 6;
    DRAW_SPRITE(&cold_wave_shine_request, battle_packet_pointer);
    if (!battle_paused) {
        radius = ring->frame * 240;
        started = &effect_tasks[StartEffectTask(DrawColdWaveFragment)];
        for (i = 0; i < 2; i++) {
            angle = rand() % 0x1000;
            started->place.vx = rcos(angle) * radius >> 12;
            started->place.vz = rsin(angle) * radius >> 12;
            started->place.vy = 0;
            started->stepC = rand() % 16;
        }
        started = &effect_tasks[StartEffectTask(DrawColdWaveStone)];
        angle = rand() % 0x1000;
        started->place.vx = rcos(angle) * radius >> 12;
        started->place.vz = rsin(angle) * radius >> 12;
        started->place.vy = 0;
        started->stepC = rand() % 4;
        started->valueC = rand() % 0x1000;
        for (i = 0; i < 4; i++) {
            started = &effect_tasks[StartEffectTask(DrawColdWaveDust)];
            angle = rand() % 0x1000;
            started->place.vx = rcos(angle) * radius >> 12;
            started->place.vz = rsin(angle) * radius >> 12;
            started->place.vy = 0;
        }
        ring->frame++;
        if (ring->frame == 20) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_reiki 801B0BDC RunColdWaveEffect
 * WHAT IT DOES: Runs Cold Wave.
 * HOW: Frame 0 starts the wave and its ring above the ground and makes the stage dark, frame 12 the blue picture. The stage gets light again from
 *      frame 28 on. All targets are hit in frame 35. The task ends after 50 frames.
 * Entry: nothing; the running task counts the frames, the targets are in a global. Exit: the stage's colour.
 */
void RunColdWaveEffect(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(DrawColdWaveBall)];
            started->place.vx = 0;
            started->place.vy = -1200;
            started->place.vz = 0;
            started = &effect_tasks[StartEffectTask(DrawColdWaveGroundRing)];
            started->place.vx = 0;
            started->place.vy = -1200;
            started->place.vz = 0;
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            FadeStageBrightness(0x1000, 16);
        }
        if (task->frame == 12) {
            StartEffectTask(RunColdWaveBlueScreen);
        }
        if (task->frame == 28) {
            FadeStageBrightness(0, 16);
        }
        if (task->frame == 35) {
            for (i = 0; i < ACTORS; i++) {
                if (cold_wave_targets & 1 << i) {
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
 * @routine m_reiki 801B0D5C StartColdWaveTask
 * WHAT IT DOES: Starts Cold Wave.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the task that runs the effect with the attacker's place and the
 *      middle of the targets, and plays the sound.
 * Entry: targets, attacker. Exit: the targets in a global.
 */
void StartColdWaveTask(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(ColdWavePacketBufferTask);
    EffectTexturesLoad(cold_wave_textures, 0, 0, 0);
    cold_wave_targets = targets;
    task = &effect_tasks[StartEffectTask(RunColdWaveEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetTargetsCentre(targets, &task->step);
    PlayBattleSoundAtActor(356, attacker, 0);
}
