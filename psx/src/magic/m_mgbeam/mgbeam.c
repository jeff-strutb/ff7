/* A beam weapon of an enemy: a gun with a flame at its muzzle sends a burst of short rays into the target. */
#include "../m_hado/attack_effects.h"

#define BURST_FRAMES 15
#define FLIGHT_FRAMES 8

extern u8 mgbeam_textures_2[];
extern s32 mgbeam_spark_frames;
extern u8 mgbeam_textures_1[];
extern SpriteFrameRequest mgbeam_spark_request;
extern VECTOR mgbeam_ray_scale;
extern ModelDrawRequest mgbeam_ray_request;
extern SVECTOR mgbeam_ray_turn;
extern void *mgbeam_packet_pointer;
extern MATRIX mgbeam_aim;

extern void MgbeamPacketBufferTask(void);
extern void DrawMgbeamFlash(void);
extern void StartMgbeamOnTarget(s32 target, s32 attacker);

/*
 * @routine m_mgbeam 801B01D8 DrawMgbeamSpark
 * WHAT IT DOES: Draws one spark where the rays hit.
 * HOW: One picture for each frame; it ends after the last one. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place, and in stepC how much nearer it is drawn. Exit: the packet pointer moves on.
 */
void DrawMgbeamSpark(void)
{
    MovingEffectTask *spark;

    spark = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&spark->place, 0x1000, spark->stepC);
    mgbeam_spark_request.frame = spark->frame;
    mgbeam_packet_pointer = DrawEffectSpriteFrame(&mgbeam_spark_request, battle_frame->depths, 12, mgbeam_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame >= mgbeam_spark_frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_mgbeam 801B0294 DrawMgbeamRay
 * WHAT IT DOES: Moves and draws one ray on its way to the target.
 * HOW: The model is laid along the line of fire. Ends after 7 frames. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawMgbeamRay(void)
{
    MATRIX matrix;
    MATRIX spare;               /* never used; the original keeps room for it */
    MovingEffectTask *ray;

    ray = &effect_tasks[current_effect_task];
    RotMatrix(&mgbeam_ray_turn, &matrix);
    MulMatrix0(&mgbeam_aim, &matrix, &matrix);
    ScaleMatrix(&matrix, &mgbeam_ray_scale);
    matrix.t[0] = ray->place.vx;
    matrix.t[1] = ray->place.vy;
    matrix.t[2] = ray->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    mgbeam_packet_pointer = DrawEffectModel(&mgbeam_ray_request, battle_frame->depths, 12, mgbeam_packet_pointer);
    if (!battle_paused) {
        ray->place.vx += ray->step.vx;
        ray->place.vy += ray->step.vy;
        ray->place.vz += ray->step.vz;
        ray->frame++;
        if (ray->frame == 7) {
            ray->state = -1;
        }
    }
}

/*
 * @routine m_mgbeam 801B03DC RunMgbeam
 * WHAT IT DOES: Runs the attack on one target.
 * HOW: Frame 0 moves the muzzle 500 along the line of fire and starts its flame. In each of the first 15 frames three rays start on a small circle
 *      that turns, 8 frames away from the target. A spark shows in each of the frames 9 to 27; the body part and the size for it are read from the
 *      one target of the action, not from this one. Frame 15 shows the hit. The task ends at 40. Nothing happens while the battle is paused.
 * Entry: nothing; the running task has the place of the gun, and the target's middle as step. Exit: nothing.
 */
void RunMgbeam(void)
{
    SVECTOR spareTurn;          /* never used; the original keeps room for it */
    SVECTOR offset;
    SVECTOR step;
    SVECTOR muzzle;
    MATRIX spareMatrix;         /* never used; the original keeps room for it */
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            muzzle.vx = 0;
            muzzle.vy = 0;
            muzzle.vz = 500;
            mgbeam_aim.t[0] = task->place.vx;
            mgbeam_aim.t[1] = task->place.vy;
            mgbeam_aim.t[2] = task->place.vz;
            SetRotMatrix(&mgbeam_aim);
            SetTransMatrix(&mgbeam_aim);
            RotTransSV(&muzzle, &task->place, &flag);
            piece = &effect_tasks[StartEffectTask(DrawMgbeamFlash)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
        }
        if (task->frame < BURST_FRAMES) {
            mgbeam_aim.t[0] = task->place.vx;
            mgbeam_aim.t[1] = task->place.vy;
            mgbeam_aim.t[2] = task->place.vz;
            SetRotMatrix(&mgbeam_aim);
            SetTransMatrix(&mgbeam_aim);
            step.vx = (task->step.vx - task->place.vx) / FLIGHT_FRAMES;
            step.vy = (task->step.vy - task->place.vy) / FLIGHT_FRAMES;
            step.vz = (task->step.vz - task->place.vz) / FLIGHT_FRAMES;
            for (i = 0; i < 3; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMgbeamRay)];
                offset.vx = rcos(task->frame * 512 + i * 0x555) >> 5;
                offset.vy = rsin(task->frame * 512 + i * 0x555) >> 5;
                offset.vz = rand() % 100 - 50;
                RotTransSV(&offset, &piece->place, &flag);
                piece->step.vx = step.vx;
                piece->step.vy = step.vy;
                piece->step.vz = step.vz;
            }
        }
        if (task->frame > 8 && task->frame < 28) {
            piece = &effect_tasks[StartEffectTask(DrawMgbeamSpark)];
            GetActorBonePosition(task->target, battleModels[singleTargetActor].centerPart, &piece->place);
            piece->place.vx += rand() % 800 - 400;
            piece->place.vy += rand() % 800 - 400;
            piece->place.vz += rand() % 800 - 400;
            piece->valueC = 0x3000;
            piece->stepC = -battleModels[singleTargetActor].bodyRadius;
        }
        if (task->frame == 15) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_mgbeam 801B099C StartMgbeamTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the drawing memory, loads both sets of textures, starts one burst for each target with four frames between them and plays
 *      the sound.
 * Entry: the targets as bits, the attacker. Exit: nothing.
 */
void StartMgbeamTargets(s32 targets, s32 attacker)
{
    StartEffectTask(MgbeamPacketBufferTask);
    EffectTexturesLoad(mgbeam_textures_1, 0, 0, 0);
    EffectTexturesLoad(mgbeam_textures_2, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartMgbeamOnTarget);
    PlayBattleSoundAtActor(101, attacker, 0);
}
