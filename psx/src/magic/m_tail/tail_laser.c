/* The enemy attack Tail Laser: a beam from the attacker's tail sweeps over the ground, and explosions follow where it passes a target. */

/* attack_calls.h has the sound driver's command and its values as plain numbers. Here they are arrays, of which the first entry is used: the
 * order of the stores shows it. Its declarations are kept out of the way of the ones below. */
#define sound_command soundCommandAsInAttackCallsHeader
#define sound_first_value soundPanAsInAttackCallsHeader
#define sound_second_value soundNumberAsInAttackCallsHeader
#include "../m_gas/attack_calls.h"
#undef sound_command
#undef sound_first_value
#undef sound_second_value

#define SWEEP_FRAMES 15
#define RUBBLE_PIECES 12
#define HIT_FRAMES 30

/* The numbers of an actor's parts, as they lie in its record: the centre first, then the places it attacks from. */
typedef struct {
    u8 parts[0xB9C];
} ActorPartNumbers;

#define TAIL_PART 15

extern s16 sound_command[];
extern s32 sound_first_value[];
extern s32 sound_second_value[];
extern ActorPartNumbers actor_part_numbers[];
extern u8 tail_laser_textures[];
extern SpriteSequence tail_laser_light_animation;
extern ModelDrawRequest tail_laser_beam_request;
extern VECTOR tail_laser_beam_scale;
extern SVECTOR tail_laser_beam_turn;
extern ModelDrawRequest tail_laser_blast_request;
extern VECTOR tail_laser_blast_scale;
extern SVECTOR tail_laser_blast_turn;
extern SpriteFrameRequest tail_laser_light_request;
extern ModelDrawRequest tail_laser_glow_request;
extern void *tail_laser_packet_pointer;
extern SVECTOR tail_laser_origin;
extern s16 tail_laser_targets;

extern s32 SquareRoot0(s32 n);

extern void TailLaserPacketBufferTask(void);
extern void DrawTailLaserPicture(void);
extern void DrawTailLaserSmoke(void);
extern void DrawTailLaserFragment(void);
extern void DrawTailLaserSpark(void);

/*
 * @routine m_tail 801B0684 DrawTailLaserBeam
 * WHAT IT DOES: Draws the beam as it was in one frame of the sweep.
 * HOW: A model that starts at the tail, points at the beam's place on the ground and is as long as the way there. It gets darker for 4 frames and
 *      ends.
 * Entry: nothing; the running task holds the place on the ground in step. Exit: the packet pointer moves on.
 */
void DrawTailLaserBeam(void)
{
    MATRIX direction;
    MATRIX matrix;
    MATRIX view;
    SVECTOR way;
    MovingEffectTask *beam;
    s16 length;

    beam = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&tail_laser_beam_turn, &matrix);
    way.vx = beam->step.vx - tail_laser_origin.vx;
    way.vy = beam->step.vy - tail_laser_origin.vy;
    way.vz = beam->step.vz - tail_laser_origin.vz;
    length = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
    BuildDirectionMatrix(&way, &direction);
    MulMatrix0(&direction, &matrix, &matrix);
    tail_laser_beam_scale.vy = (length << 12) / 0xA28;
    ScaleMatrix(&matrix, &tail_laser_beam_scale);
    matrix.t[0] = tail_laser_origin.vx;
    matrix.t[1] = tail_laser_origin.vy;
    matrix.t[2] = tail_laser_origin.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    tail_laser_beam_request.fade = beam->frame * 0x400;
    DRAW_MODEL(&tail_laser_beam_request, tail_laser_packet_pointer);
    if (!battle_paused) {
        beam->frame++;
        if (beam->frame == 4) {
            beam->state = -1;
        }
    }
}

/*
 * @routine m_tail 801B0894 DrawTailLaserBlast
 * WHAT IT DOES: Draws one blast that spreads over the ground at a target.
 * HOW: A model that gets wider by a sine and fades by a cosine over 30 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawTailLaserBlast(void)
{
    MATRIX view;
    MATRIX matrix;
    MovingEffectTask *blast;

    blast = &effect_tasks[current_effect_task];
    RotMatrixYXZ(&tail_laser_blast_turn, &matrix);
    tail_laser_blast_scale.vx = tail_laser_blast_scale.vz = (rsin(blast->frame * 34) * 0x2000 >> 12) + 0x2000;
    ScaleMatrix(&matrix, &tail_laser_blast_scale);
    matrix.t[0] = blast->place.vx;
    matrix.t[1] = blast->place.vy;
    matrix.t[2] = blast->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    tail_laser_blast_request.fade = rcos(blast->frame * 34) * 128 >> 12;
    DRAW_MODEL(&tail_laser_blast_request, tail_laser_packet_pointer);
    if (!battle_paused) {
        blast->frame++;
        if (blast->frame == HIT_FRAMES) {
            blast->state = -1;
        }
    }
}

/*
 * @routine m_tail 801B09E8 RunTailLaserHit
 * WHAT IT DOES: Runs what happens at a target after the beam has passed it.
 * HOW: Frame 0 throws 12 pieces out in a circle. Frames 0, 4 and 8 start a blast each on the edge of the target's body, a third of a turn apart.
 *      Frames 0 to 5 start two puffs each, frames 19 to 29 two explosions each. The target is hit in frame 20. The task ends after
 *      30 frames.
 * Entry: nothing; the running task holds the target's middle in step and its number. Exit: nothing.
 */
void RunTailLaserHit(void)
{
    MATRIX matrix;
    SVECTOR turn;
    SVECTOR way;
    MovingEffectTask *hit;
    MovingEffectTask *started;
    s16 i;
    s16 angle;
    s16 radius;

    hit = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (hit->frame == 0) {
            for (i = 0; i < RUBBLE_PIECES; i++) {
                started = &drawTasks[StartDrawTask(DrawTailLaserSpark)];
                started->place.vx = hit->step.vx;
                started->place.vy = 0;
                started->place.vz = hit->step.vz;
                angle = -rand() % 0x400;
                started->valueC = angle;
                way.vx = rcos(angle) * 160 >> 12;
                way.vy = rsin(angle) * 160 >> 12;
                way.vz = 0;
                turn.vx = turn.vz = 0;
                started->stepC = turn.vy = i * 0x100;
                RotMatrixYXZ(&turn, &matrix);
                ApplyMatrixSV(&matrix, &way, &started->step);
            }
        }
        if (hit->frame < 12 && hit->frame % 4 == 0) {
            i = hit->frame >> 2;
            radius = battleModels[hit->target].bodyRadius;
            started = &effect_tasks[StartEffectTask(DrawTailLaserBlast)];
            started->place.vx = hit->step.vx + (rsin(i * 0x555) * radius >> 12);
            started->place.vy = 0;
            started->place.vz = hit->step.vz + (rcos(i * 0x555) * radius >> 12);
        }
        if (hit->frame < 6) {
            for (i = 0; i < 2; i++) {
                started = &effect_tasks[StartEffectTask(DrawTailLaserSmoke)];
                started->place.vx = hit->step.vx + rand() % 1600 - 800;
                started->place.vy = -rand() % 500;
                started->place.vz = hit->step.vz + rand() % 1600 - 800;
            }
        }
        if (hit->frame > 18 && hit->frame < HIT_FRAMES) {
            started = &drawTasks[StartDrawTask(DrawTailLaserPicture)];
            started->place.vx = hit->step.vx + rand() % 1200 - 600;
            started->place.vy = hit->step.vy + -rand() % 500 - 200;
            started->place.vz = hit->step.vz + rand() % 1200 - 600;
            started->stepC = rand() % 2 + 2;
            started = &drawTasks[StartDrawTask(DrawTailLaserPicture)];
            started->place.vx = hit->step.vx + rand() % 1200 - 600;
            started->place.vy = hit->step.vy + -rand() % 500 - 200;
            started->place.vz = hit->step.vz + rand() % 1200 - 600;
            started->stepC = rand() % 2;
        }
        if (hit->frame == 20) {
            ShowTargetHit(hit->target);
        }
        hit->frame++;
        if (hit->frame == HIT_FRAMES) {
            hit->state = -1;
        }
    }
}

/*
 * @routine m_tail 801B0FA4 SweepTailLaser
 * WHAT IT DOES: Sweeps the beam over the ground past the targets.
 * HOW: Draws the light at the tail, a sprite and a model. Each frame leaves one beam at the present place, moves the place on, throws up a glowing
 *      piece in every second frame and starts a small explosion. A target closer than 600 along the x axis is hit: its own task starts,
 *      its bit is taken out and a sound is played. It ends after 15 frames.
 * Entry: nothing; the running task holds the place on the ground and the step. Exit: the packet pointer moves on.
 */
void SweepTailLaser(void)
{
    SVECTOR middle;
    MovingEffectTask *sweep;
    MovingEffectTask *started;
    s32 distance;
    s16 i;
    s16 angle;

    sweep = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&tail_laser_origin, 0x3000, 0);
    tail_laser_light_request.frame = sweep->frame % tail_laser_light_animation.frames;
    DRAW_SPRITE(&tail_laser_light_request, tail_laser_packet_pointer);
    PlaceScaledBillboard(&tail_laser_origin, 0x1000, 0);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&tail_laser_glow_request, tail_laser_packet_pointer);
    if (!battle_paused) {
        started = &effect_tasks[StartEffectTask(DrawTailLaserBeam)];
        started->step.vx = sweep->place.vx;
        started->step.vz = sweep->place.vz;
        started->step.vy = 0;
        started->stepC = sweep->frame % 2 + 3;
        sweep->place.vx += sweep->step.vx;
        if (sweep->frame % 2 == 0) {
            started = &effect_tasks[StartEffectTask(DrawTailLaserFragment)];
            started->place.vx = sweep->place.vx;
            started->place.vz = sweep->place.vz;
            started->place.vy = 0;
            angle = rand() % 0x1000;
            started->step.vx = rcos(angle) * 100 >> 12;
            started->step.vz = rsin(angle) * 100 >> 12;
            started->step.vy = -rand() % 200 - 100;
            started->stepC = rand() % 16 + 4;
        }
        started = &drawTasks[StartDrawTask(DrawTailLaserPicture)];
        started->place.vx = sweep->place.vx + rand() % 200 - 100;
        started->place.vz = sweep->place.vz + rand() % 200 - 100;
        started->place.vy = 0;
        started->stepC = 5;
        for (i = 0; i < ACTORS; i++) {
            if (tail_laser_targets & 1 << i) {
                GetActorBonePosition(i, battleModels[i].centerPart, &middle);
                distance = middle.vx - sweep->place.vx;
                if (distance < 0) {
                    distance = -distance;
                }
                if (distance < 600) {
                    started = &effect_tasks[StartEffectTask(RunTailLaserHit)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &started->step);
                    started->target = i;
                    tail_laser_targets ^= 1 << i;
                    sound_command[0] = 41;
                    sound_first_value[0] = SOUND_IN_THE_MIDDLE;
                    sound_second_value[0] = 374;
                    RunSoundCommand();
                }
            }
        }
        sweep->frame++;
        if (sweep->frame == SWEEP_FRAMES) {
            sweep->state = -1;
        }
    }
}

/*
 * @routine m_tail 801B144C RunTailLaser
 * WHAT IT DOES: Runs Tail Laser.
 * HOW: The first frame starts the sweep beside the targets' middle, plays the sound and darkens the stage. After 45 frames the stage gets its light
 *      back and the task ends.
 * Entry: nothing; the running task holds the targets' middle. Exit: nothing.
 */
void RunTailLaser(void)
{
    s32 spare[12];              /* never used; the original keeps room for it */
    MovingEffectTask *task;
    MovingEffectTask *started;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(SweepTailLaser)];
            started->place.vx = task->place.vx + 0x1000;
            started->place.vy = 0;
            started->place.vz = task->place.vz;
            started->step.vx = -546;
            started->step.vy = started->step.vz = 0;
            sound_command[0] = 40;
            sound_first_value[0] = SOUND_IN_THE_MIDDLE;
            sound_second_value[0] = 371;
            RunSoundCommand();
            stage_colour_red = stage_colour_green = stage_colour_blue = 0;
            FadeStageBrightness(0xC00, 10);
        }
        task->frame++;
        if (task->frame == 45) {
            task->state = -1;
            FadeStageBrightness(0, 10);
        }
    }
}

/*
 * @routine m_tail 801B1568 AimTailLaser
 * WHAT IT DOES: Starts the attack Tail Laser.
 * HOW: Starts the task for the packet buffers, keeps the targets, sends the pictures to the texture memory and starts the task that runs the attack.
 *      It finds the tail's place, where the beam comes from, and the middle of all targets.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void AimTailLaser(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(TailLaserPacketBufferTask);
    tail_laser_targets = targets;
    EffectTexturesLoad(tail_laser_textures, 0, 0, 0);
    task = &effect_tasks[StartEffectTask(RunTailLaser)];
    task->otherActor = attacker;
    GetActorBonePosition(attacker, actor_part_numbers[attacker].parts[TAIL_PART], &tail_laser_origin);
    GetTargetsCentre(targets, &task->place);
}
