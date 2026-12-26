/* The small pictures on the world map: dust, wakes, footprints, splashes and exhaust. */
#include "world_models.h"
#include "gte.h"
#include "gpu_values.h"
#include "world_gte.h"
#include "picture_gte.h"

/* A picture that is on the map. 0x74 bytes. */
typedef struct Effect {
    struct Effect *next;
    VECTOR pos;                 /* 04: the fourth word is set once the picture has changed its course */
    s16 step_x, step_y, step_z; /* 14: added to the place in every frame */
    s16 turn;                   /* 1A */
    u8 frame;                   /* 1C: in world_effect_frames */
    u8 left;                    /* 1D: frames until the next one */
    u8 flat;                    /* 1E: lies on the ground, else it looks at the viewer */
    u8 fall;                    /* 1F: taken from step_y in every frame */
    s16 bright;                 /* 20 */
    POLY_FT4 poly[2];           /* 24: one for each picture buffer */
} Effect;

#define changed pos.pad

typedef struct {
    u8 frame;                   /* the first one */
    u8 flat;
    u16 unk02;
} EffectKind;

typedef struct {
    u8 time;                    /* how long it is shown; bit 7 is set behind the last one */
    u8 look;                    /* bits 0-1 the way it is mixed, 2-4 how it changes */
    u8 w, h;
    u8 u0, v0, u1, v1;
    u16 clut;
    u16 unk0A;
} EffectFrame;

typedef struct {
    s8 kind;                    /* of the model */
    s8 effect;
    s8 period;                  /* 0 for off */
    s8 left;
} EffectTimer;

/* What AddWorldEffect makes a picture from, in the fast RAM. */
#define START_PLACE ((VECTOR *)0x1F800000)
#define START_STEP ((SVECTOR *)0x1F800010)
#define START_FROM ((SVECTOR *)0x1F800018)
#define START_TURN (*(s16 *)0x1F800020)

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern u32 *world_ordering_table;
extern EffectKind world_effect_kinds[];
extern EffectFrame world_effect_frames[];
extern Effect world_effects[32];
extern Effect *world_effects_free;
extern Effect *world_effects_active;
extern Effect *world_effects_ended;
extern Effect *world_effects_ended_last;
extern u32 world_effects_time;
extern EffectTimer world_effect_timers[2];

void RotMatrix(SVECTOR *, MATRIX *);
void RotMatrixYXZ(SVECTOR *, MATRIX *);
void RotMatrixX(s32, MATRIX *);
void RotMatrixY(s32, MATRIX *);
void RotMatrixZ(s32, MATRIX *);
void SetRotMatrix(MATRIX *);
void TransMatrix(MATRIX *, VECTOR *);
void SetTransMatrix(MATRIX *);
void SetPolyFT4(POLY_FT4 *);
s32 rcos(s32);
s32 GetWorldBufferIndex(void);
s32 GetWorldViewMode(void);
s32 GetWorldViewAngle(void);
s32 GetWorldViewRoll(void);
s32 GetWorldMapKind(void);
void SetWorldViewMatrix(void);
s32 GetWorldViewPitch(void);
s32 GetWorldLiftDirection(void);
void GetWorldViewCentre(VECTOR *);
Unit *GetActiveWorldEntity();
s32 IsWorldModelInMask(s32, u8);
s32 IsChocoboModel(u8);
s32 HasPlayerEntityFreeHeight(void);
s32 SelectEntityByModel(s32);
void GetPlayerEntityPosition(VECTOR *);
s32 GetHorizonDrop(s32, s32);
void GetBuggyTilt(SVECTOR *);
s32 GetWorldRandom(void);
s32 IsHighwindUpgraded(void);

/*
 * @routine world 800B392C ResetWorldEffects
 * WHAT IT DOES: Sets the pictures on the world map up: there is none.
 * HOW: Chains all 32 records to the list of free ones and turns both timers off.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldEffects(void)
{
    s32 i;

    for (i = 0; i < 31; i++) {
        world_effects[i].next = &world_effects[i + 1];
    }
    world_effects[i].next = NULL;
    world_effects_free = world_effects;
    world_effects_active = world_effects_ended = world_effects_ended_last = NULL;
    world_effects_time = 0;
    for (i = 0; i < 2; i++) {
        world_effect_timers[i].period = 0;
    }
}

/*
 * @routine world 800B39B4 AddWorldEffect
 * WHAT IT DOES: Puts a picture on the map.
 * HOW: Takes a free record, or does nothing without one. The callers leave a place, a step, an offset and a turn in the
 *      fast RAM. The offset and the step are turned by the two angles. Pictures that come up slowly start dark.
 * Entry: the angle for the offset, the angle for the step, the kind of picture, how fast it falls. Exit: nothing.
 */
void AddWorldEffect(s16 from_angle, s16 step_angle, s16 kind, u8 fall)
{
    MATRIX matrix;
    SVECTOR angles;
    VECTOR moved;
    Effect *effect;
    s32 i;

    effect = world_effects_free;
    if (effect) {
        world_effects_free = effect->next;
        effect->next = world_effects_active;
        world_effects_active = effect;
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetTransMatrix(&matrix);
        angles.vx = angles.vz = 0;
        angles.vy = step_angle;
        RotMatrix(&angles, &matrix);
        SetRotMatrix(&matrix);
        gte_LoadV0(START_STEP);
        gte_rt();
        gte_StoreVector(&moved);
        effect->step_x = moved.vx;
        effect->step_y = moved.vy;
        effect->step_z = moved.vz;
        effect->pos = *START_PLACE;
        angles.vy = from_angle;
        RotMatrix(&angles, &matrix);
        SetRotMatrix(&matrix);
        gte_LoadV0(START_FROM);
        gte_rt();
        gte_StoreVector(&moved);
        effect->pos.vx = START_PLACE->vx + moved.vx;
        effect->pos.vy = START_PLACE->vy + moved.vy;
        effect->pos.vz = START_PLACE->vz + moved.vz;
        effect->turn = START_TURN ^ 0x800;
        effect->fall = fall;
        effect->frame = world_effect_kinds[kind].frame;
        effect->flat = world_effect_kinds[kind].flat;
        effect->left = world_effect_frames[effect->frame].time & 0x7F;
        effect->changed = 0;
        for (i = 0; i < 2; i++) {
            SetPolyFT4(&effect->poly[i]);
            effect->poly[i].r0 = effect->poly[i].g0 = effect->poly[i].b0 = effect->bright =
                (world_effect_frames[effect->frame].look & 0x1C) != 8 ? 128 : 0;
        }
    }
}

/*
 * @routine world 800B3C40 DrawWorldEffectPicture
 * WHAT IT DOES: Draws one picture on the map.
 * HOW: Turns the four corners with the rotation the caller has set, then brings them to the screen from the picture's
 *      place. It is laid at the depth of its nearest corner, and is mixed half through.
 * Entry: the polygon, the picture's frame, the place from the middle of the view, whether it lies flat. Exit: nothing.
 */
void DrawWorldEffectPicture(POLY_FT4 *poly, EffectFrame *frame, SVECTOR *place, s16 flat)
{
    SVECTOR corner;
    SVECTOR upper_left;
    SVECTOR upper_right;
    SVECTOR lower_left;
    SVECTOR lower_right;
    VECTOR offset;
    VECTOR moved;
    MATRIX matrix;
    s32 depth;
    s32 depth1;
    s32 depth2;

    offset.vx = offset.vy = offset.vz = 0;
    TransMatrix(&matrix, &offset);
    SetTransMatrix(&matrix);
    corner.vx = -frame->w * 8;
    if (flat) {
        corner.vy = 0;
        corner.vz = -frame->h * 8;
    } else {
        corner.vy = -frame->h * 8;
        corner.vz = 0;
    }
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&moved);
    upper_left.vx = moved.vx;
    upper_left.vy = moved.vy;
    upper_left.vz = moved.vz;
    corner.vx += frame->w * 16;
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&moved);
    upper_right.vx = moved.vx;
    upper_right.vy = moved.vy;
    upper_right.vz = moved.vz;
    if (flat) {
        corner.vz += frame->h * 16;
    } else {
        corner.vy += frame->h * 16;
    }
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&moved);
    lower_right.vx = moved.vx;
    lower_right.vy = moved.vy;
    lower_right.vz = moved.vz;
    corner.vx -= frame->w * 16;
    gte_LoadV0(&corner);
    gte_rt();
    gte_StoreVector(&moved);
    lower_left.vx = moved.vx;
    lower_left.vy = moved.vy;
    lower_left.vz = moved.vz;
    poly->u0 = poly->u2 = frame->u0;
    poly->u1 = poly->u3 = frame->u1;
    poly->v0 = poly->v1 = frame->v0;
    poly->v2 = poly->v3 = frame->v1;
    poly->clut = frame->clut;
    poly->tpage = GetTPage(0, frame->look & 3, 640, 256);
    setSemiTrans(poly, 1);
    SetWorldViewMatrix();
    gte_LoadV0(place);
    gte_rt();
    gte_StoreVector(&moved);
    TransMatrix(&matrix, &moved);
    SetTransMatrix(&matrix);
    gte_LoadV3(&upper_left, &upper_right, &lower_left);
    gte_rtpt();
    gte_StoreXY3(&poly->x0, &poly->x1, &poly->x2);
    gte_StoreZ3(&depth, &depth1, &depth2);
    depth = MIN(MIN(depth, depth1), depth2);
    gte_LoadV0(&lower_right);
    gte_rtps();
    gte_StoreXY(&poly->x3);
    gte_StoreZ(&depth1);
    depth = MIN(depth, depth1) >> 4;
    if (depth >= 0 && depth < 0x1000) {
        addPrim(world_ordering_table + depth, poly);
    }
}

/*
 * @routine world 800B40B4 DrawWorldEffects
 * WHAT IT DOES: Draws all pictures on the map that are not farther than 30000 from the middle of the view.
 * HOW: Each sinks with the round map. One that lies flat is turned its own way; the others get the turn and the tilt of
 *      the view, so that they look at the viewer.
 * Entry: nothing. Exit: nothing.
 */
void DrawWorldEffects(void)
{
    VECTOR view;
    SVECTOR place;
    SVECTOR angles;
    MATRIX own;
    MATRIX to_viewer;
    MATRIX upright;
    Effect *effect;
    s32 x, y, z;

    angles.vx = 0;
    angles.vy = -GetWorldViewAngle();
    angles.vz = 0;
    RotMatrixYXZ(&angles, &upright);
    angles.vx = -GetWorldViewPitch();
    RotMatrixYXZ(&angles, &to_viewer);
    GetWorldViewCentre(&view);
    for (effect = world_effects_active; effect; effect = effect->next) {
        x = effect->pos.vx - view.vx;
        y = effect->pos.vy - worldViewHeight;
        z = effect->pos.vz - view.vz;
        if (x > -30000 && x < 30000 && z > -30000 && z < 30000) {
            place.vx = x;
            place.vy = y - GetHorizonDrop(x, z);
            place.vz = z;
            if (effect->flat) {
                angles.vx = angles.vz = 0;
                angles.vy = effect->turn;
                RotMatrix(&angles, &own);
                SetRotMatrix(&own);
            } else {
                SetRotMatrix(&to_viewer);
            }
            DrawWorldEffectPicture(&effect->poly[GetWorldBufferIndex()], &world_effect_frames[effect->frame], &place, effect->flat);
        }
    }
}

/*
 * @routine world 800B4244 MoveWorldEffects
 * WHAT IT DOES: Moves all pictures on the map on by one frame.
 * HOW: Each goes its step and falls. The look of its frame says how it changes: it fades by 1, by 8, by 12 while it
 *      grows, or by 16; it comes up and then goes away; it falls for a moment and is thrown up again; or its size goes
 *      to and fro. Size changes are written to the table of frames, so all pictures with that frame share them. After
 *      the last frame a picture starts again, when its look is 6, or its record waits to be given back.
 * Entry: nothing. Exit: world_effects_time counts the frames.
 */
void MoveWorldEffects(void)
{
    Effect *effect;
    Effect *last;
    EffectFrame *frame;
    POLY_FT4 *poly;

    last = NULL;
    effect = world_effects_active;
    while (effect) {
        poly = &effect->poly[GetWorldBufferIndex()];
        effect->pos.vx += effect->step_x;
        effect->pos.vy += effect->step_y;
        effect->pos.vz += effect->step_z;
        effect->step_y -= effect->fall;
        frame = &world_effect_frames[effect->frame];
        if (frame->look == 2) {
            poly->r0 = poly->g0 = poly->b0 = --effect->bright;
        } else {
            switch (frame->look & 0x1C) {
            case 4:
                effect->bright -= 12;
                if (effect->bright < 0) {
                    effect->bright = 0;
                }
                poly->r0 = poly->g0 = poly->b0 = effect->bright;
                frame->w = frame->h = frame->h + 16;
                break;
            case 8:
                if (effect->changed) {
                    effect->bright -= 8;
                    if (effect->bright < 0) {
                        effect->bright = 0;
                    }
                    poly->r0 = poly->g0 = poly->b0 = effect->bright;
                } else {
                    if ((poly->r0 = poly->g0 = poly->b0 = effect->bright += 8) >= 128) {
                        effect->changed = 1;
                    }
                }
                break;
            case 12:
                if (!effect->changed) {
                    effect->changed = 1;
                    effect->step_y = 200;
                    effect->fall = 30;
                }
                break;
            case 16:
                effect->bright -= 16;
                if (effect->bright < 0) {
                    effect->bright = 0;
                }
                poly->r0 = poly->g0 = poly->b0 = effect->bright;
                break;
            case 20:
                effect->bright -= 8;
                if (effect->bright < 0) {
                    effect->bright = 0;
                }
                poly->r0 = poly->g0 = poly->b0 = effect->bright;
                break;
            case 24:
                frame->w = frame->h = frame->h + (frame->w < 32 ? (frame->w & 0xF ? 3 : -5) : 0);
                break;
            }
        }
        if (!--effect->left && (effect->left = world_effect_frames[++effect->frame].time) & 0x80) {
            if ((frame->look & 0x1C) == 24) {
                while (!((effect->left = world_effect_frames[--effect->frame].time) & 0x80)) {
                }
                effect->left &= 0x7F;
            } else {
                if (last) {
                    last->next = effect->next;
                } else {
                    world_effects_active = effect->next;
                }
                effect->next = world_effects_ended;
                world_effects_ended = effect;
                if (!world_effects_ended_last) {
                    world_effects_ended_last = effect;
                }
                effect = last ? last->next : world_effects_active;
                continue;
            }
        }
        last = effect;
        effect = effect->next;
    }
    world_effects_time++;
}

/*
 * @routine world 800B45DC AddWorldEntityEffects
 * WHAT IT DOES: Adds the pictures a model leaves behind in this frame: dust, wakes, footprints, exhaust.
 * HOW: Goes by the model's kind, the ground below it and, for steps, the frame of its movement. The airship, kind 3,
 *      has the exhaust of its engines, which lie lower with the roll of the view, and stirs the water when it is low.
 *      Most others need the model to move.
 * Entry: the model, and whether it moves. Exit: nothing.
 */
void AddWorldEntityEffects(Unit *unit, s32 moves)
{
    VECTOR moved;
    SVECTOR tilt;
    MATRIX matrix;
    s32 ground;
    s32 turn;
    s32 phase3;
    s32 phase6;
    s32 roll;
    s32 angle;
    s16 kind;

    ground = unit->terrain & 0x1F;
    turn = unit->facing + unit->lean;
    START_TURN = turn;
    *START_PLACE = unit->before;
    START_STEP->vx = START_STEP->vy = START_STEP->vz = 0;
    START_FROM->vx = START_FROM->vy = START_FROM->vz = 0;
    if (unit->kind == 3) {
        if (moves && IsHighwindUpgraded() && GetWorldLiftDirection() >= 0
            && 100 < ABS(unit->pos.vx - unit->before.vx) + ABS(unit->pos.vz - unit->before.vz)) {
            phase3 = world_effects_time % 3;
            phase6 = world_effects_time % 6;
            roll = GetWorldViewRoll();
            angle = turn + roll * 4;
            *START_PLACE = unit->pos;
            START_FROM->vx = 300;
            START_FROM->vy = 400 - (roll >= 0 ? roll : 0);
            START_FROM->vz = -90;
            AddWorldEffect(angle, 0, (roll * 4 < 200 ? 36 : 39) + phase3, 0);
            AddWorldEffect(angle, 0, phase6 + 50, 0);
            START_FROM->vx = -300;
            START_FROM->vy = (roll <= 0 ? roll : 0) + 400;
            AddWorldEffect(angle, 0, (roll * 4 > -200 ? 39 : 36) + phase3, 0);
            AddWorldEffect(angle, 0, phase6 + 50, 0);
            START_FROM->vx = 0;
            START_FROM->vy = 300;
            START_FROM->vz = -300;
            AddWorldEffect(angle, 0, phase3 + 42, 0);
            AddWorldEffect(angle, 0, phase6 + 50, 0);
        }
        if (ground >= 3 && ground <= 7 && unit->pos.vy < unit->floor + 1000 && !(unit->frame % 3)) {
            START_FROM->vx = START_FROM->vy = START_FROM->vz = 0;
            START_STEP->vx = (unit->pos.vx - unit->before.vx) >> 1;
            START_STEP->vy = 50;
            START_STEP->vz = (unit->pos.vz - unit->before.vz) >> 1;
            if (ABS(START_STEP->vx) + ABS(START_STEP->vz) > 25) {
                START_PLACE->vx -= START_STEP->vx * 4;
                START_PLACE->vy = unit->floor;
                START_PLACE->vz -= START_STEP->vz * 4;
                AddWorldEffect(0, 0x700, 0, 0);
                AddWorldEffect(0, 0x900, 1, 0);
            }
        }
    } else if (moves && IsChocoboModel(unit->kind) && (unit->frame == 2 || unit->frame == 14) && (0x1110701 >> ground) & 1) {
        START_STEP->vx = unit->pos.vx - unit->before.vx;
        START_STEP->vy = 100;
        START_STEP->vz = unit->pos.vz - unit->before.vz;
        START_PLACE->vx -= START_STEP->vx;
        START_PLACE->vy += 100;
        START_PLACE->vz -= START_STEP->vz;
        AddWorldEffect(0, 0x800, ground == 10 ? 5 : 6, 50);
    } else if (ground == 10 && GetWorldMapKind() != 3 && moves) {
        if (IsWorldModelInMask(7, unit->kind) && (unit->frame == 1 || unit->frame == 8)) {
            START_FROM->vz = 40;
            AddWorldEffect(turn + (unit->frame >> 3 ? 0x400 : 0xC00), 0, unit->frame >> 3 ? 2 : 3, 0);
        } else if (IsChocoboModel(unit->kind) && (unit->frame == 1 || unit->frame == 13)) {
            START_FROM->vz = 120;
            AddWorldEffect(turn + (unit->frame >> 3 ? 0xC00 : 0x400), 0, 4, 0);
        }
    } else if (IsWorldModelInMask(7, unit->kind) && ((ground & 0xF) == 8 || ground == 28) && (unit->frame == 1 || unit->frame == 8)) {
        START_STEP->vx = 0;
        START_STEP->vy = 20;
        START_STEP->vz = 0;
        AddWorldEffect(0, 0, 8, 0);
    } else if (IsWorldModelInMask(32, unit->kind) && !HasPlayerEntityFreeHeight()) {
        if (moves && !(unit->frame % 3)) {
            START_FROM->vx = 400;
            AddWorldEffect(turn, 0, 9, 0);
            START_FROM->vx = -500;
            AddWorldEffect(turn, 0, 9, 0);
        }
    } else if (moves && (IsWorldModelInMask(7, unit->kind) || IsChocoboModel(unit->kind)) && (ground == 1 || ground == 25)
        && !(unit->frame % 3)) {
        START_PLACE->vy += 300;
        AddWorldEffect(turn, 0, 10, 0);
    } else if (IsWorldModelInMask(7, unit->kind) && ground == 7) {
        if (moves && (unit->frame == 1 || unit->frame == 8)) {
            START_STEP->vx = unit->pos.vx - unit->before.vx;
            START_STEP->vz = unit->pos.vz - unit->before.vz;
            AddWorldEffect(0, 0x800, 12, 0);
        }
    } else if (moves && IsChocoboModel(unit->kind) && ground >= 3 && ground <= 7 && (unit->frame == 1 || unit->frame == 13)) {
        START_FROM->vz = -100;
        AddWorldEffect(turn, 0, 13, 0);
    } else if (moves && unit->kind == 6) {
        if ((ground == 1 || ground == 25) && !(unit->frame % 3)) {
            START_PLACE->vy += 300;
            AddWorldEffect(0, 0, 14, 0);
        } else if (!(unit->frame % 3)) {
            kind = ground == 4 ? 15 : 16;
            START_STEP->vy = 20;
            START_FROM->vy = 100;
            START_FROM->vz = -300;
            START_FROM->vx = 150;
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetTransMatrix(&matrix);
            matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x1000;
            matrix.m[0][1] = matrix.m[0][2] = matrix.m[1][0] = matrix.m[1][2] = matrix.m[2][0] = matrix.m[2][1] = 0;
            GetBuggyTilt(&tilt);
            RotMatrixY(turn, &matrix);
            RotMatrixX(tilt.vx, &matrix);
            RotMatrixZ(tilt.vz, &matrix);
            SetRotMatrix(&matrix);
            gte_LoadPoint(START_FROM);
            gte_rt();
            gte_StoreVector(&moved);
            START_FROM->vx = moved.vx;
            START_FROM->vy = moved.vy;
            START_FROM->vz = moved.vz;
            AddWorldEffect(0, 0, kind, 10);
            SetRotMatrix(&matrix);
            START_FROM->vx = -150;
            START_FROM->vy = 100;
            START_FROM->vz = -300;
            gte_LoadPoint(START_FROM);
            gte_rt();
            gte_StoreVector(&moved);
            START_FROM->vx = moved.vx;
            START_FROM->vy = moved.vy;
            START_FROM->vz = moved.vz;
            AddWorldEffect(0, 0, kind, 10);
        }
    } else if (moves && unit->kind == 13) {
        if (GetWorldMapKind() == 2 && !(unit->frame & 7)) {
            START_FROM->vy = 200;
            START_FROM->vz = -400;
            START_STEP->vy = 50;
            AddWorldEffect(turn, turn, 17, 0);
        } else if (!GetWorldMapKind()) {
            START_FROM->vy = 240;
            START_FROM->vz = -500;
            AddWorldEffect(turn, 0, (world_effects_time & 3) + 45, 0);
        }
    } else if (moves && unit->kind == 30 && !(unit->frame & 0xF)) {
        START_FROM->vx = 600;
        START_FROM->vy = 1000;
        START_FROM->vz = -400;
        START_STEP->vy = 50;
        AddWorldEffect(turn, turn, 17, 0);
        START_FROM->vx = -600;
        START_FROM->vy = 1000;
        START_FROM->vz = -400;
        START_STEP->vy = 50;
        AddWorldEffect(turn, turn, 17, 0);
    } else if (moves && unit->kind == 8 && !(unit->frame & 3)) {
        START_FROM->vz = -700;
        AddWorldEffect(turn, 0, 18, 0);
    }
}

/*
 * @routine world 800B5274 StartHighwindBoardEffect
 * WHAT IT DOES: Starts the picture that is shown when the player goes aboard the airship.
 * HOW: Picture 7 goes up from the player's place. Its size in the table is set back, for it grows in the table.
 * Entry: nothing. Exit: nothing.
 */
void StartHighwindBoardEffect(void)
{
    EffectFrame *frame;

    START_STEP->vx = 0;
    START_STEP->vy = 50;
    START_STEP->vz = 0;
    START_TURN = 0;
    GetPlayerEntityPosition(START_PLACE);
    START_FROM->vx = START_FROM->vy = START_FROM->vz = 0;
    AddWorldEffect(0, 0, 7, 0);
    frame = &world_effect_frames[world_effect_kinds[7].frame];
    frame->w = frame->h = 16;
}

/*
 * @routine world 800B5314 StartWorldEntityEffect
 * WHAT IT DOES: Starts an effect at a model.
 * HOW: 1 sends eight pictures out in all directions. 2 drops one before the model at a random place. 3 to 6 are single
 *      pictures. 20 to 23 are the picture of the same number, higher up when the map is looked at in way 0.
 * Entry: the model, the effect. Exit: nothing.
 */
void StartWorldEntityEffect(Unit *unit, s32 effect)
{
    EffectFrame *frame;
    s32 way;

    START_TURN = unit->facing;
    *START_PLACE = unit->before;
    START_STEP->vx = START_STEP->vy = START_STEP->vz = 0;
    START_FROM->vx = START_FROM->vy = START_FROM->vz = 0;
    switch (effect) {
    case 20:
    case 21:
    case 22:
        START_FROM->vy = !GetWorldViewMode() ? 600 : 300;
        START_FROM->vz = -200;
        AddWorldEffect(unit->facing, 0, effect, 0);
        break;
    case 23:
        START_FROM->vy = !GetWorldViewMode() ? 600 : 300;
        START_FROM->vz = -200;
        START_STEP->vy = 50;
        AddWorldEffect(unit->facing, 0, effect, 0);
        break;
    case 1:
        START_TURN = 0;
        START_FROM->vz = 500;
        START_STEP->vz = 30;
        AddWorldEffect(0, 0, 28, 0);
        START_FROM->vz = -500;
        START_STEP->vz = -30;
        AddWorldEffect(0, 0, 32, 0);
        START_FROM->vz = 353;
        START_STEP->vz = 21;
        START_FROM->vx = 353;
        START_STEP->vx = 21;
        AddWorldEffect(0, 0, 35, 0);
        START_FROM->vx = -353;
        START_STEP->vx = -21;
        AddWorldEffect(0, 0, 29, 0);
        START_FROM->vz = -353;
        START_STEP->vz = -21;
        AddWorldEffect(0, 0, 31, 0);
        START_FROM->vx = 353;
        START_STEP->vx = 21;
        AddWorldEffect(0, 0, 33, 0);
        START_FROM->vz = 0;
        START_STEP->vz = 0;
        START_FROM->vx = 500;
        START_STEP->vx = 30;
        AddWorldEffect(0, 0, 34, 0);
        START_FROM->vx = -500;
        START_STEP->vx = -30;
        AddWorldEffect(0, 0, 30, 0);
        break;
    case 2:
        way = GetWorldRandom();
        START_STEP->vx = rcos(way * 16) >> 6;
        START_STEP->vy = 120;
        START_FROM->vz = 500;
        AddWorldEffect(way * 16, 0, 49, 20);
        break;
    case 3:
        START_FROM->vy = 300;
        START_FROM->vz = -1000;
        START_STEP->vy = 20;
        START_STEP->vz = -10;
        AddWorldEffect(unit->facing, unit->facing + (GetWorldRandom() - 128) * 8, 56, 1);
        break;
    case 4:
        START_FROM->vx = 30;
        START_FROM->vy = 400;
        START_FROM->vz = 500;
        AddWorldEffect(unit->facing, 0, 57, 0);
        frame = &world_effect_frames[world_effect_kinds[57].frame];
        frame->w = frame->h = 11;
        break;
    case 5:
        START_FROM->vx = 30;
        START_FROM->vy = 400;
        START_FROM->vz = 500;
        AddWorldEffect(unit->facing, 0, 58, 0);
        break;
    case 6:
        START_STEP->vy = 50;
        START_TURN = 0;
        AddWorldEffect(0, 0, 7, 0);
        frame = &world_effect_frames[world_effect_kinds[7].frame];
        frame->w = frame->h = 16;
        break;
    }
}

/*
 * @routine world 800B579C SetWorldEffectTimer
 * WHAT IT DOES: Starts an effect timer.
 * HOW: Fills its record; the effect starts for the first time in the next frame.
 * Entry: the timer, the kind of the model, the effect, the frames between two starts. Exit: nothing.
 */
void SetWorldEffectTimer(s32 number, s32 kind, s32 effect, s32 period)
{
    EffectTimer *timer;

    timer = &world_effect_timers[number];
    timer->kind = kind;
    timer->effect = effect;
    timer->period = period;
    timer->left = 0;
}

/*
 * @routine world 800B57C0 StopWorldEffectTimer
 * WHAT IT DOES: Stops an effect timer.
 * HOW: Sets its period to 0.
 * Entry: the timer. Exit: nothing.
 */
void StopWorldEffectTimer(s32 number)
{
    world_effect_timers[number].period = 0;
}

/*
 * @routine world 800B57DC UpdateWorldEffects
 * WHAT IT DOES: One frame of the pictures on the world map.
 * HOW: Gives the records that ended in the last frame back, now that they are no longer being drawn, draws all
 *      pictures, moves them on, and starts the effects whose timers have run out. A timer stops when no model of its
 *      kind is on the map.
 * Entry: nothing. Exit: nothing.
 */
void UpdateWorldEffects(void)
{
    EffectTimer *timer;

    if (world_effects_ended && world_effects_ended_last) {
        world_effects_ended_last->next = world_effects_free;
        world_effects_free = world_effects_ended;
        world_effects_ended = world_effects_ended_last = NULL;
    }
    DrawWorldEffects();
    MoveWorldEffects();
    for (timer = world_effect_timers; timer < world_effect_timers + 2; timer++) {
        if (timer->period > 0 && timer->left-- <= 1) {
            if (SelectEntityByModel(timer->kind)) {
                timer->left = timer->period;
                StartWorldEntityEffect(GetActiveWorldEntity(timer->kind), timer->effect);
            } else {
                timer->period = 0;
            }
        }
    }
}
