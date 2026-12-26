/* The enemy skill Southern Cross: stars fall in spirals onto the targets and burst. */
#include "../m_hado/attack_effects.h"

#define STARS_FALL_FROM -4000
#define HIT_FRAME 70

/* The task of a star, and of the light that shows a hit. */
typedef struct {
    s16 state;                  /* 00: -1 ends the task */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04: for a star the middle of its spiral */
    u8 unk0C[8];                /* 0C */
    s16 angle;                  /* 14 */
    s16 kind;                   /* 16: of a hit which pictures it has, of a star which way it goes round */
    s16 radius;                 /* 18 */
    u8 unk1A[6];                /* 1A */
} CrossTask;

#define CROSS_TASK(number) ((CrossTask *)&effect_tasks[number])
#define CROSS_DRAW_TASK(number) ((CrossTask *)&drawTasks[number])

extern SpriteFrameRequest southern_cross_hit_request;
extern LongAnimation *southern_cross_hit_animations[];
extern SVECTOR southern_cross_centre;
extern s16 southern_cross_targets;

extern void DrawSouthernCrossStar(void);
extern void DrawSouthernCrossBigStar(void);

/*
 * @routine m_southern 801B008C DrawSouthernCrossHit
 * WHAT IT DOES: Draws one light that shows where the Southern Cross hits.
 * HOW: There are six kinds, each with its own pictures. The first is drawn at its own size, the others twice as large.
 * Entry: nothing; the running draw task is the light. Exit: the packet pointer moves on.
 */
void DrawSouthernCrossHit(void)
{
    CrossTask *hit;
    SVECTOR *place;
    s32 size;

    size = 0x2000;
    hit = CROSS_DRAW_TASK(currentDrawTask);
    place = &hit->place;
    if (hit->kind == 0) {
        size = 0x1000;
    }
    PlaceScaledBillboard(place, size, 0);
    southern_cross_hit_request.frame = hit->frame;
    southern_cross_hit_request.animation = (SpriteAnimation *)southern_cross_hit_animations[hit->kind];
    battle_packet_pointer = DrawEffectSpriteFrame(&southern_cross_hit_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        hit->frame++;
        if (hit->frame == southern_cross_hit_animations[hit->kind]->frames) {
            hit->state = -1;
        }
    }
}

/*
 * @routine m_southern 801B06FC RunSouthernCross
 * WHAT IT DOES: Runs the Southern Cross: starts everything that is seen of it, each in its frame.
 * HOW: For 30 frames two stars in each, one for each way round; from frame 15 on a large star in every second frame as well. All fall from 4000
 *      above the middle of the targets, at any distance up to 4000 from it. In frames 21 to 59 a small light at each target. All targets are hit in
 *      frame 70, and in frames 69 and 72 two large lights burst at each. In frame 80 the stage gets its light back and the task ends.
 * Entry: nothing; the running task counts the frames. Exit: new tasks.
 */
void RunSouthernCross(void)
{
    SVECTOR unused;             /* never used; the original keeps room for it */
    CrossTask *task;
    CrossTask *made;
    s16 i;

    task = CROSS_TASK(current_effect_task);
    if (!battle_paused) {
        if (task->frame >= 0 && task->frame < 30) {
            for (i = 0; i < 2; i++) {
                made = CROSS_TASK(StartEffectTask(DrawSouthernCrossStar));
                made->place.vx = southern_cross_centre.vx;
                made->place.vy = STARS_FALL_FROM;
                made->place.vz = southern_cross_centre.vz;
                made->angle = rand() % 0x1000;
                made->radius = rand() % 4000;
                made->kind = i;
            }
        }
        if (task->frame >= 15 && task->frame < 30 && !(task->frame % 2)) {
            made = CROSS_TASK(StartEffectTask(DrawSouthernCrossBigStar));
            made->place.vx = southern_cross_centre.vx;
            made->place.vy = STARS_FALL_FROM;
            made->place.vz = southern_cross_centre.vz;
            made->angle = rand() % 0x1000;
            made->radius = rand() % 4000;
            made->kind = rand() & 1;
        }
        if (task->frame > 20 && task->frame < 60) {
            for (i = 0; i < ACTORS; i++) {
                if (southern_cross_targets & 1 << i) {
                    made = CROSS_DRAW_TASK(StartDrawTask(DrawSouthernCrossHit));
                    GetActorBonePosition(i, battleModels[i].centerPart, &made->place);
                    made->place.vx += rand() % 1000 - 500;
                    made->place.vy += rand() % 1000 - 500;
                    made->place.vz += rand() % 1000 - 500;
                    made->kind = 0;
                }
            }
        }
        if (task->frame == HIT_FRAME) {
            for (i = 0; i < ACTORS; i++) {
                if (southern_cross_targets & 1 << i) {
                    ShowTargetHit(i);
                }
            }
            PlayBattleSoundAtActor(250, -1, 64);
        }
        if (task->frame > 66 && task->frame < 74 && !(task->frame % 3)) {
            for (i = 0; i < ACTORS; i++) {
                if (southern_cross_targets & 1 << i) {
                    made = CROSS_DRAW_TASK(StartDrawTask(DrawSouthernCrossHit));
                    GetActorBonePosition(i, battleModels[i].centerPart, &made->place);
                    made->place.vx += rand() % 1400 - 700;
                    made->place.vy += rand() % 1400 - 700;
                    made->place.vz += rand() % 1400 - 700;
                    made->kind = 5;
                    made = CROSS_DRAW_TASK(StartDrawTask(DrawSouthernCrossHit));
                    GetActorBonePosition(i, battleModels[i].centerPart, &made->place);
                    made->place.vx += rand() % 600 - 300;
                    made->place.vy += rand() % 600 - 300;
                    made->place.vz += rand() % 600 - 300;
                    made->kind = rand() % 4 + 1;
                }
            }
        }
        task->frame++;
        if (task->frame == 80) {
            FadeStageBrightness(0, 20);
            task->state = -1;
        }
    }
}
