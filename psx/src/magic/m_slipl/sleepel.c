/* The spell Sleepel: a sign turns out from the target and rises, with sparkles around it. */
#include "../m_heatbu/special_effects.h"

#define WIDEST_CIRCLE 1900
#define RISE_FRAME 38                   /* the hit, and the sign begins to go away */
#define LAST_FRAME 55

/* The task of the sign, of the shower of sparkles and of one sparkle. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    s16 turn;                   /* 0C: of the sign round itself */
    s16 angle;                  /* 0E: of the sign on its circle */
    s16 radius;                 /* 10: of that circle; for the shower how far to a side the sparkles go */
    s16 shrink;                 /* 12: what the circle loses in a frame; for the shower twice its radius, for a sparkle its width */
    s16 rise;                   /* 14: of the sign in a frame; for the others the size of a sparkle */
    s16 size;                   /* 16 */
    s16 growth;                 /* 18 */
    s16 target;                 /* 1A */
    u8 unk1C[4];                /* 1C */
} SleepelTask;

#define SLEEPEL_TASK(number) ((SleepelTask *)&effect_tasks[number])

extern u8 sleepel_textures[];
extern s32 sleepel_sign_model[];
extern SpriteRectRequest sleepel_sparkle_request;
extern MATRIX sleepel_sparkle_matrix;
extern void *sleepel_packet_pointer;
extern MovingEffectTask *sleepel_packet_task;

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);

extern void SleepelPacketBufferTask(void);

/*
 * @routine m_slipl 801B0074 DrawSleepelSign
 * WHAT IT DOES: Draws the sign of Sleepel and moves it.
 * HOW: It goes round the target on a circle that gets narrower while the sign turns, rises and grows. In the first six frames it comes out of the
 *      dark. In frame 38 the target is hit; from then on the sign rises twice as fast, grows faster and fades away. While the battle is paused it is
 *      drawn but does not move.
 * Entry: nothing; the running task is the sign. Exit: the packet pointer moves on.
 */
void DrawSleepelSign(void)
{
    SVECTOR turn;
    SVECTOR circleTurn;
    SVECTOR arm;
    MATRIX world;
    MATRIX view;
    VECTOR scale;
    SleepelTask *sign;
    ModelDrawRequest *request;

    sign = SLEEPEL_TASK(current_effect_task);
    request = (ModelDrawRequest *)0x1F800000;
    turn.vx = 0x800;
    turn.vy = sign->turn + 0x400;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    circleTurn.vx = 0;
    circleTurn.vy = sign->angle;
    circleTurn.vz = 0;
    RotMatrixYXZ(&circleTurn, &view);
    arm.vx = sign->radius;
    arm.vy = 0;
    arm.vz = 0;
    ApplyMatrix(&view, &arm, (VECTOR *)world.t);
    world.t[0] += sign->place.vx;
    world.t[1] += sign->place.vy;
    world.t[2] += sign->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &view);
    scale.vx = scale.vy = scale.vz = sign->size;
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    request->model = sleepel_sign_model;
    request->flags = DRAW_HALF_CLEAR;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 32;
    request->palette = 0;
    if (sign->frame < 6) {
        request->fade -= (6 - sign->frame) * 21;
    } else if (sign->frame >= RISE_FRAME) {
        request->fade -= (sign->frame - RISE_FRAME) * 7;
    }
    sleepel_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, sleepel_packet_pointer);
    if (sign->frame >= LAST_FRAME) {
        sign->state = -1;
    }
    if (!battle_paused) {
        if (sign->frame == RISE_FRAME) {
            ShowTargetHit(sign->target);
        }
        sign->turn -= 256;
        if (sign->frame >= 32) {
            sign->turn += (sign->frame - 32) * 11;
        }
        sign->angle -= 256;
        sign->radius -= sign->shrink;
        if (sign->radius <= 0) {
            sign->radius = 0;
        }
        sign->place.vy -= sign->rise;
        if (sign->frame >= RISE_FRAME) {
            sign->place.vy -= sign->rise;
        }
        sign->size += sign->growth;
        if (sign->frame >= RISE_FRAME) {
            sign->size += sign->growth >> 1;
        }
        sign->frame++;
    }
}

/*
 * @routine m_slipl 801B035C DrawSleepelSparkle
 * WHAT IT DOES: Draws one sparkle of Sleepel.
 * HOW: Its seven pictures lie side by side in the texture. It faces the camera and is drawn a little nearer than its place, the more the larger it
 *      is.
 * Entry: nothing; the running task is the sparkle. Exit: the packet pointer moves on.
 */
void DrawSleepelSparkle(void)
{
    SleepelTask *sparkle;

    sparkle = SLEEPEL_TASK(current_effect_task);
    sleepel_sparkle_request.u = sparkle->frame * 32;
    sleepel_sparkle_matrix.m[0][0] = sparkle->shrink;
    sleepel_sparkle_matrix.m[1][1] = sparkle->rise;
    PlaceBillboard(&sparkle->place, -(sparkle->shrink >> 4), &sleepel_sparkle_matrix);
    SetRotMatrix(&sleepel_sparkle_matrix);
    SetTransMatrix(&sleepel_sparkle_matrix);
    sleepel_packet_pointer = DrawEffectSprite(&sleepel_sparkle_request, battle_frame->depths, 12, sleepel_packet_pointer);
    if (!battle_paused) {
        sparkle->frame++;
        if (sparkle->frame >= 7) {
            sparkle->state = -1;
        }
    }
}

/*
 * @routine m_slipl 801B0460 RunSleepelSparkles
 * WHAT IT DOES: Throws the sparkles of Sleepel around the target.
 * HOW: Two in each frame from the ninth on, at any place inside a box as wide as the target's body. It ends after frame 31.
 * Entry: nothing; the running task is the shower. Exit: new sparkle tasks.
 */
void RunSleepelSparkles(void)
{
    SleepelTask *shower;
    SleepelTask *sparkle;
    s32 i;

    if (!battle_paused) {
        shower = SLEEPEL_TASK(current_effect_task);
        if (shower->frame > 8) {
            for (i = 0; i < 2; i++) {
                sparkle = SLEEPEL_TASK(StartEffectTask(DrawSleepelSparkle));
                sparkle->place.vx = shower->place.vx + rand() % shower->shrink - shower->radius;
                sparkle->place.vy = shower->place.vy + rand() % shower->shrink - shower->radius;
                sparkle->place.vz = shower->place.vz + rand() % shower->shrink - shower->radius;
                sparkle->shrink = sparkle->rise = shower->rise;
            }
        }
        if (shower->frame > 30) {
            shower->state = -1;
        }
        shower->frame++;
    }
}

/*
 * @routine m_slipl 801B0614 StartSleepelOnTarget
 * WHAT IT DOES: Starts Sleepel on one target: the sign and the shower of sparkles.
 * HOW: The sign starts at half the height of the target's middle, on a circle twice as wide as its body but at most 1900. The circle is to be gone
 *      when the hit comes. How fast the sign rises follows from its height, 22 at least. The size of the sparkles comes from the target's shadow.
 * Entry: the target's number. Exit: two new tasks.
 */
void StartSleepelOnTarget(s32 target)
{
    SleepelTask *sign;
    SleepelTask *shower;
    SVECTOR unused;             /* never used; the original keeps room for it */
    s32 value;

    sign = SLEEPEL_TASK(StartEffectTask(DrawSleepelSign));
    GetActorBonePosition(target, battleModels[target].centerPart, &sign->place);
    sign->place.vy -= sign->place.vy >> 1;
    sign->turn = sign->angle = 0;
    sign->radius = battleModels[target].bodyRadius << 1;
    if (sign->radius > WIDEST_CIRCLE) {
        sign->radius = WIDEST_CIRCLE;
    }
    value = sign->radius / RISE_FRAME;
    sign->shrink = value <= 0 ? 1 : value;
    value = -(sign->place.vy * 3 / LAST_FRAME);
    sign->rise = value < 22 ? 22 : value;
    sign->size = 0x400;
    value = 188;
    sign->growth = value < 32 ? 32 : value;
    sign->target = target;
    shower = SLEEPEL_TASK(StartEffectTask(RunSleepelSparkles));
    shower->place = sign->place;
    shower->radius = battleModels[target].bodyRadius;
    shower->shrink = shower->radius * 2;
    shower->rise = battleModels[target].shadowScaleX + battleModels[target].shadowScaleZ;
    shower->rise = shower->rise < 0x1000 ? 0x1000 : shower->rise;
}

/*
 * @routine m_slipl 801B0824 StartSleepelTasks
 * WHAT IT DOES: Starts Sleepel on all its targets.
 * HOW: Starts the task of the packet buffers, loads the textures, has the battle start the spell on one target after the other and plays the sound
 *      from the side where they stand.
 * Entry: the targets as bits, the attacker. Exit: the tasks run.
 */
void StartSleepelTasks(s32 targets, s32 attacker)
{
    sleepel_packet_task = &effect_tasks[StartEffectTask(SleepelPacketBufferTask)];
    EffectTexturesLoad(sleepel_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 1, StartSleepelOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 73);
}
