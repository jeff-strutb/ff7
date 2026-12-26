/* The scripts of the battle camera. The eye and the target have a script each; three pairs run at once and one of them
 * is seen. A script is a row of bytes: a command, then its values. */
#include "battle_pictures.h"

#define MANY_ENEMIES 3
#define ALL_TARGETS 15
#define STOPPED_SCRIPT 255
#define PICTURE_LOOP 192                /* with nothing left to wait for, a script that ends so begins again */

/* Camera numbers below 0. */
#define CAMERA_IDLE -1
#define CAMERA_OPENING -2
#define CAMERA_VICTORY -3

/* The same places without volatile. The values are written so, and some are read so. */
#define PLAIN ((CameraScriptWork *)work)

/* The next byte and the next two bytes of a script. */
#define EYE_BYTE work->script[camera_eye_ends[slot].at++]
#define EYE_WORD ReadCameraEyeWord(PLAIN->script, slot)
#define TARGET_BYTE work->script[camera_target_ends[slot].at++]
#define TARGET_WORD ReadCameraTargetWord(PLAIN->script, slot)

/* The head of the file of camera scripts: the eye's and the target's, three for each camera number, then those of the
 * victory. */
extern u8 **camera_eye_scripts;
extern u8 **camera_target_scripts;
extern u8 **victory_eye_scripts;
extern u8 **victory_target_scripts;
extern u8 cinematicEffectActive;
extern u8 cameraGlideOn;
extern u8 fixedCameraNumber;
extern u8 openingMovement;
extern u8 target_at_ground;
extern u8 script_switches[];
extern u8 *opening_eye_scripts[];
extern u8 *opening_target_scripts[];
extern u8 idle_eye_script[];
extern u8 idle_target_script[];

extern void PlayBattleSoundAtActor(s32 sound, s32 unit, s32 side);
extern void PutEyeAtActor(s16 unit, s16 bone, s16 slot, u8 forTarget);
extern void PutTargetAtActor(s16 unit, s16 bone, s16 slot);
extern void FindEyePlaceAtActor(s16 unit, s16 bone, u8 slot, u8 forTarget);
extern void FindTargetPlaceAtActor(s16 unit, s16 bone);
extern s32 AddActorCameraLift(s32 height, u8 unit);
extern void MoveEyeTask(void);
extern void MoveTargetTask(void);
extern void FitCameraOffsetToActor(s16 unit, u8 slot, u8 forTarget);
extern void GlideCameraTowardsFixed(void);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void UpdateScriptGaugeHold(void);

void UseCameraView(s16 view);
void RunCameraEyeScript(u8 slot, s16 action, s16 number);
void CircleCameraEyeTask(void);
void StartEyeMoveToActor(s16 unit, u8 slot, u8 *script, u8 forTarget);
void StartTargetMoveToActor(s16 unit, u8 slot, u8 *script);
void RunCameraTargetScript(u8 slot, s16 action, s16 number);
s16 ReadCameraEyeWord(u8 *script, u8 slot);
s16 ReadCameraTargetWord(u8 *script, u8 slot);
void FollowActorWithEyeTask(void);
void FollowActorWithTargetTask(void);

/*
 * @routine battle 800BC72C UseGlidingCamera
 * WHAT IT DOES: Shows the battle through the camera that glides while nothing happens.
 * HOW: GlideCameraTowardsFixed moves the fourth view, which is then taken.
 * Entry: nothing. Exit: nothing.
 */
void UseGlidingCamera(void)
{
    GlideCameraTowardsFixed();
    UseCameraView(3);
}

/*
 * @routine battle 800BC754 UseFixedCamera
 * WHAT IT DOES: Shows the battle through one of the fixed cameras of its formation.
 * HOW: Copies eye and target of the one in use.
 * Entry: nothing. Exit: nothing.
 */
void UseFixedCamera(void)
{
    camera_eye.vx = formationCameras[fixedCameraNumber].eyeX;
    camera_eye.vy = formationCameras[fixedCameraNumber].eyeY;
    camera_eye.vz = formationCameras[fixedCameraNumber].eyeZ;
    camera_target.vx = formationCameras[fixedCameraNumber].targetX;
    camera_target.vy = formationCameras[fixedCameraNumber].targetY;
    camera_target.vz = formationCameras[fixedCameraNumber].targetZ;
}

/*
 * @routine battle 800BC81C RunCameraScripts
 * WHAT IT DOES: Runs the camera scripts for one picture.
 * HOW: For each of the three pairs the target comes first, because the eye can depend on it; then the movements that
 *      the scripts have started. Nothing is done while the scripts are halted.
 * Entry: the camera number, the action. Exit: nothing.
 */
void RunCameraScripts(s16 number, s16 action)
{
    s32 i;

    if (camera_scripts_halted == 0) {
        for (i = 0; i < CAMERA_SCRIPTS; i++) {
            RunCameraTargetScript(i, action, number);
            RunCameraEyeScript(i, action, number);
        }
        RunCameraTasks();
    }
}

/*
 * @routine battle 800BC8B0 ChooseBattleCamera
 * WHAT IT DOES: Chooses through which camera the battle is seen.
 * HOW: The setting for the camera, the stage and the camera number decide between the fixed camera, the gliding one
 *      and the one the scripts move. With the fixed camera seven numbers still get the scripts' one. Stage 78 never
 *      has the fixed camera: the setting itself is changed there.
 * Entry: the camera number. Exit: nothing.
 */
void ChooseBattleCamera(s16 number)
{
    if (battleSetup.stage == 78) {
        game_settings.options &= 0xFCFF;
    }
    if (victoryShown == 100) {
        if ((game_settings.options & 0x300) == 0x100) {
            UseFixedCamera();
        } else {
            cameraGlideOn = 1;
            UseCameraView(cameraViewNumber);
        }
    } else if (battleInputWindow == 0 && cinematicEffectActive == 0) {
        UseGlidingCamera();
    } else {
        switch (number) {
        case CAMERA_IDLE:
            if ((game_settings.options & 0x300) == 0x100) {
                UseFixedCamera();
            } else {
                UseGlidingCamera();
            }
            break;
        case CAMERA_OPENING:
            cameraGlideOn = 1;
            UseCameraView(cameraViewNumber);
            break;
        default:
            if ((game_settings.options & 0x300) == 0x100) {
                if (number == 59 || number == 60 || number == 69 || number == 89
                        || number == 109 || number == 119 || number == 203) {
                    if (battleShowIdle == 1) {
                        UseGlidingCamera();
                    } else {
                        cameraGlideOn = 1;
                        UseCameraView(cameraViewNumber);
                    }
                } else {
                    UseFixedCamera();
                }
            } else if (battleShowIdle == 1) {
                if (battleSetup.stage == 78) {
                    cameraGlideOn = 1;
                    UseCameraView(cameraViewNumber);
                } else {
                    UseGlidingCamera();
                }
            } else {
                cameraGlideOn = 1;
                UseCameraView(cameraViewNumber);
            }
            break;
        }
    }
}

/*
 * @routine battle 800BCA58 UseCameraView
 * WHAT IT DOES: Shows the battle through one of the four views the scripts move.
 * HOW: Copies its eye and its target.
 * Entry: the view. Exit: nothing.
 */
void UseCameraView(s16 view)
{
    camera_eye.vx = camera_eye_ends[view].x;
    camera_eye.vy = camera_eye_ends[view].y;
    camera_eye.vz = camera_eye_ends[view].z;
    camera_target.vx = camera_target_ends[view].x;
    camera_target.vy = camera_target_ends[view].y;
    camera_target.vz = camera_target_ends[view].z;
}

/*
 * @routine battle 800BCB1C RunCameraEyeScript
 * WHAT IT DOES: Runs the script that moves the camera's eye until it waits or ends.
 * HOW: Takes the script by the camera number: three for each in the loaded file, others for the opening, for the time
 *      between actions and for the end. Commands set the eye at once, beside a unit or on a circle round it, or start
 *      a movement as a camera task; others wait, play a sound, flash the screen or choose who is looked at.
 * Entry: which of the three scripts, the action, which is not used, the camera number. Exit: nothing.
 */
void RunCameraEyeScript(u8 slot, s16 action, s16 number)
{
    volatile CameraScriptWork *work;
    u8 **scripts;
    CameraMove *move;
    s32 n;

    work = CAMERA_WORK;
    scripts = camera_eye_scripts;
    work->running = 1;
    work->script = scripts[number * 3 + slot];
    if (number == CAMERA_VICTORY) {
        scripts = victory_eye_scripts;
        work->script = scripts[slot];
    }
    if (number == CAMERA_IDLE) {
        work->script = idle_eye_script;
    }
    if (number == CAMERA_OPENING) {
        work->script = opening_eye_scripts[openingMovement];
    }
    if (camera_eye_ends[slot].at == STOPPED_SCRIPT) {
        camera_eye_ends[slot].smooth = 0;
        camera_eye_ends[slot].at = 0;
        camera_eye_ends[slot].wait = 0;
        camera_eye_ends[slot].steady = 0;
    }
    while (work->running) {
        work->op = EYE_BYTE;
        switch (work->op) {
        case 0xFE:
            if (camera_eye_ends[slot].wait == 0) {
                work->op = work->script[camera_eye_ends[slot].at];
                if (PLAIN->op == PICTURE_LOOP) {
                    camera_eye_ends[slot].wait = camera_eye_ends[slot].at = 0;
                }
            }
            break;
        case 0xD7:
            WORK_A = EYE_BYTE;
            WORK_B = EYE_BYTE;
            script_switches[WORK_A] = WORK_B;
            UpdateScriptGaugeHold();
            break;
        case 0xD5:
            WORK_A = EYE_WORD;
            PlayBattleSoundAtActor(WORK_A, -1, 64);
            break;
        case 0xD6:
            PlayBattleSoundAtActor(268, -1, 64);
            battle_packet_pointer = AddScreenColour(250, 250, 250);
            break;
        case 0xD9:
            camera_eye_ends[slot].x = camera_eye.vx;
            camera_eye_ends[slot].y = camera_eye.vy;
            camera_eye_ends[slot].z = camera_eye.vz;
            break;
        case 0xE1:
            camera_eye_ends[slot].x = formationCameras[fixedCameraNumber].eyeX;
            camera_eye_ends[slot].y = formationCameras[fixedCameraNumber].eyeY;
            camera_eye_ends[slot].z = formationCameras[fixedCameraNumber].eyeZ;
            break;
        case 0xDD:
            fixedCameraNumber = EYE_BYTE;
            break;
        case 0xE2:
            n = StartCameraTask(MoveEyeTask);
            move = &cameraTasks[n].move;
            move->toX = formationCameras[fixedCameraNumber].eyeX;
            move->toY = formationCameras[fixedCameraNumber].eyeY;
            move->toZ = formationCameras[fixedCameraNumber].eyeZ;
            move->framesLeft = EYE_BYTE;
            move->fromX = camera_eye_ends[slot].x;
            move->fromY = camera_eye_ends[slot].y;
            move->fromZ = camera_eye_ends[slot].z;
            move->script = slot;
            break;
        case 0xDA:
            camera_eye_ends[slot].steady = 0;
            break;
        case 0xDB:
            camera_eye_ends[slot].steady = 1;
            break;
        case 0xDE:
            if (EYE_BYTE) {
                cameraSubject = MANY_ENEMIES;
            }
            break;
        case 0xF9:
            camera_eye_ends[slot].x = EYE_WORD;
            camera_eye_ends[slot].y = EYE_WORD;
            camera_eye_ends[slot].z = EYE_WORD;
            break;
        case 0xF8:
            n = StartCameraTask(CircleCameraEyeTask);
            cameraTasks[n].circle.angleStep = EYE_WORD;
            cameraTasks[n].circle.radius = EYE_WORD;
            cameraTasks[n].circle.angle = EYE_WORD;
            cameraTasks[n].circle.radiusStep = EYE_WORD;
            cameraTasks[n].circle.heightStep = EYE_WORD;
            cameraTasks[n].circle.framesLeft = EYE_WORD;
            cameraTasks[n].circle.script = slot;
            break;
        case 0xF5:
            camera_eye_ends[slot].wait = EYE_BYTE;
            break;
        case 0xF4:
            if (camera_eye_ends[slot].wait != 0) {
                camera_eye_ends[slot].wait--;
                camera_eye_ends[slot].at--;
                PLAIN->running = 0;
            }
            break;
        case 0xDC:
            camera_eye_ends[slot].smooth = 1;
            break;
        case 0xF1:
            camera_eye_ends[slot].smooth = 0;
            break;
        case 0xDF:
            cameraSubject = ALL_TARGETS;
            break;
        case 0xF3:
            WORK_D = EYE_BYTE;
            WORK_C = EYE_WORD;
            work->angle = 0x1000 - (battleModels[cameraSubject].root.turn.vy + 0x800) + WORK_C;
            PLAIN->value = (battleModels[actingActor].bodyRadius * battleModels[actingActor].scale >> 12)
                + (battleModels[cameraSubject].bodyRadius * battleModels[cameraSubject].scale >> 12);
            camera_eye_ends[slot].x = battleModels[cameraSubject].root.place.vx - (rsin(work->angle) * work->value / 0x1000 << WORK_D);
            camera_eye_ends[slot].z = battleModels[cameraSubject].root.place.vz + (rcos(work->angle) * work->value / 0x1000 << WORK_D);
            camera_eye_ends[slot].y = camera_target_ends[slot].y - EYE_WORD;
            break;
        case 0xF2:
            WORK_D = EYE_BYTE;
            WORK_C = EYE_WORD;
            work->angle = 0x1000 - (battleModels[actingActor].root.turn.vy + 0x800) + WORK_C;
            PLAIN->value = (battleModels[actingActor].bodyRadius * battleModels[actingActor].scale >> 12)
                + (battleModels[cameraSubject].bodyRadius * battleModels[cameraSubject].scale >> 12);
            camera_eye_ends[slot].x = battleModels[actingActor].root.place.vx - (rsin(work->angle) * work->value / 0x1000 << WORK_D);
            camera_eye_ends[slot].z = battleModels[actingActor].root.place.vz + (rcos(work->angle) * work->value / 0x1000 << WORK_D);
            camera_eye_ends[slot].y = camera_target_ends[slot].y - EYE_WORD;
            break;
        case 0xEF:
            WORK_D = EYE_BYTE;
            WORK_F = battleModels[WORK_D].bones[EYE_BYTE];
            WORK_A = EYE_WORD;
            WORK_B = EYE_WORD;
            WORK_C = EYE_WORD;
            PutEyeAtActor(WORK_D, WORK_F, slot, 0);
            PLAIN->running = 0;
            break;
        case 0xF7:
            WORK_F = battleModels[cameraSubject].bones[EYE_BYTE];
            WORK_A = EYE_WORD;
            WORK_B = EYE_WORD;
            WORK_C = EYE_WORD;
            PutEyeAtActor(cameraSubject, WORK_F, slot, 1);
            PLAIN->running = 0;
            break;
        case 0xF0:
            WORK_F = battleModels[actingActor].bones[EYE_BYTE];
            WORK_A = EYE_WORD;
            WORK_B = EYE_WORD;
            WORK_C = EYE_WORD;
            PutEyeAtActor(actingActor, WORK_F, slot, 0);
            PLAIN->running = 0;
            break;
        case 0xEB: {
                s32 task;

                task = StartCameraTask(FollowActorWithEyeTask);
                PLAIN->value = task;
                WORK_D = cameraTasks[(s16)task].follow.unit = EYE_BYTE;
                cameraTasks[work->value].follow.bone = battleModels[WORK_D].bones[EYE_BYTE];
                cameraTasks[work->value].follow.besideX = EYE_WORD;
                cameraTasks[work->value].follow.besideY = EYE_WORD;
                cameraTasks[work->value].follow.besideZ = EYE_WORD;
                cameraTasks[work->value].follow.framesLeft = EYE_BYTE;
                cameraTasks[work->value].follow.script = slot;
                cameraTasks[work->value].follow.forTarget = 0;
                break;
            }
        case 0xE9: {
                s32 task;

                task = StartCameraTask(FollowActorWithEyeTask);
                PLAIN->value = task;
                cameraTasks[(s16)task].follow.unit = cameraSubject;
                cameraTasks[work->value].follow.bone = battleModels[cameraSubject].bones[EYE_BYTE];
                cameraTasks[work->value].follow.besideX = EYE_WORD;
                cameraTasks[work->value].follow.besideY = EYE_WORD;
                cameraTasks[work->value].follow.besideZ = EYE_WORD;
                cameraTasks[work->value].follow.framesLeft = EYE_BYTE;
                cameraTasks[work->value].follow.script = slot;
                cameraTasks[work->value].follow.forTarget = 1;
                break;
            }
        case 0xE7: {
                s32 task;

                task = StartCameraTask(FollowActorWithEyeTask);
                PLAIN->value = task;
                cameraTasks[(s16)task].follow.unit = actingActor;
                cameraTasks[work->value].follow.bone = battleModels[actingActor].bones[EYE_BYTE];
                cameraTasks[work->value].follow.besideX = EYE_WORD;
                cameraTasks[work->value].follow.besideY = EYE_WORD;
                cameraTasks[work->value].follow.besideZ = EYE_WORD;
                cameraTasks[work->value].follow.framesLeft = EYE_BYTE;
                cameraTasks[work->value].follow.script = slot;
                cameraTasks[work->value].follow.forTarget = 0;
                break;
            }
        case 0xE6:
            n = StartCameraTask(MoveEyeTask);
            move = &cameraTasks[n].move;
            move->toX = EYE_WORD;
            move->toY = EYE_WORD;
            move->toZ = EYE_WORD;
            move->framesLeft = EYE_BYTE;
            move->fromX = camera_eye_ends[slot].x;
            move->fromY = camera_eye_ends[slot].y;
            move->fromZ = camera_eye_ends[slot].z;
            move->script = slot;
            break;
        case 0xE0:
            WORK_F = EYE_BYTE;
            WORK_D = EYE_BYTE;
            WORK_A = actorLooks[cameraSubject].views[WORK_F].eyeX + battleModels[cameraSubject].root.place.vx;
            WORK_C = actorLooks[cameraSubject].views[WORK_F].eyeZ + battleModels[cameraSubject].root.place.vz;
            if (WORK_F == 0) {
                WORK_B = actorLooks[cameraSubject].views[WORK_F].eyeY;
            } else {
                WORK_B = actorLooks[cameraSubject].views[WORK_F].eyeY + battleModels[cameraSubject].root.place.vy;
            }
            n = StartCameraTask(MoveEyeTask);
            move = &cameraTasks[n].move;
            move->toX = WORK_A;
            move->toY = WORK_B;
            move->toZ = WORK_C;
            move->framesLeft = WORK_D;
            move->fromX = camera_eye_ends[slot].x;
            move->fromY = camera_eye_ends[slot].y;
            move->fromZ = camera_eye_ends[slot].z;
            move->script = slot;
            break;
        case 0xD8:
            WORK_H = effectTargetList[EYE_BYTE];
            WORK_F = battleModels[WORK_H].bones[EYE_BYTE];
            StartEyeMoveToActor(WORK_H, slot, PLAIN->script, 1);
            break;
        case 0xE5:
            WORK_F = battleModels[cameraSubject].bones[EYE_BYTE];
            StartEyeMoveToActor(cameraSubject, slot, PLAIN->script, 1);
            break;
        case 0xE4:
            WORK_F = battleModels[actingActor].bones[EYE_BYTE];
            StartEyeMoveToActor(actingActor, slot, PLAIN->script, 0);
            break;
        case 0xE3:
            WORK_E = EYE_BYTE;
            WORK_F = battleModels[WORK_E].bones[EYE_BYTE];
            StartEyeMoveToActor(WORK_E, slot, PLAIN->script, 0);
            break;
        case 0xFF:
            camera_eye_ends[slot].at--;
            PLAIN->running = 0;
            break;
        default:
            PLAIN->running = 0;
            break;
        }
    }
}

/*
 * @routine battle 800BE49C CircleCameraEyeTask
 * WHAT IT DOES: Camera task: takes the eye round the target on a circle.
 * HOW: Angle, radius and height change by a fixed step for each picture.
 * Entry: nothing; the running task. Exit: nothing; the task ends after its frames.
 */
void CircleCameraEyeTask(void)
{
    s32 n;
    s32 slot;

    n = currentCameraTask;
    slot = cameraTasks[n].circle.script;
    if (cameraTasks[n].circle.framesLeft == 1) {
        cameraTasks[n].circle.state = -1;
    }
    cameraTasks[n].circle.angle += cameraTasks[n].circle.angleStep;
    camera_eye_ends[slot].x = (rsin(cameraTasks[n].circle.angle) * cameraTasks[n].circle.radius >> 9) + camera_target_ends[slot].x;
    camera_eye_ends[slot].z = (rcos(cameraTasks[n].circle.angle) * cameraTasks[n].circle.radius >> 9) + camera_target_ends[slot].z;
    camera_eye_ends[slot].y += cameraTasks[n].circle.heightStep;
    cameraTasks[n].circle.radius += cameraTasks[n].circle.radiusStep;
    cameraTasks[n].circle.framesLeft--;
}

/*
 * @routine battle 800BE69C StartEyeMoveToActor
 * WHAT IT DOES: Starts a movement of the eye to a place beside a unit.
 * HOW: Reads the distances and the frames from the script; FindEyePlaceAtActor adds the place of the unit's part.
 * Entry: the unit, which of the three scripts, the script, whether the unit is the one aimed at; WORK_F holds the
 *      part. Exit: nothing.
 */
void StartEyeMoveToActor(s16 unit, u8 slot, u8 *script, u8 forTarget)
{
    CameraMove *move;
    s32 n;

    WORK_A = ReadCameraEyeWord(script, slot);
    WORK_B = ReadCameraEyeWord(script, slot);
    WORK_C = ReadCameraEyeWord(script, slot);
    WORK_D = script[camera_eye_ends[slot].at++];
    FindEyePlaceAtActor(unit, WORK_F, slot, forTarget);
    n = StartCameraTask(MoveEyeTask);
    move = &cameraTasks[n].move;
    move->toX = WORK_A;
    move->toY = WORK_B;
    move->toZ = WORK_C;
    move->framesLeft = WORK_D;
    move->fromX = camera_eye_ends[slot].x;
    move->fromY = camera_eye_ends[slot].y;
    move->fromZ = camera_eye_ends[slot].z;
    move->script = slot;
}

/*
 * @routine battle 800BE86C StartTargetMoveToActor
 * WHAT IT DOES: Starts a movement of the camera's target to a place beside a unit.
 * HOW: As for the eye; FindTargetPlaceAtActor adds the place of the unit's part. The height is 0 while target_at_ground is set.
 * Entry: the unit, which of the three scripts, the script; WORK_F holds the part. Exit: nothing.
 */
void StartTargetMoveToActor(s16 unit, u8 slot, u8 *script)
{
    CameraMove *move;
    s32 n;

    WORK_A = ReadCameraTargetWord(script, slot);
    WORK_B = ReadCameraTargetWord(script, slot);
    WORK_C = ReadCameraTargetWord(script, slot);
    WORK_D = script[camera_target_ends[slot].at++];
    FindTargetPlaceAtActor(unit, WORK_F);
    n = StartCameraTask(MoveTargetTask);
    move = &cameraTasks[n].move;
    move->toX = WORK_A;
    if (target_at_ground != 0) {
        move->toY = 0;
    } else {
        move->toY = WORK_B;
    }
    move->toZ = WORK_C;
    move->framesLeft = WORK_D;
    move->fromX = camera_target_ends[slot].x;
    move->fromY = camera_target_ends[slot].y;
    move->fromZ = camera_target_ends[slot].z;
    move->script = slot;
}

/*
 * @routine battle 800BEA38 RunCameraTargetScript
 * WHAT IT DOES: Runs the script that moves the camera's target until it waits or ends.
 * HOW: As the script of the eye, with commands of its own numbers.
 * Entry: which of the three scripts, the action, which is not used, the camera number. Exit: nothing.
 */
void RunCameraTargetScript(u8 slot, s16 action, s16 number)
{
    volatile CameraScriptWork *work;
    u8 **scripts;
    CameraMove *move;
    s32 n;

    work = CAMERA_WORK;
    scripts = camera_target_scripts;
    work->running = 1;
    work->script = scripts[number * 3 + slot];
    if (number == CAMERA_VICTORY) {
        scripts = victory_target_scripts;
        work->script = scripts[slot];
    }
    if (number == CAMERA_IDLE) {
        work->script = idle_target_script;
    }
    if (number == CAMERA_OPENING) {
        work->script = opening_target_scripts[openingMovement];
    }
    if (camera_target_ends[slot].at == STOPPED_SCRIPT) {
        camera_target_ends[slot].at = 0;
        camera_target_ends[slot].wait = 0;
        camera_target_ends[slot].smooth = 0;
        target_at_ground = 0;
    }
    while (work->running) {
        work->op = TARGET_BYTE;
        switch (work->op) {
        case 0xFE:
            if (camera_target_ends[slot].wait == 0) {
                work->op = work->script[camera_target_ends[slot].at];
                if (PLAIN->op == PICTURE_LOOP) {
                    camera_target_ends[slot].wait = camera_target_ends[slot].at = 0;
                }
            }
            break;
        case 0xFA:
            camera_target_ends[slot].x = TARGET_WORD;
            camera_target_ends[slot].y = TARGET_WORD;
            camera_target_ends[slot].z = TARGET_WORD;
            break;
        case 0xF5:
            camera_target_ends[slot].wait = TARGET_BYTE;
            break;
        case 0xF4:
            if (camera_target_ends[slot].wait != 0) {
                camera_target_ends[slot].wait--;
                camera_target_ends[slot].at--;
                PLAIN->running = 0;
            }
            break;
        case 0xDB:
            camera_target_ends[slot].smooth = 0;
            break;
        case 0xDC:
            camera_target_ends[slot].smooth = 1;
            break;
        case 0xF0:
            WORK_D = TARGET_BYTE;
            WORK_F = battleModels[WORK_D].bones[TARGET_BYTE];
            WORK_A = TARGET_WORD;
            WORK_B = TARGET_WORD;
            WORK_C = TARGET_WORD;
            PutTargetAtActor(WORK_D, WORK_F, slot);
            PLAIN->running = 0;
            break;
        case 0xF8:
            WORK_F = battleModels[cameraSubject].bones[TARGET_BYTE];
            WORK_A = TARGET_WORD;
            WORK_B = TARGET_WORD;
            WORK_C = TARGET_WORD;
            PutTargetAtActor(cameraSubject, WORK_F, slot);
            PLAIN->running = 0;
            break;
        case 0xDE:
            if (TARGET_BYTE) {
                cameraSubject = MANY_ENEMIES;
            }
            break;
        case 0xDF:
            cameraSubject = ALL_TARGETS;
            break;
        case 0xF9:
            WORK_F = battleModels[actingActor].bones[TARGET_BYTE];
            WORK_A = TARGET_WORD;
            WORK_B = TARGET_WORD;
            WORK_C = TARGET_WORD;
            PutTargetAtActor(actingActor, WORK_F, slot);
            PLAIN->running = 0;
            break;
        case 0xEC: {
                s32 task;

                task = StartCameraTask(FollowActorWithTargetTask);
                PLAIN->value = task;
                WORK_D = cameraTasks[(s16)task].follow.unit = TARGET_BYTE;
                cameraTasks[work->value].follow.bone = battleModels[WORK_D].bones[TARGET_BYTE];
                cameraTasks[work->value].follow.besideX = TARGET_WORD;
                cameraTasks[work->value].follow.besideY = TARGET_WORD;
                cameraTasks[work->value].follow.besideZ = TARGET_WORD;
                cameraTasks[work->value].follow.framesLeft = TARGET_BYTE;
                cameraTasks[work->value].follow.script = slot;
                break;
            }
        case 0xEA: {
                s32 task;

                task = StartCameraTask(FollowActorWithTargetTask);
                PLAIN->value = task;
                cameraTasks[(s16)task].follow.unit = cameraSubject;
                cameraTasks[work->value].follow.bone = battleModels[cameraSubject].bones[TARGET_BYTE];
                cameraTasks[work->value].follow.besideX = TARGET_WORD;
                cameraTasks[work->value].follow.besideY = TARGET_WORD;
                cameraTasks[work->value].follow.besideZ = TARGET_WORD;
                cameraTasks[work->value].follow.framesLeft = TARGET_BYTE;
                cameraTasks[work->value].follow.script = slot;
                break;
            }
        case 0xE8: {
                s32 task;

                task = StartCameraTask(FollowActorWithTargetTask);
                PLAIN->value = task;
                cameraTasks[(s16)task].follow.unit = actingActor;
                cameraTasks[work->value].follow.bone = battleModels[actingActor].bones[TARGET_BYTE];
                cameraTasks[work->value].follow.besideX = TARGET_WORD;
                cameraTasks[work->value].follow.besideY = TARGET_WORD;
                cameraTasks[work->value].follow.besideZ = TARGET_WORD;
                cameraTasks[work->value].follow.framesLeft = TARGET_BYTE;
                cameraTasks[work->value].follow.script = slot;
                break;
            }
        case 0xD9:
            camera_target_ends[slot].x = camera_target.vx;
            camera_target_ends[slot].y = camera_target.vy;
            camera_target_ends[slot].z = camera_target.vz;
            break;
        case 0xDD:
            fixedCameraNumber = TARGET_BYTE;
            break;
        case 0xE1:
            camera_target_ends[slot].x = formationCameras[fixedCameraNumber].targetX;
            camera_target_ends[slot].y = formationCameras[fixedCameraNumber].targetY;
            camera_target_ends[slot].z = formationCameras[fixedCameraNumber].targetZ;
            break;
        case 0xE2:
            n = StartCameraTask(MoveTargetTask);
            move = &cameraTasks[n].move;
            move->toX = formationCameras[fixedCameraNumber].targetX;
            move->toY = formationCameras[fixedCameraNumber].targetY;
            move->toZ = formationCameras[fixedCameraNumber].targetZ;
            move->framesLeft = TARGET_BYTE;
            move->fromX = camera_target_ends[slot].x;
            move->fromY = camera_target_ends[slot].y;
            move->fromZ = camera_target_ends[slot].z;
            move->script = slot;
            break;
        case 0xE6:
            n = StartCameraTask(MoveTargetTask);
            move = &cameraTasks[n].move;
            move->toX = TARGET_WORD;
            move->toY = TARGET_WORD;
            move->toZ = TARGET_WORD;
            move->framesLeft = TARGET_BYTE;
            move->fromX = camera_target_ends[slot].x;
            move->fromY = camera_target_ends[slot].y;
            move->fromZ = camera_target_ends[slot].z;
            move->script = slot;
            break;
        case 0xE0:
            WORK_F = TARGET_BYTE;
            WORK_D = TARGET_BYTE;
            WORK_A = actorLooks[cameraSubject].views[WORK_F].targetX + battleModels[cameraSubject].root.place.vx;
            WORK_C = actorLooks[cameraSubject].views[WORK_F].targetZ + battleModels[cameraSubject].root.place.vz;
            if (WORK_F == 0) {
                WORK_B = actorLooks[cameraSubject].views[WORK_F].targetY;
            } else {
                WORK_B = actorLooks[cameraSubject].views[WORK_F].targetY + battleModels[cameraSubject].root.place.vy;
            }
            n = StartCameraTask(MoveTargetTask);
            move = &cameraTasks[n].move;
            move->toX = WORK_A;
            move->toY = WORK_B;
            move->toZ = WORK_C;
            move->framesLeft = WORK_D;
            move->fromX = camera_target_ends[slot].x;
            move->fromY = camera_target_ends[slot].y;
            move->fromZ = camera_target_ends[slot].z;
            move->script = slot;
            break;
        case 0xD8:
            target_at_ground = 1;
            WORK_H = effectTargetList[TARGET_BYTE];
            WORK_F = battleModels[WORK_H].bones[TARGET_BYTE];
            StartTargetMoveToActor(WORK_H, slot, PLAIN->script);
            break;
        case 0xE5:
            WORK_F = battleModels[cameraSubject].bones[TARGET_BYTE];
            StartTargetMoveToActor(cameraSubject, slot, PLAIN->script);
            break;
        case 0xE4:
            WORK_F = battleModels[actingActor].bones[TARGET_BYTE];
            StartTargetMoveToActor(actingActor, slot, PLAIN->script);
            break;
        case 0xE3:
            WORK_E = TARGET_BYTE;
            WORK_F = battleModels[WORK_E].bones[TARGET_BYTE];
            StartTargetMoveToActor(WORK_E, slot, PLAIN->script);
            break;
        case 0xFF:
            camera_target_ends[slot].at--;
            PLAIN->running = 0;
            break;
        default:
            PLAIN->running = 0;
            break;
        }
    }
}

/*
 * @routine battle 800BFA98 ReadCameraEyeWord
 * WHAT IT DOES: Reads a number of two bytes from the script of the camera's eye.
 * HOW: The low byte comes first; the script moves on by two.
 * Entry: the script, which of the three. Exit: the number.
 */
s16 ReadCameraEyeWord(u8 *script, u8 slot)
{
    s32 low;
    s32 high;

    low = script[camera_eye_ends[slot].at++];
    high = script[camera_eye_ends[slot].at++];
    return (high << 8) + low;
}

/*
 * @routine battle 800BFB10 ReadCameraTargetWord
 * WHAT IT DOES: Reads a number of two bytes from the script of the camera's target.
 * HOW: The low byte comes first; the script moves on by two.
 * Entry: the script, which of the three. Exit: the number.
 */
s16 ReadCameraTargetWord(u8 *script, u8 slot)
{
    s32 low;
    s32 high;

    low = script[camera_target_ends[slot].at++];
    high = script[camera_target_ends[slot].at++];
    return (high << 8) + low;
}

/*
 * @routine battle 800BFB88 FollowActorWithEyeTask
 * WHAT IT DOES: Camera task: keeps the eye beside a part of a unit.
 * HOW: Takes the part's place and adds the distances; FitCameraOffsetToActor fits them to the unit first.
 * Entry: nothing; the running task. Exit: nothing; the task ends after its frames.
 */
void FollowActorWithEyeTask(void)
{
    SVECTOR place;

    if (cameraTasks[currentCameraTask].follow.framesLeft == 1) {
        cameraTasks[currentCameraTask].follow.state = -1;
    }
    WORK_D = cameraTasks[currentCameraTask].follow.unit;
    WORK_F = cameraTasks[currentCameraTask].follow.bone;
    WORK_G = cameraTasks[currentCameraTask].follow.script;
    GetActorBonePosition(WORK_D, WORK_F, &place);
    WORK_A = cameraTasks[currentCameraTask].follow.besideX;
    WORK_B = (s16)cameraTasks[currentCameraTask].follow.besideY;
    WORK_C = cameraTasks[currentCameraTask].follow.besideZ;
    FitCameraOffsetToActor(WORK_D, cameraTasks[currentCameraTask].follow.script, cameraTasks[currentCameraTask].follow.forTarget);
    camera_eye_ends[WORK_G].x = place.vx + WORK_A;
    camera_eye_ends[WORK_G].y = place.vy + WORK_B;
    camera_eye_ends[WORK_G].z = place.vz + WORK_C;
    cameraTasks[currentCameraTask].follow.framesLeft--;
}

/*
 * @routine battle 800BFDA0 FollowActorWithTargetTask
 * WHAT IT DOES: Camera task: keeps the camera's target beside a part of a unit.
 * HOW: Takes the part's place and adds the distances. What AddActorCameraLift works out for the height is written over.
 * Entry: nothing; the running task. Exit: nothing; the task ends after its frames.
 */
void FollowActorWithTargetTask(void)
{
    SVECTOR place;

    if (cameraTasks[currentCameraTask].follow.framesLeft == 1) {
        cameraTasks[currentCameraTask].follow.state = -1;
    }
    WORK_D = cameraTasks[currentCameraTask].follow.unit;
    WORK_F = cameraTasks[currentCameraTask].follow.bone;
    WORK_G = cameraTasks[currentCameraTask].follow.script;
    GetActorBonePosition(WORK_D, WORK_F, &place);
    WORK_B = AddActorCameraLift(WORK_B, WORK_D);
    WORK_A = cameraTasks[currentCameraTask].follow.besideX;
    WORK_B = (s16)cameraTasks[currentCameraTask].follow.besideY;
    WORK_C = cameraTasks[currentCameraTask].follow.besideZ;
    camera_target_ends[WORK_G].x = place.vx + WORK_A;
    camera_target_ends[WORK_G].y = place.vy + WORK_B;
    camera_target_ends[WORK_G].z = place.vz + WORK_C;
    cameraTasks[currentCameraTask].follow.framesLeft--;
}
