/* The timetable of Emerald Beam, the attack of Emerald Weapon. */
/* @build old late */
#include "emerald_beam.h"

#define DARK_STAGE 0x800
#define EYE_SPACE 256                   /* added to the reach of the body */
#define BALL_DISTANCE 240               /* from the eye along the beam */

/* The colour the stage fades to. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: how far it is faded */
} StageColour;

extern StageColour stage_colour_red;
extern s16 cameraShakeY;

/*
 * @routine m_wep3 801B16EC RunEmeraldBeam
 * WHAT IT DOES: The timetable of the attack.
 * HOW: Smoke rises around the eye in frames 6 to 40, three balls of light come in frame 14, the lines of light in frame 20 and the flash in frame 60.
 *      In every second frame from 64 to 94 a shot goes to a place around the middle of the targets. The camera shakes in frames 66 to 110. The stage
 *      goes dark from frame 20 on and comes back from frame 122 on. The hits are shown in frame 120 and the attack ends in frame 130. Nothing
 *      happens while the battle is paused.
 * Entry: nothing; the running task is the timetable: target is the number of the next shot's tail. Exit: tasks of the parts, the stage's colour and
 *        the shake of the camera.
 */
void RunEmeraldBeam(void)
{
    MovingEffectTask *task;
    MovingEffectTask *smoke;
    MovingEffectTask *made;
    s32 i, count, size, bit;
    s32 random;                 /* an angle, then a part of 1 */
    s32 way;                    /* a distance, then a speed */
    s16 level;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame < 64) {
            GetActorBonePosition(emerald_beam_user, actor_bodies[emerald_beam_user].eyePart, &emerald_beam_eye);
            emerald_beam_eye.pad = actor_bodies[emerald_beam_user].bodyRadius + EYE_SPACE;
            emerald_beam_direction.vx = emerald_beam_target_center.vx - emerald_beam_eye.vx;
            emerald_beam_direction.vy = emerald_beam_target_center.vy - emerald_beam_eye.vy;
            emerald_beam_direction.vz = emerald_beam_target_center.vz - emerald_beam_eye.vz;
            VectorNormal(&emerald_beam_direction, &emerald_beam_direction);
        }
        if (task->frame >= 6 && task->frame <= 40) {
            if (task->frame < 20) {
                count = 3;
            } else if (task->frame < 30) {
                count = 2;
            } else {
                count = 1;
            }
            size = 0x4CC;
            for (i = 0; i < count; i++) {
                smoke = &effect_tasks[StartEffectTask(DrawEmeraldBeamBubble)];
                random = rand() % 0x1000;
                way = emerald_beam_eye.pad / 3 * 2 + rand() % 100;
                smoke->place.vx = emerald_beam_eye.vx + (rcos(random) * way >> 12);
                smoke->place.vy = emerald_beam_eye.vy + (200 - rand() % 400);
                smoke->place.vz = emerald_beam_eye.vz + (rsin(random) * way >> 12);
                way = rand() % 90 + 90;
                smoke->step.vx = rcos(random) * way >> 12;
                smoke->step.vy = -(rand() % 20 + 26);
                smoke->step.vz = rsin(random) * way >> 12;
                random = rand() % 0x600 + 0xD00;
                smoke->valueC = size * random >> 12;
            }
        }
        if (task->frame == 14) {
            size = 0x14CC;
            emerald_ball_center.vx = emerald_beam_eye.vx + (emerald_beam_direction.vx * BALL_DISTANCE >> 12);
            emerald_ball_center.vy = emerald_beam_eye.vy + (emerald_beam_direction.vy * BALL_DISTANCE >> 12);
            emerald_ball_center.vz = emerald_beam_eye.vz + (emerald_beam_direction.vz * BALL_DISTANCE >> 12);
            for (i = 0; i < 3; i++) {
                made = &effect_tasks[StartEffectTask(DrawEmeraldBeamBall)];
                random = (rand() % 0x400 + 0x200) * i;
                way = 280 - rand() % 560;
                way += i * 70;
                made->place.vx = emerald_ball_center.vx + (rcos(random) * way >> 12);
                made->place.vy = emerald_ball_center.vy + -(rand() % 160 + 80);
                made->place.vz = emerald_ball_center.vz + (rsin(random) * way >> 12);
                random = rand() % 0x900 + 0xB00;
                made->step.vx = rand() % 0x1000;
                made->step.vy = rand() % 128 + 64;
                made->step.vz = made->step.vx >> 1;
                made->step.pad = rand() % 96 + 32;
                made->valueC = 0;
                made->stepC = size * random >> 12;
                made->target = rand() % 6;
                made->otherActor = rand() % 14 + 28;
                made->stepC = made->stepC / made->otherActor;
            }
        }
        if (task->frame == 20) {
            made = &effect_tasks[StartEffectTask(StartEmeraldBeamLines)];
            made->target = 0;
        }
        if (task->frame >= 64 && task->frame <= 94 && !(task->frame & 1)) {
            made = &effect_tasks[StartEffectTask(RunEmeraldBeamShot)];
            made->place = emerald_beam_target_center;
            made->place.vx += 2200 - rand() % 4400;
            made->place.vy = -(rand() % 700 + 150);
            made->place.vz += 1100 - rand() % 2200;
            made->target = task->target;
            task->target++;
            if (task->target >= SHOTS) {
                task->target = 0;
            }
        }
        if (task->frame == 60) {
            made = &effect_tasks[StartEffectTask(DrawEmeraldBeamFlash)];
            made->place = emerald_beam_eye;
            made->valueC = made->stepC = 0xAAA;
        }
        if (task->frame >= 66 && task->frame <= 110) {
            cameraShakeY = (task->frame & 1) * 80;
        }
        if (task->frame == 6) {
            PlayEffectSound(40, GetSoundPan(&emerald_beam_eye), 463);
        }
        if (task->frame == 44) {
            PlayEffectSound(40, GetSoundPan(&emerald_beam_eye), 120);
        }
        if (task->frame == 20) {
            PlayEffectSound(41, GetSoundPan(&emerald_beam_eye), 535);
        }
        if (task->frame < 20) {
            stage_colour_red.red = stage_colour_red.green = stage_colour_red.blue = 0;
            level = 0;
        } else if (task->frame >= 20 && task->frame < 60) {
            level = (task->frame - 20) * 51;
        } else if (task->frame >= 122) {
            level = DARK_STAGE - (task->frame - 122) * 256;
        } else {
            level = DARK_STAGE;
        }
        if (task->frame == 120) {
            for (i = 0; i < ACTORS; i++) {
                bit = 1 << i;
                if (emerald_beam_targets & bit) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 130) {
            cameraShakeY = 0;
            level = 0;
            task->state = -1;
        }
        stage_colour_red.level = level;
        task->frame++;
    }
}

/*
 * @routine m_wep3 801B21F8 PrepareEmeraldBeam
 * WHAT IT DOES: Starts the timetable of the attack.
 * HOW: Runs for one frame. It also finds the middle of the targets.
 * Entry: nothing; the targets are in the attack's globals. Exit: the timetable's task runs.
 */
void PrepareEmeraldBeam(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    task->state = -1;
    task = &effect_tasks[StartEffectTask(RunEmeraldBeam)];
    task->target = 0;
    GetTargetsCentre(emerald_beam_targets, &emerald_beam_target_center);
}
