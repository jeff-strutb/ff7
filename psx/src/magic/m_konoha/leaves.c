/* The attack "konoha": sixty leaves whirl round the attacker, fly to the targets, gather over them and scatter. */
#include "../m_hado/attack_effects.h"

#define LEAVES 60
#define LEAF_FRAMES 45
#define ATTACK_FRAMES 50
#define FULL_LIGHT 8

extern u8 konoha_textures[];
extern s16 konoha_light;
extern VECTOR konoha_leaf_scale;
extern ModelDrawRequest konoha_leaf_request;
extern s32 *konoha_leaf_models[3];
extern void *konoha_packet_pointer;
extern s32 konoha_targets;

extern void StartHitMarkScaled(s32 actor, s32 mark, s32 size);

extern void KonohaPacketBufferTask(void);

/*
 * @routine m_konoha 801B008C DrawKonohaLeaf
 * WHAT IT DOES: Draws one leaf and moves it.
 * HOW: The leaf goes round a middle point and tumbles as it does. The point moves to the targets in the frames 10 to 24. In the frames 25 to 34 it
 *      rises towards a height of 1600 and the circle gets narrower. At frame 35 the leaf takes any direction at all and flies off with 400 a
 *      frame, its circle wider by 200 each time. It is half clear unless the light is full, and ends after 45 frames.
 * Entry: nothing; the running task has the middle point, its step, the leaf's model in valueC, the circle's radius in stepC, the angle on it in
 *      valueD and the leaf's own turn in stepD. Exit: the effect's packet pointer moves on.
 */
void DrawKonohaLeaf(void)
{
    MATRIX placed;
    MATRIX view;
    SVECTOR way;
    SVECTOR turn;
    s32 flag;
    MovingEffectTask *leaf;

    leaf = &effect_tasks[current_effect_task];
    way.vx = rsin(leaf->valueD) * leaf->stepC >> 12;
    way.vz = rcos(leaf->valueD) * leaf->stepC >> 12;
    turn.vx = leaf->stepD;
    turn.vy = leaf->stepD << 1;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &placed);
    ScaleMatrix(&placed, &konoha_leaf_scale);
    placed.t[0] = leaf->place.vx + way.vx;
    placed.t[1] = leaf->place.vy;
    placed.t[2] = leaf->place.vz + way.vz;
    CompMatrix(&battle_camera_matrix, &placed, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    konoha_leaf_request.flags = konoha_light == FULL_LIGHT ? 0 : DRAW_HALF_CLEAR;
    konoha_leaf_request.fade = konoha_light << 4;
    konoha_leaf_request.model = konoha_leaf_models[leaf->valueC];
    konoha_packet_pointer = DrawEffectModel(&konoha_leaf_request, battle_frame->depths, 12, konoha_packet_pointer);
    if (!battle_paused) {
        if (leaf->frame >= 10 && leaf->frame < 25) {
            leaf->place.vx += leaf->step.vx;
            leaf->place.vz += leaf->step.vz;
        }
        if (leaf->frame >= 25 && leaf->frame < 35) {
            leaf->place.vy += (-1600 - leaf->place.vy) / 8;
            leaf->stepC -= leaf->stepC / 6;
        }
        if (leaf->frame == 35) {
            way.vx = 0;
            way.vy = 0;
            way.vz = 400;
            turn.vx = rand() % 0x1000;
            turn.vy = rand() % 0x1000;
            turn.vz = 0;
            RotMatrix(&turn, &placed);
            placed.t[0] = placed.t[1] = placed.t[2] = 0;
            SetRotMatrix(&placed);
            SetTransMatrix(&placed);
            RotTransSV(&way, &leaf->step, &flag);
        }
        if (leaf->frame >= 35) {
            leaf->stepC += 200;
            leaf->place.vx += leaf->step.vx;
            leaf->place.vz += leaf->step.vz;
            leaf->place.vy += leaf->step.vy;
        }
        leaf->valueD += 0x100;
        leaf->stepD += 0x80;
        leaf->frame++;
        if (leaf->frame == LEAF_FRAMES) {
            leaf->state = -1;
        }
    }
}

/*
 * @routine m_konoha 801B03E0 RunKonoha
 * WHAT IT DOES: Runs the attack with the leaves.
 * HOW: Frame 0 starts the 60 leaves, one above the other from the ground up to 2360, each at any distance up to a limit that is smallest a third of
 *      the way up; they reach the targets in 15 steps. The step's height is never set, but the leaves take a new step before they use it. The
 *      light comes in the first 8 frames and goes from frame 43 on. Frame 40 shows the hit and a mark on every target.
 * Entry: nothing; the running task has the attacker's middle in place and the middle of the targets in step. Exit: nothing.
 */
void RunKonoha(void)
{
    SVECTOR unusedTurn;         /* never used; the original keeps room for it */
    SVECTOR unusedPlace;        /* the same */
    SVECTOR step;
    MATRIX unusedMatrix;        /* the same */
    MovingEffectTask *task;
    MovingEffectTask *leaf;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            step.vx = (task->step.vx - task->place.vx) / 15;
            step.vz = (task->step.vz - task->place.vz) / 15;
            for (i = 0; i < LEAVES; i++) {
                leaf = &effect_tasks[StartEffectTask(DrawKonohaLeaf)];
                leaf->valueD = rand() % 0x1000;
                leaf->valueC = rand() % 3;
                leaf->stepD = rand() % 0x1000;
                leaf->stepC = rand() % (3000 - (rsin(i * 25 + 500) * 2500 >> 12));
                leaf->place.vx = task->place.vx;
                leaf->place.vy = -i * 40;
                leaf->place.vz = task->place.vz;
                leaf->step.vx = step.vx;
                leaf->step.vy = step.vy;
                leaf->step.vz = step.vz;
            }
        }
        if (task->frame == 40) {
            for (i = 0; i < ACTORS; i++) {
                if (konoha_targets >> i & 1) {
                    ShowTargetHit(i);
                    StartHitMarkScaled(i, 39, 0x1800);
                }
            }
        }
        if (task->frame < 8) {
            konoha_light++;
        }
        if (task->frame > 42) {
            konoha_light--;
        }
        task->frame++;
        if (task->frame == ATTACK_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_konoha 801B0704 StartKonohaTask
 * WHAT IT DOES: Starts the attack with the leaves.
 * HOW: Starts the task for the packet buffers, sends the pictures to the texture memory, starts the one task that runs the attack against all
 *      targets at once, and plays the sound.
 * Entry: the targets as bits, the attacker's number. Exit: the targets are in a global.
 */
void StartKonohaTask(s32 targets, s32 attacker)
{
    MovingEffectTask *task;

    StartEffectTask(KonohaPacketBufferTask);
    konoha_targets = targets;
    EffectTexturesLoad(konoha_textures, 0, 0, 0);
    task = &effect_tasks[StartEffectTask(RunKonoha)];
    GetActorBonePosition(attacker, battleModels[attacker].centerPart, &task->place);
    GetTargetsCentre(targets, &task->step);
    PlayBattleSoundAtActor(104, attacker, 64);
}
