/* chase_tick.cpp: the motorcycle chase's two ticks to a step (include/chase_tick.h). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "chase_tick.h"
#include "gfx.h"
#include "world_tick.h"

enum { ACTORS = 6, NODES = 140, AWAY = 5,                /* AWAY: the mode of an actor that is not there */
       FAR = 600 };                              /* moved further than this in a step: put there, or the camera cut */

/* an object of the road is 120 bytes long and its matrix 30; the types of both records are longer */
struct Node { int words[30]; };
#pragma pack(push, 2)
struct Root { s16 turn[9]; int x, y, z; };
#pragma pack(pop)
struct Drawn { Node node, parent; int actor; };          /* actor: whose root it hangs on, or -1 */
struct Camera { int isKept, x, y, z; float matrix[16]; };
struct Model { int model, animation, frame; };
struct Before { int there; Root root; Model vehicle, rider; };
/* Cloud's bike, as far as the keys move it */
struct Ride { int sideways, forward, sideSpeed, forwardSpeed, steer, lean; };

static KEPT int s_ends = 1, s_running;
static KEPT int s_swing;
static KEPT int s_shown;                         /* the list of the last step: 0 or 1 */
static KEPT Drawn s_drawn[2][NODES];
static KEPT int s_count[2], s_riders[2];         /* of them the first, which belong to the bikes */
static KEPT Camera s_camera[2];                  /* of the last step and of the one before it */
static KEPT Before s_before[ACTORS];
static KEPT Ride s_ride;                         /* where the last step began */
static KEPT int s_direction, s_buttons, s_rides;

static HighwayActorState *state_of(int i) { return (HighwayActorState *)((char *)&highwayActors[0].mode + i * 424); }
static HighwayActorDrawing *drawing_of(int i) { return (HighwayActorDrawing *)(highwayActorDrawing + i * 424); }
static Root *root_of(int i) { return (Root *)&*drawing_of(i)->rootPart; }
static HighwayMovedActor *cloud(void) { return (HighwayMovedActor *)state_of(0); }

/* ---- the ticks ---------------------------------------------------------------------------------------- */
void StartChaseTicks(void)
{
    s_ends = 1;
    s_running = s_swing = s_shown = s_rides = 0;
    s_count[0] = s_count[1] = s_riders[0] = s_riders[1] = 0;
    memset(s_camera, 0, sizeof s_camera);
    memset(s_before, 0, sizeof s_before);
}

void NextChaseTick(void) { s_ends = !s_ends; }
int ChaseStepEnds(void) { return s_ends; }

void KeepChaseSwing(void)
{
    if (s_ends)
        s_swing = highwaySwing;
    else {
        if (!highwaySwing && !highwayInputLocked)
            highwaySwing = s_swing;
        s_swing = 0;
    }
}

/* ---- the step ------------------------------------------------------------------------------------------ */
static Model model_now(int at)
{
    const HighwayDrawnModel *m = AT(const HighwayDrawnModel *, at);
    Model now = { at, at ? m->animationNumber : 0, at ? m->frame : 0 };
    return now;
}

static Ride ride_now(void)
{
    const HighwayMovedActor *c = cloud();
    Ride r = { c->sideways, c->forward, c->sideSpeed, c->forwardSpeed, c->steerOrBurst, c->lean };
    return r;
}

static int rides_freely(void) { return !highwayInputLocked && !cloud()->pathState && !cloud()->mode; }

void BeginChaseStep(void)
{
    for (int i = 0; i < ACTORS; i++) {
        Before *b = &s_before[i];
        /* its root has a place only once it has been drawn */
        b->there = s_camera[0].isKept && state_of(i)->mode != AWAY;
        if (b->there) {
            b->root = *root_of(i);
            b->vehicle = model_now(drawing_of(i)->vehicleModel);
            b->rider = model_now(drawing_of(i)->riderModel);
        }
    }
    s_ride = ride_now();
    s_direction = highwayDirection;
    s_buttons = highwayButtons;
    s_rides = rides_freely();
    s_shown = !s_shown;
    s_count[s_shown] = s_riders[s_shown] = 0;
    s_running = 1;
}

int KeepChaseNode(PsxTurnMatrix *node)
{
    if (!s_running)
        return 0;
    if (s_count[s_shown] < NODES) {
        Drawn *d = &s_drawn[s_shown][s_count[s_shown]++];
        d->node = *(Node *)node;
        d->parent = *AT(Node *, node->parentNode);
        d->actor = -1;
        for (int i = 0; i < ACTORS; i++)
            if (state_of(i)->mode != AWAY && node->parentNode == REF(root_of(i)))
                d->actor = i;
    }
    return 1;
}

void KeepChaseEffects(void) { s_riders[s_shown] = s_count[s_shown]; }

void KeepChaseCamera(void)
{
    s_camera[1] = s_camera[0];
    s_camera[0].isKept = 1;
    s_camera[0].x = highwayCamera->originX;
    s_camera[0].y = highwayCamera->originY;
    s_camera[0].z = highwayCamera->originZ;
    memcpy(s_camera[0].matrix, &*highwayMatrices->cameraMatrix, sizeof s_camera[0].matrix);
}

void EndChaseStep(void)
{
    s_running = 0;
    s_rides &= rides_freely();
}

/* ---- Cloud's keys between two beats -------------------------------------------------------------------- */
static int held(int value, int most) { return value > most ? most : value < -most ? -most : value; }

/* what a step does to the bike: MoveHighwayActor and PoseHighwayActor in src/highway/highway_03.cpp */
static Ride ridden(Ride r, int direction, int buttons)
{
    static const s16 way[10] = { 0, 0xa00, 0xc00, 0xe00, 0x800, 0, 0, 0x600, 0x400, 0x200 };
    const HighwayMovedActor *c = cloud();
    int lean = ((const HighwayPosedActor *)c)->leanSpeed, upright = ((const HighwayPosedActor *)c)->uprightSpeed;

    if (direction) {
        r.sideSpeed += PsxCos(way[direction]) * 0x658 >> 12;
        r.forwardSpeed += PsxSin(way[direction]) * 0x658 >> 11;
    }
    r.sideSpeed = r.sideSpeed * 8 / 10;
    r.forwardSpeed = r.forwardSpeed * 8 / 10;
    r.sideways += r.sideSpeed;
    r.forward += r.forwardSpeed;
    if (direction) {
        r.steer += PsxCos(way[direction]) >> 1;
        r.steer = held(r.steer, 0x4400);
    } else {
        if (r.steer > 0x3ff)
            r.steer -= 0xc00;
        if (r.steer < -0x3ff)
            r.steer += 0xc00;
        if (r.steer > -0x400 && r.steer < 0x400)
            r.steer = 0;
    }
    if (buttons & 0x20 && r.lean < cloudLeanLimit)
        r.lean += lean;
    if (buttons & 0x10 && r.lean > -cloudLeanLimit)
        r.lean -= lean;
    if (!direction) {
        r.lean += r.lean > upright ? -upright : r.lean < -upright ? upright : 0;
        if (r.lean > -upright && r.lean < upright)
            r.lean = 0;
    }
    return r;
}

/* The beat has made the whole step with its own keys. With others now, half of what they would have changed. */
void SteerBetweenBeats(void)
{
    HighwayMovedActor *c = cloud();
    EffectScratchVector angles;
    HighwayEffect place;
    Root *root = root_of(0);
    Ride was, now;

    if (!s_rides || !rides_freely() || (highwayDirection == s_direction && !((highwayButtons ^ s_buttons) & 0x30)))
        return;
    was = ridden(s_ride, s_direction, s_buttons);
    now = ridden(s_ride, highwayDirection, highwayButtons);
    if (c->sideSpeed == was.sideSpeed && c->forwardSpeed == was.forwardSpeed) {      /* not pushed away by another */
        c->sideSpeed += (now.sideSpeed - was.sideSpeed) / 2;
        c->forwardSpeed += (now.forwardSpeed - was.forwardSpeed) / 2;
    }
    c->sideways += (now.sideways - was.sideways) / 2;
    c->forward += (now.forward - was.forward) / 2;
    c->steerOrBurst += (now.steer - was.steer) / 2;
    c->lean = held(c->lean + (now.lean - was.lean) / 2, cloudLeanLimit);
    LimitHighwayActor(0);
    ((Object *)&*highwayRoad)->HighwayPlaceAt(highwayActorDistance + (c->forward >> 8), c->sideways >> 8, &place, &angles);
    if (!c->spinTimer)
        angles.z += c->lean;
    PsxRotMatrixYXZ(&angles, (PsxMatrix *)root);
    root->x = place.placeX;
    root->y = place.placeY;
    root->z = place.placeZ;
}

/* ---- the picture --------------------------------------------------------------------------------------- */
static int middle(int a, int b) { return a + ((b - a) >> 1); }

static int is_near(const float *a, const float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return x * x + y * y + z * z < (float)FAR * FAR;
}

static int is_near(const Root *a, const Root *b)
{
    float from[3] = { (float)a->x, (float)a->y, (float)a->z }, to[3] = { (float)b->x, (float)b->y, (float)b->z };
    return is_near(from, to);
}

/* half way between two turns, with the length of the rows kept: s16 or float, rows of 3 */
template <class T> static void turn_middle(T *out, const T *a, const T *b, int rows, int stride, float round)
{
    for (int i = 0; i < rows; i++, out += stride, a += stride, b += stride) {
        float m[3], n = 0, want = 0;
        for (int k = 0; k < 3; k++) {
            m[k] = ((float)a[k] + (float)b[k]) * 0.5f;
            n += m[k] * m[k];
            want += (float)b[k] * (float)b[k];
        }
        n = n > 0 ? sqrtf(want / n) : 1;
        for (int k = 0; k < 3; k++)
            out[k] = (T)(round != 0 ? floorf(m[k] * n + round) : m[k] * n);
    }
}

static void place_camera(const Camera *c)
{
    highwayCamera->originX = c->x;
    highwayCamera->originY = c->y;
    highwayCamera->originZ = c->z;
    memcpy(&*highwayMatrices->cameraMatrix, c->matrix, sizeof c->matrix);
}

/* where the eye of a camera is, counted from the place everything is drawn around */
static void eye_of(const float *m, float *eye)
{
    float a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g = m[8], h = m[9], i = m[10], x = -m[12], y = -m[13], z = -m[14];
    float size = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    size = size != 0 ? 1 / size : 0;
    eye[0] = (x * (e * i - f * h) + y * (f * g - d * i) + z * (d * h - e * g)) * size;
    eye[1] = (x * (c * h - b * i) + y * (a * i - c * g) + z * (b * g - a * h)) * size;
    eye[2] = (x * (b * f - c * e) + y * (c * d - a * f) + z * (a * e - b * d)) * size;
}

/* The eye goes half of its way and the view half of its turn, around the place the new camera draws around. */
static Camera camera_seen(void)
{
    const Camera *a = &s_camera[1], *b = &s_camera[0];
    Camera c = *b;
    float from[3], to[3], ahead = 0, long_a = 0, long_b = 0;
    int i, k;

    if (s_ends || !a->isKept)
        return c;
    eye_of(a->matrix, from);
    eye_of(b->matrix, to);
    from[0] += (float)(a->x - b->x);
    from[1] += (float)(a->y - b->y);
    from[2] += (float)(a->z - b->z);
    for (i = 0; i < 3; i++) {
        ahead += a->matrix[i * 4 + 2] * b->matrix[i * 4 + 2];
        long_a += a->matrix[i * 4 + 2] * a->matrix[i * 4 + 2];
        long_b += b->matrix[i * 4 + 2] * b->matrix[i * 4 + 2];
    }
    /* a cut: it leaps, or looks more than 30 degrees away from where it looked */
    if (!is_near(from, to) || ahead < 0.866f * sqrtf(long_a * long_b))
        return c;
    turn_middle(c.matrix, a->matrix, b->matrix, 3, 4, 0);
    for (k = 0; k < 3; k++)
        c.matrix[12 + k] = -((from[0] + to[0]) * c.matrix[k] + (from[1] + to[1]) * c.matrix[4 + k] + (from[2] + to[2]) * c.matrix[8 + k]) * 0.5f;
    return c;
}

/* the matrices of an actor's vehicle and rider, as DrawHighwayActor makes them */
static void place_models(int i)
{
    const HighwayActorState *a = state_of(i);
    const HighwayActorDrawing *d = drawing_of(i);
    PsxTurnMatrix seen;
    Matrix4 matrix, half, turned;

    ((Object *)root_of(i))->GetHighwayNodeMatrix((PsxMatrix *)&seen);
    PsxMatrixToTransposedFloat(&seen, &matrix);
    MakeRotationMatrixY(180.0f, &half);
    MultiplyMatrix(REF(&half), REF(&matrix), REF(&turned));
    for (int rider = 0; rider < 2; rider++) {
        int at = rider ? d->riderModel : d->vehicleModel;
        const Model *b = rider ? &s_before[i].rider : &s_before[i].vehicle;
        if (!at || (rider ? a->riderKind : a->vehicleKind) == 19)
            continue;
        HighwayDrawnModel *m = AT(HighwayDrawnModel *, at);
        MultiplyMatrix(REF(&turned), REF(&*highwayMatrices->cameraMatrix), REF(&*m->animated) + 100);
        if (!s_ends && s_before[i].there && b->model == at && b->animation == m->animationNumber)
            SetWorldPose(m, b->frame);
    }
}

static FILE *file_of(const char *variable)
{
    const char *path = getenv(variable);
    return path && *path ? fopen(path, "w") : 0;
}

/* Flames, sparks and smoke stay for whole steps: half way they are still those of the step before. */
static void draw_nodes(int list, int from, int to)
{
    for (; from < to; from++) {
        Drawn *d = &s_drawn[list][from];
        PsxTurnMatrix *node = (PsxTurnMatrix *)&d->node;
        if (d->actor >= 0 && state_of(d->actor)->mode != AWAY)
            node->parentNode = REF(root_of(d->actor));
        else if (node->parentNode != REF(&*highwayNodes))
            node->parentNode = REF(&d->parent);
        ((Object *)node)->DrawHighwayNode(0);
    }
}

void DrawChase(void)
{
    static FILE *s_file = file_of("FF7_CHASE_SHOWN");
    Camera live = { 1, highwayCamera->originX, highwayCamera->originY, highwayCamera->originZ, {} }, seen = camera_seen();
    Root root[ACTORS];
    int i, moved[ACTORS], list = s_ends ? s_shown : !s_shown;

    memcpy(live.matrix, &*highwayMatrices->cameraMatrix, sizeof live.matrix);
    place_camera(&seen);
    ClearWorldPoses();
    if (s_file)
        fprintf(s_file, "%u %d camera %d %d %d %d", gfx_ticks(), s_ends, highwayCamera->kind, seen.x, seen.y, seen.z);
    for (i = 0; i < ACTORS; i++) {
        Root *r = root_of(i), *b = &s_before[i].root;
        moved[i] = 0;
        if (state_of(i)->mode == AWAY)
            continue;
        if (!s_ends && s_before[i].there && is_near(r, b)) {
            moved[i] = 1;
            root[i] = *r;
            turn_middle(r->turn, b->turn, root[i].turn, 3, 3, 0.5f);
            r->x = middle(b->x, r->x);
            r->y = middle(b->y, r->y);
            r->z = middle(b->z, r->z);
        }
        place_models(i);
        if (s_file) {
            HighwayNodeMatrix *n = (HighwayNodeMatrix *)r;
            PsxMatrix m;
            Matrix4 f;
            ((Object *)n)->GetHighwayNodeMatrix(&m);
            PsxMatrixToTransposedFloat((PsxTurnMatrix *)&m, &f);
            const Matrix4 &c = *highwayMatrices->cameraMatrix;
            fprintf(s_file, " | %d %d %d %d %.2f %.2f %.2f", i, r->x, r->y, r->z,
                    f.m30 * c.m00 + f.m31 * c.m10 + f.m32 * c.m20 + c.m30, f.m30 * c.m01 + f.m31 * c.m11 + f.m32 * c.m21 + c.m31,
                    f.m30 * c.m02 + f.m31 * c.m12 + f.m32 * c.m22 + c.m32);
        }
    }
    if (s_file) {
        fprintf(s_file, "\n");
        fflush(s_file);
    }

    draw_nodes(list, 0, s_riders[list]);
    ((Object *)&highwayActorModels)->DrawHighwayActorModels(GetGraphicsState());
    DrawHighwayBackdrop();
    DrawHighwayRoad();
    draw_nodes(list, s_riders[list], s_count[list]);

    for (i = 0; i < ACTORS; i++)
        if (moved[i])
            *root_of(i) = root[i];
    place_camera(&live);
}

/* ---- for checks ---------------------------------------------------------------------------------------- */
extern "C" uint32_t os_rand_state(void);

void TraceChase(void)
{
    static FILE *f = file_of("FF7_CHASE");
    const HighwayCameraWork *c = (const HighwayCameraWork *)&*highwayCamera;
    int i;

    if (!f)
        return;
    fprintf(f, "tick %u rand %08x way %d speed %d piece %d event %d score %d hp", gfx_ticks(), os_rand_state(), highwayDistance,
            highwaySpeed, highwayPieceCount, nextHighwayEvent, highwayScore);
    for (i = 0; i < 5; i++)
        fprintf(f, " %d/%d", highwayParty[i].hp, highwayParty[i].flash);
    fprintf(f, " camera %d eye %d %d %d at %d %d %d", c->kind, c->eyeX, c->eyeY, c->eyeZ, c->originX, c->originY, c->originZ);
    for (i = 0; i < ACTORS; i++) {
        const HighwayActorState *a = state_of(i);
        const HighwayActorDrawing *d = drawing_of(i);
        const Model v = model_now(d->vehicleModel), r = model_now(d->riderModel);
        fprintf(f, " | %d: %d %d %d hit %d frames %d %d", i, a->mode, a->sideways, a->forward, a->hitPoints, v.model ? v.frame : -1,
                r.model ? r.frame : -1);
        if (d->rootPart)
            fprintf(f, " root %d %d %d", d->rootPart->transX, d->rootPart->transY, d->rootPart->transZ);
    }
    fprintf(f, "\n");
    fflush(f);
}
