/* What the files of the Fort Condor battle share: its records, its globals and the routines called from several files. */
#ifndef CONDOR_H
#define CONDOR_H

#include "ff7.h"

#define UNIT_SLOTS 70                /* 0-19 own units, 20-39 enemies, 40-51 shots, 52-62 the ring, 64-66 beside the ring, 67-69 markers */
#define FIRST_ENEMY_KIND 16
#define NO_PIECE (-1)
#define MAP_TILES 294                /* 14 rows of 21 */
#define DAMAGE_NUMBERS 16
#define DAMAGE_PICTURES 59           /* the pictures from here on show the damage numbers */

/* Five points: the last one is the first again. */
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; u32 pad; } LINE_F4;
/* Moves the drawing's origin. */
typedef struct { u32 tag; u32 code[2]; } DR_OFFSET;

/* The steps of the states a battle goes through, fort_state. */
enum {
    FORT_RUNS = 0,
    FORT_CANCELS = 1,
    FORT_WALKS_TO_NOTICE = 2,
    FORT_WALKS_TO_UNIT = 3,
    FORT_OPENS = 4,
    FORT_FIRST_BLOW = 5,
    FORT_SECOND_BLOW = 6,
    FORT_HIRES = 7,
    FORT_AIMS_NEW_UNIT = 8,
    FORT_LOOKS_ROUND = 9,
    FORT_ASKS = 10,
    FORT_ENDS_IN_DEFEAT = 11,
    FORT_ENDS_IN_VICTORY = 12,
    FORT_WALKS = 13,
    FORT_SHOWS_HELP = 14,
    FORT_SHOWS_LIST = 15,
    FORT_AIMS_UNIT = 16,
    FORT_SHOWS_NOTICE = 17
};

/* One unit, shot or marker of the battle. */
typedef struct {
    u16 flags;                       /* 0 marks a free place */
    u8 task, lastOrder;
    u8 actionFlags;                  /* bits for walking, fighting, healing and shooting */
    u8 fadeTime;                     /* counts down while a fallen unit fades */
    u16 kind;                        /* 16 and above are enemies */
    s16 slot;
    u16 ground;                       /* piece of ground it stands on */
    s16 arrivalTime, fallSpeed;
    u8 health;
    u8 fullHealth;
    u8 attack;
    u8 role;                         /* stands, walks, shoots, heals or mends */
    u8 reach, unk15, sight, unreadValue;
    u16 waitTime;                    /* frames until it moves again */
    u16 moveDelay;                   /* frames from one move to the next */
    u16 stunTime, searchDelay;
    u8 attackWay;
    u8 number;                       /* shown behind the name */
    u8 width, height;                /* how much of the map it covers */
    u16 routePoint;
    u16 targetX, targetY;            /* place it walks to */
    u8 action;                       /* the animation: 0 standing, 2 fighting, 3 being hit */
    u8 pose;
    u8 poseTime;                     /* 255 when the animation is over */
    u8 hitStep;                      /* step of the blow against another unit */
    u8 hitValue;
    u8 clearedWithHit;
    u16 poseScript, poseOffset, heading;
    s16 turnY;
    u16 swing;
    u8 restX, restY, restTime, aimTime;
    u16 pauseLeft;
    u8 targetSlot;
    u8 opponent;                     /* slot of the unit it fights with, or 255 */
    u8 slideWay;
    u8 attackKind;                   /* what its damage is looked up by; an effect keeps its owner's slot here */
    s32 effect;                      /* slot of the picture of its blow, 255 when there is none */
    s16 x, y;                        /* place on the map */
    s16 z, unk4E;
    SVECTOR place;                   /* place the model is drawn at */
    s16 stepX, stepY;
    s16 stepZ, unk5E;
    SVECTOR tilt;
    VECTOR scale;
} FortUnit;                          /* 0x78 */

/* A face of a unit's model: a triangle for each of the two draw buffers and its corners. */
typedef struct {
    POLY_G3 polys[2];
    SVECTOR points[3];
} FortFace;                          /* 0x50 */

typedef struct {
    u8 count;
    u8 pad[3];
    FortFace faces[52];
} FortModel;                         /* 0x1044 */

/* The same with a texture, for the unit that fades and for the markers. */
typedef struct {
    POLY_GT3 polys[2];
    SVECTOR points[3];
} FortShadedFace;                    /* 0x68 */

typedef struct {
    u8 count;
    u8 pad[3];
    FortShadedFace faces[52];
} FortShadedModel;                   /* 0x1524 */

typedef struct { s16 x, y; } FortCursor;
typedef struct { s16 x, y, z; } FortStep;

/* A picture made of tiles of 16 by 16. */
typedef struct {
    u16 first;                       /* its first sprite in both draw buffers */
    u16 columns, rows;
    u16 x, y;
    s16 unk0A;
    FortCursor *shift;               /* a place it is drawn relative to, or none */
    DR_MODE mode;
} FortPicture;                       /* 0x1C */

/* One sloping piece of the ground. */
typedef struct {
    u8 normal[8];
    SVECTOR corners[3];
    s16 neighbours[3];               /* the pieces beside it, -1 when there is none */
    u8 unk26[0x1A];
    s16 left, right, top, bottom;
    s16 pitch, roll;                 /* the tilt a unit gets on it */
} FortGroundPiece;                   /* 0x4C */

/* The shade behind the list of units. */
typedef struct {
    DR_MODE mode;
    POLY_F4 polys[2];
} FortShade;

/* All that is drawn in one frame. There are two of them, one is filled while the other is shown. */
typedef struct {
    DRAWENV drawEnv;                 /* 0000 */
    DISPENV dispEnv;                 /* 005C */
    u32 ot[4096];                    /* 0070 */
    SPRT_16 sprites[300];            /* 4070 */
    SPRT_16 tiles[MAP_TILES];        /* 5330: the map */
    DR_MODE tileModes[8];            /* 6590 */
    DR_MODE limitMode;               /* 65F0 */
    DR_MODE unk65FC;                 /* 65FC */
    struct { DR_OFFSET packet; s16 ofs[2]; } offsets[6];   /* 6608 */
    u8 unk6668[0x120];               /* 6668 */
    FortShade shade;                 /* 6788 */
    SVECTOR shadeCorners[4];         /* 67C4 */
    POLY_F3 marks[4];                /* 67E4: the chosen piece of ground and the ones beside it */
    POLY_FT4 explosions[8];          /* 6834 */
    POLY_FT4 ringBack;               /* 6974 */
    LINE_F2 limitLine;               /* 699C */
    u8 unk69AC[0x10];                /* 69AC */
} FortBuffer;                        /* 69BC */

/* A number that rises from a unit. */
typedef struct {
    s16 frame;                       /* 0 marks a free one; the top bit is set when it heals */
    s16 amount;
    s16 x, y;
} DamageNumber;

typedef struct {
    FortUnit *unit;
    s16 slot;
} FoundFortUnit;

/* A unit in the list that is laid out over the map. */
typedef struct {
    s16 x, y;
    s16 z, unk06;
    s16 homeX, homeY, homeZ;         /* the place it came from */
    s16 unk0E;
    s16 targetX, targetY, targetZ;
    s16 unk16;
    FortUnit *unit;
    s16 unk1C;
    u16 slot;
    u16 homeTurn;
    u16 homeHeading;
    u16 stepX, stepY;                /* 256ths of a pixel */
    u8 restX, restY;
    u8 unk2A[2];
} FortListEntry;                     /* 0x2C */

/* The colours of a face, one for each corner. */
typedef struct {
    u8 r0, g0, b0, r1, g1, b1, r2, g2, b2;
    u8 pad[3];
} FortFaceColours;

/* A model that gets new colours. */
typedef struct {
    FortFace *faces;
    FortFaceColours *colours;
    s16 count;                       /* the top bit asks for the blue tint */
    s16 pad;
} FortColourChange;

/* What the data file says of a kind of unit. */
typedef struct {
    u16 price;
    u8 health;
    u8 unk03, unk04;
    u8 attack;
    u8 unk06;
    u8 reach;
    u8 unk08[0x18];
} FortKind;                          /* 0x20 */

/* What the drawing of a model keeps in the fast RAM. */
typedef struct {
    u32 *ot;
    s32 facing;
    s32 depth;
} FortFaceWork;

/* The data file at 80180000. Its first words are the places of its parts. */
#define FORT_DATA ((u8 *)0x80180000)
/* Pictures of digits and letters, 32 words to a line; an entry is 8 pixels of a line. */
#define FORT_GLYPHS ((s32 (*)[32])0x80198880)

/* The sound driver's next command. */
extern s16 sound_command;
extern s32 sound_first_value;
extern s32 sound_second_value;

extern FortUnit fort_units[];
extern FortModel fort_models[];
extern FortShadedModel fort_fading_model;
extern FortShadedModel fort_second_marker_model;
extern FortShadedModel fort_first_marker_model;
extern FortPicture fort_pictures[];
extern FortGroundPiece fort_ground[];
extern LINE_F4 fort_ground_outlines[][512];
extern FortBuffer fort_buffers[];
extern FortBuffer *fort_current_buffer;
extern s16 fort_next_sprite;
extern s32 fort_text_pixels[];
extern s32 fort_money_pixels[];
extern RECT fort_picture_area;
extern RECT hire_text_area;
extern RECT fort_title_area;
extern s16 damage_number_added;
extern s16 next_fort_message;
extern s32 damage_number_pixels[][32];
extern FoundFortUnit found_fort_units[];
extern s16 found_fort_unit_count;
extern u8 next_fort_unit_numbers[];
extern FortListEntry fort_list[];
extern s16 fort_list_count;
extern s16 fort_list_choice;
extern s16 fort_list_answer;
extern s16 fort_list_closed;
extern u16 fort_unit_before_list;
extern FortColourChange fort_colour_changes[];
extern s32 fort_colour_change_count;
extern s32 fort_camera_distance;
extern s32 fort_buttons_held;
extern s32 fort_buttons_repeated;
extern s32 fort_buttons_pressed;
extern s32 fort_buttons_made_up;
extern FortCursor fort_cursor;
extern s32 fort_cursor_mode;
extern s32 fort_state;
extern s32 fort_draw_buffer;
extern s32 fort_chosen_ground;
extern s32 fort_phase;
extern s32 fort_way_out;
extern s16 fort_battle_number;
extern s16 fort_battle_before_look;
extern s16 chosen_fort_unit;
extern s16 fort_target_unit;
extern s16 fort_fight_unit;
extern s16 fort_cursor_moved;
extern s16 fort_paused;
extern s16 fort_digit_count;
extern u16 fort_view_x;
extern u16 fort_view_y;
extern u16 fort_brightness;
extern u16 fort_drawn_view_x;
extern u16 fort_drawn_view_y;
extern s16 fort_cursor_view_x;
extern s16 fort_cursor_view_y;
extern s16 fort_kept_view_x;
extern s16 fort_kept_view_y;
extern s16 hire_group;
extern s16 fort_fade;
extern u16 fort_fade_first_buffer;
extern u16 fort_fade_second_buffer;
extern s16 last_fort_fade;
extern s16 fort_fade_before_look;
extern s16 fading_fort_unit;
extern s16 fort_limit_glow;
extern s16 hire_health_shift;
extern s16 hire_attack_shift;
extern s16 fort_message_y;
extern s16 fort_skips_orders;
extern s16 fort_cursor_steps;
extern s16 fort_cursor_steps_limit;
extern s16 fort_list_x;
extern s16 fort_list_y;
extern s16 fort_list_width;
extern s16 fort_list_height;
extern s16 fort_message_rest_y;
extern s16 fort_notice_unit;
extern s16 fort_order_line;
extern s16 fort_order_hand_x;
extern s16 fort_answer_y;
extern s16 fort_order_hand_x_copy;
extern s16 fort_order_top_y;
extern s32 fort_ally_count;
extern s32 fort_enemy_count;
extern s32 fort_ground_count;
extern s32 fort_place_limit;
extern s32 fort_price;
extern u32 fort_money;
extern u32 fort_split_number;
extern u32 fort_draw_depth;
extern s32 fort_step_x;
extern s32 fort_step_y;
extern s32 fort_walk_step_x;
extern s32 fort_walk_step_y;
extern s32 fort_walk_left_x;
extern s32 fort_walk_left_y;
extern s32 fort_walk_rest_x;
extern s32 fort_walk_rest_y;
extern s32 fort_walk_goes_left;
extern s32 fort_walk_goes_up;
extern u8 fort_order;
extern u16 fort_target_mark_time;
extern s16 fort_notice;
extern s16 fort_state_time;
extern DamageNumber damage_numbers[];
extern SVECTOR fort_camera_turn;
extern SVECTOR fort_second_turn;
extern VECTOR fort_camera_place;
extern SVECTOR hire_ring_turn;
extern VECTOR hire_ring_scale;
extern s16 hire_ring_height;
extern MATRIX *hire_ring_matrix;
extern u16 fort_damage_table_place;

/* The library's drawing calls take any packet, so they are declared without arguments. */
extern s32 PushMatrix();
extern s32 PopMatrix();
extern s32 RotMatrix();
extern s32 TransMatrix();
extern s32 ScaleMatrix();
extern s32 MulRotMatrix();
extern s32 SetRotMatrix();
extern s32 SetTransMatrix();
extern s32 RotTrans();
extern s32 RotAverageNclip3();
extern s32 RotAverageNclip4();
extern s32 AddPrim();
extern s32 SetSemiTrans();
extern s32 SetDrawMode();
extern s32 GetTPage();
extern s32 GetClut();
extern s32 LoadImage();
extern s32 DrawSync();
extern s32 VSync();
extern s32 SetDispMask();
extern s32 RunSoundCommand();

/* unit_drawing.c */
void DrawFortListShade(u32 *ot, s32 buffer);
void DrawFortUnits(u32 *ot, s32 buffer);
void DrawHireWheel(u32 *ot, s32 buffer);
/* ground_marks.c */
void DrawFortLimitLine(void);
void DrawFortGroundMarks(u32 *ot, s32 buffer);
/* unit_search.c */
s16 FindFortUnitsAt(FortCursor *cursor);
s16 FindFortUnitsNear(FortUnit *unit, s16 first, s16 end);
s16 FindFortUnitsInArea(FortUnit *unit, s16 first, s16 end);
void CountFortUnitsTouching(FortUnit *unit, s16 first, s16 end);
s16 TouchesFortUnit(FortUnit *unit, s16 slot);
/* fort_pictures.c */
void DrawDamageNumbers(void);
void SetDamageNumber(s32 slot, s32 amount);
void SetupFortPicture(u16 index, u16 columns, u16 rows, u16 u, u16 v, u16 depth, u16 blend, u16 pageX, u16 pageY,
                   u16 clutX, u16 clutY, FortCursor *shift);
void DrawFortPicture(u16 index, u16 x, u16 y);
void SetFortPicturePalette(u16 index, u16 palette);
/* number_windows.c */
void UpdateFortUnitCounts(void);
void SetFortUnitTitle(s16 kind, s16 slot);
u8 TakeNextFortDigit(u32 place);
void SetHireMoney(FortKind *kind);
void SetHireNumbers(s16 kind);
void UpdateFortUnitHealth(void);
/* fort_map.c */
s16 DrawFortMap(u32 *ot);
/* fort_brightness.c */
void StartFortDimming(void);
void StepFortDimming(void);
void UpdateFortBrightness(void);
/* fort_sound.c */
void PlayFortSound(s16 id, s16 channel);
/* unit_list.c */
s32 UpdateFortUnitList(void);
/* battle_states.c */
s32 RunFortHelp(void);
s32 RunFortPause(void);
void RunFortStartQuestion(void);
s32 GlideFortCursorToNotice(void);
s32 GlideFortCursorHome(void);
s32 RunFortOpening(void);
/* unit_blow.c */
void PlayFortHitSound(FortUnit *unit);
s16 RunFortHit(s32 attackerSlot, s32 targetSlot);
void EndFortFight(s32 attackerSlot, s32 targetSlot);
/* fort_steps.c */
void StepFortCursorGlide(void);
void SetFortStep(s32 fromX, s32 fromY, s32 toX, s32 toY);
s16 GetFortStepAngle(FortStep *step);
void SetFortStepFromAngle(s16 angle);
void RunFortState(void);
s16 GetFortDirection(FortCursor *from, FortCursor *to);

/* Routines of the rest of the program. */
void OpenFortOrders(void);
void DropFortChoice(void);
void ListFortOrders(void);
void MoveFortCursor(s32 buttons);
void MoveFortCursorPlace(s32 buttons, FortCursor *cursor);
void ScrollFortView(s32 buttons);
s16 StartFortAnimation(FortUnit *unit);
void RunHireWheel(void);
void AimNewFortUnit(void);
void AimFortUnit(void);
s16 CreateFortEffect(FortUnit *unit, s16 kind);
s16 CanFortUnitFight(FortUnit *unit);
s32 AnimateFortUnit(FortUnit *unit);
void BeginFortFrame(void);
void DrawFortPanels(void);

#endif
