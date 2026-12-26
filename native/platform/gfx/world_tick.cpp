/* world_tick.cpp: the world map's two ticks to a step (include/world_tick.h). */
#include <math.h>
#include <string.h>

#include "game.h"
#include "world_tick.h"

KEPT int worldPart = WORLD_BEAT;
static KEPT int s_steps;                       /* counts the first ticks */
static KEPT int s_held;                        /* the buttons in the first tick */

void StartWorldTicks(void) { worldPart = WORLD_BEAT; }

void NextWorldTick(void)
{
    /* while the menu is open, and when it has closed, only the beats count */
    worldPart = worldPart != WORLD_HALF && !worldMenuOpen ? WORLD_HALF : WORLD_BEAT;
    if (worldPart == WORLD_HALF) {
        s_steps++;
        s_held = GetButtonsHeld();
    }
}

int WorldShare(int whole)
{
    return worldPart == WORLD_WHOLE ? whole : worldPart == WORLD_HALF ? whole >> 1 : whole - (whole >> 1);
}

int GetBeatButtons(void) { return GetButtonsHeld() | (worldPart == WORLD_BEAT ? s_held : 0); }

/* ---- values on their way ------------------------------------------------------------------------ */
int EaseFrom(WorldEase *e, int now)
{
    /* something else has set it since the first tick, or it was not moving then: it starts from there */
    if (worldPart != WORLD_BEAT || e->step != s_steps || e->shown != now)
        e->from = now;
    return e->from;
}

int EaseTo(WorldEase *e, int whole)
{
    e->step = s_steps;
    e->shown = worldPart == WORLD_HALF ? e->from + ((whole - e->from) >> 1) : whole;
    if (worldPart != WORLD_HALF)
        e->from = whole;                  /* a second call in the same tick goes on from here */
    return e->shown;
}

/* ---- the entities ---------------------------------------------------------------------------------- */
enum { ENTITIES = 16, WIDTH = 0x48000, DEPTH = 0x38000 };
static KEPT WorldAhead s_ahead[ENTITIES];
static KEPT struct { Block16 beat, half; } s_place[ENTITIES];

static int number_of(WorldEntity *entity)
{
    unsigned n = (unsigned)(REF(entity) - REF(worldEntityRecords)) / 192u;
    return n < ENTITIES ? (int)n : -1;
}

static void move(WorldEntity *entity, int x, int z)
{
    entity->x = (entity->x + x + WIDTH) % WIDTH;
    entity->z = (entity->z + z + DEPTH) % DEPTH;
    if (x || z)
        entity->flags |= 1;
}

void MoveEntityAhead(WorldEntity *entity, int stepX, int stepY, int stepZ, int sinkStep)
{
    int n = number_of(entity);
    WorldAhead *a = &s_ahead[n];
    if (n < 0)
        return;
    a->x += stepX >>= 1;
    a->y += stepY >>= 1;
    a->z += stepZ >>= 1;
    a->sunk += sinkStep >>= 1;
    move(entity, stepX, stepZ);
    entity->y += stepY;
    entity->heightOffset -= sinkStep;
}

/* the entity has just turned a whole step from facingFrom: it is shown half way */
void TurnEntityAhead(WorldEntity *entity, int facingFrom)
{
    int n = number_of(entity), way = (entity->facing - facingFrom) << 20 >> 21;
    if (n < 0)
        return;
    entity->facing = facingFrom + way & 0xfff;
    s_ahead[n].facingFrom = facingFrom;
    s_ahead[n].facingShown = entity->facing;
    s_ahead[n].isTurned = 1;
}

void TakeBackWorldAhead(void)
{
    WorldEntity *entity;
    int n;
    for (entity = worldEntityList; entity; entity = AT(WorldEntity *, entity->next)) {
        WorldAhead *a = &s_ahead[n = number_of(entity)];
        if (n < 0)
            continue;
        move(entity, -a->x, -a->z);
        entity->y -= a->y;
        entity->heightOffset += a->sunk;
        if (a->isTurned && entity->facing == a->facingShown)
            entity->facing = a->facingFrom;
    }
    memset(s_ahead, 0, sizeof s_ahead);
}

/* it has been put back to its last place in this very tick: there is nothing to take back of the way */
void StopWorldAhead(WorldEntity *entity, int keepsHeight)
{
    int n = number_of(entity);
    if (n < 0)
        return;
    s_ahead[n].x = s_ahead[n].z = 0;
    if (!keepsHeight)
        s_ahead[n].y = 0;
}

void ForgetWorldAhead(WorldEntity *entity)
{
    int n = number_of(entity);
    if (n >= 0)
        memset(&s_ahead[n], 0, sizeof s_ahead[n]);
}

/* after "the last place" of each was set for this tick */
void KeepBeatPlaces(void)
{
    WorldEntity *entity;
    int n;
    for (entity = worldEntityList; entity; entity = AT(WorldEntity *, entity->next))
        if ((n = number_of(entity)) >= 0)
            *(worldPart == WORLD_HALF ? &s_place[n].beat : &s_place[n].half) = *(Block16 *)&entity->lastX;
}

/* one that came or was put somewhere on this beat has another last place, and keeps it */
void UseBeatPlaces(void)
{
    WorldEntity *entity;
    int n;
    for (entity = worldEntityList; entity; entity = AT(WorldEntity *, entity->next))
        if ((n = number_of(entity)) >= 0 && !memcmp(&entity->lastX, &s_place[n].half, 12))
            *(Block16 *)&entity->lastX = s_place[n].beat;
}

int HasWalkedStep(void)
{
    static KEPT int walked;                    /* ticks not counted yet */
    int n = playerWorldEntity ? number_of(playerWorldEntity) : -1;
    if (n < 0)
        return 0;
    const Block16 &half = s_place[n].half, &beat = s_place[n].beat;
    walked += (half.w[0] != beat.w[0] || half.w[2] != beat.w[2]) + (playerWorldEntity->x != half.w[0] || playerWorldEntity->z != half.w[2]);
    if (walked < 2)
        return 0;
    walked -= 2;
    return 1;
}

/* ---- the models' poses ------------------------------------------------------------------------------- */
enum { POSES = 20, BONES = 64 };
static struct { void *slot; int from; } s_poses[POSES];
static int s_pose_count;

void ClearWorldPoses(void) { s_pose_count = 0; }

void SetWorldPose(void *slot, int from)
{
    if (s_pose_count < POSES) {
        s_poses[s_pose_count].slot = slot;
        s_poses[s_pose_count++].from = from;
    }
}

static float turn_between(float from, float to)
{
    float way = fmodf(to - from, 360.0f);
    return way > 180.0f ? way - 360.0f : way < -180.0f ? way + 360.0f : way;
}

/* Three angles half way between two others. The same turn can be written with other angles: the two outer ones
 * half a turn on and the middle one mirrored. The nearer way is taken. */
static void between_angles(const float *a, const float *b, const s8 *order, float *out)
{
    float way[3], other[3], sum = 0, other_sum = 0;
    int i;
    for (i = 0; i < 3; i++) {
        way[i] = turn_between(a[i], b[i]);
        other[i] = turn_between(a[i], i == order[1] ? 180.0f - b[i] : b[i] + 180.0f);
        sum += fabsf(way[i]);
        other_sum += fabsf(other[i]);
    }
    for (i = 0; i < 3; i++)
        out[i] = a[i] + (sum <= other_sum ? way[i] : other[i]) * 0.5f;
}

/* a turn and a place half way between two others, close to each other */
static void between_matrices(const float *a, const float *b, float *out)
{
    int i, k;
    for (i = 0; i < 16; i++)
        out[i] = (a[i] + b[i]) * 0.5f;
    for (i = 0; i < 12; i += 4) {
        float n = 0, m = 0;
        for (k = 0; k < 3; k++) {
            n += out[i + k] * out[i + k];
            m += a[i + k] * a[i + k];
        }
        n = n > 0 ? sqrtf(m / n) : 1;
        for (k = 0; k < 3; k++)
            out[i + k] *= n;
    }
}

SkeletonAnimation *GetWorldPose(void *slot, SkeletonAnimation *animation, int *picture)
{
    static SkeletonAnimation made;
    static AnimationFrame frame;
    static float numbers[(BONES + 1) * 16];
    int i, from = -1, to = *picture;

    for (i = 0; i < s_pose_count; i++)
        if (s_poses[i].slot == slot)
            from = s_poses[i].from;
    if (from < 0 || from == to || !animation || from >= animation->frameCount || to < 0 || to >= animation->frameCount || animation->boneCount > BONES)
        return animation;
    made = *animation;
    made.frameCount = 1;
    made.frames = &frame;
    if (animation->hasMatrices) {
        int size = (animation->boneCount + 1) * 64;
        const float *a = AT(const float *, animation->matrices + from * size), *b = AT(const float *, animation->matrices + to * size);
        for (i = 0; i <= animation->boneCount; i++)
            between_matrices(a + i * 16, b + i * 16, numbers + i * 16);
        made.matrices = REF(numbers);
    } else {
        const AnimationFrame *a = animation->frames + from, *b = animation->frames + to;
        const s8 *order = (const s8 *)&animation->axisOrder;
        const float *ra = AT(const float *, a->root), *rb = AT(const float *, b->root);
        between_angles(ra, rb, order, numbers);
        for (i = 3; i < 6; i++)
            numbers[i] = (ra[i] + rb[i]) * 0.5f;
        for (i = 0; i < animation->boneCount; i++)
            between_angles(AT(const float *, a->boneAngles) + i * 3, AT(const float *, b->boneAngles) + i * 3, order, numbers + 6 + i * 3);
        frame.root = REF(numbers);
        frame.boneAngles = REF(numbers + 6);
    }
    *picture = 0;
    return &made;
}
