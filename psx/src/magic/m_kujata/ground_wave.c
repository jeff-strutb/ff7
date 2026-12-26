/* The wave that runs over the ground from Kjata: a round mesh with the stage's own ground as its texture, and the actors
 * who go up and down with it. */
#include "kjata.h"

#define WAVE_RINGS 32
#define WAVE_SIDES 16
#define RING_WIDTH 384

/* The commands of one face of the mesh, with colour and points as words. */
typedef struct {
    u32 tag, colour;
    u32 point0;
    u8 u0, v0;
    u16 palette;
    u32 point1;
    u8 u1, v1;
    u16 texturePage;
    u32 point2;
    u8 u2, v2;
    u16 pad2;
    u32 point3;
    u8 u3, v3;
    u16 pad3;
} WavePacket;

typedef struct {
    SVECTOR *corners[4];        /* 00 */
    WavePacket packets[2];      /* 10: one for each of the battle's two pictures */
} WaveQuad;

typedef struct {
    SVECTOR points[WAVE_RINGS + 1][WAVE_SIDES]; /* 0000 */
    WaveQuad quads[WAVE_RINGS][WAVE_SIDES];     /* 1080 */
} WaveMesh;

typedef struct {
    s32 depth;                  /* 00 */
    s32 cue;                    /* 04 */
    s32 flag;                   /* 08 */
} WaveWork;

extern s16 stage_fade_level;
extern WaveMesh *wave_mesh;
extern s32 wave_packet_set;
extern CVECTOR wave_colour;
extern WaveWork *wave_work;
extern WayWork *wave_rider_work;

extern void PrepareKjataGroundPicture(void);

/*
 * @routine m_kujata 801B7668 BuildKjataWaveMesh
 * WHAT IT DOES: Builds the mesh of the wave.
 * HOW: 33 rings of 16 points round the summon's place, all flat. The texture's middle is the mesh's middle, so the picture
 *      of the ground lies on it as the ground itself does.
 * Entry: nothing. Exit: the mesh.
 */
void BuildKjataWaveMesh(void)
{
    s32 ring;
    s32 side;
    s32 set;
    s32 radius;
    s32 outer;
    s32 angle;
    s32 nextAngle;
    WaveQuad *quad;

    for (ring = 0; ring < WAVE_RINGS; ring++) {
        radius = ring * 4;
        outer = radius + 4 < 128 ? radius + 4 : 127;
        for (side = 0; side < WAVE_SIDES; side++) {
            quad = &wave_mesh->quads[ring][side];
            quad->corners[0] = &wave_mesh->points[ring][side];
            quad->corners[1] = &wave_mesh->points[ring][(side + 1) % WAVE_SIDES];
            quad->corners[2] = &wave_mesh->points[ring + 1][side];
            quad->corners[3] = &wave_mesh->points[ring + 1][(side + 1) % WAVE_SIDES];
            angle = side * 0x1000 / WAVE_SIDES;
            nextAngle = (side + 1) * 0x1000 / WAVE_SIDES;
            for (set = 0; set < 2; set++) {
                quad->packets[set].tag = 0x09000000;
                quad->packets[set].u0 = (radius * rsin(angle) >> 12) + 128;
                quad->packets[set].v0 = (radius * rcos(angle) >> 12) + 128;
                quad->packets[set].u1 = (radius * rsin(nextAngle) >> 12) + 128;
                quad->packets[set].v1 = (radius * rcos(nextAngle) >> 12) + 128;
                quad->packets[set].u2 = (outer * rsin(angle) >> 12) + 128;
                quad->packets[set].v2 = (outer * rcos(angle) >> 12) + 128;
                quad->packets[set].u3 = (outer * rsin(nextAngle) >> 12) + 128;
                quad->packets[set].v3 = (outer * rcos(nextAngle) >> 12) + 128;
                quad->packets[set].texturePage = 300;
            }
        }
    }
    for (ring = 0; ring < WAVE_RINGS + 1; ring++) {
        radius = ring < WAVE_RINGS ? ring * RING_WIDTH : 12192;
        for (side = 0; side < WAVE_SIDES; side++) {
            angle = side * 0x1000 / WAVE_SIDES;
            wave_mesh->points[ring][side].vx = radius * rsin(angle) >> 12;
            wave_mesh->points[ring][side].vy = 0;
            wave_mesh->points[ring][side].vz = (-radius * rcos(angle) >> 12) + CIRCLE_Z;
        }
    }
}

/*
 * @routine m_kujata 801B794C PushKjataWave
 * WHAT IT DOES: Moves the wave one ring out and gives the middle a new height.
 * HOW: Goes through the rings from the outermost to the first, and each takes the heights of the ring inside it. All
 *      points of the innermost ring then get the new height.
 * Entry: the height. Exit: nothing.
 */
void PushKjataWave(s32 height)
{
    s32 i;
    s32 side;

    for (i = WAVE_RINGS; i > 0; i--) {
        for (side = 0; side < WAVE_SIDES; side++) {
            wave_mesh->points[i][side].vy = wave_mesh->points[i - 1][side].vy;
        }
    }
    for (i = 0; i < WAVE_SIDES; i++) {
        wave_mesh->points[0][i].vy = height;
    }
}

/*
 * @routine m_kujata 801B79C0 RunKjataGroundWave
 * WHAT IT DOES: Lets the ground go up and down in waves that run out from the summon.
 * HOW: Waits 13 frames; the first of them makes the picture of the ground and the mesh. Then the middle moves for 30
 *      frames, less and less, and for 32 more the last waves run out. The mesh has two sets of packets, as one is still
 *      being drawn while the other is filled.
 * Entry: nothing. Exit: the task ends itself.
 */
void RunKjataGroundWave(void)
{
    u32 colour;
    ShownEffectTask *task;
    s32 frame;
    s32 i;
    s32 side;
    s32 done;
    s32 height;
    WaveQuad *quad;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 13) {
        if (!frame) {
            PrepareKjataGroundPicture();
            BuildKjataWaveMesh();
        }
    } else {
        if (!battle_paused) {
            frame -= 13;
            if (frame < 30) {
                for (i = 0; i < 1; i++) {
                    done = (frame + i << 12) / 30;
                    height = (done * -1000 >> 12) + 1000;
                    PushKjataWave(-((rsin(done * 5) + 0x1000) / 2) * height >> 12);
                }
            } else {
                frame -= 30;
                if (frame < 32) {
                    for (i = 0; i < 1; i++) {
                        PushKjataWave(0);
                    }
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        SetFarColor(stage_colour_red, stage_colour_green, stage_colour_blue);
        DpqColor(&wave_colour, stage_fade_level, (CVECTOR *)&colour);
        colour = colour & 0xFFFFFF | 0x2C000000;
        SetRotMatrix(&summon_view);
        SetTransMatrix(&summon_view);
        for (i = 0; i < WAVE_RINGS; i++) {
            for (side = 0; side < WAVE_SIDES; side++) {
                quad = &wave_mesh->quads[i][side];
                wave_work->depth = RotAverage4(quad->corners[0], quad->corners[1], quad->corners[2], quad->corners[3],
                    &quad->packets[wave_packet_set].point0, &quad->packets[wave_packet_set].point1, &quad->packets[wave_packet_set].point2,
                    &quad->packets[wave_packet_set].point3, &wave_work->cue, &wave_work->flag);
                if (!(wave_work->flag & TOO_FAR_OUT)) {
                    (quad->packets + wave_packet_set)->colour = colour;
                    AddPrim(&battle_frame->depths[wave_work->depth >> 2], &quad->packets[wave_packet_set]);
                }
            }
        }
        wave_packet_set ^= 1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B7CFC RunKjataWaveRider
 * WHAT IT DOES: Lets one actor go up and down with the ground for 75 frames.
 * HOW: Its distance from the summon gives the ring it stands on; the height is taken between two rings. While it is off
 *      its own height it has no shadow. The task's state is the actor; its place keeps the actor's height and flags.
 * Entry: nothing. Exit: the actor's height and flags are as before; the task ends itself.
 */
void RunKjataWaveRider(void)
{
    ShownEffectTask *task;
    ActorBody *body;
    s32 distance;
    s32 part;

    task = RUNNING_TASK;
    body = &ACTOR_BODIES[task->state];
    if (battle_paused) {
        return;
    }
    if (!task->frame) {
        task->place.vy = body->place.vy;
        task->place.vx = DISPLAY_FLAGS(body);
    }
    wave_rider_work->way.vx = wave_rider_work->way.vy = 0;
    wave_rider_work->way.vz = CIRCLE_Z;
    ApplyMatrixSV(&summon_space, &wave_rider_work->way, &wave_rider_work->way);
    wave_rider_work->apart.vx = body->place.vx - (wave_rider_work->way.vx + summon_space.t[0]);
    wave_rider_work->apart.vy = 0;
    wave_rider_work->apart.vz = body->place.vz - (wave_rider_work->way.vz + summon_space.t[2]);
    distance = SquareRoot0(VectorNormal(&wave_rider_work->apart, &wave_rider_work->apart));
    part = (distance % RING_WIDTH << 12) / RING_WIDTH;
    distance /= RING_WIDTH;
    body->place.vy = wave_mesh->points[distance][0].vy * (0x1000 - part) + wave_mesh->points[distance + 1][0].vy * part >> 12;
    if (body->place.vy != task->place.vy) {
        DISPLAY_FLAGS(body) |= ACTOR_NO_SHADOW;
    }
    task->frame++;
    if (task->frame >= 75) {
        body->place.vy = task->place.vy;
        DISPLAY_FLAGS(body) = DISPLAY_FLAGS(body) & ~ACTOR_NO_SHADOW | task->place.vx & ACTOR_NO_SHADOW;
        task->state = -1;
    }
}
