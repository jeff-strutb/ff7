/* Bio: green fumes rise from the ground at the target, and bubbles burst around it. */
#include "../m_hado/attack_effects.h"

#define HALF_CLEAR_SPRITE 0x2E          /* the kind of the packet, behind the colour */
#define FUME_FRAMES 10                  /* to stay, and again to go */
#define HIT_FRAME 15

typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    s16 target;                 /* 04 */
    s16 action;                 /* 06 */
    SVECTOR place;              /* 08 */
    s16 size;                   /* 10: 0x1000 is 1 */
    s16 rise;                   /* 12: how far it goes up in a frame */
    s16 unk14[6];               /* 14 */
} BioTask;

#define BIO_TASK(number) ((BioTask *)&effect_tasks[number])

extern u8 bio_textures[];
extern TintedSpriteRequest bio_fume_request;
extern TintedSpriteRequest bio_bubble_request;
extern void *bio_packet_pointer;

extern void BioPacketBufferTask(void);

/*
 * @routine m_bio 801B0000 RunBioFume
 * WHAT IT DOES: Draws one cloud of fumes and lets it rise.
 * HOW: Seven pictures follow one another. The cloud stays bright for 10 frames, gets dark in 10 more and ends. While the battle is paused it is drawn
 *      but does not move.
 * Entry: nothing; the running task holds the place, the size and the speed. Exit: the packet pointer moves on.
 */
void RunBioFume(void)
{
    BioTask *fume;
    s32 frame;

    fume = BIO_TASK(current_effect_task);
    frame = fume->frame;
    if (frame < FUME_FRAMES) {
        setSpriteColour(bio_fume_request, 0x2C808080);
    } else {
        frame -= FUME_FRAMES;
        if (frame < FUME_FRAMES) {
            bio_fume_request.colour.cd = HALF_CLEAR_SPRITE;
            bio_fume_request.colour.r = bio_fume_request.colour.g = bio_fume_request.colour.b = frame * -128 / FUME_FRAMES + 128;
        } else {
            fume->state = -1;
            return;
        }
    }
    bio_fume_request.frame = fume->frame % 7;
    PlaceScaledBillboard(&fume->place, fume->size, 0);
    bio_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bio_fume_request, battle_frame->depths, 12, bio_packet_pointer);
    if (!battle_paused) {
        fume->frame++;
        fume->place.vy -= fume->rise;
    }
}

/*
 * @routine m_bio 801B0178 RunBioBubble
 * WHAT IT DOES: Draws one bubble that bursts.
 * HOW: It stays in its place and shows a new picture in each of its 6 frames. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void RunBioBubble(void)
{
    BioTask *bubble;

    bubble = BIO_TASK(current_effect_task);
    bio_bubble_request.frame = bubble->frame;
    PlaceScaledBillboard(&bubble->place, bubble->size, 0);
    bio_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&bio_bubble_request, battle_frame->depths, 12, bio_packet_pointer);
    if (!battle_paused) {
        bubble->frame++;
        if (bubble->frame >= 6) {
            bubble->state = -1;
        }
    }
}

/*
 * @routine m_bio 801B0238 RunBioEffect
 * WHAT IT DOES: Runs Bio on one target frame by frame.
 * HOW: For 15 frames every fourth one starts a cloud on the ground, up to 500 from the target, and every second one a bubble up to 400 from its
 *      middle. Frame 15 tells the battle of the hit and ends the task. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the target and its middle. Exit: nothing.
 */
void RunBioEffect(void)
{
    BioTask *task;
    BioTask *made;

    task = BIO_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < HIT_FRAME && task->frame % 4 == 0) {
            made = BIO_TASK(StartEffectTask(RunBioFume));
            made->place.vx = task->place.vx + (rand() % 1000 - 500);
            made->place.vy = 0;
            made->place.vz = task->place.vz + (rand() % 1000 - 500);
            made->size = rand() % 0x500 + 0x1000;
            made->rise = rand() % 90 + 60;
        }
        if (task->frame >= 0 && task->frame < HIT_FRAME && task->frame % 2 == 0) {
            made = BIO_TASK(StartEffectTask(RunBioBubble));
            made->place.vx = task->place.vx + rand() % 800 - 400;
            made->place.vy = task->place.vy + rand() % 800 - 400;
            made->place.vz = task->place.vz + rand() % 800 - 400;
            made->size = rand() % 0x900 + 0x700;
        }
        if (task->frame == HIT_FRAME) {
            ShowTargetHit(task->target);
        }
        if (task->frame == HIT_FRAME) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_bio 801B0554 StartBioOnTarget
 * WHAT IT DOES: Starts Bio on one target.
 * HOW: The task takes the target's middle.
 * Entry: the target, the number of the action. Exit: nothing.
 */
void StartBioOnTarget(s32 target, s32 action)
{
    BioTask *task;

    task = BIO_TASK(StartEffectTask(RunBioEffect));
    task->target = target;
    task->action = action;
    GetActorBonePosition(target, battleModels[target].centerPart, &task->place);
}

/*
 * @routine m_bio 801B0640 StartBioEffect
 * WHAT IT DOES: The way into the program: starts Bio.
 * HOW: Loads the textures, starts the task for the drawing memory, starts all targets in the same frame, and plays the sound from their direction.
 * Entry: the targets as bits, the number of the action. Exit: nothing.
 */
void StartBioEffect(s32 targets, s32 action)
{
    EffectTexturesLoad(bio_textures, 0, 0, 0);
    StartEffectTask(BioPacketBufferTask);
    ForEachTarget(targets, action, 0, StartBioOnTarget);
    PlayEffectSound(32, GetTargetsSoundPan(targets), 63);
}
