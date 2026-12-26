/* The eyes and the mouth of a model. */
#include "ff7.h"
#include "model_polygons.h"

extern ModelPictures *model_pictures;
extern u8 model_eye_pictures[][7];                              /* for each palette of models: the pictures of its eyes */
extern u8 model_mouth_pictures[][3];                              /* and of its mouth */

void LoadImage(RECT *rect, void *data);             /* LoadImage */

/*
 * @routine field 800B1C7C ModelFaceSet
 * WHAT IT DOES: Effect 0: gives a model other eyes and another mouth.
 * HOW: The tables name the pictures of each model's looks. They are sent to the model's own place in video memory:
 *      the two eyes side by side, four models to a row, the mouths below them, eight to a row. Models from 33 on
 *      have no place.
 * Entry: the model, four bytes: the look of the first eye, of the second, of the mouth, the model's number. Exit: 1.
 */
s32 ModelFaceSet(Model *model, u8 *how)
{
    RECT rect;
    u8 *picture;
    s32 number, look;

    number = how[3];
    if (number < 33) {
        look = how[0];
        picture = (u8 *)model_pictures + model_pictures->pictures_at + model_eye_pictures[model->palette][look] * 512;
        rect.x = number % 4 * 16 + 768;
        rect.y = number / 4 * 32 + 256;
        rect.w = 8;
        rect.h = 32;
        LoadImage(&rect, picture);
        look = how[1];
        picture = (u8 *)model_pictures + model_pictures->pictures_at + model_eye_pictures[model->palette][look] * 512;
        rect.x = number % 4 * 16 + 776;
        rect.y = number / 4 * 32 + 256;
        rect.w = 8;
        rect.h = 32;
        LoadImage(&rect, picture);
        look = how[2];
        picture = (u8 *)model_pictures + model_pictures->pictures_at + model_mouth_pictures[model->palette][look] * 512;
        rect.x = number % 8 * 8 + 768;
        rect.y = number / 8 * 32 + 416;
        rect.w = 8;
        rect.h = 32;
        LoadImage(&rect, picture);
    }
    return 1;
}
