/* The limit break Breath of the Earth: two lights circle round each target and pull a tail behind them, with sparks beside them. */
#include "../m_conf/effect_draws.h"

#define TAIL_POINTS 21
#define TAIL_HALF_HEIGHT 100
#define TARGET_HIT 15

/* The places a light has been at, the oldest written over first. */
typedef struct {
    s16 next;                   /* 00: where the next place goes */
    s16 length;                 /* 02: how many pieces of the tail are drawn */
    SVECTOR points[TAIL_POINTS];       /* 04 */
} LightTail;

/* One light on its circle; also the task for a target and a spark, which use the first fields. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; the target's number in the task for one */
    s16 frame;                  /* 02 */
    LightTail *tail;            /* 04 */
    SVECTOR place;              /* 08: the middle of the circle */
    s16 radius;                 /* 10 */
    s16 radiusStep;             /* 12 */
    s16 angle;                  /* 14 */
    s16 unk16[5];               /* 16 */
} CirclingLightTask;

/* Working memory for one piece of a tail, in the fast RAM. */
typedef struct {
    SVECTOR corners[4];         /* 00 */
    s32 depth;                  /* 20 */
    s32 cue;                    /* 24 */
    s32 flag;                   /* 28 */
    s32 colour;                 /* 2C: and the kind of the packet */
} TailWork;

/* A drawing command for a textured quad, with its texture places as halfwords. */
typedef struct {
    u32 tag, colour;
    u32 point0;
    u16 texture0, palette;
    u32 point1;
    u16 texture1, texturePage;
    u32 point2;
    u16 texture2, unk1E;
    u32 point3;
    u16 texture3, unk26;
} TailQuad;

extern u8 earth_breath_textures[];
extern SpriteAnimation earth_breath_spark_animation;
extern s32 earth_breath_tail_count;
extern TintedSpriteRequest earth_breath_spark_request;
extern TailWork *earth_breath_tail_work;
extern SVECTOR *earth_breath_light_place;
extern s32 earth_breath_start_angle;
extern void *earth_breath_packet_pointer;
extern LightTail earth_breath_tails[];

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

extern void BreathOfEarthPacketBufferTask(void);

/*
 * @routine m_daichi 801B0028 DrawBreathOfEarthSpark
 * WHAT IT DOES: Draws one spark beside a light.
 * HOW: An animated sprite that faces the camera, one picture for each frame. The task ends behind the last picture.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawBreathOfEarthSpark(void)
{
    CirclingLightTask *spark;

    spark = (CirclingLightTask *)RUNNING;
    PlaceScaledBillboard(&spark->place, 0x1000, 0);
    earth_breath_spark_request.frame = spark->frame;
    DRAW_SPRITE(&earth_breath_spark_request, earth_breath_packet_pointer);
    if (!battle_paused) {
        spark->frame++;
        if (spark->frame >= earth_breath_spark_animation.frames) {
            spark->state = -1;
        }
    }
}

/*
 * @routine m_daichi 801B00E8 DrawBreathOfEarthTrail
 * WHAT IT DOES: Draws the tail behind a light.
 * HOW: An upright textured quad between each two places that follow each other. The first and the last piece have pictures of their own with a round
 *      end. A quad that is spoiled by its place before the camera is left out.
 * Entry: the tail, its brightness (0x1000 is all). Exit: the packet pointer moves on.
 */
void DrawBreathOfEarthTrail(LightTail *tail, s32 brightness)
{
    TailQuad *quad;
    s32 shade;
    s32 point;
    s32 i;
    s32 next;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    shade = brightness * 128 >> 12;
    earth_breath_tail_work->colour = shade << 16 | 0x2E000000 | shade << 8 | shade;
    quad = earth_breath_packet_pointer;
    point = (tail->next + TAIL_POINTS - tail->length - 1) % TAIL_POINTS;
    for (i = 0; i < tail->length; i++) {
        next = (point + 1) % TAIL_POINTS;
        earth_breath_tail_work->corners[0].vx = tail->points[point].vx;
        earth_breath_tail_work->corners[0].vy = tail->points[point].vy - TAIL_HALF_HEIGHT;
        earth_breath_tail_work->corners[0].vz = tail->points[point].vz;
        earth_breath_tail_work->corners[1].vx = tail->points[point].vx;
        earth_breath_tail_work->corners[1].vy = tail->points[point].vy + TAIL_HALF_HEIGHT;
        earth_breath_tail_work->corners[1].vz = tail->points[point].vz;
        earth_breath_tail_work->corners[2].vx = tail->points[next].vx;
        earth_breath_tail_work->corners[2].vy = tail->points[next].vy - TAIL_HALF_HEIGHT;
        earth_breath_tail_work->corners[2].vz = tail->points[next].vz;
        earth_breath_tail_work->corners[3].vx = tail->points[next].vx;
        earth_breath_tail_work->corners[3].vy = tail->points[next].vy + TAIL_HALF_HEIGHT;
        earth_breath_tail_work->corners[3].vz = tail->points[next].vz;
        earth_breath_tail_work->depth = RotAverage4(&earth_breath_tail_work->corners[0], &earth_breath_tail_work->corners[1], &earth_breath_tail_work->corners[2], &earth_breath_tail_work->corners[3],
                                        &quad->point0, &quad->point1, &quad->point2, &quad->point3, &earth_breath_tail_work->cue, &earth_breath_tail_work->flag);
        if (!(earth_breath_tail_work->flag & TOO_FAR_OUT)) {
            quad->tag = 0x9000000;
            quad->colour = earth_breath_tail_work->colour;
            if (i == 0) {
                quad->texture0 = 0x3F40;
                quad->texture1 = 0x3F7F;
                quad->texture2 = 0x40;
                quad->texture3 = 0x7F;
            } else if (i == tail->length - 1) {
                quad->texture0 = 0x40;
                quad->texture1 = 0x7F;
                quad->texture2 = 0x3F40;
                quad->texture3 = 0x3F7F;
            } else {
                quad->texture0 = 0;
                quad->texture1 = 0x3F;
                quad->texture2 = 0x3F00;
                quad->texture3 = 0x3F3F;
            }
            quad->palette = 0x7848;
            quad->texturePage = 45;
            AddPrim(&battle_frame->depths[earth_breath_tail_work->depth >> 2], quad);
            quad++;
        }
        point = next;
    }
    earth_breath_packet_pointer = quad;
}

/*
 * @routine m_daichi 801B03DC DrawBreathOfEarthLight
 * WHAT IT DOES: Moves one light on its circle, leaves sparks beside it and draws its tail.
 * HOW: Two steps in each frame. For 30 steps the circle changes its size and the tail gets longer and brighter; for 60 more the light rises, and the
 *      tail gets shorter and darker at the end. The smaller the circle, the faster it goes round. One spark starts in each frame near the light.
 * Entry: nothing; the running task is the light. Exit: the light's place in the fast RAM; the tail is drawn.
 */
void DrawBreathOfEarthLight(void)
{
    CirclingLightTask *light;
    CirclingLightTask *spark;
    s32 part;
    s32 height;
    s32 i;
    s32 brightness;
    s32 step;

    light = (CirclingLightTask *)RUNNING;
    if (light->frame == 0) {
        light->tail->points[0].vx = light->radius * rcos(light->angle) >> 12;
        light->tail->points[0].vy = 0;
        light->tail->points[0].vz = -light->radius * rsin(light->angle) >> 12;
        light->tail->length = 0;
        light->tail->next = 1;
    }
    if (!battle_paused) {
        for (i = 0; i < 2; i++) {
            light->angle += 0x1F400 / light->radius;
            step = light->frame;
            if (step < 30) {
                part = (step << 12) / 30;
                light->radius += light->radiusStep;
                height = 0 * step >> 12;
                if (light->tail->length < 20) {
                    light->tail->length++;
                }
                brightness = part;
            } else {
                step -= 30;
                if (step < 60) {
                    part = (step << 12) / 60;
                    height = part * -2000 >> 12;
                    if (step > 40 && light->tail->length > 0) {
                        light->tail->length--;
                    }
                    brightness = (light->tail->length << 12) / 20;
                } else {
                    light->state = -1;
                    return;
                }
            }
            light->tail->points[light->tail->next].vx = earth_breath_light_place->vx = light->place.vx + (light->radius * rcos(light->angle) >> 12);
            light->tail->points[light->tail->next].vy = earth_breath_light_place->vy = height;
            light->tail->points[light->tail->next].vz = earth_breath_light_place->vz = light->place.vz - (light->radius * rsin(light->angle) >> 12);
            light->tail->next = (light->tail->next + 1) % TAIL_POINTS;
            light->frame++;
        }
        for (i = 0; i < 1; i++) {
            spark = (CirclingLightTask *)START(DrawBreathOfEarthSpark);
            spark->place.vx = earth_breath_light_place->vx + (rand() % 600 - 300);
            spark->place.vy = earth_breath_light_place->vy + (rand() % 600 - 300);
            spark->place.vz = earth_breath_light_place->vz + (rand() % 600 - 300);
        }
    }
    DrawBreathOfEarthTrail(light->tail, brightness);
}

/*
 * @routine m_daichi 801B0858 RunBreathOfEarth
 * WHAT IT DOES: Runs the effect on one target.
 * HOW: Frame 0 starts two lights that circle the opposite ways round: a negative radius turns the way and the side. The next target's lights start
 *      half a turn further on. Frame 15 tells the battle that the target is hit and ends the task. It stands still while the battle is paused.
 * Entry: nothing; the running task holds the target and its place. Exit: the two lights run as tasks, each with a tail of its own.
 */
void RunBreathOfEarth(void)
{
    CirclingLightTask *light;
    CirclingLightTask *task;

    task = (CirclingLightTask *)RUNNING;
    if (!battle_paused) {
        if (task->frame == 0) {
            light = (CirclingLightTask *)START(DrawBreathOfEarthLight);
            light->place = task->place;
            light->tail = &earth_breath_tails[earth_breath_tail_count++];
            light->radius = 3000;
            light->radiusStep = -83;
            light->angle = earth_breath_start_angle;
        }
        if (task->frame == 0) {
            light = (CirclingLightTask *)START(DrawBreathOfEarthLight);
            light->place = task->place;
            light->tail = &earth_breath_tails[earth_breath_tail_count++];
            light->radius = -3000;
            light->radiusStep = 83;
            light->angle = earth_breath_start_angle;
            earth_breath_start_angle ^= 0x800;
        }
        if (task->frame == TARGET_HIT) {
            ShowTargetHit(task->state);
        }
        if (task->frame == TARGET_HIT) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_daichi 801B0A48 BreathOfTheEarthStartOnTarget
 * WHAT IT DOES: Starts the effect on one target.
 * HOW: Starts the task that runs it and gives it the target and the target's middle.
 * Entry: target. Exit: nothing.
 */
void BreathOfTheEarthStartOnTarget(s32 target)
{
    CirclingLightTask *task;

    task = (CirclingLightTask *)START(RunBreathOfEarth);
    task->state = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
}

/*
 * @routine m_daichi 801B0B28 StartBreathOfEarth
 * WHAT IT DOES: Starts Breath of the Earth.
 * HOW: Sends the textures to video RAM, starts the task for the drawing buffers, then the effect on every target, and plays the sound.
 * Entry: targets as bits, the action's number. Exit: nothing.
 */
void StartBreathOfEarth(s32 targets, s32 action)
{
    s32 spare[2];               /* never used; the original keeps room for it */

    EffectTexturesLoad(earth_breath_textures, 0, 0, 0);
    StartEffectTask(BreathOfEarthPacketBufferTask);
    ForEachTarget(targets, action, 0, BreathOfTheEarthStartOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 475);
}
