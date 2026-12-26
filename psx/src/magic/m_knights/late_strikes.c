/* The later knights who strike with a weapon: the eighth, and the tenth to the twelfth. */
#include "knights.h"

extern HitModel knight8_hit_model;
extern WeaponTrail knight8_trail_a;
extern WeaponTrail knight8_trail_b;
extern SVECTOR knight8_line_turn;
extern EffectWork *knight8_work;
extern HitModel knight10_hit_model;
extern SVECTOR knight10_circle_turn;
extern WeaponTrail knight10_trail_a;
extern WeaponTrail knight10_trail_b;
extern EffectWork *knight10_work;
extern HitModel knight11_hit_model_a;
extern HitModel knight11_hit_model_b;
extern HitModel knight11_place_model;
extern SVECTOR knight11_model_place;
extern WeaponTrail knight11_trail;
extern SVECTOR *knight11_work;
extern HitModel knight12_hit_model_a;
extern HitModel knight12_hit_model_b;
extern SVECTOR knight12_circle_turn;
extern WeaponTrail knight12_trail;
extern EffectWork *knight12_work;

/*
 * @routine m_knights 801B8D7C ShowKnight8Hit
 * WHAT IT DOES: Starts the model that swells up where the eighth knight hits a target.
 * HOW: It appears at the place that was noted for the target when the hit began.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight8Hit(s32 actor)
{
    StartKnightHitModel(&knight8_hit_model, &knights_hit_places[actor]);
}

/*
 * @routine m_knights 801B8DB0 RunKnight8Hit
 * WHAT IT DOES: Runs the hit of the eighth knight: a model swells up at every target.
 * HOW: Notes the middle of every target and starts the models, all in one frame.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunKnight8Hit(void)
{
    MovingEffectTask *task;
    s32 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            for (i = 0; i < TARGET_COUNT; i++) {
                if (knights_targets >> i & 1) {
                    GetKnightsTargetPartPlace(i, battleModels[i].centerPart, &knights_hit_places[i]);
                }
            }
        }
        ForEachTarget(knights_targets, 0, 0, ShowKnight8Hit);
        task->frame++;
        if (task->frame > 0) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801B8EB0 RunKnight8
 * WHAT IT DOES: Moves the eighth knight: it rushes along a line, in front of the camera.
 * HOW: The line lies aslant. In 37 frames the knight goes 15000 along it, and grows and gets its colours in the first 12; in 14
 *      more it goes on for 10000 and fades. The two trails begin in frame 5, and it hits in frame 26.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight8(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 distance;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        knight->flags |= IN_CAMERA_SPACE;
    }
    if (task->frame == 5) {
        StartKnightTrail(knight, 46, &knight8_trail_a);
        StartKnightTrail(knight, 46, &knight8_trail_b);
    }
    if (!battle_paused) {
        if (task->frame == 26) {
            StartKnightSparks(knight);
            StartEffectTask(RunKnight8Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 37) {
            part = (frame << 12) / 37;
            amount = EaseKnightsShare(part, -0x3D0);
            distance = BETWEEN(10000, -5000, amount);
            if (frame < 12) {
                if (!frame) {
                    knight->turn.vx = 0x200;
                }
                part = (frame << 12) / 12;
                amount = EaseKnightsShare(part, -0x1FF);
                knight->size = amount;
                knight->fade = 0x1000 - amount;
            } else {
                frame -= 12;
                if (frame < 25) {
                    if (!frame) {
                        knight->size = 0x1000;
                        knight->fade = 0;
                    }
                }
            }
        } else {
            frame -= 37;
            if (frame >= 14) {
                task->state = -1;
                return;
            }
            part = (frame << 12) / 14;
            amount = EaseKnightsShare(part, -0x1FF);
            knight->size = BETWEEN(0x1000, 0, amount);
            knight->fade = amount;
            amount = EaseKnightsShare(part, 0x3FF);
            distance = BETWEEN(-5000, -15000, amount);
        }
        RotMatrixYXZ(&knight8_line_turn, &knight8_work->matrix);
        knight8_work->turn.vx = 0;
        knight8_work->turn.vy = 0;
        knight8_work->turn.vz = distance;
        ApplyMatrixSV(&knight8_work->matrix, &knight8_work->turn, &knight8_work->turn);
        knight->place.vx = knight8_work->turn.vx;
        knight->place.vy = knight8_work->turn.vy - 500;
        knight->place.vz = knight8_work->turn.vz + 10000;
        AdvanceKnight(knight);
        task->frame++;
    }
}

/*
 * @routine m_knights 801B9DF0 ShowKnight10Hit
 * WHAT IT DOES: Starts the model that swells up where the tenth knight hits a target.
 * HOW: The model appears at the target's middle.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight10Hit(s32 actor)
{
    SVECTOR place;

    GetKnightsTargetPartPlace(actor, battleModels[actor].centerPart, &place);
    StartKnightHitModel(&knight10_hit_model, &place);
}

/*
 * @routine m_knights 801B9E4C RunKnight10
 * WHAT IT DOES: Moves the tenth knight: it comes round, turns to the targets, and rushes through them.
 * HOW: For 25 frames it grows and gets its colours on part of a circle, for ten it turns, and for 41 it moves straight on by 14000,
 *      and fades in the last 15. It hits in frame 51.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight10(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 angle;
    s32 distance;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 76, &knight10_trail_a);
        StartKnightTrail(knight, 76, &knight10_trail_b);
    }
    if (!battle_paused) {
        if (task->frame == 51) {
            StartKnightSparks(knight);
            ForEachTarget(knights_targets, 0, 0, ShowKnight10Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 25) {
            if (!frame) {
                knight->turn.vx = -0x400;
                knight->turn.vy = 0;
                knight->turn.vz = 0x800;
            }
            part = (frame << 12) / 25;
            amount = EaseKnightsShare(part, 0x2F0);
            angle = BETWEEN(0x200, 0x800, amount);
            distance = BETWEEN(5000, 4000, amount);
            amount = EaseKnightsShare(part, -0x1FF);
            knight->size = BETWEEN(8, 0x1000, amount);
            knight->fade = 0x1000 - amount;
        } else {
            frame -= 25;
            if (frame < 10) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                }
                angle = 0x800;
                distance = 4000;
                part = (frame << 12) / 10;
                knight->turn.vx = BETWEEN(-0x400, -0x800, EaseKnightsShare(part, 0x2FF));
            } else {
                frame -= 10;
                if (frame < 41) {
                    if (!frame) {
                        knight->turn.vx = -0x800;
                    }
                    part = (frame << 12) / 41;
                    amount = EaseKnightsShare(part, -0x2F0);
                    angle = 0x800;
                    distance = BETWEEN(4000, -10000, amount);
                    if (frame >= 27) {
                        part = ((frame - 26) << 12) / 15;
                        amount = EaseKnightsShare(part, -0x1FF);
                        knight->size = BETWEEN(0x1000, 8, amount);
                        knight->fade = amount;
                    }
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        RotMatrixYXZ(&knight10_circle_turn, &knight10_work->matrix);
        knight10_work->turn.vx = rcos(angle) * distance >> 12;
        knight10_work->turn.vy = rsin(angle) * distance >> 12;
        knight10_work->turn.vz = 0;
        knight10_work->scale.vx = knight10_work->scale.vz = 0x1000;
        knight10_work->scale.vy = 0x1000;
        ScaleMatrix(&knight10_work->matrix, &knight10_work->scale);
        ApplyMatrixSV(&knight10_work->matrix, &knight10_work->turn, &knight10_work->turn);
        knight->place.vx = knight10_work->turn.vx;
        knight->place.vy = knight10_work->turn.vy;
        knight->place.vz = knight10_work->turn.vz + 10000;
        AdvanceKnight(knight);
        task->frame++;
    }
}

/*
 * @routine m_knights 801BA230 ShowKnight11Hit
 * WHAT IT DOES: Starts the two models that swell up where the eleventh knight hits a target.
 * HOW: Both models appear at the target's middle.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight11Hit(s32 actor)
{
    SVECTOR place;

    GetKnightsTargetPartPlace(actor, battleModels[actor].centerPart, &place);
    StartKnightHitModel(&knight11_hit_model_a, &place);
    StartKnightHitModel(&knight11_hit_model_b, &place);
}

/*
 * @routine m_knights 801BA29C StartKnight11Hit
 * WHAT IT DOES: Starts all models of the eleventh knight's hit.
 * HOW: One appears at a place of its own, and two at every target.
 * Entry: nothing. Exit: nothing.
 */
void StartKnight11Hit(void)
{
    StartKnightHitModel(&knight11_place_model, &knight11_model_place);
    ForEachTarget(knights_targets, 0, 0, ShowKnight11Hit);
}

/*
 * @routine m_knights 801BA2E8 RunKnight11
 * WHAT IT DOES: Moves the eleventh knight: it rises from below, strikes, and goes up.
 * HOW: For 18 frames it rises, grows and gets its colours, for 38 it stands, and for 16 it rises by 9000 and fades. It hits in
 *      frame 56.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight11(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 part;
    s32 amount;
    s32 risen;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 72, &knight11_trail);
    }
    if (!battle_paused) {
        if (task->frame == 56) {
            StartKnightSparks(knight);
            StartKnight11Hit();
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 18) {
            part = (frame << 12) / 18;
            amount = EaseKnightsShare(part, 0x3D0);
            knight11_work->vx = 0;
            knight11_work->vy = BETWEEN(5000, -1000, amount);
            knight11_work->vz = 3000;
            amount = EaseKnightsShare(part, 0x3D0);
            knight->size = BETWEEN(8, 0x1000, amount);
            knight->fade = 0x1000 - amount;
        } else {
            frame -= 18;
            if (frame < 38) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                }
                knight11_work->vx = 0;
                knight11_work->vy = -1000;
                knight11_work->vz = 3000;
            } else {
                frame -= 38;
                if (frame < 16) {
                    part = (frame << 12) / 16;
                    risen = EaseKnightsShare(part, -0x3D0);
                    knight11_work->vx = 0;
                    knight11_work->vy = BETWEEN(-1000, -10000, risen);
                    knight11_work->vz = 3000;
                    amount = EaseKnightsShare(part, -0x3D0);
                    knight->size = BETWEEN(0x1000, 8, amount);
                    knight->fade = amount;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        knight->place.vx = knight11_work->vx;
        knight->place.vy = knight11_work->vy;
        knight->place.vz = knight11_work->vz + 10000;
        AdvanceKnight(knight);
        task->frame++;
    }
}

/*
 * @routine m_knights 801BA598 ShowKnight12Hit
 * WHAT IT DOES: Starts the two models that swell up where the twelfth knight hits a target.
 * HOW: Both models appear at the target's middle.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight12Hit(s32 actor)
{
    SVECTOR place;

    GetKnightsTargetPartPlace(actor, battleModels[actor].centerPart, &place);
    StartKnightHitModel(&knight12_hit_model_a, &place);
    StartKnightHitModel(&knight12_hit_model_b, &place);
}

/*
 * @routine m_knights 801BA604 RunKnight12
 * WHAT IT DOES: Moves the twelfth knight: it comes round in half a circle and rushes through the targets.
 * HOW: For thirty frames it grows and gets its colours on its way round while it turns upright, for 11 it stands, and for thirty it
 *      moves straight on by 15000. It hits in frame 56.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight12(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 angle;
    s32 distance;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 71, &knight12_trail);
    }
    if (!battle_paused) {
        if (task->frame == 56) {
            StartKnightSparks(knight);
            ForEachTarget(knights_targets, 0, 0, ShowKnight12Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 30) {
            if (!frame) {
                knight->turnMode = LOOK_FROM_CENTER;
                knight->turn.vx = 0;
                knight->turn.vy = 0;
                knight->turn.vz = 15000;
            }
            part = (frame << 12) / 30;
            amount = EaseKnightsShare(part, -0x2F0);
            distance = 5000;
            angle = BETWEEN(0, 0x800, amount);
            knight->tilt.vx = knight->tilt.vz = BETWEEN(0x400, 0, amount);
            amount = EaseKnightsShare(part, -0x2F0);
            knight->size = BETWEEN(8, 0x1000, amount);
            knight->fade = 0x1000 - amount;
        } else {
            frame -= 30;
            if (frame < 11) {
                if (!frame) {
                    knight->turnMode = LOOK_ALONG;
                    knight->size = 0x1000;
                    knight->tilt.vx = knight->tilt.vz = 0;
                    knight->fade = 0;
                    knight->turn.vx = -knight->place.vx;
                    knight->turn.vy = -knight->place.vy;
                    knight->turn.vz = 15000 - knight->place.vz;
                }
                angle = 0x800;
                distance = 5000;
            } else {
                frame -= 11;
                if (frame < 30) {
                    part = (frame << 12) / 30;
                    amount = EaseKnightsShare(part, -0x3F0);
                    angle = 0x800;
                    distance = BETWEEN(5000, -10000, amount);
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        RotMatrixYXZ(&knight12_circle_turn, &knight12_work->matrix);
        knight12_work->turn.vx = rcos(angle) * distance >> 12;
        knight12_work->turn.vy = rsin(angle) * distance >> 12;
        knight12_work->turn.vz = 0;
        knight12_work->scale.vx = knight12_work->scale.vz = 0x1000;
        knight12_work->scale.vy = 0x800;
        ScaleMatrix(&knight12_work->matrix, &knight12_work->scale);
        ApplyMatrixSV(&knight12_work->matrix, &knight12_work->turn, &knight12_work->turn);
        knight->place.vx = knight12_work->turn.vx;
        knight->place.vy = knight12_work->turn.vy;
        knight->place.vz = knight12_work->turn.vz + 15000;
        AdvanceKnight(knight);
        task->frame++;
    }
}
