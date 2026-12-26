/* The small and the large map in the corner of the screen, with their markers. */
#include "map_records.h"
#include "gte.h"

/* The geometry macros as this file was built with them: the pointer goes into $12 by a step of its own. */
#define gte_LoadV0(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12"); __asm__ volatile("lwc2 $0,0($12);lwc2 $1,4($12)")
#define gte_StoreVector(r) __asm__ volatile("move $12,%0" : : "r"(r) : "$12"); __asm__ volatile("swc2 $25,0($12);swc2 $26,4($12);swc2 $27,8($12)" : : : "memory")

#define ENTITY_MARKERS 6

/* The draw mode's word for a page of the texture memory, which the two kinds of graphics chip build in their own way. */
#define PAGE(depth, blend, x, y) \
    ((GetGraphType() == 1 || GetGraphType() == 2) \
     ? (((depth) & 3) << 9) | (((blend) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6) \
     : (((depth) & 3) << 7) | (((blend) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | (((y) & 0x200) << 2))

extern POLY_FT4 radar_large_polygons[];
extern SPRT radar_small_sprites[];
extern POLY_G3 radar_arrows[];
extern s32 radar_marker_colors[];
extern u8 radar_marker_models[];
extern SPRT_8 radar_markers[][ENTITY_MARKERS];
extern DR_MODE radar_map_modes[];
extern DR_MODE radar_marker_modes[];
extern DR_MODE radar_arrow_modes[];
extern s32 world_radar_mode;
extern s32 kept_radar_mode;
extern s32 radar_scale;

s32 GetGraphType(void);
void SetDrawMode(DR_MODE *mode, s32 dfe, s32 dtd, s32 tpage, RECT *window);
s32 VSync(s32 mode);
void RotMatrix(SVECTOR *angles, MATRIX *matrix);
void TransMatrix(MATRIX *matrix, VECTOR *way);
void SetRotMatrix(MATRIX *matrix);
void SetTransMatrix(MATRIX *matrix);

/*
 * @routine world 800BC1CC InitWorldRadar
 * WHAT IT DOES: Makes the polygons of the radar.
 * HOW: For each picture buffer: the large map, the small one, six markers for entities and the player's arrow, and the
 *      draw modes that go with them. The radar starts switched to the small map.
 * Entry: nothing. Exit: nothing.
 */
void InitWorldRadar(void)
{
    SPRT_8 *marker;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        setlen(&radar_large_polygons[i], 9);
        setcode(&radar_large_polygons[i], 0x2E);
        radar_large_polygons[i].tpage = PAGE(0, 0, 704, 256);
        setlen(&radar_small_sprites[i], 4);
        setcode(&radar_small_sprites[i], 0x66);
        SetDrawMode(&radar_map_modes[i], 0, 1, PAGE(0, 0, 576, 256), NULL);
        for (j = 0; j < ENTITY_MARKERS; j++) {
            marker = &radar_markers[i][j];
            *(s32 *)&marker->r0 = radar_marker_colors[j];
            setlen(marker, 3);
            setcode(marker, 0x76);
            marker->u0 = 132;
            marker->clut = 0x7CC8;
        }
        SetDrawMode(&radar_marker_modes[i], 0, 1, PAGE(0, 0, 576, 256), NULL);
        setlen(&radar_arrows[i], 6);
        setcode(&radar_arrows[i], 0x32);
        SetDrawMode(&radar_arrow_modes[i], 0, 1, PAGE(0, 1, 576, 256), NULL);
    }
    world_radar_mode = kept_radar_mode = 0;
    radar_scale = 8;
}

/*
 * @routine world 800BC420 DrawWorldRadar
 * WHAT IT DOES: Draws the small map or the large one with its markers.
 * HOW: In mode 2 nothing is drawn. The first marker is the player, the others are the vehicles of a table while they stand on the
 *      map; each blinks by its own beat. When the view can be turned, a triangle from the player's place shows where it
 *      looks. All is put in the front of the picture's list, so the map comes last and lies below.
 * Entry: the view's angle. Exit: nothing.
 */
void DrawWorldRadar(s16 angle)
{
    SVECTOR turn;
    VECTOR moved;
    VECTOR place;
    MATRIX matrix;
    POLY_FT4 *large;
    SPRT *small;
    POLY_G3 *arrow;
    SPRT_8 *marker;
    s32 i;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    s32 buffer;
    s32 ridden;

    if (world_radar_mode < 2) {
        radar_scale = world_radar_mode == 1 && !GetWorldMapKind() ? 24 : 8;
        left = 316 - radar_scale * 11;
        top = 220 - radar_scale * 8;
        buffer = GetWorldBufferIndex();
        ridden = GetPlayerEntityModel();
        for (i = 0; i < ENTITY_MARKERS; i++) {
            if (i ? radar_marker_models[i] != ridden && SelectEntityByModel(radar_marker_models[i]) : (SelectPlayerEntity(), 1)) {
                GetActiveEntityPosition(&place);
                marker = &radar_markers[buffer][i];
                marker->x0 = left + (radar_scale * place.vx >> 15) - 4;
                marker->y0 = top + (radar_scale * place.vz >> 15) - 4;
                marker->v0 = (((VSync(-1) + i * 4) >> (i ? 1 : 0) & 0x10) << (radar_scale > 8 ? 1 : 0)) + 4;
                addPrim(world_ordering_table, marker);
            }
        }
        addPrim(world_ordering_table, &radar_marker_modes[buffer]);
        if (GetWorldViewMode() == 2 || GetWorldViewMode() == 3) {
            arrow = &radar_arrows[buffer];
            GetPlayerEntityPosition(&place);
            arrow->x0 = left + (radar_scale * place.vx >> 15);
            arrow->y0 = top + (radar_scale * place.vz >> 15);
            turn.vx = turn.vy = 0;
            turn.vz = angle;
            RotMatrix(&turn, &matrix);
            moved.vx = moved.vy = moved.vz = 0;
            TransMatrix(&matrix, &moved);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            i = radar_scale == 8 ? -8 : -16;
            turn.vx = i >> 1;
            turn.vy = i;
            gte_LoadV0(&turn);
            gte_rt();
            gte_StoreVector(&moved);
            arrow->x1 = arrow->x0 + moved.vx;
            arrow->y1 = arrow->y0 + moved.vy;
            turn.vx = -turn.vx;
            gte_LoadV0(&turn);
            gte_rt();
            gte_StoreVector(&moved);
            arrow->x2 = arrow->x0 + moved.vx;
            arrow->y2 = arrow->y0 + moved.vy;
            addPrim(world_ordering_table, arrow);
            addPrim(world_ordering_table, &radar_arrow_modes[buffer]);
        }
        if (radar_scale == 8) {
            small = &radar_small_sprites[buffer];
            small->x0 = left;
            small->y0 = top;
            addPrim(world_ordering_table, small);
            addPrim(world_ordering_table, &radar_map_modes[buffer]);
        } else {
            large = &radar_large_polygons[buffer];
            right = left + radar_scale * 9;
            bottom = top + radar_scale * 7;
            large->x3 = large->x1 = right;
            large->x2 = large->x0 = left;
            large->y3 = large->y2 = bottom;
            large->y1 = large->y0 = top;
            addPrim(world_ordering_table, large);
        }
    }
}

/*
 * @routine world 800BC9E8 SetWorldRadarMode
 * WHAT IT DOES: Chooses between the small map, the large one and none.
 * HOW: The choice is also kept for later, unless the player is in the airship.
 * Entry: 0 the small one, 1 the large one, 2 none. Exit: nothing.
 */
void SetWorldRadarMode(s16 mode)
{
    world_radar_mode = mode;
    if (GetPlayerEntityModel() != 3) {
        kept_radar_mode = world_radar_mode;
    }
}

/*
 * @routine world 800BCA38 GetWorldRadarMode
 * WHAT IT DOES: Gives which map is shown.
 * HOW: Reads world_radar_mode.
 * Entry: nothing. Exit: 0 the small one, 1 the large one, 2 none.
 */
s16 GetWorldRadarMode(void)
{
    return world_radar_mode;
}

/*
 * @routine world 800BCA48 RestoreWorldRadarMode
 * WHAT IT DOES: Takes the large map of the airship away when the player gets off.
 * HOW: Goes back to the kept choice.
 * Entry: nothing. Exit: nothing.
 */
void RestoreWorldRadarMode(void)
{
    if (world_radar_mode == 1) {
        world_radar_mode = kept_radar_mode;
    }
}
