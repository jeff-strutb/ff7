/* Meteor Strike: Tifa jumps up with the target and throws it down to the ground. */
#include "tifa.h"

/* What the battle keeps of an actor's weapon model. */
typedef struct {
    s16 turnY;                  /* 00 */
    u8 unk02[0x3E];             /* 02 */
} WeaponFrame;

extern s16 model_faces_read;
extern s16 model_faces_drawn;
extern WeaponFrame weapon_turns_z[];
extern s32 meteor_strike_wave_model[];
extern s32 meteor_strike_flame_model[];
extern s32 meteor_strike_pool_model[];
extern VECTOR meteor_strike_up;

extern void MeasureActorHeight(s32 actor, s16 *top, s16 *bottom);

/*
 * @routine m_tifa 801B7F28 MeteorStrikePoolTask
 * WHAT IT DOES: Draws the pool of light on the ground where the target lands.
 * HOW: A model, larger in each frame. The growth loses a sixth in each frame. It gets darker from the frame in stepD to the one in
 *      valueD, where it ends.
 * Entry: nothing; the running task has the place, the size in step.vx and its growth in step.vy. Exit: the packet pointer moves
 *        on.
 */
void MeteorStrikePoolTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->step.vx;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_REQUEST(meteor_strike_pool_model, DRAW_HALF_CLEAR, 128, 32);
    if (task->frame >= task->stepD) {
        REQUEST->fade = 128 - 128 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy / 6;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B8128 MeteorStrikeWaveTask
 * WHAT IT DOES: Draws a wave of light that rises round the target where it lands.
 * HOW: A model, larger in each frame and a quarter higher than wide. It turns round. The growth and the turning lose a sixth in each
 *      frame. It gets darker from the frame in stepD to the one in valueD, where it ends.
 * Entry: nothing; the running task has the place, the size in step.vx with its growth in step.vy, the turn in step.vz with its speed in
 *        step.pad, the palette in stepC. Exit: the packet pointer moves on.
 */
void MeteorStrikeWaveTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->step.vz;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->step.vx;
    scale.vy += task->step.vx >> 2;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    REQUEST->model = meteor_strike_wave_model;
    REQUEST->flags = DRAW_HALF_CLEAR;
    REQUEST->textureScroll = 0;
    REQUEST->fade = 128;
    REQUEST->texturePage = 32;
    REQUEST->palette = task->stepC;
    if (task->frame >= task->stepD) {
        REQUEST->fade = 128 - 128 / (task->valueD - task->stepD) * (task->frame - task->stepD);
    }
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->step.vx += task->step.vy;
        task->step.vy -= task->step.vy / 6;
        task->step.vz += task->step.pad;
        task->step.pad -= task->step.pad / 6;
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B8380 DrawMeteorStrikeFlameTask
 * WHAT IT DOES: Draws the flame in front of the target while it falls.
 * HOW: The flame points along the way to the target's own place and stands two thirds of its size ahead. Its palette changes in each frame.
 * Entry: nothing; the running task has the target in valueC, the size in step.vx and the last frame in valueD. Exit: the packet pointer moves
 *        on.
 */
void DrawMeteorStrikeFlameTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    MATRIX along;
    VECTOR scale;
    VECTOR way;
    VECTOR axis;
    SVECTOR place;
    MovingEffectTask *task;
    s32 amount;

    task = &effect_tasks[current_effect_task];
    place = FIGHTERS[task->valueC].root.place;
    way.vx = target_own_place.vx - FIGHTERS[task->valueC].root.place.vx;
    way.vy = target_own_place.vy - FIGHTERS[task->valueC].root.place.vy;
    way.vz = target_own_place.vz - FIGHTERS[task->valueC].root.place.vz;
    VectorNormal(&way, &way);
    amount = AngleBetweenVectors(&meteor_strike_up, &way, &axis);
    BuildAxisAngleMatrix(amount, &along, &axis);
    amount = task->step.vx / 3 * 2;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = place.vx + (amount * way.vx >> 12);
    matrix.t[1] = place.vy + (amount * way.vy >> 12) - target_top.vy + target_bottom.vy;
    matrix.t[2] = place.vz + (amount * way.vz >> 12);
    MulMatrix2(&along, &matrix);
    scale.vx = scale.vy = scale.vz = (task->step.vx << 12) / 840;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    REQUEST->model = meteor_strike_flame_model;
    REQUEST->flags = DRAW_HALF_CLEAR;
    REQUEST->textureScroll = 0;
    REQUEST->fade = 128;
    REQUEST->texturePage = 32;
    REQUEST->palette = (task->frame & 1) * 64;
    tifa_next_packet = DrawEffectModel(REQUEST, battle_frame->depths, 12, tifa_next_packet);
    if (task->frame >= task->valueD) {
        task->state = -1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B872C MoveMeteorStrikeTask
 * WHAT IT DOES: Moves the target and Tifa through Meteor Strike.
 * HOW: Frame 0 keeps the target's place, finds the actors that stand at it and takes the highest and the lowest point of all of them.
 *      Tifa goes up in frames 31 to 35 and comes down in 48 to 56. From frame 8 the target hangs at her hand, from 19 on it also turns
 *      with her. At 44 the way down is cut into five steps; it falls head first until 49, then lies on the ground and still turns a
 *      little. At frame 60 everything goes back.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void MoveMeteorStrikeTask(void)
{
    SVECTOR place;              /* in frame 0: the highest point in vx, the lowest in vz */
    SVECTOR spare;              /* not used */
    MovingEffectTask *task;
    s32 i;
    s32 actor;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (!task->frame) {
            MeasureActorHeight(task->valueC, &target_top.vy, &target_bottom.vy);
            tifa_place = FIGHTERS[tifa_actor].root.place;
            task->step.vz = 840;
            task->step.pad = 466;
            KEEP_TARGET_PLACE();
            FIND_FOLLOWERS(i);
            for (i = 0; i < follower_count; i++) {
                MeasureActorHeight(follower_actors[i], &place.vx, &place.vz);
                if (place.vx < target_top.vy) {
                    target_top.vy = place.vx;
                }
                if (place.vz > target_bottom.vy) {
                    target_bottom.vy = place.vz;
                }
            }
        } else {
            place.vx = 0;
            place.vy = 0;
            place.vz = -100;
            GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &place, &tifa_fist);
            if (task->frame >= 31) {
                if (task->frame < 36) {
                    FIGHTERS[tifa_actor].root.place.vy -= task->step.vz;
                    tifa_fist.vy -= task->step.vz;
                } else if (task->frame >= 48) {
                    if (task->frame < 57) {
                        FIGHTERS[tifa_actor].root.place.vy += task->step.pad;
                    }
                }
            }
            model_faces_read = target_own_place.vy;
            model_faces_drawn = target_bottom.vy;
            if (task->frame >= 8) {
                if (task->frame < 19) {
                    FIGHTERS[task->valueC].root.place = tifa_fist;
                    FIGHTERS[task->valueC].root.place.vy -= -target_own_place.vy + target_bottom.vy;
                } else if (task->frame <= 44) {
                    FIGHTERS[task->valueC].root.place = tifa_fist;
                    FIGHTERS[task->valueC].root.place.vy -= -target_own_place.vy + target_bottom.vy;
                    FIGHTERS[task->valueC].root.turn.vy = weapon_turns_z[tifa_actor].turnY;
                    if (task->frame == 30) {
                        FIGHTERS[task->valueC].root.place.vy -= task->step.vz;
                    }
                    if (task->frame == 44) {
                        task->place = FIGHTERS[task->valueC].root.place;
                        task->place.vy -= target_bottom.vy;
                        target_step.vx = (target_own_place.vx - FIGHTERS[task->valueC].root.place.vx) / 5;
                        target_step.vy = -FIGHTERS[task->valueC].root.place.vy / 5;
                        target_step.vz = (target_own_place.vz - FIGHTERS[task->valueC].root.place.vz) / 5;
                    }
                } else if (task->frame < 50) {
                    task->place.vx += target_step.vx;
                    task->place.vy += target_step.vy;
                    task->place.vz += target_step.vz;
                    FIGHTERS[task->valueC].root.place = task->place;
                    FIGHTERS[task->valueC].root.place.vy += target_top.vy + target_bottom.vy;
                    FIGHTERS[task->valueC].root.turn.vx = 0x800;
                } else {
                    FIGHTERS[task->valueC].root.place = target_own_place;
                    FIGHTERS[task->valueC].root.place.vy = target_top.vy;
                    FIGHTERS[task->valueC].root.turn.vx = 0x800;
                    FIGHTERS[task->valueC].root.turn.vy += (60 - task->frame) << 7;
                }
            }
            MOVE_FOLLOWERS(i);
            if (task->frame >= 60) {
                FIGHTERS[tifa_actor].root.place.vy = tifa_place.vy;
                PUT_TARGET_BACK();
                PUT_FOLLOWERS_BACK(i, actor);
                task->state = -1;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B96B4 DirectMeteorStrikeTask
 * WHAT IT DOES: The timetable of Meteor Strike.
 * HOW: The routine that moves both starts at frame 0; sounds follow at 9 and 31. At 45 the flame starts, its size by the target's radius. The
 *      target lands at 50: two waves that turn opposite ways and the pool start with a sound. In every other frame up to 59 a ring starts
 *      over the ground, each higher and as a rule narrower. The camera shakes from 49 to 56, the target is hit at 55, and the task ends
 *      at frame 60.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void DirectMeteorStrikeTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    s32 amount;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (!task->frame) {
            made = &effect_tasks[StartEffectTask(MoveMeteorStrikeTask)];
            made->valueC = task->valueC;
        }
        if (task->frame == 9) {
            PlayEffectSound(32, GetSoundPan(&tifa_fist), 21);
        } else if (task->frame == 31) {
            PlayEffectSound(32, GetSoundPan(&tifa_fist), 33);
        }
        if (task->frame == 45) {
            made = &effect_tasks[StartEffectTask(DrawMeteorStrikeFlameTask)];
            amount = FIGHTERS[task->valueC].bodyRadius + 680;
            if (amount > 1900) {
                amount = 1900;
            }
            made->step.vx = task->step.vx = amount;
            made->valueC = task->valueC;
            made->valueD = 5;
        }
        if (task->frame == 50) {
            made = &effect_tasks[StartEffectTask(MeteorStrikeWaveTask)];
            made->place = target_own_place;
            made->place.vy = 0;
            made->step.vx = made->step.vy = (task->step.vx << 12) / 2700;
            made->step.vz = rand() % 0x1000;
            made->step.pad = rand() % 180 + 262;
            made->stepC = 0;
            made->valueD = 18;
            made->stepD = 12;
            made = &effect_tasks[StartEffectTask(MeteorStrikeWaveTask)];
            made->place = target_own_place;
            made->place.vy = 0;
            made->step.vx = made->step.vy = (task->step.vx << 12) / 3300;
            made->step.vz = rand() % 0x1000;
            made->step.pad = -(rand() % 180 + 262);
            made->stepC = 64;
            made->valueD = 18;
            made->stepD = 12;
            made = &effect_tasks[StartEffectTask(MeteorStrikePoolTask)];
            made->place = target_own_place;
            made->place.vy = 0;
            made->step.vx = made->step.vy = (task->step.vx << 12) / 3390;
            made->valueD = 18;
            made->stepD = 12;
            PlayEffectSound(32, GetSoundPan(&target_own_place), 250);
        }
        if (task->frame >= 50 && task->frame <= 60 && task->frame & 1) {
            made = &effect_tasks[StartEffectTask(GroundWaveSlowingTask)];
            made->place.vx = target_own_place.vx;
            made->place.vz = target_own_place.vz;
            amount = (task->frame - 50) * (rand() % 55 + 190) + 290;
            made->place.vy = -(task->step.vx * amount / 800);
            amount = rand() % 300 + 220 + (task->frame - 50) * (rand() % 25);
            made->step.vx = made->step.vy = (task->step.vx << 12) / amount / 4;
            made->step.pad = 5;
            made->valueD = 10;
            made->stepD = 4;
        }
        if (task->frame == 28 || task->frame == 58) {
            StartFootDust(tifa_actor);
            StartTifaFootDust(1);
            StartTifaFootDust(0);
        }
        if (task->frame >= 49 && task->frame <= 56) {
            cameraShakeY.y = (task->frame & 1) * 250;
        }
        if (task->frame == 55) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 60) {
            cameraShakeY.y = 0;
            task->state = -1;
        }
        task->frame++;
    }
}
