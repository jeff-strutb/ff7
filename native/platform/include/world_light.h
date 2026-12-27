/* world_light.h: the light of the world map, and its fog under water (gfx/world_light.cpp) */
#ifndef FF7_WORLD_LIGHT_H
#define FF7_WORLD_LIGHT_H
/* The light on a corner of the ground, 0xAARRGGBB with 128 for full. normal: x, y and z in the world, y down. */
int LightGroundCorner(const float *normal);

/* The ground under water. depth: how far the farthest corner of a triangle lies beyond the start of the fog.
 * down: how far the normals of its corners point down, -1 to 1. lit: gets their light, 0xAARRGGBB with 128
 * for full, dimmed as the fog has it. Answers the blue the fog adds to each corner, 8 bits a corner. */
int LightSeaTriangle(int depth, float down0, float down1, float down2, int *lit0, int *lit1, int *lit2);
/* Draws a list of such triangles, with what LightSeaTriangle answered in the second corner's highlight. */
void DrawSeaGround(DrawingList *list, GraphicsState *graphics);

/* The models that lie or swim under water. slot: the address of the model's record; depth: how far off it is. Called for
 * every model that is prepared: another one that gets the record has no such light. */
void KeepSeaModelLight(int slot, int model, int depth);
/* What is drawn until the end is the model in this record; nothing happens when it has no such light. */
void BeginSeaModel(int slot);
void EndSeaModel(void);
#endif
