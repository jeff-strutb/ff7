/* The blow of the flying fists: one or two fists fly from the attacker's arms to the target, each with a trail of images behind it. */
#include "../effect_more.h"

#define IMAGE_FRAMES 4
#define FLASH_FRAMES 4

/* The numbers of an actor's parts that the fists come from. */
#define FIRST_ARM(actor) battleModels[actor].unk02C[5]
#define SECOND_ARM(actor) battleModels[actor].unk02C[6]

extern s16 flying_fist_both;
extern s16 flying_fist_flash_red;
extern SVECTOR flying_fist_angles;
extern ModelDrawRequest flying_fist_request;
extern s32 *flying_fist_models[2];
extern void *flying_fist_packet_pointer;
extern s16 flying_fist_frames;

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern void *AddScreenColour(s32 red, s32 green, s32 blue);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void StartHitMarkScaled(s32 actor, s32 mark, s32 size);
extern void StartHitMarkAt(SVECTOR *place, s32 mark, s32 nearer);
extern void ForEachTarget(s32 targets, s32 actor, s32 pause, void (*start)(s32 target, s32 actor));

extern void FlyingFistPacketBufferTask(void);
extern void StartFlyingFistOnTargets(s32 targets, s32 actor);

/*
 * @routine m_punch 801B0010 StartBothFistsEffect
 * WHAT IT DOES: Starts the attack with both fists.
 * HOW: Sets how many frames a fist flies, and that there are two.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StartBothFistsEffect(s32 targets, s32 actor)
{
    flying_fist_frames = 6;
    flying_fist_both = 1;
    StartFlyingFistOnTargets(targets, actor);
}

/*
 * @routine m_punch 801B0048 StartOneFistEffect
 * WHAT IT DOES: Starts the attack with one fist.
 * HOW: Sets how many frames a fist flies. That there is one is what the program is loaded with.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StartOneFistEffect(s32 targets, s32 actor)
{
    flying_fist_frames = 6;
    StartFlyingFistOnTargets(targets, actor);
}

/*
 * @routine m_punch 801B00E0 RunFlyingFistFlash
 * WHAT IT DOES: Flashes the screen red and shakes the camera as a fist hits.
 * HOW: The red goes down in each frame. The camera's target moves down and up in turn, by less each time. It ends after 4 frames.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunFlyingFistFlash(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    battle_packet_pointer = AddScreenColour(flying_fist_flash_red * 16, 0, 0);
    if (!battle_paused) {
        camera_target.vy += (4 - task->frame) * 20 * (1 - task->frame % 2 * 2);
        flying_fist_flash_red -= 2;
        task->frame++;
        if (task->frame == FLASH_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_punch 801B01D8 DrawFlyingFistImage
 * WHAT IT DOES: Draws a fist at a place of its flight, for 4 frames, so that a trail stays behind it.
 * HOW: The model is turned to the way the fist flies. In the first frame it is solid. After that it is half clear and goes to black.
 * Entry: nothing; the running task has the place, the way in step and the fist in stepC. Exit: the program's packet pointer moves on.
 */
void DrawFlyingFistImage(void)
{
    MovingEffectTask *task;
    MATRIX direction;
    MATRIX placed;
    MATRIX view;
    SVECTOR unused;
    VECTOR scale = { 0x1000, 0x1000, 0x1000 };

    task = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&task->step, &direction);
    RotMatrixYXZ(&flying_fist_angles, &placed);
    MulMatrix0(&direction, &placed, &placed);
    ScaleMatrix(&placed, &scale);
    placed.t[0] = task->place.vx;
    placed.t[1] = task->place.vy;
    placed.t[2] = task->place.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    flying_fist_request.flags = DRAW_OWN_SHADE;
    flying_fist_request.flags |= task->frame ? DRAW_HALF_CLEAR : 0;
    flying_fist_request.fade = task->frame * 0x300;
    flying_fist_request.model = flying_fist_models[task->stepC];
    flying_fist_packet_pointer = DrawEffectModel(&flying_fist_request, battle_frame->depths, 12, flying_fist_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame == IMAGE_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_punch 801B0388 MoveFlyingFist
 * WHAT IT DOES: Moves a flying fist on and leaves an image of it at every place.
 * HOW: The image is a task of its own that gets the place, the way and which fist it is.
 * Entry: nothing; the running task has the place, the step and the fist. Exit: nothing; the task ends when the fist has arrived.
 */
void MoveFlyingFist(void)
{
    MovingEffectTask *task;
    MovingEffectTask *image;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        image = &effect_tasks[StartEffectTask(DrawFlyingFistImage)];
        image->place.vx = task->place.vx;
        image->place.vy = task->place.vy;
        image->place.vz = task->place.vz;
        image->step.vx = task->step.vx;
        image->step.vy = task->step.vy;
        image->step.vz = task->step.vz;
        image->stepC = task->stepC;
        task->frame++;
        if (task->frame == flying_fist_frames) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_punch 801B0490 RunFlyingFist
 * WHAT IT DOES: Runs the attack on one target: sends the fists off and shows the hit when they arrive.
 * HOW: A fist starts at the part of the attacker it belongs to, with a mark there, and its step brings it to the target in the frames it
 *      is given. The hit is a flash, a mark, the target's own answer to it and a sound.
 * Entry: nothing; the running task has the target's place in step, the target and the attacker. Exit: nothing; it ends after 30 frames.
 */
void RunFlyingFist(void)
{
    MovingEffectTask *task;
    MovingEffectTask *fist;
    MATRIX unusedMatrix;
    SVECTOR unusedTurn;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            fist = &effect_tasks[StartEffectTask(MoveFlyingFist)];
            GetActorBonePosition(task->otherActor, FIRST_ARM(task->otherActor), &fist->place);
            fist->step.vx = (task->step.vx - fist->place.vx) / flying_fist_frames;
            fist->step.vy = (task->step.vy - fist->place.vy) / flying_fist_frames;
            fist->step.vz = (task->step.vz - fist->place.vz) / flying_fist_frames;
            fist->stepC = 0;
            StartHitMarkAt(&fist->place, 39, 0);
            if (flying_fist_both == 1) {
                fist = &effect_tasks[StartEffectTask(MoveFlyingFist)];
                GetActorBonePosition(task->otherActor, SECOND_ARM(task->otherActor), &fist->place);
                fist->step.vx = (task->step.vx - fist->place.vx) / flying_fist_frames;
                fist->step.vy = (task->step.vy - fist->place.vy) / flying_fist_frames;
                fist->step.vz = (task->step.vz - fist->place.vz) / flying_fist_frames;
                fist->stepC = 1;
                StartHitMarkAt(&fist->place, 39, 0);
            }
        }
        if (task->frame == flying_fist_frames) {
            StartEffectTask(RunFlyingFistFlash);
            StartHitMarkScaled(task->target, 58, 0x1000);
            ShowTargetHit(task->target);
            PlayBattleSoundAtActor(20, task->target, 0);
        }
        task->frame++;
        if (task->frame == 30) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_punch 801B07EC StartFlyingFistOnTarget
 * WHAT IT DOES: Starts the attack on one target.
 * HOW: The task that runs it gets the middle of the target, the target and the attacker.
 * Entry: the target, the attacker. Exit: nothing.
 */
void StartFlyingFistOnTarget(s32 target, s32 actor)
{
    MovingEffectTask *made;

    made = &effect_tasks[StartEffectTask(RunFlyingFist)];
    GetActorBonePosition(target, battleModels[target].centerPart, &made->step);
    made->otherActor = actor;
    made->target = target;
}

/*
 * @routine m_punch 801B0880 StartFlyingFistOnTargets
 * WHAT IT DOES: Starts the attack on every target.
 * HOW: Starts the task that gives the program its own packet memory, then one attack for each target, 4 frames apart, and the sound.
 * Entry: a bit for each target, the attacker. Exit: nothing.
 */
void StartFlyingFistOnTargets(s32 targets, s32 actor)
{
    StartEffectTask(FlyingFistPacketBufferTask);
    ForEachTarget(targets, actor, 4, StartFlyingFistOnTarget);
    PlayBattleSoundAtActor(355, actor, 0);
}
