/* A snowstorm that blows over its target: snow and a moving backdrop over the whole picture, a blast from the attacker to the
 * target, waves of snow against the target, and splashes where it is hit. */
#include "../m_raise/spell_calls.h"

#define SNOW_FLAKES 400
#define SNOW_WIDTH 320
#define SNOW_HEIGHT 160
#define SNOW_DEPTH 64                   /* where the flakes lie in the order */
#define SNOW_FRAMES 50
#define BACKDROP_FRAMES 45
#define BLAST_FRAMES 30
#define WAVE_FRAMES 20
#define FRAME_BACKDROP 8
#define FRAME_WAVES_FIRST 15
#define FRAME_WAVES_LAST 29
#define FRAME_SPLASHES_FIRST 42
#define FRAME_SPLASHES_LAST 48
#define FRAME_HIT 45
#define FRAME_END 65
#define STAGE_HIDDEN 7                  /* the bits that keep the stage from being drawn */

/* A flake of snow on the screen. */
typedef struct {
    s16 x, y;                   /* 00 */
    s16 unk04, unk06;           /* 04 */
} SnowFlake;

extern u8 hubuki_textures[];
extern TintedSpriteRequest hubuki_backdrop_request;
extern s16 hubuki_backdrop_level;
extern s16 hubuki_snow_level;
extern VECTOR hubuki_blast_scale;
extern ModelDrawRequest hubuki_blast_request;
extern SVECTOR hubuki_blast_turn;
extern ModelDrawRequest hubuki_wave_request;
extern s16 hubuki_way_angle;
extern SnowFlake hubuki_flakes[SNOW_FLAKES];
extern MATRIX hubuki_blast_direction;

extern s32 ratan2(s32 y, s32 x);
extern void HubukiPacketBufferTask(void);
extern void DrawHubukiBurst(void);

/*
 * @routine m_fubuki 801B0168 DrawHubukiBackdrop
 * WHAT IT DOES: Draws the moving backdrop of the snowstorm behind everything else.
 * HOW: One large sprite straight in front of the camera, drawn into the order list that lies under the battle's. It drifts right and down by 4 a
 *      frame. Its brightness rises for 8 frames and falls from frame 38 on.
 * Entry: nothing; the running task holds the place. Exit: the battle's packet pointer moves on.
 */
void DrawHubukiBackdrop(void)
{
    VECTOR scale;
    MATRIX screen = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
    MovingEffectTask *task;

    scale.vx = scale.vy = scale.vz = 0xC00;
    task = &effect_tasks[current_effect_task];
    ScaleMatrix(&screen, &scale);
    screen.t[0] = task->place.vx;
    screen.t[1] = task->place.vy;
    screen.t[2] = task->place.vz;
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    hubuki_backdrop_request.colour.r = hubuki_backdrop_request.colour.g = hubuki_backdrop_request.colour.b = hubuki_backdrop_level * 16;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&hubuki_backdrop_request, (u32 *)battle_frame->layers, 1, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += 4;
        task->place.vy += 4;
        if (task->frame < 8) {
            hubuki_backdrop_level++;
        }
        if (task->frame >= 38) {
            hubuki_backdrop_level--;
        }
        task->frame++;
        if (task->frame == BACKDROP_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fubuki 801B032C DrawHubukiSnow
 * WHAT IT DOES: Draws the falling snow.
 * HOW: Each flake is a half clear dot, all at one depth close to the camera.
 * Entry: how bright, 0 to 15. Exit: the battle's packet pointer moves on.
 */
void DrawHubukiSnow(s16 level)
{
    TILE_1 *dot;
    s32 depth;
    s32 shade;
    s16 i;

    depth = SNOW_DEPTH;
    for (i = 0; i < SNOW_FLAKES; i++) {
        dot = battle_packet_pointer;
        setcode(dot, 0x6A);
        dot->tag = 0x02000000;
        dot->x0 = hubuki_flakes[i].x;
        dot->y0 = hubuki_flakes[i].y;
        shade = level * 16;
        dot->r0 = shade;
        dot->g0 = shade;
        dot->b0 = shade;
        addPrim(&battle_frame->depths[depth >> 2], dot);
        battle_packet_pointer = dot + 1;
    }
}

/*
 * @routine m_fubuki 801B0400 RunHubukiSnow
 * WHAT IT DOES: Shows the snow for 50 frames and lets it fall.
 * HOW: Every second flake falls twice as fast. They come in again at the other side. The brightness rises for 8 frames and falls from frame 43
 *      on.
 * Entry: nothing. Exit: nothing.
 */
void RunHubukiSnow(void)
{
    MovingEffectTask *task;
    s16 speed;
    s16 i;

    task = &effect_tasks[current_effect_task];
    DrawHubukiSnow(hubuki_snow_level);
    if (!battle_paused) {
        for (i = 0; i < SNOW_FLAKES; i++) {
            speed = i % 2 * 2 + 2;
            hubuki_flakes[i].x = (hubuki_flakes[i].x + speed) % SNOW_WIDTH;
            hubuki_flakes[i].y = (hubuki_flakes[i].y + speed) % SNOW_HEIGHT;
        }
        if (task->frame < 8) {
            hubuki_snow_level++;
        }
        if (task->frame >= 43) {
            hubuki_snow_level--;
        }
        task->frame++;
        if (task->frame == SNOW_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fubuki 801B05BC DrawHubukiBlast
 * WHAT IT DOES: Draws the blast of snow from the attacker to the target.
 * HOW: A model as long as the way between the two. It turns about that way and gets thinner in its 30 frames.
 * Entry: nothing; the running task holds the attacker's place, and the length in valueD. Exit: the battle's packet pointer moves on.
 */
void DrawHubukiBlast(void)
{
    MATRIX world;
    MATRIX screen;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    hubuki_blast_turn.vy = task->frame * 128;
    RotMatrix(&hubuki_blast_turn, &world);
    MulMatrix0(&hubuki_blast_direction, &world, &world);
    hubuki_blast_scale.vy = task->valueD;
    hubuki_blast_scale.vx = hubuki_blast_scale.vz = 24000 - task->frame * 800;
    ScaleMatrix(&world, &hubuki_blast_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    hubuki_blast_request.fade = task->frame * 6;
    DRAW_MODEL(&hubuki_blast_request, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == BLAST_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fubuki 801B0730 DrawHubukiWave
 * WHAT IT DOES: Draws one wave of snow at the target.
 * HOW: A model that grows from nothing. It moves back towards the attacker and down and fades in its last 8 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the battle's packet pointer moves on.
 */
void DrawHubukiWave(void)
{
    MATRIX screen;
    VECTOR scale;
    MATRIX world = { { { 0x1000, 0, 0 }, { 0, 0x1000, 0 }, { 0, 0, 0x1000 } }, { 0, 0, 0 } };
    MovingEffectTask *task;
    s16 level;

    task = &effect_tasks[current_effect_task];
    level = task->frame < 12 ? 8 : 20 - task->frame;
    scale.vx = scale.vy = scale.vz = task->frame * 480;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    hubuki_wave_request.fade = 0x1000 - level * 512;
    DRAW_MODEL(&hubuki_wave_request, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vy += 40;
        task->place.vx += task->step.vx;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == WAVE_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_fubuki 801B08FC RunHubuki
 * WHAT IT DOES: Runs the snowstorm at one target frame by frame.
 * HOW: Frame 0 starts the snow and the blast, 8 the backdrop with its sound and hides the stage. From 15 to 29 a wave starts every fifth frame,
 *      from 42 to 48 two splashes a frame. Frame 45 tells the battle of the hit. Frame 65 shows the stage again and ends it.
 * Entry: nothing; the running task holds the attacker's place, the target's place in step, and the target. Exit: nothing.
 */
void RunHubuki(void)
{
    SVECTOR way;
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 length;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            StartEffectTask(RunHubukiSnow);
            hubuki_way_angle = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            made = &effect_tasks[StartEffectTask(DrawHubukiBlast)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            way.vx = task->step.vx - task->place.vx;
            way.vy = task->step.vy - task->place.vy;
            way.vz = task->step.vz - task->place.vz;
            BuildDirectionMatrix(&way, &hubuki_blast_direction);
            length = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            made->valueD = length * 0x1500 / 0xAF0;
        }
        if (task->frame == FRAME_BACKDROP) {
            made = &effect_tasks[StartEffectTask(DrawHubukiBackdrop)];
            made->place.vx = -100;
            made->place.vy = -100;
            made->place.vz = 2000;
            PlayBattleSoundAtActor(176, -1, 64);
            stage_hide_flags |= STAGE_HIDDEN;
        }
        if (task->frame >= FRAME_WAVES_FIRST && task->frame <= FRAME_WAVES_LAST && task->frame % 5 == 0) {
            made = &effect_tasks[StartEffectTask(DrawHubukiWave)];
            made->step.vx = rsin(hubuki_way_angle + 0x800) * 60 >> 12;
            made->step.vz = rcos(hubuki_way_angle + 0x800) * 60 >> 12;
            made->place.vx = task->step.vx - made->step.vx * 10;
            made->place.vy = task->step.vy + 400;
            made->place.vz = task->step.vz - made->step.vz * 10;
        }
        if (task->frame == FRAME_HIT) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(149, task->target, 64);
        }
        if (task->frame >= FRAME_SPLASHES_FIRST && task->frame <= FRAME_SPLASHES_LAST) {
            for (i = 0; i < 2; i++) {
                made = &drawTasks[StartDrawTask(DrawHubukiBurst)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
                made->place.vx += rand() % 1000 - 500;
                made->place.vy += rand() % 1000 - 500;
                made->place.vz += rand() % 1000 - 500;
            }
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            stage_hide_flags &= 0xFF - STAGE_HIDDEN;
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_fubuki 801B0DAC StartHubukiOnTarget
 * WHAT IT DOES: Starts the snowstorm at one target.
 * HOW: Notes the places of the attacker's part the storm comes from and of the target's middle, and scatters the flakes over the screen.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartHubukiOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[StartEffectTask(RunHubuki)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    for (i = 0; i < SNOW_FLAKES; i++) {
        hubuki_flakes[i].x = rand() % SNOW_WIDTH;
        hubuki_flakes[i].y = rand() % SNOW_HEIGHT;
    }
}

/*
 * @routine m_fubuki 801B0F20 StartHubukiTargets
 * WHAT IT DOES: Starts the whole effect.
 * HOW: The buffer for drawing commands, the textures, the storm at each target 4 frames after the last, and a dark stage.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartHubukiTargets(s32 targets, s32 attacker)
{
    StartEffectTask(HubukiPacketBufferTask);
    EffectTexturesLoad(hubuki_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartHubukiOnTarget);
    stage_colour_red = stage_colour_green = stage_colour_blue = 0;
    FadeStageBrightness(0x1000, 5);
}
