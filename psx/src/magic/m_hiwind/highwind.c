/* The limit break Highwind: the airship fires two salvos of missiles at the targets, 60 to 89 and 102 to 131 frames in. Then a pillar of
 * light stands over them, with a flash and a ring of flames. */
#include "../m_heatbu/special_effects.h"

#define LAUNCH_SOUND 539
#define IMPACT_SOUND 547
#define PILLAR_SOUND 124
#define FINALE 140                      /* the frame of the pillar */
#define FULL_TURN 0x1000

#define ACTOR_PLACE(actor) ((SVECTOR *)&battleModels[actor].place.vx)

extern u8 highwind_limit_textures[];
extern s32 highwind_limit_trail_frames;
extern s32 highwind_limit_flame_frames;
extern s32 highwind_limit_blast_frames;
extern SpriteFrameRequest highwind_limit_blast_request;
extern s16 highwind_limit_flash_level;
extern SpriteFrameRequest highwind_limit_flame_request;
extern VECTOR highwind_limit_flame_scale;
extern TintedSpriteRequest highwind_limit_trail_request;
extern VECTOR highwind_limit_missile_scale;
extern ModelDrawRequest highwind_limit_missile_request;
extern SVECTOR highwind_limit_missile_turn;
extern ModelDrawRequest highwind_limit_pillar_request;
extern SVECTOR highwind_limit_pillar_turn;
extern VECTOR highwind_limit_pillar_scale;
extern s16 highwind_limit_message_count;
extern void *highwind_limit_packet_pointer;
extern s16 highwind_limit_targets;
extern SVECTOR highwind_limit_centre;

extern void HighwindLimitPacketBufferTask(void);

/*
 * @routine m_hiwind 801B0094 DrawHighwindLimitBlastTask
 * WHAT IT DOES: Draws the explosion of one missile.
 * HOW: Shows one picture of its sprite each frame and ends the task after the last.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHighwindLimitBlastTask(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x3000, 0);
    highwind_limit_blast_request.frame = task->frame;
    highwind_limit_packet_pointer = DrawEffectSpriteFrame(&highwind_limit_blast_request, battle_frame->depths, 12, highwind_limit_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= highwind_limit_blast_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B0150 FlashHighwindLimitScreenTask
 * WHAT IT DOES: Lets the screen flash white.
 * HOW: The flash gets weaker by 15 each frame, for 16 frames.
 * Entry: nothing. Exit: nothing.
 */
void FlashHighwindLimitScreenTask(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    battle_packet_pointer = AddScreenColour(highwind_limit_flash_level, highwind_limit_flash_level, highwind_limit_flash_level);
    if (!battle_paused) {
        highwind_limit_flash_level -= 15;
        task->frame++;
        if (task->frame == 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B01EC DrawHighwindLimitFlameTask
 * WHAT IT DOES: Draws one flame of the ring.
 * HOW: The flame stands upright in the world and is turned round that axis to the camera. One picture of its sprite shows each frame.
 * Entry: nothing; the running task has the place, and the turn where others have their step. Exit: nothing.
 */
void DrawHighwindLimitFlameTask(void)
{
    ShownEffectTask *task;
    MATRIX flame;
    MATRIX seen;

    task = RUNNING_TASK;
    RotMatrixYXZ((SVECTOR *)&task->stepX, &flame);
    flame.t[0] = task->place.vx;
    flame.t[1] = task->place.vy;
    flame.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &flame, &seen);
    OrthonormalizeFromSecondColumn(&seen);
    ScaleMatrix(&seen, &highwind_limit_flame_scale);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    highwind_limit_flame_request.frame = task->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&highwind_limit_flame_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == highwind_limit_flame_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B0300 StartHighwindLimitFlamesTask
 * WHAT IT DOES: Starts the flames round the pillar.
 * HOW: For 16 frames three new ones a frame, at random places on a circle of 1000 round the middle of the targets. Each leans outward by a
 *      random angle.
 * Entry: nothing. Exit: nothing.
 */
void StartHighwindLimitFlamesTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *flame;
    s16 i;
    s16 angle;

    task = RUNNING_TASK;
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            angle = rand() % FULL_TURN;
            flame = START_TASK(DrawHighwindLimitFlameTask);
            flame->place.vx = highwind_limit_centre.vx;
            flame->place.vy = highwind_limit_centre.vy;
            flame->place.vz = highwind_limit_centre.vz;
            flame->place.vx += rsin(angle) * 1000 >> 12;
            flame->place.vz += rcos(angle) * 1000 >> 12;
            flame->stepX = -500 - rand() % 500;
            flame->stepY = angle;
            flame->stepZ = 0;
        }
        task->frame++;
        if (task->frame == 16) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B04B4 DrawHighwindLimitTrailTask
 * WHAT IT DOES: Draws one puff of the trail a missile leaves behind.
 * HOW: Nothing shows for two frames. Then its sprite plays, the first picture bright and the others dim.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHighwindLimitTrailTask(void)
{
    ShownEffectTask *task;
    s32 shade;

    task = RUNNING_TASK;
    if (task->frame > 1) {
        PlaceScaledBillboard(&task->place, 0x1C00, 0);
        highwind_limit_trail_request.frame = task->frame - 2;
        if (task->frame == 2) {
            shade = 128;
        } else {
            shade = 32;
        }
        highwind_limit_trail_request.colour.b = shade;
        highwind_limit_trail_request.colour.g = shade;
        highwind_limit_trail_request.colour.r = shade;
        highwind_limit_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&highwind_limit_trail_request, battle_frame->depths, 12, highwind_limit_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == highwind_limit_trail_frames + 2) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B05B4 DrawHighwindLimitMissileTask
 * WHAT IT DOES: Moves and draws one missile.
 * HOW: The model points along its way, which bends upward by 60 each frame. It leaves a puff behind each frame, and an explosion
 *      after ten.
 * Entry: nothing; the running task has the place and the step. Exit: nothing.
 */
void DrawHighwindLimitMissileTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    MATRIX missile;
    MATRIX way;
    MATRIX seen;

    task = RUNNING_TASK;
    BuildDirectionMatrix((SVECTOR *)&task->stepX, &way);
    RotMatrixYXZ(&highwind_limit_missile_turn, &missile);
    MulMatrix0(&way, &missile, &missile);
    ScaleMatrix(&missile, &highwind_limit_missile_scale);
    missile.t[0] = task->place.vx;
    missile.t[1] = task->place.vy;
    missile.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &missile, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    SetFarColor(0, 0, 0);
    highwind_limit_packet_pointer = DrawEffectModel(&highwind_limit_missile_request, battle_frame->depths, 12, highwind_limit_packet_pointer);
    if (!battle_paused) {
        task->place.vx += task->stepX;
        task->place.vy += task->stepY;
        task->place.vz += task->stepZ;
        task->stepY -= 60;
        piece = START_TASK(DrawHighwindLimitTrailTask);
        piece->place.vx = task->place.vx;
        piece->place.vy = task->place.vy;
        piece->place.vz = task->place.vz;
        task->frame++;
        if (task->frame == 10) {
            piece = START_TASK(DrawHighwindLimitBlastTask);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B0798 DrawHighwindLimitPillarTask
 * WHAT IT DOES: Draws the pillar of light.
 * HOW: The pillar gets thinner over 20 frames and keeps its height.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawHighwindLimitPillarTask(void)
{
    ShownEffectTask *task;
    MATRIX pillar;
    MATRIX seen;

    task = RUNNING_TASK;
    RotMatrix(&highwind_limit_pillar_turn, &pillar);
    highwind_limit_pillar_scale.vx = highwind_limit_pillar_scale.vz = (20 - task->frame) * 0x640;
    ScaleMatrix(&pillar, &highwind_limit_pillar_scale);
    pillar.t[0] = task->place.vx;
    pillar.t[1] = task->place.vy;
    pillar.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &pillar, &seen);
    SetRotMatrix(&seen);
    SetTransMatrix(&seen);
    SetFarColor(0, 0, 0);
    highwind_limit_packet_pointer = DrawEffectModel(&highwind_limit_pillar_request, battle_frame->depths, 12, highwind_limit_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B08DC DirectHighwindLimitTask
 * WHAT IT DOES: Runs the limit break frame by frame.
 * HOW: Two of three frames of a salvo send off a missile, from a random place on a circle of 1000 round the ship. A third of the
 *      missiles goes to the edge of a circle of 4000 round the middle of the targets, the rest anywhere in a square of 3000. Every third
 *      frame from the first impact on tells the battle of one hit. Frame 140 opens the pillar and reports the last hit on every target,
 *      frame 170 ends the task.
 * Entry: nothing; the running task has the place of the ship. Exit: nothing.
 */
void DirectHighwindLimitTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *piece;
    EffectMessage *message;
    SVECTOR unused;
    SVECTOR aim;
    MATRIX unusedMatrix;
    s16 angle;
    s16 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 53) {
            sound_command = 41;
            sound_first_value = SOUND_IN_THE_MIDDLE;
            sound_second_value = LAUNCH_SOUND;
            RunSoundCommand();
        }
        if (task->frame == 69 || task->frame == 111) {
            sound_command = 40;
            sound_first_value = SOUND_IN_THE_MIDDLE;
            sound_second_value = IMPACT_SOUND;
            RunSoundCommand();
        }
        if (((task->frame >= 60 && task->frame < 90) || (task->frame >= 102 && task->frame < 132)) && task->frame % 3) {
            piece = START_TASK(DrawHighwindLimitMissileTask);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            angle = rand() % FULL_TURN;
            piece->place.vx += rsin(angle) * 1000 >> 12;
            piece->place.vz += rcos(angle) * 1000 >> 12;
            aim.vx = highwind_limit_centre.vx;
            aim.vy = highwind_limit_centre.vy;
            aim.vz = highwind_limit_centre.vz;
            if (rand() % 3 == 0) {
                angle = rand() % FULL_TURN;
                aim.vx += rsin(angle) * 4000 >> 12;
                aim.vz += rcos(angle) * 4000 >> 12;
            } else {
                aim.vx += rand() % 3000 - 1500;
                aim.vz += rand() % 3000 - 1500;
            }
            piece->stepX = (aim.vx - piece->place.vx) / 10;
            piece->stepY = 600;
            piece->stepZ = (aim.vz - piece->place.vz) / 10;
        }
        if (((task->frame >= 69 && task->frame < 96) || (task->frame >= 111 && task->frame < 138)) && task->frame % 3 == 0) {
            message = NewEffectMessage(10);
            message->target = effectTargetList[highwind_limit_message_count];
            message->angle = highwind_limit_message_count;
            highwind_limit_message_count++;
        }
        if (task->frame == FINALE) {
            piece = START_TASK(DrawHighwindLimitPillarTask);
            piece->place.vx = highwind_limit_centre.vx;
            piece->place.vy = highwind_limit_centre.vy;
            piece->place.vz = highwind_limit_centre.vz;
            StartEffectTask(FlashHighwindLimitScreenTask);
            StartEffectTask(StartHighwindLimitFlamesTask);
            sound_command = 40;
            sound_first_value = SOUND_IN_THE_MIDDLE;
            sound_second_value = PILLAR_SOUND;
            RunSoundCommand();
        }
        if (task->frame == FINALE) {
            for (i = 0; i < ACTORS; i++) {
                if (highwind_limit_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
        if (task->frame == 170) {
            cinematicEffectActive = 0;
            task->state = -1;
        }
    }
}

/*
 * @routine m_hiwind 801B0E48 StartHighwindLimit
 * WHAT IT DOES: Loads the textures and starts Highwind.
 * HOW: The missiles come from 4000 above the attacker. The effect takes over the camera and hides the battle's text.
 * Entry: targets: the mask of the targets. attacker: the actor who attacks. Exit: nothing.
 */
void StartHighwindLimit(s32 targets, s32 attacker)
{
    ShownEffectTask *task;

    StartEffectTask(HighwindLimitPacketBufferTask);
    EffectTexturesLoad(highwind_limit_textures, 0, 0, 0);
    highwind_limit_targets = targets;
    task = START_TASK(DirectHighwindLimitTask);
    GetTargetsCentre(targets, &highwind_limit_centre);
    task->place.vx = ACTOR_PLACE(attacker)->vx;
    task->place.vy = ACTOR_PLACE(attacker)->vy;
    task->place.vz = ACTOR_PLACE(attacker)->vz;
    task->place.vy = -4000;
    cinematicEffectActive = 1;
}
