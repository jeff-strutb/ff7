/* The attack that does damage by the time that has been played: a round piece of the screen is bent and whirled, and a clock of lights stands
 * over it. */
#ifndef TIME_DAMAGE_H
#define TIME_DAMAGE_H

#include "../effect_more.h"

#define DISC_RINGS 16
#define DISC_SECTORS 16
#define SCREEN_RIGHT 319
#define SCREEN_BOTTOM 166               /* what the battle's windows leave free */
#define SCREEN_LINES 240                /* the two pictures lie one under the other */

/* One tile of the disc, with a drawing command for each of the two pictures. */
typedef struct {
    DVECTOR *corners[4];        /* 00: from the disc's middle */
    POLY_FT4 packets[2];        /* 10 */
} DiscTile;

/* A drawing command that copies a part of the picture into the texture memory. */
typedef struct {
    u32 tag;                    /* 00 */
    u32 code[2];                /* 04 */
    s16 fromX, fromY;           /* 0C */
    s16 toX, toY;               /* 10 */
    s16 w, h;                   /* 14 */
} PictureMove;

/* The order list that is drawn after all else. */
#define OVERLAY_ORDER (&battle_frame->behind + 1)

/* The battle's globals. */
extern volatile s32 battle_frame_side;
extern s16 effect_task_count;

/* The program's globals. */
extern u8 time_damage_textures[];
extern s32 time_damage_disc_width;
extern s32 time_damage_disc_radius;
extern MATRIX time_damage_disc_matrix;
extern TintedSpriteRequest time_damage_light_request;
extern MATRIX time_damage_light_matrix;
extern TintedSpriteRequest time_damage_hand_request;
extern VECTOR time_damage_long_hand_scale;
extern VECTOR time_damage_hour_hand_scale;
extern DiscTile time_damage_tiles[DISC_RINGS][DISC_SECTORS];
extern DVECTOR time_damage_points[DISC_RINGS + 1][DISC_SECTORS];
extern s32 time_damage_bulge_shares[DISC_RINGS + 1][DISC_SECTORS];
extern DVECTOR time_damage_centre;
extern POLY_F3 time_damage_triangles[2][DISC_SECTORS];
extern PictureMove time_damage_picture_moves[2];
extern u8 time_damage_packets[2][0x10000];
extern void *time_damage_packet;
extern s32 time_damage_targets;

extern s32 RotTransPers(SVECTOR *point, DVECTOR *screen, s32 *cue, s32 *flag);
extern s32 ReadGeomScreen(void);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetPolyF3(POLY_F3 *packet);
extern void SetPolyFT4(POLY_FT4 *packet);
extern void CatPrim(void *first, void *second);
extern void AddPrims(u32 *order, void *first, void *last);
extern void SetPictureMove(PictureMove *move);

extern void ProjectTimeDamageCentre(SVECTOR *point, DVECTOR *screen);
extern void DrawTimeDamageDisc(s32 centerX, s32 centerY);
extern void ShapeTimeDamageDisc(s32 bulge, s32 phase, s32 strength);
extern void BuildTimeDamageDisc(void);
extern void RunTimeDamageDisc(void);
extern void DrawTimeDamageLightRing(void);
extern void DrawTimeDamageClockHands(void);
extern void RunTimeDamage(void);
extern void FollowTimeDamageTarget(void);

#endif
