/* The attack Kiengiri: a turning blade that flies from the attacker to the target. */
#include "../m_jibaku2/attack_calls.h"

extern u8 kiengiri_textures[];
extern s32 kiengiri_flash_animation;
extern MATRIX kiengiri_picture_screen_matrix;
extern SpriteFrameRequest kiengiri_flash_request;
extern s16 kiengiri_blade_fade;
extern ModelDrawRequest kiengiri_blade_request;
extern MATRIX kiengiri_picture_own_matrix;
extern void *kiengiri_packet_pointer;

extern void KiengiriPacketBufferTask(void);
extern void DrawKiengiriSpark(void);

/*
 * @routine m_kien 801B006C PlaceKiengiriPicture
 * WHAT IT DOES: Sets the matrix for a picture that has a place, a turn and a size of its own.
 * HOW: The place goes through the camera's matrix. The size, the camera's turn and the picture's turn are multiplied one after the other.
 * Entry: the place, the turn, the size. Exit: the matrix, which the geometry processor holds too.
 */
MATRIX *PlaceKiengiriPicture(SVECTOR *place, SVECTOR turn, s16 size)
{
    VECTOR unused;
    s32 flag;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(place, (VECTOR *)kiengiri_picture_screen_matrix.t, &flag);
    kiengiri_picture_screen_matrix.m[0][0] = kiengiri_picture_screen_matrix.m[1][1] = kiengiri_picture_screen_matrix.m[2][2] = size;
    MulMatrix(&kiengiri_picture_screen_matrix, &battle_camera_matrix);
    RotMatrixYXZ(&turn, &kiengiri_picture_own_matrix);
    MulMatrix(&kiengiri_picture_screen_matrix, &kiengiri_picture_own_matrix);
    SetRotMatrix(&kiengiri_picture_screen_matrix);
    SetTransMatrix(&kiengiri_picture_screen_matrix);
    return &kiengiri_picture_screen_matrix;
}

/*
 * @routine m_kien 801B013C DrawKiengiriFlash
 * WHAT IT DOES: Draws the flash at the attacker.
 * HOW: A sprite with a turn of its own, one picture for each frame. It ends after the last picture.
 * Entry: nothing; the running task holds place and turn. Exit: the packet pointer moves on.
 */
void DrawKiengiriFlash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceKiengiriPicture(&task->place, task->step, 0x1600);
    kiengiri_flash_request.frame = task->frame;
    kiengiri_packet_pointer = DrawEffectSpriteFrame(&kiengiri_flash_request, battle_frame->depths, 12, kiengiri_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= kiengiri_flash_animation) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kien 801B0308 DrawKiengiriBlade
 * WHAT IT DOES: Draws the blade on its way.
 * HOW: In twelve frames it tips over by a quarter of a circle and grows to a size that follows the attacker's body, turning all the time. After
 *      that it fades out, and it ends in frame 18.
 * Entry: nothing; the running task holds place and step, the direction in stepD and the attacker's number in stepC. Exit: the packet pointer moves
 *        on. It is declared to give a value back, but gives none.
 */
s32 DrawKiengiriBlade(void)
{
    MATRIX matrix;
    SVECTOR turn;
    VECTOR scale;
    MovingEffectTask *task;
    s16 grown;

    task = &effect_tasks[current_effect_task];
    grown = task->frame > 12 ? 12 : task->frame;
    turn.vx = grown * 0x400 / 12 + 0x400;
    turn.vy = task->stepD;
    turn.vz = -task->frame << 9;
    RotMatrixYXZ(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = (grown * 256 + 0x800) * BODY_RADIUS(task->stepC) / 600;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    kiengiri_blade_request.fade = kiengiri_blade_fade * 600;
    kiengiri_blade_request.flags = kiengiri_blade_fade ? DRAW_OWN_SHADE | DRAW_HALF_CLEAR : DRAW_OWN_SHADE;
    kiengiri_packet_pointer = DrawEffectModel(&kiengiri_blade_request, battle_frame->depths, 12, kiengiri_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        if (task->frame > 12) {
            kiengiri_blade_fade++;
        }
        task->frame++;
        if (task->frame == 18) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kien 801B055C RunKiengiri
 * WHAT IT DOES: Runs the attack against one target.
 * HOW: Frame 0 starts the flash 200 in front of the attacker, turned to the target. Frame 2 starts the blade, which is at the target in twelve
 *      frames. The frames 11 to 15 start two sprites each at the target. The hit comes in frame 16, and frame 40 is the end.
 * Entry: nothing; the running task holds the start in place, the target's middle in step, the target's number in valueC and the attacker's in
 *        stepC. Exit: nothing.
 */
void RunKiengiri(void)
{
    MATRIX matrix;
    SVECTOR way;
    SVECTOR unused;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *started;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(DrawKiengiriFlash)];
            started->step.vx = 0;
            started->step.vy = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            way.vx = way.vy = 0;
            way.vz = 200;
            RotMatrixYXZ(&started->step, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&way, &way, &flag);
            started->place.vx = task->place.vx + way.vx;
            started->place.vy = task->place.vy + way.vy;
            started->place.vz = task->place.vz + way.vz;
        }
        if (task->frame == 2) {
            started = &effect_tasks[StartEffectTask((void (*)(void))DrawKiengiriBlade)];
            started->place.vx = task->place.vx;
            started->place.vy = task->place.vy;
            started->place.vz = task->place.vz;
            started->step.vx = (task->step.vx - task->place.vx) / 12;
            started->step.vy = (task->step.vy - task->place.vy) / 12;
            started->step.vz = (task->step.vz - task->place.vz) / 12;
            started->stepD = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz) + 0x400;
            started->stepC = task->stepC;
        }
        if (task->frame == 16) {
            StartHitMarkScaled(task->valueC, 9, 0x1000);
            ShowTargetHit(task->valueC);
        }
        if (task->frame > 10 && task->frame < 16) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawKiengiriSpark)];
                GetActorBonePosition(task->valueC, battleModels[task->valueC].centerPart, &started->place);
                started->valueD = rand() % 6;
            }
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kien 801B087C StartKiengiriOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The blade comes from the ninth part in the attacker's list and goes to the middle of the target's body.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartKiengiriOnTarget(s32 target, s32 attacker)
{
    SVECTOR unused;
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunKiengiri)];
    GetActorBonePosition(attacker, actor_part_numbers[attacker].parts[8], &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->valueC = target;
    task->stepC = attacker;
}

/*
 * @routine m_kien 801B0948 StartKiengiriEffect
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task for the drawing memory, sends the pictures to the texture memory, starts one attack for each target with four frames between
 *      them, and plays the sound. Nothing is known to call it directly.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartKiengiriEffect(s32 targets, s32 attacker)
{
    StartEffectTask(KiengiriPacketBufferTask);
    EffectTexturesLoad(kiengiri_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartKiengiriOnTarget);
    PlayBattleSoundAtActor(103, attacker, 64);
}
