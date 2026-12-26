#include "game.h"

/* WHAT IT DOES: Writes one line that gives a name to the offset of a field.
 * HOW: Name and number are put into a line in the form that a header file has.
 * Entry: the name, the number, and the room for the line.
 * Exit: the line is written. */
/* @implements 0x006A8020 ff7 WriteOffsetDefine */
void WriteOffsetDefine(char *name, int number, int line)
{
    sprintf(line, (int)"#define %s %d \n", (int)name, number);
}

/* WHAT IT DOES: Writes one line that gives a name to the offset of a field.
 * HOW: Name and number are put into a line in the form that a header file has.
 * Entry: the name, the number, and the room for the line.
 * Exit: the line is written. */
/* @implements 0x006A803E ff7 WriteSizeDefine */
void WriteSizeDefine(char *name, int number, int line)
{
    sprintf(line, (int)"#define %s %d \n", (int)name, number);
}

/* WHAT IT DOES: Writes the header file with the offsets of all fields that the hand-written
 *      assembly routines of the software renderer use. Nothing is known to call it; it was a
 *      tool for building the renderer.
 * HOW: An older file is removed first. One line after the other is made and written, in groups:
 *      the row length and the address of the locked screen, the bytes of a colour, the halves
 *      of a fixed point number, a matrix, the vertices, the raster record, the edges and steps
 *      of a triangle, and the drawing data with their tables. At the end come the sizes of the
 *      two kinds of vertex.
 * Entry: nothing.
 * Exit: the file is written when it could be opened. */
/* @implements 0x006A805C ff7 WriteRecordOffsetFile */
void WriteRecordOffsetFile(void)
{
    LogFile *offsetFile;
    void *theFileName;
    int textLine[50];

    theFileName = (void *)"c:/lib/h/graphics/sw/offset.hpp";
    _unlink((int)theFileName);
    offsetFile = OpenLogFile(theFileName);
    if (offsetFile) {
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("APPLICATION_GRAPHICS_PITCH_OFFSET", 0x7a4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("APPLICATION_GRAPHICS_PIXEL_ADDRESS_OFFSET", 0x7a8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("BYTE_RGBA_COLOR_RED_OFFSET", 2, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("BYTE_RGBA_COLOR_GREEN_OFFSET", 1, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("BYTE_RGBA_COLOR_BLUE_OFFSET", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("BYTE_RGBA_COLOR_ALPHA_OFFSET", 3, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("FP_32_DECIMAL_OFFSET", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("FP_32_INTEGER_OFFSET", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("MATRIX_11", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_12", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_13", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_14", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_21", 16, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_22", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_23", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_24", 28, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_31", 32, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_32", 36, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_33", 40, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_34", 44, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_41", 48, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_42", 52, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_43", 56, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("MATRIX_44", 60, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("GRADIENT_DELTA_X_21", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DELTA_X_31", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DELTA_Y_21", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DELTA_Y_31", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_X_GRADIENT_FACTOR", 16, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_Y_GRADIENT_FACTOR", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_UNUSED_1", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_UNUSED_2", 28, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DZ_DX", 32, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DI_DX", 36, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DR_DX", 40, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DG_DX", 44, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DB_DX", 48, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DU_DX", 52, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DV_DX", 56, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DW_DX", 60, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DZ_DY", 64, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DI_DY", 68, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DR_DY", 72, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DG_DY", 76, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DB_DY", 80, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DU_DY", 84, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DV_DY", 88, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("GRADIENT_DW_DY", 92, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_PIXEL_TOTAL_OFFSET", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_PITCH_OFFSET", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_SCREEN_START", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_Y_START", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_HEIGHT", 16, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_COLOR", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_X_DECIMAL", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_X_INTEGER", 28, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_X_DECIMAL_INTERPOLATION_INCREMENT", 32, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_X_INTEGER_INTERPOLATION_INCREMENT", 36, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_RIGHT_X_DECIMAL", 40, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_RIGHT_X_INTEGER", 44, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_RIGHT_X_DECIMAL_INTERPOLATION_INCREMENT", 48, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_RIGHT_X_INTEGER_INTERPOLATION_INCREMENT", 52, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_SCREEN_START_LINE_ADDRESS_OFFSET", 56, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_Z_PITCH", 60, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_Z_START", 64, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_EDGE_Z_DECIMAL", 68, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_EDGE_Z_INTEGER", 72, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_EDGE_Z_DECIMAL_INTERPOLATION_INCREMENT", 76, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_EDGE_Z_INTEGER_INTERPOLATION_INCREMENT", 80, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_Z_DECIMAL", 84, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_Z_INTEGER", 88, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DZ_DX_DECIMAL", 92, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DZ_DX_INTEGER", 96, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_Z_LINE_START", 100, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_PIXEL_WIDTH", 104, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_R_DECIMAL", 140, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_R_INTEGER", 144, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DR_DX_DECIMAL", 148, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DR_DX_INTEGER", 152, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_G_DECIMAL", 156, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_G_INTEGER", 160, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DG_DX_DECIMAL", 164, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DG_DX_INTEGER", 168, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_B_DECIMAL", 172, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_B_INTEGER", 176, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DB_DX_DECIMAL", 180, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DB_DX_INTEGER", 184, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_R_DECIMAL", 188, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_R_INTEGER", 192, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_R_DECIMAL_INTERPOLATION_INCREMENT", 196, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_R_INTEGER_INTERPOLATION_INCREMENT", 200, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_G_DECIMAL", 204, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_G_INTEGER", 208, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_G_DECIMAL_INTERPOLATION_INCREMENT", 212, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_G_INTEGER_INTERPOLATION_INCREMENT", 216, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_B_DECIMAL", 220, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_B_INTEGER", 224, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_B_DECIMAL_INTERPOLATION_INCREMENT", 228, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_B_INTEGER_INTERPOLATION_INCREMENT", 232, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_U_DECIMAL", 108, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_U_INTEGER", 112, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DU_DX_DECIMAL", 116, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DU_DX_INTEGER", 120, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_V_DECIMAL", 124, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_V_INTEGER", 128, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DV_DX_DECIMAL", 132, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DV_DX_INTEGER", 136, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_U_DECIMAL", 236, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_U_INTEGER", 240, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_U_DECIMAL_INTERPOLATION_INCREMENT", 244, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_U_INTEGER_INTERPOLATION_INCREMENT", 248, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_V_DECIMAL", 252, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_V_INTEGER", 256, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_V_DECIMAL_INTERPOLATION_INCREMENT", 260, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LEFT_V_INTEGER_INTERPOLATION_INCREMENT", 264, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_TEXTURE_BIT_WIDTH", 268, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TEXTURE_WIDTH_MASK", 272, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TEXTURE_HEIGHT_MASK", 276, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TEXTURE_ADDRESS", 280, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_LINE_TEXTURE_ADDRESS", 304, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DX_TABLE_ADDRESS_START", 308, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_DX_TABLE_ADDRESS", 312, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_PALETTE_ADDRESS", 284, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_SEMI_TRANSPARENT_PALETTE_ADDRESS", 288, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_RED_TABLE", 292, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_GREEN_TABLE", 296, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_BLUE_TABLE", 300, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_HALF_COLOR_TABLE", 316, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_SATURATION_TABLE", 320, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_CONSTANT_Z", 324, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_RGBA_COLOR", 332, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_PIXEL_TO_RGB_TABLE", 336, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_ALPHA_TABLE", 340, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_SAVE_ESP", 344, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_ESP", 348, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_ESP_STRUCTURE_OFFSET", 348, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_STACK_RED_TABLE", 360, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_STACK_GREEN_TABLE", 0x578, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_STACK_BLUE_TABLE", 0x988, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("VERTEX_X_OFFSET", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_Y_OFFSET", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_Z_OFFSET", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_W_OFFSET", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("SW_VERTEX_X_OFFSET", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_Y_OFFSET", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_Z_OFFSET", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_W_OFFSET", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_HW_OFFSET", 16, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_VIEW_X", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_VIEW_Y", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_VIEW_Z", 28, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_VISIBLE", 32, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_CLIP_OFFSET", 36, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_PIXEL_X_DECIMAL", 40, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_PIXEL_X_INTEGER", 44, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_PIXEL_Y_DECIMAL", 48, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_PIXEL_Y_INTEGER", 52, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_VERTEX_POINTER", 56, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_CONVERTED", 60, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_U_OFFSET", 64, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_V_OFFSET", 68, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_R_OFFSET", 72, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_G_OFFSET", 76, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_B_OFFSET", 80, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_VERTEX_COLOR_OFFSET", 84, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_OR_CLIP", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_AND_CLIP", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_MAXIMUM_VERTICES", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_SW_VERTEX_ARRAY", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_VIEW_PIXEL_X", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_VIEW_PIXEL_Y", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_VIEW_PIXEL_WIDTH", 28, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_VIEW_PIXEL_HEIGHT", 32, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_VIEW_PIXEL_RIGHT", 36, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_VIEW_PIXEL_BOTTOM", 40, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_WORLD_MATRIX", 44, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_SCREEN_MATRIX", 48, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_Z_OFFSET", 52, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_Z_RESOLUTION", 56, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_FLOAT_TEXTURE_WIDTH", 60, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("VERTEX_RENDER_DATA_FLOAT_TEXTURE_HEIGHT", 64, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_TYPE", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_PALETTE", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_COLOR_KEY", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_INITIALIZE_FUNCTION", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_SETUP_FUNCTION", 16, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_SETUP_FUNCTION_2", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_DRAW_FUNCTION", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_VISIBLE_VERTEX_CONVERSION_FUNCTION", 28, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_VERTEX_CONVERSION_FUNCTION", 32, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_CLIP_VERTEX_FUNCTION", 36, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_DRAW_LINE_FUNCTION", 40, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_DRAW_TRIANGLE_FUNCTION", 44, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_TYPE_DATA_DYNAMIC_POLYGON_DATA", 48, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("TRIANGLE_EDGE_TOP_INDEX", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_EDGE_BOTTOM_INDEX", 4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_EDGE_DELTA_X", 8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_EDGE_POSITIVE_DELTA_Y", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_EDGE_HEIGHT", 16, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_EDGE_FLOAT_X_INCREMENT", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("TRIANGLE_EDGE_X_INCREMENT", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("SW_TRIANGLE_SCREEN_COORDINATES", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_TRIANGLE_TOTAL_LEFT_EDGES", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_TRIANGLE_TOTAL_RIGHT_EDGES", 16, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_TRIANGLE_LEFT_EDGES", 20, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_TRIANGLE_RIGHT_EDGES", 92, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_TRIANGLE_MAXIMUM_SCAN_WIDTH", 164, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_TRIANGLE_COLOR_KEY_16", 168, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteOffsetDefine("SW_DATA_LEFT_EDGE_VERTEX_TABLE", 0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_RIGHT_EDGE_VERTEX_TABLE", 12, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_MIDDLE_VERTEX_TABLE", 24, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_SW_TRIANGLE", 72, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_GRADIENT", 244, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_TRIANGLE_TYPE_DATA", 340, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_VERTEX_RENDER_DATA", 396, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_TRIANGLE_CLIP", 400, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_TRIANGLE_CLIP_Z", 0x1484, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_SCREEN_MATRIX", 0x2778, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_INT_TO_FLOAT", 0x27b8, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_ONE_OVER_FLOAT", 0x31bc, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_DX_TABLE", 0x3bc0, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_DIVIDE_BY_THREE", 0x45c4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_PIXEL_TO_RGB_TABLE", 0x48c4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteOffsetDefine("SW_DATA_ALPHA_TABLE", 0x448c4, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteSizeDefine("SW_VERTEX_SIZE", 96, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteSizeDefine("D3D_VERTEX_SIZE", 32, (int)textLine);
        WriteLogFile((int)textLine, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        WriteLogFile((int)offsetLineBreak, offsetFile);
        CloseLogFile(offsetFile);
    }
}

/* WHAT IT DOES: Was meant to check that the offsets known to the assembly routines fit the
 *      records. All its checks were left out by the compiler, so it does nothing.
 * HOW: Each check would have written a message to the log. Each empty if (0) is a test the
 *      compiler left out: no code of it is left, only a gap in the order the registers are
 *      used.
 * Entry: nothing.
 * Exit: nothing. */
/* @implements 0x006AAB64 ff7 CheckRecordOffsets */
void CheckRecordOffsets(void)
{
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
    if (0) {
        LogText(offsetErrorText);
    }
}
