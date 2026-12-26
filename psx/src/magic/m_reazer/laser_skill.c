/* The enemy skill Laser: twelve beams leave the attacker backwards, turn, and wind their way into the target. */
#include "laser_skill.h"

#define BEAMS 12
#define TRAIL_PLACES 24

/* The beams that must arrive before the effect comes to its end. */
#define ENOUGH_ARRIVALS 8

/* LaserBeam.state */
#define BEAM_NEW 0
#define BEAM_LEAVES 1
#define BEAM_TURNS 2
#define BEAM_FLIES 3
#define BEAM_ARRIVED 4
#define BEAM_SHORTENS 5
#define BEAM_GONE 6
#define BEAM_PAUSED 99

typedef struct {
    s32 state;                  /* 000 */
    s32 speed;                  /* 004 */
    s32 swing;                  /* 008: how far from its straight way the beam goes */
    s32 speedChange;            /* 00C */
    s32 swingChange;            /* 010 */
    s32 lastDistance;           /* 014: to the goal, squared */
    s32 passFrames;             /* 018: counts while the beam flies on past the target */
    u8 unk01C[8];
    SVECTOR place;              /* 024 */
    SVECTOR goal;               /* 02C: pad is the goal's size */
    SVECTOR end;                /* 034 */
    VECTOR startWay;            /* 03C: pad is the angle of the swing */
    VECTOR side;                /* 04C: which way it swings; pad is the step of that angle */
    VECTOR way;                 /* 05C: pad is what that step loses */
    s32 hitDistance;            /* 06C: squared */
    s32 trailNext;              /* 070 */
    s32 trailOldest;            /* 074 */
    SVECTOR trail[TRAIL_PLACES]; /* 078: a ring; pad is 1 where a place is in use */
    u8 unk138[0x40];
} LaserBeam;

/* Room for the drawing commands of one picture. */
typedef struct {
    u8 bytes[0xC000];
} PacketBuffer;

extern s16 model_faces_read;
extern s16 model_faces_drawn;
extern s32 battle_frame_side;
extern void (*effect_task_routines[])(void);
extern s16 effect_task_count;
extern u8 laser_skill_textures[];
extern SpriteFrameRequest laser_skill_flash_request;
extern PacketBuffer laser_skill_packet_buffer_0;
extern PacketBuffer laser_skill_packet_buffer_1;
extern s32 *laser_skill_packet_task;
extern s32 laser_skill_target;
extern s32 laser_skill_attacker;
extern s32 laser_skill_end_timer;
extern SVECTOR laser_skill_start;
extern s16 laser_skill_start_radius;
extern s16 laser_skill_arrivals;
extern s16 laser_skill_extra_passes;
extern LaserBeam laser_skill_beams[];

extern void PlaceLaserSkillTrailSection(LaserTrailWork *work, s32 size, s32 tip);
extern void DrawLaserSkillTrailPiece(LaserTrailWork *work, s32 section, s32 sections, s32 tip);

/*
 * @routine m_reazer 801B04C0 DrawLaserSkillFlash
 * WHAT IT DOES: Draws the flash where a beam has hit.
 * HOW: One picture for each frame, up to frame 17.
 * Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
 */
void DrawLaserSkillFlash(void)
{
    MovingEffectTask *flash;

    flash = &effect_tasks[current_effect_task];
    laser_skill_flash_request.frame = flash->frame;
    PlaceScaledBillboard(&flash->place, flash->step.vx, -(flash->step.vx >> 3));
    DRAW_SPRITE(&laser_skill_flash_request, laser_skill_packets);
    if (flash->frame >= 17) {
        flash->state = -1;
    }
    if (!battle_paused) {
        flash->frame++;
    }
}

/*
 * @routine m_reazer 801B058C FlyLaserSkillBeam
 * WHAT IT DOES: Flies one beam and draws its trail.
 * HOW: A beam goes through states. It leaves the attacker for 8 frames, bent away from its way. Then it is turned to a random place in the target and
 *      winds towards it, faster and faster. It has arrived when it is near or gets no nearer. It may fly past up to four times, by a random number.
 *      An arrived beam makes a flash; every third one plays the sound. Then the trail gets shorter until nothing is left. The trail is a ring of 24
 *      places, drawn from the oldest to the newest with a pointed end. While the battle is paused the beam is drawn but does not move.
 * Entry: nothing; the running task holds the beam's number in place.vx. Exit: how many beams arrived and flew past; the packet pointer moves on.
 */
void FlyLaserSkillBeam(void)
{
    SVECTOR step;
    SVECTOR spareStep;          /* never used; the original keeps room for it */
    SVECTOR point;
    SVECTOR sparePoint;         /* never used; the original keeps room for it */
    VECTOR way;
    VECTOR spareWay;            /* never used; the original keeps room for it */
    MATRIX turn;
    MovingEffectTask *task;
    MovingEffectTask *flash;
    LaserBeam *beam;
    LaserTrailWork *work;
    s16 state;
    s16 frame;
    s32 number;                 /* an angle, a distance, or the number of a place in the trail */
    s32 other;                  /* the swing, a random number, or the number of another place */
    s32 moved;
    s32 oldest;
    s32 section;
    s32 sections;
    s32 i;

    task = &effect_tasks[current_effect_task];
    beam = &laser_skill_beams[task->place.vx];
    work = (LaserTrailWork *)0x1F800000;
    frame = task->frame;
    if (battle_paused) {
        state = BEAM_PAUSED;
    } else {
        state = beam->state;
    }
    moved = 0;
    switch (state) {
    case BEAM_NEW:
        beam->state = BEAM_LEAVES;
        beam->speed = laser_skill_start_radius / 8;
        beam->swing = laser_skill_start_radius + (laser_skill_start_radius >> 1);
    case BEAM_LEAVES:
        step.vx = beam->speed * beam->side.vx >> 12;
        step.vy = beam->speed * beam->side.vy >> 12;
        step.vz = beam->speed * beam->side.vz >> 12;
        beam->place.vx += step.vx;
        beam->place.vy += step.vy;
        beam->place.vz += step.vz;
        number = (frame + 1) * 256;
        other = rsin(number) * beam->swing >> 12;
        point.vx = beam->place.vx + (other * -beam->startWay.vx >> 12);
        point.vy = beam->place.vy + (other * -beam->startWay.vy >> 12);
        point.vz = beam->place.vz + (other * -beam->startWay.vz >> 12);
        moved = 1;
        if (frame == 7) {
            beam->state = BEAM_TURNS;
        }
        break;
    case BEAM_TURNS:
        beam->state = BEAM_FLIES;
        beam->speed = 507;
        beam->speedChange = rand() % 14 + 12;
        beam->swingChange = rand() % 8 + 8;
        beam->passFrames = 0;
        beam->way.vx = beam->goal.vx - beam->place.vx;
        beam->way.vy = beam->goal.vy - beam->place.vy;
        beam->way.vz = beam->goal.vz - beam->place.vz;
        beam->lastDistance = VectorNormal(&beam->way, &beam->way);
        number = AngleBetweenVectors(&beam->startWay, &beam->way, &way);
        BuildAxisAngleMatrix(number, &turn, &way);
        ApplyMatrixLV(&turn, &beam->side, &beam->side);
        beam->swing = number * 2 + (number >> 1) + rand() % 64;
        beam->side.pad = 0x1000 / (rand() % 8 + 10);
        beam->startWay.pad = beam->side.pad;
        beam->way.pad = rand() % 8 + 4;
    case BEAM_FLIES:
        step.vx = beam->speed * beam->way.vx >> 12;
        step.vy = beam->speed * beam->way.vy >> 12;
        step.vz = beam->speed * beam->way.vz >> 12;
        beam->place.vx += step.vx;
        beam->place.vy += step.vy;
        beam->place.vz += step.vz;
        other = rsin(beam->startWay.pad) * beam->swing >> 12;
        point.vx = beam->place.vx + (other * beam->side.vx >> 12);
        point.vy = beam->place.vy + (other * beam->side.vy >> 12);
        point.vz = beam->place.vz + (other * beam->side.vz >> 12);
        beam->speed += beam->speedChange;
        beam->swing += beam->swingChange;
        beam->startWay.pad += beam->side.pad;
        beam->side.pad -= beam->way.pad;
        moved = 1;
        if (beam->passFrames) {
            beam->passFrames++;
            if (beam->passFrames >= 12) {
                beam->state = BEAM_ARRIVED;
            }
            break;
        }
        way.vx = beam->goal.vx - beam->place.vx;
        way.vy = beam->goal.vy - beam->place.vy;
        way.vz = beam->goal.vz - beam->place.vz;
        number = VectorNormal(&way, &way);
        if (beam->hitDistance > number || beam->lastDistance < number) {
            laser_skill_arrivals++;
            if (laser_skill_extra_passes < 4) {
                if (laser_skill_target == laser_skill_attacker) {
                    other = rand() % 4;
                    laser_skill_extra_passes = 0;
                } else {
                    other = rand() % 16;
                }
                if (other == 2) {
                    beam->passFrames = 1;
                    laser_skill_extra_passes++;
                    beam->speedChange *= 2;
                    break;
                }
            }
            beam->state = BEAM_ARRIVED;
            beam->end = point;
        }
        beam->lastDistance = number;
        break;
    case BEAM_ARRIVED:
        beam->state = BEAM_SHORTENS;
        beam->speed = frame;
        if (!beam->passFrames) {
            flash = &effect_tasks[StartEffectTask(DrawLaserSkillFlash)];
            flash->place = beam->end;
            flash->step.vx = (beam->goal.pad << 12) / 300;
            if (laser_skill_arrivals % 3 == 1) {
                PlayEffectSound(41, GetSoundPan(&flash->place), 250);
            }
        }
    case BEAM_SHORTENS:
        other = beam->trailOldest;
        beam->trail[other].pad = 0;
        other++;
        if (other >= TRAIL_PLACES) {
            other = 0;
        }
        if (other == beam->trailNext) {
            beam->state = BEAM_GONE;
        }
        beam->trailOldest = other;
        break;
    case BEAM_GONE:
        task->state = -1;
    }
    if (moved) {
        number = beam->trailNext;
        other = beam->trailOldest;
        beam->trail[number] = point;
        beam->trail[number].pad = 1;
        number++;
        if (number >= TRAIL_PLACES) {
            number = 0;
        }
        if (number == other) {
            beam->trail[other].pad = 0;
            other++;
            if (other >= TRAIL_PLACES) {
                other = 0;
            }
        }
        beam->trailNext = number;
        beam->trailOldest = other;
    }
    oldest = beam->trailOldest;
    work->end = beam->trail[oldest];
    work->start = work->end;
    work->start.vx -= 100;
    work->start.vy -= 100;
    work->start.vz -= 100;
    work->sectionColour = 16;
    work->colour = 16;
    PlaceLaserSkillTrailSection(work, 12, 0);
    number = oldest;
    for (sections = 0;; number++) {
        if (number >= TRAIL_PLACES) {
            number = 0;
        }
        other = number + 1;
        if (other >= TRAIL_PLACES) {
            other = 0;
        }
        if (!beam->trail[other].pad) {
            break;
        }
        sections++;
    }
    number = oldest;
    for (section = 1;; number++, section++) {
        if (number >= TRAIL_PLACES) {
            number = 0;
        }
        other = number + 1;
        if (other >= TRAIL_PLACES) {
            other = 0;
        }
        if (!beam->trail[other].pad) {
            break;
        }
        work->start = beam->trail[number];
        work->end = beam->trail[other];
        for (i = 0; i < 4; i++) {
            work->previousScreen[i] = work->screen[i];
        }
        work->previousDepth = work->depth;
        work->previousColour = work->sectionColour;
        PlaceLaserSkillTrailSection(work, 48, 0);
        DrawLaserSkillTrailPiece(work, section, sections, 0);
        if (section == sections) {
            for (i = 0; i < 4; i++) {
                work->previousScreen[i] = work->screen[i];
            }
            work->previousDepth = work->depth;
            PlaceLaserSkillTrailSection(work, 26, 1);
            DrawLaserSkillTrailPiece(work, section, sections, 1);
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_reazer 801B17F8 LaunchLaserSkillBeams
 * WHAT IT DOES: Launches the twelve beams and waits for the end.
 * HOW: A table gives each beam its frame. A beam gets a random goal inside the target, the way there, and a random direction across that way to swing
 *      in; its trail is emptied. When 8 beams have arrived a count begins: the target is hit at 15 and the task ends at 20.
 * Entry: nothing; the running task holds the target's place, its size in step.vx and in valueC how many beams have left. Exit: the beams.
 */
void LaunchLaserSkillBeams(void)
{
    VECTOR way;
    VECTOR side;
    MATRIX spare;               /* never used; the original keeps room for it */
    s16 launchFrames[BEAMS] = { 1, 1, 1, 2, 3, 3, 5, 6, 8, 9, 10, 11 };
    MATRIX turn;
    MovingEffectTask *task;
    s32 radius;
    s32 width;
    s32 number;
    s32 value;                  /* a distance squared, then an angle, then a count */
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->valueC < BEAMS) {
            radius = task->step.vx;
            width = radius * 2;
            for (i = 0; i < BEAMS; i++) {
                if (task->frame != launchFrames[i]) {
                    continue;
                }
                number = task->valueC;
                value = radius >> 1;
                value *= value;
                task->valueC++;
                effect_tasks[StartEffectTask(FlyLaserSkillBeam)].place.vx = number;
                laser_skill_beams[number].state = BEAM_NEW;
                laser_skill_beams[number].place = laser_skill_start;
                laser_skill_beams[number].goal = laser_skill_beams[number].end = task->place;
                laser_skill_beams[number].goal.vx += rand() % width - radius;
                laser_skill_beams[number].goal.vy += rand() % width - radius;
                laser_skill_beams[number].goal.vz += rand() % width - radius;
                laser_skill_beams[number].goal.pad = radius;
                laser_skill_beams[number].hitDistance = value;
                laser_skill_beams[number].trailNext = 0;
                laser_skill_beams[number].trailOldest = 0;
                value = rand() % 0x1000;
                way.vx = laser_skill_beams[number].goal.vx - laser_skill_start.vx;
                way.vy = laser_skill_beams[number].goal.vy - laser_skill_start.vy;
                way.vz = laser_skill_beams[number].goal.vz - laser_skill_start.vz;
                side.vx = -way.vy - way.vz;
                side.vy = way.vx - way.vz;
                side.vz = way.vx + way.vy;
                VectorNormal(&way, &way);
                VectorNormal(&side, &side);
                BuildAxisAngleMatrix(value, &turn, &way);
                ApplyMatrixLV(&turn, &side, &side);
                laser_skill_beams[number].startWay = way;
                laser_skill_beams[number].side = side;
                for (value = 0; value < TRAIL_PLACES; value++) {
                    laser_skill_beams[number].trail[value].pad = 0;
                }
            }
        }
        if (laser_skill_arrivals >= ENOUGH_ARRIVALS) {
            if (laser_skill_end_timer == 15) {
                ShowTargetHit(laser_skill_target);
            }
            laser_skill_end_timer++;
        }
        if (laser_skill_end_timer >= 20) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_reazer 801B1D54 SetUpLaserSkill
 * WHAT IT DOES: Sets the enemy skill Laser up.
 * HOW: Starts the task that launches the beams with the target's place and size, and keeps the attacker's place and size. Both sizes have a limit.
 *      The task ends at once.
 * Entry: nothing; target and attacker are in globals. Exit: the start of the beams and how far they go out there.
 */
void SetUpLaserSkill(void)
{
    MovingEffectTask *launch;
    s32 radius;

    launch = &effect_tasks[current_effect_task];
    launch->state = -1;
    launch = &effect_tasks[StartEffectTask(LaunchLaserSkillBeams)];
    GetActorBonePosition(laser_skill_target, battleModels[laser_skill_target].centerPart, &launch->place);
    radius = battleModels[laser_skill_target].bodyRadius + 170;
    if (radius > 1266) {
        radius = 1266;
    }
    launch->step.vx = radius;
    launch->valueC = 0;
    GetActorBonePosition(laser_skill_attacker, battleModels[laser_skill_attacker].centerPart, &laser_skill_start);
    laser_skill_start_radius = battleModels[laser_skill_attacker].bodyRadius + 300;
    if (laser_skill_start_radius > 1900) {
        laser_skill_start_radius = 1900;
    }
}

/*
 * @routine m_reazer 801B1EF0 SwapLaserSkillPacketBuffer
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: One buffer for each of the two pictures. It ends when no other task is left. Something is left over here from looking for errors: it writes
 *      how many tasks run, and the numbers of the last ones in use, where the battle counts the faces of its models.
 * Entry: nothing. Exit: the packet pointer.
 */
void SwapLaserSkillPacketBuffer(void)
{
    s32 i;

    laser_skill_packets = (POLY_G4 *)(battle_frame_side == 0 ? &laser_skill_packet_buffer_0 : &laser_skill_packet_buffer_1);
    if (effect_task_count <= 1) {
        *laser_skill_packet_task = -1;
    }
    model_faces_read = effect_task_count;
    for (i = 0; i < 100; i++) {
        if (effect_task_routines[i]) {
            model_faces_drawn = model_faces_drawn << 8 | i;
        }
    }
}

/*
 * @routine m_reazer 801B1F9C BeginLaserSkill
 * WHAT IT DOES: Begins the enemy skill Laser.
 * HOW: Starts the task that changes the packet buffer, loads the textures, takes the first of the targets, clears the counts, starts the task that
 *      sets the effect up and plays the sound.
 * Entry: targets, attacker. Exit: target, attacker and the counts in globals.
 */
void BeginLaserSkill(s32 targets, s32 attacker)
{
    s32 count;
    s32 i;

    laser_skill_packet_task = (s32 *)&effect_tasks[StartEffectTask(SwapLaserSkillPacketBuffer)];
    EffectTexturesLoad(laser_skill_textures, 0, 0, 0);
    for (i = 0, count = 0; i < ACTORS; i++) {
        if (targets & 1 << i) {
            count++;
            if (count == 1) {
                laser_skill_target = i;
            }
        }
    }
    laser_skill_attacker = attacker;
    laser_skill_end_timer = 0;
    laser_skill_arrivals = 0;
    laser_skill_extra_passes = 0;
    StartEffectTask(SetUpLaserSkill);
    PlayEffectSound(40, GetTargetsSoundPan(targets), 98);
}
