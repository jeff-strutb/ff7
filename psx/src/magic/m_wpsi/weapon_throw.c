/* The weapons of Cid when they are thrown: in a bow, straight, or through the target with two bands of light. */
#include "spirit_lance.h"

#define EFFECT_SOUND 32

/*
 * @routine m_wpsi 801B1274 DrawCidArcWeapon
 * WHAT IT DOES: Moves and draws a spear of Cid that flies in a bow and stays in the target.
 * HOW: For 10 frames the spear moves and its height follows half a sine wave, higher the more the target stands to the side of the thrower. It is
 *      turned along the way it went since the last frame and drawn 420 units back along its own length. From frame 22 on it fades, and the task ends
 *      on frame 30. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on.
 */
void DrawCidArcWeapon(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 rise;
    s32 factor;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    angle = AngleBetweenVectors(&cid_throw_facing, &cid_throw_direction, &axis);
    factor = angle / 190 + 1;
    rise = (rsin(BOW(weapon)) * -300 >> 12) * factor;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy + rise;
    matrix.t[2] = weapon->place.vz;
    way.vx = matrix.t[0] - cid_throw_last_place.vx;
    way.vy = matrix.t[1] - cid_throw_last_place.vy;
    way.vz = matrix.t[2] - cid_throw_last_place.vz;
    VectorNormal(&way, &way);
    angle = AngleBetweenVectors(&cid_throw_model_axis, &way, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    if (!battle_paused && weapon->frame < 10) {
        cid_throw_last_place.vx = matrix.t[0];
        cid_throw_last_place.vy = matrix.t[1];
        cid_throw_last_place.vz = matrix.t[2];
    }
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 420;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = cid_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 22) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 22) * 512;
    }
    SetFarColor(0, 0, 0);
    cid_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, cid_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        if (weapon->frame < 10) {
            weapon->place.vx += weapon->step.vx;
            weapon->place.vy += weapon->step.vy;
            weapon->place.vz += weapon->step.vz;
            BOW(weapon) += BOW_STEP(weapon);
        }
        weapon->frame++;
    }
}

/*
 * @routine m_wpsi 801B15DC DrawCidStraightWeapon
 * WHAT IT DOES: Moves and draws a weapon of Cid that flies straight to the target and stays there.
 * HOW: Moves for 5 frames only. The model is turned from its own long axis to the direction of the throw and drawn 420 units back along its own
 *      length. From frame 22 on it fades, and the task ends on frame 30. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on.
 */
void DrawCidStraightWeapon(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&cid_throw_model_axis, &cid_throw_direction, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 420;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = cid_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 22) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 22) * 512;
    }
    SetFarColor(0, 0, 0);
    cid_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, cid_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        if (weapon->frame < 5) {
            weapon->place.vx += weapon->step.vx;
            weapon->place.vy += weapon->step.vy;
            weapon->place.vz += weapon->step.vz;
        }
        weapon->frame++;
    }
}

/*
 * @routine m_wpsi 801B1834 DrawSpiritLance
 * WHAT IT DOES: Moves and draws the Spirit Lance and notes its way for the two trails.
 * HOW: The lance keeps its speed. The model is turned from its own long axis to the direction of the throw and drawn 420 units back along its own
 *      length. From frame 12 on it fades slowly, and the task ends on frame 30. In each frame the present place becomes the last one before the
 *      new place is stored. While the battle is paused it is drawn but does not move.
 * Entry: nothing; the running task is the weapon. Exit: the packet pointer moves on, the places of the lance are kept.
 */
void DrawSpiritLance(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *weapon;
    ModelDrawRequest *request;
    s32 angle;

    weapon = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = weapon->place.vx;
    matrix.t[1] = weapon->place.vy;
    matrix.t[2] = weapon->place.vz;
    angle = AngleBetweenVectors(&cid_throw_model_axis, &cid_throw_direction, &axis);
    BuildAxisAngleMatrix(angle, &tilt, &axis);
    MulMatrix2(&tilt, &matrix);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    way.vx = 0;
    way.vy = 0;
    way.vz = 420;
    ApplyMatrixLV(&matrix, &way, &way);
    matrix.t[0] += way.vx;
    matrix.t[1] += way.vy;
    matrix.t[2] += way.vz;
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)0x1F800000;
    request->model = cid_throw_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (weapon->frame >= 12) {
        request->flags |= DRAW_HALF_CLEAR;
        request->fade = (weapon->frame - 12) * 227;
    }
    SetFarColor(0, 0, 0);
    cid_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, cid_packet_pointer);
    if (weapon->frame >= END_FRAME) {
        weapon->state = -1;
    }
    if (!battle_paused) {
        weapon->place.vx += weapon->step.vx;
        weapon->place.vy += weapon->step.vy;
        weapon->place.vz += weapon->step.vz;
        cid_throw_last_place = spirit_lance_place;
        spirit_lance_place = weapon->place;
        weapon->frame++;
    }
}

/*
 * @routine m_wpsi 801B1ADC RunCidArcFlight
 * WHAT IT DOES: Runs the throw of a spear of Cid that flies in a bow and stays in the target.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 10 frames to the target. The hit shows with its sound
 *      on frame 11, and the task ends on frame 30. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunCidArcFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            cid_throw_direction.vx = cid_throw_target_place.vx - cid_throw_start_place.vx;
            cid_throw_direction.vy = cid_throw_target_place.vy - cid_throw_start_place.vy;
            cid_throw_direction.vz = cid_throw_target_place.vz - cid_throw_start_place.vz;
            distance = VectorNormal(&cid_throw_direction, &cid_throw_direction);
            speed = SquareRoot0(distance) / 10;
            weapon = &effect_tasks[StartEffectTask(DrawCidArcWeapon)];
            weapon->place = cid_throw_start_place;
            weapon->step.vx = speed * cid_throw_direction.vx >> 12;
            weapon->step.vy = speed * cid_throw_direction.vy >> 12;
            weapon->step.vz = speed * cid_throw_direction.vz >> 12;
            BOW(weapon) = BOW_STEP(weapon) = 204;
            cid_throw_last_place.vx = weapon->place.vx - weapon->step.vx;
            cid_throw_last_place.vy = weapon->place.vy - weapon->step.vy;
            cid_throw_last_place.vz = weapon->place.vz - weapon->step.vz;
        }
        if (throw->frame == 11) {
            ShowTargetHit(cid_throw_target);
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&cid_throw_target_place), 342);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpsi 801B1D20 RunCidStraightFlight
 * WHAT IT DOES: Runs the throw of a weapon of Cid that flies straight and stays in the target.
 * HOW: On the first frame it works out direction and speed and starts the weapon, which needs 5 frames to the target. The hit shows with its sound
 *      on frame 5, and the task ends on frame 30. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunCidStraightFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 speed;
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            cid_throw_direction.vx = cid_throw_target_place.vx - cid_throw_start_place.vx;
            cid_throw_direction.vy = cid_throw_target_place.vy - cid_throw_start_place.vy;
            cid_throw_direction.vz = cid_throw_target_place.vz - cid_throw_start_place.vz;
            distance = VectorNormal(&cid_throw_direction, &cid_throw_direction);
            speed = SquareRoot0(distance) / 5;
            weapon = &effect_tasks[StartEffectTask(DrawCidStraightWeapon)];
            weapon->place = cid_throw_start_place;
            weapon->step.vx = speed * cid_throw_direction.vx >> 12;
            weapon->step.vy = speed * cid_throw_direction.vy >> 12;
            weapon->step.vz = speed * cid_throw_direction.vz >> 12;
        }
        if (throw->frame == 5) {
            ShowTargetHit(cid_throw_target);
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&cid_throw_target_place), 342);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpsi 801B1F10 RunSpiritLanceFlight
 * WHAT IT DOES: Runs the throw of the Spirit Lance, which goes through the target with two bands of light behind it.
 * HOW: On the first frame it works out direction and speed and starts the weapon. The lance covers three sevenths of the way in a frame and does not
 *      stop. Starts two trails that lie on opposite sides of the lance, half a circle apart, and sets their colours, turn and width. The hit shows
 *      with its sound on frame 6, and the task ends on frame 30. It halts while the battle is paused.
 * Entry: nothing; the running task counts the frames. Exit: the direction of the throw.
 */
void RunSpiritLanceFlight(void)
{
    VECTOR spare;               /* never used; the original keeps room for it */
    MovingEffectTask *throw;
    MovingEffectTask *weapon;
    s32 number;                 /* the speed, then which trail */
    s32 distance;

    throw = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (throw->frame == 0) {
            cid_throw_direction.vx = cid_throw_target_place.vx - cid_throw_start_place.vx;
            cid_throw_direction.vy = cid_throw_target_place.vy - cid_throw_start_place.vy;
            cid_throw_direction.vz = cid_throw_target_place.vz - cid_throw_start_place.vz;
            distance = VectorNormal(&cid_throw_direction, &cid_throw_direction);
            number = SquareRoot0(distance) * 3 / 7;
            weapon = &effect_tasks[StartEffectTask(DrawSpiritLance)];
            weapon->place = cid_throw_start_place;
            weapon->step.vx = number * cid_throw_direction.vx >> 12;
            weapon->step.vy = number * cid_throw_direction.vy >> 12;
            weapon->step.vz = number * cid_throw_direction.vz >> 12;
            spirit_lance_place = weapon->place;
            cid_throw_last_place.vx = weapon->place.vx - weapon->step.vx;
            cid_throw_last_place.vy = weapon->place.vy - weapon->step.vy;
            cid_throw_last_place.vz = weapon->place.vz - weapon->step.vz;
            number = 0;
            weapon = &effect_tasks[StartEffectTask(DrawSpiritLanceTrail)];
            weapon->target = number;
            spirit_lance_trail_looks[number].brightRed = 128;
            spirit_lance_trail_looks[number].brightGreen = 128;
            spirit_lance_trail_looks[number].brightBlue = 128;
            spirit_lance_trail_looks[number].darkColour.r = 4;
            spirit_lance_trail_looks[number].darkColour.g = 4;
            spirit_lance_trail_looks[number].darkColour.b = 4;
            spirit_lance_trail_looks[number].startRoll = 0;
            spirit_lance_trail_looks[number].rollStep = -300;
            spirit_lance_trail_looks[number].sectionRoll = 96;
            spirit_lance_trail_looks[number].startOffset = 0;
            spirit_lance_trail_looks[number].sectionOffset = -32;
            spirit_lance_trail_looks[number].startWidth = 8;
            spirit_lance_trail_looks[number].sectionWidth = 8;
            spirit_lance_trail_looks[number].backShift = -400;
            number = 1;
            weapon = &effect_tasks[StartEffectTask(DrawSpiritLanceTrail)];
            weapon->target = number;
            spirit_lance_trail_looks[number].brightRed = 128;
            spirit_lance_trail_looks[number].brightGreen = 128;
            spirit_lance_trail_looks[number].brightBlue = 128;
            spirit_lance_trail_looks[number].darkColour.r = 4;
            spirit_lance_trail_looks[number].darkColour.g = 4;
            spirit_lance_trail_looks[number].darkColour.b = 4;
            spirit_lance_trail_looks[number].startRoll = 0x800;
            spirit_lance_trail_looks[number].rollStep = -300;
            spirit_lance_trail_looks[number].sectionRoll = 96;
            spirit_lance_trail_looks[number].startOffset = 0;
            spirit_lance_trail_looks[number].sectionOffset = -32;
            spirit_lance_trail_looks[number].startWidth = 8;
            spirit_lance_trail_looks[number].sectionWidth = 8;
            spirit_lance_trail_looks[number].backShift = -400;
        }
        if (throw->frame == 6) {
            ShowTargetHit(cid_throw_target);
            PlayEffectSound(EFFECT_SOUND, GetSoundPan(&cid_throw_target_place), 342);
        }
        if (throw->frame >= END_FRAME) {
            throw->state = -1;
        }
        throw->frame++;
    }
}

/*
 * @routine m_wpsi 801B22E4 BeginCidWeaponFlight
 * WHAT IT DOES: First step of the throw: takes the places of thrower and target and starts the task for the way the weapon flies.
 * HOW: Both places are the body parts that effects are aimed at. The turn of the thrower is kept beside its place and gives the direction it faces.
 *      Motion 0 is the flight in a bow, motion 1 the straight one, motion 2 the one with two trails. The trails are emptied at the end. It runs once.
 * Entry: nothing. Exit: the places, the direction the thrower faces.
 */
void BeginCidWeaponFlight(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    GetActorBonePosition(cid_throw_target, battleModels[cid_throw_target].centerPart, &cid_throw_target_place);
    GetActorBonePosition(cid_throw_thrower, battleModels[cid_throw_thrower].centerPart, &cid_throw_start_place);
    cid_throw_start_place.pad = ACTOR_BODIES[cid_throw_thrower].turn.vy;
    turn.vx = 0;
    turn.vy = cid_throw_start_place.pad;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ApplyMatrixLV(&matrix, &cid_throw_model_axis, &cid_throw_facing);
    switch (cid_throw_motion) {
    case 0:
        task = &effect_tasks[StartEffectTask(RunCidArcFlight)];
        break;
    case 1:
        task = &effect_tasks[StartEffectTask(RunCidStraightFlight)];
        break;
    case 2:
        task = &effect_tasks[StartEffectTask(RunSpiritLanceFlight)];
        break;
    }
    task->target = 0;
    ClearSpiritLanceTrails();
}
