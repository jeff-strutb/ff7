/* The enemy skill Big Guard: sparks rise round each target, beams of light turn there, and a shield grows before it. */
#include "../m_mizu/effect_calls.h"

#define LARGEST_BODY 1900

extern u8 big_guard_textures[];
extern s32 big_guard_shield_model[];
extern s32 big_guard_light_model[];
extern SpriteRectRequest big_guard_spark_request;
extern void *big_guard_packet_pointer;
extern MovingEffectTask *big_guard_packet_task;

extern void BigGuardPacketBufferTask(void);

/*
 * @routine m_mytyg 801B0074 DrawBigGuardShield
 * WHAT IT DOES: Draws the shield before the target and lets it grow.
 * HOW: It stands as far before the actor as the body reaches, turned the same way. It gets darker from frame 8 on and ends after 17 frames.
 * Entry: nothing; the running task holds the actor's place, the turn in stepX, the distance in stepZ, the size and its growth in valueD and
 *        stepD. Exit: the packet pointer moves on.
 */
void DrawBigGuardShield(void)
{
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *shield;

    shield = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = shield->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = -shield->stepZ;
    ApplyMatrix(&matrix, &way, (VECTOR *)matrix.t);
    matrix.t[0] += shield->place.vx;
    matrix.t[1] += shield->place.vy;
    matrix.t[2] += shield->place.vz;
    scale.vx = scale.vy = scale.vz = shield->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = big_guard_shield_model;
    FAST_REQUEST->flags = DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 128;
    FAST_REQUEST->texturePage = 0x20;
    FAST_REQUEST->palette = 0;
    if (shield->frame >= 8) {
        FAST_REQUEST->fade -= (shield->frame - 8) * 16;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(FAST_REQUEST, big_guard_packet_pointer);
    if (shield->frame >= 16) {
        shield->state = -1;
    }
    if (!battle_paused) {
        shield->valueD += shield->stepD;
        shield->frame++;
    }
}

/*
 * @routine m_mytyg 801B0254 DrawBigGuardLight
 * WHAT IT DOES: Draws one beam of light round the target and moves it on.
 * HOW: The model turns about all three axes and grows. It goes to black from frame 2 on and ends after 11 frames.
 * Entry: nothing; the running task holds the place, the turns in stepX, stepZ and valueC with their speeds behind them, the size and its growth in
 *        valueD and stepD. Exit: the packet pointer moves on.
 */
void DrawBigGuardLight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *beam;

    beam = RUNNING_TASK;
    turn.vx = beam->stepX;
    turn.vy = beam->stepZ;
    turn.vz = beam->valueC;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = beam->place.vx;
    matrix.t[1] = beam->place.vy;
    matrix.t[2] = beam->place.vz;
    scale.vx = scale.vy = scale.vz = beam->valueD;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    FAST_REQUEST->model = big_guard_light_model;
    FAST_REQUEST->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    FAST_REQUEST->textureScroll = 0;
    FAST_REQUEST->fade = 0;
    FAST_REQUEST->texturePage = 0;
    FAST_REQUEST->palette = 0;
    if (beam->frame >= 2) {
        FAST_REQUEST->fade = (beam->frame - 2) * 0x200;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(FAST_REQUEST, big_guard_packet_pointer);
    if (beam->frame >= 10) {
        beam->state = -1;
    }
    if (!battle_paused) {
        beam->stepX += beam->stepY;
        beam->stepZ += beam->valueB;
        beam->valueC += beam->stepC;
        beam->valueD += beam->stepD;
        beam->frame++;
    }
}

/*
 * @routine m_mytyg 801B0424 DrawBigGuardSpark
 * WHAT IT DOES: Draws one spark that rises round the target and moves it on.
 * HOW: A part of a texture that faces the camera, eight pictures side by side, one for each frame.
 * Entry: nothing; the running task holds the place, the way up in stepY and the size in valueD. Exit: the packet pointer moves on.
 */
void DrawBigGuardSpark(void)
{
    ShownEffectTask *spark;

    spark = RUNNING_TASK;
    big_guard_spark_request.u = spark->frame * 32;
    PlaceScaledBillboard(&spark->place, spark->valueD, -(spark->valueD >> 4));
    DRAW_SPRITE_RECT(&big_guard_spark_request, big_guard_packet_pointer);
    if (spark->frame >= 7) {
        spark->state = -1;
    }
    if (!battle_paused) {
        spark->place.vy -= spark->stepY;
        spark->frame++;
    }
}

/*
 * @routine m_mytyg 801B0500 RunBigGuard
 * WHAT IT DOES: Runs Big Guard at one target.
 * HOW: Every second frame up to 43 starts three sparks at random places round the body, frames 6, 12 and 18 one beam of light each, and
 *      frame 26 the shield. Frame 48 tells the battle of the effect. The task ends after 56 frames; it stands still while the battle is paused.
 * Entry: nothing; the running task holds the target's place, how far its body reaches in valueD, its turn in stepD and its number in valueE.
 * Exit: nothing.
 */
void RunBigGuard(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    s32 number;
    s32 scale;
    s32 width;
    s32 radius;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame >= 1 && task->frame <= 44 && task->frame & 1) {
            radius = task->valueD;
            width = radius * 2;
            scale = (radius << 12) / 350;
            for (i = 0; i < 3; i++) {
                piece = START_TASK(DrawBigGuardSpark);
                piece->place = task->place;
                piece->place.vx += rand() % width - radius;
                piece->place.vy = -(rand() % radius);
                piece->place.vz += rand() % width - radius;
                number = rand();
                piece->stepY = number % 90 + 50;
                piece->valueD = number % 0x1000 + 0x800;
                piece->valueD = piece->valueD * scale >> 12;
            }
        }
        if (task->frame >= 2 && task->frame <= 18 && !(task->frame % 6)) {
            piece = START_TASK(DrawBigGuardLight);
            piece->place = task->place;
            piece->stepX = 0;
            piece->stepY = rand() % 48 + 100;
            piece->stepZ = piece->stepY * task->frame;
            piece->valueB = rand() % 48 + 20;
            piece->valueC = 0;
            piece->stepC = -(rand() % 32 + 70);
            piece->valueD = 0;
            piece->stepD = (task->valueD << 12) / 2250;
        }
        if (task->frame == 26) {
            piece = START_TASK(DrawBigGuardShield);
            piece->place = task->place;
            piece->stepX = task->stepD;
            piece->stepZ = task->valueD;
            piece->valueD = 0;
            piece->stepD = (task->valueD << 12) / 7000;
        }
        if (task->frame == 48) {
            ShowTargetHit(task->valueE);
        }
        if (task->frame >= 55) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_mytyg 801B0974 StartBigGuardOnTarget
 * WHAT IT DOES: Starts Big Guard at one target.
 * HOW: The task gets the middle of the body, how far the body reaches and 224 more, at most 1900, the way it looks, and its number.
 * Entry: the target's number. Exit: nothing.
 */
void StartBigGuardOnTarget(s32 target)
{
    ShownEffectTask *task;
    s32 radius;

    task = START_TASK(RunBigGuard);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    radius = battleModels[target].bodyRadius + 224;
    if (radius > LARGEST_BODY) {
        radius = LARGEST_BODY;
    }
    task->valueD = radius;
    task->stepD = battleModels[target].turn.vy;
    task->valueE = target;
}

/*
 * @routine m_mytyg 801B0A40 BeginBigGuard
 * WHAT IT DOES: Starts Big Guard.
 * HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the effect at every target, and plays its sound.
 * Entry: the targets as bits, the caster's number. Exit: nothing.
 */
void BeginBigGuard(s32 targets, s32 caster)
{
    big_guard_packet_task = &effect_tasks[StartEffectTask(BigGuardPacketBufferTask)];
    EffectTexturesLoad(big_guard_textures, 0, 0, 0);
    ForEachTarget(targets, caster, 3, StartBigGuardOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 368);
}
