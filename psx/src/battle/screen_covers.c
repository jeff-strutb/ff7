/* What covers the whole picture of a battle: the fade to black, the bands that open it, a colour over everything. */
#include "battle_effects.h"

#define BLEND(kind) (((kind) & 3) << 5)
#define ADDS 1                          /* how a cover mixes with the picture under it */
#define TAKES_AWAY 2

/* The light of a band's upper and lower edge. */
typedef struct {
    u8 top, bottom;                     /* 0x0 */
} BandShade;

extern BandShade bandShadeDarkAbove;
extern BandShade bandShadeDark;
extern BandShade bandShadeDarkBelow;
extern u8 screenFlashOn;
extern s16 screenFadeBlue;
extern s16 screenFadeGreen;
extern s16 screenFadeRed;

void DrawScreenBands(s16 task);
void *DrawScreenBand(s16 x, s16 y, s16 width, s16 height, BandShade *shade);
void *CoverScreenWithBlack(u8 red, u8 green, u8 blue);
void *DrawScreenCover(u8 red, u8 green, u8 blue, s32 blend, u32 *order);

/*
 * @routine battle 800C494C FadeToBlackTask
 * WHAT IT DOES: Drawing task: takes the light out of the picture in 15 steps and then switches the screen off.
 * HOW: The colour that is taken away grows by 16 each picture, up to 255. From the picture with all of it on the screen is
 *      masked, and the task goes on.
 * Entry: nothing. Exit: nothing.
 */
void FadeToBlackTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        drawTasks[currentDrawTask].frame = 1;
        drawTasks[currentDrawTask].framesLeft = 15;
        drawTasks[currentDrawTask].valueA = 16;
        screenFlashOn = 1;
        screenFadeBlue = screenFadeGreen = screenFadeRed = 0;
        battle_packet_pointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
        screenFadeRed += drawTasks[currentDrawTask].valueA;
        screenFadeGreen = screenFadeBlue = screenFadeRed;
        drawTasks[currentDrawTask].framesLeft--;
        break;
    case 1:
        if (drawTasks[currentDrawTask].framesLeft == 0) {
            drawTasks[currentDrawTask].frame = 2;
            screenFadeBlue = screenFadeGreen = screenFadeRed = 255;
            battle_packet_pointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
            SetDispMask(0);
        } else {
            battle_packet_pointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
            screenFadeRed += drawTasks[currentDrawTask].valueA;
            screenFadeGreen = screenFadeBlue = screenFadeRed;
            drawTasks[currentDrawTask].framesLeft--;
        }
        break;
    case 2:
        battle_packet_pointer = CoverScreenWithBlack(screenFadeRed, screenFadeGreen, screenFadeBlue);
        SetDispMask(0);
        break;
    }
}

/*
 * @routine battle 800C4B60 DrawScreenBands
 * WHAT IT DOES: Draws the bands that open the picture, and moves them on by one picture.
 * HOW: Two bands go up and two go down, 4 lines each time. The inner one of each pair is shaded.
 * Entry: the drawing task: valueA is the lower pair's place, eventNumber the upper pair's. Exit: nothing.
 */
void DrawScreenBands(s16 task)
{
    if (drawTasks[task].framesLeft == 0) {
        drawTasks[task].state = -1;
    } else {
        battle_packet_pointer = DrawScreenBand(0, drawTasks[task].eventNumber, 320, 47, &bandShadeDark);
        battle_packet_pointer = DrawScreenBand(0, drawTasks[task].eventNumber + 47, 320, 32, &bandShadeDarkAbove);
        battle_packet_pointer = DrawScreenBand(0, drawTasks[task].valueA, 320, 32, &bandShadeDarkBelow);
        battle_packet_pointer = DrawScreenBand(0, drawTasks[task].valueA + 32, 320, 47, &bandShadeDark);
        drawTasks[task].valueA += 4;
        drawTasks[task].eventNumber -= 4;
        drawTasks[task].framesLeft--;
    }
}

/*
 * @routine battle 800C4D10 CloseScreenBandsTask
 * WHAT IT DOES: Drawing task: opens the picture of a battle between two pairs of bands, in 21 pictures.
 * HOW: The first picture puts the bands together in the middle and is already one of them.
 * Entry: nothing. Exit: nothing.
 */
void CloseScreenBandsTask(void)
{
    switch (drawTasks[currentDrawTask].frame) {
    case 0:
        drawTasks[currentDrawTask].framesLeft = 21;
        drawTasks[currentDrawTask].frame++;
        drawTasks[currentDrawTask].valueA = 87;
        drawTasks[currentDrawTask].eventNumber = 8;
        DrawScreenBands(currentDrawTask);
        break;
    case 1:
        DrawScreenBands(currentDrawTask);
        break;
    }
}

/*
 * @routine battle 800C4DC8 DrawScreenBand
 * WHAT IT DOES: Draws one band over the width of the picture that takes light away.
 * HOW: The two edges have a light each. The two packets that set the way of mixing lie 12 packets apart, and the polygon 72
 *      packets behind the first: sizes in bytes are added to a typed pointer.
 * Entry: the place, width and height, the light of the edges. Exit: the end of the packets.
 */
void *DrawScreenBand(s16 x, s16 y, s16 width, s16 height, BandShade *shade)
{
    DR_MODE *mode = battle_packet_pointer;
    DR_MODE *after = mode + sizeof(DR_MODE);
    POLY_G4 *poly;

    SetDrawMode(mode, 1, 0, BLEND(TAKES_AWAY), NULL);
    SetDrawMode(after, 1, 0, BLEND(ADDS), NULL);
    poly = (POLY_G4 *)(mode + sizeof(POLY_G4) * 2);
    SetPolyG4(poly);
    SetSemiTrans(poly, 1);
    poly->r0 = shade->top;
    poly->g0 = shade->top;
    poly->b0 = shade->top;
    poly->r1 = shade->top;
    poly->g1 = shade->top;
    poly->b1 = shade->top;
    poly->r2 = shade->bottom;
    poly->g2 = shade->bottom;
    poly->b2 = shade->bottom;
    poly->r3 = shade->bottom;
    poly->g3 = shade->bottom;
    poly->b3 = shade->bottom;
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x + width;
    poly->y1 = y;
    poly->x2 = x;
    poly->y2 = y + height;
    poly->x3 = x + width;
    poly->y3 = y + height;
    addPrim(&battle_frame->layers[31], after);
    addPrim(&battle_frame->layers[31], poly);
    addPrim(&battle_frame->layers[31], mode);
    poly++;
    return poly;
}

/*
 * @routine battle 800C4FC8 AddScreenColour
 * WHAT IT DOES: Adds a colour to the whole picture.
 * HOW: Through DrawScreenCover, in the layer behind the marks.
 * Entry: the colour. Exit: the end of the packets.
 */
void *AddScreenColour(u8 red, u8 green, u8 blue)
{
    return DrawScreenCover(red, green, blue, ADDS, &battle_frame->layers[5]);
}

/*
 * @routine battle 800C5004 CoverScreenWithBlack
 * WHAT IT DOES: Takes a colour away from the whole picture.
 * HOW: Through DrawScreenCover, in the last layer.
 * Entry: the colour. Exit: the end of the packets.
 */
void *CoverScreenWithBlack(u8 red, u8 green, u8 blue)
{
    return DrawScreenCover(red, green, blue, TAKES_AWAY, &battle_frame->layers[31]);
}

/*
 * @routine battle 800C5040 DrawScreenCover
 * WHAT IT DOES: Covers the picture above the menu with one colour.
 * HOW: A half clear rectangle, and the packet that sets its way of mixing. The rectangle lies 24 packets behind that
 *      packet: its size in bytes is added to a typed pointer.
 * Entry: the colour, the way of mixing, the layer. Exit: the end of the packets.
 */
void *DrawScreenCover(u8 red, u8 green, u8 blue, s32 blend, u32 *order)
{
    DR_MODE *mode = battle_packet_pointer;
    POLY_F4 *poly = (POLY_F4 *)(mode + sizeof(POLY_F4));

    SetDrawMode(mode, 1, 0, BLEND(blend), NULL);
    SetPolyF4(poly);
    SetSemiTrans(poly, 1);
    poly->r0 = red;
    poly->g0 = green;
    poly->b0 = blue;
    poly->x0 = 0;
    poly->y0 = 8;
    poly->x1 = 320;
    poly->y1 = 8;
    poly->x2 = 0;
    poly->y2 = 166;
    poly->x3 = 320;
    poly->y3 = 166;
    addPrim(order, poly);
    addPrim(order, mode);
    return poly + 1;
}
