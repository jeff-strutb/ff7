/* The models of the motorcycle chase, from the model file to the table the game uses. */
#include "ff7.h"
#include "highway.h"

/*
 * @routine highway 800A3F98 OpenChaseModels
 * WHAT IT DOES: makes ready to take the models from the model file.
 * HOW: nothing is given out yet; keeps where the file's three parts begin.
 * Entry: the file is in memory. Exit: the counts and pointers of this file's routines.
 */
void OpenChaseModels(void)
{
    plain_meshes_used = 0;
    textured_meshes_used = 0;
    chase_models_used = 0;
    open_plain_meshes = model_file_plain;
    open_textured_meshes = model_file_textured;
    open_model_entries = model_file_entries;
}

/*
 * @routine highway 800A3FE8 MakeChaseModel
 * WHAT IT DOES: sets up a model from its entry in the model file.
 * HOW: takes the next free model and as many polygons of both kinds as the entry says; the polygons lie in the file
 *      in the order of the models.
 * Entry: number = the model's number. Exit: the model.
 */
Model *MakeChaseModel(s32 number)
{
    Model *model;
    s32 g3Count;
    s32 ft3Count;

    model = TakeChaseModel();
    g3Count = open_model_entries[number].g3Count;
    ft3Count = open_model_entries[number].ft3Count;
    model->x1 = open_model_entries[number].x1;
    model->x2 = open_model_entries[number].x2;
    model->z1 = open_model_entries[number].z1;
    model->z2 = open_model_entries[number].z2;
    model->clearedFirst = 0;
    model->g3Count = g3Count;
    model->ft3Count = ft3Count;
    model->clearedSecond = 0;
    model->polygonCount = g3Count + ft3Count;
    model->g3Meshes = TakeChasePlainMeshes(g3Count);
    model->ft3Meshes = TakeChaseTexturedMeshes(ft3Count);
    model->size = open_model_entries[number].size;
    return model;
}

/*
 * @routine highway 800A40B0 TakeChaseModel
 * WHAT IT DOES: takes the next free model.
 * HOW: counts them.
 * Entry: nothing. Exit: the model.
 */
Model *TakeChaseModel(void)
{
    return &chase_model_room[chase_models_used++];
}

/*
 * @routine highway 800A40DC TakeChasePlainMeshes
 * WHAT IT DOES: takes the next polygons without texture from the model file.
 * HOW: 36 bytes for each one.
 * Entry: count = how many. Exit: the first one.
 */
u8 *TakeChasePlainMeshes(s32 count)
{
    s32 first;

    first = plain_meshes_used;
    plain_meshes_used = count + first;
    return open_plain_meshes + first * 36;
}

/*
 * @routine highway 800A4110 TakeChaseTexturedMeshes
 * WHAT IT DOES: takes the next polygons with texture from the model file.
 * HOW: 40 bytes for each one.
 * Entry: count = how many. Exit: the first one.
 */
u8 *TakeChaseTexturedMeshes(s32 count)
{
    s32 first;

    first = textured_meshes_used;
    textured_meshes_used = count + first;
    return open_textured_meshes + first * 40;
}
