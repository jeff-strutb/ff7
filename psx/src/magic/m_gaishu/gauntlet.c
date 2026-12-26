/* The limit break Gauntlet: streaks run into the middle of the targets, a glow and a dome of light grow there,
 * and the dome sinks into the ground. */
/* effect_more.h has the stage's colour as three globals, the code here has it as one record. */
#define stage_colour_red stageRedAsInEffectHeader
#include "../m_raise/spell_calls.h"
#undef stage_colour_red

#define STREAK_FRAMES 10
#define DOME_FRAMES 50
#define GLOW_FRAMES 60
#define FRAME_STREAKS 20
#define FRAME_GLOW 30
#define FRAME_DOME 40
#define FRAME_HIT 80
#define FRAME_END 100

typedef struct {
    u8 red, green, blue;        /* 00 */
} StageColour;

extern StageColour stage_colour_red;
extern u8 gauntlet_textures[];
extern SVECTOR gauntlet_dome_turn;
extern ModelDrawRequest gauntlet_dome_request;
extern s16 gauntlet_dome_level;
extern s16 gauntlet_dome_size;
extern SVECTOR gauntlet_glow_turn;
extern ModelDrawRequest gauntlet_glow_request;
extern s16 gauntlet_glow_level;
extern void *gauntlet_packets;
extern s16 gauntlet_targets;
extern SVECTOR gauntlet_center;
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;
extern s32 sound_third_value;

extern void SetLineG2(LINE_G2 *packet);
extern void SetSemiTrans(void *packet, s32 on);
extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);
extern void RunSoundCommand(void);
extern void GauntletPacketBufferTask(void);

/*
 * @routine m_gaishu 801B0094 UpdateGauntletDome
 * WHAT IT DOES: Draws the dome of light over the targets.
 * HOW: A model that turns and grows for 30 frames and then sinks into the ground. Its brightness rises for 8 frames and falls from frame 43 on.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void UpdateGauntletDome(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    gauntlet_dome_turn.vy = task->frame << 7;
    RotMatrix(&gauntlet_dome_turn, &world);
    scale.vx = scale.vy = scale.vz = gauntlet_dome_size;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    gauntlet_dome_request.fade = 0x1000 - gauntlet_dome_level * 512;
    DRAW_MODEL(&gauntlet_dome_request, gauntlet_packets);
    if (!battle_paused) {
        if (task->frame < 30) {
            gauntlet_dome_size += 600;
        } else {
            task->place.vy -= 300;
        }
        if (task->frame < 8) {
            gauntlet_dome_level++;
        }
        if (task->frame > 42) {
            gauntlet_dome_level--;
        }
        task->frame++;
        if (task->frame == DOME_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaishu 801B027C UpdateGauntletGlow
 * WHAT IT DOES: Draws the glow in the middle of the targets.
 * HOW: A model that turns and grows for 60 frames. Its brightness rises for 8 frames and falls from frame 44 on.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void UpdateGauntletGlow(void)
{
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    gauntlet_glow_turn.vy = task->frame << 5;
    RotMatrix(&gauntlet_glow_turn, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 200 + 0x800;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    gauntlet_glow_request.fade = 0x1000 - gauntlet_glow_level * 256;
    DRAW_MODEL(&gauntlet_glow_request, gauntlet_packets);
    if (!battle_paused) {
        if (task->frame < 8) {
            gauntlet_glow_level += 2;
        }
        if (task->frame > 43) {
            gauntlet_glow_level--;
        }
        task->frame++;
        if (task->frame == GLOW_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaishu 801B0434 UpdateGauntletStreak
 * WHAT IT DOES: Draws one streak of light that runs into the middle.
 * HOW: A half clear line, dark at its far end. Both ends lie in the way the task is turned and come closer in 10 frames, the far one from 8000
 *      and the near one from 2000 away.
 * Entry: nothing; the running task holds the place, and the turn in step. Exit: the packet pointer moves on.
 */
void UpdateGauntletStreak(void)
{
    MATRIX matrix;
    SVECTOR farEnd;
    SVECTOR nearEnd;
    s32 flag;
    s32 cue;
    MovingEffectTask *task;
    LINE_G2 *line;
    s32 depth;

    task = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&task->step, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    farEnd.vz = (STREAK_FRAMES - task->frame) * 800;
    farEnd.vx = farEnd.vy = 0;
    RotTransSV(&farEnd, &farEnd, &flag);
    nearEnd.vz = (STREAK_FRAMES - task->frame) * 200;
    nearEnd.vx = nearEnd.vy = 0;
    RotTransSV(&nearEnd, &nearEnd, &flag);
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    line = gauntlet_packets;
    SetLineG2(line);
    SetSemiTrans(line, 1);
    depth = RotTransPers(&farEnd, (u32 *)&line->x0, &cue, &flag);
    if (depth > 0) {
        line->r0 = line->g0 = line->b0 = 0;
        line->r1 = line->g1 = line->b1 = 128;
        RotTransPers(&nearEnd, (u32 *)&line->x1, &cue, &flag);
        AddPrim(&battle_frame->depths[depth >> 2], line);
        gauntlet_packets = line + 1;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == STREAK_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gaishu 801B0640 RunGauntlet
 * WHAT IT DOES: Runs the blast frame by frame.
 * HOW: Frame 20 plays the sounds. From 20 on streaks run in, six in a frame at first and one less every ten frames. Frame 30 starts the glow and
 *      turns the stage dark blue, 40 starts the dome, 80 tells the battle of the hit on every target. Frame 100 brings the stage's light back
 *      and ends it.
 * Entry: nothing. Exit: nothing.
 */
void RunGauntlet(void)
{
    SVECTOR unused[3];          /* never used; the original keeps room for them */
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == FRAME_STREAKS) {
            sound_command = 33;
            sound_first_value = GetTargetsSoundPan(gauntlet_targets);
            sound_second_value = 304;
            sound_third_value = 325;
            RunSoundCommand();
        }
        if (task->frame == FRAME_GLOW) {
            made = &effect_tasks[StartEffectTask(UpdateGauntletGlow)];
            made->place.vx = gauntlet_center.vx;
            made->place.vy = gauntlet_center.vy;
            made->place.vz = gauntlet_center.vz;
            stage_colour_red.red = stage_colour_red.green = 0;
            stage_colour_red.blue = 64;
            FadeStageBrightness(0x1000, 10);
        }
        if (task->frame >= FRAME_STREAKS && task->frame < FRAME_HIT) {
            for (i = 0; i < (FRAME_HIT - task->frame) / 10; i++) {
                made = &effect_tasks[StartEffectTask(UpdateGauntletStreak)];
                made->place.vx = gauntlet_center.vx;
                made->place.vy = gauntlet_center.vy;
                made->place.vz = gauntlet_center.vz;
                made->step.vx = 0;
                made->step.vy = rand() % 0x1000;
                made->step.vz = 0;
            }
        }
        if (task->frame == FRAME_DOME) {
            made = &effect_tasks[StartEffectTask(UpdateGauntletDome)];
            made->place.vx = gauntlet_center.vx;
            made->place.vy = gauntlet_center.vy;
            made->place.vz = gauntlet_center.vz;
        }
        if (task->frame == FRAME_HIT) {
            for (i = 0; i < ACTORS; i++) {
                if (gauntlet_targets >> i & 1) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            task->state = -1;
            FadeStageBrightness(0, 10);
        }
    }
}

/*
 * @routine m_gaishu 801B094C StartGauntletTasks
 * WHAT IT DOES: Starts the whole effect.
 * HOW: The buffer for drawing commands, the textures, the middle of the targets and the task that runs it all.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartGauntletTasks(s32 targets, s32 attacker)
{
    StartEffectTask(GauntletPacketBufferTask);
    EffectTexturesLoad(gauntlet_textures, 0, 0, 0);
    gauntlet_targets = targets;
    GetTargetsCentre(targets, &gauntlet_center);
    effect_tasks[StartEffectTask(RunGauntlet)].otherActor = attacker;
}
