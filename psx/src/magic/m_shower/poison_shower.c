/* The poison shower: a stream of bubbles from the attacker to the target, splashes on it, and a light with drops that spring from it. */
#include "../m_jibaku2/attack_calls.h"

#define NEW_TASK(run) (&effect_tasks[StartEffectTask(run)])

/* The part of the attacker the stream comes from, counted from its centre. */
#define MOUTH 9

/* The head of an animated sprite's data, with the number of its pictures as a whole word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;

extern s32 poison_shower_bubble_frames;
extern SpriteFrameRequest poison_shower_splash_request;
extern LongAnimation *poison_shower_splash_animations[];
extern TintedSpriteRequest poison_shower_drop_request;
extern ModelDrawRequest poison_shower_light_request;
extern SVECTOR poison_shower_light_turn;
extern SpriteFrameRequest poison_shower_bubble_request;
extern SpriteFrameRequest poison_shower_second_bubble_request;
extern void *poison_shower_packets;

/*
 * @routine m_shower 801B008C DrawPoisonShowerSplash
 * WHAT IT DOES: Draws a splash on the target.
 * HOW: One of two animations, each with a size of its own, one picture for each frame. The task ends with the last picture.
 * Entry: the running task: the place, and in stepD which animation. Exit: nothing.
 */
void DrawPoisonShowerSplash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, !task->stepD ? 0x2000 : 0x3000, 0);
    poison_shower_splash_request.frame = task->frame;
    poison_shower_splash_request.animation = (SpriteAnimation *)poison_shower_splash_animations[task->stepD];
    poison_shower_packets = DrawEffectSpriteFrame(&poison_shower_splash_request, battle_frame->depths, 12, poison_shower_packets);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == poison_shower_splash_animations[task->stepD]->frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shower 801B018C DrawPoisonShowerDrop
 * WHAT IT DOES: Draws one drop that springs from the light and falls.
 * HOW: A sprite that fades from frame 22 on. The task ends after 30 frames.
 * Entry: the running task: the place, the way and the size. Exit: nothing.
 */
void DrawPoisonShowerDrop(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, task->valueD, 0);
    poison_shower_drop_request.colour.r = poison_shower_drop_request.colour.g = poison_shower_drop_request.colour.b = task->frame < 22 ? 0x80 : (30 - (u8)task->frame) * 16;
    poison_shower_packets = DrawEffectSpriteFrame((SpriteFrameRequest *)&poison_shower_drop_request, battle_frame->depths, 12, poison_shower_packets);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->step.vy += 10;
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shower 801B02B4 DrawPoisonShowerLight
 * WHAT IT DOES: Draws the light at the target and lets drops spring from it.
 * HOW: A model that always faces the viewer, grows and fades. Two drops start in each of the first 35 frames, in ways of their own.
 *      The task ends after 60 frames.
 * Entry: the running task: the place. Exit: nothing.
 */
void DrawPoisonShowerLight(void)
{
    MovingEffectTask *task;
    MovingEffectTask *drop;
    MATRIX matrix;
    MATRIX turned;
    s32 flag;
    s16 angle;
    s16 i;

    task = &effect_tasks[current_effect_task];
    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTrans(&task->place, (VECTOR *)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = task->frame * 200 + 0x800;
    RotMatrixYXZ(&poison_shower_light_turn, &turned);
    MulMatrix(&matrix, &turned);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    poison_shower_light_request.fade = task->frame * 64;
    poison_shower_packets = DrawEffectModel(&poison_shower_light_request, battle_frame->depths, 12, poison_shower_packets);
    if (!battle_paused) {
        if (task->frame < 35) {
            for (i = 0; i < 2; i++) {
                drop = NEW_TASK(DrawPoisonShowerDrop);
                drop->place.vx = task->place.vx;
                drop->place.vy = 0;
                drop->place.vz = task->place.vz;
                angle = rand() % 0x1000;
                drop->step.vx = rsin(angle) * 60 >> 12;
                drop->step.vz = rcos(angle) * 60 >> 12;
                drop->step.vy = -150 - rand() % 50;
                drop->valueD = rand() % 3 * 256 + 0x600;
            }
        }
        task->frame++;
        if (task->frame == 60) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shower 801B056C DrawPoisonShowerBubble
 * WHAT IT DOES: Draws one bubble of the stream, and a second one that goes round it.
 * HOW: The first shows the picture it was given, the second always the same one. The task ends as the first animation would, at two frames for
 *      each picture.
 * Entry: the running task: the place and the way, the angle, how far the second one is, its size, the first one's picture. Exit: nothing.
 */
void DrawPoisonShowerBubble(void)
{
    MovingEffectTask *task;
    SVECTOR place;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, 0x2000, 0);
    poison_shower_bubble_request.frame = task->stepD;
    poison_shower_packets = DrawEffectSpriteFrame(&poison_shower_bubble_request, battle_frame->depths, 12, poison_shower_packets);
    place.vx = task->place.vx + (rcos(task->valueC) * task->stepC >> 12);
    place.vy = task->place.vy + (rsin(task->valueC) * task->stepC >> 12);
    place.vz = task->place.vz;
    PlaceScaledBillboard(&place, task->valueD, 0);
    poison_shower_packets = DrawEffectSpriteFrame(&poison_shower_second_bubble_request, battle_frame->depths, 12, poison_shower_packets);
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->valueC += 256;
        task->frame++;
        if (task->frame >> 1 == poison_shower_bubble_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shower 801B06FC RunPoisonShowerStream
 * WHAT IT DOES: Sends out the bubbles of the stream, one in each of 32 frames.
 * HOW: Each flies to the target's side, a little higher or lower than the last one. The second bubble's distance swings with the frame.
 * Entry: the running task: the place, the angle to the target, the way for each frame. Exit: nothing.
 */
void RunPoisonShowerStream(void)
{
    MovingEffectTask *task;
    MovingEffectTask *bubble;
    SVECTOR turn;
    SVECTOR way;
    MATRIX matrix;
    s32 flag;
    s16 size;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        size = (rsin(task->frame * 64) * 320 >> 12) + 320;
        bubble = NEW_TASK(DrawPoisonShowerBubble);
        bubble->place.vx = task->place.vx;
        bubble->place.vy = task->place.vy;
        bubble->place.vz = task->place.vz;
        bubble->stepD = task->frame >> 1;
        bubble->valueD = size * 5;
        bubble->stepC = size;
        bubble->valueC = rand() % 0x1000;
        way.vx = 0;
        way.vy = 0;
        way.vz = task->valueD;
        turn.vx = 0;
        turn.vy = -rsin(task->frame * 136) / 16;
        turn.vz = 512;
        RotMatrixZYX(&turn, &matrix);
        RotMatrixY(task->valueC, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&way, &bubble->step, &flag);
        task->frame++;
        if (task->frame == 32) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shower 801B08A0 RunPoisonShower
 * WHAT IT DOES: Runs the poison shower from the stream to the hit.
 * HOW: A timetable. The stream starts at once and takes 24 frames to the target. Splashes come in frames 41 to 47, one on a circle and one at
 *      random, the light in frame 48, the hit in frame 90. The task ends after 100 frames.
 * Entry: the running task: in place where the stream starts, in step the target's place, the target. Exit: nothing.
 */
void RunPoisonShower(void)
{
    MovingEffectTask *task;
    MovingEffectTask *shown;
    SVECTOR unusedTurn;
    SVECTOR way;
    MATRIX unusedMatrix;
    s16 angle;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            shown = NEW_TASK(RunPoisonShowerStream);
            shown->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            shown->place.vx = task->place.vx;
            shown->place.vy = task->place.vy;
            shown->place.vz = task->place.vz;
            way.vx = task->step.vx - shown->place.vx;
            way.vz = task->step.vz - shown->place.vz;
            shown->valueD = SquareRoot0(way.vx * way.vx + way.vz * way.vz) / 24;
        }
        if (task->frame == 32) {
            PlayBattleSoundAtActor(267, task->target, 0);
        }
        if (task->frame == 48) {
            shown = NEW_TASK(DrawPoisonShowerLight);
            shown->place.vx = task->step.vx;
            shown->place.vy = task->step.vy;
            shown->place.vz = task->step.vz;
        }
        if (task->frame > 40 && task->frame < 48) {
            angle = (task->frame - 40) * 512 - 0x400;
            shown = NEW_TASK(DrawPoisonShowerSplash);
            GetActorBonePosition(task->target, actor_part_numbers[task->target].parts[0], &shown->place);
            shown->place.vx += rcos(angle) * 800 >> 12;
            shown->place.vy += rsin(angle) * 800 >> 12;
            shown->stepD = 1;
            shown = NEW_TASK(DrawPoisonShowerSplash);
            GetActorBonePosition(task->target, actor_part_numbers[task->target].parts[0], &shown->place);
            shown->place.vx += rand() % 600 - 300;
            shown->place.vy += rand() % 600 - 300;
            shown->place.vz += rand() % 600 - 300;
            shown->stepD = 0;
        }
        if (task->frame == 90) {
            ShowTargetHit(task->target);
        }
        task->frame++;
        if (task->frame == 100) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_shower 801B0C80 StartPoisonShowerOnTarget
 * WHAT IT DOES: Starts the poison shower on one target.
 * HOW: The timetable's task is given the attacker's mouth and the target's middle.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartPoisonShowerOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = NEW_TASK(RunPoisonShower);
    GetActorBonePosition(attacker, actor_part_numbers[attacker].parts[MOUTH], &task->place);
    GetActorBonePosition(target, actor_part_numbers[target].parts[0], &task->step);
    task->target = target;
    PlayBattleSoundAtActor(287, attacker, 0);
}
