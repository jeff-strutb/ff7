/* Icicle: five icicles fall round each target; where they come down a ring, clouds and splinters spread. */
#include "../m_raise/spell_calls.h"

/* The light of an icicle or a splinter that has not begun to fade. */
#define FULL_LIGHT 128

extern u8 icicle_textures[];
extern LongAnimation icicle_cloud_animation;
extern TintedSpriteRequest icicle_splinter_request;
extern SpriteAnimation *icicle_splinter_animations[];
extern SpriteFrameRequest icicle_cloud_request;
extern VECTOR icicle_scale;
extern ModelDrawRequest icicle_request;
extern s32 *icicle_models[];
extern MATRIX icicle_ring_matrix;
extern ModelDrawRequest icicle_ring_request;
extern MATRIX icicle_sprite_matrix;
extern s16 currentDrawTask;
extern void *icicle_packet_pointer;

extern void EndIcicleEffect(void);
extern void StartIcicleAtTarget(s32 target, s32 attacker);

/*
 * @routine m_tsurara 801B00B0 PlaceIcicleSprite
 * WHAT IT DOES: Prepares the drawing of a flat sprite that has a turn of its own.
 * HOW: Only the place goes through the camera's matrix. The turn alone is the matrix to draw with: the size is put into it first and then
 *      overwritten, so it has no effect.
 * Entry: place, turn, size. Exit: the matrix, which the geometry processor holds too.
 */
MATRIX *PlaceIcicleSprite(SVECTOR *place, SVECTOR *turn, s16 size)
{
    s32 flag;
    s16 i;

    for (i = 0; i < 3; i++) {
        icicle_sprite_matrix.m[0][i] = icicle_sprite_matrix.m[1][i] = icicle_sprite_matrix.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(place, (VECTOR *)icicle_sprite_matrix.t, &flag);
    icicle_sprite_matrix.m[0][0] = icicle_sprite_matrix.m[1][1] = icicle_sprite_matrix.m[2][2] = size;
    RotMatrixYXZ(turn, &icicle_sprite_matrix);
    SetRotMatrix(&icicle_sprite_matrix);
    SetTransMatrix(&icicle_sprite_matrix);
    return &icicle_sprite_matrix;
}

/*
 * @routine m_tsurara 801B01A8 DrawIcicleSplinter
 * WHAT IT DOES: Draws one splinter of ice and moves it on.
 * HOW: Runs as a draw task. A sprite that spins and falls faster and faster. It gets darker from frame 12 on and ends after 20.
 * Entry: nothing; the running draw task holds place, step and the picture in valueC. Exit: the battle's packet pointer moves on.
 */
void DrawIcicleSplinter(void)
{
    SVECTOR turn;
    MovingEffectTask *splinter;

    splinter = &drawTasks[currentDrawTask];
    turn.vx = turn.vy = 0;
    turn.vz = splinter->frame << 8;
    PlaceIcicleSprite(&splinter->place, &turn, 0x1800);
    icicle_splinter_request.animation = icicle_splinter_animations[splinter->valueC];
    icicle_splinter_request.colour.r = icicle_splinter_request.colour.g = icicle_splinter_request.colour.b =
        splinter->frame < 12 ? FULL_LIGHT : 20 - splinter->frame << 4;
    DRAW_SPRITE(&icicle_splinter_request, battle_packet_pointer);
    if (!battle_paused) {
        splinter->step.vy += 40;
        splinter->place.vx += splinter->step.vx;
        splinter->place.vy += splinter->step.vy;
        splinter->place.vz += splinter->step.vz;
        splinter->frame++;
        if (splinter->frame == 20) {
            splinter->state = -1;
        }
    }
}

/*
 * @routine m_tsurara 801B0304 DrawIcicleCloud
 * WHAT IT DOES: Draws one cloud of frost and moves it on.
 * HOW: A sprite that faces the camera. It ends after its last picture.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawIcicleCloud(void)
{
    MovingEffectTask *cloud;

    cloud = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&cloud->place, 0x2000, 0);
    icicle_cloud_request.frame = cloud->frame;
    DRAW_SPRITE(&icicle_cloud_request, icicle_packet_pointer);
    if (!battle_paused) {
        cloud->place.vx += cloud->step.vx;
        cloud->place.vy += cloud->step.vy;
        cloud->place.vz += cloud->step.vz;
        cloud->frame++;
        if (cloud->frame >= icicle_cloud_animation.frames) {
            cloud->state = -1;
        }
    }
}

/*
 * @routine m_tsurara 801B03F0 RunFallingIcicle
 * WHAT IT DOES: Draws one icicle and lets it fall.
 * HOW: It falls faster and faster until it is 100 below the ground, then tips over. It gets darker from frame 17 on and ends after 25.
 * Entry: nothing; the running task holds the place, the fall in step.vy, the model in valueC and the angles in stepC and valueD.
 *        Exit: the packet pointer moves on.
 */
void RunFallingIcicle(void)
{
    MATRIX matrix;
    MATRIX spare;               /* never used; the original keeps room for it */
    SVECTOR turn;
    MovingEffectTask *icicle;

    icicle = &effect_tasks[current_effect_task];
    turn.vx = icicle->valueD;
    turn.vy = icicle->stepC;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &icicle_scale);
    matrix.t[0] = icicle->place.vx;
    matrix.t[1] = icicle->place.vy;
    matrix.t[2] = icicle->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    icicle_request.model = icicle_models[icicle->valueC];
    icicle_request.fade = icicle->frame < 17 ? FULL_LIGHT : 25 - icicle->frame << 4;
    DRAW_MODEL(&icicle_request, icicle_packet_pointer);
    if (!battle_paused) {
        if (icicle->place.vy < 100) {
            icicle->step.vy += 50;
            icicle->place.vy += icicle->step.vy;
        } else {
            icicle->valueD += 0x40;
        }
        icicle->frame++;
        if (icicle->frame == 25) {
            icicle->state = -1;
        }
    }
}

/*
 * @routine m_tsurara 801B058C DrawIcicleGroundRing
 * WHAT IT DOES: Draws the ring that spreads over the ground where the icicles come down.
 * HOW: A model that grows evenly and goes to black in 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawIcicleGroundRing(void)
{
    MATRIX view;
    MovingEffectTask *ring;

    ring = &effect_tasks[current_effect_task];
    icicle_ring_matrix.m[0][0] = icicle_ring_matrix.m[1][1] = icicle_ring_matrix.m[2][2] = ring->frame * 2000;
    icicle_ring_matrix.t[0] = ring->place.vx;
    icicle_ring_matrix.t[1] = ring->place.vy;
    icicle_ring_matrix.t[2] = ring->place.vz;
    CompMatrix(&battle_camera_matrix, &icicle_ring_matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    icicle_ring_request.fade = ring->frame * 273;
    DRAW_MODEL(&icicle_ring_request, icicle_packet_pointer);
    if (!battle_paused) {
        ring->frame++;
        if (ring->frame == 15) {
            ring->state = -1;
        }
    }
}

/*
 * @routine m_tsurara 801B06D0 RunIcicleDrop
 * WHAT IT DOES: Runs Icicle at one target.
 * HOW: Frame 0 starts five icicles in a circle of 500 round the target, 3000 to 5000 above the ground. Frame 10 starts the ring. In frames 10
 *      to 13 two clouds and two splinters a frame fly off in random directions. In frame 30 the battle is told of the hit. The task ends
 *      after 45 frames.
 * Entry: nothing; the running task holds the target's place in step and its number in stepD. Exit: nothing.
 */
void RunIcicleDrop(void)
{
    s32 spare[16];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            angle = rand() % 0x1000;
            for (i = 0; i < 5; i++) {
                started = &effect_tasks[StartEffectTask(RunFallingIcicle)];
                started->place.vx = task->step.vx + (rcos(angle) * 500 >> 12);
                started->place.vz = task->step.vz + (rsin(angle) * 500 >> 12);
                started->place.vy = -3000 - rand() % 2000;
                started->step.vy = 100;
                started->stepC = angle;
                started->valueD = 0;
                started->valueC = rand() % 3;
                angle += rand() % 200 + 720;
            }
        }
        if (task->frame == 10) {
            started = &effect_tasks[StartEffectTask(DrawIcicleGroundRing)];
            started->place.vx = task->step.vx;
            started->place.vz = task->step.vz;
            started->place.vy = 0;
        }
        if (task->frame >= 10 && task->frame < 14) {
            for (i = 0; i < 2; i++) {
                s16 way = rand() % 0x1000;

                started = &effect_tasks[StartEffectTask(DrawIcicleCloud)];
                started->step.vx = rcos(way) * 100 >> 12;
                started->step.vz = rsin(way) * 100 >> 12;
                started->step.vy = -rand() % 100;
                started->place.vx = task->step.vx + started->step.vx * 4;
                started->place.vz = task->step.vz + started->step.vz * 4;
                started->place.vy = 0;
            }
            for (i = 0; i < 2; i++) {
                s16 way = rand() % 0x1000;

                started = &drawTasks[StartDrawTask(DrawIcicleSplinter)];
                started->step.vx = rcos(way) * 100 >> 12;
                started->step.vz = rsin(way) * 100 >> 12;
                started->step.vy = -300 - rand() % 200;
                started->place.vx = task->step.vx + started->step.vx * 4;
                started->place.vz = task->step.vz + started->step.vz * 4;
                started->place.vy = 0;
                started->valueC = i;
            }
        }
        if (task->frame == 30) {
            ShowTargetHit(task->stepD);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_tsurara 801B0C38 StartIcicleOnTargets
 * WHAT IT DOES: Starts Icicle at all targets.
 * HOW: Starts the task that changes the packet buffer, loads the textures, starts the icicles at one target after the other, plays the sound
 *      and turns the stage dark blue in ten frames.
 * Entry: targets, attacker. Exit: nothing.
 */
void StartIcicleOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(EndIcicleEffect);
    EffectTexturesLoad(icicle_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartIcicleAtTarget);
    PlayBattleSoundAtActor(366, attacker, 64);
    stage_colour_red = stage_colour_green = 0;
    stage_colour_blue = 64;
    FadeStageBrightness(0x1000, 10);
}
