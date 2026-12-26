/* A short laser: a beam from the attacker to the target, with a light where it starts and a spark where it ends. */
/* effect.h knows fewer fields of an actor than are used here. Its declaration is kept out of the way of the one below. */
#define battleModels actorsAsInEffectHeader
#include "../effect_more.h"
#undef battleModels

#define BEAM_COLOUR 0x2E808080          /* half clear, with a texture */
#define BEAM_PAGE 46
#define BEAM_PALETTE 0x7808

/* Everything that shows one actor in the battle, with the fields used here. */
typedef struct {
    u8 unk000[0x2B];
    u8 centerPart;              /* 02B */
    u8 unk02C[8];
    u8 attachPart9;             /* 034: where the laser starts */
    u8 unk035[0xB67];
} LaserActor;

extern LaserActor battleModels[];

extern u8 short_laser_textures[];
extern SpriteFrameRequest short_laser_light_request;
extern SpriteFrameRequest short_laser_spark_request;
extern void *short_laser_next_packet;

extern s32 ReadGeomScreen(void);
extern s32 RotTransPers(SVECTOR *v, u32 *screen, s32 *cue, s32 *flag);
extern void ForEachTarget(s32 targets, s32 caster, s32 pause, void (*start)(s32 target, s32 caster));

extern void ShortLaserPacketBufferTask(void);

/*
 * @routine m_laser 801B0020 DrawShortLaserBeam
 * WHAT IT DOES: A task that draws the beam for eight frames.
 * HOW: The two ends are brought to the screen, and a textured quad is laid between them, as wide as the middle depth asks for. Each frame has a
 *      strip of 32 lines of the texture. The quad is not given to the order table's entry but to the packet the entry points to, and so comes
 *      right behind it.
 * Entry: nothing; the running task has the two ends in place and step. Exit: nothing.
 */
void DrawShortLaserBeam(void)
{
    SVECTOR from;
    SVECTOR to;
    VECTOR way;
    s32 cue;
    s32 flag;
    ShownEffectTask *task;
    POLY_FT4 *beam;
    s32 depth;
    s32 screen;

    task = RUNNING_TASK;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    depth = RotTransPers(&task->place, (u32 *)&from, &cue, &flag);
    depth += RotTransPers((SVECTOR *)&task->stepX, (u32 *)&to, &cue, &flag);
    depth /= 2;
    if (depth > 0) {
        beam = short_laser_next_packet;
        short_laser_next_packet = beam + 1;
        way.vx = to.vx - from.vx;
        way.vy = to.vy - from.vy;
        way.vz = 0;
        VectorNormal(&way, &way);
        screen = ReadGeomScreen();
        way.vx = way.vx * screen / depth >> 6;
        way.vy = way.vy * screen / depth >> 6;
        beam->tag = 0x09000000;
        setColour0(beam, BEAM_COLOUR);
        beam->x0 = from.vx + way.vy;
        beam->y0 = from.vy - way.vx;
        beam->x1 = from.vx - way.vy;
        beam->y1 = from.vy + way.vx;
        beam->x2 = to.vx + way.vy;
        beam->y2 = to.vy - way.vx;
        beam->x3 = to.vx - way.vy;
        beam->y3 = to.vy + way.vx;
        beam->u0 = beam->u1 = 0;
        beam->u2 = beam->u3 = 255;
        beam->v0 = beam->v2 = task->frame * 32;
        beam->v1 = beam->v3 = task->frame * 32 + 31;
        beam->tpage = BEAM_PAGE;
        beam->clut = BEAM_PALETTE;
        AddPrim((u32 *)battle_frame->depths[depth >> 2], beam);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_laser 801B02F8 DrawShortLaserLight
 * WHAT IT DOES: A task that draws the light of the laser for eight frames.
 * HOW: A sprite that faces the camera, with three pictures in turn.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawShortLaserLight(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x1000, -200);
    short_laser_light_request.frame = task->frame % 3;
    short_laser_next_packet = DrawEffectSpriteFrame(&short_laser_light_request, battle_frame->depths, 12, short_laser_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_laser 801B03D8 DrawShortLaserSpark
 * WHAT IT DOES: A task that draws the spark where the laser hits.
 * HOW: A sprite that faces the camera and runs through eight pictures once.
 * Entry: nothing; the running task has the place. Exit: nothing.
 */
void DrawShortLaserSpark(void)
{
    ShownEffectTask *task;

    task = RUNNING_TASK;
    PlaceScaledBillboard(&task->place, 0x1000, -200);
    short_laser_spark_request.frame = task->frame;
    short_laser_next_packet = DrawEffectSpriteFrame(&short_laser_spark_request, battle_frame->depths, 12, short_laser_next_packet);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_laser 801B048C RunShortLaserEffect
 * WHAT IT DOES: Runs the laser on one target.
 * HOW: In frame 3 the beam and the light come with a sound, in frame 7 the spark comes and the target is hit. The light's place is copied from a
 *      local that is never set, and the sound is given the address of the light's step where the side it comes from belongs.
 * Entry: nothing; the running task has the target and the attacker. Exit: the tasks it starts.
 */
void RunShortLaserEffect(void)
{
    s32 unused[10];             /* the original leaves room for it */
    VECTOR lightPlace;
    ShownEffectTask *task;
    ShownEffectTask *made;

    task = RUNNING_TASK;
    if (!battle_paused) {
        if (task->frame == 3) {
            made = START_TASK(DrawShortLaserBeam);
            GetActorBonePosition(task->stepC, battleModels[task->stepC].attachPart9, &made->place);
            GetActorBonePosition(task->valueC, battleModels[task->valueC].centerPart, (SVECTOR *)&made->stepX);
            made = START_TASK(DrawShortLaserLight);
            made->place.vx = lightPlace.vx;
            made->place.vy = lightPlace.vy;
            made->place.vz = lightPlace.vz;
            PlayEffectSound(32, (s32)&made->stepX, 58);
        } else if (task->frame == 7) {
            made = START_TASK(DrawShortLaserSpark);
            GetActorBonePosition(task->valueC, battleModels[task->valueC].centerPart, &made->place);
            ShowTargetHit(task->valueC);
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_laser 801B0640 StartShortLaserOnTarget
 * WHAT IT DOES: Starts the laser on one target.
 * HOW: The task keeps the two actors.
 * Entry: the target, the attacker. Exit: a running task.
 */
void StartShortLaserOnTarget(s32 target, s32 caster)
{
    ShownEffectTask *task;

    task = START_TASK(RunShortLaserEffect);
    task->valueC = target;
    task->stepC = caster;
}

/*
 * @routine m_laser 801B06F4 StartShortLaser
 * WHAT IT DOES: Starts the effect: its textures, its packets, and one task for each target.
 * HOW: The targets come one frame apart.
 * Entry: the targets, one bit for each actor; the attacker. Exit: the running tasks.
 */
void StartShortLaser(s32 targets, s32 caster)
{
    EffectTexturesLoad(short_laser_textures, 0, 0, 0);
    StartEffectTask(ShortLaserPacketBufferTask);
    ForEachTarget(targets, caster, 1, StartShortLaserOnTarget);
}
