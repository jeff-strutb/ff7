/* Stardust Ray: the flakes with their flickering rays and the two showers of stars that fall over the targets. */
#include "stardust_ray.h"
#include "gte.h"

#define FLAKE_SCALE 0xF33
#define SPINNING_SCALE 0x10E0
#define PLAIN_SCALE 0x1400
#define LONGEST_RAY 100

extern s16 model_faces_drawn;
extern s32 stardust_ray_random_numbers[];
extern TintedSpriteRequest stardust_ray_flake_request;
extern TintedSpriteRequest stardust_ray_spinning_star_request;
extern TintedSpriteRequest stardust_ray_plain_star_request;
extern ShowerStar stardust_ray_flakes[];
extern ShowerStar stardust_ray_spinning_stars[];
extern ShowerStar stardust_ray_plain_stars[];

/*
 * @routine m_sdust 801B09AC DrawStardustRayGlitter
 * WHAT IT DOES: Draws the rays of one flake.
 * HOW: The rays come in pairs that go opposite ways from the middle. Each way is made of three numbers of a table of random ones, 70 to 170 to either
 *      side. A ray is a line that runs from the flake's colour to black. The lines are counted as faces drawn.
 * Entry: the working memory with the depth set, the flake's place, the number of pairs, its brightness. Exit: the packet pointer moves on.
 */
void DrawStardustRayGlitter(StarWork *work, SVECTOR *place, s32 pairs, u8 light)
{
    s32 length;
    s32 i;
    s32 n;
    LINE_G2 *packet;
    u32 colour;

    gte_SetRotMatrix(&battle_camera_matrix);
    gte_SetTransMatrix(&battle_camera_matrix);
    work->middle = *place;
    work->points[0] = work->middle;
    n = 1;
    for (i = 0; i < pairs; i++) {
        stardust_ray_random_index = (stardust_ray_random_index + 1) & 0xFF;
        length = stardust_ray_random_numbers[stardust_ray_random_index] % 200 - LONGEST_RAY;
        work->way.vx = length > 0 ? length + 70 : length - 70;
        stardust_ray_random_index = (stardust_ray_random_index + 1) & 0xFF;
        length = stardust_ray_random_numbers[stardust_ray_random_index] % 200 - LONGEST_RAY;
        work->way.vy = length > 0 ? length + 70 : length - 70;
        stardust_ray_random_index = (stardust_ray_random_index + 1) & 0xFF;
        length = stardust_ray_random_numbers[stardust_ray_random_index] % 200 - LONGEST_RAY;
        work->way.vz = length > 0 ? length + 70 : length - 70;
        gte_ldv0(&work->points[n - 1]);
        gte_rtps();
        work->points[n].vx = work->middle.vx + work->way.vx;
        work->points[n].vy = work->middle.vy + work->way.vy;
        work->points[n].vz = work->middle.vz + work->way.vz;
        gte_stsxy(&work->screen[n - 1]);
        n++;
        gte_ldv0(&work->points[n - 1]);
        gte_rtps();
        work->points[n].vx = work->middle.vx - work->way.vx;
        work->points[n].vy = work->middle.vy - work->way.vy;
        work->points[n].vz = work->middle.vz - work->way.vz;
        gte_stsxy(&work->screen[n - 1]);
        n++;
    }
    gte_ldv0(&work->points[n - 1]);
    gte_rtps();
    gte_stsxy(&work->screen[n - 1]);
    packet = stardust_ray_packet_pointer;
    colour = light << 16 | light << 8 | light | 0x52000000;
    for (n = 1; n <= pairs * 2; n++) {
        *(u32 *)&packet->x0 = work->screen[0];
        *(u32 *)&packet->x1 = work->screen[n];
        setColour0(packet, colour);
        setColour1(packet, 0);
        setlen(packet, 4);
        addPrim(&battle_frame->depths[work->depth], packet);
        model_faces_drawn += 1;
        packet++;
    }
    stardust_ray_packet_pointer = packet;
}

/*
 * @routine m_sdust 801B0DCC StardustRayFlakesTask
 * WHAT IT DOES: Lets the flakes fall.
 * HOW: Each flake is a sprite with rays, both darker with its age. It falls, slower and slower, and ends at the ground or after 31 frames. For 25
 *      frames new ones come, 8 in a frame at first and 4 later, on a circle of random size, and drift outwards.
 * Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
 */
void StardustRayFlakesTask(void)
{
    ShownEffectTask *task;
    s32 reach;
    s32 angle;                  /* then the size without the scale */
    s32 scale;
    s32 n;
    s32 count;
    StarWork *work;
    s32 i;
    MATRIX *matrix;

    task = RUNNING_TASK;
    work = (StarWork *)FAST_RAM;
    for (i = 0; i < FLAKES; i++) {
        if (stardust_ray_flakes[i].shown) {
            stardust_ray_flake_request.colour.r = stardust_ray_flake_request.colour.g = stardust_ray_flake_request.colour.b = 128 - (stardust_ray_flakes[i].age << 2);
            matrix = PlaceScaledBillboard(STAR_PLACE(stardust_ray_flakes[i]), stardust_ray_flakes[i].size, -(stardust_ray_flakes[i].size >> 3));
            work->depth = matrix->t[2] >> 4;
            DRAW_SPRITE(&stardust_ray_flake_request, stardust_ray_packet_pointer);
            DrawStardustRayGlitter(work, STAR_PLACE(stardust_ray_flakes[i]), stardust_ray_flakes[i].turnStep, stardust_ray_flake_request.colour.r);
            if (!battle_paused) {
                stardust_ray_flakes[i].x += stardust_ray_flakes[i].stepX;
                stardust_ray_flakes[i].y += stardust_ray_flakes[i].stepY;
                stardust_ray_flakes[i].z += stardust_ray_flakes[i].stepZ;
                stardust_ray_flakes[i].stepY += stardust_ray_flakes[i].pull;
                if (stardust_ray_flakes[i].stepY < 0) {
                    stardust_ray_flakes[i].stepY = 0;
                } else {
                    stardust_ray_flakes[i].pull -= 1;
                }
                if (stardust_ray_flakes[i].y > 0 || stardust_ray_flakes[i].age >= STAR_FRAMES) {
                    stardust_ray_flakes[i].shown = 0;
                }
                stardust_ray_flakes[i].age++;
            }
        }
    }
    if (!battle_paused) {
        if (task->frame >= SHOWER_END) {
            task->state = -1;
        }
        if (task->frame < SHOWER_FRAMES) {
            count = 8 - (task->frame >> 1);
            if (count < 4) {
                count = 4;
            }
            scale = FLAKE_SCALE;
            for (i = 0; i < count; i++) {
                for (n = 0; n < FLAKES && stardust_ray_flakes[n].shown; n++) {
                }
                if (n >= FLAKES) {
                    break;
                }
                stardust_ray_flakes[n].shown = 1;
                stardust_ray_flakes[n].age = 0;
                angle = rand() % 0x1000;
                reach = rand() % 180 + 80;
                stardust_ray_flakes[n].x = task->place.vx + (rcos(angle) * reach >> 12);
                stardust_ray_flakes[n].y = task->place.vy;
                stardust_ray_flakes[n].z = task->place.vz + (rsin(angle) * reach >> 12);
                reach = rand() % 80 + 50;
                stardust_ray_flakes[n].stepX = rcos(angle) * reach >> 12;
                stardust_ray_flakes[n].stepY = rand() % 110 + 220;
                stardust_ray_flakes[n].stepZ = rsin(angle) * reach >> 12;
                stardust_ray_flakes[n].pull = -(rand() % 4 + 4);
                stardust_ray_flakes[n].turnStep = rand() % 5 + 3;
                angle = rand() % 0x1000 + 0xA00 - task->frame * 20;
                stardust_ray_flakes[n].size = scale * angle >> 12;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_sdust 801B1ADC StardustRaySpinningStarsTask
 * WHAT IT DOES: Lets the stars fall that spin.
 * HOW: Each star is a sprite turned about the line to the camera. It is bright for 16 frames and then darkens, falls slower and slower, and ends at
 *      the ground or after 31 frames. For 25 frames new ones come, 6 in a frame at first and 3 later. Every second one spins the other way.
 * Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
 */
void StardustRaySpinningStarsTask(void)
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
                stardust_ray_spinning_star_request.colour.r = stardust_ray_spinning_star_request.colour.g = stardust_ray_spinning_star_request.colour.b = 128 - (stardust_ray_spinning_stars[i].age - 16 << 3);
            } else {
                stardust_ray_spinning_star_request.colour.r = stardust_ray_spinning_star_request.colour.g = stardust_ray_spinning_star_request.colour.b = 128;
            }
            work->middle.vz = stardust_ray_spinning_stars[i].angle;
            RotMatrix(&work->middle, &work->matrix);
            work->scale.vx = work->scale.vy = work->scale.vz = stardust_ray_spinning_stars[i].size;
            ScaleMatrix(&work->matrix, &work->scale);
            PlaceBillboard(STAR_PLACE(stardust_ray_spinning_stars[i]), -(stardust_ray_spinning_stars[i].size >> 3), &work->matrix);
            SetRotMatrix(&work->matrix);
            SetTransMatrix(&work->matrix);
            DRAW_SPRITE(&stardust_ray_spinning_star_request, stardust_ray_packet_pointer);
            if (!battle_paused) {
                stardust_ray_spinning_stars[i].x += stardust_ray_spinning_stars[i].stepX;
                stardust_ray_spinning_stars[i].y += stardust_ray_spinning_stars[i].stepY;
                stardust_ray_spinning_stars[i].z += stardust_ray_spinning_stars[i].stepZ;
                stardust_ray_spinning_stars[i].stepY += stardust_ray_spinning_stars[i].pull;
                stardust_ray_spinning_stars[i].angle += stardust_ray_spinning_stars[i].turnStep;
                if (stardust_ray_spinning_stars[i].stepY < 0) {
                    stardust_ray_spinning_stars[i].stepY = 0;
                } else {
                    stardust_ray_spinning_stars[i].pull -= 1;
                }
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
                stardust_ray_spinning_stars[n].angle = stardust_ray_random_index = (stardust_ray_random_index + 1) & 0xFF;
                reach = rand() % 85 + 50;
                stardust_ray_spinning_stars[n].stepX = rcos(angle) * reach >> 12;
                stardust_ray_spinning_stars[n].stepY = rand() % 130 + 200;
                stardust_ray_spinning_stars[n].stepZ = rsin(angle) * reach >> 12;
                stardust_ray_spinning_stars[n].pull = -(rand() % 4 + 4);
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
 * @routine m_sdust 801B276C StardustRayPlainStarsTask
 * WHAT IT DOES: Lets the stars fall that do not spin.
 * HOW: As the spinning ones, but they face the camera, darken from the start and have sizes that do not depend on the time.
 * Entry: nothing; the running task holds the middle of the shower. Exit: the packet pointer moves on.
 */
void StardustRayPlainStarsTask(void)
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
            stardust_ray_plain_star_request.colour.r = stardust_ray_plain_star_request.colour.g = stardust_ray_plain_star_request.colour.b = 128 - (stardust_ray_plain_stars[i].age << 2);
            PlaceScaledBillboard(STAR_PLACE(stardust_ray_plain_stars[i]), stardust_ray_plain_stars[i].size, -(stardust_ray_plain_stars[i].size >> 3));
            DRAW_SPRITE(&stardust_ray_plain_star_request, stardust_ray_packet_pointer);
            if (!battle_paused) {
                stardust_ray_plain_stars[i].x += stardust_ray_plain_stars[i].stepX;
                stardust_ray_plain_stars[i].y += stardust_ray_plain_stars[i].stepY;
                stardust_ray_plain_stars[i].z += stardust_ray_plain_stars[i].stepZ;
                stardust_ray_plain_stars[i].stepY += stardust_ray_plain_stars[i].pull;
                if (stardust_ray_plain_stars[i].stepY < 0) {
                    stardust_ray_plain_stars[i].stepY = 0;
                } else {
                    stardust_ray_plain_stars[i].pull -= 1;
                }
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
                reach = rand() % 90 + 50;
                stardust_ray_plain_stars[n].stepX = rcos(angle) * reach >> 12;
                stardust_ray_plain_stars[n].stepY = rand() % 130 + 200;
                stardust_ray_plain_stars[n].stepZ = rsin(angle) * reach >> 12;
                stardust_ray_plain_stars[n].pull = -(rand() % 4 + 4);
                angle = rand() % 0x1000 + 0x800;
                stardust_ray_plain_stars[n].size = scale * angle >> 12;
            }
        }
        task->frame++;
    }
}
