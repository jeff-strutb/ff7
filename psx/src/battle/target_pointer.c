/* The hand that points at the target of a command. The menu moves faster than the battle's picture, so the hand is
 * drawn into the picture that is shown already, and what it covers is kept and put back. */
#include "menu_drawing.h"

#define HAND_WIDTH 24
#define HAND_HEIGHT 16
#define HAND_COLOURS 481                /* the rows of the palettes */
#define HAND_COLOURS_WAITING 487
#define PAGE_WIDTH 256                  /* a sprite cannot take a picture across this line */
#define KEPT_X 2                        /* where the covered part of the picture is kept, below each stage */
#define KEPT_Y 166
#define KEPT_Y_LOWER 406
#define DIRECT_COLOURS 2                /* a page whose points are colours, as the pictures themselves are */

/* target_hand_picture */
#define HAND_RIGHT 0
#define HAND_LEFT 1
#define HAND_WAITING 2

typedef struct {
    s16 x, y;                           /* 0x0  where the hand points */
    s16 markX, markY;                   /* 0x4 */
} ActorScreenPlace;

typedef struct {
    u8 unk000[0x18];                    /* 0x000 */
    s16 homeFacing;                     /* 0x018 */
    u8 unk01A[0xB82];                   /* 0x01A */
} ActorState;                           /* 0xB9C bytes */

extern s32 menu_buffer_side;
extern volatile s32 battleMenuFrame;
extern s16 targetNotAllowed;
extern s32 target_hand_drawn;
extern s16 pointerNeedsErase;
extern s16 clearedMenuValueH;
extern u8 pointedActor;
extern SPRT target_hand_sprites[];
extern SPRT kept_picture_sprites[][4];
extern SPRT restored_picture_sprites[];
extern TILE kept_picture_grounds[][6];
extern DR_ENV target_hand_areas[];
extern DR_ENV kept_picture_areas[];
extern DR_ENV kept_picture_second_areas[];
extern DR_ENV restored_picture_areas[];
extern DRAWENV target_hand_environments[];
extern u8 cinematicEffectActive;
extern s16 target_hand_picture;
extern s32 target_hand_x;
extern s32 target_hand_y;
extern ActorScreenPlace actorScreenPlaces[];
extern ActorState battleModels[];

/* A black ground for what is copied, and a copy of a part of a picture. */
#define SET_GROUND(p) \
    setTile(p); \
    SET_XY(p, 0, 0); \
    SET_SIZE(p, HAND_WIDTH, HAND_HEIGHT); \
    SET_RGB(p, 0, 0, 0)

/* Says where the packets hung in before draw, and which picture they copy from. */
#define USE_COPY_AREA(packet, left, top, pageX, pageY) \
    SetDefDrawEnv(&target_hand_environments[menu_buffer_side], left, top, HAND_WIDTH, HAND_HEIGHT); \
    target_hand_environments[menu_buffer_side].isbg = 0; \
    target_hand_environments[menu_buffer_side].dfe = 1; \
    target_hand_environments[menu_buffer_side].tpage = GetTPage(DIRECT_COLOURS, 0, pageX, pageY); \
    SetDrawEnv(&(packet)[menu_buffer_side], &target_hand_environments[menu_buffer_side]); \
    addPrim(places, &(packet)[menu_buffer_side])

/*
 * @routine battle 800D9FA4 DrawTargetHandSprite
 * WHAT IT DOES: Draws the hand at a target into the picture that is shown.
 * HOW: One of three pictures: from the left, from the right, or the one that waits. The drawing area is the stage of the
 *      shown picture without 8 lines above and below.
 * Entry: the drawing list, the place. Exit: two packets at the list's beginning.
 */
void DrawTargetHandSprite(places, x, y)
    u32 *places;
    s16 x;
    s16 y;
{
    setSprt(&target_hand_sprites[menu_buffer_side]);
    setSemiTrans(&target_hand_sprites[menu_buffer_side], 1);
    setShadeTex(&target_hand_sprites[menu_buffer_side], 1);
    target_hand_sprites[menu_buffer_side].x0 = x;
    target_hand_sprites[menu_buffer_side].y0 = y;
    if (target_hand_picture != HAND_RIGHT) {
        if (target_hand_picture == HAND_WAITING) {
            target_hand_sprites[menu_buffer_side].u0 = 40;
            target_hand_sprites[menu_buffer_side].v0 = 16;
            target_hand_sprites[menu_buffer_side].clut = GetClut(256, HAND_COLOURS_WAITING);
        } else {
            target_hand_sprites[menu_buffer_side].u0 = 224;
            target_hand_sprites[menu_buffer_side].v0 = 8;
            target_hand_sprites[menu_buffer_side].clut = GetClut(256, HAND_COLOURS);
        }
    } else {
        target_hand_sprites[menu_buffer_side].u0 = 200;
        target_hand_sprites[menu_buffer_side].v0 = 8;
        target_hand_sprites[menu_buffer_side].clut = GetClut(256, HAND_COLOURS);
    }
    target_hand_sprites[menu_buffer_side].w = HAND_WIDTH;
    target_hand_sprites[menu_buffer_side].h = HAND_HEIGHT;
    addPrim(places, &target_hand_sprites[menu_buffer_side]);
    SetDefDrawEnv(&target_hand_environments[menu_buffer_side], 0, battle_frame_side == 0 ? PICTURE_HEIGHT : 0, SCREEN_WIDTH, STAGE_HEIGHT);
    target_hand_environments[menu_buffer_side].clip.y += 8;
    target_hand_environments[menu_buffer_side].clip.h -= 8;
    target_hand_environments[menu_buffer_side].isbg = 0;
    target_hand_environments[menu_buffer_side].dfe = 1;
    target_hand_environments[menu_buffer_side].tpage = TEXTURE_PAGE;
    SetDrawEnv(&target_hand_areas[menu_buffer_side], &target_hand_environments[menu_buffer_side]);
    addPrim(places, &target_hand_areas[menu_buffer_side]);
}

/*
 * @routine battle 800DA380 KeepPictureUnderTargetHand
 * WHAT IT DOES: Keeps the part of the shown picture that the hand is about to cover.
 * HOW: The picture is used as a texture and drawn into a small place below the stage, on black ground. When the hand
 *      reaches over the middle, where one texture page ends, two pieces are copied. The upper and the lower picture have a
 *      branch each.
 * Entry: the drawing list, the place of the hand. Exit: the packets at the list's beginning.
 */
void KeepPictureUnderTargetHand(places, x, y)
    u32 *places;
    s16 x;
    s16 y;
{
    s16 pageX;
    s16 pageY;

    if (battle_frame_side != 0) {
        if (x > PAGE_WIDTH - HAND_WIDTH && x < PAGE_WIDTH) {
            setSprt(&kept_picture_sprites[menu_buffer_side][0]);
            SetShadeTex(&kept_picture_sprites[menu_buffer_side][0], 1);
            kept_picture_sprites[menu_buffer_side][0].x0 = PAGE_WIDTH - x;
            kept_picture_sprites[menu_buffer_side][0].y0 = 0;
            kept_picture_sprites[menu_buffer_side][0].u0 = 0;
            kept_picture_sprites[menu_buffer_side][0].v0 = y;
            kept_picture_sprites[menu_buffer_side][0].w = x - (PAGE_WIDTH - HAND_WIDTH);
            kept_picture_sprites[menu_buffer_side][0].h = HAND_HEIGHT;
            addPrim(places, &kept_picture_sprites[menu_buffer_side][0]);
            USE_COPY_AREA(kept_picture_areas, KEPT_X, KEPT_Y_LOWER, PAGE_WIDTH, 0);
            setSprt(&kept_picture_sprites[menu_buffer_side][1]);
            SetShadeTex(&kept_picture_sprites[menu_buffer_side][1], 1);
            kept_picture_sprites[menu_buffer_side][1].x0 = 0;
            kept_picture_sprites[menu_buffer_side][1].y0 = 0;
            kept_picture_sprites[menu_buffer_side][1].u0 = x;
            kept_picture_sprites[menu_buffer_side][1].v0 = y;
            kept_picture_sprites[menu_buffer_side][1].w = PAGE_WIDTH - x;
            kept_picture_sprites[menu_buffer_side][1].h = HAND_HEIGHT;
            addPrim(places, &kept_picture_sprites[menu_buffer_side][1]);
            SET_GROUND(&kept_picture_grounds[menu_buffer_side][0]);
            AddPrim(places, &kept_picture_grounds[menu_buffer_side][0]);
            USE_COPY_AREA(kept_picture_second_areas, KEPT_X, KEPT_Y_LOWER, 0, 0);
        } else {
            pageX = x & PAGE_WIDTH;
            pageY = (battle_frame_side == 0) << 8;
            setSprt(&kept_picture_sprites[menu_buffer_side][0]);
            SetShadeTex(&kept_picture_sprites[menu_buffer_side][0], 1);
            kept_picture_sprites[menu_buffer_side][0].x0 = 0;
            kept_picture_sprites[menu_buffer_side][0].y0 = 0;
            kept_picture_sprites[menu_buffer_side][0].u0 = x;
            kept_picture_sprites[menu_buffer_side][0].v0 = y + (battle_frame_side == 0 ? -16 : 0);
            kept_picture_sprites[menu_buffer_side][0].w = HAND_WIDTH;
            kept_picture_sprites[menu_buffer_side][0].h = HAND_HEIGHT;
            addPrim(places, &kept_picture_sprites[menu_buffer_side][0]);
            SET_GROUND(&kept_picture_grounds[menu_buffer_side][1]);
            AddPrim(places, &kept_picture_grounds[menu_buffer_side][1]);
            USE_COPY_AREA(kept_picture_areas, KEPT_X, battle_frame_side ? KEPT_Y_LOWER : KEPT_Y, pageX, pageY);
        }
    } else {
        if (x > PAGE_WIDTH - HAND_WIDTH && x < PAGE_WIDTH) {
            setSprt(&kept_picture_sprites[menu_buffer_side][0]);
            SetShadeTex(&kept_picture_sprites[menu_buffer_side][0], 1);
            kept_picture_sprites[menu_buffer_side][0].x0 = PAGE_WIDTH - x;
            kept_picture_sprites[menu_buffer_side][0].y0 = 0;
            kept_picture_sprites[menu_buffer_side][0].u0 = 0;
            kept_picture_sprites[menu_buffer_side][0].v0 = y - 16;
            kept_picture_sprites[menu_buffer_side][0].w = x - (PAGE_WIDTH - HAND_WIDTH);
            kept_picture_sprites[menu_buffer_side][0].h = HAND_HEIGHT;
            addPrim(places, &kept_picture_sprites[menu_buffer_side][0]);
            USE_COPY_AREA(kept_picture_areas, KEPT_X, KEPT_Y, PAGE_WIDTH, 256);
            setSprt(&kept_picture_sprites[menu_buffer_side][1]);
            SetShadeTex(&kept_picture_sprites[menu_buffer_side][1], 1);
            kept_picture_sprites[menu_buffer_side][1].x0 = 0;
            kept_picture_sprites[menu_buffer_side][1].y0 = 0;
            kept_picture_sprites[menu_buffer_side][1].u0 = x;
            kept_picture_sprites[menu_buffer_side][1].v0 = y - 16;
            kept_picture_sprites[menu_buffer_side][1].w = PAGE_WIDTH - x;
            kept_picture_sprites[menu_buffer_side][1].h = HAND_HEIGHT;
            addPrim(places, &kept_picture_sprites[menu_buffer_side][1]);
            SET_GROUND(&kept_picture_grounds[menu_buffer_side][2]);
            AddPrim(places, &kept_picture_grounds[menu_buffer_side][2]);
            USE_COPY_AREA(kept_picture_second_areas, KEPT_X, KEPT_Y, 0, 256);
        } else {
            setSprt(&kept_picture_sprites[menu_buffer_side][0]);
            SetShadeTex(&kept_picture_sprites[menu_buffer_side][0], 1);
            kept_picture_sprites[menu_buffer_side][0].x0 = 0;
            kept_picture_sprites[menu_buffer_side][0].y0 = 0;
            kept_picture_sprites[menu_buffer_side][0].u0 = x;
            kept_picture_sprites[menu_buffer_side][0].v0 = y - 16;
            kept_picture_sprites[menu_buffer_side][0].w = HAND_WIDTH;
            kept_picture_sprites[menu_buffer_side][0].h = HAND_HEIGHT;
            addPrim(places, &kept_picture_sprites[menu_buffer_side][0]);
            SET_GROUND(&kept_picture_grounds[menu_buffer_side][3]);
            AddPrim(menu_draw_list, &kept_picture_grounds[menu_buffer_side][3]);
            SET_GROUND(&kept_picture_grounds[menu_buffer_side][4]);
            AddPrim(places, &kept_picture_grounds[menu_buffer_side][4]);
            pageX = x & PAGE_WIDTH;
            USE_COPY_AREA(kept_picture_areas, KEPT_X, KEPT_Y, pageX, 256);
        }
    }
}

/*
 * @routine battle 800DB818 RestorePictureUnderTargetHand
 * WHAT IT DOES: Puts back the part of the shown picture that the hand has covered.
 * HOW: Draws the kept part at the old place, on black ground.
 * Entry: the drawing list, the place where the hand was. Exit: the packets at the list's beginning.
 */
void RestorePictureUnderTargetHand(places, x, y)
    u32 *places;
    s16 x;
    s16 y;
{
    setSprt(&restored_picture_sprites[menu_buffer_side]);
    SetShadeTex(&restored_picture_sprites[menu_buffer_side], 1);
    restored_picture_sprites[menu_buffer_side].x0 = 0;
    restored_picture_sprites[menu_buffer_side].y0 = 0;
    restored_picture_sprites[menu_buffer_side].u0 = KEPT_X;
    restored_picture_sprites[menu_buffer_side].v0 = battle_frame_side ? KEPT_Y_LOWER - 256 : KEPT_Y;
    restored_picture_sprites[menu_buffer_side].w = HAND_WIDTH;
    restored_picture_sprites[menu_buffer_side].h = HAND_HEIGHT;
    addPrim(places, &restored_picture_sprites[menu_buffer_side]);
    SET_GROUND(&kept_picture_grounds[menu_buffer_side][5]);
    AddPrim(places, &kept_picture_grounds[menu_buffer_side][5]);
    USE_COPY_AREA(restored_picture_areas, x, y + (battle_frame_side == 0 ? PICTURE_HEIGHT : 0), 0, (battle_frame_side != 0) << 8);
}

/*
 * @routine battle 800DBC18 PointAtActorLow
 * WHAT IT DOES: Points at a unit with the hand.
 * HOW: The hand stands on the side that the unit faces. While an effect runs or the target is not allowed, the hand
 *      waits in the lower left corner and blinks between two pictures. The list is drawn from its end: first the old
 *      place is put back, then the new one is kept, then the hand is drawn. Nothing of that is done outside the stage.
 * Entry: the drawing list, the unit. Exit: the place in target_hand_x and target_hand_y.
 */
void PointAtActorLow(places, actor)
    u32 *places;
    s16 actor;
{
    SVECTOR unused;
    SVECTOR offset = { 0, 0, 0, 0 };
    s16 x;
    s16 y;

    if (battleModels[actor].homeFacing == 0) {
        target_hand_picture = HAND_LEFT;
        x = actorScreenPlaces[actor].x - HAND_WIDTH;
    } else {
        target_hand_picture = HAND_RIGHT;
        x = actorScreenPlaces[actor].x;
    }
    y = actorScreenPlaces[actor].y;
    x &= ~1;
    y &= ~1;
    if (cinematicEffectActive || targetNotAllowed) {
        x = 32;
        y = 134;
        if (battleMenuFrame & 8) {
            target_hand_picture = HAND_WAITING;
        } else {
            target_hand_picture = HAND_LEFT;
        }
    }
    if (target_hand_drawn == 0) {
        if (x >= 0 && x < SCREEN_WIDTH - HAND_WIDTH && y >= 16 && y < STAGE_HEIGHT) {
            DrawTargetHandSprite(places, x, y);
        }
        if (x >= 0 && x < SCREEN_WIDTH - HAND_WIDTH && y >= 16 && y < STAGE_HEIGHT) {
            KeepPictureUnderTargetHand(places, x, y);
        }
        target_hand_x = x;
        target_hand_y = y;
        target_hand_drawn = 1;
    } else {
        if (x >= 0 && x < SCREEN_WIDTH - HAND_WIDTH && y >= 16 && y < STAGE_HEIGHT) {
            DrawTargetHandSprite(places, x, y);
        }
        if (x >= 0 && x < SCREEN_WIDTH - HAND_WIDTH && y >= 16 && y < STAGE_HEIGHT) {
            KeepPictureUnderTargetHand(places, x, y);
        }
        if (target_hand_x >= 0 && target_hand_x < SCREEN_WIDTH - HAND_WIDTH && target_hand_y >= 16
            && target_hand_y < STAGE_HEIGHT) {
            RestorePictureUnderTargetHand(places, target_hand_x, target_hand_y);
        }
        target_hand_x = x;
        target_hand_y = y;
    }
}

/*
 * @routine battle 800DBEA4 DrawTargetHandLow
 * WHAT IT DOES: Points at a unit with the hand.
 * HOW: Hands on to the routine before it.
 * Entry: the drawing list, the unit. Exit: as there.
 */
void DrawTargetHandLow(u32 *places, s16 actor)
{
    PointAtActorLow(places, actor);
}

/*
 * @routine battle 800DBEC8 DrawBattleTargetPointerLow
 * WHAT IT DOES: Draws the hand at the target while one is chosen.
 * HOW: When no target is chosen any more and the hand is still to be taken away, only what it covered is put back.
 * Entry: the drawing list. Exit: the packets at the list's beginning.
 */
void DrawBattleTargetPointerLow(u32 *places)
{
    if (battleInputWindow == 0) {
        DrawTargetHandLow(places, pointedActor);
    } else if (pointerNeedsErase && target_hand_x >= 0 && target_hand_x < SCREEN_WIDTH - HAND_WIDTH && target_hand_y >= 16
               && target_hand_y < STAGE_HEIGHT) {
        RestorePictureUnderTargetHand(places, target_hand_x, target_hand_y);
    }
}

/*
 * @routine battle 800DBF7C ClearBattlePointerValue
 * WHAT IT DOES: Clears a value of the pointer. Nothing is known to call it.
 * HOW: Sets it to 0.
 * Entry: nothing. Exit: clearedMenuValueH.
 */
void ClearBattlePointerValue(void)
{
    clearedMenuValueH = 0;
}
