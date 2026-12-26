/* The single mortar, an attack of an enemy: a gun fires and a shell bursts at the target. */
#include "../m_hado/attack_effects.h"

extern s32 single_mortar_cloud_model[];
extern s32 single_mortar_cover_model[];
extern s32 single_mortar_ring_model[];
extern s32 single_mortar_flash_model[];
extern ModelDrawRequest single_mortar_ring_request;
extern ModelDrawRequest single_mortar_blast_request;
extern s16 single_mortar_ring_widths[];
extern void *single_mortar_packet_pointer;

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);
extern void DrawSingleMortarMuzzle(void);
extern void DrawSingleMortarFragment(void);

/*
 * @routine m_hakugek2 801B0878 DrawSingleMortarRing
 * WHAT IT DOES: Draws one ring of the burst.
 * HOW: Gets wider by 512 a frame, turns, rises, the highest one the fastest, and fades. Ends at 20.
 * Entry: nothing; in the running task valueD is the width, valueC the angle. Exit: the packet pointer moves on.
 */
void DrawSingleMortarRing(void)
{
    SVECTOR turn;
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = task->valueC;
    RotMatrixYXZ(&turn, &world);
    scale.vy = 0x1000;
    scale.vx = scale.vz = task->valueD;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    single_mortar_ring_request.fade = task->frame * 200;
    single_mortar_packet_pointer = DrawEffectModel(&single_mortar_ring_request, battle_frame->depths, 12, single_mortar_packet_pointer);
    if (!battle_paused) {
        task->valueD += 512;
        task->valueC += 128;
        task->place.vy += task->step.vy;
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakugek2 801B09E0 DrawSingleMortarBlast
 * WHAT IT DOES: Draws the blast of a shell on the ground.
 * HOW: Four models that grow and turn: a cloud, a ring that grows faster, a cover over the cloud and the flash of the impact. Cloud and ring get
 *      darker by 6 a frame, the other two go to the far colour. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawSingleMortarBlast(void)
{
    SVECTOR turn;
    MATRIX world;
    MATRIX screen;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = turn.vz = 0;
    turn.vy = task->frame * 64;
    RotMatrixYXZ(&turn, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 240 + 0x600;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = 0;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    single_mortar_blast_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    single_mortar_blast_request.model = single_mortar_cloud_model;
    single_mortar_blast_request.fade = 128 - task->frame * 6;
    single_mortar_packet_pointer = DrawEffectModel(&single_mortar_blast_request, battle_frame->depths, 12, single_mortar_packet_pointer);
    RotMatrixYXZ(&turn, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 320 + 0x800;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = 0;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    RotMatrixYXZ(&turn, &world);
    single_mortar_blast_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    single_mortar_blast_request.model = single_mortar_ring_model;
    single_mortar_blast_request.fade = 128 - task->frame * 6;
    single_mortar_packet_pointer = DrawEffectModel(&single_mortar_blast_request, battle_frame->depths, 12, single_mortar_packet_pointer);
    scale.vx = scale.vy = scale.vz = task->frame * 240 + 0x600;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = 0;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    single_mortar_blast_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    single_mortar_blast_request.model = single_mortar_cover_model;
    single_mortar_blast_request.fade = task->frame * 48 + 0xC00;
    single_mortar_packet_pointer = DrawEffectModel(&single_mortar_blast_request, battle_frame->depths, 12, single_mortar_packet_pointer);
    single_mortar_blast_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    single_mortar_blast_request.model = single_mortar_flash_model;
    single_mortar_blast_request.fade = task->frame * 96;
    single_mortar_packet_pointer = DrawEffectModel(&single_mortar_blast_request, battle_frame->depths, 12, single_mortar_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakugek2 801B0D64 RunSingleMortar
 * WHAT IT DOES: Runs the single mortar on one target frame by frame.
 * HOW: Frame 0 shows the fire at the muzzle, a body part of the attacker. The shell itself is not seen. Frame 20 brings the burst at the target
 *      with 24 fragments, a blast and five rings over each other, the lowest the widest. Frame 35 tells the battle of the hit; the task ends
 *      at 45.
 * Entry: nothing; the running task has the attacker's middle as place, the target's as step, and both actors. Exit: nothing.
 */
void RunSingleMortar(void)
{
    SVECTOR unusedPlace;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            angle = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece = &effect_tasks[StartEffectTask(DrawSingleMortarMuzzle)];
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].attachPart8, &piece->place);
            piece->step.vx = 0;
            piece->step.vy = angle + 0x400;
            piece->step.vz = -512;
        }
        if (task->frame == 20) {
            for (i = 0; i < 24; i++) {
                piece = &effect_tasks[StartEffectTask(DrawSingleMortarFragment)];
                piece->place.vx = task->step.vx + rand() % 400 - 200;
                piece->place.vz = task->step.vz + rand() % 400 - 200;
                piece->place.vy = 0;
                RandomPointOnSphere(-300, 50, &piece->step);
                piece->stepC = rand() % 9;
            }
            piece = &effect_tasks[StartEffectTask(DrawSingleMortarBlast)];
            piece->place.vx = task->step.vx;
            piece->place.vy = 0;
            piece->place.vz = task->step.vz;
            for (i = 0; i < 5; i++) {
                piece = &effect_tasks[StartEffectTask(DrawSingleMortarRing)];
                piece->place.vx = task->step.vx;
                piece->place.vy = task->step.vy;
                piece->place.vz = task->step.vz;
                piece->place.vy = -(4 - i) * 80;
                piece->valueD = single_mortar_ring_widths[i];
                piece->step.vy = -(4 - i) * 10;
                piece->valueC = rand() % 0x1000;
            }
            PlayBattleSoundAtActor(250, task->target, 0);
        }
        if (task->frame == 35) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
        }
    }
}
