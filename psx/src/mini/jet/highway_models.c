/* The same code as mini/highway/models.c, with the addresses of jet (tools/clone.py). */
#include "ff7.h"
typedef struct {
    s16 g3Count;                /* 00 */
    s16 ft3Count;               /* 02 */
    s16 x1;
    s16 pad06;
    s16 z1;
    s16 pad0A;
    s16 x2;
    s16 pad0E;
    s16 z2;
    s16 pad12;
    s16 size;                   /* 14 */
    s16 pad16;
} ModelEntry;
extern ModelEntry *model_file_entries;
extern u8 *coaster_land_triangles;
extern u8 *model_file_textured;
extern ModelEntry *coaster_model_table;
extern s32 coaster_triangle_count;
extern s32 coaster_model_count;
extern u8 *coaster_model_triangles;
extern s32 coaster_quad_count;
extern u8 *coaster_model_quads;
extern void SetUpCoasterModels(void);

/*
 * @routine jet 800A7AF8 SetUpCoasterModels
 * WHAT IT DOES: makes ready to take the models from the model file.
 * HOW: nothing is given out yet; keeps where the file's three parts begin.
 * Entry: the file is in memory. Exit: the counts and pointers of the routines that make a model.
 */
void SetUpCoasterModels(void)
{
    coaster_triangle_count = 0;
    coaster_quad_count = 0;
    coaster_model_count = 0;
    coaster_model_triangles = coaster_land_triangles;
    coaster_model_quads = model_file_textured;
    coaster_model_table = model_file_entries;
}
