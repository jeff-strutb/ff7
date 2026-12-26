/* The timetable of the club beam. */
#include "club_beam.h"

#define RAYS 5                          /* of each kind */
#define LARGEST_REACH 1900
#define CARD_LANDS_FRAME 90             /* the beam begins */
#define DARKEN_FRAME 78
#define LIGHTEN_FRAME 142

/* The colour the stage goes to, and how far. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all */
} StageTint;

#define STAGE_TINT ((StageTint *)&stage_colour_red)

/*
 * @routine m_club2 801B2040 RunClubBeamStorm
 * WHAT IT DOES: Runs the beam frame by frame.
 * HOW: In each frame it works out the matrix that turns the rays towards the camera, seen from the middle between source and target. Frame 0 starts
 *      ball, glow and lightning at the source, frame 6 five rays of each kind to random places round the target. Frames 10 to 49 start an explosion
 *      each, and every odd frame from 15 to 39 a stone. Frame 55 tells the battle of the hit; the task ends in frame 60.
 * Entry: nothing; the running task has the target's place, and in target how far round it things happen. Exit: the tasks it starts.
 */
void RunClubBeamStorm(void)
{
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *task;
    BeamTask *made;
    s32 count;
    s32 span;
    s32 half;
    s32 size;
    s32 random;

    task = &effect_tasks[current_effect_task];
    way.vx = camera_eye.vx - (club_beam_source.vx + task->place.vx >> 1);
    way.vy = 0;
    way.vz = camera_eye.vz - (club_beam_source.vz + task->place.vz >> 1);
    VectorNormal(&way, &way);
    count = AngleBetweenVectors(&club_beam_facing_axis, &way, &axis);
    BuildAxisAngleMatrix(count, &club_beam_ray_matrix, &axis);
    if (!battle_paused) {
        if (task->frame == 0) {
            made = (BeamTask *)&effect_tasks[StartEffectTask(DrawClubBeamLightning)];
            made->source.place = club_beam_source;
            made->source.turnA = 0;
            made->source.turnStepA = rand() % 72 + 64;
            made->source.turnB = 0;
            made->source.turnStepB = rand() % 58 + 44;
            made->source.size = 0x5B6;
        }
        if (task->frame == 0) {
            made = (BeamTask *)&effect_tasks[StartEffectTask(DrawClubBeamGlow)];
            made->source.place = club_beam_source;
            made->source.turnA = 224;
            made->source.turnStepA = -(rand() % 30 + 24);
            made->source.turnB = -100;
            made->source.turnStepB = rand() % 20 + 12;
            made->source.size = 0x560;
        }
        if (task->frame == 0) {
            made = (BeamTask *)&effect_tasks[StartEffectTask(DrawClubBeamBall)];
            made->source.place = club_beam_source;
            made->source.turnA = 18;
            made->source.turnStepA = -(rand() % 40 + 36);
            made->source.turnB = 36;
            made->source.turnStepB = rand() % 32 + 22;
            made->source.size = 0x53B;
        }
        if (task->frame == 6) {
            half = task->target;
            span = half * 2;
            for (count = 0; count < RAYS; count++) {
                made = (BeamTask *)&effect_tasks[StartEffectTask(DrawClubBeamRay)];
                made->ray.from = club_beam_source;
                made->ray.to = task->place;
                made->ray.to.vx += rand() % span - half;
                made->ray.to.vy = 0;
                made->ray.to.vz += rand() % span - half;
            }
            for (count = 0; count < RAYS; count++) {
                made = (BeamTask *)&effect_tasks[StartEffectTask(DrawClubBeamThinRay)];
                made->ray.from = club_beam_source;
                made->ray.to = task->place;
                made->ray.to.vx += rand() % span - half;
                made->ray.to.vy = 0;
                made->ray.to.vz += rand() % span - half;
            }
        }
        if (task->frame >= 10 && task->frame <= 49) {
            span = task->target;
            half = span >> 1;
            size = 3200;
            for (count = 0; count < 1; count++) {
                made = (BeamTask *)&effect_tasks[StartEffectTask(DrawClubBeamExplosion)];
                made->explosion.place = task->place;
                made->explosion.place.vx += rand() % span - half;
                made->explosion.place.vy += rand() % span - half;
                made->explosion.place.vz += rand() % span - half;
                random = rand() % 0xE00 + 0xA00;
                made->explosion.target = size * random >> 12;
            }
        }
        if (task->frame >= 14 && task->frame <= 39 && task->frame & 1) {
            count = rand() % 4 + 12;
            half = task->target / 3 * 2;
            span = half * 2;
            made = (BeamTask *)&effect_tasks[StartEffectTask(DrawClubBeamStone)];
            made->stone.place = club_beam_source;
            made->stone.place.pad = count;
            made->stone.step = task->place;
            made->stone.step.vx += rand() % span - half;
            made->stone.step.vy = 0;
            made->stone.step.vz += rand() % span - half;
            made->stone.step.vx = (made->stone.step.vx - made->stone.place.vx) / count;
            made->stone.step.vy = (made->stone.step.vy - made->stone.place.vy) / count;
            made->stone.step.vz = (made->stone.step.vz - made->stone.place.vz) / count;
            made->stone.step.pad = rand() % STONE_KINDS;
            made->stone.turnX = made->stone.turnZ = 0;
            made->stone.turnStepX = rand() % 96 + 48;
            made->stone.turnStepZ = made->stone.turnStepX >> 1;
            size = rand() % 0xE00 + 0xA00;
            random = size * 1764 >> 12;
            made->stone.size = random >> 1;
            made->stone.sizeStep = (random >> 1) / count;
        }
        if (task->frame == 55) {
            ShowTargetHit(club_beam_target);
        }
        if (task->frame >= 60) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_club2 801B2AA8 StartClubBeamStorm
 * WHAT IT DOES: Starts the beam at one target.
 * HOW: Its reach is 672 more than the target's body, but at most 1900. Its source lies 504 above a part of the attacker.
 * Entry: the target's number, the attacker's. Exit: the source is noted.
 */
void StartClubBeamStorm(s32 target, s32 attacker)
{
    SVECTOR unused;             /* the original keeps room for it */
    MovingEffectTask *task;
    s32 reach;

    task = &effect_tasks[StartEffectTask(RunClubBeamStorm)];
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    reach = battleModels[target].bodyRadius + 672;
    if (reach > LARGEST_REACH) {
        reach = LARGEST_REACH;
    }
    task->target = reach;
    GetActorBonePosition(attacker, battleModels[attacker].attachPart10, &club_beam_source);
    club_beam_source.vy -= 504;
    PlayEffectSound(32, GetSoundPan(&task->place), 473);
}

/*
 * @routine m_club2 801B2BD8 RunClubBeamStage
 * WHAT IT DOES: A task that starts the beam when the card has reached the target, and darkens the stage for it.
 * HOW: The stage goes to black from frame 78 to 90, stays black and comes back from frame 142 on. The beam starts in frame 90, the task ends in
 *      frame 150.
 * Entry: nothing; the running task counts the frames. Exit: the level of the stage's fade is set.
 */
void RunClubBeamStage(void)
{
    MovingEffectTask *task;
    s16 level;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == CARD_LANDS_FRAME) {
            StartClubBeamStorm(club_beam_target, club_beam_attacker);
        }
        if (task->frame < DARKEN_FRAME) {
            level = 0;
        } else if (task->frame < CARD_LANDS_FRAME) {
            STAGE_TINT->red = STAGE_TINT->green = STAGE_TINT->blue = 0;
            level = (task->frame - DARKEN_FRAME) * 341;
        } else if (task->frame >= LIGHTEN_FRAME) {
            level = 0x1000 - (task->frame - LIGHTEN_FRAME) * 512;
        } else {
            level = 0x1000;
        }
        if (task->frame >= 150) {
            level = 0;
            task->state = -1;
        }
        STAGE_TINT->level = level;
        task->frame++;
    }
}
