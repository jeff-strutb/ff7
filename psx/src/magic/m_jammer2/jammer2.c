/* The enemy skill that throws two streams of pieces at all targets: its bursts, the pattern over the picture, its timetable and its start. */
#include "jammer2.h"

/*
 * @routine m_jammer2 801B008C DrawJammer2Spark
 * WHAT IT DOES: Draws one burst at a target and moves it on.
 * HOW: A sprite that faces the camera at one and a half times its size, a little nearer than it is. The task holds which of ten animations it is; it
 *      ends after that one's last picture.
 * Entry: nothing; the running task is the burst. Exit: the packet pointer moves on.
 */
void DrawJammer2Spark(void)
{
    MovingEffectTask *task;

    task = RUNNING;
    PlaceScaledBillboard(&task->place, 0x1800, -500);
    jammer2_spark_request.frame = task->frame;
    jammer2_spark_request.animation = jammer2_spark_animations[task->valueC];
    jammer2_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&jammer2_spark_request, battle_frame->depths, 12, jammer2_next_packet);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == jammer2_spark_animations[task->valueC]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jammer2 801B0324 DrawJammer2Pattern
 * WHAT IT DOES: Draws the pattern that lies over the whole picture.
 * HOW: A flat model far before the camera, turned by a quarter, that spins and gets taller. It gets bright in eight frames and dark from frame 23 on.
 *      The middle of the picture is moved to its real middle for it and put back.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void DrawJammer2Pattern(void)
{
    MATRIX matrix;
    MATRIX unused;
    SVECTOR turn;
    MovingEffectTask *task;

    task = RUNNING;
    ReadGeomOffset((s32 *)&jammer2_saved_center_x, (s32 *)&jammer2_saved_center_y);
    SetGeomOffset(160, 100);
    jammer2_pattern_scale.vy = task->frame * 300 + 0x2000;
    turn.vx = 0x400;
    turn.vy = task->frame << 5;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    ScaleMatrix(&matrix, &jammer2_pattern_scale);
    matrix.t[0] = 0;
    matrix.t[1] = 0;
    matrix.t[2] = 8000;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    jammer2_pattern_request.fade = 0x1000 - jammer2_pattern_brightness * (0x1000 / FULL_BRIGHTNESS);
    jammer2_next_packet = DrawEffectModel(&jammer2_pattern_request, battle_frame->depths, 12, jammer2_next_packet);
    SetGeomOffset(jammer2_saved_center_x, jammer2_saved_center_y);
    if (!battle_paused) {
        if (task->frame < 8) {
            jammer2_pattern_brightness++;
        }
        if (task->frame > 22) {
            jammer2_pattern_brightness--;
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_jammer2 801B06E4 RunJammer2
 * WHAT IT DOES: Runs the effect.
 * HOW: For 20 frames two pieces fly off in each frame, to reach the middle of the targets in 15, a little beside the straight way. The pattern
 *      starts in frame 30. In frame 54 a ring opens at each target with a sound, from frame 57 to 63 two bursts in each frame fly round each, and
 *      all are hit in frame 60. The stage gets light again at the end.
 * Entry: nothing; the running task counts the frames and holds the two places. Exit: the parts run as tasks.
 */
void RunJammer2(void)
{
    SVECTOR offset;
    SVECTOR turn;
    MATRIX matrix;
    s32 flag;
    MovingEffectTask *part;
    s16 burst;
    s16 i;
    s16 angle;
    MovingEffectTask *task;
    s16 burstAngle;

    task = RUNNING;
    if (!battle_paused) {
        if (task->frame < 20) {
            for (i = 0; i < 2; i++) {
                part = START(DrawJammer2Picture);
                part->place.vx = task->place.vx;
                part->place.vy = task->place.vy;
                part->place.vz = task->place.vz;
                part->step.vx = (task->step.vx - task->place.vx) / 15;
                part->step.vy = (task->step.vy - task->place.vy) / 15;
                part->step.vz = (task->step.vz - task->place.vz) / 15;
                angle = rand() % 0x1000;
                offset.vx = rcos(angle) * 100 >> 12;
                offset.vy = rsin(angle) * 100 >> 12;
                offset.vz = 0;
                turn.vx = turn.vz = 0;
                turn.vy = part->stepC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
                RotMatrixYXZ(&turn, &matrix);
                matrix.t[0] = part->step.vx;
                matrix.t[1] = part->step.vy;
                matrix.t[2] = part->step.vz;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&offset, &part->step, &flag);
                part->valueC = rand() % 7;
            }
        }
        if (task->frame == 30) {
            StartEffectTask(DrawJammer2Pattern);
        }
        if (task->frame == 54) {
            for (i = 0; i < ACTORS; i++) {
                if (jammer2_targets & 1 << i) {
                    part = START(DrawJammer2Burst);
                    GetActorBonePosition(i, battleModels[i].centerPart, &part->place);
                }
            }
            PlayBattleSoundAtActor(393, -1, 64);
        }
        if (task->frame > 56 && task->frame < 64) {
            for (i = 0; i < ACTORS; i++) {
                if (jammer2_targets & 1 << i) {
                    for (burst = 0; burst < 2; burst++) {
                        part = START(DrawJammer2Spark);
                        GetActorBonePosition(i, battleModels[i].centerPart, &part->place);
                        part->place.vx += rand() % 1200 - 600;
                        part->place.vy += rand() % 1200 - 600;
                        part->place.vz += rand() % 1200 - 600;
                        part->valueC = rand() % 10;
                        part->valueD = rand() % 3 * 0x800 + 0x1000;
                        burstAngle = rand() % 0x1000;
                        offset.vx = rcos(burstAngle) * 60 >> 12;
                        offset.vy = rsin(burstAngle) * 60 >> 12;
                        offset.vz = 0;
                        turn.vx = turn.vz = 0;
                        turn.vy = rand() % 0x1000;
                        RotMatrixYXZ(&turn, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&offset, &part->step, &flag);
                    }
                }
            }
        }
        if (task->frame == 60) {
            for (i = 0; i < ACTORS; i++) {
                if (jammer2_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 70) {
            FadeStageBrightness(0, 10);
            task->state = -1;
        }
    }
}

/*
 * @routine m_jammer2 801B0D8C StartJammer2Task
 * WHAT IT DOES: Starts the effect: its packets, its textures, its first sound and its timetable, and lets the stage go dark and green.
 * HOW: The pieces go from the part the caster throws from to the middle of all targets.
 * Entry: the targets, one bit for each actor; the caster. Exit: the running task.
 */
void StartJammer2Task(s32 targets, s32 caster)
{
    MovingEffectTask *task;

    StartEffectTask(Jammer2PacketBufferTask);
    jammer2_targets = targets;
    EffectTexturesLoad(jammer2_textures, 0, 0, 0);
    PlayBattleSoundAtActor(286, caster, 0);
    task = START(RunJammer2);
    GetActorBonePosition(caster, battleModels[caster].launchPart, &task->place);
    GetTargetsCentre(targets, &task->step);
    FadeStageBrightness(0xF00, 10);
    stage_colour_red = 0;
    stage_colour_green = 32;
    stage_colour_blue = 0;
}
