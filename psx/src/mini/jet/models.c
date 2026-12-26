/* The coaster's models, made from the table of the loaded file. */
#include "ff7.h"
#include "coaster.h"

/*
 * @routine jet 800A7B48 CreateCoasterModel
 * WHAT IT DOES: Makes a model from its line in the loaded table.
 * HOW: The triangles of all models lie behind one another, and so do the polygons with four corners. A model takes as
 *      many of both as its line says.
 * Entry: the number of the model; they are asked for in order. Exit: the model.
 */
Model *CreateCoasterModel(s32 number)
{
    Model *model;
    s32 triangleCount;
    s32 quadCount;

    model = TakeCoasterModelHeader();
    triangleCount = coaster_model_table[number].triangleCount;
    quadCount = coaster_model_table[number].quadCount;
    model->x1 = coaster_model_table[number].x1;
    model->x2 = coaster_model_table[number].x2;
    model->z1 = coaster_model_table[number].z1;
    model->z2 = coaster_model_table[number].z2;
    model->clearedFirst = 0;
    model->triangleCount = triangleCount;
    model->quadCount = quadCount;
    model->clearedSecond = 0;
    model->polygonCount = triangleCount + quadCount;
    model->triangles = TakeCoasterTriangles(triangleCount);
    model->quads = TakeCoasterQuads(quadCount);
    return model;
}

/*
 * @routine jet 800A7BF4 TakeCoasterModelHeader
 * WHAT IT DOES: Gives the next unused model of the table.
 * HOW: Counts coaster_model_count up.
 * Entry: nothing. Exit: the model.
 */
Model *TakeCoasterModelHeader(void)
{
    return &coaster_models[coaster_model_count++];
}

/*
 * @routine jet 800A7C20 TakeCoasterTriangles
 * WHAT IT DOES: Gives a model its triangles of the loaded file.
 * HOW: Counts coaster_triangle_count up by as many.
 * Entry: how many. Exit: the first of them.
 */
Triangle *TakeCoasterTriangles(s32 count)
{
    s32 first;

    first = coaster_triangle_count;
    coaster_triangle_count += count;
    return coaster_model_triangles + first;
}

/*
 * @routine jet 800A7C54 TakeCoasterQuads
 * WHAT IT DOES: Gives a model its polygons with four corners of the loaded file.
 * HOW: Counts coaster_quad_count up by as many.
 * Entry: how many. Exit: the first of them.
 */
Quad *TakeCoasterQuads(s32 count)
{
    s32 first;

    first = coaster_quad_count;
    coaster_quad_count += count;
    return coaster_model_quads + first;
}
