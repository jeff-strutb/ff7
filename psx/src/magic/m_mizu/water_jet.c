/* The water attack of an enemy: a jet of water reaches from the attacker to the target and splashes there. */
#include "effect_calls.h"

#define SMALL_SPLASH 0
#define LARGE_SPLASH 1

#define JET_FRAMES 8

extern u8 mizu_textures[];
extern TintedSpriteRequest mizu_splash_request;
extern LongAnimation *mizu_splash_animations[];
extern ModelDrawRequest mizu_jet_request;
extern VECTOR mizu_jet_scale;
extern SVECTOR mizu_jet_turn;
extern s16 mizu_jet_quarters;
extern void *mizu_packet_pointer;

extern void MizuPacketBufferTask(void);
extern void StartMizuOnTarget(s32 target, s32 attacker);

/*
 * @routine m_mizu 801B008C DrawMizuSplash
 * WHAT IT DOES: Draws one splash of water at the target.
 * HOW: One of two animated sprites, a little darker than its pictures, one picture for each frame. It ends with its last picture.
 * Entry: nothing; the running task holds the place and, in stepD, which sprite. Exit: the packet pointer moves on.
 */
void DrawMizuSplash(void)
{
    MovingEffectTask *splash;

    splash = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&splash->place, splash->stepD == SMALL_SPLASH ? 0x1800 : 0x2000, 0);
    mizu_splash_request.frame = splash->frame;
    mizu_splash_request.colour.r = mizu_splash_request.colour.g = mizu_splash_request.colour.b = 0x60;
    mizu_splash_request.animation = (SpriteAnimation *)mizu_splash_animations[splash->stepD];
    DRAW_SPRITE(&mizu_splash_request, mizu_packet_pointer);
    if (!battle_paused) {
        splash->frame++;
        if (splash->frame == mizu_splash_animations[splash->stepD]->frames) {
            splash->state = -1;
        }
    }
}

/*
 * @routine m_mizu 801B01A8 DrawMizuSpray
 * WHAT IT DOES: Draws one drop of water that flies from the target and moves it on.
 * HOW: One grey point of the screen. Its step gets a quarter shorter in each frame; it ends after 10 frames.
 * Entry: nothing; the running task holds place and step. Exit: the packet pointer moves on.
 */
void DrawMizuSpray(void)
{
    MovingEffectTask *drop;
    TILE_1 *point;
    s32 depth;
    s32 cue;
    s32 flag;

    drop = &effect_tasks[current_effect_task];
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    point = mizu_packet_pointer;
    SetTile1(point);
    point->code = 0x6A;
    depth = RotTransPers(&drop->place, (u32 *)&point->x0, &cue, &flag);
    if (depth > 0) {
        point->r0 = point->g0 = point->b0 = 0x80;
        AddPrim(&battle_frame->depths[depth >> 2], point);
        mizu_packet_pointer = point + 1;
    }
    if (!battle_paused) {
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
        drop->step.vx -= drop->step.vx / 4;
        drop->step.vy -= drop->step.vy / 4;
        drop->step.vz -= drop->step.vz / 4;
        drop->frame++;
        if (drop->frame == 10) {
            drop->state = -1;
        }
    }
}

/*
 * @routine m_mizu 801B032C DrawMizuJet
 * WHAT IT DOES: Draws the jet of water and changes its shape.
 * HOW: A model that points from the attacker to the target. In the first four frames it gets longer, a quarter of the way more in each; in the last
 *      four it gets thinner until nothing is left.
 * Entry: nothing; the running task holds the place, the way to the target in its step, and in valueD how long the model must be. Exit: the packet
 *        pointer moves on, and the jet's size changes.
 */
void DrawMizuJet(void)
{
    MATRIX matrix;
    MATRIX direction;
    MATRIX view;
    MovingEffectTask *jet;

    jet = &effect_tasks[current_effect_task];
    BuildDirectionMatrix(&jet->step, &direction);
    RotMatrix(&mizu_jet_turn, &matrix);
    MulMatrix0(&direction, &matrix, &matrix);
    mizu_jet_scale.vy = jet->valueD * mizu_jet_quarters / 4;
    ScaleMatrix(&matrix, &mizu_jet_scale);
    matrix.t[0] = jet->place.vx;
    matrix.t[1] = jet->place.vy;
    matrix.t[2] = jet->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    DRAW_MODEL(&mizu_jet_request, mizu_packet_pointer);
    if (!battle_paused) {
        if (jet->frame < 4) {
            mizu_jet_quarters++;
        } else {
            mizu_jet_scale.vx -= 0x800;
            mizu_jet_scale.vz -= 0x800;
        }
        jet->frame++;
        if (jet->frame == JET_FRAMES) {
            jet->state = -1;
        }
    }
}

/*
 * @routine m_mizu 801B04E4 RunMizu
 * WHAT IT DOES: Runs the attack at one target.
 * HOW: Frame 0 starts the jet. Frames 6 to 9 each start two small splashes, a large one nearer to the target's middle, and ten drops that fly off
 *      in random directions. Frame 10 tells the battle of the hit; the task ends after 20 frames.
 * Entry: nothing; the running task holds the attacker's place, the target's place (step) and the target's number. Exit: nothing.
 */
void RunMizu(void)
{
    SVECTOR turn;
    SVECTOR out;
    SVECTOR way;
    MATRIX matrix;
    MovingEffectTask *task;
    MovingEffectTask *piece;
    s16 distance;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (task->frame == 0) {
            piece = &effect_tasks[StartEffectTask(DrawMizuJet)];
            piece->valueC = ratan2(task->step.vx - task->place.vx, task->step.vz - task->place.vz);
            piece->place.vx = task->place.vx;
            piece->place.vy = task->place.vy;
            piece->place.vz = task->place.vz;
            way.vx = piece->step.vx = task->step.vx - task->place.vx;
            way.vy = piece->step.vy = task->step.vy - task->place.vy;
            way.vz = piece->step.vz = task->step.vz - task->place.vz;
            distance = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            piece->valueD = (distance << 12) / 2800;
        }
        if (task->frame == 10) {
            ShowTargetHit(task->target);
        }
        if (task->frame > 5 && task->frame < 10) {
            for (i = 0; i < 2; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMizuSplash)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
                piece->place.vx += rand() % 1200 - 600;
                piece->place.vy += rand() % 1200 - 600;
                piece->place.vz += rand() % 1200 - 600;
                piece->stepD = SMALL_SPLASH;
            }
            piece = &effect_tasks[StartEffectTask(DrawMizuSplash)];
            GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
            piece->place.vx += rand() % 600 - 300;
            piece->place.vy += rand() % 600 - 300;
            piece->place.vz += rand() % 600 - 300;
            piece->stepD = LARGE_SPLASH;
            for (i = 0; i < 10; i++) {
                piece = &effect_tasks[StartEffectTask(DrawMizuSpray)];
                GetActorBonePosition(task->target, battleModels[task->target].centerPart, &piece->place);
                out.vx = 0;
                out.vy = 0;
                out.vz = rand() % 100 + 250;
                turn.vx = rand();
                turn.vy = rand();
                turn.vz = 0;
                RotMatrix(&turn, &matrix);
                ApplyMatrixSV(&matrix, &out, &piece->step);
            }
        }
        task->frame++;
        if (task->frame == 20) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_mizu 801B0A18 StartMizuOnTarget
 * WHAT IT DOES: Starts the jet of water at one target.
 * HOW: Its task starts with one of the attacker's body parts as its place, the middle of the target's body in step, and the target's number.
 * Entry: the target's number, the attacker's number. Exit: nothing.
 */
void StartMizuOnTarget(s32 target, s32 attacker)
{
    MovingEffectTask *task;

    task = &effect_tasks[StartEffectTask(RunMizu)];
    GetActorBonePosition(attacker, battleModels[attacker].attachPart8, &task->place);
    GetActorBonePosition(target, battleModels[target].centerPart, &task->step);
    task->target = target;
}

/*
 * @routine m_mizu 801B0AD8 StartMizuTargets
 * WHAT IT DOES: Starts the attack.
 * HOW: Starts the task that gives out the packet buffers, loads the textures, has the battle start the attack at every target, and plays the sound of
 *      the water.
 * Entry: the targets as bits, the attacker's number. Exit: nothing.
 */
void StartMizuTargets(s32 targets, s32 attacker)
{
    StartEffectTask(MizuPacketBufferTask);
    EffectTexturesLoad(mizu_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartMizuOnTarget);
    PlayBattleSoundAtActor(235, attacker, 0);
}
