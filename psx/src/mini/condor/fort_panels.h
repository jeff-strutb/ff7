/* What the frame of the battle and its panels share beside condor.h: counters, the menu of orders, explosions. */
#ifndef FORT_PANELS_H
#define FORT_PANELS_H

/* One explosion on the map. */
typedef struct {
    s16 x, y, z;
    s16 pad;
    u8 frame;                        /* picture of the explosion; 255 marks a free place */
    u8 frameTime;
    u8 unk0A;
    u8 unk0B;                        /* taken from the unit's attack */
    u8 kind;                         /* the attack kind of the unit that shot */
    u8 pad0D[3];
} FortExplosion;                     /* 0x10 */

extern FortExplosion fort_explosions[];
extern FortCursor fort_target;
extern FortCursor fort_window_place;
extern s32 fort_shown_frames;
extern s32 fort_work_time;
extern s32 fort_frame_time;
extern s32 fort_ground_view;
extern s16 fort_outcome;
extern s16 fort_hire_request;
extern s32 fort_warning_time;
extern s32 chosen_fort_side;
extern s32 fort_enemy_advance;
extern u8 fort_order_count;
extern u8 fort_order_first;
extern u8 fort_order_second;
extern u8 fort_order_third;
extern u16 fort_minutes;
extern volatile u16 fort_minute_frames;
extern u16 fort_blink_time;
extern u16 fort_target_allowed;
extern s16 fort_buffer_origin_y;
extern s16 fort_speed;

extern s32 PutDrawEnv();
extern s32 PutDispEnv();
extern s32 ClearImage();
extern s32 DrawOTag();
extern s32 ClearOTagR();
extern s32 SetDrawOffset();

/* fort_frame.c */
void BeginFortEnding(void);
void BeginFortDefeat(void);
/* chosen_ground.c */
void ChooseFortGround(void);
/* unit_window.c */
void DrawFortUnitWindow(s16 x, s16 y);
s32 DrawFortOrderMenu(void);
/* fort_status.c */
void DrawFortMessage(s16 y);
void DrawFortPictureAtHeight(s16 index, s16 y);
void DrawFortPictureAt(s16 index, s16 x, s16 y);
void DrawFortButtonPrompt(s16 y);
void DrawFortStatus(void);

/* Routines of the rest of the program. */
void SendFortEnemies(void);
s16 OpenHireWheel(void);
void DrawFortExplosion(POLY_FT4 *poly, FortExplosion *explosion);
void UpdateFortExplosion(POLY_FT4 *poly, FortExplosion *explosion);
void UpdateFortEffects(void);
void PlaceFortMarkers(void);
void UpdateFortUnits(void);

#endif
