/* The limit break Lucky Girl: a figure appears over Cait Sith, throws a token that leaves a trail, and every target flashes. */
#include "../m_raise/spell_calls.h"

/* The colours' last byte is the code of the packet, clear or solid. */
#define SPRITE_SOLID 44
#define SPRITE_HALF_CLEAR 46

/* The bit of SpritePiece.flags that makes a piece half clear. */
#define PIECE_HALF_CLEAR 1

#define TRAIL_PLACES 8
#define TRAIL_LENGTH 6
#define THROW_ANGLE 1300

typedef struct {
    u8 unk00;                   /* 00 */
    u8 flags;                   /* 01 */
    u8 unk02[0x12];             /* 02 */
} SpritePiece;

typedef struct {
    u8 count;                   /* 00 */
    u8 unk01;                   /* 01 */
    SpritePiece pieces[1];      /* 02 */
} SpritePicture;

/* The places the token has been at, as a ring. */
typedef struct {
    s32 head;                   /* 00: where the next place goes */
    s32 first;                  /* 04: the oldest one */
    s32 count;                  /* 08 */
    s32 capacity;               /* 0C */
    s32 last;                   /* 10 */
    s32 beforeLast;             /* 14 */
    SVECTOR *points[TRAIL_PLACES]; /* 18 */
} TrailRing;

extern SpritePicture lucky_girl_picture;
extern TintedSpriteRequest lucky_girl_figure_request;
extern TintedSpriteRequest lucky_girl_token_request;
extern TintedSpriteRequest lucky_girl_burst_request;
extern void *lucky_girl_packet_pointer;
extern s32 lucky_girl_targets;
extern s32 lucky_girl_attacker;
extern SVECTOR lucky_girl_figure_place;
extern TrailRing lucky_girl_trails[];
extern SVECTOR lucky_girl_trail_places[][TRAIL_PLACES];

extern void PlaceBillboard(SVECTOR *place, s32 nearer, MATRIX *matrix);

/*
 * @routine m_lgirl 801B0078 PushLuckyGirlTrail
 * WHAT IT DOES: Puts a place at the head of the token's trail.
 * HOW: The head goes round the ring. When the ring is full, the oldest place is given up.
 * Entry: the ring, the place. Exit: the ring with the place in it.
 */
void PushLuckyGirlTrail(TrailRing *ring, SVECTOR *point)
{
    s32 at;
    s32 first;
    s32 count;
    s32 capacity;

    ring->beforeLast = ring->last;
    ring->last = ring->head;
    at = ring->last;
    first = ring->first;
    count = ring->count;
    capacity = ring->capacity;
    ring->points[at] = point;
    at++;
    count++;
    if (at >= capacity) {
        at = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (at == first) {
        first++;
        count--;
        if (first >= capacity) {
            first = 0;
        }
    }
    ring->head = at;
    ring->first = first;
    ring->count = count;
    ring->capacity = capacity;
}

/*
 * @routine m_lgirl 801B00F8 DrawLuckyGirlFigure
 * WHAT IT DOES: Draws the figure over the attacker.
 * HOW: It comes up out of black over 8 frames and goes back from frame 42 on, half clear both times. In between it is solid. The pieces of the
 *      picture are set the same way. The task ends after frame 50. While the battle is paused it is drawn but does not go on.
 * Entry: nothing; the running task holds the place and the size. Exit: the packet pointer moves on.
 */
void DrawLuckyGirlFigure(void)
{
    MovingEffectTask *figure;
    s32 halfClear;
    s32 count;
    s32 i;
    u8 level;

    figure = &effect_tasks[current_effect_task];
    if (figure->frame < 8) {
        lucky_girl_figure_request.colour.cd = SPRITE_HALF_CLEAR;
        halfClear = PIECE_HALF_CLEAR;
        level = figure->frame * 16;
    } else if (figure->frame >= 42) {
        lucky_girl_figure_request.colour.cd = SPRITE_HALF_CLEAR;
        halfClear = PIECE_HALF_CLEAR;
        level = 128 - (figure->frame - 42) * 16;
    } else {
        lucky_girl_figure_request.colour.cd = SPRITE_SOLID;
        halfClear = 0;
        level = 128;
    }
    lucky_girl_figure_request.colour.r = lucky_girl_figure_request.colour.g = lucky_girl_figure_request.colour.b = level;
    count = lucky_girl_picture.count;
    for (i = 0; i < count; i++) {
        lucky_girl_picture.pieces[i].flags = (lucky_girl_picture.pieces[i].flags & ~PIECE_HALF_CLEAR) | halfClear;
    }
    PlaceScaledBillboard(&figure->place, figure->valueC, -(figure->valueC >> 3));
    DRAW_SPRITE(&lucky_girl_figure_request, lucky_girl_packet_pointer);
    if (figure->frame >= 50) {
        figure->state = -1;
    }
    if (!battle_paused) {
        figure->frame++;
    }
}

/*
 * @routine m_lgirl 801B0270 DrawLuckyGirlToken
 * WHAT IT DOES: Draws the thrown token with its trail and moves it.
 * HOW: The token's place counts from the figure. Every frame puts it into the ring. The token is drawn first, then the places before it, each at two
 *      thirds of the size and the light of the one before. It comes up over 6 frames, is solid, and goes from frame 14 on. It flies along one angle,
 *      faster and faster, and rocks up and down on a wave that gets wider and slower, while it grows. The task ends after frame 20. While the battle
 *      is paused it is drawn but does not move.
 * Entry: nothing; the running task is the token. Its place.pad is the wave's height, step the place without the wave, step.pad the speed, valueD the
 *        wave's angle and target the trail's number. Exit: the packet pointer moves on.
 */
void DrawLuckyGirlToken(void)
{
    SVECTOR turn;
    MATRIX view;
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *token;
    TrailRing *ring;
    SVECTOR *places;
    SVECTOR *place;
    s32 halfClear;              /* later how many places of the trail are drawn */
    s32 count;
    s32 size;
    s32 at;                     /* a piece of the picture, later a place of the trail */
    s32 i;
    u8 level;

    token = &effect_tasks[current_effect_task];
    ring = &lucky_girl_trails[token->target];
    places = lucky_girl_trail_places[token->target];
    if (!battle_paused) {
        places[ring->head] = token->place;
        PushLuckyGirlTrail(ring, &places[ring->head]);
    }
    if (token->frame < 6) {
        lucky_girl_token_request.colour.cd = SPRITE_HALF_CLEAR;
        halfClear = PIECE_HALF_CLEAR;
        level = token->frame * 21;
    } else if (token->frame >= 14) {
        lucky_girl_token_request.colour.cd = SPRITE_HALF_CLEAR;
        halfClear = PIECE_HALF_CLEAR;
        level = 128 - (token->frame - 14) * 21;
    } else {
        lucky_girl_token_request.colour.cd = SPRITE_SOLID;
        halfClear = 0;
        level = 128;
    }
    lucky_girl_token_request.colour.r = lucky_girl_token_request.colour.g = lucky_girl_token_request.colour.b = level;
    count = lucky_girl_picture.count;
    for (at = 0; at < count; at++) {
        lucky_girl_picture.pieces[at].flags = (lucky_girl_picture.pieces[at].flags & ~PIECE_HALF_CLEAR) | halfClear;
    }
    turn.vx = 0;
    turn.vy = 0;
    turn.vz = 0;
    RotMatrix(&turn, &view);
    PlaceBillboard(&lucky_girl_figure_place, 0, &view);
    matrix = view;
    scale.vx = scale.vy = scale.vz = token->valueC;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = token->place.vx;
    matrix.t[1] = token->place.vy;
    matrix.t[2] = token->place.vz - (token->valueC >> 3);
    CompMatrix(&view, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    DRAW_SPRITE(&lucky_girl_token_request, lucky_girl_packet_pointer);
    if (ring->count > 1) {
        at = ring->beforeLast;
        halfClear = ring->count - 1;
        size = token->valueC;
        for (i = 1; i <= halfClear; i++, at--) {
            if (at < 0) {
                at = ring->capacity - 1;
            }
            place = ring->points[at];
            matrix = view;
            size = size / 3 * 2;
            scale.vx = scale.vy = scale.vz = size;
            ScaleMatrix(&matrix, &scale);
            matrix.t[0] = place->vx;
            matrix.t[1] = place->vy;
            matrix.t[2] = place->vz;
            CompMatrix(&view, &matrix, &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            level = level / 3 * 2;
            lucky_girl_token_request.colour.r = lucky_girl_token_request.colour.g = lucky_girl_token_request.colour.b = level;
            DRAW_SPRITE(&lucky_girl_token_request, lucky_girl_packet_pointer);
        }
    }
    if (token->frame >= 20) {
        token->state = -1;
    }
    if (!battle_paused) {
        token->step.vx += -(token->step.pad * rsin(THROW_ANGLE) >> 12);
        token->step.vy += token->step.pad * rcos(THROW_ANGLE) >> 12;
        token->step.pad += token->step.pad >> 4;
        token->place.vx = token->step.vx;
        token->place.vy = token->step.vy + (token->place.pad * rsin(token->valueD) >> 12);
        token->place.pad += token->place.pad >> 4;
        token->valueC += token->stepC;
        token->valueD += token->stepD;
        token->stepD -= token->stepD >> 4;
        token->frame++;
    }
}

/*
 * @routine m_lgirl 801B07D4 DrawLuckyGirlBurst
 * WHAT IT DOES: Draws the flash on one target.
 * HOW: The flash grows along a sine, ever slower, and from frame 6 on it goes to black. The task ends after frame 12. While the battle is paused it
 *      is drawn but does not go on.
 * Entry: nothing; the running task holds the place, the size, the largest size in stepC and the angle in valueD. Exit: the packet pointer moves on.
 */
void DrawLuckyGirlBurst(void)
{
    MovingEffectTask *burst;
    u8 level;

    burst = &effect_tasks[current_effect_task];
    if (burst->frame >= 6) {
        level = 128 - (burst->frame - 6) * 21;
    } else {
        level = 128;
    }
    lucky_girl_burst_request.colour.r = lucky_girl_burst_request.colour.g = lucky_girl_burst_request.colour.b = level;
    PlaceScaledBillboard(&burst->place, burst->valueC, -(burst->valueC >> 3));
    DRAW_SPRITE(&lucky_girl_burst_request, lucky_girl_packet_pointer);
    if (burst->frame >= 12) {
        burst->state = -1;
    }
    if (!battle_paused) {
        burst->valueC = burst->stepC * rsin(burst->valueD) >> 12;
        burst->valueD += burst->stepD;
        burst->stepD -= burst->stepD / 6;
        burst->frame++;
    }
}

/*
 * @routine m_lgirl 801B093C RunLuckyGirl
 * WHAT IT DOES: The timetable of Lucky Girl.
 * HOW: Frame 6 shows the figure, frame 14 throws the token with a sound, frame 30 makes a flash on every target with a sound, frame 55 hits the
 *      targets, and the task ends after frame 60. Nothing happens while the battle is paused.
 * Entry: nothing; the targets and the figure's place are in globals. Exit: nothing.
 */
void RunLuckyGirl(void)
{
    MovingEffectTask *task;
    MovingEffectTask *started;
    s32 i;

    if (!battle_paused) {
        task = &effect_tasks[current_effect_task];
        if (task->frame == 6) {
            started = &effect_tasks[StartEffectTask(DrawLuckyGirlFigure)];
            started->place = lucky_girl_figure_place;
            started->valueC = 0xC00;
        }
        if (task->frame == 14) {
            started = &effect_tasks[StartEffectTask(DrawLuckyGirlToken)];
            started->place.vx = 230;
            started->place.vy = -270;
            started->place.vz = -600;
            started->place.pad = 200;
            started->step = started->place;
            started->step.pad = 60;
            started->valueC = started->stepC = 409;
            started->valueD = 0x800;
            started->stepD = 500;
            started->target = 0;
            lucky_girl_trails[0].head = lucky_girl_trails[0].first = lucky_girl_trails[0].count = 0;
            lucky_girl_trails[0].last = -1;
            lucky_girl_trails[0].capacity = TRAIL_LENGTH;
            PlayEffectSound(32, GetSoundPan(&lucky_girl_figure_place), 269);
        }
        if (task->frame == 30) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & lucky_girl_targets) {
                    started = &effect_tasks[StartEffectTask(DrawLuckyGirlBurst)];
                    GetActorBonePosition(i, battleModels[i].centerPart, &started->place);
                    started->valueC = 0;
                    started->stepC = 0x4B00;
                    started->valueD = started->stepD = 350;
                }
            }
            PlayEffectSound(32, GetTargetsSoundPan(lucky_girl_targets), 284);
        }
        if (task->frame == 55) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & lucky_girl_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        if (task->frame >= 60) {
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_lgirl 801B0BFC PrepareLuckyGirl
 * WHAT IT DOES: Finds the place over the attacker where the figure appears, and starts the timetable.
 * HOW: 800 above the attacker's middle. The task ends at once.
 * Entry: nothing; the attacker is in a global. Exit: the place in a global.
 */
void PrepareLuckyGirl(void)
{
    effect_tasks[current_effect_task].state = -1;
    GetActorBonePosition(lucky_girl_attacker, battleModels[lucky_girl_attacker].centerPart, &lucky_girl_figure_place);
    lucky_girl_figure_place.vy -= 800;
    StartEffectTask(RunLuckyGirl);
}
