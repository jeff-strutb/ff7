/* The twin mortar, an attack of an enemy: two guns fire and two shells burst at the target. */
#include "../m_hado/attack_effects.h"

extern s32 twin_mortar_cloud_model[];
extern s32 twin_mortar_cover_model[];
extern s32 twin_mortar_ring_model[];
extern s32 twin_mortar_flash_model[];
extern s32 twin_mortar_muzzle_frames;
extern SpriteFrameRequest twin_mortar_muzzle_request;
extern TintedSpriteRequest twin_mortar_fragment_request;
extern SpriteAnimation *twin_mortar_fragment_animations[];
extern ModelDrawRequest twin_mortar_ring_request;
extern ModelDrawRequest twin_mortar_blast_request;
extern s16 twin_mortar_ring_widths[];
extern void *twin_mortar_packet_pointer;

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);

/*
 * @routine m_hakugek1 801B04C8 DrawTwinMortarMuzzle
 * WHAT IT DOES: Draws the fire at a muzzle.
 * HOW: The sprite is turned along the line of fire, tilted by an eighth of a turn and played frame by frame. Ends after its last frame.
 * Entry: nothing; in the running task step is the turn. Exit: the packet pointer moves on.
 */
void DrawTwinMortarMuzzle(void)
{
    MATRIX world;
    MATRIX turned;
    s32 flag;
    MovingEffectTask *task;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        world.m[i][0] = world.m[i][1] = world.m[i][2] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)world.t, &flag);
    world.m[0][0] = world.m[1][1] = world.m[2][2] = 0x3000;
    MulMatrix(&world, &battle_camera_matrix);
    RotMatrixYXZ(&task->step, &turned);
    MulMatrix(&world, &turned);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    twin_mortar_muzzle_request.frame = task->frame;
    twin_mortar_packet_pointer = DrawEffectSpriteFrame(&twin_mortar_muzzle_request, battle_frame->depths, 12, twin_mortar_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == twin_mortar_muzzle_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakugek1 801B062C DrawTwinMortarFragment
 * WHAT IT DOES: Moves and draws one fragment of a shell.
 * HOW: It faces the camera, spins by 512 a frame and falls, faster by 20 a frame. stepC picks one of nine pictures, three of each of three
 *      sprites; the first two sprites are the same one. Fades from frame 13 on and ends at 20.
 * Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawTwinMortarFragment(void)
{
    MATRIX turned;
    MATRIX world;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *task;
    s16 light;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        world.m[0][i] = world.m[1][i] = world.m[2][i] = 0;
    }
    light = task->frame < 12 ? 8 : 20 - task->frame;
    turn.vx = turn.vy = 0;
    turn.vz = task->valueC;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)world.t, &flag);
    world.m[0][0] = world.m[1][1] = world.m[2][2] = 0x2000;
    RotMatrixYXZ(&turn, &turned);
    MulMatrix(&world, &turned);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    twin_mortar_fragment_request.frame = task->stepC % 3;
    twin_mortar_fragment_request.animation = twin_mortar_fragment_animations[task->stepC / 3];
    twin_mortar_fragment_request.colour.r = twin_mortar_fragment_request.colour.g = twin_mortar_fragment_request.colour.b = light << 4;
    battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&twin_mortar_fragment_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vy += 20;
        task->valueC += 512;
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakugek1 801B0878 DrawTwinMortarRing
 * WHAT IT DOES: Draws one ring of the burst.
 * HOW: Gets wider by 512 a frame, turns, rises, the highest one the fastest, and fades. Ends at 20.
 * Entry: nothing; in the running task valueD is the width, valueC the angle. Exit: the packet pointer moves on.
 */
void DrawTwinMortarRing(void)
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
    SetFarColor(0, 0, 0);
    twin_mortar_ring_request.fade = task->frame * 200;
    twin_mortar_packet_pointer = DrawEffectModel(&twin_mortar_ring_request, battle_frame->depths, 12, twin_mortar_packet_pointer);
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
 * @routine m_hakugek1 801B09F0 DrawTwinMortarBlast
 * WHAT IT DOES: Draws the blast of a shell on the ground.
 * HOW: Four models that grow and turn: a cloud, a ring that grows faster, a cover over the cloud and the flash of the impact. Cloud and ring get
 *      darker by 6 a frame, the other two go to the far colour. Ends at 20.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawTwinMortarBlast(void)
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
    SetFarColor(0, 0, 0);
    twin_mortar_blast_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    twin_mortar_blast_request.model = twin_mortar_cloud_model;
    twin_mortar_blast_request.fade = 128 - task->frame * 6;
    twin_mortar_packet_pointer = DrawEffectModel(&twin_mortar_blast_request, battle_frame->depths, 12, twin_mortar_packet_pointer);
    RotMatrixYXZ(&turn, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 320 + 0x800;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = 0;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    twin_mortar_blast_request.flags = DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    twin_mortar_blast_request.model = twin_mortar_ring_model;
    twin_mortar_blast_request.fade = 128 - task->frame * 6;
    twin_mortar_packet_pointer = DrawEffectModel(&twin_mortar_blast_request, battle_frame->depths, 12, twin_mortar_packet_pointer);
    RotMatrixYXZ(&turn, &world);
    scale.vx = scale.vy = scale.vz = task->frame * 240 + 0x600;
    ScaleMatrix(&world, &scale);
    world.t[0] = task->place.vx;
    world.t[1] = 0;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    twin_mortar_blast_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    twin_mortar_blast_request.model = twin_mortar_cover_model;
    twin_mortar_blast_request.fade = task->frame * 48 + 0xC00;
    twin_mortar_packet_pointer = DrawEffectModel(&twin_mortar_blast_request, battle_frame->depths, 12, twin_mortar_packet_pointer);
    twin_mortar_blast_request.flags = DRAW_OWN_SHADE | DRAW_BOTH_SIDES | DRAW_HALF_CLEAR;
    twin_mortar_blast_request.model = twin_mortar_flash_model;
    twin_mortar_blast_request.fade = task->frame * 96;
    twin_mortar_packet_pointer = DrawEffectModel(&twin_mortar_blast_request, battle_frame->depths, 12, twin_mortar_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hakugek1 801B0D84 RunTwinMortar
 * WHAT IT DOES: Runs the twin mortar on one target frame by frame.
 * HOW: Frame 0 shows the fire at both muzzles, which are two body parts of the attacker. The shell itself is not seen. Frame 20 brings two
 *      bursts, 800 to both sides of the target, each with 24 fragments, a blast and five rings over each other, the lowest the widest. Frame
 *      35 tells the battle of the hit; the task ends at 45.
 * Entry: nothing; the running task has the attacker's middle as place, the target's as step, and both actors. Exit: nothing.
 */
void RunTwinMortar(void)
{
    SVECTOR burst;
    SVECTOR unusedTurn;
    MATRIX unusedMatrix;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;
    s16 side;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            angle = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece = &effect_tasks[StartEffectTask(DrawTwinMortarMuzzle)];
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].attachPart11, &piece->place);
            piece->step.vx = 0;
            piece->step.vy = angle + 0x400;
            piece->step.vz = -512;
            piece = &effect_tasks[StartEffectTask(DrawTwinMortarMuzzle)];
            GetActorBonePosition(task->otherActor, battleModels[task->otherActor].attachPart12, &piece->place);
            piece->step.vx = 0;
            piece->step.vy = angle + 0x400;
            piece->step.vz = -512;
        }
        if (task->frame == 20) {
            for (side = 0; side < 2; side++) {
                burst.vx = task->step.vx + (rcos(side * 0x800 + 512) * 800 >> 12);
                burst.vy = task->step.vy;
                burst.vz = task->step.vz + (rsin(side * 0x800 + 512) * 800 >> 12);
                for (i = 0; i < 24; i++) {
                    piece = &effect_tasks[StartEffectTask(DrawTwinMortarFragment)];
                    piece->place.vx = burst.vx + rand() % 400 - 200;
                    piece->place.vz = burst.vz + rand() % 400 - 200;
                    piece->place.vy = 0;
                    RandomPointOnSphere(-300, 50, &piece->step);
                    piece->stepC = rand() % 9;
                }
                piece = &effect_tasks[StartEffectTask(DrawTwinMortarBlast)];
                piece->place.vx = burst.vx;
                piece->place.vy = 0;
                piece->place.vz = burst.vz;
                for (i = 0; i < 5; i++) {
                    piece = &effect_tasks[StartEffectTask(DrawTwinMortarRing)];
                    piece->place.vx = burst.vx;
                    piece->place.vy = burst.vy;
                    piece->place.vz = burst.vz;
                    piece->place.vy = -(4 - i) * 80;
                    piece->valueD = twin_mortar_ring_widths[i];
                    piece->step.vy = -(4 - i) * 10;
                    piece->valueC = rand() % 0x1000;
                }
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

/*
 * @routine m_hakugek1 801B11B4 StartTwinMortarOnTarget
 * WHAT IT DOES: Starts the task of the twin mortar for one target and plays the sound of the shot.
 * HOW: The task keeps the middle of the attacker, where other tasks hold their step the middle of the target, and both actors.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartTwinMortarOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunTwinMortar)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
    task->otherActor = attacker;
    PlayBattleSoundAtActor(20, attacker, 0);
}
