/* The pictures of the motorcycle chase: their places in the texture memory and the parts they are cut into. */
#include "ff7.h"
#include "highway.h"

/* sets the four corners of a picture */
#define SET_CORNERS(picture, left, top, right, bottom) \
    (picture).u0 = (left); \
    (picture).v0 = (top); \
    (picture).u1 = (right); \
    (picture).v1 = (top); \
    (picture).u2 = (left); \
    (picture).v2 = (bottom); \
    (picture).u3 = (right); \
    (picture).v3 = (bottom)

/*
 * @routine highway 800A4144 LoadChasePictures
 * WHAT IT DOES: loads the chase's 52 pictures into the texture memory and notes where they are.
 * HOW: then the places of the five strength gauges on the screen, the player's in the middle below, the others in
 *      the corners. Each picture file is opened a second time for nothing.
 * Entry: chase_picture_files = the files. Exit: the texture pages and palettes, strength_gauges.
 */
void LoadChasePictures(void)
{
    s32 i;
    TimImage image;

    for (i = 0; i < 52; i++) {
        LoadChasePictureFile(chase_picture_files[i]);
        OpenTIM(chase_picture_files[i]);
        ReadTIM(&image);
    }
    chase_picture_pages[0] = GetTPage(1, 1, 704, 256);
    chase_picture_palettes[0] = GetClut(0, 509);
    chase_picture_pages[1] = GetTPage(1, 1, 704, 256);
    chase_picture_palettes[1] = GetClut(0, 509);
    chase_picture_pages[2] = GetTPage(1, 1, 704, 256);
    chase_picture_palettes[2] = GetClut(0, 509);
    road_texture_pages[0] = GetTPage(0, 1, 640, 0);
    road_palettes[0] = GetClut(0, 480);
    road_texture_pages[1] = GetTPage(0, 1, 640, 64);
    road_palettes[1] = GetClut(0, 481);
    road_texture_pages[2] = GetTPage(0, 1, 640, 128);
    road_palettes[2] = GetClut(32, 480);
    road_texture_pages[3] = GetTPage(0, 1, 640, 192);
    road_palettes[3] = GetClut(16, 480);
    road_texture_pages[4] = GetTPage(1, 1, 704, 64);
    road_palettes[4] = GetClut(0, 510);
    road_texture_pages[5] = GetTPage(0, 1, 576, 192);
    road_palettes[5] = GetClut(240, 483);
    road_texture_pages[6] = GetTPage(0, 1, 576, 64);
    road_palettes[6] = GetClut(240, 482);
    road_texture_pages[7] = GetTPage(0, 1, 576, 128);
    road_palettes[7] = GetClut(240, 484);
    road_texture_pages[8] = GetTPage(0, 1, 704, 0);
    road_palettes[8] = GetClut(240, 481);
    road_texture_pages[9] = GetTPage(0, 1, 704, 192);
    road_palettes[9] = GetClut(240, 485);
    road_texture_pages[10] = GetTPage(0, 1, 768, 192);
    road_palettes[10] = GetClut(240, 480);
    wall_palettes[0] = GetClut(48, 480);
    wall_texture_pages[0] = GetTPage(0, 1, 768, 0);
    wall_palettes[1] = GetClut(64, 480);
    wall_texture_pages[1] = GetTPage(0, 1, 768, 0);
    wall_palettes[2] = GetClut(80, 480);
    wall_texture_pages[2] = GetTPage(0, 1, 768, 0);
    wall_palettes[3] = GetClut(96, 480);
    wall_texture_pages[3] = GetTPage(0, 1, 768, 0);
    wall_palettes[4] = GetClut(112, 480);
    wall_texture_pages[4] = GetTPage(0, 1, 768, 0);
    wall_palettes[5] = GetClut(128, 480);
    wall_texture_pages[5] = GetTPage(0, 1, 768, 0);
    wall_palettes[6] = GetClut(144, 480);
    wall_texture_pages[6] = GetTPage(0, 1, 768, 0);
    wall_palettes[7] = GetClut(160, 480);
    wall_texture_pages[7] = GetTPage(0, 1, 768, 0);
    chase_unread_palette = GetClut(0, 485);
    chase_unread_page = GetTPage(0, 1, 576, 0);
    chase_unread_second_palette = GetClut(48, 482);
    chase_unread_second_page = GetTPage(0, 1, 520, 0);
    strength_gauges[4].x = 217;
    strength_gauges[4].y = 40;
    strength_gauges[4].barX = strength_gauges[4].x + 3;
    strength_gauges[4].barY = strength_gauges[4].y + 9;
    strength_gauges[4].u[0] = 0;
    strength_gauges[4].v[0] = 0;
    strength_gauges[4].u[1] = 92;
    strength_gauges[4].v[1] = 42;
    strength_gauges[4].u[2] = 106;
    strength_gauges[4].v[2] = 42;
    strength_gauges[4].u[3] = 120;
    strength_gauges[4].v[3] = 42;
    strength_gauges[4].w = 84;
    strength_gauges[4].h = 16;
    strength_gauges[4].faceSize = 14;
    strength_gauges[4].faceLeft = 69;
    strength_gauges[2].x = 217;
    strength_gauges[2].y = 20;
    strength_gauges[2].barX = strength_gauges[2].x + 3;
    strength_gauges[2].barY = strength_gauges[2].y + 9;
    strength_gauges[2].u[0] = 0;
    strength_gauges[2].v[0] = 0;
    strength_gauges[2].u[1] = 92;
    strength_gauges[2].v[1] = 14;
    strength_gauges[2].u[2] = 106;
    strength_gauges[2].v[2] = 14;
    strength_gauges[2].u[3] = 120;
    strength_gauges[2].v[3] = 14;
    strength_gauges[2].w = 84;
    strength_gauges[2].h = 16;
    strength_gauges[2].faceSize = 14;
    strength_gauges[2].faceLeft = 69;
    strength_gauges[3].x = 20;
    strength_gauges[3].y = 20;
    strength_gauges[3].barX = strength_gauges[3].x + 17;
    strength_gauges[3].barY = strength_gauges[3].y + 9;
    strength_gauges[3].u[0] = 0;
    strength_gauges[3].v[0] = 16;
    strength_gauges[3].u[1] = 92;
    strength_gauges[3].v[1] = 28;
    strength_gauges[3].u[2] = 106;
    strength_gauges[3].v[2] = 28;
    strength_gauges[3].u[3] = 120;
    strength_gauges[3].v[3] = 28;
    strength_gauges[3].w = 84;
    strength_gauges[3].h = 16;
    strength_gauges[3].faceSize = 14;
    strength_gauges[3].faceLeft = 1;
    strength_gauges[1].x = 20;
    strength_gauges[1].y = 40;
    strength_gauges[1].barX = strength_gauges[1].x + 17;
    strength_gauges[1].barY = strength_gauges[1].y + 9;
    strength_gauges[1].u[0] = 0;
    strength_gauges[1].v[0] = 16;
    strength_gauges[1].u[1] = 92;
    strength_gauges[1].v[1] = 0;
    strength_gauges[1].u[2] = 106;
    strength_gauges[1].v[2] = 0;
    strength_gauges[1].u[3] = 120;
    strength_gauges[1].v[3] = 0;
    strength_gauges[1].w = 84;
    strength_gauges[1].h = 16;
    strength_gauges[1].faceSize = 14;
    strength_gauges[1].faceLeft = 1;
    strength_gauges[0].x = 116;
    strength_gauges[0].y = 200;
    strength_gauges[0].barX = strength_gauges[0].x + 25;
    strength_gauges[0].barY = strength_gauges[0].y + 17;
    strength_gauges[0].u[0] = 0;
    strength_gauges[0].v[0] = 32;
    strength_gauges[0].u[1] = 92;
    strength_gauges[0].v[1] = 56;
    strength_gauges[0].u[2] = 114;
    strength_gauges[0].v[2] = 56;
    strength_gauges[0].u[3] = 136;
    strength_gauges[0].v[3] = 56;
    strength_gauges[0].w = 92;
    strength_gauges[0].h = 24;
    strength_gauges[0].faceSize = 22;
    strength_gauges[0].faceLeft = 1;
    gauge_texture_page = GetTPage(1, 1, 320, 256);
    gauge_palette = GetClut(0, 500);
}

/*
 * @routine highway 800A4914 LoadChasePictureFile
 * WHAT IT DOES: loads a picture file into the picture memory.
 * HOW: all its pictures one after another, each palette before its picture.
 * Entry: file = the file. Exit: nothing.
 */
void LoadChasePictureFile(u32 *file)
{
    TimImage image;

    OpenTIM(file);
    while (ReadTIM(&image)) {
        if (image.clut) {
            LoadImage(image.clutPlace, image.clut);
        }
        if (image.pixels) {
            LoadImage(image.pixelPlace, image.pixels);
        }
    }
}

/*
 * @routine highway 800A4984 PlaceRoadPictures
 * WHAT IT DOES: sets the places of the eleven road pictures and the eight wall pictures and cuts them up.
 * HOW: a road picture is 256 by 64 and is cut into eighths and halves, a wall 64 by 32 and is cut into an upper and a
 *      lower half. A corner is the last dot that belongs to the picture.
 * Entry: the texture pages and palettes. Exit: road_pictures, road_part_pictures, road_half_pictures, wall_pictures, wall_upper_pictures,
 *      wall_lower_pictures.
 */
void PlaceRoadPictures(void)
{
    s32 i;

    SET_CORNERS(road_pictures[0], 0, 0, 255, 63);
    road_pictures[0].tpage = road_texture_pages[0];
    road_pictures[0].clut = road_palettes[0];
    SplitRoadPicture(&road_pictures[0], 0);
    HalveRoadPicture(&road_pictures[0], 0);
    SET_CORNERS(road_pictures[1], 0, 64, 255, 127);
    road_pictures[1].tpage = road_texture_pages[1];
    road_pictures[1].clut = road_palettes[1];
    SplitRoadPicture(&road_pictures[1], 1);
    HalveRoadPicture(&road_pictures[1], 1);
    SET_CORNERS(road_pictures[2], 0, 128, 255, 191);
    road_pictures[2].tpage = road_texture_pages[2];
    road_pictures[2].clut = road_palettes[2];
    SplitRoadPicture(&road_pictures[2], 2);
    HalveRoadPicture(&road_pictures[2], 2);
    SET_CORNERS(road_pictures[3], 0, 192, 255, 255);
    road_pictures[3].tpage = road_texture_pages[3];
    road_pictures[3].clut = road_palettes[3];
    SplitRoadPicture(&road_pictures[3], 3);
    HalveRoadPicture(&road_pictures[3], 3);
    SET_CORNERS(road_pictures[4], 0, 64, 255, 127);
    road_pictures[4].tpage = road_texture_pages[4];
    road_pictures[4].clut = road_palettes[4];
    SplitRoadPicture(&road_pictures[4], 4);
    HalveRoadPicture(&road_pictures[4], 4);
    SET_CORNERS(road_pictures[5], 0, 192, 255, 255);
    road_pictures[5].tpage = road_texture_pages[5];
    road_pictures[5].clut = road_palettes[5];
    SplitRoadPicture(&road_pictures[5], 5);
    HalveRoadPicture(&road_pictures[5], 5);
    SET_CORNERS(road_pictures[6], 0, 64, 255, 127);
    road_pictures[6].tpage = road_texture_pages[6];
    road_pictures[6].clut = road_palettes[6];
    SplitRoadPicture(&road_pictures[6], 6);
    HalveRoadPicture(&road_pictures[6], 6);
    SET_CORNERS(road_pictures[7], 0, 128, 255, 191);
    road_pictures[7].tpage = road_texture_pages[7];
    road_pictures[7].clut = road_palettes[7];
    SplitRoadPicture(&road_pictures[7], 7);
    HalveRoadPicture(&road_pictures[7], 7);
    SET_CORNERS(road_pictures[8], 0, 0, 255, 63);
    road_pictures[8].tpage = road_texture_pages[8];
    road_pictures[8].clut = road_palettes[8];
    SplitRoadPicture(&road_pictures[8], 8);
    HalveRoadPicture(&road_pictures[8], 8);
    SET_CORNERS(road_pictures[9], 0, 192, 255, 255);
    road_pictures[9].tpage = road_texture_pages[9];
    road_pictures[9].clut = road_palettes[9];
    SplitRoadPicture(&road_pictures[9], 9);
    HalveRoadPicture(&road_pictures[9], 9);
    SET_CORNERS(road_pictures[10], 0, 192, 255, 255);
    road_pictures[10].tpage = road_texture_pages[10];
    road_pictures[10].clut = road_palettes[10];
    SplitRoadPicture(&road_pictures[10], 10);
    HalveRoadPicture(&road_pictures[10], 10);
    SET_CORNERS(wall_pictures[0], 0, 0, 63, 31);
    wall_pictures[0].tpage = wall_texture_pages[0];
    wall_pictures[0].clut = wall_palettes[0];
    SET_CORNERS(wall_pictures[1], 64, 0, 127, 31);
    wall_pictures[1].tpage = wall_texture_pages[1];
    wall_pictures[1].clut = wall_palettes[1];
    SET_CORNERS(wall_pictures[2], 128, 0, 191, 31);
    wall_pictures[2].tpage = wall_texture_pages[2];
    wall_pictures[2].clut = wall_palettes[2];
    SET_CORNERS(wall_pictures[3], 192, 0, 255, 31);
    wall_pictures[3].tpage = wall_texture_pages[3];
    wall_pictures[3].clut = wall_palettes[3];
    SET_CORNERS(wall_pictures[4], 0, 32, 63, 63);
    wall_pictures[4].tpage = wall_texture_pages[4];
    wall_pictures[4].clut = wall_palettes[4];
    SET_CORNERS(wall_pictures[5], 64, 32, 127, 63);
    wall_pictures[5].tpage = wall_texture_pages[5];
    wall_pictures[5].clut = wall_palettes[5];
    SET_CORNERS(wall_pictures[6], 128, 32, 191, 63);
    wall_pictures[6].tpage = wall_texture_pages[6];
    wall_pictures[6].clut = wall_palettes[6];
    SET_CORNERS(wall_pictures[7], 192, 32, 255, 63);
    wall_pictures[7].tpage = wall_texture_pages[7];
    wall_pictures[7].clut = wall_palettes[7];
    for (i = 0; i < 8; i++) {
        HalveWallPicture(&wall_pictures[i], &wall_upper_pictures[i], &wall_lower_pictures[i]);
    }
}

/*
 * @routine highway 800A5294 HalveWallPicture
 * WHAT IT DOES: cuts a wall picture into its upper and its lower half.
 * HOW: both halves share the line in the middle.
 * Entry: whole = the picture, upper, lower = room for the halves. Exit: the halves.
 */
void HalveWallPicture(Picture *whole, Picture *upper, Picture *lower)
{
    u8 middle;

    middle = (whole->v0 + whole->v2 - 1) >> 1;
    upper->u0 = whole->u0;
    upper->v0 = whole->v0;
    upper->u1 = whole->u1;
    upper->v1 = whole->v1;
    upper->u2 = whole->u2;
    upper->v2 = middle;
    upper->u3 = whole->u3;
    upper->v3 = middle;
    upper->tpage = whole->tpage;
    upper->clut = whole->clut;
    lower->u0 = whole->u0;
    lower->v0 = middle;
    lower->u1 = whole->u1;
    lower->v1 = middle;
    lower->u2 = whole->u2;
    lower->v2 = whole->v2;
    lower->u3 = whole->u3;
    lower->v3 = whole->v3;
    lower->tpage = whole->tpage;
    lower->clut = whole->clut;
}

/*
 * @routine highway 800A535C SplitRoadPicture
 * WHAT IT DOES: cuts a road picture into eight parts, four across and two down.
 * HOW: each cut lies in the middle between two others; a part begins one dot after the last one ends.
 * Entry: whole = the picture, number = its number. Exit: road_part_pictures from number * 8 on.
 */
void SplitRoadPicture(Picture *whole, s32 number)
{
    u8 middle, left, right, half;
    s32 n;

    middle = (whole->u0 + whole->u1 - 1) >> 1;
    left = (whole->u0 + middle - 1) >> 1;
    right = (whole->u1 + middle - 1) >> 1;
    half = (whole->v0 + whole->v2 - 1) >> 1;
    n = number * 8;
    SET_CORNERS(road_part_pictures[n], whole->u0, whole->v0, left, half);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
    n = number * 8 + 1;
    SET_CORNERS(road_part_pictures[n], left + 1, whole->v0, middle, half);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
    n = number * 8 + 2;
    SET_CORNERS(road_part_pictures[n], middle + 1, whole->v0, right, half);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
    n = number * 8 + 3;
    SET_CORNERS(road_part_pictures[n], right + 1, whole->v0, whole->u1, half);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
    n = number * 8 + 4;
    SET_CORNERS(road_part_pictures[n], whole->u0, half + 1, left, whole->v2);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
    n = number * 8 + 5;
    SET_CORNERS(road_part_pictures[n], left + 1, half + 1, middle, whole->v2);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
    n = number * 8 + 6;
    SET_CORNERS(road_part_pictures[n], middle + 1, half + 1, right, whole->v2);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
    n = number * 8 + 7;
    SET_CORNERS(road_part_pictures[n], right + 1, half + 1, whole->u1, whole->v2);
    road_part_pictures[n].clut = whole->clut;
    road_part_pictures[n].tpage = whole->tpage;
}

/*
 * @routine highway 800A59D8 HalveRoadPicture
 * WHAT IT DOES: cuts a road picture into its left and its right half.
 * HOW: both halves share the column in the middle.
 * Entry: whole = the picture, number = its number. Exit: road_half_pictures from number * 2 on.
 */
void HalveRoadPicture(Picture *whole, s32 number)
{
    u8 middle;

    middle = (whole->u0 + whole->u1 - 1) >> 1;
    road_half_pictures[number * 2].u0 = whole->u0;
    road_half_pictures[number * 2].v0 = whole->v0;
    road_half_pictures[number * 2].u1 = middle;
    road_half_pictures[number * 2].v1 = whole->v1;
    road_half_pictures[number * 2].u2 = whole->u2;
    road_half_pictures[number * 2].v2 = whole->v2;
    road_half_pictures[number * 2].u3 = middle;
    road_half_pictures[number * 2].v3 = whole->v3;
    road_half_pictures[number * 2].clut = whole->clut;
    road_half_pictures[number * 2].tpage = whole->tpage;
    road_half_pictures[number * 2 + 1].u0 = middle;
    road_half_pictures[number * 2 + 1].v0 = whole->v0;
    road_half_pictures[number * 2 + 1].u1 = whole->u1;
    road_half_pictures[number * 2 + 1].v1 = whole->v1;
    road_half_pictures[number * 2 + 1].u2 = middle;
    road_half_pictures[number * 2 + 1].v2 = whole->v2;
    road_half_pictures[number * 2 + 1].u3 = whole->u3;
    road_half_pictures[number * 2 + 1].v3 = whole->v3;
    road_half_pictures[number * 2 + 1].clut = whole->clut;
    road_half_pictures[number * 2 + 1].tpage = whole->tpage;
}
