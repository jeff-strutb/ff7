/* The attack Oil: a jet of oil goes from the attacker to the target, splashes and leaves a puddle. */
#include "../effect_more.h"

/* An animation whose length is read as a whole word. */
typedef struct {
    u8 unk00[4];
    s32 frames;                 /* 04 */
} SpriteSequence;

/* The kinds of splash. */
#define SPLASH_WIDE 0
#define SPLASH_NEAR 1
#define SPLASH_DARK 4

#define PUDDLE_SHAPES 8
#define FULL_JET 2800                   /* the length the jet's model has */

#define CENTER_SOUND 0

extern s16 currentDrawTask;
extern MovingEffectTask drawTasks[];

extern u8 oil_textures[];
extern TintedSpriteRequest oil_splash_request;
extern SpriteSequence *oil_splash_animations[];
extern s16 oil_puddle_fade;
extern ModelDrawRequest oil_puddle_request;
extern s32 *oil_puddle_models[PUDDLE_SHAPES];
extern void *oil_packets;

extern s32 ratan2(s32 y, s32 x);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern s32 StartDrawTask(void (*task)(void));
extern void ChangeTexturePage(u32 *order, s32 page);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)(s32 target, s32 attacker));

extern void OilPacketBufferTask(void);
extern void DrawOilJet(void);
extern void StartOilOnTarget(s32 target, s32 attacker);

/*
 * @routine m_oil 801B008C DrawOilSplash
 * WHAT IT DOES: Draws one splash of oil at the target until its animation ends.
 * HOW: A sprite that faces the camera; the kind 0 is smaller than the others. It is only drawn in front of the camera. Before that a command for
 *      the way of mixing is put behind what the order has at a quarter of its depth: the entry itself is handed on, not its address.
 * Entry: nothing; the running draw task has the place, the kind in stepD and counts the frames. Exit: the packet pointer moves on.
 */
void DrawOilSplash(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;

    task = &drawTasks[currentDrawTask];
    matrix = PlaceScaledBillboard(&task->place, task->stepD == SPLASH_WIDE ? 0x1800 : 0x2000, 0);
    oil_splash_request.frame = task->frame;
    oil_splash_request.colour.r = oil_splash_request.colour.g = oil_splash_request.colour.b = task->stepD == SPLASH_DARK ? 64 : 96;
    oil_splash_request.animation = (SpriteAnimation *)oil_splash_animations[task->stepD];
    if (matrix->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[matrix->t[2] >> 4], 0x20);
        battle_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&oil_splash_request, battle_frame->depths, 12, battle_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
        if (task->frame == oil_splash_animations[task->stepD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_oil 801B03B4 DrawOilPuddle
 * WHAT IT DOES: Draws the puddle of oil under the target for 20 frames.
 * HOW: A model with eight shapes, one after another, two and a half times as large as it is made. It gets clearer or darker by a count that goes
 *      up in the first eight frames and down in the last ones.
 * Entry: nothing; the running task has the place and counts the frames. Exit: the effect's packet pointer moves on.
 */
void DrawOilPuddle(void)
{
    MATRIX view;
    VECTOR scale;
    SVECTOR unused;
    SVECTOR turn;
    MATRIX matrix;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0x400;
    turn.vy = turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    scale.vx = scale.vy = scale.vz = 0x2800;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = task->place.vx;
    matrix.t[1] = task->place.vy;
    matrix.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    oil_puddle_request.model = oil_puddle_models[task->frame % PUDDLE_SHAPES];
    oil_puddle_request.fade = oil_puddle_fade * 12;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    oil_packets = DrawEffectModel(&oil_puddle_request, battle_frame->depths, 12, oil_packets);
    if (!battle_paused) {
        if (task->frame < 8) {
            oil_puddle_fade++;
        }
        if (task->frame > 12) {
            oil_puddle_fade--;
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_oil 801B057C RunOilEffect
 * WHAT IT DOES: The timetable of the attack on one target.
 * HOW: The jet starts at once, with its direction, its length and the turn round the upright axis worked out from the two places. The puddle and
 *      its sound come at frame 15, the battle hears of the hit at 40, and in the frames 5 to 8 three splashes start in each, two of them spread
 *      twice as wide as the third.
 * Entry: nothing; the running task has the attacker's middle as its place, the target's middle in step and the target. Exit: the tasks it starts.
 */
void RunOilEffect(void)
{
    SVECTOR unusedPlace;
    SVECTOR way;
    MATRIX unusedMatrix;
    MovingEffectTask *task;
    MovingEffectTask *made;
    s16 length;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            made = &effect_tasks[StartEffectTask(DrawOilJet)];
            made->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            way.vx = made->step.vx = task->step.vx - task->place.vx;
            way.vy = made->step.vy = task->step.vy - task->place.vy;
            way.vz = made->step.vz = task->step.vz - task->place.vz;
            length = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            made->valueD = (length << 12) / FULL_JET;
        }
        if (task->frame == 15) {
            made = &effect_tasks[StartEffectTask(DrawOilPuddle)];
            made->place.vx = task->step.vx;
            made->place.vy = 0;
            made->place.vz = task->step.vz;
            PlayBattleSoundAtActor(10, task->target, CENTER_SOUND);
        }
        if (task->frame == 40) {
            ShowTargetHit(task->target);
        }
        if (task->frame > 4 && task->frame < 9) {
            for (i = 0; i < 2; i++) {
                made = &drawTasks[StartDrawTask(DrawOilSplash)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
                made->place.vx += rand() % 1200 - 600;
                made->place.vy += rand() % 1200 - 600;
                made->place.vz += rand() % 1200 - 600;
                made->stepD = SPLASH_WIDE;
            }
            made = &drawTasks[StartDrawTask(DrawOilSplash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &made->place);
            made->place.vx += rand() % 600 - 300;
            made->place.vy += rand() % 600 - 300;
            made->place.vz += rand() % 600 - 300;
            made->stepD = SPLASH_NEAR;
        }
        task->frame++;
        if (task->frame == 50) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_oil 801B0AC4 StartOilOnTargets
 * WHAT IT DOES: Starts the attack Oil on all its targets.
 * HOW: The targets follow each other by four frames.
 * Entry: the targets as a set of bits, the attacker. Exit: nothing.
 */
void StartOilOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(OilPacketBufferTask);
    EffectTexturesLoad(oil_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartOilOnTarget);
    PlayBattleSoundAtActor(213, attacker, CENTER_SOUND);
}
