/* Special places of the world map that have their own colours of light and sky, and the switch for Meteor. */
#include "world_models.h"
#include "gpu_values.h"

typedef struct {
    VECTOR pos;                             /* 00 */
    u8 light_r, light_g, light_b;           /* 10 */
    u8 on;                                  /* 13 */
    u8 top_r, top_g, top_b, unk17;          /* 14: the sky at the upper edge */
    u8 bottom_r, bottom_g, bottom_b, unk1B; /* 18: the sky at the horizon */
    s32 fade_range;                         /* 1C: in units of 0x400 */
    s32 radius;                             /* 20: in units of 0x400 */
} WorldPoint;

extern s32 sky_picture_on;
extern WorldPoint world_points[16];
extern WorldPoint *world_point_chosen;
extern MATRIX world_light_directions;
extern MATRIX water_light_directions;
extern MATRIX world_light_colours;
extern CVECTOR sky_colour_top;
extern CVECTOR sky_colour_bottom;
extern POLY_G4 sky_colour_polys[2];
extern DR_MODE sky_colour_draw_modes[2];

s32 GetWorldBufferIndex(void);
s32 GetWorldMapKind(void);
s32 GetWorldDistance(VECTOR *, VECTOR *);
s16 GetAngleToWorldPoint(VECTOR *, VECTOR *);
void ResetWorldSky(void);
void SetLightMatrix(MATRIX *);
void SetColorMatrix(MATRIX *);
void SetBackColor(s32, s32, s32);
void SetFarColor(s32, s32, s32);

void SetUsualWorldLight(void);

/*
 * @routine world 800AF0A0 SetMeteorShown
 * WHAT IT DOES: Shows or hides Meteor in the sky.
 * HOW: Keeps the switch DrawWorldClouds looks at.
 * Entry: 1 or 0. Exit: sky_picture_on.
 */
void SetMeteorShown(s32 shown)
{
    sky_picture_on = shown;
}

/*
 * @routine world 800AF0B0 ResetWorldPoints
 * WHAT IT DOES: Turns all special places off and sets the usual light.
 * HOW: Clears the switch and the height of the sixteen records; none is chosen.
 * Entry: nothing. Exit: nothing.
 */
void ResetWorldPoints(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        world_points[i].on = 0;
        world_points[i].pos.vy = 0;
    }
    world_point_chosen = NULL;
    SetUsualWorldLight();
}

/*
 * @routine world 800AF110 SetUsualWorldLight
 * WHAT IT DOES: Sets the usual light of the world map.
 * HOW: Under water, map 2, the light has its own direction and the shade is darker and more blue.
 * Entry: nothing. Exit: the geometry processor's light, colour, back colour and far colour.
 */
void SetUsualWorldLight(void)
{
    SetLightMatrix(GetWorldMapKind() == 2 ? &water_light_directions : &world_light_directions);
    if (GetWorldMapKind() == 2) {
        SetBackColor(32, 32, 48);
    } else {
        SetBackColor(64, 64, 64);
    }
    SetColorMatrix(&world_light_colours);
    SetFarColor(0, 0, 0);
}

/*
 * @routine world 800AF1A8 SelectWorldPoint
 * WHAT IT DOES: Chooses the special place the next settings are for.
 * HOW: Keeps the address of its record. A number that is not 0 to 15 changes nothing.
 * Entry: the number, and 1 or 0 to turn it on or off, -1 to leave that. Exit: world_point_chosen.
 */
void SelectWorldPoint(s32 number, s32 on)
{
    if (number >= 0 && number < 16) {
        world_point_chosen = &world_points[number];
        if (on != -1) {
            world_point_chosen->on = on;
        }
    }
}

/*
 * @routine world 800AF1E8 SetWorldPointMesh
 * WHAT IT DOES: Sets the mesh the chosen place lies in.
 * HOW: The mesh is the part of x and z above the low 13 bits. Outside the map nothing is changed.
 * Entry: column and row of the mesh. Exit: nothing.
 */
void SetWorldPointMesh(s32 column, s32 row)
{
    if (world_point_chosen && column >= 0 && column < 36 && row >= 0 && row < 28) {
        world_point_chosen->pos.vx &= 0x1FFF;
        world_point_chosen->pos.vz &= 0x1FFF;
        world_point_chosen->pos.vx |= column << 13;
        world_point_chosen->pos.vz |= row << 13;
    }
}

/*
 * @routine world 800AF24C SetWorldPointOffset
 * WHAT IT DOES: Sets where in its mesh the chosen place lies.
 * HOW: Changes the low 13 bits of x and z.
 * Entry: x and z in the mesh. Exit: nothing.
 */
void SetWorldPointOffset(s32 x, s32 z)
{
    if (world_point_chosen) {
        world_point_chosen->pos.vx &= ~0x1FFF;
        world_point_chosen->pos.vz &= ~0x1FFF;
        world_point_chosen->pos.vx |= x & 0x1FFF;
        world_point_chosen->pos.vz |= z & 0x1FFF;
    }
}

/*
 * @routine world 800AF2A4 SetWorldPointLight
 * WHAT IT DOES: Sets the colour of the light at the chosen place.
 * HOW: Writes the three parts to the chosen record.
 * Entry: red, green, blue. Exit: nothing.
 */
void SetWorldPointLight(s32 red, s32 green, s32 blue)
{
    if (world_point_chosen) {
        world_point_chosen->light_r = red;
        world_point_chosen->light_g = green;
        world_point_chosen->light_b = blue;
    }
}

/*
 * @routine world 800AF2E4 SetWorldPointFadeRange
 * WHAT IT DOES: Sets over what distance the chosen place's colours fade in.
 * HOW: Writes it to the chosen record.
 * Entry: the distance in units of 0x400. Exit: nothing.
 */
void SetWorldPointFadeRange(s32 range)
{
    if (world_point_chosen) {
        world_point_chosen->fade_range = range;
    }
}

/*
 * @routine world 800AF304 SetWorldPointRadius
 * WHAT IT DOES: Sets the distance within which the chosen place's colours are full.
 * HOW: Writes it to the chosen record.
 * Entry: the distance in units of 0x400. Exit: nothing.
 */
void SetWorldPointRadius(s32 radius)
{
    if (world_point_chosen) {
        world_point_chosen->radius = radius;
    }
}

/*
 * @routine world 800AF324 SetWorldPointSkyTop
 * WHAT IT DOES: Sets the upper colour of the sky at the chosen place.
 * HOW: Writes the three parts to the chosen record.
 * Entry: red, green, blue. Exit: nothing.
 */
void SetWorldPointSkyTop(s32 red, s32 green, s32 blue)
{
    if (world_point_chosen) {
        world_point_chosen->top_r = red;
        world_point_chosen->top_g = green;
        world_point_chosen->top_b = blue;
    }
}

/*
 * @routine world 800AF364 SetWorldPointSkyBottom
 * WHAT IT DOES: Sets the lower colour of the sky at the chosen place.
 * HOW: Writes the three parts to the chosen record.
 * Entry: red, green, blue. Exit: nothing.
 */
void SetWorldPointSkyBottom(s32 red, s32 green, s32 blue)
{
    if (world_point_chosen) {
        world_point_chosen->bottom_r = red;
        world_point_chosen->bottom_g = green;
        world_point_chosen->bottom_b = blue;
    }
}

/*
 * @routine world 800AF3A4 UpdateWorldPointLight
 * WHAT IT DOES: Sets the colours of light and sky for this frame by the special places nearby.
 * HOW: For each place that is on and in reach, the usual colours and its own are mixed by the distance beyond its
 *      radius. The light goes to the geometry processor, the sky to the polygon of this picture buffer. The sky's
 *      parts stop at 255. When none is in reach, all is as usual. The sky is dithered only while a place is in
 *      reach and no radius is entered.
 * Entry: the place to compare with. Exit: nothing.
 */
void UpdateWorldPointLight(VECTOR *place)
{
    MATRIX light;
    WorldPoint *point;
    POLY_G4 *sky;
    s32 buffer;
    s32 found;
    s32 inside;
    s32 distance;
    s32 range;
    s32 i;
    u32 red, green, blue;

    found = 0;
    inside = 0;
    buffer = GetWorldBufferIndex();
    sky = &sky_colour_polys[buffer];
    for (i = 0; i < 16; i++) {
        point = &world_points[i];
        if (point->on) {
            distance = GetWorldDistance(place, &point->pos) - point->radius * 0x400;
            if (distance < 0) {
                distance = 0;
                inside = 1;
            }
            range = point->fade_range * 0x400;
            if (distance < range) {
                light.m[0][0] = distance * world_light_colours.m[0][0] / range + (range - distance) * point->light_r * 7 / range;
                light.m[1][0] = distance * world_light_colours.m[1][0] / range + (range - distance) * point->light_g * 7 / range;
                light.m[2][0] = distance * world_light_colours.m[2][0] / range + (range - distance) * point->light_b * 7 / range;
                SetColorMatrix(&light);
                found = 1;
                red = (distance * sky_colour_top.r + (range - distance) * point->top_r) / range;
                if (red > 255) {
                    red = 255;
                }
                sky->r0 = sky->r1 = red;
                green = (distance * sky_colour_top.g + (range - distance) * point->top_g) / range;
                if (green > 255) {
                    green = 255;
                }
                sky->g0 = sky->g1 = green;
                blue = (distance * sky_colour_top.b + (range - distance) * point->top_b) / range;
                if (blue > 255) {
                    blue = 255;
                }
                sky->b0 = sky->b1 = blue;
                red = (distance * sky_colour_bottom.r + (range - distance) * point->bottom_r) / range;
                if (red > 255) {
                    red = 255;
                }
                sky->r2 = sky->r3 = red;
                green = (distance * sky_colour_bottom.g + (range - distance) * point->bottom_g) / range;
                if (green > 255) {
                    green = 255;
                }
                sky->g2 = sky->g3 = green;
                blue = (distance * sky_colour_bottom.b + (range - distance) * point->bottom_b) / range;
                if (blue > 255) {
                    blue = 255;
                }
                sky->b2 = sky->b3 = blue;
            }
        }
    }
    if (!found) {
        SetColorMatrix(&world_light_colours);
        ResetWorldSky();
    }
    SetDrawMode(&sky_colour_draw_modes[buffer], 0, found ? !inside : 0, 0, NULL);
}

/*
 * @routine world 800AF96C GetSelectedPointDistance
 * WHAT IT DOES: Gives the distance from a place to the chosen special place.
 * HOW: Calls GetWorldDistance with the two places.
 * Entry: the place. Exit: the distance; 0 when none is chosen.
 */
s32 GetSelectedPointDistance(VECTOR *place)
{
    s32 distance;

    if (!world_point_chosen) {
        distance = 0;
    } else {
        distance = GetWorldDistance(place, &world_point_chosen->pos);
    }
    return distance;
}

/*
 * @routine world 800AF9A0 GetSelectedPointAngle
 * WHAT IT DOES: Gives the angle from a place to the chosen special place.
 * HOW: Calls GetAngleToWorldPoint with the two places.
 * Entry: the place. Exit: the angle; 0 when none is chosen.
 */
s32 GetSelectedPointAngle(VECTOR *place)
{
    return world_point_chosen ? GetAngleToWorldPoint(place, &world_point_chosen->pos) : 0;
}
