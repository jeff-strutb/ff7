/* The same code as magic/m_club1/playing_card.c, with the addresses of m_dia2 (tools/clone.py). */
#define battleModels actorsAsInEffectHeader
#define PlayEffectSound effectSoundWithThreeSounds
#include "ff7.h"
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that a value of the effect's own */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 valueC;                 /* 14 */
    s16 stepC;                  /* 16 */
    s16 valueD;                 /* 18: often a size */
    s16 stepD;                  /* 1A */
    s16 target;                 /* 1C */
    s16 otherActor;             /* 1E */
} MovingEffectTask;
typedef struct {
    s32 *model;                 /* 00 */
    s32 flags;                  /* 04 */
    s16 textureScroll;          /* 08 */
    s16 fade;                   /* 0A: how far the model goes to the far colour, 0x1000 is all */
    u16 texturePage;            /* 0C */
    u16 palette;                /* 0E */
} ModelDrawRequest;
typedef struct {
    u8 screen[0x70];            /* 0000: drawing and display settings */
    u32 depths[0x1000];         /* 0070 */
    u8 layers[0x14];           /* 4070 */
    u32 behind;                 /* 4084: drawn before all else */
} BattleFrame;
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[0xC];
    s16 transparency;           /* 014: 0 solid, 0x1000 invisible */
    u8 unk016[0x12];
    u8 red, green, blue;        /* 028 */
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031: body parts an effect may hang on */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 unk035[0x133];
    s16 x, y, z;                /* 168 */
    u8 unk16E[0xA2E];
} ActorState;
extern s16 current_effect_task;
extern BattleFrame *battle_frame;
extern ActorState battleModels[];
extern MovingEffectTask effect_tasks[];
extern volatile u8 battle_paused;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *RotMatrix(SVECTOR *turn, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *scale);
extern MATRIX *CompMatrix(MATRIX *a, MATRIX *b, MATRIX *result);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *result);
extern s32 StartEffectTask(void (*task)(void));
extern void *DrawEffectModel(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern MATRIX *MulMatrix2(MATRIX *a, MATRIX *b);
extern MATRIX battle_camera_matrix;
extern void PlayEffectSound(s32 kind, s32 pan, ...);
#undef battleModels
#undef PlayEffectSound
typedef struct {
    u8 unk000[6];
    s16 scale;                  /* 006: 0x1000 is 1 */
    u8 unk008[8];
    s16 partCount;              /* 010 */
    s16 bodyRadius;             /* 012: from the middle to the edge of the body */
    u8 unk014[0x17];
    u8 centerPart;              /* 02B */
    u8 unk02C[5];
    u8 attachPart6;             /* 031 */
    u8 unk032;
    u8 attachPart8;             /* 033 */
    u8 attachPart9;             /* 034 */
    u8 attachPart10;            /* 035 */
    u8 attachPart11;            /* 036 */
    u8 attachPart12;            /* 037 */
    u8 unk038[0x12A];
    s16 turnY;                  /* 162 */
    u8 unk164[4];
    SVECTOR place;              /* 168 */
    u8 unk170[0xA2C];
} ActorFigure;
extern ActorFigure battleModels[];
extern s32 StartDrawTask(void (*task)(void));
#define FAST_RAM 0x1F800000
extern s32 diamond_silence_card_model[];
extern VECTOR diamond_silence_swing_axis;
extern void *diamond_silence_packet_pointer;
extern SVECTOR diamond_silence_card_place;
extern void BuildAxisAngleMatrix(s32 angle, MATRIX *m, VECTOR *axis);
extern s32 rsin(s32 angle);
#define TURN_STEP 170                   /* of the card in front of the camera */
#define DRAW_HALF_CLEAR 0x08
extern s32 GetSoundPan(SVECTOR *place);
#define CARD_HIT_FRAME 10               /* of the thrown card */
extern s32 diamond_silence_target;
extern void StartHitMark(s32 unit, s32 mark);
extern SVECTOR camera_eye;
extern s32 SquareRoot0(s32 n);
extern s32 VectorNormal(VECTOR *v, VECTOR *unit);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *result);
extern void GetActorBonePosition(s32 actor, s32 part, SVECTOR *place);
#define DRAW_CARD_FRAME 2
#define SHOW_CARD_FRAME 24
#define THROW_CARD_FRAME 72
#define CARD_LANDS_FRAME 90
extern VECTOR diamond_silence_forward_axis;
extern s32 diamond_silence_attacker;
extern s32 AngleBetweenVectors(VECTOR *from, VECTOR *to, VECTOR *axis);
void DrawDiamondSilenceDrawnCard(void);
void DrawDiamondSilenceScreenCard(void);
void DrawDiamondSilenceFlyingCard(void);
extern VECTOR diamond_silence_turned_forward;
extern VECTOR diamond_silence_turned_swing;

/*
 * @routine m_dia2 801B048C DrawDiamondSilenceDrawnCard
 * WHAT IT DOES: Draws the card that swings up beside the attacker and flies off.
 * HOW: The card swings about an axis at the attacker's side by a quarter turn in eight frames. Then it goes up, faster by a sixth each frame,
 *      and ends in frame 18.
 * Entry: nothing; the running task has the axis' place, how far the card is from it in place.pad, the speed in step.vy and the size in valueD. Exit:
 *        the packet pointer moves on.
 */
void DrawDiamondSilenceDrawnCard(void)
{
    SVECTOR half;
    SVECTOR facing;
    SVECTOR arm;
    MATRIX world;
    MATRIX swing;
    VECTOR scale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (task->frame <= 8) {
        angle = task->frame * 128;
    } else {
        angle = 0x400;
    }
    facing.vx = 0;
    facing.vy = diamond_silence_card_place.pad;
    facing.vz = 0;
    RotMatrix(&facing, &world);
    BuildAxisAngleMatrix(-angle, &swing, &diamond_silence_swing_axis);
    MulMatrix2(&world, &swing);
    arm.vx = 0;
    arm.vy = task->place.pad;
    arm.vz = 0;
    ApplyMatrixSV(&swing, &arm, &arm);
    half.vx = 0;
    half.vy = 0;
    half.vz = 0x800;
    RotMatrix(&half, &world);
    MulMatrix2(&swing, &world);
    world.t[0] = task->place.vx + arm.vx;
    world.t[1] = task->place.vy + arm.vy;
    world.t[2] = task->place.vz + arm.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = diamond_silence_card_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    diamond_silence_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, diamond_silence_packet_pointer);
    if (task->frame >= 18) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame >= 8) {
            task->place.vy += task->step.vy;
            task->step.vy += task->step.vy / 6;
        }
        task->frame++;
    }
}

/*
 * @routine m_dia2 801B06E0 DrawDiamondSilenceScreenCard
 * WHAT IT DOES: Draws the card in front of the camera.
 * HOW: It hangs at a distance of 896 from the camera. It comes down for eight frames, floats up and down, turns about itself for twelve frames in
 *      the middle of that, and falls out of the picture from frame 40 on. It ends in frame 48.
 * Entry: nothing; the running task has the height, the speed in step.vy and the turn in valueC. Exit: the packet pointer moves on.
 */
void DrawDiamondSilenceScreenCard(void)
{
    SVECTOR upright;
    SVECTOR turn;
    SVECTOR unused;             /* the original keeps room for this and unusedScale */
    MATRIX screen;
    MATRIX turned;
    VECTOR unusedScale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    upright.vx = 0x400;
    upright.vy = 0;
    upright.vz = 0;
    RotMatrix(&upright, &screen);
    screen.t[0] = 0;
    screen.t[1] = task->place.vy - 40;
    screen.t[2] = 896;
    turn.vx = 0;
    turn.vy = task->valueC;
    turn.vz = 0;
    RotMatrix(&turn, &turned);
    MulMatrix2(&turned, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = diamond_silence_card_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    diamond_silence_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, diamond_silence_packet_pointer);
    if (task->frame >= 48) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame < 8) {
            task->place.vy += task->step.vy;
            task->step.vy -= task->step.vy >> 5;
            if (task->step.vy < 2) {
                task->step.vy = 1;
            }
        } else if (task->frame < 40) {
            angle = (task->frame - 8) * 128;
            task->place.vy = rsin(angle) * 24 >> 12;
            if (task->frame >= 22 && task->frame < 34) {
                task->valueC -= TURN_STEP;
            }
        } else {
            task->place.vy += task->step.vy;
            task->step.vy += task->step.vy >> 2;
        }
        task->frame++;
    }
}

/*
 * @routine m_dia2 801B08F8 DrawDiamondSilenceFlyingCard
 * WHAT IT DOES: Draws the card that is thrown at the target.
 * HOW: It flies on, faster by a sixteenth each frame. Frame 10 makes the mark on the target, one for each side of the screen, and its sound. From
 *      frame 12 on the card fades; it ends in frame 20.
 * Entry: nothing; the running task has place and step, the turn in valueC and the size in valueD. Exit: the packet pointer moves on.
 */
void DrawDiamondSilenceFlyingCard(void)
{
    SVECTOR turn;
    SVECTOR unused[2];          /* the original keeps room for these and unusedMatrix */
    MATRIX world;
    MATRIX unusedMatrix;
    VECTOR scale;
    MovingEffectTask *task;
    ModelDrawRequest *request;
    s32 pan;

    task = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = task->valueC;
    turn.vz = 0x800;
    RotMatrix(&turn, &world);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    scale.vx = scale.vy = scale.vz = task->valueD;
    ScaleMatrix(&world, &scale);
    CompMatrix(&battle_camera_matrix, &world, &world);
    SetRotMatrix(&world);
    SetTransMatrix(&world);
    request = (ModelDrawRequest *)FAST_RAM;
    request->model = diamond_silence_card_model;
    request->flags = 0;
    request->textureScroll = 0;
    request->fade = 128;
    request->texturePage = 0x20;
    request->palette = 0;
    if (task->frame >= 12) {
        request->flags = DRAW_HALF_CLEAR;
        request->fade = 128 - (task->frame - 12) * 16;
    }
    diamond_silence_packet_pointer = DrawEffectModel(request, battle_frame->depths, 12, diamond_silence_packet_pointer);
    if (task->frame >= 20) {
        task->state = -1;
    }
    if (!battle_paused) {
        if (task->frame == CARD_HIT_FRAME) {
            pan = GetSoundPan(&task->place);
            if (pan > 64) {
                StartHitMark(diamond_silence_target, 280);
            } else {
                StartHitMark(diamond_silence_target, 24);
            }
            PlayEffectSound(32, pan, 472);
        }
        task->place.vx += task->step.vx;
        task->place.vz += task->step.vz;
        task->step.vx += task->step.vx >> 4;
        task->step.vz += task->step.vz >> 4;
        task->frame++;
    }
}

/*
 * @routine m_dia2 801B0B30 RunDiamondSilenceCard
 * WHAT IT DOES: Runs the card from its first sight to the throw.
 * HOW: Frame 2 draws it beside the attacker, frame 24 shows it in front of the camera. Frame 72 throws it from the camera's place, at the height of
 *      the target, so that it needs twelve frames at its first speed; it is turned the way it flies. The task ends in frame 90.
 * Entry: nothing; the running task counts the frames. Exit: the tasks it starts.
 */
void RunDiamondSilenceCard(void)
{
    SVECTOR unused;             /* the original keeps room for it */
    MATRIX turned;
    VECTOR way;
    VECTOR axis;
    MovingEffectTask *task;
    MovingEffectTask *card;
    s32 distance;
    s32 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == DRAW_CARD_FRAME) {
            card = &effect_tasks[StartEffectTask(DrawDiamondSilenceDrawnCard)];
            card->place = diamond_silence_card_place;
            distance = battleModels[diamond_silence_attacker].place.vy - diamond_silence_card_place.vy;
            if (distance < 0) {
                distance = -distance;
            }
            card->place.pad = distance;
            card->step.vy = -300;
            card->valueD = 0x2000;
            PlayEffectSound(32, GetSoundPan(&diamond_silence_card_place), 469);
        }
        if (task->frame == SHOW_CARD_FRAME) {
            card = &effect_tasks[StartEffectTask(DrawDiamondSilenceScreenCard)];
            card->place.vy = -266;
            card->step.vy = 33;
            card->valueC = 0;
            PlayEffectSound(32, 64, 470);
        }
        if (task->frame == THROW_CARD_FRAME) {
            GetActorBonePosition(diamond_silence_target, battleModels[diamond_silence_target].centerPart, &task->place);
            way.vx = task->place.vx - camera_eye.vx;
            way.vy = 0;
            way.vz = task->place.vz - camera_eye.vz;
            distance = VectorNormal(&way, &way);
            distance = SquareRoot0(distance) / 12;
            angle = AngleBetweenVectors(&diamond_silence_forward_axis, &way, &axis);
            BuildAxisAngleMatrix(angle, &turned, &axis);
            ApplyMatrixLV(&turned, &diamond_silence_forward_axis, &way);
            if (axis.vy < 0) {
                angle = -angle;
            }
            card = &effect_tasks[StartEffectTask(DrawDiamondSilenceFlyingCard)];
            card->place.vx = camera_eye.vx;
            card->place.vy = task->place.vy;
            card->place.vz = camera_eye.vz;
            card->step.vx = distance * way.vx >> 12;
            card->step.vy = 0;
            card->step.vz = distance * way.vz >> 12;
            card->valueC = angle;
            card->valueD = 0x2666;
            PlayEffectSound(32, GetSoundPan(&task->place), 471);
        }
        if (task->frame >= CARD_LANDS_FRAME) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_dia2 801B0E9C NoteDiamondSilencePlaces
 * WHAT IT DOES: Notes where the attacker holds the card and which way the attacker looks.
 * HOW: The place is 224 above a part of the attacker; the attacker's turn goes into its fourth word. Two axes are turned with the attacker.
 * Entry: nothing. Exit: the place of the card and the two turned axes, which nothing in this program reads.
 */
void NoteDiamondSilencePlaces(void)
{
    SVECTOR facing;
    MATRIX turned;

    GetActorBonePosition(diamond_silence_attacker, battleModels[diamond_silence_attacker].attachPart10, &diamond_silence_card_place);
    diamond_silence_card_place.vy -= 224;
    diamond_silence_card_place.pad = battleModels[diamond_silence_attacker].turnY;
    facing.vx = 0;
    facing.vy = diamond_silence_card_place.pad;
    facing.vz = 0;
    RotMatrix(&facing, &turned);
    ApplyMatrixLV(&turned, &diamond_silence_forward_axis, &diamond_silence_turned_forward);
    ApplyMatrixLV(&turned, &diamond_silence_swing_axis, &diamond_silence_turned_swing);
}
