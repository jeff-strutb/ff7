/* The knights who strike with a weapon: the first, the second and the fourth to the sixth. */
#include "knights.h"

extern s32 knight1_distance;
extern s32 knight1_angle;
extern s32 knight4_distance;
extern s32 knight4_angle;
extern HitModel knight1_hit_model;
extern WeaponTrail knight1_trail;
extern EffectWork *knight1_work;
extern HitModel knight2_hit_model;
extern WeaponTrail knight2_trail_a;
extern WeaponTrail knight2_trail_b;
extern PlaceWork *knight2_work;
extern HitModel knight4_hit_model;
extern WeaponTrail knight4_trail;
extern PlaceWork *knight4_work;
extern HitModel knight5_hit_model;
extern WeaponTrail knight5_trail;
extern HitModel knight6_hit_model_a;
extern HitModel knight6_hit_model_b;
extern WeaponTrail knight6_trail;
extern PlaceWork *knight6_work;

/*
 * @routine m_knights 801B6690 ShowKnight1Hit
 * WHAT IT DOES: Starts the model that swells up where the first knight hits a target.
 * HOW: It appears at the place that was noted for the target when the hit began.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight1Hit(s32 actor)
{
    StartKnightHitModel(&knight1_hit_model, &knights_hit_places[actor]);
}

/*
 * @routine m_knights 801B66C4 RunKnight1Hit
 * WHAT IT DOES: Runs the hit of the first knight: a model swells up at every target.
 * HOW: Notes the middle of every target and starts the models, all in one frame.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunKnight1Hit(void)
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
        ForEachTarget(knights_targets, 0, 0, ShowKnight1Hit);
        task->frame++;
        if (task->frame > 0) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801B67C4 RunKnight1
 * WHAT IT DOES: Moves the first knight: it comes round in half a circle, strikes, and goes on round and away.
 * HOW: For thirty frames it grows and gets its colours while it turns upright, for 26 it stands, and for thirty it follows a wider
 *      and flatter circle and fades. The circle lies aslant, 500 above the ground and 10000 before the middle. It hits in frame 50.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
void RunKnight1(void)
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
        StartKnightTrail(knight, 86, &knight1_trail);
    }
    if (!battle_paused) {
        if (task->frame == 50) {
            StartKnightSparks(knight);
            StartEffectTask(RunKnight1Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 30) {
            if (!frame) {
                knight->turnMode = LOOK_FROM_CENTER;
                knight->turn.vx = 0;
                knight->turn.vy = -500;
                knight->turn.vz = 10000;
            }
            amount = EaseKnightsShare((frame << 12) / 30, -0x3D0);
            knight1_distance = 3000;
            knight1_angle = BETWEEN(0, 0x800, amount);
            knight->size = amount;
            knight->fade = 0x1000 - amount;
            knight1_work->scale.vy = 0x1000;
            knight->tilt.vx = knight->tilt.vz = BETWEEN(0x400, 0, amount);
        } else {
            frame -= 30;
            if (frame < 26) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                    knight->tilt.vx = knight->tilt.vz = 0;
                }
                knight1_angle = 0x800;
                knight1_distance = 3000;
                knight1_work->scale.vy = 0x1000;
            } else {
                frame -= 26;
                if (frame < 30) {
                    if (!frame) {
                        knight->turnMode = LOOK_ALONG;
                        knight->turn.vx = -knight->place.vx;
                        knight->turn.vy = -500 - knight->place.vy;
                        knight->turn.vz = 10000 - knight->place.vz;
                    }
                    amount = EaseKnightsShare((frame << 12) / 30, -0x1E0);
                    knight1_angle = BETWEEN(0x800, 0x1000, amount);
                    knight1_distance = BETWEEN(3000, 10000, amount);
                    knight->size = BETWEEN(0x1000, 0, amount);
                    knight->fade = amount;
                    knight1_work->scale.vy = 0x400;
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        knight1_work->turn.vx = -0x300;
        knight1_work->turn.vy = -0x280;
        knight1_work->turn.vz = -0x100;
        RotMatrixYXZ(&knight1_work->turn, &knight1_work->matrix);
        knight1_work->scale.vx = knight1_work->scale.vz = 0x1000;
        ScaleMatrix(&knight1_work->matrix, &knight1_work->scale);
        knight1_work->turn.vx = rcos(knight1_angle) * knight1_distance >> 12;
        knight1_work->turn.vy = rsin(knight1_angle) * knight1_distance >> 12;
        knight1_work->turn.vz = 0;
        ApplyMatrixSV(&knight1_work->matrix, &knight1_work->turn, &knight->place);
        ADD_PLACE(knight->place, 0, -500, 10000);
        AdvanceKnight(knight);
        task->frame++;
    }
}

/*
 * @routine m_knights 801B6B78 ShowKnight2Hit
 * WHAT IT DOES: Starts the model that swells up where the second knight hits a target.
 * HOW: It appears at the place that was noted for the target when the hit began.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight2Hit(s32 actor)
{
    StartKnightHitModel(&knight2_hit_model, &knights_hit_places[actor]);
}

/*
 * @routine m_knights 801B6BAC RunKnight2Hit
 * WHAT IT DOES: Runs the hit of the second knight: a model swells up at every target.
 * HOW: Notes the middle of every target and starts the models, all in one frame.
 * Entry: nothing; the running task counts the frames. Exit: nothing.
 */
void RunKnight2Hit(void)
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
        ForEachTarget(knights_targets, 0, 0, ShowKnight2Hit);
        task->frame++;
        if (task->frame > 0) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_knights 801B6CAC RunKnight2
 * WHAT IT DOES: Moves the second knight: it goes straight through the targets and away.
 * HOW: Its way is a line that lies aslant. For 56 frames it comes nearer, grows and gets its colours, and for 16 it leaves and
 *      fades to white. It hits in frame 50.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
void RunKnight2(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 72, &knight2_trail_a);
        StartKnightTrail(knight, 72, &knight2_trail_b);
    }
    if (!battle_paused) {
        if (task->frame == 50) {
            StartKnightSparks(knight);
            StartEffectTask(RunKnight2Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 56) {
            if (!frame) {
                task->place.vx = 0;
                task->place.vy = 5000;
                task->place.vz = 0;
                knight->turn.vx = 0x480;
                knight->turn.vy = 0x800;
                knight->turn.vz = 0x800;
            }
            if (frame < 40) {
                knight->fade = 0x1000 - EaseKnightsShare((frame << 12) / 40, -0x3D0);
            } else {
                knight->fade = 0;
            }
            part = (frame << 12) / 56;
            knight->size = BETWEEN(0x100, 0x1000, EaseKnightsShare(part, -0x3D0));
            amount = EaseKnightsShare(part, -0x3D0);
            task->place.vy = BETWEEN(5000, -7000, amount);
        } else {
            frame -= 56;
            if (frame < 16) {
                part = (frame << 12) / 16;
                knight->fade = EaseKnightsShare(part, 0x1FF);
                amount = EaseKnightsShare(part, 0x1FF);
                knight->size = BETWEEN(0x1000, 0, amount);
                task->place.vy = BETWEEN(-7000, -15000, EaseKnightsShare(part, 0x1FF));
            } else {
                task->state = -1;
                return;
            }
        }
        knight2_work->place.vx = 0x380;
        knight2_work->place.vy = 0x800;
        knight2_work->place.vz = 0x800;
        RotMatrixYXZ(&knight2_work->place, &knight2_work->matrix);
        ApplyMatrixSV(&knight2_work->matrix, &task->place, &knight->place);
        ADD_PLACE(knight->place, 0, -500, 10000);
        AdvanceKnight(knight);
        task->frame++;
    }
}

/*
 * @routine m_knights 801B7C28 ShowKnight4Hit
 * WHAT IT DOES: Starts the model that swells up where the fourth knight hits a target.
 * HOW: The model appears at the target's middle.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight4Hit(s32 actor)
{
    SVECTOR place;

    GetKnightsTargetPartPlace(actor, battleModels[actor].centerPart, &place);
    StartKnightHitModel(&knight4_hit_model, &place);
}

/*
 * @routine m_knights 801B7C84 RunKnight4
 * WHAT IT DOES: Moves the fourth knight: it comes round in half a circle and then rushes straight through the targets.
 * HOW: For 24 frames it grows and gets its colours on its way round, for six it waits, and for 54 it moves along a line to the
 *      other side. A fade for the last thirty frames is worked out but not used. It hits in frame 52.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight4(void)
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
        StartKnightTrail(knight, 84, &knight4_trail);
    }
    if (!battle_paused) {
        if (task->frame == 52) {
            StartKnightSparks(knight);
            ForEachTarget(knights_targets, 0, 0, ShowKnight4Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 24) {
            if (!frame) {
                knight->turnMode = LOOK_FROM_CENTER;
                knight->turn.vx = 0;
                knight->turn.vy = -1000;
                knight->turn.vz = 10000;
            }
            amount = EaseKnightsShare((frame << 12) / 24, -0x3D0);
            knight4_distance = 3000;
            knight4_angle = BETWEEN(0, -0x800, amount);
            knight->size = amount;
            knight->fade = 0x1000 - amount;
        } else {
            frame -= 24;
            if (frame < 6) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                }
                knight4_angle = -0x800;
                knight4_distance = 3000;
            } else {
                frame -= 6;
                if (frame < 54) {
                    if (!frame) {
                        knight->turnMode = LOOK_ALONG;
                        knight->turn.vx = -knight->place.vx;
                        knight->turn.vy = -1000 - knight->place.vy;
                        knight->turn.vz = 10000 - knight->place.vz;
                    }
                    amount = EaseKnightsShare((frame << 12) / 54, -0x3D0);
                    knight4_angle = -0x800;
                    knight4_distance = BETWEEN(3000, -12000, amount);
                    if (frame >= 25) {
                        amount = EaseKnightsShare(((frame - 24) << 12) / 30, -0x1FF);
                    }
                } else {
                    task->state = -1;
                    return;
                }
            }
        }
        knight4_work->place.vx = 0;
        knight4_work->place.vy = -0x480;
        knight4_work->place.vz = 0;
        RotMatrixYXZ(&knight4_work->place, &knight4_work->matrix);
        knight4_work->place.vx = rcos(knight4_angle) * knight4_distance >> 12;
        knight4_work->place.vy = rsin(knight4_angle) * knight4_distance >> 12;
        knight4_work->place.vz = 0;
        ApplyMatrixSV(&knight4_work->matrix, &knight4_work->place, &knight4_work->place);
        knight->place.vx = knight4_work->place.vx;
        knight->place.vy = knight4_work->place.vy - 1000;
        knight->place.vz = knight4_work->place.vz + 10000;
        AdvanceKnight(knight);
        task->frame++;
    }
}

/*
 * @routine m_knights 801B8014 ShowKnight5Hit
 * WHAT IT DOES: Starts the model that swells up where the fifth knight hits a target.
 * HOW: The model appears at the target's middle.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight5Hit(s32 actor)
{
    SVECTOR place;

    GetKnightsTargetPartPlace(actor, battleModels[actor].centerPart, &place);
    StartKnightHitModel(&knight5_hit_model, &place);
}

/*
 * @routine m_knights 801B8070 RunKnight5
 * WHAT IT DOES: Moves the fifth knight: it comes up from below and flies forward through the targets.
 * HOW: For 15 frames it rises, grows and gets its colours. For 41 it goes from 8000 to 20000 before the middle, and shrinks and
 *      fades in the last 15 of them. It hits in frame 35.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight5(void)
{
    KnightTask *task;
    Knight *knight;
    s32 frame;
    s32 part;
    s32 amount;

    task = (KnightTask *)&effect_tasks[current_effect_task];
    knight = task->knight;
    if (task->frame) {
        DrawKnight(knight);
    } else {
        StartKnightTrail(knight, 56, &knight5_trail);
    }
    if (!battle_paused) {
        if (task->frame == 35) {
            StartKnightSparks(knight);
            ForEachTarget(knights_targets, 0, 0, ShowKnight5Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 15) {
            if (!frame) {
                knight->turn.vy = 0x800;
            }
            part = (frame << 12) / 15;
            knight->size = EaseKnightsShare(part, -0x1FF);
            knight->fade = 0x1000 - part;
            amount = EaseKnightsShare(part, 0x1FF);
            knight->place.vx = 2000;
            knight->place.vy = BETWEEN(5000, 0, amount);
            knight->place.vz = 8000;
        } else {
            frame -= 15;
            if (frame < 41) {
                part = (frame << 12) / 41;
                amount = EaseKnightsShare(part, -0x1FF);
                knight->place.vx = BETWEEN(2000, -1000, amount);
                knight->place.vy = BETWEEN(0, -2000, amount);
                knight->place.vz = BETWEEN(8000, 20000, amount);
                if (frame < 26) {
                    if (!frame) {
                        knight->size = 0x1000;
                        knight->fade = 0;
                    }
                } else {
                    frame -= 26;
                    part = (frame << 12) / 15;
                    amount = EaseKnightsShare(part, -0x1FF);
                    knight->size = BETWEEN(0x1000, 0, amount);
                    knight->fade = amount;
                }
            } else {
                task->state = -1;
                return;
            }
        }
        AdvanceKnight(knight);
        task->frame++;
    }
}

/*
 * @routine m_knights 801B831C ShowKnight6Hit
 * WHAT IT DOES: Starts the two models that swell up where the sixth knight hits a target.
 * HOW: Both models appear at the target's middle.
 * Entry: the actor. Exit: nothing.
 */
void ShowKnight6Hit(s32 actor)
{
    SVECTOR place;

    GetKnightsTargetPartPlace(actor, battleModels[actor].centerPart, &place);
    StartKnightHitModel(&knight6_hit_model_a, &place);
    StartKnightHitModel(&knight6_hit_model_b, &place);
}

/*
 * @routine m_knights 801B8388 RunKnight6
 * WHAT IT DOES: Moves the sixth knight: it runs past the targets along a line.
 * HOW: It goes from 2000 behind the middle of its way to 12000 before it within 48 frames, on a line that lies a little aslant. In
 *      the last 14 it shrinks and fades. It hits in frame 14.
 * Entry: nothing; the running task holds the knight. Exit: the knight's place, turn, size and bones.
 */
s32 RunKnight6(void)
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
        StartKnightTrail(knight, 48, &knight6_trail);
    }
    if (!battle_paused) {
        if (task->frame == 14) {
            StartKnightSparks(knight);
            ForEachTarget(knights_targets, 0, 0, ShowKnight6Hit);
            StartEffectTask(FlashKnightHit);
            ShowKnightDamage();
        }
        frame = task->frame;
        if (frame < 7) {
            if (!frame) {
                knight->turn.vy = 0x900;
            }
        } else {
            frame -= 7;
            if (frame < 27) {
                if (!frame) {
                    knight->size = 0x1000;
                    knight->fade = 0;
                }
            } else {
                frame -= 27;
                if (frame >= 14) {
                    task->state = -1;
                    return;
                }
                amount = EaseKnightsShare((frame << 12) / 14, -0x1FF);
                knight->size = BETWEEN(0x1000, 0x10, amount);
                knight->fade = amount;
            }
        }
        amount = EaseKnightsShare((task->frame << 12) / 48, 0x1C0);
        knight6_work->place.vx = 0x100;
        knight6_work->place.vy = 0x100;
        knight6_work->place.vz = 0;
        RotMatrixYXZ(&knight6_work->place, &knight6_work->matrix);
        knight6_work->place.vx = knight6_work->place.vy = 0;
        knight6_work->place.vz = BETWEEN(-2000, 12000, amount);
        ApplyMatrixSV(&knight6_work->matrix, &knight6_work->place, &knight6_work->place);
        knight->place.vx = knight6_work->place.vx - 1500;
        knight->place.vy = knight6_work->place.vy;
        knight->place.vz = knight6_work->place.vz + 10000;
        AdvanceKnight(knight);
        task->frame++;
    }
}
