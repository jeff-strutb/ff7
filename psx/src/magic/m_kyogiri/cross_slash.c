/* The limit break Cross-slash: three strokes that stay standing over the target until they burst. */

/* The header gives the sound routine five parameters, but it is called with three here. */
#define PlayEffectSound soundAsInEffectHeader
#include "../effect_more.h"
#undef PlayEffectSound

#define SLASH_END 37                    /* the frame in which the target is hit and the strokes burst */

/* A running part of the slash. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task; before that the frame the stroke started in */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 unk06;                  /* 06 */
    SVECTOR place;              /* 08 */
    SpriteAnimation *animation; /* 10 */
    s16 nearer;                 /* 14 */
    u8 unk16[10];               /* 16 */
} SlashTask;

#define RUNNING_SLASH_TASK ((SlashTask *)&effect_tasks[current_effect_task])
#define START_SLASH_TASK(run) ((SlashTask *)&effect_tasks[StartEffectTask(run)])

extern u8 cross_slash_data[];
extern u8 cross_slash_textures[];
extern SpriteAnimation cross_slash_stroke_a;
extern SpriteAnimation cross_slash_stroke_b;
extern SpriteAnimation cross_slash_stroke_c;
extern void *cross_slash_packet_pointer;

extern void PlayEffectSound(s32 kind, s32 pan, s32 sound);
extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);
extern void ForEachTarget(s32 targets, s32 action, s32 pause, void (*start)());
extern void CrossSlashPacketBufferTask(void);

/*
 * @routine m_kyogiri 801B0000 DrawCrossSlashEcho
 * WHAT IT DOES: Shows one echo of a stroke as it bursts.
 * HOW: The later it was started, the larger it is and the further it is turned. It fades over eight frames.
 * Entry: nothing. Exit: the effect's packet pointer moves on; the task ends itself.
 */
void DrawCrossSlashEcho(void)
{
    TintedSpriteRequest sprite;
    VECTOR scale;
    MATRIX matrix;
    SVECTOR turn;
    SlashTask *task;

    task = RUNNING_SLASH_TASK;
    sprite.animation = task->animation;
    sprite.frame = 0;
    sprite.colour.r = sprite.colour.g = sprite.colour.b = task->frame * -128 / 8 + 128;
    sprite.colour.cd = 0x2E;
    scale.vx = scale.vy = scale.vz = task->state * 0x6FFF / 8 + 0x1000;
    turn.vx = turn.vy = 0;
    turn.vz = task->state * 0x100;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    PlaceBillboard(&task->place, task->nearer, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    cross_slash_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sprite, battle_frame->depths, 12, cross_slash_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 8) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_kyogiri 801B0168 DrawCrossSlashStroke
 * WHAT IT DOES: Shows one stroke of the slash.
 * HOW: It gets brighter and smaller for four frames, stands until the slash's 37th frame and then leaves an echo in each of
 *      eight frames.
 * Entry: nothing. Exit: the effect's packet pointer moves on; the task ends itself.
 */
void DrawCrossSlashStroke(void)
{
    TintedSpriteRequest sprite;
    VECTOR scale;
    MATRIX matrix;
    SVECTOR turn;
    SlashTask *task;
    SlashTask *echo;
    s32 size;
    s32 frame;

    task = RUNNING_SLASH_TASK;
    sprite.animation = task->animation;
    sprite.frame = 0;
    if (task->frame < 4) {
        sprite.colour.r = sprite.colour.g = sprite.colour.b = task->frame * 128 / 4;
        sprite.colour.cd = 0x2E;
        size = task->frame * -0x3000 / 4 + 0x4000;
        PlaceScaledBillboard(&task->place, size, task->nearer);
        cross_slash_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sprite, battle_frame->depths, 12, cross_slash_packet_pointer);
    } else {
        frame = task->frame + task->state;
        if (frame < SLASH_END) {
            sprite.colour.r = sprite.colour.g = sprite.colour.b = 128;
            sprite.colour.cd = 0x2E;
            size = 0x1000;
            PlaceScaledBillboard(&task->place, size, task->nearer);
            cross_slash_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&sprite, battle_frame->depths, 12, cross_slash_packet_pointer);
        } else {
            frame -= SLASH_END;
            if (frame < 8) {
                if (!battle_paused) {
                    echo = START_SLASH_TASK(DrawCrossSlashEcho);
                    echo->frame = frame * 3 / 4;
                    echo->place = task->place;
                    echo->animation = task->animation;
                    echo->state = frame;
                    echo->nearer = task->nearer;
                }
            } else {
                task->state = -1;
                return;
            }
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kyogiri 801B0348 RunCrossSlash
 * WHAT IT DOES: Runs the slash on one target: the three strokes with their sounds, then the hit.
 * HOW: Counts frames from 0. The strokes start in frames 5, 15 and 26, each with its own picture, and each has its
 *      sound four frames later. In frame 37 the battle is told of the hit, with a last sound. The sounds come from
 *      the side the target is on.
 * Entry: nothing. Exit: the battle shows the hit; the task ends itself.
 */
void RunCrossSlash(void)
{
    SlashTask *task;
    SlashTask *stroke;

    task = RUNNING_SLASH_TASK;
    if (battle_paused) {
        return;
    }
    if (task->frame == 5) {
        stroke = START_SLASH_TASK(DrawCrossSlashStroke);
        stroke->animation = &cross_slash_stroke_a;
        stroke->state = task->frame;
        stroke->place = task->place;
        stroke->nearer = task->nearer;
    }
    if (task->frame == 9) {
        PlayEffectSound(32, GetSoundPan(&task->place), 18);
    }
    if (task->frame == 15) {
        stroke = START_SLASH_TASK(DrawCrossSlashStroke);
        stroke->animation = &cross_slash_stroke_b;
        stroke->state = task->frame;
        stroke->place = task->place;
        stroke->nearer = task->nearer;
    }
    if (task->frame == 19) {
        PlayEffectSound(32, GetSoundPan(&task->place), 18);
    }
    if (task->frame == 26) {
        stroke = START_SLASH_TASK(DrawCrossSlashStroke);
        stroke->animation = &cross_slash_stroke_c;
        stroke->state = task->frame;
        stroke->place = task->place;
        stroke->nearer = task->nearer;
    }
    if (task->frame == 30) {
        PlayEffectSound(32, GetSoundPan(&task->place), 27);
    }
    if (task->frame == SLASH_END) {
        ShowTargetHit(task->target);
        PlayEffectSound(32, GetSoundPan(&task->place), 33);
        task->state = -1;
    }
    task->frame++;
}

/*
 * @routine m_kyogiri 801B059C StartCrossSlash
 * WHAT IT DOES: Starts the slash on one target.
 * HOW: Starts a task for the target. It takes the place of the middle part of the target's body, and is to be drawn
 *      nearer to the camera by the body's radius.
 * Entry: the target. Exit: nothing.
 */
void StartCrossSlash(s32 target)
{
    SlashTask *task;

    task = START_SLASH_TASK(RunCrossSlash);
    task->target = target;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    task->nearer = -BODY_RADIUS(target);
}

/*
 * @routine m_kyogiri 801B069C CrossSlashEntry
 * WHAT IT DOES: The way into the program: loads the textures and starts the slash on every target.
 * HOW: Sends the textures to the video memory, starts the task that changes the packet buffer, and has the slash
 *      started on each target with no pause between them.
 * Entry: the targets, the attack's action. Exit: the program's data the battle gets back.
 */
void *CrossSlashEntry(s32 targets, s32 action)
{
    EffectTexturesLoad(cross_slash_textures, 0, 0, 0);
    StartEffectTask(CrossSlashPacketBufferTask);
    ForEachTarget(targets, action, 0, StartCrossSlash);
    return cross_slash_data;
}
