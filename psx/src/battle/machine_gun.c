/* The machine guns that units carry: the fire at the muzzle, its light, and the cartridges that fall to the ground. */
#include "actor_effects.h"

#define NO_CARTRIDGES 0x80
#define ON_THE_GROUND 2                 /* how often a cartridge hits the ground */

extern ModelDrawRequest cartridge_request;
extern SVECTOR gun_light_corner_0;
extern SVECTOR gun_light_corner_1;
extern SVECTOR gun_light_corner_2;
extern SVECTOR gun_light_corner_3;
extern MATRIX gun_light_matrix;
extern SVECTOR gun_light_turn;
extern MATRIX gun_fire_matrix;
extern ModelDrawRequest gun_fire_request;

/*
 * @routine battle 800D7368 DrawCartridgeCase
 * WHAT IT DOES: The task of a cartridge that flies out of a gun.
 * HOW: Draws it and moves it, with 30 a frame for its weight. When it hits the ground it jumps up again with a quarter
 *      of its speed and some chance, and raises a puff of dust.
 * Entry: nothing. Exit: nothing; the task ends when it hits the ground for the second time.
 */
void DrawCartridgeCase(void)
{
    ShotTask *task;
    MATRIX m;
    SVECTOR turn;

    task = &SHOT_TASKS[currentDrawTask];
    turn.vx = turn.vz = 0;
    turn.vy = task->turn;
    RotMatrixYXZ(&turn, &m);
    m.t[0] = task->place.vx;
    m.t[1] = task->place.vy;
    m.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix.m, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    battle_packet_pointer = DrawEffectModel(&cartridge_request, battle_frame->depths, 12, battle_packet_pointer);
    if (battle_paused == 0) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vy += 30;
        if (task->place.vy >= 0) {
            task->step.vy = (-task->step.vy >> 2) - (rand() & 0x1F);
            task->place.vy = -task->place.vy >> 2;
            task->step.vx = (task->step.vx >> 2) + (rand() & 0x1F) - 16;
            task->step.vz = (task->step.vz >> 2) + (rand() & 0x1F) - 16;
            if (++task->state == ON_THE_GROUND) {
                task->state = -1;
            }
            StartDustPuff(&task->place, 0x200, 0x400);
        }
    }
}

/*
 * @routine battle 800D751C DrawGunLight
 * WHAT IT DOES: The task of the light that a gun throws on the ground, for one frame.
 * HOW: A square on the ground, turned by chance, drawn with light added to what is there. State 1 makes it dim.
 * Entry: nothing. Exit: nothing; the task ends at once.
 */
void DrawGunLight(void)
{
    ShotTask *task;
    PsxTexturedQuad *quad;
    s32 depth;
    MATRIX m;
    s32 cue;
    s32 flag;

    task = &SHOT_TASKS[currentDrawTask];
    gun_light_turn.vy = rand() & 0x3FF;
    RotMatrixYXZ(&gun_light_turn, &gun_light_matrix);
    gun_light_matrix.t[0] = task->place.vx;
    gun_light_matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix.m, &gun_light_matrix, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    quad = battle_packet_pointer;
    depth = RotAverage4(&gun_light_corner_0, &gun_light_corner_1, &gun_light_corner_2, &gun_light_corner_3, &quad->point0, &quad->point1, &quad->point2,
                        &quad->point3, &cue, &flag);
    if (depth > 0) {
        quad->tag = 0x9000000;
        if (task->state == 0) {
            quad->colour = 0x2E808080;
        } else {
            quad->colour = 0x2E202020;
        }
        quad->palette = 0x78C7;
        quad->texturePage = 58;
        quad->uv0 = 0xC000;
        quad->uv1 = 0xC03F;
        quad->uv2 = 0xFF00;
        quad->uv3 = 0xFF3F;
        AddPrim(&battle_frame->depths[depth >> 2], quad);
        battle_packet_pointer = quad + 1;
    }
    task->state = -1;
}

/*
 * @routine battle 800D76B8 StartDimGunLight
 * WHAT IT DOES: Throws the dim light of a gun on the ground at a place. Nothing is known to call it.
 * HOW: Starts the task of the light with state 1.
 * Entry: the place. Exit: nothing.
 */
void StartDimGunLight(SVECTOR *place)
{
    ShotTask *light;

    light = &SHOT_TASKS[StartDrawTask(DrawGunLight)];
    light->place = *place;
    light->state = 1;
}

/*
 * @routine battle 800D7724 DrawGunFire
 * WHAT IT DOES: The task of the fire at the muzzle of a gun.
 * HOW: Draws it at the end of the gun, along the part of the unit that holds it, and starts the light on the ground: the
 *      muzzle's place on the screen is turned back into a place in the battle.
 * Entry: nothing. Exit: nothing; the task ends after one frame.
 */
void DrawGunFire(void)
{
    ShotTask *task;
    ShotTask *light;
    MATRIX m;

    task = &SHOT_TASKS[currentDrawTask];
    if (battle_paused == 0 && task->frame != 0) {
        task->state = -1;
    } else {
        gun_fire_matrix.t[2] = -task->gunLength;
        CompMatrix(&task->bone->m, &gun_fire_matrix, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        battle_packet_pointer = DrawEffectModel(&gun_fire_request, battle_frame->depths, 12, battle_packet_pointer);
        if (battle_paused == 0) {
            light = &SHOT_TASKS[StartDrawTask(DrawGunLight)];
            light->place.vx = m.t[0] - battle_camera_matrix.m.t[0];
            light->place.vy = m.t[1] - battle_camera_matrix.m.t[1];
            light->place.vz = m.t[2] - battle_camera_matrix.m.t[2];
            TransposeMatrix(&battle_camera_matrix.m, &m);
            ApplyMatrixSV(&m, &light->place, &light->place);
            light->state = 0;
            task->frame++;
        }
    }
}

/*
 * @routine battle 800D7888 RunMachineGun
 * WHAT IT DOES: The task of a machine gun that fires.
 * HOW: After its delay it fires in every second frame. Each shot starts the fire at the muzzle and, unless the count of
 *      frames forbids it, a cartridge that flies to the side of the unit, with a puff of dust.
 * Entry: nothing. Exit: nothing; the task ends when its frames are over.
 */
void RunMachineGun(void)
{
    GunTask *gun;
    ShotTask *shot;
    s32 frame;
    MATRIX m;
    SVECTOR step;

    gun = &GUN_TASKS[currentDrawTask];
    if (battle_paused == 0) {
        frame = gun->frame;
        if (frame >= gun->startDelay) {
            frame -= gun->startDelay;
            if (frame < (s16)(gun->frames & ~NO_CARTRIDGES)) {
                if ((frame & 1) == 0) {
                    shot = &SHOT_TASKS[StartDrawTask(DrawGunFire)];
                    shot->actor = gun->actor;
                    shot->target = gun->target;
                    shot->bone = gun->bone;
                    shot->gunLength = gun->gunLength;
                    if ((gun->frames & NO_CARTRIDGES) == 0) {
                        shot = &SHOT_TASKS[StartDrawTask(DrawCartridgeCase)];
                        ViewMatrixToWorldPos(&gun->bone->m, &shot->place);
                        step.vx = -60 - (rand() & 0xF);
                        step.vy = (rand() & 0x1F) - 150;
                        step.vz = (rand() & 0xF) + 20;
                        RotMatrixYXZ(&battleModels[gun->actor].root.turn, &m);
                        ApplyMatrixSV(&m, &step, &shot->step);
                        shot->actor = gun->actor;
                        shot->state = 0;
                        shot->turn = battleModels[gun->actor].root.turn.vy;
                        StartDustPuff(&shot->place, 0x400, 0x800);
                    }
                }
            } else {
                gun->state = -1;
            }
        }
        gun->frame++;
    }
}

/*
 * @routine battle 800D7A88 StartMachineGun
 * WHAT IT DOES: Lets a unit fire a machine gun.
 * HOW: Starts the task of the gun and hands it its values.
 * Entry: the target, the unit, the part of the unit that holds the gun, the length of the gun, the frames to wait, the
 *        frames to fire (with 0x80 added, no cartridges fly). Exit: nothing.
 */
void StartMachineGun(s32 target, s32 actor, Node *bone, s32 gunLength, s32 startDelay, s32 frames)
{
    GunTask *gun;

    gun = &GUN_TASKS[StartDrawTask(RunMachineGun)];
    gun->target = target;
    gun->actor = actor;
    gun->bone = bone;
    gun->gunLength = gunLength;
    gun->startDelay = startDelay;
    gun->frames = frames;
}

/*
 * @routine battle 800D7B1C StartFirstMachineGun
 * WHAT IT DOES: Lets a unit fire its first gun.
 * HOW: The part that holds it and its length come from the unit's own values.
 * Entry: the target, the unit, the frames to wait, the frames to fire. Exit: nothing.
 */
void StartFirstMachineGun(s32 target, s32 actor, s32 startDelay, s32 frames)
{
    StartMachineGun(target, actor, &battleModels[actor].parts[battleModels[actor].bones[6]], battleModels[actor].scriptSteps[0],
                  startDelay, frames);
}

/*
 * @routine battle 800D7BA4 StartSecondMachineGun
 * WHAT IT DOES: Lets a unit fire its second gun. Nothing is known to call it.
 * HOW: As the first one, with the values next to those.
 * Entry: the target, the unit, the frames to wait, the frames to fire. Exit: nothing.
 */
void StartSecondMachineGun(s32 target, s32 actor, s32 startDelay, s32 frames)
{
    StartMachineGun(target, actor, &battleModels[actor].parts[battleModels[actor].bones[7]], battleModels[actor].scriptSteps[1],
                  startDelay, frames);
}

/*
 * @routine battle 800D7C2C StartBothMachineGuns
 * WHAT IT DOES: Lets a unit fire both its guns. Nothing is known to call it.
 * HOW: Starts one gun after the other in the same frame.
 * Entry: the target, the unit, the frames to wait, the frames to fire. Exit: nothing.
 */
void StartBothMachineGuns(s32 target, s32 actor, s32 startDelay, s32 frames)
{
    StartMachineGun(target, actor, &battleModels[actor].parts[battleModels[actor].bones[6]], battleModels[actor].scriptSteps[0],
                  startDelay, frames);
    StartMachineGun(target, actor, &battleModels[actor].parts[battleModels[actor].bones[7]], battleModels[actor].scriptSteps[1],
                  startDelay, frames);
}
