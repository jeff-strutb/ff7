/* The ray that turns its target into a frog: four beams twist from the attacker to the target, sparks run along two of them, and a cover of light
 * hides the target while it changes. */
#include "../m_raise/spell_calls.h"

#define RAYS 4
#define RAY_FRAMES 32
#define COVERS_PER_FRAME 5
#define FRAME_FLASH 35
#define FRAME_COVER_FIRST 45
#define COVER_FRAMES 20
#define FRAME_HIT 50
#define FRAME_END 80
#define MESSAGE_HIT 4
#define MESSAGE_BARRIER 6

extern LongAnimation frog_spark_animation_first;
extern LongAnimation frog_spark_animation_second;
extern s32 frog_cover_frames;
extern s32 frog_ray_model_first[];
extern s32 frog_ray_model_second[];
extern u8 frog_ray_textures[];
extern SpriteFrameRequest frog_spark_request;
extern SpriteFrameRequest frog_cover_request;
extern ModelDrawRequest frog_flash_request;
extern SVECTOR frog_flash_turn;
extern s16 frog_ray_level;
extern ModelDrawRequest frog_ray_request;
extern SVECTOR frog_ray_way;
extern MATRIX frog_ray_direction;
extern void *frog_packets;
extern s16 hitTargetMask;
extern s16 barrier_targets;

extern s32 ratan2(s32 y, s32 x);
extern void FrogRayPacketBufferTask(void);

/*
 * @routine m_frog 801B11CC DrawFrogRaySpark
 * WHAT IT DOES: Draws a spark that runs along a beam.
 * HOW: Shows two animations one after the other and ends after the second.
 * Entry: nothing; the running task holds the place, and in stepD which animation it is. Exit: the packet pointer moves on.
 */
void DrawFrogRaySpark(void)
{
    LongAnimation *animations[2] = { &frog_spark_animation_first, &frog_spark_animation_second };
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2400, 0);
    frog_spark_request.animation = (SpriteAnimation *)animations[task->stepD];
    frog_spark_request.frame = task->frame;
    DRAW_SPRITE(&frog_spark_request, frog_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= animations[task->stepD]->frames) {
            if (task->stepD == 0) {
                task->stepD = 1;
                task->frame = 0;
            } else {
                task->state = -1;
            }
        }
    }
}

/*
 * @routine m_frog 801B12E8 DrawFrogRayCover
 * WHAT IT DOES: Draws one puff of the light that covers the target.
 * HOW: A sprite at three times its size. It ends after its last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFrogRayCover(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    frog_cover_request.frame = task->frame;
    DRAW_SPRITE(&frog_cover_request, frog_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == frog_cover_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_frog 801B13A0 DrawFrogRayFlash
 * WHAT IT DOES: Draws the flash that bursts out of the target.
 * HOW: Only the place goes through the camera's matrix, so the model faces the camera. It grows and fades for 15 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawFrogRayFlash(void)
{
    MATRIX screen;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        screen.m[0][i] = screen.m[1][i] = screen.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)screen.t, &flag);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = task->frame * 1000 + 0x400;
    RotMatrixYXZ(&frog_flash_turn, &turned);
    MulMatrix(&screen, &turned);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    SetFarColor(0, 0, 0);
    frog_flash_request.fade = task->frame * 256;
    DRAW_MODEL(&frog_flash_request, frog_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 15) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_frog 801B1518 DrawFrogRay
 * WHAT IT DOES: Draws one of the four beams.
 * HOW: The beam sways round the line to the target, two beams to one side and two to the other. Beams 0 and 2 have another model, change their
 *      brightness three times as fast and leave a spark at their far end in every frame. The level rises for 8 frames and falls from frame 25 on.
 * Entry: nothing; the running task holds the place, the beam's scale in valueC, its length in valueD and its number in stepD. Exit: the packet
 *        pointer moves on. It is declared to return a number, but returns none.
 */
s32 DrawFrogRay(void)
{
    MATRIX matrix;
    MATRIX unused;              /* never used; the original keeps room for it */
    SVECTOR turn;
    SVECTOR sparkTurn;
    SVECTOR offset;
    VECTOR scale;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *spark;
    s16 side;

    task = &effect_tasks[current_effect_task];
    side = (task->stepD >> 1) * 2 - 1;
    sparkTurn.vx = turn.vx = rsin(task->frame << 8) / 40 * side;
    sparkTurn.vy = turn.vy = (rsin(task->frame << 7) >> 5) * side;
    sparkTurn.vz = turn.vz = 0;
    turn.vx -= 0x400;
    RotMatrixYXZ(&turn, &matrix);
    MulMatrix0(&frog_ray_direction, &matrix, &matrix);
    scale.vy = task->valueC;
    scale.vx = scale.vz = 0x3000;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    frog_ray_request.model = !(task->stepD & 1) ? frog_ray_model_second : frog_ray_model_first;
    frog_ray_request.fade = !(task->stepD & 1) ? 0x1000 - frog_ray_level * 96 : 0x1000 - frog_ray_level * 32;
    DRAW_MODEL(&frog_ray_request, frog_packets);
    if (!battle_paused) {
        if (!(task->stepD & 1)) {
            spark = &effect_tasks[StartEffectTask(DrawFrogRaySpark)];
            spark->place.vx = task->place.vx;
            spark->place.vy = task->place.vy;
            spark->place.vz = task->place.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = task->valueD;
            RotMatrixYXZ(&sparkTurn, &matrix);
            MulMatrix0(&frog_ray_direction, &matrix, &matrix);
            matrix.t[0] = spark->place.vx;
            matrix.t[1] = spark->place.vy;
            matrix.t[2] = spark->place.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &spark->place, &flag);
            spark->step.vx = 0;
            spark->step.vy = task->step.vy;
            spark->step.vz = 0;
            spark->stepD = 0;
        }
        if (task->frame < 8) {
            frog_ray_level++;
        }
        if (task->frame >= 25) {
            frog_ray_level--;
        }
        task->frame++;
        if (task->frame == RAY_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_frog 801B1878 RunFrogRay
 * WHAT IT DOES: Runs the ray at one target frame by frame.
 * HOW: Frame 0 starts the four beams, 35 the flash, 45 plays a sound. From 45 to 64 five puffs in each frame cover the target from its middle up
 *      to its height. Frame 50 tells the battle how the target was hit. Frame 80 brings the stage's light back and ends it.
 * Entry: nothing; the running task holds the place of the ray, the target's place in step, the target's size in valueC and the target.
 *        Exit: nothing.
 */
void RunFrogRay(void)
{
    SVECTOR offset;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *made;
    EffectMessage *message;
    s16 distance;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            frog_ray_way.vx = task->step.vx - task->place.vx;
            frog_ray_way.vy = task->step.vy - task->place.vy;
            frog_ray_way.vz = task->step.vz - task->place.vz;
            distance = SquareRoot0(frog_ray_way.vx * frog_ray_way.vx + frog_ray_way.vy * frog_ray_way.vy + frog_ray_way.vz * frog_ray_way.vz);
            for (i = 0; i < RAYS; i++) {
                made = &effect_tasks[StartEffectTask((void (*)(void))DrawFrogRay)];
                made->place.vx = task->place.vx;
                made->place.vy = task->place.vy;
                made->place.vz = task->place.vz;
                made->step.vy = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
                made->valueD = distance;
                made->valueC = distance * 0x1500 / 0xAF0;
                made->stepD = i;
            }
        }
        if (task->frame == FRAME_FLASH) {
            made = &effect_tasks[StartEffectTask(DrawFrogRayFlash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
        }
        if (task->frame == FRAME_COVER_FIRST) {
            PlayBattleSoundAtActor(308, task->target, 64);
        }
        if (task->frame >= FRAME_COVER_FIRST && task->frame < FRAME_COVER_FIRST + COVER_FRAMES) {
            for (i = 0; i < COVERS_PER_FRAME; i++) {
                made = &effect_tasks[StartEffectTask(DrawFrogRayCover)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
                offset.vy = rand() % task->valueC;
                offset.vx = offset.vz = 0;
                turn.vx = rand() % 0x1000;
                turn.vz = rand() % 0x1000;
                turn.vy = 0;
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = made->place.vx;
                matrix.t[1] = made->place.vy;
                matrix.t[2] = made->place.vz;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &made->place, &flag);
            }
        }
        if (task->frame == FRAME_HIT) {
            if (barrier_targets >> task->target & 1) {
                message = NewEffectMessage(MESSAGE_BARRIER);
            } else if (hitTargetMask >> task->target & 1) {
                message = NewEffectMessage(MESSAGE_HIT);
                message->angle = 0;
            } else {
                message = NewEffectMessage(MESSAGE_HIT);
            }
            message->target = task->target;
        }
        task->frame++;
        if (task->frame == FRAME_END) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_frog 801B1CDC StartFrogRayOnTarget
 * WHAT IT DOES: Starts the ray at one target.
 * HOW: Notes the places of the attacker's part the ray comes from and of the target's middle, makes the matrix that points from one to the
 *      other, and plays the ray's sound.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartFrogRayOnTarget(s32 target, s32 attacker)
{
    SVECTOR way;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunFrogRay)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->valueC = battleModels[target].bodyRadius + 200;
    task->target = target;
    way.vx = task->step.vx - task->place.vx;
    way.vy = task->step.vy - task->place.vy;
    way.vz = task->step.vz - task->place.vz;
    BuildDirectionMatrix(&way, &frog_ray_direction);
    PlayBattleSoundAtActor(98, attacker, 64);
}

/*
 * @routine m_frog 801B1E14 StartFrogRay
 * WHAT IT DOES: Starts the whole effect.
 * HOW: The buffer for drawing commands, the textures, the ray at each target 4 frames after the last, and a dim warm light on the stage.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartFrogRay(s32 targets, s32 attacker)
{
    SVECTOR unused;             /* never used; the original keeps room for it */

    StartEffectTask(FrogRayPacketBufferTask);
    EffectTexturesLoad(frog_ray_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartFrogRayOnTarget);
    FadeStageBrightness(0x1000, 10);
    stage_colour_red = 24;
    stage_colour_green = 16;
    stage_colour_blue = 0;
}
