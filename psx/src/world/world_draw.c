/* The drawing of the models on the world map, and what they do at the end of a frame. */
#include "world_models.h"
#include "gte.h"
#include "world_gte.h"

/* One movement of a model. */
typedef struct {
    u16 frames;
    u16 unk02;
    s32 unk04, unk08, unk0C;
} Motion;

/* A loaded model's data. */
typedef struct {
    u8 unk00;
    s8 state;
    u8 unk02, unk03;
    u8 motions;                 /* 04: how many there are */
    u8 turn_x, turn_y, turn_z;  /* 05: a full circle is 0x100 */
    s32 x, y, z;                /* 08: from the middle of the view, a quarter of the map's units */
    s32 unk14;
    u16 unk18;
    u16 motion_offset;          /* 1A */
    u8 *data;                   /* 1C */
} Model;

#define MOTIONS(model) ((Motion *)((model)->data + (model)->motion_offset))

extern s32 unit6_motion_state;

void SetWorldPointMatrix(SVECTOR *);
s32 GetWorldCurveStart(void);
s32 GetPlayerTerrain(void);
Model *GetWorldModel(s32);
s32 IsWorldModelInMask(s32, u8);
s32 IsChocoboModel(u8);
void GetWorldViewCentre(VECTOR *);
void GetPlayerGroundNormal(VECTOR *);
s16 GetWorldAngle(s32, s32);
void PrepareWorldModel(Model *, Unit *, s16, s32, SVECTOR *);
void AddWorldEntityEffects(Unit *, s32);
s32 GetWorldBufferIndex(void);
s32 GetWorldViewRoll(void);
void RotateWorldOffset(SVECTOR *, s16);
void DrawWorldEntityShadow(Unit *);

/*
 * @routine world 800AA8F8 GetHorizonDrop
 * WHAT IT DOES: Gives how far a thing on the ground sinks because the map is drawn round like a ball.
 * HOW: Has the geometry processor bring the place to the screen. What lies farther than the view's own
 *      distance is lowered by the square of the rest and by the square of its place left or right.
 * Entry: the place in x and z from the middle of the view. Exit: what to take from the height.
 */
s32 GetHorizonDrop(s32 x, s32 z)
{
    SVECTOR place = { 0, 0, 0, 0 };
    s32 depth;
    s32 screen;
    s16 across;

    SetWorldPointMatrix(&place);
    place.vx = x;
    place.vy = 0;
    place.vz = z;
    gte_LoadV0(&place);
    gte_rtps();
    gte_StoreDepth(&depth);
    gte_StoreXY(&screen);
    across = screen;
    depth -= GetWorldCurveStart();
    depth = depth > 0 ? ((depth * depth) >> 12) + ((across * across) >> 10) : 0;
    return depth >> 2;
}

/*
 * @routine world 800AAA00 GetBuggyAnimation
 * WHAT IT DOES: Chooses the movement of the model of kind 6 while it moves.
 * HOW: Four states in unit6_motion_state: 1 the usual one, 2 on the way to ground 11, 3 on it, 4 on the way back.
 *      The two ways last until their sixth frame. A new state starts at frame 0. Ground 4 counts as 11
 *      for leaving.
 * Entry: the model's frame. Exit: the state, which is the movement's number.
 */
s32 GetBuggyAnimation(u8 *frame)
{
    s32 before;
    s32 ground;

    before = unit6_motion_state;
    ground = GetPlayerTerrain();
    switch (unit6_motion_state) {
    case 1:
        if (ground == 11) {
            unit6_motion_state = 2;
        }
        break;
    case 2:
        if (*frame > 5) {
            unit6_motion_state = 3;
        }
        break;
    case 3:
        if (ground != 4 && ground != 11) {
            unit6_motion_state = 4;
        }
        break;
    case 4:
        if (*frame > 5) {
            unit6_motion_state = 1;
        }
        break;
    default:
        unit6_motion_state = 1;
    }
    if (unit6_motion_state != before) {
        *frame = 0;
    }
    return unit6_motion_state;
}

/*
 * @routine world 800AAB18 PrepareWorldEntity
 * WHAT IT DOES: Draws a model on the world map.
 * HOW: Only one that is marked to be drawn, is not hidden, and has its data in memory. The pose is the one a
 *      script set, or comes from how far the model went since the last frame. The place is counted from the
 *      middle of the view in the map's ring. In the air the player's model takes the three angles of
 *      SetPlayerEntityTilt. Kind 6 leans with the slope of the ground, softened over some frames. What a model
 *      carries is drawn at the same place. Then the frame goes on by the model's rate, and the place of the
 *      shadow is put into the free halves of its polygon.
 * Entry: the model. Exit: nothing.
 */
void PrepareWorldEntity(Unit *unit)
{
    VECTOR view;
    SVECTOR turn;
    VECTOR slope;
    Model *model;
    Model *carried;
    POLY_FT4 *shadow;
    s32 x, z;
    s32 way;
    s32 other;
    s32 frame;
    s32 sunk;
    s16 pose;

    if (unit->flags & HIDDEN) {
        unit->flags &= 0xFF & ~SHOWN;
    }
    if (unit && player_unit && unit->flags & SHOWN) {
        model = GetWorldModel(unit->kind);
        if (!model) {
            unit->flags &= 0xFF & ~SHOWN;
            return;
        }
        carried = NULL;
        if (unit->carried && !(carried = GetWorldModel(unit->carried->kind))) {
            unit->carried->flags &= 0xFF & ~SHOWN;
            return;
        }
        way = 0;
        if (unit->pose) {
            pose = unit->pose > 0 ? unit->pose : 0;
        } else {
            x = ABS(unit->pos.vx - unit->before.vx);
            if (x >= 0x24000) {
                x = MAP_WIDTH - x;
            }
            other = ABS(unit->pos.vz - unit->before.vz);
            if (other >= 0x1C000) {
                other = MAP_DEPTH - other;
            }
            way = x * x + other * other;
            pose = way >= 100;
            if (unit->kind == 6) {
                unit->rate = (unit == player_unit) * 32;
                pose = way ? GetBuggyAnimation(&unit->frame) : 0;
            } else if (IsWorldModelInMask(1 << 13, unit->kind)) {
                if (way > 0) {
                    unit->rate = 32;
                } else {
                    unit->rate = 0;
                }
            }
        }
        model->state = -1;
        if (pose >= model->motions) {
            pose = model->motions - 1;
        }
        if (unit->frame >= MOTIONS(model)[pose].frames) {
            unit->frame = unit->flags & HOLDS_LAST ? MOTIONS(model)[pose].frames - 1 : 0;
        }
        x = z = 0;
        sunk = 0;
        turn.vx = turn.vy = turn.vz = 0;
        if (unit->flags & IN_AIR && unit == player_unit) {
            model->turn_x = player_air_angle_x - 0x40;
            model->turn_y = 0;
            model->turn_z = 0;
            model->x = 0;
            model->y = (unit->pos.vy - worldViewHeight) / 4;
            model->z = 0;
            turn.vy = player_air_angle_y + unit->facing + unit->lean;
            turn.vz = player_air_angle_z;
        } else {
            GetWorldViewCentre(&view);
            x = unit->pos.vx - view.vx;
            if (x < -0x24000) {
                x += MAP_WIDTH;
            } else if (x >= 0x24000) {
                x -= MAP_WIDTH;
            }
            model->x = x / 4;
            z = unit->pos.vz - view.vz;
            if (z < -0x1C000) {
                z += MAP_DEPTH;
            } else if (z >= 0x1C000) {
                z -= MAP_DEPTH;
            }
            model->z = z / 4;
            if (unit != player_unit) {
                sunk = GetHorizonDrop(x, z);
            }
            other = unit->pos.vy - worldViewHeight + unit->lift;
            model->y = (other - sunk) / 4;
            model->turn_x = 0xC0;
            model->turn_y = (unit->facing + unit->lean) >> 4;
            model->turn_z = 0;
        }
        if (carried) {
            carried->x = model->x;
            carried->y = model->y;
            carried->z = model->z;
            carried->turn_x = model->turn_x;
            carried->turn_y = model->turn_y;
            carried->turn_z = model->turn_z;
        }
        if (unit->kind == 6) {
            frame = unit->frame;
            if (player_unit->kind == 6) {
                if (player_unit->flags & MOVED) {
                    GetPlayerGroundNormal(&slope);
                    unit6_tilt_x = (unit6_tilt_x * 3 - GetWorldAngle(slope.vz, -slope.vy)) >> 2;
                    unit6_tilt_z = (unit6_tilt_z * 3 - GetWorldAngle(slope.vx, -slope.vy)) >> 2;
                }
            }
            turn.vx = unit6_tilt_x;
            turn.vz = unit6_tilt_z;
            PrepareWorldModel(model, unit, pose, frame, &turn);
        } else {
            PrepareWorldModel(model, unit, pose, unit->frame, &turn);
        }
        if (carried) {
            if (unit->kind == 3) {
                if (unit->carried) {
                    PrepareWorldModel(carried, NULL, 0, unit->carried->frame, &turn);
                }
            } else {
                PrepareWorldModel(carried, NULL, pose ? 3 : 2, unit->frame, &turn);
            }
        }
        AddWorldEntityEffects(unit, unit->flags & MOVED);
        if (unit->rate >> 4) {
            unit->frame += (unit->ticks += worldFrameStep) / (unit->rate >> 4);
            unit->ticks = unit->ticks % (unit->rate >> 4);
        }
        if (unit->kind == 3) {
            if (unit->flags & IN_AIR) {
                unit->rate = 32;
            } else if (unit->rate) {
                unit->rate++;
            }
            if (way >= 200 && unit->carried) {
                if (++unit->carried->frame >= MOTIONS(carried)->frames) {
                    unit->carried->frame = 0;
                }
            }
        } else if (unit->kind == 5) {
            if (unit == player_unit) {
                unit->rate = 32;
            } else if (unit->rate) {
                unit->rate++;
            }
        }
        shadow = &unit->shadow[GetWorldBufferIndex()];
        turn.vx = turn.vz = 0;
        if (unit->kind == 3) {
            turn.vx = -10;
            turn.vz = 80;
        } else if (unit->kind == 11) {
            turn.vz = -360;
        }
        RotateWorldOffset(&turn, unit->facing + unit->lean + GetWorldViewRoll() * 4);
        shadow->pad1 = x + turn.vx;
        unit->shade_y = unit->floor - sunk;
        shadow->pad2 = z + turn.vz;
    }
}

/*
 * @routine world 800AB36C GetBuggyTilt
 * WHAT IT DOES: Gives how the model of kind 6 leans with the ground.
 * HOW: Copies the two softened angles; the one about y is 0.
 * Entry: where to put them. Exit: nothing.
 */
void GetBuggyTilt(SVECTOR *turn)
{
    if (turn) {
        turn->vx = unit6_tilt_x;
        turn->vy = 0;
        turn->vz = unit6_tilt_z;
    }
}

/*
 * @routine world 800AB398 DrawEntityShadowIfNeeded
 * WHAT IT DOES: Draws the shadow of a model, where it has one.
 * HOW: Kinds 0 to 2 but in poses 2 to 5, and kinds 4, 19, 41 and 42, have one on some kinds of ground, the
 *      player's only while its height is not softened. Kinds 3 and 11 always have one.
 * Entry: the model. Exit: nothing.
 */
void DrawEntityShadowIfNeeded(Unit *unit)
{
    if (unit && player_unit && unit->flags & SHOWN) {
        if ((((IsWorldModelInMask(7, unit->kind) && (unit->pose < 2 || unit->pose > 5)) || IsChocoboModel(unit->kind))
                && (unit != player_unit || !player_height_step) && (0x311B6F05 >> (unit->terrain & 0x1F)) & 1)
            || unit->kind == 3 || unit->kind == 11) {
            DrawWorldEntityShadow(unit);
        }
    }
}

/*
 * @routine world 800AB48C MapUnitEndFrame
 * WHAT IT DOES: Ends the frame for a model.
 * HOW: Forgets the model it ran into once one of the two has moved, and keeps its place as the last one.
 * Entry: the model. Exit: nothing.
 */
void MapUnitEndFrame(Unit *unit)
{
    if (unit->touched && (unit->flags & MOVED || unit->touched->flags & MOVED)) {
        unit->touched = NULL;
    }
    unit->before = unit->pos;
}

/*
 * @routine world 800AB4F4 StartWorldEntityFrame
 * WHAT IT DOES: Ends the frame for all models on the map.
 * HOW: Calls MapUnitEndFrame for each, then clears the three flags that hold for one frame.
 * Entry: nothing. Exit: nothing.
 */
void StartWorldEntityFrame(void)
{
    Unit *unit;

    for (unit = active_units; unit; unit = unit->next) {
        MapUnitEndFrame(unit);
    }
    for (unit = active_units; unit; unit = unit->next) {
        unit->flags &= 0xFF & ~(MOVED | SHOWN | KEEPS_HEIGHT);
    }
}

/*
 * @routine world 800AB570 DrawWorldEntities
 * WHAT IT DOES: Draws all models on the map and then their shadows.
 * HOW: Goes through the list twice.
 * Entry: nothing. Exit: nothing.
 */
void DrawWorldEntities(void)
{
    Unit *unit;

    for (unit = active_units; unit; unit = unit->next) {
        PrepareWorldEntity(unit);
    }
    for (unit = active_units; unit; unit = unit->next) {
        DrawEntityShadowIfNeeded(unit);
    }
}
