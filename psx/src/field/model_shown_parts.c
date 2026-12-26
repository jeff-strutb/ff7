/* Showing and hiding single parts of a model. */
#include "ff7.h"
#include "gte.h"
#include "model_polygons.h"

/*
 * @routine field 800B6AE4 ModelShowParts
 * WHAT IT DOES: Effect 10: shows or hides single parts of a model.
 * HOW: Goes through the pairs of bytes in the effect's data. Pairs that name a part the model does not have are left
 *      out.
 * Entry: the model, the effect's bytes: how many pairs, then a part's number and 1 or 0 for each. Exit: 1.
 */
s32 ModelShowParts(Model *model, u8 *data)
{
    ModelPart *parts;
    s32 count = data[0];
    s32 i, part;

    if (count > 0) {
        parts = (ModelPart *)(model->data + model->parts_at);
        for (i = 0; i < count; i++) {
            part = data[i * 2 + 1];
            if (part < model->parts) {
                parts[part].on = data[i * 2 + 2];
            }
        }
    }
    return 1;
}
