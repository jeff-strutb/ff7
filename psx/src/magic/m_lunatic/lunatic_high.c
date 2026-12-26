/* The limit break Lunatic High: two rings of light and dust that is thrown out stand around every target, under a yellow stage. */
#include "../m_raise/spell_calls.h"

#define DUST_PIECES 100

/* ModelDrawRequest.texturePage: beside the page's own number */
#define PAGE_HALF_CLEAR 0x20

typedef struct {
    s16 state;                  /* 00: 0 free */
    s16 frame;                  /* 02 */
    SVECTOR place;              /* 04 */
    SVECTOR step;               /* 0C */
    s16 unk14;                  /* 14 */
    s16 size;                   /* 16 */
} DustPiece;

/* The colour the stage goes to and how far. */
typedef struct {
    u8 r, g, b;                 /* 00 */
    u8 unk03;                   /* 03 */
    s16 level;                  /* 04: 0 the stage as it is, 0x1000 only the colour */
} StageColour;

#define STAGE ((StageColour *)&stage_colour_red)

extern s32 lunatic_high_outer_ring_model[];
extern s32 lunatic_high_inner_ring_model[];
extern TintedSpriteRequest lunatic_high_dust_request;
extern TintedSpriteRequest lunatic_high_lone_dust_request;
extern void *lunatic_high_packet_pointer;
extern s32 lunatic_high_targets;
extern DustPiece lunatic_high_dust[][DUST_PIECES];

/*
 * @routine m_lunatic 801B007C UpdateLunaticHighDust
 * WHAT IT DOES: Draws and moves the dust around one target.
 * HOW: Every piece goes outwards, slower and slower, and upwards, and lives for 15 frames. In the first 19 frames five new ones start at random
 *      places of a circle around the target, as long as there is a free one. The task ends after frame 35. While the battle is paused the dust is
 *      drawn but does not move.
 * Entry: nothing; the running task holds the place, the circle's size in step.vx and the target in valueC. Exit: the packet pointer moves on.
 */
void UpdateLunaticHighDust(void)
{
    MovingEffectTask *task;
    DustPiece *dust;
    s32 i;
    s32 at;
    s32 size;
    s32 angle;                  /* later a part of the size */
    s32 length;

    task = &effect_tasks[current_effect_task];
    dust = lunatic_high_dust[task->valueC];
    for (i = 0; i < DUST_PIECES; i++) {
        if (dust[i].state) {
            lunatic_high_dust_request.frame = dust[i].frame;
            PlaceScaledBillboard(&dust[i].place, dust[i].size, -(dust[i].size >> 3));
            DRAW_SPRITE(&lunatic_high_dust_request, lunatic_high_packet_pointer);
            if (!battle_paused) {
                dust[i].place.vx += dust[i].step.vx;
                dust[i].place.vy += dust[i].step.vy;
                dust[i].place.vz += dust[i].step.vz;
                dust[i].step.vx -= dust[i].step.vx >> 3;
                dust[i].step.vz -= dust[i].step.vz >> 3;
                if (dust[i].frame >= 15) {
                    dust[i].state = 0;
                }
                dust[i].frame++;
            }
        }
    }
    if (battle_paused) {
        return;
    }
    if (task->frame >= 35) {
        task->state = -1;
    }
    if (task->frame < 19) {
        size = 3520;
        for (i = 0; i < 5; i++) {
            for (at = 0; at < DUST_PIECES && dust[at].state; at++) {
            }
            if (at >= DUST_PIECES) {
                break;
            }
            dust[at].state = 1;
            dust[at].frame = 0;
            angle = rand() % 0x1000;
            length = task->step.vx / 3 * 2 + rand() % 100;
            dust[at].place.vx = task->place.vx + (rcos(angle) * length >> 12);
            dust[at].place.vy = task->place.vy;
            dust[at].place.vz = task->place.vz + (rsin(angle) * length >> 12);
            length = rand() % 90 + 90;
            dust[at].step.vx = rcos(angle) * length >> 12;
            dust[at].step.vy = -(rand() % 10 + 20);
            dust[at].step.vz = rsin(angle) * length >> 12;
            angle = rand() % 0xB00 + 0xE00;
            dust[at].size = size * angle >> 12;
        }
    }
    task->frame++;
}

/*
 * @routine m_lunatic 801B0484 UpdateLunaticHighLoneDust
 * WHAT IT DOES: Draws and moves a single piece of dust that has a task of its own. Nothing is known to start it.
 * HOW: One picture for each frame. From frame 7 on it goes to black. It moves outwards, slower and slower. It ends after frame 15. While the battle
 *      is paused it is drawn but does not move.
 * Entry: nothing; the running task holds the place, the step and the size in valueC. Exit: the packet pointer moves on.
 */
void UpdateLunaticHighLoneDust(void)
{
    MovingEffectTask *piece;
    u8 level;

    piece = &effect_tasks[current_effect_task];
    lunatic_high_lone_dust_request.frame = piece->frame;
    if (piece->frame >= 7) {
        level = 96 - (piece->frame - 7) * 12;
    } else {
        level = 96;
    }
    lunatic_high_lone_dust_request.colour.r = lunatic_high_lone_dust_request.colour.g = lunatic_high_lone_dust_request.colour.b = level;
    PlaceScaledBillboard(&piece->place, piece->valueC, -(piece->valueC >> 3));
    DRAW_SPRITE(&lunatic_high_lone_dust_request, lunatic_high_packet_pointer);
    if (piece->frame >= 15) {
        piece->state = -1;
    }
    if (!battle_paused) {
        piece->place.vx += piece->step.vx;
        piece->place.vy += piece->step.vy;
        piece->place.vz += piece->step.vz;
        piece->step.vx -= piece->step.vx >> 3;
        piece->step.vz -= piece->step.vz >> 3;
        piece->frame++;
    }
}

/*
 * @routine m_lunatic 801B05F0 DrawLunaticHighOuterRing
 * WHAT IT DOES: Draws the outer ring of light around a target.
 * HOW: The texture has four pictures: two beside each other in each of two pages. The ring comes up over 8 frames and goes from frame 22 on. It ends
 *      after frame 30. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
 */
void DrawLunaticHighOuterRing(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *ring;
    ModelDrawRequest *request;
    s32 phase;

    ring = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    scale.vx = scale.vy = scale.vz = ring->step.vx;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    phase = ring->frame & 3;
    request = (ModelDrawRequest *)0x1F800000;
    request->model = lunatic_high_outer_ring_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_BOTH_SIDES;
    request->textureScroll = (phase & 1) * 128;
    request->fade = 128;
    request->texturePage = (phase & 2) >> 1 | PAGE_HALF_CLEAR;
    request->palette = 0;
    if (ring->frame < 8) {
        request->fade = ring->frame * 16;
    } else if (ring->frame >= 22) {
        request->fade = 128 - (ring->frame - 22) * 16;
    }
    DRAW_MODEL(request, lunatic_high_packet_pointer);
    if (ring->frame >= 30) {
        ring->state = -1;
    }
    if (!battle_paused) {
        ring->frame++;
    }
}

/*
 * @routine m_lunatic 801B0798 DrawLunaticHighInnerRing
 * WHAT IT DOES: Draws the inner ring of light around a target.
 * HOW: As the outer one, with another model and its pictures two frames ahead.
 * Entry: nothing; the running task holds the place and the size in step.vx. Exit: the packet pointer moves on.
 */
void DrawLunaticHighInnerRing(void)
{
    SVECTOR turn;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *ring;
    ModelDrawRequest *request;
    s32 phase;

    ring = &effect_tasks[current_effect_task];
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &matrix);
    matrix.t[0] = ring->place.vx;
    matrix.t[1] = ring->place.vy;
    matrix.t[2] = ring->place.vz;
    scale.vx = scale.vy = scale.vz = ring->step.vx;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&battle_camera_matrix, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    phase = ring->frame + 2 & 3;
    request = (ModelDrawRequest *)0x1F800000;
    request->model = lunatic_high_inner_ring_model;
    request->flags = DRAW_HALF_CLEAR | DRAW_BOTH_SIDES;
    request->textureScroll = (phase & 1) * 128;
    request->fade = 128;
    request->texturePage = (phase & 2) >> 1 | PAGE_HALF_CLEAR;
    request->palette = 0;
    if (ring->frame < 8) {
        request->fade = ring->frame * 16;
    } else if (ring->frame >= 22) {
        request->fade = 128 - (ring->frame - 22) * 16;
    }
    DRAW_MODEL(request, lunatic_high_packet_pointer);
    if (ring->frame >= 30) {
        ring->state = -1;
    }
    if (!battle_paused) {
        ring->frame++;
    }
}

/*
 * @routine m_lunatic 801B0944 RunLunaticHighAura
 * WHAT IT DOES: Starts what is seen around one target.
 * HOW: Frame 1 starts the two rings, each with the size that makes its model as wide as the target, and the dust with all its pieces free. The task
 *      ends after frame 40. Nothing happens while the battle is paused.
 * Entry: nothing; the running task holds the place, the target's size in step.vx and its number in valueC. Exit: nothing.
 */
void RunLunaticHighAura(void)
{
    MovingEffectTask *aura;
    MovingEffectTask *started;
    s32 i;

    if (!battle_paused) {
        aura = &effect_tasks[current_effect_task];
        if (aura->frame == 1) {
            started = &effect_tasks[StartEffectTask(DrawLunaticHighOuterRing)];
            started->place = aura->place;
            started->step.vx = (aura->step.vx * 2 << 12) / 750;
            started = &effect_tasks[StartEffectTask(DrawLunaticHighInnerRing)];
            started->place = aura->place;
            started->step.vx = (aura->step.vx * 2 << 12) / 350;
        }
        if (aura->frame == 1) {
            started = &effect_tasks[StartEffectTask(UpdateLunaticHighDust)];
            started->place = aura->place;
            started->step.vx = aura->step.vx;
            started->valueC = aura->valueC;
            for (i = 0; i < DUST_PIECES; i++) {
                lunatic_high_dust[aura->valueC][i].state = 0;
            }
        }
        if (aura->frame >= 40) {
            aura->state = -1;
        }
        aura->frame++;
    }
}

/*
 * @routine m_lunatic 801B0B28 RunLunaticHigh
 * WHAT IT DOES: The timetable of Lunatic High.
 * HOW: Frame 0 starts the light around every target, at its feet, and plays the sound. The stage goes to a dark yellow over 8 frames and comes back
 *      from frame 32 on. Frame 35 hits the targets. After frame 40 the stage has its colours again and the task ends. Nothing happens while the
 *      battle is paused.
 * Entry: nothing; the targets are in a global. Exit: the stage's colour and how much of it is mixed in.
 */
void RunLunaticHigh(void)
{
    MovingEffectTask *task;
    MovingEffectTask *aura;
    s32 i;
    s16 level;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame == 0) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & lunatic_high_targets) {
                    aura = &effect_tasks[StartEffectTask(RunLunaticHighAura)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &aura->place);
                    aura->place.vy = 0;
                    aura->step.vx = battleModels[i].bodyRadius + 300;
                    aura->valueC = i;
                }
            }
            PlayEffectSound(32, GetTargetsSoundPan(lunatic_high_targets), 386);
        }
        if (task->frame < 8) {
            STAGE->r = 72;
            STAGE->g = 64;
            STAGE->b = 0;
            level = task->frame * 256;
        } else if (task->frame >= 32) {
            level = 0x800 - (task->frame - 32) * 256;
        } else {
            level = 0x800;
        }
        if (task->frame == 35) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & lunatic_high_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 40) {
            level = 0;
            STAGE->r = STAGE->g = level;
            task->state = -1;
            PlayEffectSound(32, GetTargetsSoundPan(lunatic_high_targets), 0);
        }
        STAGE->level = level;
        task->frame++;
    }
}
