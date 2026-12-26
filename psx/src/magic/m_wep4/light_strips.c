/* The strips of light that stand at Emerald Weapon in Aire Tam Storm. */
/* @build old late */
#include "aire_tam.h"
#include "gte.h"

#define NARROWEST 2
#define SHADED_QUAD_WORDS 8
#define CLEAR_SHADED_QUAD 0x3A          /* the code of a half clear four cornered face with a colour at each corner */

/*
 * @routine m_wep4 801B0D1C DrawAireTamGreenLight
 * WHAT IT DOES: Draws one green strip of light at the attacker.
 * HOW: Two upright shaded faces: one from the ground up to its height, brighter at the top, and one 500 units above it that fades to nothing. When
 *      its own time has come it gets narrower, faster and faster, down to 2 units, and moves along the row. It ends after frame 26. While the battle
 *      is paused it is drawn but does not change.
 * Entry: nothing; the running task is the strip: valueC is its width, valueD the frame from which it shrinks and stepD by how much, stepC how fast it
 *        moves. Exit: the packet pointer moves on.
 */
void DrawAireTamGreenLight(void)
{
    SVECTOR middleLeft;
    SVECTOR middleRight;
    SVECTOR groundLeft;
    SVECTOR groundRight;
    SVECTOR topLeft;
    SVECTOR topRight;
    s32 depth;
    MovingEffectTask *strip;
    POLY_G4 *quad;
    POLY_G4 *glow;
    s32 order;

    strip = &effect_tasks[current_effect_task];
    middleLeft.vx = groundLeft.vx = topLeft.vx = strip->place.vx - (strip->valueC >> 1);
    middleRight.vx = groundRight.vx = topRight.vx = strip->place.vx + (strip->valueC >> 1);
    middleLeft.vy = middleRight.vy = strip->place.vy;
    groundLeft.vy = groundRight.vy = 0;
    topLeft.vy = topRight.vy = strip->place.vy - 500;
    middleLeft.vz = middleRight.vz = groundLeft.vz = groundRight.vz = topLeft.vz = topRight.vz = strip->place.vz;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    quad = aire_tam_packet_pointer;
    glow = quad + 1;
    gte_ldv3(&middleLeft, &middleRight, &groundLeft);
    gte_rtpt();
    gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
    gte_stszotz(&depth);
    order = depth >> 2;
    if (order > 0) {
        gte_ldv3(&groundRight, &topLeft, &topRight);
        gte_rtpt();
        gte_stsxy3(&quad->x3, &glow->x0, &glow->x1);
        setColour0(quad, 0x70A060);
        setColour1(quad, 0x70A060);
        setColour2(quad, 0x305020);
        setColour3(quad, 0x305020);
        setColour0(glow, 0);
        setColour1(glow, 0);
        setColour2(glow, 0x70A060);
        setColour3(glow, 0x70A060);
        setlen(quad, SHADED_QUAD_WORDS);
        setcode(quad, CLEAR_SHADED_QUAD);
        *(u32 *)&glow->x2 = *(u32 *)&quad->x0;
        *(u32 *)&glow->x3 = *(u32 *)&quad->x1;
        addPrim(&battle_frame->depths[order], quad);
        setlen(glow, SHADED_QUAD_WORDS);
        setcode(glow, CLEAR_SHADED_QUAD);
        addPrim(&battle_frame->depths[order], glow);
        glow++;
    }
    aire_tam_packet_pointer = glow;
    if (strip->frame >= 26) {
        strip->state = -1;
    }
    if (!battle_paused) {
        if (strip->frame >= strip->valueD) {
            strip->valueC -= strip->stepD;
            strip->stepD += strip->stepD >> 5;
            if (strip->valueC < NARROWEST) {
                strip->valueC = NARROWEST;
            }
            strip->place.vx += strip->stepC;
            strip->stepC += strip->stepC >> 5;
        }
        strip->frame++;
    }
}

/*
 * @routine m_wep4 801B1044 DrawAireTamBlueLight
 * WHAT IT DOES: Draws one blue strip of light at the attacker.
 * HOW: Two upright shaded faces: one from the ground up to its height, brighter at the top, and one 500 units above it that fades to nothing. When
 *      its own time has come it gets narrower, faster and faster, down to 2 units. It ends after frame 26. While the battle is paused it is drawn but
 *      does not change.
 * Entry: nothing; the running task is the strip: valueC is its width, valueD the frame from which it shrinks and stepD by how much. Exit: the packet
 *        pointer moves on.
 */
void DrawAireTamBlueLight(void)
{
    SVECTOR middleLeft;
    SVECTOR middleRight;
    SVECTOR groundLeft;
    SVECTOR groundRight;
    SVECTOR topLeft;
    SVECTOR topRight;
    s32 depth;
    MovingEffectTask *strip;
    POLY_G4 *quad;
    POLY_G4 *glow;
    s32 order;

    strip = &effect_tasks[current_effect_task];
    middleLeft.vx = groundLeft.vx = topLeft.vx = strip->place.vx - (strip->valueC >> 1);
    middleRight.vx = groundRight.vx = topRight.vx = strip->place.vx + (strip->valueC >> 1);
    middleLeft.vy = middleRight.vy = strip->place.vy;
    groundLeft.vy = groundRight.vy = 0;
    topLeft.vy = topRight.vy = strip->place.vy - 500;
    middleLeft.vz = middleRight.vz = groundLeft.vz = groundRight.vz = topLeft.vz = topRight.vz = strip->place.vz;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    quad = aire_tam_packet_pointer;
    glow = quad + 1;
    gte_ldv3(&middleLeft, &middleRight, &groundLeft);
    gte_rtpt();
    gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
    gte_stszotz(&depth);
    order = depth >> 2;
    if (order > 0) {
        gte_ldv3(&groundRight, &topLeft, &topRight);
        gte_rtpt();
        gte_stsxy3(&quad->x3, &glow->x0, &glow->x1);
        setColour0(quad, 0xB07070);
        setColour1(quad, 0xB07070);
        setColour2(quad, 0x603030);
        setColour3(quad, 0x603030);
        setColour0(glow, 0);
        setColour1(glow, 0);
        setColour2(glow, 0xB07070);
        setColour3(glow, 0xB07070);
        setlen(quad, SHADED_QUAD_WORDS);
        setcode(quad, CLEAR_SHADED_QUAD);
        *(u32 *)&glow->x2 = *(u32 *)&quad->x0;
        *(u32 *)&glow->x3 = *(u32 *)&quad->x1;
        addPrim(&battle_frame->depths[order], quad);
        setlen(glow, SHADED_QUAD_WORDS);
        setcode(glow, CLEAR_SHADED_QUAD);
        addPrim(&battle_frame->depths[order], glow);
        glow++;
    }
    aire_tam_packet_pointer = glow;
    if (strip->frame >= 26) {
        strip->state = -1;
    }
    if (!battle_paused) {
        if (strip->frame >= strip->valueD) {
            strip->valueC -= strip->stepD;
            strip->stepD += strip->stepD >> 5;
            if (strip->valueC < NARROWEST) {
                strip->valueC = NARROWEST;
            }
        }
        strip->frame++;
    }
}

/*
 * @routine m_wep4 801B1348 DrawAireTamWhiteLight
 * WHAT IT DOES: Draws one white strip of light at the attacker.
 * HOW: Two upright shaded faces: one from the ground up to its height, brighter at the top, and one 400 units above it that fades to nothing. When
 *      its own time has come it gets narrower, faster and faster, down to 2 units. It ends after frame 30. While the battle is paused it is drawn but
 *      does not change.
 * Entry: nothing; the running task is the strip: valueC is its width, valueD the frame from which it shrinks and stepD by how much. Exit: the packet
 *        pointer moves on.
 */
void DrawAireTamWhiteLight(void)
{
    SVECTOR middleLeft;
    SVECTOR middleRight;
    SVECTOR groundLeft;
    SVECTOR groundRight;
    SVECTOR topLeft;
    SVECTOR topRight;
    s32 depth;
    MovingEffectTask *strip;
    POLY_G4 *quad;
    POLY_G4 *glow;
    s32 order;

    strip = &effect_tasks[current_effect_task];
    middleLeft.vx = groundLeft.vx = topLeft.vx = strip->place.vx - (strip->valueC >> 1);
    middleRight.vx = groundRight.vx = topRight.vx = strip->place.vx + (strip->valueC >> 1);
    middleLeft.vy = middleRight.vy = strip->place.vy;
    groundLeft.vy = groundRight.vy = 0;
    topLeft.vy = topRight.vy = strip->place.vy - 400;
    middleLeft.vz = middleRight.vz = groundLeft.vz = groundRight.vz = topLeft.vz = topRight.vz = strip->place.vz;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    quad = aire_tam_packet_pointer;
    glow = quad + 1;
    gte_ldv3(&middleLeft, &middleRight, &groundLeft);
    gte_rtpt();
    gte_stsxy3(&quad->x0, &quad->x1, &quad->x2);
    gte_stszotz(&depth);
    order = depth >> 2;
    if (order > 0) {
        gte_ldv3(&groundRight, &topLeft, &topRight);
        gte_rtpt();
        gte_stsxy3(&quad->x3, &glow->x0, &glow->x1);
        setColour0(quad, 0xB0B0B0);
        setColour1(quad, 0xB0B0B0);
        setColour2(quad, 0x707070);
        setColour3(quad, 0x707070);
        setColour0(glow, 0);
        setColour1(glow, 0);
        setColour2(glow, 0xB0B0B0);
        setColour3(glow, 0xB0B0B0);
        setlen(quad, SHADED_QUAD_WORDS);
        setcode(quad, CLEAR_SHADED_QUAD);
        *(u32 *)&glow->x2 = *(u32 *)&quad->x0;
        *(u32 *)&glow->x3 = *(u32 *)&quad->x1;
        addPrim(&battle_frame->depths[order], quad);
        setlen(glow, SHADED_QUAD_WORDS);
        setcode(glow, CLEAR_SHADED_QUAD);
        addPrim(&battle_frame->depths[order], glow);
        glow++;
    }
    aire_tam_packet_pointer = glow;
    if (strip->frame >= 30) {
        strip->state = -1;
    }
    if (!battle_paused) {
        if (strip->frame >= strip->valueD) {
            strip->valueC -= strip->stepD;
            strip->stepD += strip->stepD >> 4;
            if (strip->valueC < NARROWEST) {
                strip->valueC = NARROWEST;
            }
        }
        strip->frame++;
    }
}
