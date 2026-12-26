/* Triangle Attack: a pyramid of light appears, goes to a place over the target and shrinks, with bolts round it and bursts at the end. */
#include "../m_raise/spell_calls.h"

/* The kind of burst that comes twice in each frame; the others are chosen at random. */
#define COMMON_BURST 4

/* The colour the stage fades to, and how far. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all the way */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

extern u8 triangle_attack_textures[];
extern TintedSpriteRequest triangle_attack_burst_request;
extern LongAnimation *triangle_attack_burst_animations[];
extern ModelDrawRequest triangle_attack_light_request;
extern SVECTOR triangle_attack_light_turn;
extern s16 triangle_attack_pyramid_brightness;
extern ModelDrawRequest triangle_attack_pyramid_body_request;
extern ModelDrawRequest triangle_attack_pyramid_second_request;
extern s32 *triangle_attack_pyramid_body_models[];
extern ModelDrawRequest triangle_attack_pyramid_side_request;
extern SpriteFrameRequest triangle_attack_bolt_request;
extern LongAnimation *triangle_attack_bolt_animations[];
extern s16 triangle_attack_ground_brightness;
extern VECTOR triangle_attack_ground_scale;
extern ModelDrawRequest triangle_attack_ground_request;
extern s32 *triangle_attack_ground_models[];
extern SpriteFrameRequest triangle_attack_glow_request;
extern s16 triangle_attack_bolt_directions[];
extern s16 currentDrawTask;
extern void *triangle_attack_packet_pointer;

extern void TriangleAttackPacketBufferTask(void);
extern void StartTriangleAttackAtTarget(s32 target, s32 attacker);

/*
 * @routine m_triangle 801B008C DrawTriangleAttackHit
 * WHAT IT DOES: Draws one burst at the target.
 * HOW: A sprite that faces the camera and ends after its last picture. The common kind is darker than the other four.
 * Entry: nothing; the running task holds the place, and the kind in valueC. Exit: the packet pointer moves on.
 */
void DrawTriangleAttackHit(void)
{
    MovingEffectTask *burst;

    burst = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&burst->place, 0x2000, 0);
    triangle_attack_burst_request.frame = burst->frame;
    triangle_attack_burst_request.colour.r = triangle_attack_burst_request.colour.g = triangle_attack_burst_request.colour.b = burst->valueC == COMMON_BURST ? 64 : 96;
    triangle_attack_burst_request.animation = (SpriteAnimation *)triangle_attack_burst_animations[burst->valueC];
    DRAW_SPRITE(&triangle_attack_burst_request, triangle_attack_packet_pointer);
    if (!battle_paused) {
        burst->frame++;
        if (burst->frame == triangle_attack_burst_animations[burst->valueC]->frames) {
            burst->state = -1;
        }
    }
}

/*
 * @routine m_triangle 801B01A8 DrawTriangleAttackLight
 * WHAT IT DOES: Draws the light that spreads from the target when the attack hits.
 * HOW: A flat model that always faces the camera. It grows evenly and gets darker for 16 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawTriangleAttackLight(void)
{
    MATRIX screen;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *light;
    s16 i;

    light = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&light->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = light->frame * 600 + 0x800;
    RotMatrixYXZ(&triangle_attack_light_turn, &turned);
    MulMatrix(&screen, &turned);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    triangle_attack_light_request.fade = light->frame * 256;
    DRAW_MODEL(&triangle_attack_light_request, triangle_attack_packet_pointer);
    if (!battle_paused) {
        light->frame++;
        if (light->frame == 16) {
            light->state = -1;
        }
    }
}

/*
 * @routine m_triangle 801B0320 RunTriangleAttackPyramid
 * WHAT IT DOES: Draws the pyramid and moves it to the target.
 * HOW: It is drawn as a body, one of six models by turns, a second model, and its sides, one model that is turned three times by a third of
 *      a circle and once left as it is. It flickers and gets brighter for 15 frames, goes to a place over the target in five, turns five more,
 *      then spins faster, shrinks, sinks and gets darker until it ends after 40 frames.
 * Entry: nothing; the running task holds place and step, the angle in stepC and the size in valueD. Exit: the packet pointer moves on.
 */
void RunTriangleAttackPyramid(void)
{
    MATRIX own;
    MATRIX view;
    MATRIX side;
    MATRIX spare;               /* never used; the original keeps room for it */
    VECTOR scale;
    SVECTOR turn;
    SVECTOR tilt;
    MovingEffectTask *pyramid;
    s16 i;

    pyramid = &effect_tasks[current_effect_task];
    if (pyramid->frame >= 15 || pyramid->frame % 2 == 0) {
        turn.vx = pyramid->stepC;
        turn.vy = pyramid->stepC + 0x800;
        turn.vz = 0;
        RotMatrixYXZ(&turn, &own);
        scale.vx = scale.vy = scale.vz = pyramid->valueD;
        ScaleMatrix(&own, &scale);
        own.t[0] = pyramid->place.vx;
        own.t[1] = pyramid->place.vy;
        own.t[2] = pyramid->place.vz;
        CompMatrix(&battle_camera_matrix, &own, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        SetFarColor(0, 0, 0);
        triangle_attack_pyramid_body_request.fade = triangle_attack_pyramid_brightness;
        triangle_attack_pyramid_body_request.model = triangle_attack_pyramid_body_models[pyramid->frame % 6];
        DRAW_MODEL(&triangle_attack_pyramid_body_request, triangle_attack_packet_pointer);
        triangle_attack_pyramid_second_request.fade = 0x1000 - (triangle_attack_pyramid_brightness << 5);
        DRAW_MODEL(&triangle_attack_pyramid_second_request, triangle_attack_packet_pointer);
        triangle_attack_pyramid_side_request.fade = 0x1000 - (triangle_attack_pyramid_brightness << 5);
        DRAW_MODEL(&triangle_attack_pyramid_side_request, triangle_attack_packet_pointer);
        turn.vx = pyramid->stepC;
        turn.vy = pyramid->stepC + 0x800;
        turn.vz = 0;
        RotMatrixYXZ(&turn, &own);
        for (i = 0; i < 3; i++) {
            tilt.vx = 0x4D8;
            tilt.vy = i * 0x555;
            tilt.vz = 0;
            RotMatrixYXZ(&tilt, &view);
            MulMatrix0(&own, &view, &side);
            ScaleMatrix(&side, &scale);
            side.t[0] = pyramid->place.vx;
            side.t[1] = pyramid->place.vy;
            side.t[2] = pyramid->place.vz;
            CompMatrix(&battle_camera_matrix, &side, &side);
            SetRotMatrix(&side);
            SetTransMatrix(&side);
            triangle_attack_pyramid_side_request.fade = 0x1000 - (triangle_attack_pyramid_brightness << 5);
            DRAW_MODEL(&triangle_attack_pyramid_side_request, triangle_attack_packet_pointer);
        }
    }
    if (!battle_paused) {
        if (pyramid->frame < 15) {
            triangle_attack_pyramid_brightness += 8;
        }
        if (pyramid->frame >= 15 && pyramid->frame < 20) {
            pyramid->place.vx += pyramid->step.vx;
            pyramid->place.vy += pyramid->step.vy;
            pyramid->place.vz += pyramid->step.vz;
            pyramid->stepC += 0x80;
        }
        if (pyramid->frame >= 20 && pyramid->frame < 25) {
            pyramid->stepC += 0x80;
        }
        if (pyramid->frame >= 25) {
            pyramid->stepC += 0x100;
            pyramid->valueD -= 2000;
            pyramid->place.vy += 80;
            triangle_attack_pyramid_brightness -= 4;
        }
        pyramid->frame++;
        if (pyramid->frame == 40) {
            pyramid->state = -1;
        }
    }
}

/*
 * @routine m_triangle 801B07A0 DrawTriangleAttackBolt
 * WHAT IT DOES: Draws one bolt round the glow.
 * HOW: Runs as a draw task. A sprite that faces the camera with a turn of its own; one of two animations, which it ends with.
 * Entry: nothing; the running draw task holds the place, the turn in step and the kind in valueC. Exit: the battle's packet pointer moves on.
 */
void DrawTriangleAttackBolt(void)
{
    MATRIX turned;
    MATRIX screen;
    SVECTOR spare;              /* never used; the original keeps room for it */
    s32 flag;
    MovingEffectTask *bolt;
    s16 i;

    bolt = &drawTasks[currentDrawTask];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&bolt->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = 0x3000;
    RotMatrixYXZ(&bolt->step, &turned);
    MulMatrix(&screen, &turned);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    triangle_attack_bolt_request.frame = bolt->frame;
    triangle_attack_bolt_request.animation = (SpriteAnimation *)triangle_attack_bolt_animations[bolt->valueC];
    DRAW_SPRITE(&triangle_attack_bolt_request, battle_packet_pointer);
    if (!battle_paused) {
        bolt->frame++;
        if (bolt->frame == triangle_attack_bolt_animations[bolt->valueC]->frames) {
            bolt->state = -1;
        }
    }
}

/*
 * @routine m_triangle 801B091C DrawTriangleAttackGround
 * WHAT IT DOES: Draws the light on the ground under the target.
 * HOW: The same model is drawn twice, small and large, turning opposite ways, with two of four models by turns. It gets brighter for eight
 *      frames, darker from frame 13 on, and ends after 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawTriangleAttackGround(void)
{
    MATRIX matrix;
    SVECTOR turn;
    MovingEffectTask *light;

    light = &effect_tasks[current_effect_task];
    turn.vy = light->frame << 6;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    triangle_attack_ground_scale.vx = triangle_attack_ground_scale.vz = 0x1800;
    ScaleMatrix(&matrix, &triangle_attack_ground_scale);
    matrix.t[0] = light->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = light->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    triangle_attack_ground_request.fade = triangle_attack_ground_brightness * 6;
    triangle_attack_ground_request.model = triangle_attack_ground_models[light->frame % 4];
    DRAW_MODEL(&triangle_attack_ground_request, triangle_attack_packet_pointer);
    turn.vy = -light->frame << 6;
    turn.vx = turn.vz = 0;
    RotMatrix(&turn, &matrix);
    triangle_attack_ground_scale.vx = triangle_attack_ground_scale.vz = 0x2800;
    ScaleMatrix(&matrix, &triangle_attack_ground_scale);
    matrix.t[0] = light->place.vx;
    matrix.t[1] = 0;
    matrix.t[2] = light->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    triangle_attack_ground_request.model = triangle_attack_ground_models[(light->frame + 2) % 4];
    DRAW_MODEL(&triangle_attack_ground_request, triangle_attack_packet_pointer);
    if (!battle_paused) {
        if (light->frame < 8) {
            triangle_attack_ground_brightness++;
        }
        if (light->frame > 12) {
            triangle_attack_ground_brightness--;
        }
        light->frame++;
        if (light->frame == 20) {
            light->state = -1;
        }
    }
}

/*
 * @routine m_triangle 801B0BDC DrawTriangleAttackGlow
 * WHAT IT DOES: Draws the glow round the target and sends out the bolts.
 * HOW: A sprite with two pictures by turns, whose size follows half a wave over 20 frames. In each of the first twelve frames a bolt
 *      starts, turned by a row of twelve steps of about a twelfth of a circle and a random part, and of a random kind.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawTriangleAttackGlow(void)
{
    MovingEffectTask *glow;
    MovingEffectTask *bolt;

    glow = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&glow->place, rsin(glow->frame * 102) * 4, 0);
    triangle_attack_glow_request.frame = glow->frame % 2;
    DRAW_SPRITE(&triangle_attack_glow_request, triangle_attack_packet_pointer);
    if (!battle_paused) {
        if (glow->frame < 12) {
            bolt = &drawTasks[StartDrawTask(DrawTriangleAttackBolt)];
            bolt->place.vx = glow->place.vx;
            bolt->place.vy = glow->place.vy;
            bolt->place.vz = glow->place.vz;
            bolt->step.vx = bolt->step.vy = 0;
            bolt->step.vz = triangle_attack_bolt_directions[glow->frame] * 340 + rand() % 200 - 100;
            bolt->valueC = rand() % 2;
        }
        glow->frame++;
        if (glow->frame == 20) {
            glow->state = -1;
        }
    }
}

/*
 * @routine m_triangle 801B0DC4 RunTriangleAttack
 * WHAT IT DOES: Runs Triangle Attack at one target.
 * HOW: Frame 0 starts the pyramid, away from the targets, and turns the stage dark red. Frame 38 starts the light on the ground and
 *      the glow, frame 60 the light of the hit. In frames 59 to 62 three bursts a frame come up round the target. Frame 63 tells the battle of
 *      the hit and plays its sound. The task ends after 80 frames and lets the stage get light again.
 * Entry: nothing; the running task holds the target's place in step, and the target. Exit: nothing.
 */
void RunTriangleAttack(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(RunTriangleAttackPyramid)];
            started->place.vx = 0;
            started->place.vy = -600;
            started->place.vz = -1700;
            started->step.vx = (task->step.vx - started->place.vx) / 5;
            started->step.vy = (-2000 - started->place.vy) / 5;
            started->step.vz = (task->step.vz - started->place.vz) / 5;
            started->valueD = 0x6000;
            started->stepC = 0;
            STAGE_FADE->red = 32;
            STAGE_FADE->green = STAGE_FADE->blue = 8;
            FadeStageBrightness(0x1000, 20);
        }
        if (task->frame == 38) {
            started = &effect_tasks[StartEffectTask(DrawTriangleAttackGround)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
            started = &effect_tasks[StartEffectTask(DrawTriangleAttackGlow)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
        }
        if (task->frame == 60) {
            started = &effect_tasks[StartEffectTask(DrawTriangleAttackLight)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
        }
        if (task->frame == 63) {
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(149, task->target, 0);
        }
        if (task->frame > 58 && task->frame < 63) {
            started = &effect_tasks[StartEffectTask(DrawTriangleAttackHit)];
            started->place.vx = task->step.vx;
            started->place.vy = task->step.vy;
            started->place.vz = task->step.vz;
            started->place.vx += rand() % 600 - 300;
            started->place.vy += rand() % 600 - 300;
            started->place.vz += rand() % 600 - 300;
            started->valueC = rand() % 4;
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawTriangleAttackHit)];
                started->place.vx = task->step.vx;
                started->place.vy = task->step.vy;
                started->place.vz = task->step.vz;
                started->place.vx += rand() % 1600 - 800;
                started->place.vy += rand() % 1600 - 800;
                started->place.vz += rand() % 1600 - 800;
                started->valueC = COMMON_BURST;
            }
        }
        task->frame++;
        if (task->frame == 80) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_triangle 801B1340 StartTriangleAttackOnTargets
 * WHAT IT DOES: Starts Triangle Attack at all targets.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the attack at one target after the other and plays the
 *      sound.
 * Entry: targets, attacker. Exit: nothing.
 */
void StartTriangleAttackOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(TriangleAttackPacketBufferTask);
    EffectTexturesLoad(triangle_attack_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartTriangleAttackAtTarget);
    PlayBattleSoundAtActor(255, attacker, 0);
}
