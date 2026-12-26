/* The course of Ruby's Tentacle: the ground bulges, then the tentacles rise; later they go back. */
/* @build new early */
#include "ruby_tentacle.h"

/* The bits of the two actors that are the tentacles. */
#define BOTH_TENTACLES 0x60

#define BULGE_FRAMES 28
#define FRAMES_FOR_A_SHAPE 4

extern u8 cinematicEffectActive;
extern u8 fixedCameraNumber;
extern u8 ruby_tentacle_textures[];
extern MATRIX ruby_tentacle_space;
extern SVECTOR ruby_tentacle_space_turn;
extern s16 ruby_tentacle_camera_script[];
extern MATRIX ruby_tentacle_ground_view;
extern MATRIX ruby_tentacle_ground_place;
extern RECT ruby_tentacle_ground_area;
extern ModelDrawRequest ruby_tentacle_ground_request;
extern SVECTOR *ruby_tentacle_ground_shapes[];
extern SVECTOR ruby_tentacle_ground_turn;
extern VECTOR ruby_tentacle_ground_scale;

extern void EffectTexturesLoad(u8 *textures, s32 slot, s32 x, s32 y);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)());
extern void PlayEffectSound(s32 kind, s32 pan, ...);

extern void TakeRubyTentacleGroundPicture(MATRIX *matrix, RECT *area);
extern void StartRubyTentacleShape(s32 *mesh, SVECTOR *shape, SVECTOR *ways);
extern void MixRubyTentacleShape(s32 *mesh, SVECTOR *shape, SVECTOR *ways, s32 done);
extern void StartRubyTentacleCameraScript(s16 *script, MATRIX *parentMatrix, s32 actor);
extern void ShakeRubyTentacleCamera(s32 height, s32 framesIn, s32 framesFull, s32 framesOut);

/*
 * @routine m_sting 801B35B0 TentacleGroundCopy
 * WHAT IT DOES: Takes a picture of the stage's ground, so that the mesh can show it bent.
 * HOW: Draws the ground, seen from its own place, into a piece of the texture memory.
 * Entry: nothing. Exit: the picture is ready when the frame is drawn.
 */
void TentacleGroundCopy(void)
{
    MATRIX view;

    CompMatrix(&ruby_tentacle_ground_view, &ruby_tentacle_ground_place, &view);
    TakeRubyTentacleGroundPicture(&view, &ruby_tentacle_ground_area);
}

/*
 * @routine m_sting 801B37F8 BulgeRubyTentacleGroundTask
 * WHAT IT DOES: Lets the ground bulge and draws it.
 * HOW: In 28 frames the mesh goes through seven shapes, four frames for each, while smoke comes up and the fade goes from 0x1000 to 0. It
 *      stays in the last shape for 45 frames. The mesh is drawn twice, turned to both sides, for the two halves of the ground.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void BulgeRubyTentacleGroundTask(void)
{
    MATRIX matrix;
    s32 done;
    MovingEffectTask *task;
    s32 n;
    s32 step;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        n = task->frame;
        if (n < BULGE_FRAMES) {
            done = (n << 12) / BULGE_FRAMES;
            step = n % FRAMES_FOR_A_SHAPE;
            if (!step) {
                StartRubyTentacleShape(ruby_tentacle_ground_mesh, ruby_tentacle_ground_shapes[n / FRAMES_FOR_A_SHAPE], ruby_tentacle_ground_ways);
            }
            MixRubyTentacleShape(ruby_tentacle_ground_mesh, ruby_tentacle_ground_shapes[n / FRAMES_FOR_A_SHAPE], ruby_tentacle_ground_ways, (step + 1 << 12) / FRAMES_FOR_A_SHAPE);
            ruby_tentacle_ground_request.fade = 0x1000 - done;
            SmokeRubyTentacleGround();
        } else {
            n -= BULGE_FRAMES;
            if (n >= 45) {
                task->state = -1;
                return;
            }
            ruby_tentacle_ground_request.fade = 0;
        }
        task->frame++;
    }
    SetFarColor(128, 128, 128);
    ruby_tentacle_ground_turn.vy = 128;
    RotMatrixYXZ(&ruby_tentacle_ground_turn, &matrix);
    ScaleMatrix(&matrix, &ruby_tentacle_ground_scale);
    matrix.t[0] = -1000;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    CompMatrix(&ruby_tentacle_view, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ruby_tentacle_ground_request.flags |= 1;
    battle_packet_pointer = DrawEffectModel(&ruby_tentacle_ground_request, battle_frame->depths, 12, battle_packet_pointer);
    ruby_tentacle_ground_turn.vy = -128;
    RotMatrixYXZ(&ruby_tentacle_ground_turn, &matrix);
    ScaleMatrix(&matrix, &ruby_tentacle_ground_scale);
    matrix.t[0] = 1000;
    matrix.t[1] = 0;
    matrix.t[2] = 0;
    CompMatrix(&ruby_tentacle_view, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    ruby_tentacle_ground_request.flags &= ~1;
    battle_packet_pointer = DrawMirroredMesh(&ruby_tentacle_ground_request, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine m_sting 801B4460 LeadRubyTentacleRise
 * WHAT IT DOES: Runs the timetable of the rise.
 * HOW: Works out the matrix of the effect's space for this frame. Frame 0 takes the ground's picture. Frame 1 shakes the camera and starts smoke at
 *      both places with a sound. Frame 11 lets the ground bulge, frame 39 the tentacles rise with a second sound. After frame 83 the camera is given
 *      back.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void LeadRubyTentacleRise(void)
{
    MovingEffectTask *started;
    MovingEffectTask *task;
    s32 n;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &ruby_tentacle_space, &ruby_tentacle_view);
    if (!battle_paused) {
        n = task->frame;
        if (n < 1) {
            if (!n) {
                TentacleGroundCopy();
            }
        } else {
            n--;
            if (n < 10) {
                if (!n) {
                    ShakeRubyTentacleCamera(50, 0, 10, 0);
                    started = &effect_tasks[StartEffectTask(SmokeRubyTentacleRiseTask)];
                    started->place.vx = 2500;
                    started->place.vz = -3500;
                    started = &effect_tasks[StartEffectTask(SmokeRubyTentacleRiseTask)];
                    started->place.vx = -2500;
                    started->place.vz = -3500;
                    PlayEffectSound(32, 64, 332);
                }
            } else {
                n -= 10;
                if (n < BULGE_FRAMES) {
                    if (!n) {
                        StartEffectTask(BulgeRubyTentacleGroundTask);
                        ShakeRubyTentacleCamera(20, 0, 28, 15);
                    }
                } else {
                    n -= BULGE_FRAMES;
                    if (n >= 15) {
                        n -= 15;
                        if (n >= 30) {
                            task->state = -1;
                            cinematicEffectActive = 0;
                            fixedCameraNumber = 1;
                            return;
                        }
                    } else if (!n) {
                        ForEachTarget(BOTH_TENTACLES, 0, 0, TentacleRiseStart);
                        PlayEffectSound(32, 64, 338);
                    }
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_sting 801B4640 LeadRubyTentacleSink
 * WHAT IT DOES: Runs the timetable of the way back.
 * HOW: Works out the matrix of the effect's space for this frame. Frame 0 shakes the camera, starts smoke at both places, lets the tentacles go
 *      down and plays the sound. The task ends in frame 46.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void LeadRubyTentacleSink(void)
{
    MovingEffectTask *started;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    CompMatrix(&battle_camera_matrix, &ruby_tentacle_space, &ruby_tentacle_view);
    if (!battle_paused) {
        if (task->frame == 0) {
            ShakeRubyTentacleCamera(20, 0, 30, 10);
            started = &effect_tasks[StartEffectTask(SmokeRubyTentacleSinkTask)];
            started->place.vx = 2500;
            started->place.vz = -3500;
            started = &effect_tasks[StartEffectTask(SmokeRubyTentacleSinkTask)];
            started->place.vx = -2500;
            started->place.vz = -3500;
            ForEachTarget(BOTH_TENTACLES, 0, 0, TentacleSinkStart);
            PlayEffectSound(32, 64, 632);
        }
        if (task->frame >= 46) {
            task->state = -1;
        } else {
            task->frame++;
        }
    }
}

/*
 * @routine m_sting 801B4770 StageRubyTentacleRise
 * WHAT IT DOES: Lets the tentacles come out of the ground.
 * HOW: Sends the pictures to the texture memory, works out the effect's space, starts the camera's script and the timetable. It takes a
 *      random number that nothing uses.
 * Entry: the targets as bits, not used here; the attacker's number. Exit: the effect has the camera.
 */
void StageRubyTentacleRise(s32 targets, s32 attacker)
{
    EffectTexturesLoad(ruby_tentacle_textures, 0, 0, 0);
    RotMatrixYXZ(&ruby_tentacle_space_turn, &ruby_tentacle_space);
    rand();
    StartRubyTentacleCameraScript(ruby_tentacle_camera_script, &ruby_tentacle_space, attacker);
    StartEffectTask(LeadRubyTentacleRise);
    cinematicEffectActive = 1;
}

/*
 * @routine m_sting 801B4804 StageRubyTentacleSink
 * WHAT IT DOES: Lets the tentacles go back into the ground.
 * HOW: Sends the pictures to the texture memory, works out the effect's space and starts the timetable. The camera stays with the battle.
 * Entry: nothing. Exit: nothing.
 */
void StageRubyTentacleSink(void)
{
    EffectTexturesLoad(ruby_tentacle_textures, 0, 0, 0);
    RotMatrixYXZ(&ruby_tentacle_space_turn, &ruby_tentacle_space);
    StartEffectTask(LeadRubyTentacleSink);
}
