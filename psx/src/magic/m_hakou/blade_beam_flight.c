/* The timetable of Blade Beam: the first beam and its burst, and the smaller beams that go on from the first target. */
#include "blade_beam.h"

extern u8 hakou_actor_not_third_target;

extern void MagicNothing(void);

/*
 * @routine m_hakou 801B11D0 RunBladeBeam
 * WHAT IT DOES: Runs the flight of the first beam and its burst on the target.
 * HOW: Frame 0 starts the beam at the actor with an eighth of the way to the target as its step. In frame 8 it is there: flashes of light are
 *      started and either 50 puffs that spread and stop, or, when the beam is to split, 100 short lines that fly on evenly. A flag of the
 *      battle makes the choice. In both cases the pieces fly in random directions, mostly upwards, at 200 to 799 units a frame. The battle is
 *      told of the hit in the same frame, and the task ends after frame 20.
 * Entry: nothing; the running draw task knows the two actors. Exit: the place of the target is kept for the smaller beams.
 */
void RunBladeBeam(void)
{
    SVECTOR unused;
    SVECTOR back;
    ActorPairTask *task;
    BeamTask *part;
    BurstPiece *piece;
    SVECTOR *speed;
    SVECTOR *turn;
    MATRIX *direction;
    s32 i;

    task = RUNNING_PAIR_TASK;
    speed = (SVECTOR *)0x1F800000;
    turn = (SVECTOR *)0x1F800008;
    direction = (MATRIX *)0x1F800010;
    if (!battle_paused) {
        if (task->frame == 0) {
            part = START_BEAM_TASK(DrawBladeBeam);
            GetActorBonePosition(task->attacker, battleModels[task->attacker].centerPart, &part->place);
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &blade_beam_hit_place);
            blade_beam_split_start = blade_beam_hit_place;
            part->step.vx = (blade_beam_hit_place.vx - part->place.vx) / 8;
            part->step.vy = (blade_beam_hit_place.vy - part->place.vy) / 8;
            part->step.vz = (blade_beam_hit_place.vz - part->place.vz) / 8;
            back.vx = -part->step.vx;
            back.vy = -part->step.vy;
            back.vz = -part->step.vz;
            BuildDirectionMatrix(&back, blade_beam_next_matrix);
            part->direction = blade_beam_next_matrix++;
        }
        if (task->frame == 8) {
            if (!hakou_actor_not_third_target) {
                for (i = 0; i < PUFFS; i++) {
                    piece = &blade_beam_pieces[i];
                    piece->state = (rand() & 1) + 1;
                    piece->size = rand() % 0x1000 + 0x2000;
                    piece->place = blade_beam_hit_place;
                    speed->vx = 0;
                    speed->vy = 0;
                    speed->vz = rand() % 600 + 200;
                    turn->vx = rand() % 0x900 - 128;
                    turn->vy = rand() & 0xFFF;
                    turn->vz = 0;
                    RotMatrixYXZ(turn, direction);
                    ApplyMatrixSV(direction, speed, &piece->step);
                }
                StartDrawTask(DrawBladeBeamPuffs);
                part = START_BEAM_TASK(StartBladeBeamFlashes);
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &part->place);
            } else {
                for (i = 0; i < SPARKS; i++) {
                    piece = &blade_beam_pieces[i];
                    piece->place = blade_beam_hit_place;
                    piece->state = 0;
                    piece->size = 0;
                    speed->vx = 0;
                    speed->vy = 0;
                    speed->vz = rand() % 600 + 200;
                    turn->vx = rand() % 0x900 - 128;
                    turn->vy = rand() & 0xFFF;
                    turn->vz = 0;
                    RotMatrixYXZ(turn, direction);
                    ApplyMatrixSV(direction, speed, &piece->step);
                }
                StartDrawTask(DrawBladeBeamSparks);
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, speed);
                part = START_BEAM_TASK(StartBladeBeamFlashes);
                part->place = *speed;
            }
        }
        if (task->frame == 8) {
            ShowTargetHit(task->target);
            PlayEffectSound(32, GetSoundPan(&battleModels[task->target].place), 27);
        }
        if (task->frame == 20) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hakou 801B17D8 RunBladeBeamSplit
 * WHAT IT DOES: Runs the flight of one smaller beam and tells the battle of its hit.
 * HOW: Frame 0 starts the beam where the first one ended, with an eighth of the way to its target as its step. Frame 8 is the hit; after frame
 *      20 the effect counts as over.
 * Entry: nothing; the running draw task knows the target. Exit: the flag that the effect is over.
 */
void RunBladeBeamSplit(void)
{
    SVECTOR unused;
    SVECTOR back;
    ActorPairTask *task;
    BeamTask *part;

    task = RUNNING_PAIR_TASK;
    if (!battle_paused) {
        if (task->frame == 0) {
            part = START_BEAM_TASK(DrawBladeBeam);
            part->place = blade_beam_split_start;
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &blade_beam_split_hit_place);
            part->step.vx = (blade_beam_split_hit_place.vx - part->place.vx) / 8;
            part->step.vy = (blade_beam_split_hit_place.vy - part->place.vy) / 8;
            part->step.vz = (blade_beam_split_hit_place.vz - part->place.vz) / 8;
            back.vx = -part->step.vx;
            back.vy = -part->step.vy;
            back.vz = -part->step.vz;
            BuildDirectionMatrix(&back, blade_beam_next_matrix);
            part->direction = blade_beam_next_matrix++;
        }
        if (task->frame == 8) {
            ShowTargetHit(task->target);
        }
        if (task->frame == 20) {
            blade_beam_over = 1;
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_hakou 801B19CC WaitForBladeBeam
 * WHAT IT DOES: Waits 30 frames and then sends the beam off.
 * HOW: In the 30th frame the task of the flight is started for the same two actors, this task ends and the sound is played.
 * Entry: nothing; the running draw task knows the two actors. Exit: nothing.
 */
void WaitForBladeBeam(void)
{
    ActorPairTask *task;
    ActorPairTask *flight;

    task = RUNNING_PAIR_TASK;
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 30) {
            flight = START_PAIR_TASK(RunBladeBeam);
            flight->target = task->target;
            flight->attacker = task->attacker;
            task->state = -1;
            PlayEffectSound(32, GetSoundPan(&battleModels[task->attacker].place), 371);
        }
    }
}

/*
 * @routine m_hakou 801B1AAC StartBladeBeamSplitOnTarget
 * WHAT IT DOES: Starts the task of one smaller beam.
 * HOW: The first target takes the place of the attacker.
 * Entry: the target. Exit: nothing.
 */
void StartBladeBeamSplitOnTarget(s32 target)
{
    ActorPairTask *task;

    task = START_PAIR_TASK(RunBladeBeamSplit);
    task->target = target;
    task->attacker = blade_beam_first_target;
}

/*
 * @routine m_hakou 801B1B04 BladeBeamPacketTask
 * WHAT IT DOES: Gives Blade Beam a fresh buffer for its drawing packets each frame.
 * HOW: Two buffers in turn, one for each picture that is built. Goes on until the effect counts as over and no effect task runs any more.
 * Entry: nothing; the frame of the running draw task says which buffer. Exit: the packet pointer.
 */
void BladeBeamPacketTask(void)
{
    MovingEffectTask *task;

    task = &drawTasks[currentDrawTask];
    blade_beam_packet_pointer = blade_beam_packet_buffers[task->frame];
    task->frame ^= 1;
    if (blade_beam_over == 1 && effect_task_count == 0) {
        task->state = -1;
    }
}

/*
 * @routine m_hakou 801B1B78 StartBladeBeam
 * WHAT IT DOES: Starts the first beam of Blade Beam.
 * HOW: Loads the textures and starts the task of the packet buffers. Only the first actor of the mask is taken as the target, and it is
 *      remembered as the place the smaller beams start from. The list of matrices is set back to its beginning.
 * Entry: the mask of the targets, the attacker. Exit: the first target, the task of the buffers, the flags.
 */
void StartBladeBeam(s32 targets, s32 attacker)
{
    ActorPairTask *task;
    s32 i;

    EffectTexturesLoad(blade_beam_textures, 0, 0, 0);
    blade_beam_packet_task = &drawTasks[StartDrawTask(BladeBeamPacketTask)];
    blade_beam_over = 0;
    blade_beam_is_first = 1;
    for (i = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            break;
        }
    }
    blade_beam_first_target = i;
    task = START_PAIR_TASK(WaitForBladeBeam);
    task->target = i;
    task->attacker = attacker;
    blade_beam_next_matrix = blade_beam_matrices;
}

/*
 * @routine m_hakou 801B1C64 StartBladeBeamSplit
 * WHAT IT DOES: Starts a smaller beam from the first target to every other target.
 * HOW: When the attacker is among the targets nothing is shown and the effect counts as over. The first target is given as the actor the
 *      beams come from.
 * Entry: the mask of the targets, the attacker. Exit: the flags, the mask.
 */
void StartBladeBeamSplit(s32 targets, s32 attacker)
{
    if (targets & 1 << attacker) {
        blade_beam_over = 1;
    } else {
        blade_beam_is_first = 0;
        blade_beam_next_matrix = blade_beam_matrices;
        blade_beam_split_targets = targets;
        ForEachTarget(targets, blade_beam_first_target, 0, StartBladeBeamSplitOnTarget);
        PlayEffectSound(32, GetSoundPan(&battleModels[blade_beam_first_target].place), 419);
        MagicNothing();
    }
}
