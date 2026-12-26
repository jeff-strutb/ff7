/* The spray of needles, an attack of an enemy: thirty needles fly at the target and bounce off it. */
#include "../m_hado/attack_effects.h"

#define NEEDLES 30

/* A piece that flies, falls and tumbles, drawn with a sprite. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 size;                   /* 14 */
    u8 unk16[4];                /* 16 */
    s16 angle;                  /* 1A */
    s16 picture;                /* 1C: the frame of the sprite */
    u8 unk1E[2];                /* 1E */
} TumblingPieceTask;

/* What the request for a needle starts as: the needle's model, no flags, 128 as its light, texture page 0x20. */
extern const ModelDrawRequest needle_request_start;
extern u8 needle_textures_2[];
extern u8 needle_textures_1[];
extern u8 needle_textures_3[];
extern LongAnimation needle_piece_animation;
extern s32 needle_splash_frames;
extern SpriteFrameRequest needle_splash_request;
extern SVECTOR needle_piece_turn;
extern SpriteFrameRequest needle_piece_request;
extern VECTOR needle_scale;
extern void *needle_packet_pointer;

extern void RandomPointOnSphere(s32 height, s32 radius, SVECTOR *point);
extern void NeedleSprayPacketBufferTask(void);
extern void StartNeedleSprayOnTarget(s32 target, s32 attacker);

/*
 * @routine m_hari1000 801B04D8 DrawNeedleSpraySplash
 * WHAT IT DOES: Draws a splash at the target where the needles hit.
 * HOW: Plays the sprite frame by frame and ends after its last frame.
 * Entry: nothing; in the running task valueC is the size, stepC the shift towards the camera. Exit: the packet pointer moves on.
 */
void DrawNeedleSpraySplash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->valueC, task->stepC);
    needle_splash_request.frame = task->frame;
    needle_packet_pointer = DrawEffectSpriteFrame(&needle_splash_request, battle_frame->depths, 12, needle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= needle_splash_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hari1000 801B0594 SetNeedlePieceMatrix
 * WHAT IT DOES: Sets the geometry processor for a sprite that faces the camera at a place, with a size and turned in the picture's plane.
 * HOW: The place goes through the camera's matrix; the turn is that of an angle alone. A unit vector towards the place is worked out and not used.
 * Entry: the place, the size, the angle. Exit: the matrix is set.
 */
void SetNeedlePieceMatrix(SVECTOR *place, s16 size, s16 angle)
{
    MATRIX turned;
    MATRIX screen = { { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } }, { 0, 0, 0 } };
    VECTOR unit;
    s32 flag;

    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(place, (VECTOR *)screen.t, &flag);
    VectorNormal((VECTOR *)screen.t, &unit);
    screen.m[0][0] = screen.m[1][1] = screen.m[2][2] = size;
    needle_piece_turn.vz = angle;
    RotMatrixYXZ(&needle_piece_turn, &turned);
    MulMatrix(&screen, &turned);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
}

/*
 * @routine m_hari1000 801B069C DrawNeedlePiece
 * WHAT IT DOES: Moves and draws one piece that flies and tumbles. Nothing is known to start it.
 * HOW: Turns by 128 a frame and falls, faster by 32 a frame. Shows one picture of a sprite and ends after as many frames as the sprite has.
 * Entry: nothing; the running task holds the piece. Exit: the packet pointer moves on.
 */
void DrawNeedlePiece(void)
{
    TumblingPieceTask *task;

    task = (TumblingPieceTask *)&effect_tasks[current_effect_task];
    SetNeedlePieceMatrix(&task->place, task->size, task->angle);
    needle_piece_request.frame = task->picture;
    needle_packet_pointer = DrawEffectSpriteFrame(&needle_piece_request, battle_frame->depths, 12, needle_packet_pointer);
    if (!battle_paused) {
        task->angle += 128;
        task->step.vy += 32;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame >= needle_piece_animation.frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hari1000 801B07A0 DrawNeedleSprayNeedle
 * WHAT IT DOES: Moves and draws one needle.
 * HOW: Flies straight for 8 frames, then gets a random way off the target, tumbles by 128 a frame and falls, faster by 32 a frame. Of that way the
 *      parts along x and z are written over by the routine that makes the whole. Gets darker from frame 18 on and ends at 26.
 * Entry: nothing; in the running task stepD and valueD are the angles. Exit: the packet pointer moves on.
 */
void DrawNeedleSprayNeedle(void)
{
    MATRIX world;
    MATRIX screen;
    ModelDrawRequest request = needle_request_start;
    SVECTOR turn;
    s32 unused;
    MovingEffectTask *task;
    s16 angle;
    s16 speed;

    task = &effect_tasks[current_effect_task];
    turn.vx = task->stepD;
    turn.vy = task->valueD;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &world);
    ScaleMatrix(&world, &needle_scale);
    world.t[0] = task->place.vx;
    world.t[1] = task->place.vy;
    world.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &world, &screen);
    SetRotMatrix(&screen);
    SetTransMatrix(&screen);
    if (task->frame >= 18) {
        request.fade = (26 - task->frame) << 4;
        request.flags = DRAW_HALF_CLEAR;
    }
    needle_packet_pointer = DrawEffectModel(&request, battle_frame->depths, 12, needle_packet_pointer);
    if (!battle_paused) {
        if (task->frame == 8) {
            angle = rand() & 0xFFF;
            speed = rand() % 16;
            task->step.vx = rcos(angle) * speed >> 8;
            task->step.vz = rsin(angle) * speed >> 8;
            RandomPointOnSphere(-256, 50, &task->step);
            task->stepD = rand() % 0x1000;
            task->valueD = rand() % 0x1000;
        }
        if (task->frame > 8) {
            task->stepD += 128;
            task->step.vy += 32;
        }
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame == 26) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hari1000 801B0A38 RunNeedleSpray
 * WHAT IT DOES: Runs the spray of needles on one target frame by frame.
 * HOW: Frame 0 starts all 30 needles on a disc that faces the target, each one further out than the last and with a random shift along z that is
 *      smaller the further out it is. They need 8 frames. Frame 8 tells the battle of the hit. In frames 9 to 11 a splash shows at the target;
 *      its body part and its shift are read from the one target of the action, not from this one. The task ends at 40.
 * Entry: nothing; the running task has the attacker's middle as place and the target's as step. Exit: nothing.
 */
void RunNeedleSpray(void)
{
    SVECTOR turn;
    SVECTOR offset;
    SVECTOR step;
    MATRIX direction;
    s32 flag;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            turn.vy = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            turn.vx = turn.vz = 0;
            RotMatrixYXZ(&turn, &direction);
            direction.t[0] = direction.t[1] = direction.t[2] = 0;
            SetRotMatrix(&direction);
            SetTransMatrix(&direction);
            step.vx = (task->step.vx - task->place.vx) / 8;
            step.vy = (task->step.vy - task->place.vy) / 8;
            step.vz = (task->step.vz - task->place.vz) / 8;
            for (i = 0; i < NEEDLES; i++) {
                piece = &effect_tasks[StartEffectTask(DrawNeedleSprayNeedle)];
                angle = rand() & 0xFFF;
                offset.vx = rcos(angle) * i / NEEDLES * 320 >> 12;
                offset.vy = rsin(angle) * i / NEEDLES * 320 >> 12;
                offset.vz = rand() % (rcos(i * 0x400 / NEEDLES) / 6);
                offset.vz = rand() & 1 ? offset.vz : -offset.vz;
                RotTransSV(&offset, &offset, &flag);
                piece->place.vx = task->place.vx + offset.vx;
                piece->place.vy = task->place.vy + offset.vy;
                piece->place.vz = task->place.vz + offset.vz;
                piece->step.vx = step.vx;
                piece->step.vy = step.vy;
                piece->step.vz = step.vz;
                piece->valueD = turn.vy;
                piece->stepD = -1024;
            }
        }
        if (task->frame == 8) {
            ShowTargetHit(task->target);
        }
        if (task->frame > 8 && task->frame < 12) {
            piece = &effect_tasks[StartEffectTask(DrawNeedleSpraySplash)];
            GetActorBonePosition(task->target, battleModels[singleTargetActor].centerPart, &piece->place);
            piece->place.vx += rand() % 1000 - 500;
            piece->place.vy += rand() % 1000 - 500;
            piece->place.vz += rand() % 1000 - 500;
            piece->valueC = 0x3000;
            piece->stepC = -battleModels[singleTargetActor].bodyRadius;
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_hari1000 801B0FC4 StartNeedleSpray
 * WHAT IT DOES: Starts the spray of needles, for every target with a pause of 4, and plays the sound.
 * HOW: Starts the task that changes the packet buffer and loads the textures of needle, splash and piece first.
 * Entry: the mask of the targets, the attacker. Exit: nothing.
 */
void StartNeedleSpray(s32 targets, s32 attacker)
{
    StartEffectTask(NeedleSprayPacketBufferTask);
    EffectTexturesLoad(needle_textures_1, 0, 0, 0);
    EffectTexturesLoad(needle_textures_2, 0, 0, 0);
    EffectTexturesLoad(needle_textures_3, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartNeedleSprayOnTarget);
    PlayBattleSoundAtActor(99, attacker, 64);
}
