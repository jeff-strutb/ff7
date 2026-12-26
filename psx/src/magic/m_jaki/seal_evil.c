/* The limit break Seal Evil: sparks and streaks of light come together from all sides at each target. */
#include "seal_evil.h"

#define SET_GREY(request, shade) (request).colour.r = (request).colour.g = (request).colour.b = (shade)

/*
 * @routine m_jaki 801B0028 ClearSealEvilParticles
 * WHAT IT DOES: Makes the whole list of particles free.
 * HOW: A particle is in use when it has a routine.
 * Entry: nothing. Exit: the list.
 */
void ClearSealEvilParticles(void)
{
    s32 i;

    for (i = 0; i < PARTICLES; i++) {
        seal_evil_particle_routines[i] = 0;
    }
}

/*
 * @routine m_jaki 801B004C TakeSealEvilParticle
 * WHAT IT DOES: Takes a free particle and gives it its routine.
 * HOW: Goes through the list from its start.
 * Entry: the routine that draws and moves it. Exit: the particle, or 0 when all are in use.
 */
Particle *TakeSealEvilParticle(void (*run)(Particle *particle))
{
    s32 i;

    for (i = 0; i < PARTICLES; i++) {
        if (!seal_evil_particle_routines[i]) {
            seal_evil_particle_routines[i] = run;
            seal_evil_particles[i].kind = 0;
            seal_evil_particles[i].frame = 0;
            return &seal_evil_particles[i];
        }
    }
    return 0;
}

/*
 * @routine m_jaki 801B00C4 RunSealEvilParticles
 * WHAT IT DOES: Draws and moves all particles.
 * HOW: A particle whose kind has become -1 is free again. The task ends when no particle is left and no other task runs.
 * Entry: nothing; the running task. Exit: the list.
 */
void RunSealEvilParticles(void)
{
    ShownEffectTask *task;
    s32 count;
    s32 i;

    task = RUNNING_TASK;
    count = 0;
    for (i = 0; i < PARTICLES; i++) {
        if (seal_evil_particle_routines[i]) {
            seal_evil_particle_routines[i](&seal_evil_particles[i]);
            if (seal_evil_particles[i].kind == -1) {
                seal_evil_particle_routines[i] = 0;
            } else {
                count++;
            }
        }
    }
    if (!count && effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_jaki 801B01BC DrawSealEvilSpark
 * WHAT IT DOES: Draws one spark and moves it on.
 * HOW: A sprite that faces the camera. It gets bright in two frames and dark in three.
 * Entry: the spark. Exit: the packet pointer moves on.
 */
void DrawSealEvilSpark(Particle *particle)
{
    s32 frame;

    frame = particle->frame;
    if (frame < 2) {
        SET_GREY(seal_evil_spark_request, frame * 128 / 2);
    } else {
        frame -= 2;
        if (frame < 3) {
            SET_GREY(seal_evil_spark_request, frame * -128 / 2 + 128);
        } else {
            particle->kind = -1;
            return;
        }
    }
    PlaceScaledBillboard(&particle->place, particle->size, 0);
    seal_evil_spark_request.frame = particle->kind;
    seal_evil_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&seal_evil_spark_request, battle_frame->depths, 12, seal_evil_next_packet);
    particle->frame++;
    particle->place.vx += particle->step.vx;
    particle->place.vy += particle->step.vy;
    particle->place.vz += particle->step.vz;
}

/*
 * @routine m_jaki 801B02C4 DrawSealEvilStreak
 * WHAT IT DOES: Draws one streak of light and moves it on.
 * HOW: A sprite that lies along its own way and is turned about it to the camera. It gets bright in two frames and dark in three.
 * Entry: the streak. Exit: the packet pointer moves on.
 */
void DrawSealEvilStreak(Particle *particle)
{
    MATRIX *matrix;
    VECTOR *scale;
    s32 frame;

    matrix = (MATRIX *)0x1F800000;
    scale = (VECTOR *)(matrix + 1);
    frame = particle->frame;
    if (frame < 2) {
        SET_GREY(seal_evil_streak_request, frame * 128 / 2);
    } else {
        frame -= 2;
        if (frame < 3) {
            SET_GREY(seal_evil_streak_request, frame * -128 / 3 + 128);
        } else {
            particle->kind = -1;
            return;
        }
    }
    particle->matrix->t[0] = particle->place.vx;
    particle->matrix->t[1] = particle->place.vy;
    particle->matrix->t[2] = particle->place.vz;
    CompMatrix(&battle_camera_matrix, particle->matrix, matrix);
    OrthonormalizeFromSecondColumn(matrix);
    scale->vx = scale->vy = scale->vz = particle->size;
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    seal_evil_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&seal_evil_streak_request, battle_frame->depths, 12, seal_evil_next_packet);
    particle->frame++;
    particle->place.vx += particle->step.vx;
    particle->place.vy += particle->step.vy;
    particle->place.vz += particle->step.vz;
}

/*
 * @routine m_jaki 801B0454 StartSealEvilParticles
 * WHAT IT DOES: Starts the particles of one target, for 15 frames.
 * HOW: Each begins five steps away in a direction by chance, from level to straight up, and so reaches the target when it goes dark. A streak also
 *      gets a matrix that lays it along its way, from a list that goes round.
 * Entry: nothing; the running task holds the target's middle. Exit: the list of particles.
 */
void StartSealEvilParticles(void)
{
    SVECTOR *way;
    MATRIX *matrix;
    s32 i;
    ShownEffectTask *task;
    Particle *particle;

    task = RUNNING_TASK;
    way = (SVECTOR *)0x1F800000;
    matrix = (MATRIX *)(way + 1);
    for (i = 0; i < seal_evil_sparks_per_frame; i++) {
        particle = TakeSealEvilParticle(DrawSealEvilSpark);
        way->vx = 0;
        way->vy = rand() & 0xFFF;
        way->vz = -(rand() & 0x7FF);
        RotMatrixYXZ(way, matrix);
        way->vx = rand() % 500 + 500;
        way->vy = 0;
        way->vz = 0;
        ApplyMatrixSV(matrix, way, way);
        particle->place.vx = task->place.vx + way->vx * 5;
        particle->place.vy = task->place.vy + way->vy * 5;
        particle->place.vz = task->place.vz + way->vz * 5;
        particle->step.vx = -way->vx;
        particle->step.vy = -way->vy;
        particle->step.vz = -way->vz;
        particle->size = rand() % 0x1000 + 0x1000;
        particle->kind = rand() % 3;
    }
    for (i = 0; i < seal_evil_streaks_per_frame; i++) {
        particle = TakeSealEvilParticle(DrawSealEvilStreak);
        way->vx = 0;
        way->vy = rand() & 0xFFF;
        way->vz = -(rand() & 0x7FF);
        RotMatrixYXZ(way, matrix);
        way->vx = rand() % 500 + 500;
        way->vy = 0;
        way->vz = 0;
        ApplyMatrixSV(matrix, way, way);
        particle->place.vx = task->place.vx + way->vx * 5;
        particle->place.vy = task->place.vy + way->vy * 5;
        particle->place.vz = task->place.vz + way->vz * 5;
        particle->step.vx = -way->vx;
        particle->step.vy = -way->vy;
        particle->step.vz = -way->vz;
        particle->size = rand() % 0x1000 + 0x1000;
        particle->kind = rand() % 3;
        BuildDirectionMatrix(way, matrix);
        MulMatrix0(matrix, &seal_evil_streak_turn, &seal_evil_streak_matrices[seal_evil_next_matrix]);
        particle->matrix = &seal_evil_streak_matrices[seal_evil_next_matrix];
        seal_evil_next_matrix = (seal_evil_next_matrix + 1) % PARTICLES;
    }
    task->frame++;
    if (task->frame >= 15) {
        task->state = -1;
    }
}

/*
 * @routine m_jaki 801B08A8 RunSealEvilOnTarget
 * WHAT IT DOES: Runs the effect on one target.
 * HOW: The particles start at once, the target is hit in frame 15, and the task ends in frame 35.
 * Entry: nothing; the running task holds the target and its middle. Exit: the particles' task.
 */
void RunSealEvilOnTarget(void)
{
    TargetTask *task;
    ShownEffectTask *source;

    task = (TargetTask *)RUNNING_TASK;
    if (!task->frame) {
        source = START_TASK(StartSealEvilParticles);
        source->place = task->place;
    }
    if (task->frame == 15) {
        ShowTargetHit(task->target);
    }
    if (task->frame == 35) {
        task->target = -1;
    }
    task->frame++;
}

/*
 * @routine m_jaki 801B09F0 RunSealEvilLights
 * WHAT IT DOES: Makes the sounds and lets the screen flash white twice.
 * HOW: A timetable: the first sound at once, white with a sound in frames 25 and 30, back from white from frames 26 and 31 on.
 * Entry: nothing; the running task counts the frames. Exit: it ends in frame 35.
 */
void RunSealEvilLights(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (!task->frame) {
            PlayEffectSound(32, GetTargetsSoundPan(seal_evil_targets), 577);
        }
        if (task->frame == 25) {
            FadeScreenToWhite(1);
            PlayEffectSound(32, 64, 393);
        } else if (task->frame == 26) {
            FadeScreenFromWhite(5);
        } else if (task->frame == 30) {
            FadeScreenToWhite(1);
            PlayEffectSound(32, 64, 393);
        } else if (task->frame == 31) {
            FadeScreenFromWhite(10);
        }
        if (task->frame == 35) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_jaki 801B0B40 StartSealEvil
 * WHAT IT DOES: Starts Seal Evil: its textures, its packets, its lists and one task for each target.
 * HOW: The more targets there are, the fewer particles each gets in a frame, as they share 14.
 * Entry: the targets, one bit for each actor; the caster. Exit: the running tasks.
 */
void StartSealEvil(s32 targets, s32 caster)
{
    EffectTexturesLoad(seal_evil_textures, 0, 0, 0);
    seal_evil_targets = targets;
    seal_evil_sparks_per_frame = seal_evil_streaks_per_frame = 14 / CountTargets(targets);
    ClearSealEvilParticles();
    StartEffectTask(SealEvilPacketBufferTask);
    ForEachTarget(targets, caster, 0, StartSealEvilOnTarget);
    StartEffectTask(RunSealEvilParticles);
    StartEffectTask(RunSealEvilLights);
}
