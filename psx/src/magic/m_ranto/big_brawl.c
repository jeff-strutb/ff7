/* Big Brawl: the attacker jumps from one place to the next round its targets, eight blows in all, in clouds of dust. */
#include "../m_raise/spell_calls.h"

#define BLOWS 8

#define SET_VECTOR(v, x, y, z) (v)->vx = (x), (v)->vy = (y), (v)->vz = (z)
#define COPY_VECTOR(v, from) (v)->vx = (from)->vx, (v)->vy = (from)->vy, (v)->vz = (from)->vz

extern u8 effectTargetList[];
extern LongAnimation big_brawl_dust_animation;
extern SpriteFrameRequest big_brawl_dust_request;
extern s16 big_brawl_blow;
extern s16 big_brawl_blow_frames[];
extern SVECTOR big_brawl_middle;

/*
 * @routine m_ranto 801B0088 DrawBigBrawlDust
 * WHAT IT DOES: Draws one cloud of dust and moves it on.
 * HOW: A sprite that faces the camera, one picture for each frame. It ends with its animation.
 * Entry: nothing; the running task holds place and step. Exit: the battle's packet pointer moves on.
 */
void DrawBigBrawlDust(void)
{
    MovingEffectTask *dust;

    dust = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&dust->place, 0x4000, 0);
    big_brawl_dust_request.frame = dust->frame;
    DRAW_SPRITE(&big_brawl_dust_request, battle_packet_pointer);
    if (!battle_paused) {
        dust->place.vx += dust->step.vx;
        dust->place.vy += dust->step.vy;
        dust->place.vz += dust->step.vz;
        dust->frame++;
        if (dust->frame == big_brawl_dust_animation.frames) {
            dust->state = -1;
        }
    }
}

/*
 * @routine m_ranto 801B0170 DirectBigBrawlTask
 * WHAT IT DOES: Directs Big Brawl frame by frame.
 * HOW: In the frames of a table the attacker is put at a random side of the next target, 1500 from its body, and turned to it; the battle is told of
 *      the blow, and the sound plays. In frames 31 to 70 two clouds of dust a frame start at the attacker and two at random places round the middle
 *      of the targets. The task ends after 80 frames.
 * Entry: nothing; the running task holds the attacker in otherActor. Exit: the attacker's place and turn, the number of blows.
 */
void DirectBigBrawlTask(void)
{
    SVECTOR place;
    SVECTOR spot;
    MovingEffectTask *task;
    MovingEffectTask *dust;
    EffectMessage *message;
    s16 target;
    s16 angle;
    s16 distance;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (big_brawl_blow < BLOWS && task->frame == big_brawl_blow_frames[big_brawl_blow]) {
            target = effectTargetList[big_brawl_blow];
            COPY_VECTOR(&place, &battleModels[target].place);
            angle = rand() % 0x1000;
            distance = battleModels[target].bodyRadius + 1500;
            place.vx += rsin(angle) * distance >> 12;
            spot.vx = place.vx;
            spot.vy = 0;
            place.vz += rcos(angle) * distance >> 12;
            spot.vz = place.vz;
            COPY_VECTOR(&battleModels[task->otherActor].place, &spot);
            SET_VECTOR(&battleModels[task->otherActor].turn, 0, angle, 0);
            message = NewEffectMessage(10);
            message->target = target;
            message->angle = big_brawl_blow;
            PlayBattleSoundAtActor(346, target, 0);
            big_brawl_blow++;
        }
        if (task->frame >= 31 && task->frame < 71) {
            for (i = 0; i < 2; i++) {
                dust = &effect_tasks[StartEffectTask(DrawBigBrawlDust)];
                COPY_VECTOR(&dust->place, &battleModels[task->otherActor].place);
                angle = rand() % 0x1000;
                dust->step.vx = rsin(angle) * 200 >> 12;
                dust->step.vy = -rand() % 100;
                dust->step.vz = rcos(angle) * 200 >> 12;
            }
            for (i = 0; i < 2; i++) {
                dust = &effect_tasks[StartEffectTask(DrawBigBrawlDust)];
                angle = rand() % 0x1000;
                distance = rand() % 4000;
                dust->place.vx = big_brawl_middle.vx + (rsin(angle) * distance >> 12);
                dust->place.vy = 0;
                dust->place.vz = big_brawl_middle.vz + (rcos(angle) * distance >> 12);
                angle = rand() % 0x1000;
                dust->step.vx = rsin(angle) * 100 >> 12;
                dust->step.vy = -rand() % 100;
                dust->step.vz = rcos(angle) * 100 >> 12;
            }
        }
        task->frame++;
        if (task->frame == 80) {
            task->state = -1;
        }
    }
}
