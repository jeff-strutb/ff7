/* What the shots, the moves of the units, the loading and the start of the Fort Condor battle share beside condor.h. */
#ifndef FORT_BATTLE_H
#define FORT_BATTLE_H

/* The notice comes first: it calls the routines for the sounds and the brightness, everything else has them in line. */
#include "condor.h"
#include "fort_notice.h"
#include "condor_inline.h"

#define MAP_TOP 1024                 /* heights in the data file count upwards from the map's lower edge */
#define NO_FREE_SLOT 0xFFFF
#define FIRST_SHOT_SLOT 40
#define SHOT_SLOTS_END 69
#define SECOND_MARKER_SLOT 67
#define FIRST_MARKER_SLOT 68
#define WAY_MARKER_SLOT 69
#define LOST_TARGET (-2)

/* What the player's cursor is used for, fort_cursor_mode. */
enum { CURSOR_CHOOSES = 1 };

/* What the battle ends with, fort_outcome. */
enum { ENEMY_LEADER_FELL = 1, ENEMY_REACHED_FORT = 2 };

/* The sound driver's next command as one record. The order of the stores needs it in some places. */
typedef struct {
    s16 command;
    s32 values[2];
} FortSoundCommand;

#define FORT_SOUND (*(FortSoundCommand *)&sound_command)

/* A place on the map. */
typedef struct { s16 x, y, z; } FortPlace;

/* A unit that is to be made. */
typedef struct {
    u8 kind;
    u8 x, y;                         /* place in steps of 16, upwards */
    u8 route;
    u16 time;                        /* second at which an enemy comes */
    u8 attackWay;
    u8 pad07;
} NewFortUnit;                       /* 0x08 */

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

extern NewFortUnit *new_fort_unit;
extern FortExplosion fort_explosions[];
extern FoundFortUnit fort_hurt_units[];
extern s16 fort_hurt_unit_count;
extern FoundFortUnit fort_prey[];
extern s16 fort_prey_count;
extern FortCursor fort_target;
extern s16 fort_outcome;
extern u16 fort_model_divisor;
extern s16 fort_unit_fading;
extern s32 fort_enemy_advance;
extern u8 fort_kept_step_rest_x;
extern u8 fort_kept_step_rest_y;
extern FortPlace fort_kept_unit_place;
extern FortPlace fort_kept_model_place;
extern s16 fort_speed;
extern s16 fort_aim_range;
extern MATRIX fort_camera;
extern MATRIX fort_view;
extern u8 fort_marker_heights[];

extern s32 rsin();
extern s32 rcos();

/* Routines of the rest of the program. */
s16 IsOutsideFortGround(FortGroundPiece *piece, s16 x, s16 y);
s16 FindFortGroundBeside(FortUnit *unit);
s16 WalkAlongGroundEdge(FortUnit *unit);
s32 ControlFortBattle(MATRIX *view, MATRIX *unused);
void SetFortShadedModel(FortUnit *unit, s16 which);
void SetFortUnitModel(FortUnit *unit);
void TakeNextFortRoutePoint(FortUnit *unit);
s16 CreateFortUnit(FortUnit *unit, NewFortUnit *entry, s32 slot, FortPlace *place);
void PlaceFirstFortUnits(void);
void SendFortUnitToTarget(FortUnit *unit);
s16 HitFortEnemies(FortUnit *shot);
s16 HitFortAlly(FortUnit *shot);

/* fort_shots.c */
s16 StartFortExplosion(FortUnit *unit);
void SetFortWayFromAngle(s16 angle, s16 radius);
s16 CreateFortShot(FortUnit *shooter, s16 which);
void PlaceFortMarkers(void);
void CreateFortMarkers(void);
/* fort_packets.c */
void SetupFortPackets(FortBuffer *buffer, u16 page, u16 palette, s16 half);
/* fort_loading.c */
void LoadFortCamera(s32 x, s32 y, s32 unused);
void LoadFortUnitData(void);
/* unit_moves.c */
void AnimateFortUnits(void);
s32 UpdateFortUnits(void);
void CountFortUnitStun(FortUnit *unit);
void MoveFortUnitOn(FortUnit *unit, s32 slot);
void FightFortOpponent(FortUnit *unit, s32 slot);
void TurnFortUnitToGoal(FortUnit *unit);
void RunFortUnitRole(FortUnit *unit, s32 slot);
void StepWalkingFortUnit(FortUnit *unit);
void StepFortUnit(FortUnit *unit);
void MeetFortOpponent(FortUnit *unit, s32 slot);
/* unit_roles.c */
s16 RunFortEnemy(FortUnit *unit);
void RunFortShooter(FortUnit *unit);
s16 TryFortArrow(FortUnit *unit);
void RunFortFighter(FortUnit *unit);
void RunFortArcher(FortUnit *unit);
void RunFortHealer(FortUnit *unit);
void RunFortWorker(FortUnit *unit);
/* fort_start.c */
void RunFortRequest(s16 request);
void StartFortBattle(void);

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

/* CanFortUnitFight: the same as in unit_moves.c, copied into the places that use it. */
extern __inline__ s16 CanFortUnitFight(FortUnit *unit)
{
    s16 can;

    can = 0;
    switch (unit->role) {
    case 1:
    case 2:
    case 5:
    case 6:
    case 7:
        can = 1;
        break;
    }
    return can;
}

/* Goes one step on in the animation of a unit and gives the step's word, 0 at the end. */
extern __inline__ u16 TakeFortPose(FortUnit *unit)
{
    u16 *data;
    s16 pose;
    u16 word;

    word = unit->poseScript + unit->poseOffset;
    data = (u16 *)(FORT_DATA + word);
    word = *data;
    if (word == 0xFFFF) {
        unit->poseTime = 255;
        SetFortUnitModel(unit);
        return 0;
    }
    if (word == 0xFFFE) {
        unit->poseOffset = 0;
        word = unit->poseScript;
        data = (u16 *)(FORT_DATA + word);
        word = *data;
    }
    pose = word & 0xFF;
    if (word & 0x80) {
        pose &= 0x7F;
        pose = 0;
    }
    unit->pose = pose;
    unit->poseTime = word >> 8;
    if (!(word & 0x80)) {
        SetFortUnitModel(unit);
    }
    unit->poseOffset += 2;
    return word;
}

#endif
