/* The missile of an enemy: it starts slowly and sinks a little, then shoots at the target with a tail of fire, and explosions
 * show round the target. */
#include "../m_mizu/effect_calls.h"

#define START_FRAMES 6
#define FLIGHT_FRAMES 20

extern u8 misairu_textures[];
extern s32 misairu_flame_frames;
extern VECTOR misairu_missile_scale;
extern ModelDrawRequest misairu_missile_request;
extern SpriteFrameRequest misairu_flame_request;
extern SpriteFrameRequest misairu_trail_request;
extern void *misairu_packet_pointer;

extern MATRIX *RotMatrixY(s32 angle, MATRIX *m);
extern void MisairuPacketBufferTask(void);
extern void DrawMisairuBlast(void);
extern void StartMisairuOnTarget(s32 target, s32 attacker);

/*
 * @routine m_missile 801B0148 DrawMisairuMissile
 * WHAT IT DOES: Draws the missile on its flight and moves it on.
 * HOW: A model, a flame 100 behind its middle, and from frame 6 on a trail of twelve sprites, longer in every second frame. Ten points of light show
 *      at random places round the flame. In the first six frames it goes a quarter of its step and sinks by the speed in stepD, which
 *      gets smaller; then it goes the whole step and rises by 10 a frame. It ends after 20 frames.
 * Entry: nothing; the running task holds place, step, the turn in valueC and that speed. Exit: the packet pointer moves on.
 */
void DrawMisairuMissile(void)
{
    MATRIX matrix;
    MATRIX view;
    SVECTOR turn;
    SVECTOR flame;
    SVECTOR place;
    SVECTOR step;
    s32 flag;
    s32 cue;
    s32 depth;
    TILE_1 *light;
    MovingEffectTask *missile;
    s16 i;

    missile = &effect_tasks[current_effect_task];
    turn.vx = -0x400;
    turn.vy = -0x400;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    RotMatrixY(missile->valueC, &matrix);
    ScaleMatrix(&matrix, &misairu_missile_scale);
    matrix.t[0] = missile->place.vx;
    matrix.t[1] = missile->place.vy;
    matrix.t[2] = missile->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&misairu_missile_request, misairu_packet_pointer);
    turn.vy = missile->valueC;
    turn.vx = turn.vz = 0;
    flame.vx = flame.vy = 0;
    flame.vz = -100;
    RotMatrixYXZ(&turn, &matrix);
    matrix.t[0] = missile->place.vx;
    matrix.t[1] = missile->place.vy;
    matrix.t[2] = missile->place.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&flame, &flame, &flag);
    PlaceScaledBillboard(&flame, 0x2000, 0);
    misairu_flame_request.frame = missile->frame % misairu_flame_frames;
    DRAW_SPRITE(&misairu_flame_request, misairu_packet_pointer);
    if (missile->frame >= START_FRAMES) {
        place.vx = flame.vx;
        place.vy = flame.vy;
        place.vz = flame.vz;
        step.vx = -rsin(missile->valueC) * (missile->frame % 2 * 80 + 80) >> 12;
        step.vz = -rcos(missile->valueC) * (missile->frame % 2 * 80 + 80) >> 12;
        for (i = 0; i < 12; i++) {
            PlaceScaledBillboard(&place, 0x2000, 0);
            misairu_trail_request.frame = i >> 1;
            DRAW_SPRITE(&misairu_trail_request, misairu_packet_pointer);
            place.vx += step.vx;
            place.vz += step.vz;
        }
    }
    if (!battle_paused) {
        SetRotMatrix(&battle_camera_matrix);
        SetTransMatrix(&battle_camera_matrix);
        for (i = 0; i < 10; i++) {
            place.vx = flame.vx + rand() % 400 - 200;
            place.vy = flame.vy + rand() % 400 - 200;
            place.vz = flame.vz + rand() % 400 - 200;
            light = misairu_packet_pointer;
            SetTile1(light);
            light->code = 0x6A;
            depth = RotTransPers(&place, (u32 *)&light->x0, &cue, &flag);
            if (depth > 0) {
                light->r0 = 0x80;
                light->g0 = 0x40;
                light->b0 = 0x20;
                AddPrim(&battle_frame->depths[depth >> 2], light);
                misairu_packet_pointer = light + 1;
            }
        }
        if (missile->frame < START_FRAMES) {
            missile->place.vx += missile->step.vx >> 2;
            missile->place.vy += (missile->step.vy >> 2) + missile->stepD;
            missile->place.vz += missile->step.vz >> 2;
            missile->stepD -= 5;
        }
        if (missile->frame >= START_FRAMES) {
            missile->place.vx += missile->step.vx;
            missile->place.vy += missile->step.vy - 10;
            missile->place.vz += missile->step.vz;
        }
        missile->frame++;
        if (missile->frame == FLIGHT_FRAMES) {
            missile->state = -1;
        }
    }
}

/*
 * @routine m_missile 801B0704 RunMisairu
 * WHAT IT DOES: Runs the attack at one target.
 * HOW: Frame 0 starts the missile, frame 20 tells the battle of the hit, and frames 21 to 23 start two explosions each at random places round the
 *      target. The task ends after 40 frames. It stands still while the battle is paused.
 * Entry: nothing; the running task holds the attacker's place, the target's place (step) and the target's number. Exit: nothing.
 */
void RunMisairu(void)
{
    SVECTOR spare[3];           /* never used; the original keeps room for it */
    MATRIX spareMatrix;         /* nor this */
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawMisairuMissile)];
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            piece->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece->step.vx = (task->step.vx - task->place.vx) / 15;
            piece->step.vy = (task->step.vy - task->place.vy) / 15;
            piece->step.vz = (task->step.vz - task->place.vz) / 15;
            piece->stepD = 50;
        }
        if (task->frame == FLIGHT_FRAMES) {
            ShowTargetHit(task->target);
        }
        if (task->frame > 20 && task->frame < 24) {
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMisairuBlast)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
                piece->place.vx += rand() % 1000 - 500;
                piece->place.vy += rand() % 1000 - 500;
                piece->place.vz += rand() % 1000 - 500;
            }
        }
        task->frame++;
        if (task->frame == 40) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_missile 801B09F0 StartMisairuOnTarget
 * WHAT IT DOES: Starts the missile at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartMisairuOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunMisairu)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart9, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_missile 801B0AB0 StartMisairuTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and plays the
 *      sound of the shot.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartMisairuTargets(s32 targets, s32 attacker)
{
    StartEffectTask(MisairuPacketBufferTask);
    EffectTexturesLoad(misairu_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartMisairuOnTarget);
    PlayBattleSoundAtActor(130, attacker, SOUND_IN_THE_MIDDLE);
}
