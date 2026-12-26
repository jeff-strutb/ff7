/* The magic Escape: the picture on the screen is cut into tiles. First it swims in waves that go out from the middle, then the tiles fly apart. */
#include "../m_dokufuki/battle_effect_calls.h"

#define ROWS 21
#define COLUMNS 40
#define TILES (ROWS * COLUMNS)
#define TILE_SIZE 8
#define WAVE_FRAMES 30
#define FLIGHT_FRAMES 30
#define BLACK_FRAMES 5
#define MIDDLE_X 160
#define MIDDLE_Y 120

/* A corner that tiles next to each other share. */
typedef struct {
    s16 x, y;                   /* 00: on the screen */
    s32 distance;               /* 04: from the middle of the screen */
    s32 unk08;                  /* 08 */
} GridCorner;

/* One tile of the picture. */
typedef struct {
    POLY_FT4 packets[2];        /* 00: one for each picture being drawn */
    GridCorner *corners[4];     /* 50 */
    SVECTOR place;              /* 60 */
    SVECTOR step;               /* 68 */
    SVECTOR turn;               /* 70 */
    SVECTOR spin;               /* 78 */
} PictureTile;

/* What moves a tile, in the fast RAM. */
typedef struct {
    SVECTOR corners[4];         /* 00: from the tile's middle */
    SVECTOR middle;             /* 20: on the screen */
    MATRIX matrix;              /* 28 */
} TileWork;

#define TILE_WORK ((TileWork *)0x1F800000)
#define TILE_MATRIX ((MATRIX *)0x1F800028)

/* The settings a picture of the battle begins with. */
typedef struct {
    DRAWENV drawing;            /* 00 */
    DISPENV display;            /* 5C */
} PictureSettings;

#define SHOWN_PICTURE ((PictureSettings *)battle_frame)
#define setPacketColour(p, r, g, b) (p)->r0 = (r); (p)->g0 = (g); (p)->b0 = (b)
#define SCREEN_POINT(field) (*(DVECTOR *)&(field))

extern s32 escape_buffer;
extern s32 escape_wave_strength;
extern VECTOR escape_tile_scale;
extern GridCorner escape_grid[ROWS + 1][COLUMNS + 1];
extern PictureTile escape_tiles[TILES];
extern POLY_F4 escape_black_faces[2];

extern s32 DrawSync(s32 mode);
extern s32 MoveImage(RECT *from, s32 x, s32 y);
extern u16 GetTPage(s32 depth, s32 blend, s32 x, s32 y);
extern void SetPolyF4(POLY_F4 *packet);
extern void SetPolyFT4(POLY_FT4 *packet);
extern void CatPrim(void *first, void *second);
extern void AddPrims(u32 *order, void *first, void *last);
extern s32 ReadGeomScreen(void);

/*
 * @routine m_escape 801B0020 CopyEscapePicture
 * WHAT IT DOES: Copies the picture that is shown into the textures.
 * HOW: In two halves, as a texture page is not wide enough. Waits until the copy is done.
 * Entry: nothing. Exit: the picture in the video memory at 768, 0 and 640, 256.
 */
void CopyEscapePicture(void)
{
    RECT left;
    RECT right;
    s16 x;
    s16 y;

    x = SHOWN_PICTURE->display.disp.x;
    left.x = x;
    right.x = x + 160;
    y = SHOWN_PICTURE->display.disp.y;
    left.w = right.w = 160;
    left.h = right.h = 168;
    left.y = right.y = y;
    MoveImage(&left, 768, 0);
    MoveImage(&right, 640, 256);
    DrawSync(0);
}

/*
 * @routine m_escape 801B009C SetupEscapeTiles
 * WHAT IT DOES: Makes the tiles of the picture ready.
 * HOW: Takes the actors off the screen. Each corner of the grid gets its distance from the middle, each tile its corners, its part of the copied
 *      picture and a random way and spin. All tiles of a picture are joined to one chain. The two black faces that cover the battle are filled.
 * Entry: nothing. Exit: the grid, the tiles and the black faces.
 */
void SetupEscapeTiles(void)
{
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 tile;

    for (i = 0; i < ACTORS; i++) {
        battleModels[i].displayFlags = battleModels[i].displayFlags & 0x7F | 2;
    }
    for (i = 0; i < ROWS + 1; i++) {
        for (j = 0; j < COLUMNS + 1; j++) {
            x = j * TILE_SIZE - MIDDLE_X;
            y = i * TILE_SIZE - MIDDLE_Y;
            escape_grid[i][j].distance = SquareRoot0(x * x + y * y);
        }
    }
    tile = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLUMNS; j++) {
            escape_tiles[tile].turn.vx = escape_tiles[tile].turn.vy = escape_tiles[tile].turn.vz = 0;
            escape_tiles[tile].spin.vx = (rand() & 0x3FF) - 0x200;
            escape_tiles[tile].spin.vy = (rand() & 0x3FF) - 0x200;
            escape_tiles[tile].spin.vz = (rand() & 0x3FF) - 0x200;
            escape_tiles[tile].place.vx = escape_tiles[tile].place.vy = escape_tiles[tile].place.vz = 0;
            escape_tiles[tile].step.vx = (j - COLUMNS / 2) * 2 + ((rand() & 3) - 2);
            escape_tiles[tile].step.vy = (i - 15) * 2 + ((rand() & 3) - 2);
            escape_tiles[tile].step.vz = (rand() & 0x7F) - 0x80;
            SetPolyFT4(&escape_tiles[tile].packets[0]);
            setPacketColour(&escape_tiles[tile].packets[0], 128, 128, 128);
            SetPolyFT4(&escape_tiles[tile].packets[1]);
            setPacketColour(&escape_tiles[tile].packets[1], 128, 128, 128);
            if (j < COLUMNS / 2) {
                escape_tiles[tile].packets[0].u0 = escape_tiles[tile].packets[1].u0 = escape_tiles[tile].packets[0].u2 =
                    escape_tiles[tile].packets[1].u2 = j * TILE_SIZE;
                escape_tiles[tile].packets[0].u1 = escape_tiles[tile].packets[1].u1 = escape_tiles[tile].packets[0].u3 =
                    escape_tiles[tile].packets[1].u3 = j * TILE_SIZE + TILE_SIZE;
                escape_tiles[tile].packets[0].tpage = GetTPage(2, 0, 768, 0);
                escape_tiles[tile].packets[1].tpage = GetTPage(2, 0, 768, 0);
            } else {
                escape_tiles[tile].packets[0].u0 = escape_tiles[tile].packets[1].u0 = escape_tiles[tile].packets[0].u2 =
                    escape_tiles[tile].packets[1].u2 = (j - COLUMNS / 2) * TILE_SIZE;
                escape_tiles[tile].packets[0].u1 = escape_tiles[tile].packets[1].u1 = escape_tiles[tile].packets[0].u3 =
                    escape_tiles[tile].packets[1].u3 = (j - COLUMNS / 2) * TILE_SIZE + TILE_SIZE;
                escape_tiles[tile].packets[0].tpage = GetTPage(2, 0, 640, 256);
                escape_tiles[tile].packets[1].tpage = GetTPage(2, 0, 640, 256);
            }
            escape_tiles[tile].packets[0].v0 = escape_tiles[tile].packets[1].v0 = escape_tiles[tile].packets[0].v1 =
                escape_tiles[tile].packets[1].v1 = i * TILE_SIZE;
            escape_tiles[tile].packets[0].v2 = escape_tiles[tile].packets[1].v2 = escape_tiles[tile].packets[0].v3 =
                escape_tiles[tile].packets[1].v3 = i * TILE_SIZE + TILE_SIZE;
            escape_tiles[tile].corners[0] = &escape_grid[i][j];
            escape_tiles[tile].corners[1] = &escape_grid[i][j + 1];
            escape_tiles[tile].corners[2] = &escape_grid[i + 1][j];
            escape_tiles[tile].corners[3] = &escape_grid[i + 1][j + 1];
            if (tile != 0) {
                CatPrim(&escape_tiles[tile - 1].packets[0], &escape_tiles[tile].packets[0]);
                CatPrim(&escape_tiles[tile - 1].packets[1], &escape_tiles[tile].packets[1]);
            }
            tile++;
        }
    }
    SetPolyF4(&escape_black_faces[0]);
    escape_black_faces[0].r0 = 0;
    escape_black_faces[0].g0 = 0;
    escape_black_faces[0].b0 = 0;
    escape_black_faces[0].x0 = 0;
    escape_black_faces[0].y0 = 0;
    escape_black_faces[0].x1 = 320;
    escape_black_faces[0].y1 = 0;
    escape_black_faces[0].x2 = 0;
    escape_black_faces[0].y2 = 166;
    escape_black_faces[0].x3 = 320;
    escape_black_faces[0].y3 = 166;
    SetPolyF4(&escape_black_faces[1]);
    escape_black_faces[1].r0 = 0;
    escape_black_faces[1].g0 = 0;
    escape_black_faces[1].b0 = 0;
    escape_black_faces[1].x0 = 0;
    escape_black_faces[1].y0 = 0;
    escape_black_faces[1].x1 = 320;
    escape_black_faces[1].y1 = 0;
    escape_black_faces[1].x2 = 0;
    escape_black_faces[1].y2 = 166;
    escape_black_faces[1].x3 = 320;
    escape_black_faces[1].y3 = 166;
}

/*
 * @routine m_escape 801B063C EscapeTilesTask
 * WHAT IT DOES: Lets the picture swim and then fall to pieces.
 * HOW: For 30 frames the corners of the grid move out and in with a wave that goes from the middle to the edges and gets stronger. For 30 more
 *      each tile flies its own way in space and spins, while it is pulled towards the viewer and down. 5 frames without a picture follow, then
 *      the task ends.
 * Entry: nothing; the running task holds the frame. Exit: the tiles are drawn before all else.
 */
void EscapeTilesTask(void)
{
    s32 cue;
    s32 flag;
    MovingEffectTask *task;
    TileWork *work;
    MATRIX *matrix;
    s32 time;
    s32 phase;
    s32 x;
    s32 y;
    s32 size;
    s32 screen;
    s32 i;
    s32 j;

    task = &effect_tasks[current_effect_task];
    work = TILE_WORK;
    matrix = TILE_MATRIX;
    time = task->frame;
    if (time < WAVE_FRAMES) {
        escape_wave_strength += 24;
        for (i = 0, phase = time * 500; i < ROWS + 1; i++) {
            for (j = 0; j < COLUMNS + 1; j++) {
                x = j * TILE_SIZE - MIDDLE_X;
                y = i * TILE_SIZE - MIDDLE_Y;
                size = (rsin(escape_grid[i][j].distance * 100 - phase) * escape_wave_strength >> 12) + (escape_wave_strength + 0x1000);
                escape_grid[i][j].x = (x * size >> 12) + MIDDLE_X;
                escape_grid[i][j].y = (y * size >> 12) + MIDDLE_Y;
            }
        }
        for (i = 0; i < TILES; i++) {
            SCREEN_POINT(escape_tiles[i].packets[escape_buffer].x0) = SCREEN_POINT(escape_tiles[i].corners[0]->x);
            SCREEN_POINT(escape_tiles[i].packets[escape_buffer].x1) = SCREEN_POINT(escape_tiles[i].corners[1]->x);
            SCREEN_POINT(escape_tiles[i].packets[escape_buffer].x2) = SCREEN_POINT(escape_tiles[i].corners[2]->x);
            SCREEN_POINT(escape_tiles[i].packets[escape_buffer].x3) = SCREEN_POINT(escape_tiles[i].corners[3]->x);
        }
    } else {
        time -= WAVE_FRAMES;
        if (time < FLIGHT_FRAMES) {
            screen = ReadGeomScreen() * 4;
            for (i = 0; i < TILES; i++) {
                work->corners[0].vx = escape_tiles[i].corners[0]->x - MIDDLE_X;
                work->corners[0].vy = escape_tiles[i].corners[0]->y - MIDDLE_Y;
                work->corners[0].vz = 0;
                work->corners[1].vx = escape_tiles[i].corners[1]->x - MIDDLE_X;
                work->corners[1].vy = escape_tiles[i].corners[1]->y - MIDDLE_Y;
                work->corners[1].vz = 0;
                work->corners[2].vx = escape_tiles[i].corners[2]->x - MIDDLE_X;
                work->corners[2].vy = escape_tiles[i].corners[2]->y - MIDDLE_Y;
                work->corners[2].vz = 0;
                work->corners[3].vx = escape_tiles[i].corners[3]->x - MIDDLE_X;
                work->corners[3].vy = escape_tiles[i].corners[3]->y - MIDDLE_Y;
                work->corners[3].vz = 0;
                work->middle.vx = work->corners[0].vx + work->corners[1].vx + work->corners[2].vx +
                    work->corners[3].vx >> 2;
                work->middle.vy = work->corners[0].vy + work->corners[1].vy + work->corners[2].vy +
                    work->corners[3].vy >> 2;
                work->corners[0].vx -= work->middle.vx;
                work->corners[0].vy -= work->middle.vy;
                work->corners[1].vx -= work->middle.vx;
                work->corners[1].vy -= work->middle.vy;
                work->corners[2].vx -= work->middle.vx;
                work->corners[2].vy -= work->middle.vy;
                work->corners[3].vx -= work->middle.vx;
                work->corners[3].vy -= work->middle.vy;
                escape_tiles[i].place.vx += escape_tiles[i].step.vx;
                escape_tiles[i].place.vy += escape_tiles[i].step.vy;
                escape_tiles[i].place.vz += escape_tiles[i].step.vz;
                escape_tiles[i].step.vz -= escape_tiles[i].step.vz >> 4;
                escape_tiles[i].step.vy += 4;
                RotMatrixYXZ(&escape_tiles[i].turn, matrix);
                ScaleMatrix(matrix, &escape_tile_scale);
                matrix->t[0] = work->middle.vx * 4 + escape_tiles[i].place.vx;
                matrix->t[1] = work->middle.vy * 4 + escape_tiles[i].place.vy;
                matrix->t[2] = screen + escape_tiles[i].place.vz;
                SetRotMatrix(matrix);
                SetTransMatrix(matrix);
                RotTransPers4(&work->corners[0], &work->corners[1], &work->corners[2], &work->corners[3],
                    (u32 *)&escape_tiles[i].packets[escape_buffer].x0, (u32 *)&escape_tiles[i].packets[escape_buffer].x1,
                    (u32 *)&escape_tiles[i].packets[escape_buffer].x2, (u32 *)&escape_tiles[i].packets[escape_buffer].x3, &cue, &flag);
                escape_tiles[i].turn.vx += escape_tiles[i].spin.vx;
                escape_tiles[i].turn.vy += escape_tiles[i].spin.vy;
                escape_tiles[i].turn.vz += escape_tiles[i].spin.vz;
            }
        } else {
            time -= FLIGHT_FRAMES;
            if (time < BLACK_FRAMES) {
                escape_buffer ^= 1;
                task->frame++;
                return;
            }
            task->state = -1;
            return;
        }
    }
    AddPrims(&battle_frame->behind, &escape_tiles[0].packets[escape_buffer], &escape_tiles[TILES - 1].packets[escape_buffer]);
    escape_buffer ^= 1;
    task->frame++;
}

/*
 * @routine m_escape 801B0E00 HideEscapeBattle
 * WHAT IT DOES: Takes the battle off the screen under the tiles.
 * HOW: Sets the three bits that keep the stage and the rest from being drawn, and hides all ten actors. Runs once.
 * Entry: nothing. Exit: the display flags.
 */
void HideEscapeBattle(void)
{
    MovingEffectTask *task;
    s32 i;

    task = &effect_tasks[current_effect_task];
    stage_hide_flags |= 7;
    for (i = 0; i < ACTORS; i++) {
        battleModels[i].displayFlags |= 2;
    }
    task->state = -1;
}

/*
 * @routine m_escape 801B0E60 SetupEscapeEffect
 * WHAT IT DOES: Starts the magic Escape.
 * HOW: Makes the tiles ready, copies the picture that is shown, starts the two tasks and plays the sound.
 * Entry: nothing. Exit: the tasks run.
 */
void SetupEscapeEffect(void)
{
    SetupEscapeTiles();
    CopyEscapePicture();
    StartEffectTask(EscapeTilesTask);
    StartEffectTask(HideEscapeBattle);
    PlayEffectSound(32, 64, 93);
}
