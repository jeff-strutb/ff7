/* Drawing the entities of the world map: the shadow, the model's settings and its colour. */
#include "map_records.h"

typedef struct { s16 r, g, b, pad; } TintColor;

#define SET_DIAGONAL(p, d) \
    (p)->m[0][0] = (p)->m[1][1] = (p)->m[2][2] = (d), \
    (p)->m[0][1] = (p)->m[0][2] = (p)->m[1][0] = (p)->m[1][2] = (p)->m[2][0] = (p)->m[2][1] = \
    (p)->t[0] = (p)->t[1] = (p)->t[2] = 0

extern TintColor model_tints[];
extern ModelOrdering world_model_ordering;

s32 GetWorldViewRoll(void);
void PlaceWorldModelInView(WorldModelSlot *model, SVECTOR *place, MATRIX *root, s32 is_player);
void SetUsualWorldLight(void);
void DrawWorldGroundQuad(s16 width, s16 depth, s16 height, s16 angle, POLY_FT4 *poly, s32 flat);
WorldModelSlot *GetWorldModel(s16 number);
void ModelDraw(WorldModelSlot *model);
void ModelPose(WorldModelSlot *model, MATRIX *root, s32 animation, s32 frame);
void ModelTint(WorldModelSlot *model, u8 *tint);
void ModelCutAtPlane(WorldModelSlot *model, u8 *how);
void ModelLight(WorldModelSlot *model, u8 *how);

/*
 * @routine world 800B5C7C DrawWorldEntityShadow
 * WHAT IT DOES: Draws the shadow of an entity on the ground.
 * HOW: The higher the entity is above the place of its shadow, the darker the polygon's colour and the smaller
 *      its size. Models 4, 19, 41 and 42 have half as much again, model 3 twice the width and six times the
 *      length, model 11 six and twelve times. It is turned the way the entity looks.
 * Entry: the entity. Exit: nothing.
 */
void DrawWorldEntityShadow(WorldEntity *entity)
{
    POLY_FT4 *shadow;
    s16 width;
    s16 length;
    s32 size;

    size = 32 - ((entity->pos.vy - entity->shadowHeight) >> 8);
    if (size < 0) {
        size = 0;
    }
    shadow = &entity->shadow[GetWorldBufferIndex()];
    shadow->r0 = shadow->g0 = shadow->b0 = size;
    size = 100 - ((entity->pos.vy - entity->shadowHeight) >> 6);
    switch (entity->modelId) {
    case 4:
    case 19:
    case 41:
    case 42:
        length = size * 3 >> 1;
        width = length;
        break;
    case 3:
        width = size * 2;
        length = size * 3 * 2;
        break;
    case 11:
        width = size * 3 * 2;
        length = size * 3 * 4;
        break;
    default:
        width = size;
        length = size;
    }
    DrawWorldGroundQuad(width, length, entity->shadowHeight, entity->facing + 0x800 + entity->turnOffset + GetWorldViewRoll() * 4, shadow, 0);
}

/*
 * @routine world 800B5DD8 RestoreWorldModel
 * WHAT IT DOES: Has all parts of a model drawn again.
 * HOW: Sets the first byte of each part to 1.
 * Entry: the model. Exit: nothing.
 */
void RestoreWorldModel(WorldModelSlot *model)
{
    ModelPart *part;
    s32 i;

    part = (ModelPart *)(model->data + model->partsAt);
    if (part) {
        for (i = 0; i < model->parts; i++) {
            part->on = 1;
            part++;
        }
    }
}

/*
 * @routine world 800B5E28 PrepareWorldModel
 * WHAT IT DOES: Sets place, angles, light and animation of a model, and draws it.
 * HOW: An entity on ground 1, 3 to 7, 17, 18, 25 or 26 is cut off at the ground, drawing kind 12, but not under
 *      water and not models 3 and 25; model 29 always is. For such kinds the pose is worked out without the place,
 *      which then goes into the first matrix, and two calls of ModelCutAtPlane cut the model at the height of the
 *      ground. Models 17, 18, 26, 27, 28 and 30 get a light that fades with their distance.
 * Entry: the model, its entity or NULL, the animation, its frame, the place. Exit: nothing.
 */
void PrepareWorldModel(WorldModelSlot *model, WorldEntity *entity, s16 animation, s16 frame, SVECTOR *place)
{
    MATRIX root;
    MATRIX still;
    u8 *fast = FAST_RAM;
    u8 *how;
    s32 *to;
    s32 terrain;
    s32 light;
    u8 kind;

    kind = entity ? entity->modelId : -1;
    PlaceWorldModelInView(model, place, &root, kind == GetPlayerEntityModel());
    terrain = entity ? entity->groundInfo & 0x1F : 0;
    model->drawKind = -1;
    if ((0x60400FA >> terrain & 1 && GetWorldMapKind() != 2 && kind != 3 && kind != 25) || kind == 29) {
        model->drawKind = 12;
    }
    if (entity && entity->drawKind == 12 && model->drawKind <= 0) {
        RestoreWorldModel(model);
    }
    if (entity) {
        entity->drawKind = model->drawKind;
    }
    if (model->drawKind > 0 && (model->drawKind == 4 || model->drawKind == 8 || model->drawKind == 9 || model->drawKind == 11 || model->drawKind == 12)) {
        SET_DIAGONAL(&still, 0x1000);
        FAST_WORD = 3;
        ModelPose(model, &still, animation, frame);
        to = (s32 *)model->matrices;
        to[0] = ((s32 *)&root)[0];
        to[1] = ((s32 *)&root)[1];
        to[2] = ((s32 *)&root)[2];
        to[3] = ((s32 *)&root)[3];
        to[4] = ((s32 *)&root)[4];
        to[5] = ((s32 *)&root)[5];
        to[6] = ((s32 *)&root)[6];
        to[7] = ((s32 *)&root)[7];
    } else {
        FAST_WORD = 3;
        ModelPose(model, &root, animation, frame);
    }
    if (entity && model->drawKind == 12) {
        fast[0] = 0;
        fast[1] = 0;
        fast[2] = 0;
        fast[3] = 0;
        fast[4] = 1;
        fast[5] = 0;
        fast[6] = 0;
        fast[7] = 0;
        fast[8] = -((entity->pos.vy - entity->groundHeight + entity->lift) >> 2);
        fast[9] = -((entity->pos.vy - entity->groundHeight + entity->lift) >> 2) >> 8;
        ModelCutAtPlane(model, fast);
        fast[0] = 1;
        fast[1] = 0;
        fast[2] = 0;
        fast[3] = 0;
        fast[4] = 0;
        fast[5] = 0;
        fast[6] = 0;
        fast[7] = 0;
        fast[8] = 0;
        fast[9] = 0;
        ModelCutAtPlane(model, fast);
    }
    if (kind == 17 || kind == 18 || kind == 26 || kind == 27 || kind == 28 || kind == 30) {
        light = 255 - ((root.t[2] - 4000) >> 3);
        if (light < 0) {
            light = 0;
        } else if (light > 255) {
            light = 255;
        }
        how = fast;
        how[0] = 32;
        how[1] = 32;
        how[2] = 48;
        how[3] = light;
        how[4] = light;
        how[5] = light;
        how[6] = 0;
        how[7] = 0;
        how[8] = 0;
        how[9] = 0;
        how[10] = 0;
        how[11] = 0;
        how[12] = 0;
        how[13] = 0;
        how[14] = 0;
        how[15] = 240;
        how[16] = 0;
        how[17] = 0;
        how[18] = 0;
        how[19] = 0;
        how[20] = 0;
        how[21] = 0;
        how[22] = 0;
        how[23] = 0;
        how[24] = 0;
        how[25] = 0;
        how[26] = 0;
        how[27] = 0;
        how[28] = 0;
        how[29] = 0;
        ModelLight(model, how);
        SetUsualWorldLight();
    }
    ModelDraw(model);
}

/*
 * @routine world 800B624C SetWorldModelColour
 * WHAT IT DOES: Sets the colour a model is drawn with.
 * HOW: Hands a colour of the table to ModelTint twice, once for each picture buffer. The table's numbers are
 *      written byte by byte.
 * Entry: the model's number, the number of the colour. Exit: nothing.
 */
void SetWorldModelColour(s16 number, s16 color)
{
    WorldModelSlot *model;
    TintColor *row;
    u8 *tint;
    s32 i;

    model = GetWorldModel(number);
    if (model) {
        tint = FAST_RAM;
        model->drawKind = 2;
        for (i = 0; i < 2; i++) {
            row = model_tints + color;
            tint[0] = row->r;
            tint[1] = row->r >> 8;
            tint[2] = row->g;
            tint[3] = row->g >> 8;
            tint[4] = row->b;
            tint[5] = row->b >> 8;
            tint[6] = 1;
            ModelTint(model, tint);
            world_model_ordering.buffer = !world_model_ordering.buffer;
        }
    }
}
