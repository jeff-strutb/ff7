/* Cloud's limit break Braver: a shine on the sword, the trail it draws through the air, and the impact. */
#include "../m_hado/attack_effects.h"

#define SHINE_FRAME 10
#define TRAIL_FRAME 17
#define HIT_FRAME 26
#define TRAIL_EDGES 16
#define TRAIL_FRAMES 20

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02: for the sprites the picture is in the upper byte */
    s16 target;                 /* 04 */
    s16 attacker;               /* 06 */
    SVECTOR place;              /* 08 */
    s16 distance;               /* 10: towards the camera, below 0 */
    u8 unk12[0xE];              /* 12 */
} BraverTask;

#define BRAVER_TASKS ((BraverTask *)effect_tasks)

/* Where the weapon of an actor is. */
typedef struct {
    u8 unk00[8];                /* 00 */
    MATRIX matrix;              /* 08 */
    u8 unk28[0x18];             /* 28 */
} WeaponPose;

/* Where the sword was in one frame. */
typedef struct {
    SVECTOR hilt;               /* 00 */
    SVECTOR tip;                /* 08 */
} TrailEdge;

#define setUV0(p, w) (*(u16 *)&(p)->u0 = (w))
#define setUV1(p, w) (*(u16 *)&(p)->u1 = (w))
#define setUV2(p, w) (*(u16 *)&(p)->u2 = (w))
#define setUV3(p, w) (*(u16 *)&(p)->u3 = (w))

extern WeaponPose actor_weapons[];
extern s32 braver_trail_index;
extern u8 braver_textures[];
extern s32 braver_shine_pictures;                  /* how many pictures the shine has */
extern LongAnimation braver_impact_animation;
extern TintedSpriteRequest braver_shine_request;
extern SVECTOR braver_shine_point;
extern MATRIX braver_shine_matrix;
extern SVECTOR braver_sword_tip;
extern SpriteFrameRequest braver_impact_request;
extern TrailEdge braver_trail_edges[TRAIL_EDGES];
extern void *braver_next_packet;

extern s32 RotAverage4(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, u32 *sa, u32 *sb, u32 *sc, u32 *sd, s32 *cue, s32 *flag);

extern void MakeMatrixRelative(MATRIX *base, MATRIX *matrix, MATRIX *result);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern void BraverPacketBufferTask(void);

/*
 * @routine m_blaver 801B0028 DrawBraverSwordShine
 * WHAT IT DOES: Draws the shine that runs over the sword.
 * HOW: A sprite at a fixed point of the weapon, four times as large as life. Ends after its last picture.
 * Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
 */
void DrawBraverSwordShine(void)
{
    s32 flag;
    BraverTask *task;
    u16 picture;

    task = &BRAVER_TASKS[current_effect_task];
    picture = task->frame >> 8;
    braver_shine_request.frame = picture;
    if (picture >= braver_shine_pictures) {
        task->state = -1;
        return;
    }
    SetRotMatrix(&actor_weapons[task->attacker].matrix);
    SetTransMatrix(&actor_weapons[task->attacker].matrix);
    RotTrans(&braver_shine_point, (VECTOR *)braver_shine_matrix.t, &flag);
    SetRotMatrix(&braver_shine_matrix);
    SetTransMatrix(&braver_shine_matrix);
    braver_next_packet = DrawEffectSpriteFrame((SpriteFrameRequest *)&braver_shine_request, battle_frame->depths, 12, braver_next_packet);
    if (!battle_paused) {
        task->frame += 0x100;
    }
}

/*
 * @routine m_blaver 801B014C DrawBraverSwordTrail
 * WHAT IT DOES: Draws the trail of the sword.
 * HOW: Each frame it keeps where hilt and tip of the weapon are, in a ring of 16 pairs, and draws a textured face between this pair and the one
 *      before. Ends at 20.
 * Entry: nothing; the running task holds the attacker. Exit: the packet pointer moves on.
 */
void DrawBraverSwordTrail(void)
{
    MATRIX sword;
    VECTOR tip;
    s32 flag;
    s32 cue;
    BraverTask *task;
    POLY_FT4 *packet;
    s32 now;
    s32 before;
    s32 depth;

    task = &BRAVER_TASKS[current_effect_task];
    MakeMatrixRelative(&battle_camera_matrix, &actor_weapons[task->attacker].matrix, &sword);
    SetRotMatrix(&sword);
    SetTransMatrix(&sword);
    braver_trail_edges[braver_trail_index].hilt.vx = sword.t[0];
    braver_trail_edges[braver_trail_index].hilt.vy = sword.t[1];
    braver_trail_edges[braver_trail_index].hilt.vz = sword.t[2];
    RotTrans(&braver_sword_tip, &tip, &flag);
    braver_trail_edges[braver_trail_index].tip.vx = tip.vx;
    braver_trail_edges[braver_trail_index].tip.vy = tip.vy;
    braver_trail_edges[braver_trail_index].tip.vz = tip.vz;
    if (task->frame < TRAIL_FRAMES) {
        if (task->frame > 0) {
            now = braver_trail_index & TRAIL_EDGES - 1;
            before = braver_trail_index - 1 & TRAIL_EDGES - 1;
            packet = braver_next_packet;
            SetRotMatrix(&battle_camera_matrix);
            SetTransMatrix(&battle_camera_matrix);
            depth = RotAverage4(&braver_trail_edges[now].hilt, &braver_trail_edges[now].tip, &braver_trail_edges[before].hilt, &braver_trail_edges[before].tip,
                (u32 *)&packet->x0, (u32 *)&packet->x1, (u32 *)&packet->x2, (u32 *)&packet->x3, &cue, &flag);
            if (!(flag & TOO_FAR_OUT)) {
                packet->tag = 0x9000000;
                setColour0(packet, 0x2E808080);
                setUV0(packet, 0x5080);
                setUV1(packet, 0x50C0);
                setUV2(packet, 0x0080);
                setUV3(packet, 0x00C0);
                packet->clut = 0x7888;
                packet->tpage = 0x2D;
                AddPrim(&battle_frame->depths[depth >> 2], packet);
                braver_next_packet = packet + 1;
            }
        }
    } else {
        task->state = -1;
    }
    if (!battle_paused) {
        braver_trail_index = braver_trail_index + 1 & TRAIL_EDGES - 1;
        task->frame++;
    }
}

/*
 * @routine m_blaver 801B03F4 DrawBraverImpact
 * WHAT IT DOES: Draws the impact of the sword on the target.
 * HOW: A sprite that stands before the target's body. Ends after its last picture.
 * Entry: nothing; the running task holds the place and how far it stands before it. Exit: the packet pointer moves on.
 */
void DrawBraverImpact(void)
{
    BraverTask *task;
    s32 picture;

    task = &BRAVER_TASKS[current_effect_task];
    picture = task->frame >> 8;
    if (picture < braver_impact_animation.frames) {
        braver_impact_request.frame = picture;
    } else {
        task->state = -1;
        return;
    }
    PlaceScaledBillboard(&task->place, 0x1000, task->distance);
    braver_next_packet = DrawEffectSpriteFrame(&braver_impact_request, battle_frame->depths, 12, braver_next_packet);
    if (!battle_paused) {
        task->frame += 0x100;
    }
}

/*
 * @routine m_blaver 801B04C0 RunBraver
 * WHAT IT DOES: Runs the limit break at one target.
 * HOW: Frame 10 starts the shine, 17 the trail. At 26 the sword hits: impact, sound, the battle is told, and the screen goes white for one frame.
 * Entry: nothing; the running task holds target and attacker. Exit: nothing.
 */
void RunBraver(void)
{
    BraverTask *task;
    BraverTask *piece;

    task = &BRAVER_TASKS[current_effect_task];
    if (!battle_paused) {
        if (task->frame == SHINE_FRAME) {
            piece = &BRAVER_TASKS[StartEffectTask(DrawBraverSwordShine)];
            piece->attacker = task->attacker;
        }
        if (task->frame == TRAIL_FRAME) {
            piece = &BRAVER_TASKS[StartEffectTask(DrawBraverSwordTrail)];
            piece->attacker = task->attacker;
        }
        if (task->frame == HIT_FRAME) {
            piece = &BRAVER_TASKS[StartEffectTask(DrawBraverImpact)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->distance = -battleModels[task->target].bodyRadius;
            PlayEffectSound(32, GetSoundPan(&piece->place), 27);
            ShowTargetHit(task->target);
            FadeScreenToWhite(1);
        }
        if (task->frame == HIT_FRAME + 1) {
            FadeScreenFromWhite(1);
        }
        if (task->frame == HIT_FRAME + 1) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_blaver 801B067C StartBraverOnTarget
 * WHAT IT DOES: Starts the limit break at one target.
 * HOW: The task gets the numbers of both actors.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartBraverOnTarget(s32 target, s32 attacker)
{
    BraverTask *task;

    task = &BRAVER_TASKS[StartEffectTask(RunBraver)];
    task->target = target;
    task->attacker = attacker;
}

/*
 * @routine m_blaver 801B0730 StartBraver
 * WHAT IT DOES: Starts the limit break.
 * HOW: Loads the textures, starts the task that gives out the packet buffers, and has the battle start it at every target.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartBraver(s32 targets, s32 attacker)
{
    EffectTexturesLoad(braver_textures, 0, 0, 0);
    StartEffectTask(BraverPacketBufferTask);
    ForEachTarget(targets, attacker, 0, StartBraverOnTarget);
}
