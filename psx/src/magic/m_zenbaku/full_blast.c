/* The item Right Arm, and Grenade of the enemies: explosions and smoke all over the targets. */
#include "../effect_more.h"

#define ACTORS 10
#define EFFECT_SOUND 32
#define PLACES 444

/* The spare word of a place is the size of its picture, 0x1000 is 1. */
#define SIZE(place) ((place).pad)

extern SpriteFrameRequest full_blast_explosion_request;
extern SpriteFrameRequest full_blast_smoke_request;
extern void *full_blast_packet_pointer;
extern s32 full_blast_targets;
extern s32 full_blast_next_place;
extern SVECTOR full_blast_places[PLACES];

/*
 * @routine m_zenbaku 801B0074 DrawFullBlastExplosion
 * WHAT IT DOES: Draws one explosion.
 * HOW: The sprite faces the camera at its place and in its size, moved toward the camera by a sixteenth of the size. The loop over the places runs
 *      once. It ends after 16 frames. The picture stands still while the battle is paused.
 * Entry: nothing; the running task has the number of the place in valueD. Exit: the packet pointer moves on.
 */
void DrawFullBlastExplosion(void)
{
    ShownEffectTask *explosion;
    s32 place;
    s32 i;

    explosion = RUNNING_TASK;
    full_blast_explosion_request.frame = explosion->frame;
    place = explosion->valueD;
    for (i = 0; i < 1; i++) {
        PlaceScaledBillboard(&full_blast_places[place], SIZE(full_blast_places[place]), -(SIZE(full_blast_places[place]) >> 4));
        full_blast_packet_pointer = DrawEffectSpriteFrame(&full_blast_explosion_request, battle_frame->depths, 12, full_blast_packet_pointer);
        place++;
        if (place >= PLACES) {
            place = 0;
        }
    }
    if (explosion->frame >= 15) {
        explosion->state = -1;
    }
    if (!battle_paused) {
        explosion->frame++;
    }
}

/*
 * @routine m_zenbaku 801B018C DrawFullBlastSmoke
 * WHAT IT DOES: Draws one cloud of smoke.
 * HOW: The sprite faces the camera at its place and in its size, moved toward the camera by a sixteenth of the size. The loop over the places runs
 *      once. It ends after 8 frames. The picture stands still while the battle is paused.
 * Entry: nothing; the running task has the number of the place in valueD. Exit: the packet pointer moves on.
 */
void DrawFullBlastSmoke(void)
{
    ShownEffectTask *cloud;
    s32 place;
    s32 i;

    cloud = RUNNING_TASK;
    full_blast_smoke_request.frame = cloud->frame;
    place = cloud->valueD;
    for (i = 0; i < 1; i++) {
        PlaceScaledBillboard(&full_blast_places[place], SIZE(full_blast_places[place]), -(SIZE(full_blast_places[place]) >> 4));
        full_blast_packet_pointer = DrawEffectSpriteFrame(&full_blast_smoke_request, battle_frame->depths, 12, full_blast_packet_pointer);
        place++;
        if (place >= PLACES) {
            place = 0;
        }
    }
    if (cloud->frame >= 7) {
        cloud->state = -1;
    }
    if (!battle_paused) {
        cloud->frame++;
    }
}

/*
 * @routine m_zenbaku 801B02A4 RunFullBlast
 * WHAT IT DOES: Runs the explosions, their sounds and the hits.
 * HOW: From frame 2 to 36 it starts one task for an explosion and one for smoke in each frame, and sets one or two random places with random sizes
 *      behind the number each task gets. As a task draws only one place, the second one is left out. The places are 444 and are used in a ring. The
 *      sound plays in every second frame. On frame 44 all targets show their hit. Ends on frame 52. Halts while the battle is paused.
 * Entry: nothing; the running task has the middle of the field in place, half its width in stepX, its width in stepY, how far its middle is moved
 *      down in stepZ, its height in valueB and the size of the pictures in valueC. Exit: the next free place is kept.
 */
void RunFullBlast(void)
{
    ShownEffectTask *blast;
    ShownEffectTask *picture;
    s32 count;
    s32 randomSize;
    s32 place;
    s32 i;
    s32 baseSize;

    if (!battle_paused) {
        blast = RUNNING_TASK;
        if (blast->frame > 1 && blast->frame < 37) {
            place = full_blast_next_place;
            picture = START_TASK(DrawFullBlastExplosion);
            picture->valueD = place;
            baseSize = (blast->valueC << 12) / 180;
            count = (rand() & 1) + 1;
            for (i = 0; i < count; i++) {
                randomSize = rand() % 0x1400 + 0x800;
                full_blast_places[place].vx = blast->place.vx + rand() % blast->stepY - blast->stepX;
                full_blast_places[place].vy = blast->place.vy - rand() % blast->valueB + blast->stepZ;
                full_blast_places[place].vz = blast->place.vz + rand() % blast->stepY - blast->stepX;
                SIZE(full_blast_places[place]) = baseSize * randomSize >> 12;
                place++;
                if (place >= PLACES) {
                    place = 0;
                }
            }
            picture = START_TASK(DrawFullBlastSmoke);
            picture->valueD = place;
            baseSize = (blast->valueC << 12) / 200;
            count = (rand() & 1) + 1;
            for (i = 0; i < count; i++) {
                randomSize = rand() % 0x1100 + 0x700;
                full_blast_places[place].vx = blast->place.vx + rand() % blast->stepY - blast->stepX;
                full_blast_places[place].vy = blast->place.vy - rand() % blast->valueB + blast->stepZ;
                full_blast_places[place].vz = blast->place.vz + rand() % blast->stepY - blast->stepX;
                SIZE(full_blast_places[place]) = baseSize * randomSize >> 12;
                place++;
                if (place >= PLACES) {
                    place = 0;
                }
            }
            full_blast_next_place = place;
            if (!(blast->frame & 1)) {
                PlayEffectSound(EFFECT_SOUND, GetSoundPan(&blast->place), 124);
            }
        }
        if (blast->frame == 44) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & full_blast_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (blast->frame >= 52) {
            blast->state = -1;
        }
        blast->frame++;
    }
}

/*
 * @routine m_zenbaku 801B07A4 PrepareFullBlast
 * WHAT IT DOES: Works out the field of the explosions and starts the task that runs them.
 * HOW: The field is 4928 units wide and deep, with the middle of the targets in its middle, and 2016 units high from the ground up. Ends at once.
 * Entry: nothing; the targets are kept. Exit: the new task holds the middle of the field, its half and full width, its height and the size of the
 *      pictures.
 */
void PrepareFullBlast(void)
{
    ShownEffectTask *tasks;
    ShownEffectTask *blast;
    s32 number;

    effect_tasks[current_effect_task].state = -1;
    number = StartEffectTask(RunFullBlast);
    tasks = (ShownEffectTask *)effect_tasks;
    blast = &tasks[number];
    GetTargetsCentre(full_blast_targets, &blast->place);
    blast->place.vy = -1344;
    blast->stepX = 2464;
    blast->stepY = blast->stepX * 2;
    blast->stepZ = -(blast->place.vy >> 1);
    blast->valueB = blast->stepZ * 2 + blast->stepZ;
    blast->stepZ += blast->stepZ;
    blast->valueC = 896;
}
