/* What is seen where a shot of Angermax hits: a flash, a cloud and sparks. */
#include "angermax.h"

#define SPARKS 15
#define SPARK_FRAMES 5

extern SpriteAnimation angermax_cloud_animation;
extern ModelDrawRequest angermax_flash_request;
extern SpriteFrameRequest angermax_cloud_request;
extern PointWork *angermax_spark_work;
extern HitWork *angermax_hit_work;

/*
 * @routine m_angermax 801B0028 DrawAngermaxFlash
 * WHAT IT DOES: Draws the flash of a hit for one frame.
 * HOW: A model that faces the camera, drawn nearer by the target's radius.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawAngermaxFlash(void)
{
    HitTask *task;

    task = (HitTask *)&effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x800, task->nearer);
    angermax_packet = DrawEffectModel(&angermax_flash_request, battle_frame->depths, 12, angermax_packet);
    if (!battle_paused) {
        task->state = -1;
    }
}

/*
 * @routine m_angermax 801B00B0 DrawAngermaxCloud
 * WHAT IT DOES: Draws the cloud of a hit.
 * HOW: A sprite with one picture for each frame; it ends after the last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawAngermaxCloud(void)
{
    HitTask *task;

    task = (HitTask *)&effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, task->nearer);
    angermax_cloud_request.frame = task->frame;
    angermax_packet = DrawEffectSpriteFrame(&angermax_cloud_request, battle_frame->depths, 12, angermax_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= angermax_cloud_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_angermax 801B0170 DrawAngermaxSpark
 * WHAT IT DOES: Draws one spark as a dot of two by two and moves it on.
 * HOW: Its colour goes to black in five frames. Each frame it keeps seven eighths of its speed, and it falls.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on when the spark can be seen.
 */
void DrawAngermaxSpark(void)
{
    TILE *packet;
    HitTask *task;

    packet = angermax_packet;
    task = (HitTask *)&effect_tasks[current_effect_task];
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    angermax_spark_work->depth = RotTransPers(&task->place, (u32 *)&packet->x0, &angermax_spark_work->cue, &angermax_spark_work->flag);
    if (!(angermax_spark_work->flag & TOO_FAR_OUT)) {
        *(u32 *)&packet->tag = 0x3000000;
        SetFarColor(0, 0, 0);
        DpqColor(&task->colour, (task->frame << 12) / SPARK_FRAMES, (CVECTOR *)&packet->r0);
        *(s32 *)&packet->w = 0x20002;
        AddPrim(&battle_frame->depths[angermax_spark_work->depth >> 2], packet);
        angermax_packet = packet + 1;
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= SPARK_FRAMES) {
            task->state = -1;
        } else {
            task->place.vx += task->step.vx;
            task->place.vy += task->step.vy;
            task->place.vz += task->step.vz;
            task->step.vx = task->step.vx * 7 >> 3;
            task->step.vy = (task->step.vy * 7 >> 3) + 10;
            task->step.vz = task->step.vz * 7 >> 3;
        }
    }
}

/*
 * @routine m_angermax 801B0350 StartAngermaxBurst
 * WHAT IT DOES: Starts what is seen where a shot hits.
 * HOW: The place is the middle of the target's body, moved at random by up to half its radius along each axis. A flash and a cloud
 *      start there, and 15 sparks. The sparks fly in the way the attacker looks, turned at random round it.
 * Entry: the target's number. Exit: nothing.
 */
void StartAngermaxBurst(s32 target)
{
    HitTask *task;
    s16 radius;
    s32 i;

    i = 0;
    GetActorBonePosition(target, battleModels[target].centerPart, &angermax_hit_work->place);
    radius = battleModels[target].bodyRadius;
    angermax_hit_work->place.vx += rand() % (radius / 2 * 2) - radius / 2;
    angermax_hit_work->place.vy += rand() % (radius / 2 * 2) - radius / 2;
    angermax_hit_work->place.vz += rand() % (radius / 2 * 2) - radius / 2;
    task = (HitTask *)&effect_tasks[StartEffectTask(DrawAngermaxFlash)];
    task->place = angermax_hit_work->place;
    task->nearer = radius * -1;
    task = (HitTask *)&effect_tasks[StartEffectTask(DrawAngermaxCloud)];
    task->place = angermax_hit_work->place;
    task->nearer = radius * -1;
    for (; i < SPARKS; i++) {
        task = (HitTask *)&effect_tasks[StartEffectTask(DrawAngermaxSpark)];
        task->place = angermax_hit_work->place;
        task->colour.r = 255;
        task->colour.g = rand();
        task->colour.b = 0;
        task->colour.cd = 98;
        angermax_hit_work->way.vx = rand() & 0xFFF;
        angermax_hit_work->way.vy = battleModels[angermax_attacker].turn.vy - 0x400;
        angermax_hit_work->way.vz = rand() % 256 + 768;
        RotMatrixYXZ(&angermax_hit_work->way, &angermax_hit_work->matrix);
        angermax_hit_work->way.vx = rand() % 200 + 300;
        angermax_hit_work->way.vy = 0;
        angermax_hit_work->way.vz = 0;
        ApplyMatrixSV(&angermax_hit_work->matrix, &angermax_hit_work->way, &task->step);
    }
}
