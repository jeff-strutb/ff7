/* Toy Soldiers of the slots of Cait Sith: six soldiers march up to the targets and fire. */
#include "../m_raise/spell_calls.h"

/* The place among the actors that the battle gives a creature of an effect. */
#define EFFECT_CREATURE 3

/* What a message to the battle asks for. */
#define MESSAGE_SHOW_CREATURE 1
#define MESSAGE_REMOVE_CREATURE 2

#define SOLDIERS 6

/* What a soldier's gun does; any other value is the left edge of its flash in the texture, with the frames it has shown added. */
#define GUN_DONE 0
#define GUN_WAITING 1

extern SpriteRectRequest toy_soldiers_flash_request;
extern s32 toy_soldiers_gun_states[];
extern s32 toy_soldiers_gun_places[];
extern MATRIX toy_soldiers_gun_matrix;
extern void *toy_soldiers_packet_pointer;
extern s32 toy_soldiers_targets;
extern s32 toy_soldiers_attacker;
extern SVECTOR toy_soldiers_target_middle;
extern SVECTOR toy_soldiers_attacker_middle;
extern MATRIX toy_soldiers_matrix;
extern MATRIX toy_soldiers_view_matrix;

extern s32 ratan2(s32 y, s32 x);
extern void StartHitMark(s32 actor, s32 mark);

/*
 * @routine m_tsol 801B007C DrawToySoldierFlashes
 * WHAT IT DOES: Draws the flashes of the soldiers' guns.
 * HOW: Every soldier fires once. In each of the first three frames a waiting gun goes off with a chance of one half, after that in any case. Its
 *      flash is one of six pictures, drawn for two frames at the soldier's place in the row. The task ends after five frames.
 * Entry: nothing; the matrix of the soldiers is in a global. Exit: the packet pointer moves on.
 */
void DrawToySoldierFlashes(void)
{
    MATRIX view;
    MovingEffectTask *task;
    s32 chance;
    s32 i;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &toy_soldiers_matrix, &toy_soldiers_view_matrix);
    i = 0;
    while (i < SOLDIERS) {
        if (toy_soldiers_gun_states[i] != GUN_DONE) {
            if (toy_soldiers_gun_states[i] == GUN_WAITING) {
                chance = rand() % 2;
                if (chance || task->frame >= 3) {
                    toy_soldiers_gun_states[i] = (rand() % 6 + 1) * 32;
                    i++;
                    continue;
                }
            } else {
                toy_soldiers_flash_request.u = toy_soldiers_gun_states[i] & ~0xF;
                toy_soldiers_gun_matrix.t[0] = toy_soldiers_gun_places[i];
                toy_soldiers_gun_matrix.t[1] = -50;
                toy_soldiers_gun_matrix.t[2] = -110;
                CompMatrix(&toy_soldiers_view_matrix, &toy_soldiers_gun_matrix, &view);
                SetRotMatrix(&toy_soldiers_gun_matrix);
                SetTransMatrix(&view);
                DRAW_SPRITE_RECT(&toy_soldiers_flash_request, toy_soldiers_packet_pointer);
                if (!battle_paused) {
                    toy_soldiers_gun_states[i]++;
                }
                if ((toy_soldiers_gun_states[i] & 0xF) >= 2) {
                    toy_soldiers_gun_states[i] = GUN_DONE;
                }
            }
        }
        i++;
    }
    if (task->frame >= 4) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tsol 801B02AC RunToySoldiers
 * WHAT IT DOES: Runs Toy Soldiers once their place is found.
 * HOW: Frame 4 puts the soldiers on the stage. From frame 26 to 38 they march, with three steps to hear. Frame 58 starts the flashes and the
 *      shots, frame 60 tells the battle of the hit on each target and shows a mark there, frame 70 takes the soldiers away. The task ends in
 *      frame 75.
 * Entry: nothing; the running task holds the soldiers' place with their angle in place.pad, and the step. Exit: the soldiers' place is
 *        changed, and with it the matrix for the flashes.
 */
void RunToySoldiers(void)
{
    MovingEffectTask *task;
    EffectMessage *message;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame == 4) {
            message = NewEffectMessage(MESSAGE_SHOW_CREATURE);
            *(SVECTOR *)&message->x = task->place;
            message->angle = task->place.pad;
        }
        if (task->frame >= 26 && task->frame < 39) {
            battleModels[EFFECT_CREATURE].place.vx += task->step.vx;
            battleModels[EFFECT_CREATURE].place.vz += task->step.vz;
            toy_soldiers_matrix.t[0] = battleModels[EFFECT_CREATURE].place.vx;
            toy_soldiers_matrix.t[1] = 0;
            toy_soldiers_matrix.t[2] = battleModels[EFFECT_CREATURE].place.vz;
        }
        if (task->frame == 28 || task->frame == 33 || task->frame == 38) {
            PlayEffectSound(32, GetSoundPan(&battleModels[EFFECT_CREATURE].place), 204);
        }
        if (task->frame == 58) {
            StartEffectTask(DrawToySoldierFlashes);
            PlayEffectSound(32, GetSoundPan(&battleModels[EFFECT_CREATURE].place), 454);
        }
        if (task->frame == 70) {
            NewEffectMessage(MESSAGE_REMOVE_CREATURE);
        }
        if (task->frame == 60) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & toy_soldiers_targets) {
                    ShowTargetHit(i);
                    StartHitMark(i, rand() % 2 * 256 | 0x29);
                }
            }
        }
        if (task->frame >= 75) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_tsol 801B04EC PlaceToySoldiers
 * WHAT IT DOES: Finds the place where the toy soldiers appear and the way they march.
 * HOW: A task that ends at once. They stand on the ground beside the attacker, 330 from its middle on the line to the middle of the targets,
 *      face along that line and march 45 a frame.
 * Entry: nothing; the targets and the attacker are in globals. Exit: the task that runs the soldiers; the turn and size of the flashes.
 */
void PlaceToySoldiers(void)
{
    SVECTOR turn;
    VECTOR scale;
    MovingEffectTask *task;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(toy_soldiers_attacker, battleModels[toy_soldiers_attacker].centerPart, &toy_soldiers_attacker_middle);
    GetTargetsCentre(toy_soldiers_targets, &toy_soldiers_target_middle);
    angle = ratan2(toy_soldiers_attacker_middle.vx - toy_soldiers_target_middle.vx, toy_soldiers_attacker_middle.vz - toy_soldiers_target_middle.vz);
    angle = 0x1000 - (angle + 0x800);
    task = &effect_tasks[StartEffectTask(RunToySoldiers)];
    task->place = toy_soldiers_attacker_middle;
    task->place.vx += -(rsin(angle) * 330 >> 12);
    task->place.vy = 0;
    task->place.vz += rcos(angle) * 330 >> 12;
    task->place.pad = 0x800 - angle;
    task->step.vx = -(rsin(angle) * 45 >> 12);
    task->step.vz = rcos(angle) * 45 >> 12;
    turn.vx = 0;
    turn.vy = 0x800 - angle;
    turn.vz = 0;
    RotMatrix(&turn, &toy_soldiers_matrix);
    scale.vx = scale.vy = scale.vz = 0x4000;
    ScaleMatrix(&toy_soldiers_matrix, &scale);
}
