/* The effect Quasar: a ball of light rises from the caster, and out of it rays, sparks and rocks fly to the targets. */
#include "quasar.h"

#define BALL_FRAMES 30
#define RAY_COUNT 10
#define TARGET_COUNT 10                 /* places among the actors */

/* The number of the caster's part that the ball comes from. */
#define BALL_PART(actor) battleModels[actor].unk02C[8]

/* The colour the stage fades to, and how far. */
typedef struct {
    u8 red, green, blue;        /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0x1000 is all the way */
} StageFade;

#define STAGE_FADE ((StageFade *)&stage_colour_red)

extern u8 kueisa_textures[];
extern TintedSpriteRequest kueisa_ball_request;
extern s16 kueisa_ball_picture;
extern s16 kueisa_ball_brightness;
extern s16 kueisa_targets;
extern SVECTOR kueisa_aim;

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 side);
extern void BuildDirectionMatrix(SVECTOR *way, MATRIX *matrix);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

extern void KueisaPacketBufferTask(void);

/*
 * @routine m_quasar 801B0F74 RunKueisaBall
 * WHAT IT DOES: Runs the ball of light: it rises for 15 frames, then the ring, the core and ten rays start from it.
 * HOW: Its size goes up and down as it is drawn. When it stands still the way to the targets is worked out, as a matrix and as a distance.
 *      Each ray gets a turn of its own that keeps it above that way, and one of two kinds. After that the ball gets darker.
 * Entry: nothing; the running task has the place. Exit: the program's packet pointer moves on; the task ends after 30 frames.
 */
void RunKueisaBall(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;
    SVECTOR way;
    s16 i;

    task = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&task->place, (rsin(task->frame * 0x300) * 0x800 >> 12) + 0x3000, 0);
    kueisa_ball_request.frame = kueisa_ball_picture;
    kueisa_ball_request.colour.r = kueisa_ball_request.colour.g = kueisa_ball_request.colour.b = kueisa_ball_brightness * 8;
    kueisa_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&kueisa_ball_request, battle_frame->depths, 12, kueisa_packet_pointer);
    if (!battle_paused) {
        if (task->frame < 15) {
            task->place.vy -= 100;
        }
        if (task->frame == 15) {
            kueisa_ball_picture++;
            made = &effect_tasks[StartEffectTask(DrawKueisaRing)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            made->valueD = 0x800;
            made = &effect_tasks[StartEffectTask(DrawKueisaCore)];
            made->place.vx = task->place.vx;
            made->place.vy = task->place.vy;
            made->place.vz = task->place.vz;
            way.vx = kueisa_aim.vx - task->place.vx;
            way.vy = kueisa_aim.vy - task->place.vy;
            way.vz = kueisa_aim.vz - task->place.vz;
            BuildDirectionMatrix(&way, &kueisa_matrix);
            kueisa_distance = SquareRoot0(way.vx * way.vx + way.vy * way.vy + way.vz * way.vz);
            for (i = 0; i < RAY_COUNT; i++) {
                made = &effect_tasks[StartEffectTask(DrawKueisaRay)];
                made->place.vx = task->place.vx;
                made->place.vy = task->place.vy;
                made->place.vz = task->place.vz;
                made->valueD = (kueisa_distance << 12) / 0x7D0;
                made->step.vx = rand() % 0x400 - 0x200;
                made->step.vy = rand() % 0x400 + 0x200;
                made->step.vz = 0x400;
                made->valueC = rand() % 8;
                made->stepC = i % 2;
            }
        }
        if (task->frame > 15) {
            kueisa_ball_brightness--;
        }
        task->frame++;
        if (task->frame == BALL_FRAMES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_quasar 801B1318 RunKueisa
 * WHAT IT DOES: Runs the effect: starts the ball, changes the light of the stage and the screen, and shows the hits.
 * HOW: The stage is faded all the way from the first frame on, and comes back over 20 frames at the end. The screen goes white just before the
 *      core starts, and then comes back. At frame 70 the targets show that they are hit.
 * Entry: nothing; the running task has the place of the ball. Exit: nothing; it ends after 80 frames.
 */
void RunKueisa(void)
{
    MovingEffectTask *task;
    MovingEffectTask *ball;
    MATRIX unusedMatrix;
    SVECTOR unusedTurn;
    VECTOR unusedScale;
    s16 i;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            ball = &effect_tasks[StartEffectTask(RunKueisaBall)];
            ball->place.vx = task->place.vx;
            ball->place.vy = task->place.vy;
            ball->place.vz = task->place.vz;
            STAGE_FADE->level = 0x1000;
        }
        if (task->frame == 13) {
            FadeScreenToWhite(2);
        }
        if (task->frame == 15) {
            FadeScreenFromWhite(15);
        }
        if (task->frame == 70) {
            for (i = 0; i < TARGET_COUNT; i++) {
                if (kueisa_targets >> i & 1) {
                    ShowTargetHit(i);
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

/*
 * @routine m_quasar 801B1470 StartKueisaTask
 * WHAT IT DOES: Starts the effect Quasar.
 * HOW: Starts the task that gives the program its own packet memory, brings in the textures, and starts the task that runs the effect with the
 *      place of the ball. The middle of the targets is kept for the ball.
 * Entry: a bit for each target, the caster. Exit: nothing.
 */
void StartKueisaTask(s32 targets, s32 actor)
{
    StartEffectTask(KueisaPacketBufferTask);
    EffectTexturesLoad(kueisa_textures, 0, 0, 0);
    kueisa_targets = targets;
    GetActorBonePosition(actor, BALL_PART(actor), &effect_tasks[StartEffectTask(RunKueisa)].place);
    GetTargetsCentre(targets, &kueisa_aim);
    PlayBattleSoundAtActor(305, actor, 0);
}
