/* The spell Demi: a ball flies from the caster to the target, then a larger one opens and closes there with lightning round it. */
#include "../m_graviga1/demi.h"

extern u8 demi_textures[];
extern TintedSpriteRequest demi_trail_request;
extern TintedSpriteRequest demi_ball_request;
extern TintedSpriteRequest demi_electricity_request;
extern void *demi_packet_pointer;

extern void DemiPacketBufferTask(void);

/*
 * @routine m_gravide 801B0000 DrawDemiTrail
 * WHAT IT DOES: Draws one ball of the trail that Demi leaves on its way.
 * HOW: A sprite of five pictures that is drawn in every third of them, so it is seen for one or two frames. A change of the texture page comes
 *      behind it, so that later packets add their light again. It gets the link that lies in the order table, not the address of the entry:
 *      it takes effect behind the packet that was the first of that depth.
 * Entry: nothing; the running task has the place and the picture to begin with. Exit: the packet pointer moves on.
 */
void DrawDemiTrail(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;

    task = &effect_tasks[current_effect_task];
    demi_trail_request.frame = task->frame;
    matrix = PlaceScaledBillboard(&task->place, 0x800, 0);
    if (matrix->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[matrix->t[2] >> 4], PAGE_ADDS);
        DRAW_SPRITE(&demi_trail_request, demi_packet_pointer);
    }
    if (!battle_paused) {
        task->frame += 3;
        if (task->frame >= 5) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gravide 801B00F0 DrawDemiBall
 * WHAT IT DOES: Draws the ball that opens on the target and closes again.
 * HOW: Its size grows by a step that gets 40 smaller in every frame and so turns round. It is moved towards the camera by a sixteenth of its
 *      size. It ends after 36 frames. The texture page is changed as in DrawDemiTrail.
 * Entry: nothing; the running task has the place, the size in valueC and its step in stepC. Exit: the packet pointer moves on.
 */
void DrawDemiBall(void)
{
    MovingEffectTask *task;
    MATRIX *matrix;

    task = &effect_tasks[current_effect_task];
    matrix = PlaceScaledBillboard(&task->place, task->valueC, -(task->valueC >> 4));
    if (matrix->t[2] > 0) {
        ChangeTexturePage((u32 *)battle_frame->depths[matrix->t[2] >> 4], PAGE_ADDS);
        DRAW_SPRITE(&demi_ball_request, demi_packet_pointer);
    }
    if (!battle_paused) {
        task->valueC += task->stepC;
        task->stepC -= 40;
        task->frame++;
        if (task->frame >= 36) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gravide 801B01F4 DrawDemiElectricity
 * WHAT IT DOES: Draws the lightning round the ball for 36 frames.
 * HOW: A sprite of 12 pictures, seen three times, 200 nearer to the camera than its place.
 * Entry: nothing; the running task has the place. Exit: the packet pointer moves on.
 */
void DrawDemiElectricity(void)
{
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    demi_electricity_request.frame = task->frame % 12;
    PlaceScaledBillboard(&task->place, 0x1000, -200);
    DRAW_SPRITE(&demi_electricity_request, demi_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 36) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_gravide 801B02E8 RunDemi
 * WHAT IT DOES: Flies Demi to its target and lets it work there.
 * HOW: Goes three steps in every frame and leaves a ball at each of them, the older ones with a later picture. After 8 frames it is there:
 *      it starts the lightning and the large ball, tells the battle of the hit and plays the sound.
 * Entry: nothing; the running task has the place, the step and in valueD the target. Exit: nothing.
 */
void RunDemi(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        started = &effect_tasks[StartEffectTask(DrawDemiTrail)];
        started->place = task->place;
        started->frame = 2;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        started = &effect_tasks[StartEffectTask(DrawDemiTrail)];
        started->place = task->place;
        started->frame = 1;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        started = &effect_tasks[StartEffectTask(DrawDemiTrail)];
        started->place = task->place;
        task->place.vx += task->step.vx;
        task->place.vy += task->step.vy;
        task->place.vz += task->step.vz;
        task->frame++;
        if (task->frame >= 8) {
            started = &effect_tasks[StartEffectTask(DrawDemiElectricity)];
            started->place = task->place;
            started = &effect_tasks[StartEffectTask(DrawDemiBall)];
            started->place = task->place;
            started->valueC = 0x200;
            started->stepC = 720;
            ShowTargetHit(task->valueD);
            PlayEffectSound(0x20, GetSoundPan(&battleModels[task->valueD].place), 30);
            task->state = -1;
        }
    }
}

/*
 * @routine m_gravide 801B0568 StartDemiOnTarget
 * WHAT IT DOES: Starts Demi at one target.
 * HOW: The way from the middle of the caster to the middle of the target is cut into 24 steps, three for each of the 8 frames. Plays the
 *      sound of the cast.
 * Entry: target, caster. Exit: nothing.
 */
void StartDemiOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunDemi)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->step.vx = (task->step.vx - task->place.vx) / 24;
    task->step.vy = (task->step.vy - task->place.vy) / 24;
    task->step.vz = (task->step.vz - task->place.vz) / 24;
    task->valueD = target;
    PlayEffectSound(0x20, GetSoundPan(&battleModels[attacker].place), 80);
}

/*
 * @routine m_gravide 801B0730 StartDemi
 * WHAT IT DOES: Starts the spell Demi.
 * HOW: Brings its textures to the video memory, starts the task that hands out the packet buffers, and starts the spell at each target with
 *      a pause of 8 frames between them.
 * Entry: the targets as bits, the caster. Exit: nothing.
 */
void StartDemi(s32 targets, s32 attacker)
{
    EffectTexturesLoad(demi_textures, 0, 0, 0);
    StartEffectTask(DemiPacketBufferTask);
    ForEachTarget(targets, attacker, 8, StartDemiOnTarget);
}
