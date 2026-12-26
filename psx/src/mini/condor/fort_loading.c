/* The files of the battle: reading them from the disc, and taking the ground, the camera and the pictures out of them. */
#include "fort_battle.h"

/* Where a file is loaded to. Its first words are the places of its parts. */
#define FORT_FILE ((s32 *)0x801B0000)
#define CAMERA_FILE ((FortCameraFile *)0x8018FF80)
#define TEXT_PIXELS 0x80168000
#define FILE_HEIGHTS 24

/* The files, by their place in fort_files. */
enum { FILE_CAMERA = 0, FILE_MAP_LEFT = 1, FILE_MAP_RIGHT = 2, FILE_PICTURES = 3, FILE_DATA = 4, FILE_PALETTE = 5 };

typedef struct { u32 mode; RECT *crect; u32 *caddr; RECT *prect; u32 *paddr; } TIM_IMAGE;

/* How the camera stands. */
typedef struct {
    MATRIX view;
    s32 unk20;
    s16 distance;
} FortCameraFile;

/* A piece of ground in the file. The first vector stands upright on it, the others are its corners. */
typedef struct {
    s16 vectors[4][3];
    s16 neighbours[3];               /* the high byte comes first */
    s16 pad;
} FortGroundEntry;                   /* 0x20 */

/* The corners of a piece on the screen. */
#define EDGE_POINT(piece, n) ((FortCursor *)&(piece)->unk26[2 + (n) * 8])

#define SET_RECT(r, left, top, across, down) \
    (r)->x = (left), (r)->y = (top), (r)->w = (across), (r)->h = (down)

extern s32 fort_files[];
extern s32 InitGeom();
extern s32 SetGeomOffset();
extern s32 SetGeomScreen();
extern s32 MulMatrix2();
extern s32 RotTransPers();
extern s32 SetLineF4();
extern s32 SetShadeTex();
extern s32 OpenTIM();
extern s32 ReadTIM();
extern s32 bcopy();
extern s32 DiscRead();
extern s32 DiscReadPacked();
extern s32 DiscStep(void);
extern s32 DoNothingForFort();

void ReadFortFile(s32 file, s32 size, s32 place);
void ReadPackedFortFile(s32 file, s32 size, s32 place);
s32 LoadFortPicture(u32 offset, s32 x, s32 y, s32 paletteX, s32 paletteY);
s32 LoadFortMapPicture(s32 x, s32 y, s32 paletteX, s32 paletteY);

/* The place of a part of a file in memory. The file's words count from its start, and a part begins at a full word. */
extern __inline__ s32 GetFortPart(s32 *file, s32 part)
{
    s32 offset;

    offset = file[part];
    if (offset & 3) {
        offset &= ~3;
        offset += 4;
    }
    return offset + (s32)file;
}

/* Moves a place of the map to where the limits of a piece are counted from. Both ways are the same. */
extern __inline__ s32 ShiftFortPlace(s16 value)
{
    s32 place;

    if (value & 0x8000) {
        place = value;
    } else {
        place = value;
    }
    return place + 0x4000;
}

/* The lowest of three coordinates. */
extern __inline__ s16 LowestOf(s16 a, s16 b, s16 c)
{
    if (a <= b) {
        if (a <= c) {
            return a;
        }
        return c;
    }
    if (b <= c) {
        return b;
    }
    return c;
}

/* The highest of three coordinates. */
extern __inline__ s16 HighestOf(s16 a, s16 b, s16 c)
{
    if (a >= b) {
        if (a >= c) {
            return a;
        }
        return c;
    }
    if (b >= c) {
        return b;
    }
    return c;
}

/*
 * @routine condor 800B1FD0 LoadFortGroundPieces
 * WHAT IT DOES: Works out the frame round a piece of ground.
 * HOW: The lowest and the highest place of its three corners from the left and from the top, each moved by 0x4000. The
 *      tilt a unit gets on it is the same for all pieces.
 * Entry: the piece. Exit: its limits, pitch and roll.
 */
void LoadFortGroundPieces(FortGroundPiece *piece)
{
    s16 one;
    s16 two;
    s16 three;
    s32 unused[20];
    SVECTOR first;
    SVECTOR last;
    s32 unusedToo[10];

    first.vx = 0;
    first.vy = 0;
    first.vz = 0;
    last.vx = 0;
    last.vy = 0;
    last.vz = 0;
    one = ShiftFortPlace(EDGE_POINT(piece, 0)->x);
    two = ShiftFortPlace(EDGE_POINT(piece, 1)->x);
    three = ShiftFortPlace(EDGE_POINT(piece, 2)->x);
    piece->left = LowestOf(one, two, three);
    piece->right = HighestOf(one, two, three);
    one = ShiftFortPlace(EDGE_POINT(piece, 0)->y);
    two = ShiftFortPlace(EDGE_POINT(piece, 1)->y);
    three = ShiftFortPlace(EDGE_POINT(piece, 2)->y);
    piece->top = LowestOf(one, two, three);
    piece->bottom = HighestOf(one, two, three);
    piece->pitch = 256;
    piece->roll = 0;
}

/*
 * @routine condor 800B21A8 ReadFortGround
 * WHAT IT DOES: Reads the pieces of the ground from the file.
 * HOW: The heights change their place with the depth, so that the pieces lie as the camera sees them. Each corner is
 *      turned into a place of the screen, from which the frame round the piece is made. The numbers of the pieces beside
 *      it have their bytes the other way round. The packets of the outlines lie behind the pieces.
 * Entry: the file and the ground. Exit: the pieces, and their number in fort_ground_count.
 */
void ReadFortGround(u8 *file, FortGroundPiece *piece)
{
    s32 screen;
    s32 depth;
    s32 flag;
    LINE_F4 *second;
    LINE_F4 *line;
    FortGroundEntry *entry;
    s16 i;
    u32 word;
    s32 count;

    line = (LINE_F4 *)((u8 *)piece + 0x9800);
    second = (LINE_F4 *)((u8 *)piece + 0xD000);
    fort_view_x = 96;
    fort_view_y = 408;
    fort_ground_count = file[0] + file[1] * 256;
    entry = (FortGroundEntry *)(file + 0x10);
    /* The original has a limit here that nothing reads; its value is not known. 512 is the room before the outlines. */
    count = fort_ground_count;
    if (count > 512) {
        count = 512;
    }
    for (i = 0; i < fort_ground_count; i++) {
        SetLineF4(line);
        SetShadeTex(line, 1);
        ((SVECTOR *)piece->normal)->vx = entry->vectors[0][0];
        ((SVECTOR *)piece->normal)->vy = entry->vectors[0][1];
        ((SVECTOR *)piece->normal)->vz = entry->vectors[0][2];
        piece->corners[0].vx = entry->vectors[1][0];
        piece->corners[0].vy = entry->vectors[1][1];
        piece->corners[0].vz = entry->vectors[1][2];
        piece->corners[1].vx = entry->vectors[2][0];
        piece->corners[1].vy = entry->vectors[2][1];
        piece->corners[1].vz = entry->vectors[2][2];
        piece->corners[2].vx = entry->vectors[3][0];
        piece->corners[2].vy = entry->vectors[3][1];
        piece->corners[2].vz = entry->vectors[3][2];
        ((SVECTOR *)piece->normal)->vy = entry->vectors[0][2];
        piece->corners[0].vy = entry->vectors[1][2];
        piece->corners[1].vy = entry->vectors[2][2];
        piece->corners[2].vy = entry->vectors[3][2];
        ((SVECTOR *)piece->normal)->vz = -entry->vectors[0][1];
        piece->corners[0].vz = -entry->vectors[1][1];
        piece->corners[1].vz = -entry->vectors[2][1];
        piece->corners[2].vz = -entry->vectors[3][1];
        RotTransPers(&piece->corners[0], &screen, &depth, &flag);
        EDGE_POINT(piece, 0)->x = screen - fort_camera_place.vx - 160;
        EDGE_POINT(piece, 0)->y = (screen >> 16) - fort_camera_place.vy - 120;
        RotTransPers(&piece->corners[1], &screen, &depth, &flag);
        EDGE_POINT(piece, 1)->x = screen - fort_camera_place.vx - 160;
        EDGE_POINT(piece, 1)->y = (screen >> 16) - fort_camera_place.vy - 120;
        RotTransPers(&piece->corners[2], &screen, &depth, &flag);
        EDGE_POINT(piece, 2)->x = screen - fort_camera_place.vx - 160;
        EDGE_POINT(piece, 2)->y = (screen >> 16) - fort_camera_place.vy - 120;
        piece->neighbours[0] = entry->neighbours[0];
        piece->neighbours[1] = entry->neighbours[1];
        piece->neighbours[2] = entry->neighbours[2];
        word = (u16)piece->neighbours[0];
        piece->neighbours[0] = word >> 8 | word << 8;
        word = (u16)piece->neighbours[1];
        piece->neighbours[1] = word >> 8 | word << 8;
        word = (u16)piece->neighbours[2];
        piece->neighbours[2] = word >> 8 | word << 8;
        LoadFortGroundPieces(piece);
        line->r0 = 128;
        line->g0 = 0;
        line->b0 = 0;
        *second = *line;
        second++;
        piece++;
        entry++;
        line++;
    }
}

/*
 * @routine condor 800B2520 LoadFortCamera
 * WHAT IT DOES: Loads the camera and the pictures of the battle.
 * HOW: The view from the file is turned by the camera's own pitch, which stays at 70. The map's picture and the pictures
 *      of the panels go to the picture memory, the rest of the pictures file is spread to its places from 80188000 on.
 * Entry: the middle of the screen and a number that is not used. Exit: the camera's globals.
 */
void LoadFortCamera(s32 x, s32 y, s32 unused)
{
    fort_buttons_held = 0;
    InitGeom();
    SetGeomOffset(x, y);
    ReadPackedFortFile(FILE_CAMERA, 128, (s32)FORT_FILE);
    bcopy(GetFortPart(FORT_FILE, 0), CAMERA_FILE, 128);
    fort_camera = CAMERA_FILE->view;
    fort_camera_distance = CAMERA_FILE->distance;
    SetGeomScreen(fort_camera_distance);
    SetRotMatrix(&fort_camera);
    SetTransMatrix(&fort_camera);
    fort_camera_turn.vx = 70;
    fort_camera_turn.vy = 0;
    fort_camera_turn.vz = 0;
    fort_camera_place.vx = 0;
    fort_camera_place.vy = 0;
    fort_camera_place.vz = 0;
    RotMatrix(&fort_camera_turn, &fort_view);
    TransMatrix(&fort_view, &fort_camera_place);
    MulMatrix2(&fort_view, &fort_camera);
    SetRotMatrix(&fort_camera);
    SetTransMatrix(&fort_camera);
    LoadFortMapPicture(320, 0, 0, 496);
    ReadPackedFortFile(FILE_PICTURES, 0x40000, (s32)FORT_FILE);
    bcopy(FORT_FILE, 0x80188000, 0x8000);
    LoadFortPicture(FORT_FILE[5], 896, 0, 896, 240);
    LoadFortPicture(FORT_FILE[6], 960, 0, 960, 240);
    LoadFortPicture(FORT_FILE[7], 832, 0, 832, 240);
    bcopy(GetFortPart(FORT_FILE, 8), 0x80190000, 0x8000);
    bcopy(GetFortPart(FORT_FILE, 9), 0x80198000, 0x8000);
    bcopy(GetFortPart(FORT_FILE, 10), 0x801A0000, 0x8000);
    bcopy(GetFortPart(FORT_FILE, 11), 0x801A8000, 0x8000);
}

/*
 * @routine condor 800B2804 LoadFortUnitData
 * WHAT IT DOES: Loads the values of the units, the ground and the models.
 * HOW: The heights at which the marker stands over each kind of unit come from a table of the program. The models stay at
 *      801B0000.
 * Entry: nothing. Exit: the ground's pieces.
 */
void LoadFortUnitData(void)
{
    u8 heights[FILE_HEIGHTS] = {
        0, 40, 40, 44, 40, 20, 28, 44, 44, 0, 0, 0, 40, 40, 20, 20, 48, 38, 30, 40, 20, 20, 20, 20
    };
    u32 i;

    for (i = 0; i < FILE_HEIGHTS; i++) {
        fort_marker_heights[i] = heights[i];
    }
    ReadFortFile(FILE_DATA, 0x10000, (s32)FORT_DATA);
    ReadPackedFortFile(FILE_CAMERA, 0x40000, (s32)FORT_FILE);
    ReadFortGround((u8 *)(GetFortPart(FORT_FILE, 2)), fort_ground);
    bcopy(GetFortPart(FORT_FILE, 3), FORT_FILE, 0x40000);
}

/*
 * @routine condor 800B2940 LoadFortPicture
 * WHAT IT DOES: Puts a picture of the file into the picture memory.
 * HOW: The library finds the pixels and the palette. Each goes to the place given, whatever the file says.
 * Entry: where the picture lies in the file, the place of the pixels and of the palette. Exit: the size of the pixels,
 *        width in the low half.
 */
s32 LoadFortPicture(u32 offset, s32 x, s32 y, s32 paletteX, s32 paletteY)
{
    TIM_IMAGE image;
    s32 size;

    OpenTIM(offset / 4 * 4 + (s32)FORT_FILE);
    ReadTIM(&image);
    size = 0;
    if (image.paddr) {
        SET_RECT(&fort_picture_area, x, y, image.prect->w, image.prect->h);
        LoadImage(&fort_picture_area, image.paddr);
        size = image.prect->w | image.prect->h << 16;
    }
    if (image.caddr) {
        SET_RECT(&fort_picture_area, paletteX, paletteY, image.crect->w, image.crect->h);
        LoadImage(&fort_picture_area, image.caddr);
    }
    DrawSync(0);
    return size;
}

/*
 * @routine condor 800B2A70 LoadFortMapPicture
 * WHAT IT DOES: Loads the picture of the map.
 * HOW: Its two halves stand beside each other, 256 by 512 words each. The palette is put down twice, 8 lines apart.
 *      Another palette goes to line 497.
 * Entry: the place of the pixels and of the palette. Exit: 0.
 */
s32 LoadFortMapPicture(s32 x, s32 y, s32 paletteX, s32 paletteY)
{
    TIM_IMAGE unused;

    ReadPackedFortFile(FILE_MAP_LEFT, 0x48000, (s32)FORT_FILE);
    SET_RECT(&fort_picture_area, paletteX, paletteY, 256, 1);
    LoadImage(&fort_picture_area, (u8 *)FORT_FILE + 0x14);
    DrawSync(0);
    SET_RECT(&fort_picture_area, paletteX, paletteY + 8, 256, 1);
    LoadImage(&fort_picture_area, (u8 *)FORT_FILE + 0x14);
    DrawSync(0);
    SET_RECT(&fort_picture_area, x, y, 256, 512);
    LoadImage(&fort_picture_area, (u8 *)FORT_FILE + 0x220);
    DrawSync(0);
    ReadPackedFortFile(FILE_MAP_RIGHT, 0x48000, (s32)FORT_FILE);
    SET_RECT(&fort_picture_area, x + 256, y, 256, 512);
    LoadImage(&fort_picture_area, FORT_FILE);
    DrawSync(0);
    ReadPackedFortFile(FILE_PALETTE, 0x130000, TEXT_PIXELS);
    SET_RECT(&fort_picture_area, 0, 497, 256, 1);
    LoadImage(&fort_picture_area, TEXT_PIXELS + 0x14);
    DrawSync(0);
    return 0;
}

/*
 * @routine condor 800B2C30 ReadFortFile
 * WHAT IT DOES: Reads a file as it is on the disc and waits for it.
 * HOW: The table has the first sector and the size of each file. The size given is not used.
 * Entry: the file's number, a size, the place to load to. Exit: nothing.
 */
void ReadFortFile(s32 file, s32 size, s32 place)
{
    DiscRead(fort_files[file * 2], fort_files[file * 2 + 1], place, DoNothingForFort);
    while (DiscStep()) {
    }
}

/*
 * @routine condor 800B2C84 ReadPackedFortFile
 * WHAT IT DOES: Reads a packed file and waits for it.
 * HOW: The same with the routine that unpacks what it reads.
 * Entry: the file's number, a size that is not used, the place to load to. Exit: nothing.
 */
void ReadPackedFortFile(s32 file, s32 size, s32 place)
{
    DiscReadPacked(fort_files[file * 2], fort_files[file * 2 + 1], place, DoNothingForFort);
    while (DiscStep()) {
    }
}
