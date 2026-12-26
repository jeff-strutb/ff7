/* Red XIII's limit break Stardust Ray: the night sky, stars that fall on the targets and a hit every fourth frame. The start and the timetable, and
 * two ways to paint the sky that are not used. */
#include "stardust_ray.h"

#define SCREEN_RIGHT 319
#define ROW 0x10000                     /* one row down, in a point as one word */
#define STAGE_BOTTOM (170 * ROW)
#define BRIGHTEST_BAND 0xE0E0E0
#define NO_MORE_TARGETS 255
#define MESSAGE_LIMIT_HIT 10
#define RING_SCALE 0x1174

/* The colour the stage fades to, and how far it has gone. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all */
} StageLight;

#define STAGE_LIGHT (*(StageLight *)&stage_colour_red)

extern u8 effectTargetList[];
extern ShowerStar stardust_ray_flakes[];
extern ShowerStar stardust_ray_spinning_stars[];
extern ShowerStar stardust_ray_plain_stars[];
extern SkyStar stardust_ray_sky_stars[];

/*
 * @routine m_sdust 801B2D3C DrawStardustRayShadedSky
 * WHAT IT DOES: Paints the sky with bands that get brighter towards the ground. Nothing known reaches it.
 * HOW: Up to 70 bands of the same height, each as bright at its top as the one before at its bottom. A band that would end below row 170 is left out.
 * Entry: what the colour grows by from band to band, the row of the first band, the height of a band. Exit: the packet pointer moves on.
 */
void DrawStardustRayShadedSky(s32 colourStep, s32 top, s32 height)
{
    BandPacket *packet;
    s32 colour;
    s32 left;
    s32 right;
    s32 step;
    s32 i;

    packet = stardust_ray_packet_pointer;
    colour = 0;
    left = top << 16;
    right = left + SCREEN_RIGHT;
    step = height << 16;
    for (i = 0; i < 70; i++) {
        packet->point0 = left;
        packet->point1 = right;
        left += step;
        right += step;
        if ((left & 0xFFFF0000) > STAGE_BOTTOM) {
            colour += colourStep;
            continue;
        }
        packet->colour0 = packet->colour1 = colour;
        colour += colourStep;
        packet->point2 = left;
        packet->point3 = right;
        if (colour > BRIGHTEST_BAND) {
            colour = BRIGHTEST_BAND;
        }
        packet->colour2 = packet->colour3 = colour;
        setPolyG4(packet);
        addPrim(&battle_frame->depths[FARTHEST_DEPTH], packet);
        packet++;
    }
    stardust_ray_packet_pointer = packet;
}

/*
 * @routine m_sdust 801B2E38 DrawStardustRayPlainSky
 * WHAT IT DOES: Paints the sky in one shade of grey. Nothing known reaches it.
 * HOW: 42 bands of four rows from the top of the screen down.
 * Entry: the brightness. Exit: the packet pointer moves on.
 */
void DrawStardustRayPlainSky(s32 light)
{
    BandPacket *packet;
    s32 left;
    s32 right;
    s32 step;
    s32 colour;
    s32 i;

    packet = stardust_ray_packet_pointer;
    left = 0;
    right = SCREEN_RIGHT;
    step = 4 * ROW;
    colour = light << 16 | light << 8 | light;
    for (i = 0; i < 42; i++) {
        packet->point0 = left;
        packet->point1 = right;
        left += step;
        right += step;
        packet->point2 = left;
        packet->point3 = right;
        packet->colour0 = packet->colour1 = packet->colour2 = packet->colour3 = colour;
        setPolyG4(packet);
        addPrim(&battle_frame->depths[FARTHEST_DEPTH], packet);
        packet++;
    }
    stardust_ray_packet_pointer = packet;
}

/*
 * @routine m_sdust 801B2F04 DirectStardustRayTask
 * WHAT IT DOES: Runs the attack frame by frame.
 * HOW: The stage goes dark in 8 frames and is hidden until frame 72. The stars of the sky come in frame 8, the three showers in 31, the shooting star
 *      in 54. A ring spreads at a random place every second frame from 41 to 59. From frame 40 on the next target of the list is hit every fourth
 *      frame. Frame 80 ends it.
 * Entry: nothing; the running task holds the middle of the targets and, in stepZ, how far from it rings may lie. Exit: nothing.
 */
void DirectStardustRayTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *made;
    s32 number;                 /* the side of the rings' square, then a ring's size without the scale, then the target */
    s32 reach;                  /* half that side, then the scale */
    EffectMessage *message;
    s16 level;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 31) {
            made = START_TASK(StardustRayFlakesTask);
            made->place = task->place;
            PlayEffectSound(41, GetSoundPan(&task->place), 613);
        }
        if (task->frame == 31) {
            made = START_TASK(StardustRaySpinningStarsTask);
            made->place = task->place;
        }
        if (task->frame == 31) {
            made = START_TASK(StardustRayPlainStarsTask);
            made->place = task->place;
        }
        if (task->frame == 8) {
            made = START_TASK(StardustRaySkyTask);
            made->place = task->place;
        }
        if (task->frame == 54) {
            made = START_TASK(DrawStardustRayShootingStarTask);
            made->place.vx = 170;
            made->place.vy = -80;
            made->stepX = -1234;
            made->stepZ = 655;
            made->valueB = 16;
        }
        if (task->frame >= 40 && task->frame <= 60 && task->frame & 1) {
            reach = task->stepZ;
            number = reach * 2;
            made = START_TASK(DrawStardustRayRingTask);
            made->place.vx = task->place.vx + rand() % number - reach;
            made->place.vy = 0;
            made->place.vz = task->place.vz + rand() % number - reach;
            reach = RING_SCALE;
            number = rand() % 0xA00 + 0x800;
            made->stepZ = 0;
            made->valueB = (reach * number >> 12) / 6;
        }
        if (task->frame < 8) {
            STAGE_LIGHT.red = STAGE_LIGHT.green = STAGE_LIGHT.blue = 0;
            level = task->frame * 512;
        } else if (task->frame >= 72) {
            stage_hide_flags &= 0xF8;
            level = 0x1000 - (task->frame - 72) * 512;
        } else {
            stage_hide_flags |= 7;
            level = 0x1000;
        }
        if (task->frame >= 38 && task->frame % 4 == 0) {
            number = effectTargetList[task->stepD];
            if (number != NO_MORE_TARGETS) {
                message = NewEffectMessage(MESSAGE_LIMIT_HIT);
                message->target = number;
                message->angle = task->stepD;
                task->stepD++;
                made = START_TASK(StardustRayHitTask);
                GetActorBonePosition(number, battleModels[number].centerPart, &made->place);
                made->stepZ = battleModels[number].bodyRadius;
            }
        }
        if (task->frame >= 80) {
            STAGE_LIGHT.red = STAGE_LIGHT.green = STAGE_LIGHT.blue = 0;
            level = 0;
            task->state = -1;
            PlayEffectSound(40, GetSoundPan(&task->place), 0);
        }
        STAGE_LIGHT.level = level;
        task->frame++;
    }
}

/*
 * @routine m_sdust 801B3418 SetUpStardustRayTask
 * WHAT IT DOES: Sets the attack up.
 * HOW: Ends the task it runs in and starts the timetable over the middle of the targets. All entries for stars become free.
 * Entry: nothing; the targets are in a global. Exit: nothing.
 */
void SetUpStardustRayTask(void)
{
    ShownEffectTask *task;
    s32 i;

    task = RUNNING_TASK;
    task->state = -1;
    task = START_TASK(DirectStardustRayTask);
    GetTargetsCentre(stardust_ray_targets, &task->place);
    task->place.vy = -4320;
    task->stepZ = 2304;
    task->stepD = 0;
    for (i = 0; i < FLAKES; i++) {
        stardust_ray_flakes[i].shown = 0;
    }
    for (i = 0; i < STARS; i++) {
        stardust_ray_spinning_stars[i].shown = 0;
    }
    for (i = 0; i < STARS; i++) {
        stardust_ray_plain_stars[i].shown = 0;
    }
    for (i = 0; i < SKY_STARS; i++) {
        stardust_ray_sky_stars[i].shown = 0;
    }
    stardust_ray_random_index = rand() % 256;
    PlayEffectSound(40, GetSoundPan(&task->place), 296);
}
