/* Fascination, Bewildered and L2 Confu: a heart flies to the target, strews glitter and spins down on it. */
#include "../effect_more.h"

#define HIT_MARKS 16
#define SOUND_IN_THE_MIDDLE 64

/* The head of an animated sprite's data, with the number of its pictures as a whole word. */
typedef struct {
    u8 unk00[4];                /* 00 */
    s32 frames;                 /* 04 */
} LongAnimation;

/* A SpriteFrameRequest for such data. */
typedef struct {
    LongAnimation *animation;   /* 00 */
    u32 colour;                 /* 04: and the kind of the packets */
    s16 frame;                  /* 08 */
    s16 palette;                /* 0A */
} LongSpriteRequest;

#define DRAW_SPRITE(request) \
    fascination_packet_pointer = DrawEffectSpriteFrame((SpriteFrameRequest *)&(request), battle_frame->depths, 12, fascination_packet_pointer)

extern u8 fascination_textures[];
extern s32 fascination_halo_model[];
extern s32 fascination_hit_mark_frames;
extern LongSpriteRequest fascination_hit_mark_request;
extern LongSpriteRequest fascination_glitter_request;
extern LongAnimation *fascination_glitter_animations[];
extern LongSpriteRequest fascination_falling_glitter_request;
extern LongAnimation *fascination_falling_glitter_animations[];
extern ModelDrawRequest fascination_heart_request;
extern s32 *fascination_heart_models[];
extern s16 fascination_unused_level;
extern s16 fascination_glitter_angle;
extern void *fascination_packet_pointer;

extern s32 ratan2(s32 y, s32 x);

extern void PlayBattleSoundAtActor(s32 sound, s32 actor, s32 volume);
extern void ForEachTarget(s32 targets, s32 attacker, s32 pause, void (*start)());

extern void EndFascinationEffect(void);
extern void StartFascinationAtTarget(s32 target, s32 attacker);

/*
 * @routine m_yu_waku 801B00B0 DrawFascinationHitMark
 * WHAT IT DOES: Draws one mark that flies off the target.
 * HOW: A sprite in its normal size that faces the camera. It loses an eighth of its speed in each frame and ends after its last picture. Nothing
 *      moves while the battle is paused.
 * Entry: nothing; the running task is the mark. Exit: the packet pointer moves on.
 */
void DrawFascinationHitMark(void)
{
    MovingEffectTask *mark;

    mark = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&mark->place, 0x1000, 0);
    fascination_hit_mark_request.frame = mark->frame;
    DRAW_SPRITE(fascination_hit_mark_request);
    if (!battle_paused) {
        mark->place.vx += mark->step.vx;
        mark->place.vy += mark->step.vy;
        mark->place.vz += mark->step.vz;
        mark->step.vx -= mark->step.vx / 8;
        mark->step.vy -= mark->step.vy / 8;
        mark->step.vz -= mark->step.vz / 8;
        mark->frame++;
        if (mark->frame == fascination_hit_mark_frames) {
            mark->state = -1;
        }
    }
}

/*
 * @routine m_yu_waku 801B01EC DrawFascinationGlitter
 * WHAT IT DOES: Draws one piece of glitter that floats behind the heart.
 * HOW: A sprite of one of four kinds that faces the camera at twice its size. It bobs up and down by up to 50 units a frame and ends when its
 *      pictures have run twice. Nothing moves while the battle is paused.
 * Entry: nothing; the running task has the kind in stepC and the place on the wave in stepD. Exit: the packet pointer moves on.
 */
void DrawFascinationGlitter(void)
{
    MovingEffectTask *glitter;

    glitter = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&glitter->place, 0x2000, 0);
    fascination_glitter_request.frame = glitter->frame % fascination_glitter_animations[glitter->stepC]->frames;
    fascination_glitter_request.animation = fascination_glitter_animations[glitter->stepC];
    DRAW_SPRITE(fascination_glitter_request);
    if (!battle_paused) {
        glitter->stepD++;
        glitter->place.vy += rsin(glitter->stepD * 512) * 50 >> 12;
        glitter->frame++;
        if (glitter->frame == fascination_glitter_animations[glitter->stepC]->frames * 2) {
            glitter->state = -1;
        }
    }
}

/*
 * @routine m_yu_waku 801B0370 DrawFascinationFallingGlitter
 * WHAT IT DOES: Draws one piece of glitter that falls from the heart.
 * HOW: A sprite of one of four kinds that faces the camera at twice its size. It falls by 180 a frame and ends after its last picture. Nothing moves
 *      while the battle is paused.
 * Entry: nothing; the running task has the kind in stepC. Exit: the packet pointer moves on.
 */
void DrawFascinationFallingGlitter(void)
{
    MovingEffectTask *glitter;

    glitter = &effect_tasks[current_effect_task];
    PlaceScaledBillboard(&glitter->place, 0x2000, 0);
    fascination_falling_glitter_request.frame = glitter->frame;
    fascination_falling_glitter_request.animation = fascination_falling_glitter_animations[glitter->stepC];
    DRAW_SPRITE(fascination_falling_glitter_request);
    if (!battle_paused) {
        glitter->place.vy += 180;
        glitter->frame++;
        if (glitter->frame == fascination_falling_glitter_animations[glitter->stepC]->frames) {
            glitter->state = -1;
        }
    }
}

/*
 * @routine m_yu_waku 801B046C RunFascinationHeart
 * WHAT IT DOES: Moves and draws the heart with its halo and strews the glitter.
 * HOW: The halo is 2.25 times the size of the heart. The heart takes the next of its seven forms in each frame. For 20 frames it flies to the place
 *      above the target, sways once from side to side by 1024 units and turns by 128 a frame, and strews two pieces of glitter a frame around
 *      itself. Then for 20 frames it spins by 512 a frame, sinks by 40, shrinks by 200 of 4096 and lets two pieces of glitter a frame fall from its
 *      edge. It ends after 40 frames. Nothing moves while the battle is paused.
 * Entry: nothing; the running task has the turn in stepC, the size in valueD and the place on the way in stepD. Exit: the packet pointer moves on.
 */
void RunFascinationHeart(void)
{
    MATRIX matrix;
    MATRIX viewMatrix;
    VECTOR scale;
    SVECTOR turn;
    MovingEffectTask *heart;
    MovingEffectTask *glitter;
    s16 i;

    heart = &effect_tasks[current_effect_task];
    scale.vx = scale.vy = scale.vz = heart->valueD * 18 >> 3;
    turn.vx = -0x400;
    turn.vy = heart->stepC;
    turn.vz = 0;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = heart->place.vx + (rsin((heart->stepD << 12) / 20) >> 2);
    matrix.t[1] = heart->place.vy;
    matrix.t[2] = heart->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    SetFarColor(0, 0, 0);
    fascination_heart_request.flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
    fascination_heart_request.model = fascination_halo_model;
    fascination_packet_pointer = DrawEffectModel(&fascination_heart_request, battle_frame->depths, 12, fascination_packet_pointer);
    scale.vx = scale.vy = scale.vz = heart->valueD;
    RotMatrixYXZ(&turn, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = heart->place.vx + (rsin((heart->stepD << 12) / 20) >> 2);
    matrix.t[1] = heart->place.vy;
    matrix.t[2] = heart->place.vz;
    CompMatrix(&battle_camera_matrix, &matrix, &viewMatrix);
    SetRotMatrix(&viewMatrix);
    SetTransMatrix(&viewMatrix);
    fascination_heart_request.flags = DRAW_OWN_SHADE;
    fascination_heart_request.model = fascination_heart_models[heart->frame % 7];
    fascination_packet_pointer = DrawEffectModel(&fascination_heart_request, battle_frame->depths, 12, fascination_packet_pointer);
    if (!battle_paused) {
        if (heart->frame < 20) {
            heart->stepC += 128;
            heart->stepD++;
            heart->place.vx += heart->step.vx;
            heart->place.vz += heart->step.vz;
            for (i = 0; i < 2; i++) {
                glitter = &effect_tasks[StartEffectTask(DrawFascinationGlitter)];
                glitter->place.vx = heart->place.vx + rand() % 400 - 200;
                glitter->place.vy = heart->place.vy + rand() % 400 - 200;
                glitter->place.vz = heart->place.vz + rand() % 400 - 200;
                glitter->stepC = rand() % 4;
                glitter->stepD = rand();
            }
        }
        if (heart->frame >= 20) {
            heart->stepC += 512;
            heart->place.vy += 40;
            heart->valueD -= 200;
            for (i = 0; i < 2; i++) {
                glitter = &effect_tasks[StartEffectTask(DrawFascinationFallingGlitter)];
                fascination_glitter_angle = rand() % 0x1000;
                glitter->place.vx = heart->place.vx + (rsin(fascination_glitter_angle) * heart->valueD / 12 >> 12);
                glitter->place.vz = heart->place.vz + (rcos(fascination_glitter_angle) * heart->valueD / 12 >> 12);
                glitter->place.vy = heart->place.vy + rand() % 200 - 100;
                glitter->stepC = rand() % 4;
            }
        }
        heart->frame++;
        if (heart->frame == 40) {
            heart->state = -1;
        }
    }
}

/*
 * @routine m_yu_waku 801B0A48 RunFascination
 * WHAT IT DOES: Runs the attack on one target: the heart, the hit and its marks.
 * HOW: On the first frame the heart starts over the attacker, 1600 units above the ground, and is given a twentieth of the way to the target for a
 *      frame. On frame 40 sixteen marks fly off the target in all directions, and the target shows its hit. A level goes up for 8 frames and down
 *      again after frame 52, but nothing reads it. Ends on frame 60. Halts while the battle is paused.
 * Entry: nothing; the running task has the middle of the attacker in place, that of the target in step and its number in target. Exit: nothing.
 */
void RunFascination(void)
{
    SVECTOR turn;
    SVECTOR spare;              /* never used; the original keeps room for it */
    SVECTOR outward;
    MATRIX matrix;
    MovingEffectTask *spell;
    MovingEffectTask *started;
    s16 i;

    spell = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (spell->frame == 0) {
            started = &effect_tasks[StartEffectTask(RunFascinationHeart)];
            started->place.vx = spell->place.vx;
            started->place.vy = spell->place.vy;
            started->place.vz = spell->place.vz;
            started->stepC = started->stepD = 0;
            started->valueD = 0x1000;
            started->valueC = ratan2(spell->step.vx - spell->place.vx, spell->step.vz - spell->place.vz);
            started->place.vy = -1600;
            started->step.vx = (spell->step.vx - spell->place.vx) / 20;
            started->step.vy = 0;
            started->step.vz = (spell->step.vz - spell->place.vz) / 20;
        }
        if (spell->frame == 40) {
            for (i = 0; i < HIT_MARKS; i++) {
                started = &effect_tasks[StartEffectTask(DrawFascinationHitMark)];
                GetActorBonePosition(spell->target, battleModels[spell->target].centerPart, &started->place);
                outward.vx = 0;
                outward.vy = 0;
                outward.vz = 80;
                turn.vx = i * 256;
                turn.vy = rand();
                turn.vz = 0;
                RotMatrixYXZ(&turn, &matrix);
                ApplyMatrixSV(&matrix, &outward, &started->step);
                started->place.vx += started->step.vx * 4;
                started->place.vy += started->step.vy * 4;
                started->place.vz += started->step.vz * 4;
            }
            ShowTargetHit(spell->target);
        }
        if (spell->frame < 8) {
            fascination_unused_level += 6;
        }
        if (spell->frame > 52) {
            fascination_unused_level -= 6;
        }
        spell->frame++;
        if (spell->frame == 60) {
            spell->state = -1;
        }
    }
}

/*
 * @routine m_yu_waku 801B0DC8 StartFascinationOnTargets
 * WHAT IT DOES: Starts a heart for each target, with the sound, and makes the stage violet.
 * HOW: A task that ends the effect starts first, and the textures are loaded. The targets follow each other after four frames. The stage goes to
 *      violet over 10 frames.
 * Entry: the mask of the targets, the actor that attacks. Exit: the colour of the stage is set.
 */
void StartFascinationOnTargets(s32 targets, s32 attacker)
{
    StartEffectTask(EndFascinationEffect);
    EffectTexturesLoad(fascination_textures, 0, 0, 0);
    ForEachTarget(targets, attacker, 4, StartFascinationAtTarget);
    PlayBattleSoundAtActor(125, attacker, SOUND_IN_THE_MIDDLE);
    stage_colour_red = 64;
    stage_colour_green = 32;
    stage_colour_blue = 96;
    FadeStageBrightness(0x1000, 10);
}
