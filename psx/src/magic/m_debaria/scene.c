/* What DeBarrier shows at each target: a flash where the barrier stands, and the barrier as it breaks. */
#include "breaking_barrier.h"

/*
 * @routine m_debaria 801B0D6C RunDeBarrierWall
 * WHAT IT DOES: Draws the breaking barrier in one frame.
 * HOW: It stands in front of the target, turned the way the target looks. The hit shows in frame 22, and the task ends after 30.
 * Entry: nothing; the running task is the barrier. Exit: the packet pointer moves on.
 */
void RunDeBarrierWall(void)
{
    ShownEffectTask *task;
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    VECTOR spare;               /* never used; the original keeps room for it */

    task = RUNNING_TASK;
    SetFarColor(0, 0, 0);
    BARRIER_WORK->model = debarrier_wall_model;
    BARRIER_WORK->shift = 12;
    BARRIER_WORK->order = battle_frame->depths;
    BARRIER_WORK->packet = debarrier_packet_pointer;
    BARRIER_WORK->set = task->valueC;
    turn.vx = 0;
    turn.vy = task->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = -task->stepY;
    ApplyMatrix(&matrix, &way, (VECTOR *)matrix.t);
    matrix.t[0] += task->place.vx;
    matrix.t[1] += task->place.vy;
    matrix.t[2] += task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &BARRIER_WORK->barrierMatrix);
    BARRIER_WORK->scale.vx = BARRIER_WORK->scale.vy = BARRIER_WORK->scale.vz = task->stepZ;
    ScaleMatrix(&BARRIER_WORK->barrierMatrix, &BARRIER_WORK->scale);
    debarrier_packet_pointer = DrawDeBarrierWall(BARRIER_WORK, task->frame);
    if (task->frame >= BREAKING_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 22) {
            ShowTargetHit(task->valueB);
        }
        task->frame++;
    }
}

/*
 * @routine m_debaria 801B0F30 RunDeBarrierFlash
 * WHAT IT DOES: Draws the flash in front of a barrier that is about to break.
 * HOW: At half size, twice at full size and at half size again. The screen goes white in frame 1 and comes back from frame 2 on.
 * Entry: nothing; the running task is the flash. Exit: the packet pointer moves on.
 */
void RunDeBarrierFlash(void)
{
    SVECTOR turn;
    SVECTOR spareTurn;          /* never used; the original keeps room for it */
    SVECTOR place;
    MATRIX matrix;
    MATRIX spareMatrix;         /* never used either */
    ShownEffectTask *task;
    s16 size;

    task = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = task->stepX;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    place.vx = 0;
    place.vy = 0;
    place.vz = -task->stepY;
    ApplyMatrixSV(&matrix, &place, &place);
    place.vx += task->place.vx;
    place.vy += task->place.vy;
    place.vz += task->place.vz;
    switch (task->frame) {
    case 0:
        size = task->stepZ >> 1;
        break;
    case 1:
    case 2:
        size = task->stepZ;
        break;
    case 3:
        size = task->stepZ >> 1;
        break;
    default:
        size = 0;
        break;
    }
    PlaceScaledBillboard(&place, size, 0);
    ((ModelDrawRequest *)0x1F800000)->model = debarrier_flash_model;
    ((ModelDrawRequest *)0x1F800000)->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    ((ModelDrawRequest *)0x1F800000)->textureScroll = 0;
    ((ModelDrawRequest *)0x1F800000)->fade = 0;
    ((ModelDrawRequest *)0x1F800000)->texturePage = 0;
    ((ModelDrawRequest *)0x1F800000)->palette = 0;
    debarrier_packet_pointer = DrawEffectModel((ModelDrawRequest *)0x1F800000, battle_frame->depths, 12, debarrier_packet_pointer);
    if (task->frame >= FLASH_FRAMES) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == 1) {
            FadeScreenToWhite(1);
        }
        if (task->frame == 2) {
            FadeScreenFromWhite(1);
        }
        task->frame++;
    }
}

/*
 * @routine m_debaria 801B112C StartDeBarrierOnTarget
 * WHAT IT DOES: Starts the flash and the breaking barrier at one target.
 * HOW: Both stand in front of the target's middle, 224 beyond the edge of its body and at most 1900 away; the flash 250 farther out. Their
 *      sizes grow with that distance up to 1266. Every target takes the next set of pieces.
 * Entry: the target. Exit: two tasks run, the pieces are ready and the sound plays.
 */
void StartDeBarrierOnTarget(s32 target)
{
    ShownEffectTask *flash;
    ShownEffectTask *barrier;
    s32 distance;
    s32 size;

    flash = START_TASK(RunDeBarrierFlash);
    barrier = START_TASK(RunDeBarrierWall);
    GetActorBonePosition(target, battleModels[target].centerPart, &flash->place);
    barrier->place = flash->place;
    flash->stepX = barrier->stepX = battleModels[target].turnY;
    distance = battleModels[target].bodyRadius + 224;
    if (distance > 1900) {
        distance = 1900;
    }
    flash->stepY = barrier->stepY = distance;
    flash->stepY += 250;
    if (distance > 1266) {
        distance = 1266;
    }
    size = distance << 12;
    flash->stepZ = size / 375;
    barrier->stepZ = size / 500;
    barrier->valueB = target;
    barrier->valueC = debarrier_next_set;
    debarrier_next_set++;
    BARRIER_WORK->model = debarrier_wall_model;
    BARRIER_WORK->set = barrier->valueC;
    BreakDeBarrierWall(BARRIER_WORK);
    PlayEffectSound(32, GetSoundPan(&flash->place), 127);
}

/*
 * @routine m_debaria 801B12F8 StartDeBarrierOnTargets
 * WHAT IT DOES: Starts DeBarrier.
 * HOW: Starts the task that changes the packet buffers, then a barrier at each target, three frames apart.
 * Entry: the targets as bits, the actor that attacks. Exit: nothing.
 */
void StartDeBarrierOnTargets(s32 targets, s32 actor)
{
    debarrier_buffer_task = &effect_tasks[StartEffectTask(DeBarrierPacketBufferTask)];
    ForEachTarget(targets, actor, 3, StartDeBarrierOnTarget);
    debarrier_next_set = 0;
}
