/* Meteodrive: Tifa takes the target from behind and throws it over her back onto the ground. */
#include "tifa.h"

#define PART_CARRYING 28                /* with the hand, the part the target hangs on */
#define SPLASHES 6

/* Two places in the battle's code where two blows leave values. Nothing known reads them. */
extern s16 model_faces_read;
extern s16 model_faces_drawn;
extern VECTOR meteodrive_upright;
extern VECTOR meteodrive_way_to_tifa;
extern VECTOR meteodrive_direction_to_tifa;
extern VECTOR meteodrive_way_to_grip;
extern VECTOR meteodrive_direction_to_grip;
extern VECTOR meteodrive_axis;

/* Takes the place a quarter of the way from the hand to the carrying part. */
#define FIND_GRIP(place) \
    place.vx = 0; \
    place.vy = 0; \
    place.vz = -100; \
    GetTifaBonePoint(&FIGHTERS[tifa_actor].parts[PART_HAND], &place, &tifa_fist); \
    GetActorBonePosition(tifa_actor, PART_CARRYING, &place); \
    tifa_fist.vx += (place.vx - tifa_fist.vx) / 4; \
    tifa_fist.vy += (place.vy - tifa_fist.vy) / 4; \
    tifa_fist.vz += (place.vz - tifa_fist.vz) / 4

/*
 * @routine m_tifa 801B5C74 CarryMeteodriveTargetTask
 * WHAT IT DOES: Carries the target of Meteodrive in Tifa's hands and turns it over.
 * HOW: Frame 0 keeps the target's place and finds the actors that stand at it. Frame 1 measures the angle from upright to the line between
 *      the target's ground and the part it is held by; the axis is turned round when Tifa stands on the other side. A fourteenth of the angle
 *      is added in each frame up to 14. The target then turns round the axis, and the part it is held by goes to the hands. All who stand
 *      with it follow. At frame 47 everything goes back.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void CarryMeteodriveTargetTask(void)
{
    SVECTOR place;
    SVECTOR turned;
    SVECTOR carried;
    MATRIX turn;
    MATRIX spare;               /* not used */
    MovingEffectTask *task;
    s32 i;
    s32 actor;                  /* in frame 1: above 0 when Tifa and the held part are on the same side */

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (!task->frame) {
            KEEP_TARGET_PLACE();
            FIGHTERS[task->valueC].root.turn.vy = FIGHTERS[task->valueC].homeFacing;
            FIND_FOLLOWERS(i);
        } else {
            if (task->frame == 1) {
                FIND_GRIP(place);
                GetActorBonePosition(task->valueC, FIGHTERS[task->valueC].heldPart, &target_top);
                meteodrive_upright.vx = 0;
                meteodrive_upright.vy = 0x1000;
                meteodrive_upright.vz = 0;
                meteodrive_way_to_grip.vx = 0;
                meteodrive_way_to_grip.vy = target_top.vy - target_own_place.vy;
                meteodrive_way_to_grip.vz = target_top.vz - target_own_place.vz;
                if (!meteodrive_way_to_grip.vz) {
                    meteodrive_way_to_grip.vz = -1;
                }
                VectorNormal(&meteodrive_way_to_grip, &meteodrive_direction_to_grip);
                i = AngleBetweenVectors(&meteodrive_direction_to_grip, &meteodrive_upright, &meteodrive_axis);
                meteodrive_way_to_tifa.vx = FIGHTERS[tifa_actor].root.place.vx - target_own_place.vx;
                meteodrive_way_to_tifa.vy = FIGHTERS[tifa_actor].root.place.vy;
                meteodrive_way_to_tifa.vz = FIGHTERS[tifa_actor].root.place.vz - target_own_place.vz;
                VectorNormal(&meteodrive_way_to_tifa, &meteodrive_direction_to_tifa);
                actor = meteodrive_way_to_tifa.vy * meteodrive_way_to_grip.vy + meteodrive_way_to_tifa.vz * meteodrive_way_to_grip.vz;
                if (actor <= 0) {
                    meteodrive_axis.vx = -meteodrive_axis.vx;
                    meteodrive_axis.vy = -meteodrive_axis.vy;
                    meteodrive_axis.vz = -meteodrive_axis.vz;
                    i = 0x1000 - i;
                    target_step.pad = 1;
                } else {
                    target_step.pad = 0;
                }
                task->step.vx = i / 14;
            }
            model_faces_read = target_top.vx;
            model_faces_drawn = FIGHTERS[task->valueC].root.place.vx;
            FIND_GRIP(place);
            target_step.vx = tifa_fist.vx - target_top.vx;
            target_step.vy = tifa_fist.vy - target_top.vy;
            target_step.vz = tifa_fist.vz - target_top.vz;
            if (task->frame < 15) {
                FIGHTERS[task->valueC].root.turn.vx += task->step.vx;
            }
            BuildAxisAngleMatrix(FIGHTERS[task->valueC].root.turn.vx, &turn, &meteodrive_axis);
            place.vx = target_top.vx - target_own_place.vx;
            place.vy = target_top.vy - target_own_place.vy;
            place.vz = target_top.vz - target_own_place.vz;
            ApplyMatrixSV(&turn, &place, &turned);
            carried.vx = target_own_place.vx + place.vx - turned.vx + target_step.vx;
            carried.vy = target_own_place.vy + place.vy - turned.vy + target_step.vy;
            carried.vz = target_own_place.vz + place.vz - turned.vz + target_step.vz;
            FIGHTERS[task->valueC].root.place = carried;
            MOVE_FOLLOWERS(i);
            if (task->frame >= 47) {
                PUT_TARGET_BACK();
                task->state = -1;
                PUT_FOLLOWERS_BACK(i, actor);
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_tifa 801B6938 DirectMeteodriveTask
 * WHAT IT DOES: The timetable of Meteodrive.
 * HOW: The routine that carries the target starts at frame 0. The blow falls at 42: a wave goes over the ground, and at 42 and 43 six
 *      splashes each show round the target, as wide as its body. The target is hit at 43 and the camera shakes until 46. The task ends at
 *      frame 47.
 * Entry: nothing; the running task counts the frames and has the target in valueC. Exit: nothing.
 */
void DirectMeteodriveTask(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    s32 radius;
    s32 width;
    s32 size;
    s32 amount;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (!task->frame) {
            made = &effect_tasks[StartEffectTask(CarryMeteodriveTargetTask)];
            made->valueC = task->valueC;
        }
        if (task->frame == 36) {
            PlayEffectSound(32, GetSoundPan(&tifa_fist), 231);
        }
        if (task->frame == 42) {
            i = FIGHTERS[task->valueC].bodyRadius + 320;
            made = &effect_tasks[StartEffectTask(GroundWaveEvenTask)];
            made->place = tifa_fist;
            made->place.vy = 0;
            made->step.vx = made->step.vy = i * 0x1000 / 3600;
            made->valueD = 10;
            made->stepD = 6;
            PlayEffectSound(32, GetSoundPan(&tifa_fist), 20);
        }
        if (task->frame >= 42 && task->frame <= 43) {
            radius = FIGHTERS[task->valueC].bodyRadius + 320;
            width = radius * 2;
            size = radius >> 1;
            if (size < 320) {
                size = 320;
            }
            for (i = 0; i < SPLASHES; i++) {
                made = &effect_tasks[StartEffectTask(SplashPictureTask)];
                made->place.vx = tifa_fist.vx + rand() % width - radius;
                made->place.vy = -(rand() % radius);
                made->place.vz = tifa_fist.vz + rand() % width - radius;
                amount = rand() % 0xA00 + 0x800;
                made->step.vx = size * 0x1000 / 256 * amount >> 12;
                made->valueD = 0;
            }
        }
        if (task->frame == 34) {
            StartFootDust(tifa_actor);
            StartTifaFootDust(1);
        }
        if (task->frame >= 43 && task->frame <= 46) {
            cameraShakeY.y = (task->frame & 1) * 160;
        }
        if (task->frame == 43) {
            ShowTargetHit(task->valueC);
        }
        if (task->frame >= 47) {
            cameraShakeY.y = 0;
            task->state = -1;
        }
        task->frame++;
    }
}
