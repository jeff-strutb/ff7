/* The ground that breaks open before Alexander rises. */
#include "alexander.h"

#define SHAPE_FRAMES 4                  /* the ground changes from one shape to the next in so many frames */
#define GROUND_DEPTHS 256
#define HALF 2                          /* the picture of the ground is drawn as two by two quads */

typedef struct {
    SVECTOR corners[4];         /* 00 */
    MATRIX matrix;              /* 20 */
    s32 fade;                   /* 40 */
    s32 flag;                   /* 44 */
} GroundWork;

extern s32 ground_mesh[];
extern ModelDrawRequest ground_mesh_request;
extern MATRIX ground_mesh_matrix;
extern SVECTOR *ground_shapes[];
extern s32 ground_side;
extern PsxFlatQuad ground_quads[2][HALF * HALF];
extern GroundWork *ground_work;
extern SVECTOR ground_shape_ways[];
extern u32 ground_depths[2][GROUND_DEPTHS];
extern void ClearOTagR(u32 *order, s32 count);
extern void AddPrims(u32 *order, u32 *first, u32 *last);
extern void GetAlexanderGroundOffsets(s32 *mesh, SVECTOR *shape, SVECTOR *ways);
extern void MoveAlexanderGround(s32 *mesh, SVECTOR *shape, SVECTOR *ways, s32 done);
extern void *DrawAlexanderGround(ModelDrawRequest *request, u32 *order, s32 shift, void *packet);
extern void PhotographAlexanderGround(void);

/*
 * @routine m_alex 801B2FC8 RunAlexanderGround
 * WHAT IT DOES: Breaks the ground open and keeps it open for a while.
 * HOW: The first frame makes a picture of the ground. In the next 40 the mesh goes through ten shapes, four frames
 *      for each, and it is drawn for 60 frames more. The mesh has an order list of its own, which is
 *      hung in at the farthest depth. Four flat quads over the same place go in front of it in that depth, so they are drawn
 *      first. Two sets of lists and quads take turns.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunAlexanderGround(void)
{
    MovingEffectTask *task;
    s32 frame;
    s32 done;
    s32 quad;
    s32 i;
    s32 j;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (!frame) {
        if (!battle_paused) {
            PhotographAlexanderGround();
        }
    } else {
        frame--;
        if (frame < 40) {
            if (!(frame % SHAPE_FRAMES)) {
                GetAlexanderGroundOffsets(ground_mesh, ground_shapes[frame / SHAPE_FRAMES], ground_shape_ways);
            }
            done = (frame % SHAPE_FRAMES + 1 << 12) / SHAPE_FRAMES;
            MoveAlexanderGround(ground_mesh, ground_shapes[frame / SHAPE_FRAMES], ground_shape_ways, done);
        } else {
            frame -= 40;
            if (frame >= 60) {
                task->state = -1;
                return;
            }
        }
        ClearOTagR(ground_depths[ground_side], GROUND_DEPTHS);
        CompMatrix(&summon_view, &ground_mesh_matrix, &ground_work->matrix);
        SetRotMatrix(&ground_work->matrix);
        SetTransMatrix(&ground_work->matrix);
        SetFarColor(0, 0, 0);
        battle_packet_pointer = DrawAlexanderGround(&ground_mesh_request, ground_depths[ground_side], 8, battle_packet_pointer);
        AddPrims(&battle_frame->depths[FARTHEST_DEPTH], &ground_depths[ground_side][GROUND_DEPTHS - 1], &ground_depths[ground_side][0]);
        ground_work->corners[0].vy = ground_work->corners[1].vy = ground_work->corners[2].vy = ground_work->corners[3].vy = 0;
        quad = 0;
        for (i = 0; i < HALF; i++) {
            s32 part;

            part = (i << 12) / HALF;
            ground_work->corners[0].vz = ground_work->corners[1].vz = (part * 0x2E88 >> 12) - 0x16E4;
            part = (i + 1 << 12) / HALF;
            ground_work->corners[2].vz = ground_work->corners[3].vz = (part * 0x2E88 >> 12) - 0x16E4;
            for (j = 0; j < HALF; j++) {
                s32 part;

                part = (j << 12) / HALF;
                ground_work->corners[0].vx = ground_work->corners[2].vx = (part * 0x2C5D >> 12) - 0x1539;
                part = (j + 1 << 12) / HALF;
                ground_work->corners[1].vx = ground_work->corners[3].vx = (part * 0x2C5D >> 12) - 0x1539;
                RotTransPers4(&ground_work->corners[0], &ground_work->corners[1], &ground_work->corners[2], &ground_work->corners[3],
                    &ground_quads[ground_side][quad].point0, &ground_quads[ground_side][quad].point1,
                    &ground_quads[ground_side][quad].point2, &ground_quads[ground_side][quad].point3,
                    &ground_work->fade, &ground_work->flag);
                if (!(ground_work->flag & TOO_FAR_OUT)) {
                    AddPrim(&battle_frame->depths[FARTHEST_DEPTH], &ground_quads[ground_side][quad]);
                }
                quad++;
            }
        }
        ground_side ^= 1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}
