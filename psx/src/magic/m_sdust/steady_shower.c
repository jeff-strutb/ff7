/* Stardust Ray: two showers in which the stars fall at a steady speed. Nothing known reaches them; the ones in star_shower.c are used. */
#include "stardust_ray.h"

#define SPINNING_SCALE 0x10E0
#define PLAIN_SCALE 0x1400

/* A star as these two showers use the entry: the angle lies elsewhere than in the showers that are used. */
typedef struct {
    s16 shown;                  /* 00: 0 while the entry is free */
    s16 age;                    /* 02 */
    s16 x, y, z;                /* 04 */
    s16 unk0A;                  /* 0A */
    s16 stepX, stepY, stepZ;    /* 0C */
    s16 angle;                  /* 12 */
    s16 turnStep;               /* 14 */
    s16 size;                   /* 16: 0x1000 is 1 */
} SteadyStar;

extern TintedSpriteRequest stardust_ray_steady_spinning_star_request;
extern TintedSpriteRequest stardust_ray_steady_plain_star_request;
extern SteadyStar stardust_ray_spinning_stars[];
extern SteadyStar stardust_ray_plain_stars[];

/*
 * @routine m_sdust 801B1424 StardustRaySteadySpinningStarsTask
 * WHAT IT DOES: Lets spinning stars fall at a steady speed. Nothing known reaches it.
 * HOW: Each star is a sprite turned about the line to the camera, bright for 16 frames and then darker. It ends at the ground or after 31 frames.
 *      For 25 frames new ones come, 6 in a frame at first and 3 later. Every second one spins the other way.
 * Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
 */
void StardustRaySteadySpinningStarsTask(void)
{
    ShownEffectTask *task;
    s32 reach;
    s32 angle;                  /* then the size without the scale */
    s32 scale;
    s32 n;
    s32 count;
    StarWork *work;
    s32 i;

    task = RUNNING_TASK;
    work = (StarWork *)FAST_RAM;
    work->middle.vx = 0;
    work->middle.vy = 0;
    work->middle.vz = 0;
    for (i = 0; i < STARS; i++) {
        if (stardust_ray_spinning_stars[i].shown) {
            if (stardust_ray_spinning_stars[i].age >= 16) {
                stardust_ray_steady_spinning_star_request.colour.r = stardust_ray_steady_spinning_star_request.colour.g = stardust_ray_steady_spinning_star_request.colour.b = 128 - (stardust_ray_spinning_stars[i].age - 16 << 3);
            } else {
                stardust_ray_steady_spinning_star_request.colour.r = stardust_ray_steady_spinning_star_request.colour.g = stardust_ray_steady_spinning_star_request.colour.b = 128;
            }
            work->middle.vz = stardust_ray_spinning_stars[i].angle;
            RotMatrix(&work->middle, &work->matrix);
            work->scale.vx = work->scale.vy = work->scale.vz = stardust_ray_spinning_stars[i].size;
            ScaleMatrix(&work->matrix, &work->scale);
            PlaceBillboard(STAR_PLACE(stardust_ray_spinning_stars[i]), -(stardust_ray_spinning_stars[i].size >> 3), &work->matrix);
            SetRotMatrix(&work->matrix);
            SetTransMatrix(&work->matrix);
            DRAW_SPRITE(&stardust_ray_steady_spinning_star_request, stardust_ray_packet_pointer);
            if (!battle_paused) {
                stardust_ray_spinning_stars[i].x += stardust_ray_spinning_stars[i].stepX;
                stardust_ray_spinning_stars[i].y += stardust_ray_spinning_stars[i].stepY;
                stardust_ray_spinning_stars[i].z += stardust_ray_spinning_stars[i].stepZ;
                stardust_ray_spinning_stars[i].angle += stardust_ray_spinning_stars[i].turnStep;
                if (stardust_ray_spinning_stars[i].y > 0 || stardust_ray_spinning_stars[i].age >= STAR_FRAMES) {
                    stardust_ray_spinning_stars[i].shown = 0;
                }
                stardust_ray_spinning_stars[i].age++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= SHOWER_END) {
            task->state = -1;
        }
        if (task->frame < SHOWER_FRAMES) {
            count = 6 - (task->frame >> 1);
            if (count < 3) {
                count = 3;
            }
            scale = SPINNING_SCALE;
            for (i = 0; i < count; i++) {
                for (n = 0; n < STARS && stardust_ray_spinning_stars[n].shown; n++) {
                }
                if (n >= STARS) {
                    break;
                }
                stardust_ray_spinning_stars[n].shown = 1;
                stardust_ray_spinning_stars[n].age = 0;
                angle = rand() % 0x1000;
                reach = rand() % 180 + 80;
                stardust_ray_spinning_stars[n].x = task->place.vx + (rcos(angle) * reach >> 12);
                stardust_ray_spinning_stars[n].y = task->place.vy + reach;
                stardust_ray_spinning_stars[n].z = task->place.vz + (rsin(angle) * reach >> 12);
                reach = rand() % 110 + 90;
                stardust_ray_spinning_stars[n].stepX = rcos(angle) * reach >> 12;
                stardust_ray_spinning_stars[n].stepY = rand() % 170 + 130;
                stardust_ray_spinning_stars[n].stepZ = rsin(angle) * reach >> 12;
                stardust_ray_spinning_stars[n].angle = stardust_ray_random_index = (stardust_ray_random_index + 1) & 0xFF;
                stardust_ray_spinning_stars[n].turnStep = rand() % 220 + 150;
                if (stardust_ray_spinning_stars[n].angle & 1) {
                    stardust_ray_spinning_stars[n].turnStep = -stardust_ray_spinning_stars[n].turnStep;
                }
                angle = rand() % 0x1400 + 0x800 - task->frame * 4;
                stardust_ray_spinning_stars[n].size = scale * angle >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_sdust 801B2250 StardustRaySteadyPlainStarsTask
 * WHAT IT DOES: Lets stars that do not spin fall at a steady speed. Nothing known reaches it.
 * HOW: As the spinning ones, but they face the camera, darken from the start and have sizes that do not depend on the time.
 * Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
 */
void StardustRaySteadyPlainStarsTask(void)
{
    ShownEffectTask *task;
    s32 reach;
    s32 angle;                  /* then the size without the scale */
    s32 scale;
    s32 n;
    s32 count;
    s32 i;

    task = RUNNING_TASK;
    for (i = 0; i < STARS; i++) {
        if (stardust_ray_plain_stars[i].shown) {
            stardust_ray_steady_plain_star_request.colour.r = stardust_ray_steady_plain_star_request.colour.g = stardust_ray_steady_plain_star_request.colour.b = 128 - (stardust_ray_plain_stars[i].age << 2);
            PlaceScaledBillboard(STAR_PLACE(stardust_ray_plain_stars[i]), stardust_ray_plain_stars[i].size, -(stardust_ray_plain_stars[i].size >> 3));
            DRAW_SPRITE(&stardust_ray_steady_plain_star_request, stardust_ray_packet_pointer);
            if (!battle_paused) {
                stardust_ray_plain_stars[i].x += stardust_ray_plain_stars[i].stepX;
                stardust_ray_plain_stars[i].y += stardust_ray_plain_stars[i].stepY;
                stardust_ray_plain_stars[i].z += stardust_ray_plain_stars[i].stepZ;
                if (stardust_ray_plain_stars[i].y > 0 || stardust_ray_plain_stars[i].age >= STAR_FRAMES) {
                    stardust_ray_plain_stars[i].shown = 0;
                }
                stardust_ray_plain_stars[i].age++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= SHOWER_END) {
            task->state = -1;
        }
        if (task->frame < SHOWER_FRAMES) {
            count = 6 - (task->frame >> 1);
            if (count < 3) {
                count = 3;
            }
            scale = PLAIN_SCALE;
            for (i = 0; i < count; i++) {
                for (n = 0; n < STARS && stardust_ray_plain_stars[n].shown; n++) {
                }
                if (n >= STARS) {
                    break;
                }
                stardust_ray_plain_stars[n].shown = 1;
                stardust_ray_plain_stars[n].age = 0;
                angle = rand() % 0x1000;
                reach = rand() % 180 + 80;
                stardust_ray_plain_stars[n].x = task->place.vx + (rcos(angle) * reach >> 12);
                stardust_ray_plain_stars[n].y = task->place.vy + reach;
                stardust_ray_plain_stars[n].z = task->place.vz + (rsin(angle) * reach >> 12);
                reach = rand() % 110 + 90;
                stardust_ray_plain_stars[n].stepX = rcos(angle) * reach >> 12;
                stardust_ray_plain_stars[n].stepY = rand() % 180 + 120;
                stardust_ray_plain_stars[n].stepZ = rsin(angle) * reach >> 12;
                angle = rand() % 0x1200 + 0xA00;
                stardust_ray_plain_stars[n].size = scale * angle >> 12;
            }
        }
        task->frame++;
    }
}
