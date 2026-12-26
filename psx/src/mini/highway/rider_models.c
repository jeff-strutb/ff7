/* The models of the motorcycle chase that move by themselves: the people on the motorcycles and in the truck. */
#include "ff7.h"
#include "highway.h"
#include "chase_more.h"

#define MODEL_ROOM ((u8 *)0x801A0000)
#define PACKET_ROOM ((u8 *)0x801C0000)
#define FAST_RAM_WORD (*(s32 *)0x1F800000)

/* The light after a hit as the colour that is added to a model. */
#define SET_TINT(tint, pose) \
    (tint).r = (pose)->flash; \
    (tint).g = (pose)->flash >> 8; \
    (tint).b = (pose)->flash; \
    (tint).r2 = (pose)->flash >> 8; \
    (tint).g2 = (pose)->flash; \
    (tint).b2 = (pose)->flash >> 8; \
    (tint).isOn = 1

/*
 * @routine highway 800AF990 SetUpRiderModels
 * WHAT IT DOES: sets up the models that move.
 * HOW: each gets its room for matrices and packets behind the one before. Then the number of frames of each of its
 *      animations is noted and its pose is cleared.
 * Entry: the model file at 801A0000. Exit: rider_model_file, motions, chase_rider_poses.
 */
void SetUpRiderModels(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    rider_setup_zero_first = 0;
    rider_setup_zero_second = 0;
    rider_setup_zero_third = 0;
    rider_packet_room = PACKET_ROOM;
    rider_model_file = MODEL_ROOM;
    motions = *(Motion **)(rider_model_file + 4);
    for (i = 0; i < rider_model_file[0]; i++) {
        rider_packet_room = ModelMemoryGive(&motions[i], rider_packet_room, i);
        motions[i].inUse = 0;
        chase_rider_poses[i].lastAnimation = motions[i].ANIMATION_COUNT - 1;
        motions[i].UNK05 = 64;
        motions[i].UNK06 = 0;
        motions[i].UNK07 = 128;
    }
    for (i = 0; i < rider_model_file[0]; i++) {
        for (j = 0; j < 20; j++) {
            chase_rider_poses[i].lengths[j] = 0;
        }
        count = motions[i].ANIMATION_COUNT;
        for (k = 0; k < count; k++) {
            current_animation_head = ANIMATION(motions[i], k);
            chase_rider_poses[i].lengths[k] = current_animation_head->frames - 1;
        }
        chase_rider_poses[i].matrix.t[0] = 0;
        chase_rider_poses[i].matrix.t[1] = 0;
        chase_rider_poses[i].matrix.t[2] = 0;
        chase_rider_poses[i].firstCleared = 0;
        chase_rider_poses[i].secondCleared = 0;
        chase_rider_poses[i].animation = 0;
        chase_rider_poses[i].frame = 0;
        chase_rider_poses[i].thirdCleared = 0;
        chase_rider_poses[i].flash = 0;
        chase_rider_poses[i].tintOff = 0;
    }
}

/*
 * @routine highway 800AFC28 DrawRiderModels
 * WHAT IT DOES: poses, lights and draws the models that move.
 * HOW: first every model gets its bones for the frame. Then the light after a hit gets weaker and is given to the
 *      model, and in the end all are drawn.
 * Entry: chase_rider_poses = the poses. Exit: the models' packets.
 */
void DrawRiderModels(void)
{
    Pose *pose;
    s32 i;

    pose = chase_rider_poses;
    for (i = 0; i < rider_model_file[0]; i++, pose++) {
        FAST_RAM_WORD = 3;
        ModelPose(&motions[i], pose, pose->animation, pose->frame);
    }
    pose = chase_rider_poses;
    for (i = 0; i < rider_model_file[0]; i++, pose++) {
        if (pose->tintOff == 1) {
            SET_TINT(hit_tint, pose);
            ModelTint(&motions[i], &hit_tint);
            pose->tintOff = 0;
        }
        if (pose->flash > 0) {
            pose->flash -= 0x80;
            SET_TINT(hit_tint, pose);
            ModelTint(&motions[i], &hit_tint);
            if (pose->flash < 0) {
                pose->flash = 0;
            }
            pose->tintOff = 1;
        }
    }
    for (i = 0; i < rider_model_file[0]; i++) {
        ModelDraw(&motions[i]);
    }
}
