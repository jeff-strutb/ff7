/* What the ground, the cursor, the orders, the hiring and the damage of the Fort Condor battle share beside condor.h. */
#ifndef FORT_PLAY_H
#define FORT_PLAY_H

/* condor.h declares two of these with other results than they have, and the count of a model as a byte where this part
 * writes a word. The declarations this part needs stand below. */
#define OpenFortOrders func_800A93A0_in_condor_h
#define StartFortAnimation func_800AC498_in_condor_h
#define fort_fading_model D_80107C28_in_condor_h
#define fort_models D_800C0990_in_condor_h
#include "condor.h"
#undef fort_fading_model
#undef fort_models
#undef OpenFortOrders
#undef StartFortAnimation
#include "condor_inline.h"

#define MAP_TOP 1024                 /* heights in the data file count upwards from the map's lower edge */
#define NO_UNIT 255
#define NO_FREE_SLOT 0xFFFF
#define FIRST_WHEEL_SLOT 52
#define SKY_HEIGHT 40

/* What the player's cursor is used for, fort_cursor_mode. */
enum { CURSOR_CHOOSES = 1, CURSOR_IN_ORDERS = 2, CURSOR_AIMS = 3 };

/* A place on the map. */
typedef struct { s16 x, y, z; } FortPlace;

/* A unit that is to be made, as the lists of the data file have it. */
typedef struct {
    u8 kind;                         /* 255 ends a list */
    u8 x, y;                         /* place in steps of 16, upwards */
    u8 route;
    u16 time;                        /* second at which an enemy comes */
    u8 attackWay;
    u8 pad07;
} NewFortUnit;                       /* 0x08 */

/* A unit whose place was kept for another try. */
typedef struct {
    s16 x, y;                        /* x is -1 behind the last one */
    u16 kind;
    u16 turn;
} KeptFortUnit;                      /* 0x08 */

/* What the data file says of a kind of unit. */
typedef struct {
    u16 price;
    u8 health;
    u8 unk03, unk04;
    u8 attack;
    u8 role;
    u8 reach;                        /* in steps of 16 */
    u8 unk08, unk09, sight, unreadValue;
    u8 moveDelay;
    u8 width, height;
    u8 restTime, aimTime;
    u8 unk11[0xF];
} FortKindData;                      /* 0x20 */

/* One explosion on the map. */
typedef struct {
    s16 x, y, z;
    s16 pad06;
    u8 frame;                        /* step of the explosion; 255 marks a free place */
    u8 frameTime;                    /* frames until the next step */
    u8 picture;
    u8 attack;                       /* of the unit that shot */
    u8 attackKind;
    u8 pad0D[3];
} FortExplosion;                     /* 0x10 */

/* A shaded model and the number of its faces. */
typedef struct {
    FortShadedFace *faces;
    s16 count;
    s16 pad;
} FortShadedList;                    /* 0x08 */

/* The three shaded models and the models of the units, with the count as a word. */
typedef struct {
    s32 count;
    FortShadedFace faces[52];
} FortShadedModelOut;                /* 0x1524 */

typedef struct {
    s32 count;
    FortFace faces[52];
} FortModelOut;                      /* 0x1044 */

/* A point of a model in the model file. */
typedef struct { s16 x, y, z; } FortPoint;

/* A face in the model file: its colours and the numbers of its points. */
typedef struct {
    u8 r0, g0, b0, r1, g1, b1, r2, g2, b2;
    u8 corners[3];
} FortFaceData;                      /* 0x0C */

/* The picture of the question whether the battle shall be left. */
#define FORT_QUESTION_PIXELS ((u32 *)0x80196840)

extern FortShadedModelOut fort_fading_model[];
extern FortModelOut fort_models[];
extern KeptFortUnit kept_fort_units[];
extern NewFortUnit *new_fort_unit;
extern FortShadedList fort_shaded_lists[];
extern FortCursor fort_target;
extern FortCursor last_fort_cursor;
extern s32 last_fort_buttons;
extern s16 fort_hire_choice;
extern u16 fort_model_divisor;
extern u16 fort_cursor_hold_time;
extern s16 fort_aim_before;
extern s16 fort_hire_request;
extern s16 hire_wheel_angle;
extern s16 hire_wheel_speed;
extern s16 hire_wheel_choice;
extern s16 hired_fort_slot;
extern s16 hire_unit_turn;
extern s16 hire_marker_turn;
extern s16 fort_unit_too_dear;
extern s16 fort_button_wait;
extern s16 hire_first_kind;
extern s16 hire_kind_count;
extern s16 hire_kind_angle;
extern s32 fort_enemies_sent;
extern s32 chosen_fort_side;
extern s32 fort_no_choice_first;
extern s32 fort_no_choice_second;
extern u8 fort_order_count;
extern u8 fort_order_first;
extern u8 fort_order_second;
extern u8 fort_order_third;
extern u8 hire_kinds[];
extern FortCursor fort_kept_model_place;
extern s16 ground_place_angle;
extern s16 ground_first_angle;
extern s16 ground_second_angle;
extern s32 fort_wave_time;
extern u16 fort_target_allowed;
extern s16 fort_speed;
extern s16 fort_aim_range;
extern s16 next_enemy_time;
extern s16 fort_wave_seconds;
extern MATRIX fort_camera;
extern MATRIX fort_view;
extern s16 fort_aim_angle;
extern SVECTOR hire_unread_turn;
extern VECTOR hire_unread_place;
extern FortPlace hire_ring_place;

extern s32 StoreImage();
extern s32 rand(void);
extern s32 PadReadBoth(void);

/* fort_ground.c */
s16 IsOutsideFortGround(FortGroundPiece *piece, s16 x, s16 y);
s16 FindFortGround(FortUnit *unit);
s16 FindFortGroundBeside(FortUnit *unit);
s16 WalkAlongGroundEdge(FortUnit *unit);
s32 TestFortUnitSides(FortUnit *unit, FortUnit *other, s16 way);
s16 SlideFortUnit(FortUnit *unit);
/* unit_list_opening.c */
void RunFortUnitList(void);
/* fort_control.c */
s16 OpenFortOrders(void);
s16 CheckFortPlaceToHire(void);
void OpenFortHelp(void);
s32 ControlFortBattle(MATRIX *view, MATRIX *unused);
/* unit_models.c */
void SetFortShadedModel(FortUnit *unit, s16 which);
void SetFortUnitModel(FortUnit *unit);
/* unit_creation.c */
void TakeNextFortRoutePoint(FortUnit *unit);
u16 StartFortAnimation(FortUnit *unit);
s16 IsFortPlaceBlocked(s16 kind, FortPlace *place);
s16 IsFortGroundMissing(s16 kind, FortPlace *place);
s16 CreateFortUnit(FortUnit *unit, NewFortUnit *entry, s32 slot, FortPlace *place);
void PlaceFirstFortUnits(void);
void SendFortEnemies(void);
/* unit_orders.c */
void ChooseFortOrder(void);
void GiveFortOrder(void);
void SendFortUnitToTarget(FortUnit *unit);
void CarryOutFortOrder(s32 slot);
void DismissFortUnit(void);
/* hire_wheel.c */
s16 OpenHireWheel(void);
s16 HireFortUnit(s16 kind);
/* unit_damage.c */
void HurtFortUnit(FortUnit *unit);
s16 HitFortEnemies(FortUnit *shot);
s16 HitFortAlly(FortUnit *shot);
/* explosion.c */
void DrawFortExplosion(POLY_FT4 *poly, FortExplosion *explosion);

/* Routines of the rest of the program. */
void SetFortWayFromAngle(s16 angle, s16 radius);
void AnimateFortUnits(void);

/* SetFortStep: the same as in fort_steps.c, copied into the places that use it. */
extern __inline__ void SetFortStep(s32 fromX, s32 fromY, s32 toX, s32 toY)
{
    s32 part;

    fort_walk_rest_x = fort_walk_rest_y = 0;
    fort_walk_goes_left = fort_walk_goes_up = 0;
    fort_walk_left_x = toX - fromX;
    if (fort_walk_left_x < 0) {
        fort_walk_goes_left = 1;
        fort_walk_left_x = -fort_walk_left_x;
    }
    fort_walk_left_y = toY - fromY;
    if (fort_walk_left_y < 0) {
        fort_walk_goes_up = 1;
        fort_walk_left_y = -fort_walk_left_y;
    }
    if (fort_walk_left_x >= fort_walk_left_y) {
        fort_step_x = 256;
        part = fort_walk_left_y * 256;
        if (!part) {
            fort_step_y = 1;
        } else {
            fort_step_y = part / fort_walk_left_x;
        }
        if (!fort_step_y) {
            fort_step_y = 1;
        }
    } else {
        fort_step_y = 256;
        part = fort_walk_left_x * 256;
        if (!part) {
            fort_step_x = 1;
        } else {
            fort_step_x = part / fort_walk_left_y;
        }
        if (!fort_step_x) {
            fort_step_x = 1;
        }
    }
    if (fort_walk_goes_left) {
        fort_step_x = -fort_step_x;
    }
    if (fort_walk_goes_up) {
        fort_step_y = -fort_step_y;
    }
}

/* CloseFortOrders: ends the menu of orders and lets the player choose a unit again. */
extern __inline__ void CloseFortOrders(void)
{
    fort_cursor_mode = CURSOR_CHOOSES;
    BrightenFort();
    chosen_fort_unit = -1;
    fort_cursor_moved = 1;
}

/* Gives a unit the next number of its kind, from 1 to 99. */
extern __inline__ void NumberFortUnit(FortUnit *unit)
{
    u8 number;

    number = next_fort_unit_numbers[unit->kind];
    unit->number = number;
    number++;
    if (number >= 100) {
        number = 1;
    }
    next_fort_unit_numbers[unit->kind] = number;
}

/* The first free slot from one up to another, or NO_FREE_SLOT. */
extern __inline__ u16 FindFreeFortUnit(s32 first, s32 end)
{
    FortUnit *unit;
    s32 i;

    unit = &fort_units[first];
    for (i = first; i < end; i++) {
        if (!unit->flags) {
            return i;
        }
        unit++;
    }
    return NO_FREE_SLOT;
}

/* Shows a message from the next frame on. */
extern __inline__ void SetFortMessage(s16 message)
{
    next_fort_message = message;
}

#endif
