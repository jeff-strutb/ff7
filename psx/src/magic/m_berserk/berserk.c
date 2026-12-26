/* Berserk: a red light turns round the target, lightning runs over it, and smoke flies up from its feet. */
#include "../m_hado/attack_effects.h"

#define GROW_FRAMES 0                   /* the aura has its full size at once */
#define SMOKE_FRAMES 8

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 action;                 /* 06 */
    SVECTOR place;              /* 08 */
    SVECTOR step;               /* 10 */
    s16 nearer;                 /* 18: how much nearer it is drawn, as a negative number */
    s16 unk1A[3];               /* 1A */
} BerserkTask;

#define BERSERK_TASK(number) ((BerserkTask *)&effect_tasks[number])

typedef struct { u8 bytes[0xF000]; } PacketBuffer;

extern u8 berserk_textures[];
extern LongAnimation berserk_lightning_animation;
extern LongAnimation berserk_smoke_animation;
extern ModelDrawRequest berserk_aura_request;
extern SVECTOR berserk_aura_turn;
extern PacketBuffer berserk_packet_buffers[];
extern void *berserk_packet_pointer;

extern s32 CountTargets(s32 targets);

/*
 * @routine m_berserk 801B0038 RunBerserkAura
 * WHAT IT DOES: Draws the light that turns round the target.
 * HOW: Four pictures in the texture follow one another. The light turns by 80 in a frame, gets darker from frame 12 on and ends after frame 22. While
 *      the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void RunBerserkAura(void)
{
    MATRIX matrix;
    VECTOR scale;
    s32 spare[12];              /* never used; the original keeps room for it */
    BerserkTask *aura;
    s32 picture;

    aura = BERSERK_TASK(current_effect_task);
    picture = aura->frame & 3;
    berserk_aura_request.textureScroll = (picture & 1) * 128;
    berserk_aura_request.texturePage = (picture & 2) >> 1 | 0x20;
    berserk_aura_turn.vy = aura->frame * 80 & 0xFFF;
    if (aura->frame < GROW_FRAMES) {
        scale.vx = scale.vy = scale.vz = aura->frame * 0x1000 / GROW_FRAMES;
    } else {
        scale.vx = scale.vy = scale.vz = 0x1000;
    }
    if (aura->frame < 12) {
        berserk_aura_request.fade = 128;
    } else {
        berserk_aura_request.fade = 128 - (aura->frame - 12) * 128 / 10;
    }
    SetFarColor(0, 0, 0);
    RotMatrixYXZ(&berserk_aura_turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = aura->place.vx;
    matrix.t[1] = aura->place.vy;
    matrix.t[2] = aura->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    berserk_packet_pointer = DrawEffectModel(&berserk_aura_request, battle_frame->depths, 12, berserk_packet_pointer);
    if (!battle_paused) {
        aura->frame++;
        if (aura->frame >= 22) {
            aura->state = -1;
        }
    }
}

/*
 * @routine m_berserk 801B0228 RunBerserkLightning
 * WHAT IT DOES: Draws the lightning at the target.
 * HOW: Four pictures follow one another. It gets darker from frame 12 on and ends after frame 17. While the battle is paused it is drawn but does not
 *      go on.
 * Entry: nothing; the running task holds the place and how much nearer it is drawn. Exit: the packet pointer moves on.
 */
void RunBerserkLightning(void)
{
    TintedSpriteRequest request = { (SpriteAnimation *)&berserk_lightning_animation, { 128, 128, 128, 0x2E }, 0, 0 };
    BerserkTask *lightning;

    lightning = BERSERK_TASK(current_effect_task);
    request.frame = lightning->frame & 3;
    if (lightning->frame < 12) {
        request.colour.r = request.colour.g = request.colour.b = 128;
    } else {
        request.colour.r = request.colour.g = request.colour.b = 128 - (lightning->frame - 12) * 128 / 5;
    }
    PlaceScaledBillboard(&lightning->place, 0x2500, lightning->nearer);
    berserk_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&request, battle_frame->depths, 12, berserk_packet_pointer);
    if (!battle_paused) {
        lightning->frame++;
        if (lightning->frame >= 17) {
            lightning->state = -1;
        }
    }
}

/*
 * @routine m_berserk 801B034C RunBerserkSmoke
 * WHAT IT DOES: Draws one cloud of smoke and moves it.
 * HOW: It flies straight to its side and faster upwards by 8 in every frame. It ends after 14 frames. While the battle is paused it is drawn but does
 *      not move.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void RunBerserkSmoke(void)
{
    TintedSpriteRequest request = { (SpriteAnimation *)&berserk_smoke_animation, { 128, 128, 128, 0x2E }, 0, 0 };
    BerserkTask *smoke;

    smoke = BERSERK_TASK(current_effect_task);
    request.frame = smoke->frame;
    PlaceScaledBillboard(&smoke->place, 0x1500, 0);
    berserk_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&request, battle_frame->depths, 12, berserk_packet_pointer);
    if (!battle_paused) {
        smoke->place.vx += smoke->step.vx;
        smoke->place.vy += smoke->step.vy;
        smoke->place.vz += smoke->step.vz;
        smoke->step.vy -= 8;
        smoke->frame++;
        if (smoke->frame >= 14) {
            smoke->state = -1;
        }
    }
}

/*
 * @routine m_berserk 801B0454 RunBerserkEffect
 * WHAT IT DOES: Runs Berserk on one target frame by frame.
 * HOW: The first frame starts the light on the ground and the lightning. Each of the first 8 frames starts three clouds of smoke on a circle round
 *      the feet, which fly outwards. Frame 8 ends the task. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the target and its middle. Exit: nothing.
 */
void RunBerserkEffect(void)
{
    BerserkTask *task;
    BerserkTask *made;
    s32 i;
    s32 angle;

    task = BERSERK_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame == 0) {
            made = BERSERK_TASK(StartEffectTask(RunBerserkAura));
            made->place = task->place;
            made->place.vy = 0;
        }
        if (task->frame == 0) {
            made = BERSERK_TASK(StartEffectTask(RunBerserkLightning));
            made->place = task->place;
            made->nearer = -battleModels[task->target].bodyRadius;
        }
        if (task->frame >= 0 && task->frame < SMOKE_FRAMES) {
            for (i = 0; i < 3; i++) {
                made = BERSERK_TASK(StartEffectTask(RunBerserkSmoke));
                made->place = task->place;
                made->place.vy = 0;
                angle = rand() & 0xFFF;
                made->place.vx += rsin(angle) * 250 >> 12;
                made->place.vz += rcos(angle) * 250 >> 12;
                made->step.vx = rsin(angle) * 70 >> 12;
                made->step.vz = rcos(angle) * 70 >> 12;
                made->step.vy = 0;
            }
        }
        if (task->frame == SMOKE_FRAMES) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_berserk 801B06B0 StartBerserkOnTarget
 * WHAT IT DOES: Starts Berserk on one target.
 * HOW: The task takes the target's middle. The battle is told of the hit at once, and the sound comes from where the target stands.
 * Entry: the target, the number of the action. Exit: nothing.
 */
void StartBerserkOnTarget(s32 target, s32 action)
{
    BerserkTask *task;

    task = BERSERK_TASK(StartEffectTask(RunBerserkEffect));
    task->target = target;
    task->action = action;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
    ShowTargetHit(target);
    PlayEffectSound(32, GetSoundPan(&battleModels[target].place), 66);
}

/*
 * @routine m_berserk 801B0764 BerserkPacketBufferTask
 * WHAT IT DOES: Gives the effect the buffer it may fill with drawing commands in this frame.
 * HOW: A task that changes between two buffers, as the other one is still being drawn. It ends itself when fewer than two effects' tasks are left.
 * Entry: nothing. Exit: the buffer's address in the effect's global.
 */
void BerserkPacketBufferTask(void)
{
    BerserkTask *task;

    task = BERSERK_TASK(current_effect_task);
    berserk_packet_pointer = &berserk_packet_buffers[task->frame];
    task->frame ^= 1;
    if (effect_task_count < 2) {
        task->state = -1;
    }
}

/*
 * @routine m_berserk 801B07D0 StartBerserkEffect
 * WHAT IT DOES: Starts Berserk.
 * HOW: Loads the textures and starts the task for the drawing memory. Up to three targets begin in the same frame; more of them begin 8 frames apart.
 * Entry: the targets as bits, the number of the action. Exit: nothing.
 */
void StartBerserkEffect(s32 targets, s32 action)
{
    s32 pause;

    pause = CountTargets(targets) < 4 ? 0 : 8;
    EffectTexturesLoad(berserk_textures, 0, 0, 0);
    StartEffectTask(BerserkPacketBufferTask);
    ForEachTarget(targets, action, pause, StartBerserkOnTarget);
}
