/* The thirteenth and last knight, the king: two lights, and the blow that ends the attack. */
#include "knights.h"

typedef struct {
    MATRIX first;               /* 00 */
    MATRIX second;              /* 20 */
    s32 flag;                   /* 40 */
} TwoLightsWork;

extern ModelDrawRequest king_light_request;
extern MATRIX king_light_matrix;
extern HitModel king_hit_model;
extern ModelDrawRequest king_glint_request;
extern SVECTOR king_glint_place_a;
extern SVECTOR king_glint_place_b;
extern MATRIX king_glint_size;
extern TwoLightsWork *king_glint_work;
extern WeaponTrail king_trail;

/*
 * @routine m_knights 801BA964 RunKnight13Flash
 * WHAT IT DOES: Runs the light that opens at the king's blow.
 * HOW: It grows in all directions for four frames, stays for four, and then gets twelve times as wide in 15. The screen goes
 *      white over the last four of these frames and comes back when the light is gone.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunKnight13Flash(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 4) {
        part = (frame << 12) / 4;
        king_light_matrix.m[0][0] = king_light_matrix.m[1][1] = king_light_matrix.m[2][2] = BETWEEN(0, 0x200, part);
    } else {
        frame -= 4;
        if (frame < 4) {
            king_light_matrix.m[0][0] = king_light_matrix.m[1][1] = king_light_matrix.m[2][2] = 0x200;
        } else {
            frame -= 4;
            if (frame >= 15) {
                FadeScreenFromWhite(5);
                task->state = -1;
                return;
            }
            part = EaseKnightsShare((frame << 12) / 15, 0x3FF);
            king_light_matrix.m[0][0] = BETWEEN(0x200, 0x1800, part);
            king_light_matrix.m[1][1] = king_light_matrix.m[2][2] = 0x200;
            if (frame == 11) {
                FadeScreenToWhite(4);
            }
        }
    }
    SetRotMatrix(&king_light_matrix);
    SetTransMatrix(&king_light_matrix);
    battle_packet_pointer = DrawEffectModel(&king_light_request, BEHIND_ALL, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801BAAFC ShowKnight13Hit
 * WHAT IT DOES: Starts the model that swells up where the last knight hits a target.
 * HOW: The model appears at the target's middle.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight13Hit(s32 actor)
{
    SVECTOR place;

    GetKnightsTargetPartPlace(actor, battleModels[actor].centerPart, &place);
    StartKnightHitModel(&king_hit_model, &place);
}

/*
 * @routine m_knights 801BAB58 RunKnight13Glints
 * WHAT IT DOES: Runs the two lights that shine up before the king's blow.
 * HOW: Both are the same model at two places. They grow for five frames, then get wide and flat in twenty.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunKnight13Glints(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 part;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (frame < 5) {
        part = (frame << 12) / 5;
        king_glint_size.m[0][0] = king_glint_size.m[1][1] = king_glint_size.m[2][2] = BETWEEN(0, 0x400, EaseKnightsShare(part, 0x1F0));
    } else {
        frame -= 5;
        if (frame < 20) {
            part = (frame << 12) / 20;
            king_glint_size.m[0][0] = BETWEEN(0x400, 0x8000, EaseKnightsShare(part, -0x1F0));
            king_glint_size.m[1][1] = BETWEEN(0x400, 0, EaseKnightsShare(part, 0x4FF));
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&knights_view);
    SetTransMatrix(&knights_view);
    RotTrans(&king_glint_place_a, (VECTOR *)king_glint_work->first.t, &king_glint_work->flag);
    RotTrans(&king_glint_place_b, (VECTOR *)king_glint_work->second.t, &king_glint_work->flag);
    SetRotMatrix(&king_glint_size);
    SetTransMatrix(&king_glint_work->first);
    battle_packet_pointer = DrawEffectModel(&king_glint_request, BEHIND_ALL, 0, battle_packet_pointer);
    SetTransMatrix(&king_glint_work->second);
    battle_packet_pointer = DrawEffectModel(&king_glint_request, BEHIND_ALL, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_knights 801BAD78 RunKnight13
 * WHAT IT DOES: Moves the king: he rises out of the depth, stands, and strikes once.
 * HOW: For 48 frames he comes up by 12000, grows and gets his colours. For 18 his motion stands still while the two lights shine.
 *      The blow's light starts in frame 110 and the hit falls in frame 112.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight13(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 120, &king_trail);
    }
    if (!battle_paused) {
        if (task->frame == 110) {
            StartEffectTask(RunKnight13Flash);
        }
        if (task->frame == 112) {
            ForEachTarget(knights_targets, 0, 0, ShowKnight13Hit);
            StartKnightSparks(knight);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 48) {
            if (!frame) {
                knight->place.vx = 0;
                knight->place.vz = -5000;
                knight->turn.vy = 0x800;
            }
            amount = EaseKnightsShare((frame << 12) / 48, 0x180);
            knight->place.vy = BETWEEN(10000, -2000, amount);
            knight->fade = 0x1000 - amount;
            knight->size = amount;
        } else {
            frame -= 48;
            if (frame < 18) {
                if (!frame) {
                    knight->place.vy = -2000;
                    knight->fade = 0;
                    knight->size = 0x1000;
                }
                if (frame == 5) {
                    StartEffectTask(RunKnight13Glints);
                }
            } else {
                frame -= 18;
                if (frame >= 54) {
                    task->state = -1;
                    return;
                }
            }
        }
        if (task->frame < 48 || task->frame >= 66) {
            AdvanceKnight(knight);
        }
        task->frame++;
    }
}
