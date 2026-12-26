/* Falling Rock: a rock comes down on every target and breaks in halves, quarters and splinters, while the camera shakes. */
#include "../m_raise/spell_calls.h"

/* The light of a quarter that has not begun to fade. */
#define FULL_LIGHT 8

extern u8 falling_rock_textures[];
extern SpriteFrameRequest rock_splinter_request;
extern VECTOR rock_quarter_scale;
extern ModelDrawRequest rock_quarter_request;
extern s32 *rock_quarter_models[];
extern TintedSpriteRequest rock_shadow_request;
extern VECTOR rock_half_scale;
extern ModelDrawRequest rock_half_request;
extern s32 *rock_half_models[];
extern VECTOR falling_rock_scale;
extern ModelDrawRequest falling_rock_request;
extern MATRIX rock_sprite_matrix;
extern void *falling_rock_packets;

extern void FallingRockPacketBufferTask(void);
extern void DrawFallingRockSpark(void);

/*
 * @routine m_rakuseki 801B00AC PlaceTurnedRockSprite
 * WHAT IT DOES: Prepares the drawing of a flat sprite that lies in space with a turn of its own.
 * HOW: The place goes through the camera's matrix. The sprite's size is multiplied with the camera's turn and then with its own.
 * Entry: place, turn, size. Exit: the turn's matrix with the place as the camera sees it; the geometry processor holds the matrix to draw with.
 */
MATRIX *PlaceTurnedRockSprite(SVECTOR *place, SVECTOR *turn, s16 size)
{
    MATRIX view = { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } }, { 0, 0, 0 } };
    s32 flag;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(place, (VECTOR *)view.t, &flag);
    view.m[0][0] = view.m[1][1] = view.m[2][2] = size;
    MulMatrix(&view, &battle_camera_matrix);
    RotMatrixYXZ(turn, &rock_sprite_matrix);
    MulMatrix(&view, &rock_sprite_matrix);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    rock_sprite_matrix.t[0] = view.t[0];
    rock_sprite_matrix.t[1] = view.t[1];
    rock_sprite_matrix.t[2] = view.t[2];
    return &rock_sprite_matrix;
}

/*
 * @routine m_rakuseki 801B01D4 DrawRockSplinter
 * WHAT IT DOES: Draws one splinter and moves it on.
 * HOW: A sprite that spins. It falls and bounces off the ground. It ends after 15 frames.
 * Entry: nothing; the running task holds place, step and the picture in valueC. Exit: the packet pointer moves on.
 */
void DrawRockSplinter(void)
{
    SVECTOR turn;
    MovingEffectTask *splinter;

    splinter = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = 0;
    turn.vz = splinter->frame << 8;
    PlaceTurnedRockSprite(&splinter->place, &turn, 0x1800);
    rock_splinter_request.frame = splinter->valueC;
    DRAW_SPRITE(&rock_splinter_request, falling_rock_packets);
    if (!battle_paused) {
        splinter->step.vy += 40;
        splinter->place.vx += splinter->step.vx;
        splinter->place.vy += splinter->step.vy;
        splinter->place.vz += splinter->step.vz;
        if (splinter->place.vy > 0) {
            splinter->place.vy = -splinter->place.vy;
            splinter->step.vy = -splinter->step.vy;
        }
        splinter->frame++;
        if (splinter->frame == 15) {
            splinter->state = -1;
        }
    }
}

/*
 * @routine m_rakuseki 801B02F8 ThrowRockSplinters
 * WHAT IT DOES: Throws six splinters out of a breaking rock.
 * HOW: Each gets a random direction on the ground, a random speed and one of 16 pictures.
 * Entry: the rock, the step in height. Exit: nothing.
 */
void ThrowRockSplinters(MovingEffectTask *rock, s32 rise)
{
    MovingEffectTask *splinter;
    s16 i;
    s16 speed;
    s16 angle;

    for (i = 0; i < 6; i++) {
        splinter = &effect_tasks[StartEffectTask(DrawRockSplinter)];
        splinter->place.vx = rock->place.vx;
        splinter->place.vy = rock->place.vy;
        splinter->place.vz = rock->place.vz;
        speed = rand() % 100 + 100;
        angle = rand() % 0x1000;
        splinter->step.vx = rcos(angle) * speed >> 12;
        splinter->step.vz = rsin(angle) * speed >> 12;
        splinter->step.vy = rise;
        splinter->valueC = rand() % 16;
    }
}

/*
 * @routine m_rakuseki 801B0520 DrawRockQuarter
 * WHAT IT DOES: Draws a quarter of the rock with its shadow and moves it on.
 * HOW: From frame 12 on it is half clear and fades. The shadow is a sprite flat on the ground, the lighter the higher the piece is, and is left out
 *      when it lies behind the camera. The piece falls, bounces 100 above the ground, spins, and ends after 20 frames.
 * Entry: nothing; the running task holds place, step, the model in valueC, the turn in stepC and the spin in valueD. Exit: the packet pointer moves
 *      on.
 */
void DrawRockQuarter(void)
{
    MATRIX matrix;
    MATRIX spare;               /* never used; the original keeps room for it */
    SVECTOR turn;
    SVECTOR ground;
    MovingEffectTask *rock;
    MATRIX *view;
    s16 light;
    s32 shadow;

    rock = &effect_tasks[current_effect_task];
    light = rock->frame < 12 ? FULL_LIGHT : 20 - rock->frame;
    turn.vx = turn.vy = 0;
    turn.vz = rock->stepC;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &rock_quarter_scale);
    matrix.t[0] = rock->place.vx;
    matrix.t[1] = rock->place.vy;
    matrix.t[2] = rock->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    rock_quarter_request.flags = light != FULL_LIGHT ? DRAW_HALF_CLEAR : 0;
    rock_quarter_request.fade = light << 4;
    rock_quarter_request.model = rock_quarter_models[rock->valueC];
    DRAW_MODEL(&rock_quarter_request, falling_rock_packets);
    shadow = 128 - (-rock->place.vy >> 4);
    if (shadow > 0) {
        turn.vx = 0x400;
        turn.vy = turn.vz = 0;
        ground.vx = rock->place.vx;
        ground.vz = rock->place.vz;
        ground.vy = 0;
        view = PlaceTurnedRockSprite(&ground, &turn, 0x2000);
        if (view->t[2] > 0) {
            ChangeTexturePage((u32 *)battle_frame->depths[view->t[2] >> 4], 32);
            rock_shadow_request.colour.r = rock_shadow_request.colour.g = rock_shadow_request.colour.b = shadow * light >> 3;
            DRAW_SPRITE(&rock_shadow_request, falling_rock_packets);
        }
    }
    if (!battle_paused) {
        rock->step.vy += 80;
        rock->place.vx += rock->step.vx;
        rock->place.vy += rock->step.vy;
        rock->place.vz += rock->step.vz;
        if (rock->place.vy > -100) {
            rock->place.vy = -100;
            rock->step.vy = -rock->step.vy;
        }
        rock->stepC += rock->valueD;
        if (rock->frame > 12) {
            light--;            /* has no effect: the light is worked out afresh in the next frame */
        }
        rock->frame++;
        if (rock->frame == 20) {
            rock->state = -1;
        }
    }
}

/*
 * @routine m_rakuseki 801B07E4 DrawRockHalf
 * WHAT IT DOES: Draws half the rock and moves it on.
 * HOW: It falls slowly and spins. After 10 frames it breaks into two quarters that go apart, and into splinters.
 * Entry: nothing; the running task holds place, step, the model in valueC, the turn in stepC and the spin in valueD. Exit: the packet pointer moves
 *      on.
 */
void DrawRockHalf(void)
{
    MATRIX matrix;
    MATRIX spare;               /* never used; the original keeps room for it */
    SVECTOR turn;
    MovingEffectTask *rock;
    MovingEffectTask *quarter;
    s16 i;

    rock = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = 0;
    turn.vz = rock->stepC;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &rock_half_scale);
    matrix.t[0] = rock->place.vx;
    matrix.t[1] = rock->place.vy;
    matrix.t[2] = rock->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    rock_half_request.model = rock_half_models[rock->valueC];
    DRAW_MODEL(&rock_half_request, falling_rock_packets);
    if (!battle_paused) {
        rock->step.vy += 10;
        rock->place.vx += rock->step.vx;
        rock->place.vy += rock->step.vy;
        rock->place.vz += rock->step.vz;
        rock->stepC += rock->valueD;
        rock->frame++;
        if (rock->frame == 10) {
            rock->state = -1;
            for (i = 0; i < 2; i++) {
                quarter = &effect_tasks[StartEffectTask(DrawRockQuarter)];
                quarter->place.vx = rock->place.vx;
                quarter->place.vy = rock->place.vy;
                quarter->place.vz = rock->place.vz;
                quarter->step.vx = rock->step.vx + (i ? -40 : 40);
                quarter->step.vy = rock->step.vy;
                quarter->step.vz = rand() % 200 - 100;
                quarter->stepC = rock->stepC;
                quarter->valueD = i ? -100 : 100;
                quarter->valueC = rock->valueC * 2 + i;
            }
            ThrowRockSplinters(rock, rock->step.vy);
        }
    }
}

/*
 * @routine m_rakuseki 801B0A54 DrawFallingRock
 * WHAT IT DOES: Draws the whole rock and lets it fall.
 * HOW: It falls faster and faster. After 5 frames it breaks into two halves that go apart, and into splinters.
 * Entry: nothing; the running task holds the place and the fall in step.vy. Exit: the packet pointer moves on.
 */
void DrawFallingRock(void)
{
    MATRIX matrix;
    MATRIX spare;               /* never used; the original keeps room for it */
    SVECTOR turn;
    MovingEffectTask *rock;
    MovingEffectTask *half;
    s16 i;

    rock = &effect_tasks[current_effect_task];
    turn.vx = turn.vy = turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &falling_rock_scale);
    matrix.t[0] = rock->place.vx;
    matrix.t[1] = rock->place.vy;
    matrix.t[2] = rock->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_MODEL(&falling_rock_request, falling_rock_packets);
    if (!battle_paused) {
        rock->step.vy += 30;
        rock->place.vy += rock->step.vy;
        rock->frame++;
        if (rock->frame == 5) {
            rock->state = -1;
            for (i = 0; i < 2; i++) {
                half = &effect_tasks[StartEffectTask(DrawRockHalf)];
                half->place.vx = rock->place.vx;
                half->place.vy = rock->place.vy;
                half->place.vz = rock->place.vz;
                half->step.vx = i ? -50 : 50;
                half->step.vy = -140;
                half->step.vz = rand() % 200 - 100;
                half->stepC = 0;
                half->valueD = i ? -100 : 100;
                half->valueC = i;
            }
            ThrowRockSplinters(rock, -140);
        }
    }
}

/*
 * @routine m_rakuseki 801B0C58 ShakeCameraForFallingRock
 * WHAT IT DOES: Shakes the camera for six frames.
 * HOW: What it looks at goes down and up in turn, by 5 less each frame.
 * Entry: nothing; the running task counts the frames. Exit: the height the camera looks at.
 */
void ShakeCameraForFallingRock(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        camera_target.vy += (6 - task->frame) * 5 * (1 - task->frame % 2 * 2);
        task->frame++;
        if (task->frame == 6) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_rakuseki 801B0D04 RunFallingRockEffect
 * WHAT IT DOES: Runs Falling Rock at one target.
 * HOW: Frame 0 starts the rock 2000 above the ground, frame 4 five clouds round the target. The target is hit in frame 5. The camera shakes from
 *      frames 5 and 20 on. The task ends after 50 frames.
 * Entry: nothing; the running task holds the target's number in stepD. Exit: nothing.
 */
void RunFallingRockEffect(void)
{
    s32 spare[16];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(DrawFallingRock)];
            GetActorBonePosition(task->stepD, battleModels[task->stepD].centerPart, &started->place);
            started->place.vy = -2000;
            started->step.vy = 100;
        }
        if (task->frame == 4) {
            for (i = 0; i < 5; i++) {
                started = &effect_tasks[StartEffectTask(DrawFallingRockSpark)];
                GetActorBonePosition(task->stepD, battleModels[task->stepD].centerPart, &started->place);
                started->place.vx += rand() % 800 - 400;
                started->place.vy += rand() % 400 - 800;
                started->place.vz += rand() % 800 - 400;
            }
        }
        if (task->frame == 5 || task->frame == 20) {
            StartEffectTask(ShakeCameraForFallingRock);
        }
        if (task->frame == 5) {
            ShowTargetHit(task->stepD);
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_rakuseki 801B0F88 StartFallingRockOnTarget
 * WHAT IT DOES: Starts Falling Rock at one target.
 * HOW: Starts the task that runs it, with a place on the attacker, the middle of the target and the target's number.
 * Entry: target, attacker. Exit: nothing.
 */
void StartFallingRockOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunFallingRockEffect)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart5, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->stepD = target;
}

/*
 * @routine m_rakuseki 801B1048 StartFallingRockOnTargets
 * WHAT IT DOES: Starts Falling Rock at all targets.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the rock at one target after the other and plays the sound.
 * Entry: targets, attacker. Exit: nothing.
 */
void StartFallingRockOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(FallingRockPacketBufferTask);
    EffectTexturesLoad(falling_rock_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartFallingRockOnTarget);
    PlayBattleSoundAtActor(214, attacker, 64);
}
