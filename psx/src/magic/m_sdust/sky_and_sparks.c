/* Stardust Ray: the sparks of a hit, the shooting star, the stars of the sky and the rings on the ground. */
#include "stardust_ray.h"

#define SPARK_SCALE 0xC80
#define SPARKS_PER_FRAME 4
#define SKY_LIGHT 128
#define STAR_SIZE 32

extern s32 stardust_ray_shooting_star_model[];
extern s32 stardust_ray_ring_model[];
extern VECTOR stardust_ray_shooting_star_way;
extern SpriteFrameRequest stardust_ray_spark_request;
extern SkyStar stardust_ray_sky_stars[];

/*
 * @routine m_sdust 801B007C DrawStardustRaySparkTask
 * WHAT IT DOES: Draws one spark of a hit.
 * HOW: Shows one picture of its sprite in each frame, a little nearer to the camera than its place. It ends after four.
 * Entry: nothing; the running task holds the place and, in stepZ, the size. Exit: the packet pointer moves on.
 */
void DrawStardustRaySparkTask(void)
{
    ShownEffectTask *spark;

    spark = RUNNING_TASK;
    stardust_ray_spark_request.frame = spark->frame;
    PlaceScaledBillboard(&spark->place, spark->stepZ, -(spark->stepZ >> 4));
    DRAW_SPRITE(&stardust_ray_spark_request, stardust_ray_packet_pointer);
    if (spark->frame >= 3) {
        spark->state = -1;
    }
    if (!battle_paused) {
        spark->frame++;
    }
}

/*
 * @routine m_sdust 801B0148 StardustRayHitTask
 * WHAT IT DOES: Lets sparks fly from a target that is hit.
 * HOW: Four in each of five frames, at random places in a cube round the target and of random sizes.
 * Entry: nothing; the running task holds the target's middle and, in stepZ, half the side of the cube. Exit: nothing.
 */
void StardustRayHitTask(void)
{
    ShownEffectTask *task;
    ShownEffectTask *spark;
    s32 size;
    s32 scale;
    s32 side;
    s32 reach;
    s32 i;

    if (!battle_paused) {
        task = RUNNING_TASK;
        reach = task->stepZ;
        side = reach * 2;
        scale = SPARK_SCALE;
        for (i = 0; i < SPARKS_PER_FRAME; i++) {
            spark = START_TASK(DrawStardustRaySparkTask);
            spark->place.vx = task->place.vx + rand() % side - reach;
            spark->place.vy = task->place.vy + rand() % side - reach;
            spark->place.vz = task->place.vz + rand() % side - reach;
            size = rand() % 0x1000 + 0x800;
            spark->stepZ = scale * size >> 12;
        }
        if (task->frame >= 4) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_sdust 801B0318 DrawStardustRayShootingStarTask
 * WHAT IT DOES: Draws the star that shoots across the sky.
 * HOW: The model stands right in front of the camera and is drawn behind all else. It flies the way it is turned to, a sixteenth faster in each
 *      frame, for 21 frames.
 * Entry: nothing; the running task holds the place, the angle in stepX, the size in stepZ and the speed in valueB. Exit: the packet pointer
 *        moves on.
 */
void DrawStardustRayShootingStarTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    VECTOR way;
    ShownEffectTask *star;
    ModelDrawRequest *request;

    star = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = star->stepX;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = star->place.vx;
    matrix.t[1] = star->place.vy;
    matrix.t[2] = 512;
    ApplyMatrixLV(&matrix, &stardust_ray_shooting_star_way, &way);
    scale.vx = scale.vy = scale.vz = star->stepZ;
    ScaleMatrix(&matrix, &scale);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = stardust_ray_shooting_star_model;
    request->flags = DRAW_OWN_SHADE;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    stardust_ray_packet_pointer = DrawEffectModel(request, &battle_frame->depths[FARTHEST_DEPTH - 1], 0, stardust_ray_packet_pointer);
    if (star->frame >= 20) {
        star->state = -1;
    }
    if (!battle_paused) {
        star->place.vx += star->valueB * way.vx >> 12;
        star->place.vy += star->valueB * way.vy >> 12;
        star->valueB += star->valueB >> 4;
        star->frame++;
    }
}

/*
 * @routine m_sdust 801B04C4 DrawStardustRaySkyStar
 * WHAT IT DOES: Draws one star of the sky.
 * HOW: A square of 32 dots, drawn with one of two pictures that stand side by side in the texture, behind all else.
 * Entry: the place on the screen, which picture, the colour. Exit: the packet pointer moves on.
 */
void DrawStardustRaySkyStar(DVECTOR *place, s32 first, s32 colour)
{
    SkyStarPacket *packet;

    packet = stardust_ray_packet_pointer;
    packet->x0 = packet->x2 = place->vx;
    packet->y0 = packet->y1 = place->vy;
    packet->x1 = packet->x3 = packet->x0 + STAR_SIZE;
    packet->y2 = packet->y3 = packet->y0 + STAR_SIZE;
    if (first) {
        packet->uv0 = 0x78C80000;
        packet->uv1 = 0x002D001F;
        packet->uv2 = 0x1F00;
        packet->uv3 = 0x001F;
    } else {
        packet->uv0 = 0x78C80020;
        packet->uv1 = 0x002D003F;
        packet->uv2 = 0x1F20;
        packet->uv3 = 0x003F;
    }
    packet->colour = colour | 0x2C000000;
    setlen(packet, 9);
    addPrim(&battle_frame->depths[FARTHEST_DEPTH], packet);
    packet++;
    stardust_ray_packet_pointer = packet;
}

/*
 * @routine m_sdust 801B05BC StardustRaySkyTask
 * WHAT IT DOES: Shows the stars of the sky.
 * HOW: They grow bright for 8 frames and go out again from frame 57 on. In frame 0 it puts 24 of them at random places on the screen.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void StardustRaySkyTask(void)
{
    ShownEffectTask *task;
    s32 number;                 /* the stars' colour, then the entry that is free */
    s32 light;
    s32 i;

    task = RUNNING_TASK;
    if (task->frame < 8) {
        light = task->frame * 16;
    } else if (task->frame >= 57) {
        light = SKY_LIGHT - (task->frame - 57) * 16;
    } else {
        light = SKY_LIGHT;
    }
    number = light << 16 | light << 8 | light;
    for (i = 0; i < SKY_STARS; i++) {
        if (stardust_ray_sky_stars[i].shown) {
            DrawStardustRaySkyStar(SKY_STAR_PLACE(stardust_ray_sky_stars[i]), stardust_ray_sky_stars[i].looks, number);
        }
    }
    if (!battle_paused) {
        if (task->frame >= 65) {
            task->state = -1;
        }
        if (!task->frame) {
            for (i = 0; i < 24; i++) {
                for (number = 0; number < SKY_STARS && stardust_ray_sky_stars[number].shown; number++) {
                }
                if (number >= SKY_STARS) {
                    break;
                }
                stardust_ray_sky_stars[number].shown = 1;
                stardust_ray_sky_stars[number].looks = stardust_ray_random_index = (stardust_ray_random_index + 1) & 0xFF;
                stardust_ray_sky_stars[number].x = rand() % 300;
                stardust_ray_sky_stars[number].y = rand() % 150;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_sdust 801B0818 DrawStardustRayRingTask
 * WHAT IT DOES: Draws a ring of light that spreads on the ground.
 * HOW: It starts with the size 0 and grows by the same amount in each frame. From frame 4 on it fades to black; it ends after 13 frames.
 * Entry: nothing; the running task holds the place, the size in stepZ and what it grows by in valueB. Exit: the packet pointer moves on.
 */
void DrawStardustRayRingTask(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    ShownEffectTask *ring;
    ModelDrawRequest *request;

    ring = RUNNING_TASK;
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    scale.vx = scale.vy = scale.vz = ring->stepZ;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = stardust_ray_ring_model;
    request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 0;
    request->texturePage = 0;
    request->palette = 0;
    if (ring->frame >= 4) {
        request->fade = (ring->frame - 4) * 512;
    }
    SetFarColor(0, 0, 0);
    DRAW_MODEL(request, stardust_ray_packet_pointer);
    if (ring->frame >= 12) {
        ring->state = -1;
    }
    if (!battle_paused) {
        ring->stepZ += ring->valueB;
        ring->frame++;
    }
}
