/* The summon Typhon himself: how he comes into sight, and how he could be drawn and moved without the battle's help. */
#include "typhon.h"

extern u32 typhon_textures[2][0x1000];
extern u8 typhon_unused_movement[];
extern ModelDrawRequest typhon_body_request;
extern s32 typhon_body_order_set;
extern MATRIX *typhon_body_work_matrix;
extern SVECTOR typhon_body_turn;
extern s32 typhon_body_movement_place;
extern SVECTOR typhon_body_first_place;
extern SVECTOR typhon_body_second_place;
extern SVECTOR typhon_body_third_place;

extern void ClearOTagR(u32 *order, s32 count);
extern void AddPrims(u32 *order, u32 *first, u32 *last);
extern s32 ReadAnimationFrame(BodyPart *parts, s32 place, s16 count, u8 *movement);

/*
 * @routine m_tupon 801B57A8 ShowTyphon
 * WHAT IT DOES: Brings Typhon into sight.
 * HOW: Waits a frame, then gives him his height, his size and a black colour that hides him wholly. After frame 5 he comes out of it in ten
 *      frames. His parts are drawn half clear until it is over.
 * Entry: nothing; the running task counts the frames. Exit: the fields of his actor.
 */
void ShowTyphon(void)
{
    s32 part;
    s32 i;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!task->frame) {
            task->frame++;
        } else {
            frame = task->frame;
            if (frame == 1) {
                battleModels[SUMMON_ACTOR].place.vy = -3000;
                battleModels[SUMMON_ACTOR].red = battleModels[SUMMON_ACTOR].green = battleModels[SUMMON_ACTOR].blue = 0;
                battleModels[SUMMON_ACTOR].transparency = 0x1000;
                battleModels[SUMMON_ACTOR].scale = 0xC00;
                for (i = 0; i < battleModels[SUMMON_ACTOR].partCount; i++) {
                    battleModels[SUMMON_ACTOR].partFlags[i] |= DRAW_HALF_CLEAR;
                }
            }
            if (frame >= 5) {
                part = (frame - 5 << 12) / 10;
                battleModels[SUMMON_ACTOR].transparency = 0x1000 - part;
            }
            task->frame++;
            if (task->frame >= 15) {
                for (i = 0; i < battleModels[SUMMON_ACTOR].partCount; i++) {
                    battleModels[SUMMON_ACTOR].partFlags[i] &= 0xFF - DRAW_HALF_CLEAR;
                }
                task->state = -1;
            }
        }
    }
}

/*
 * @routine m_tupon 801B592C DrawTyphonBody
 * WHAT IT DOES: Draws Typhon's body, part by part.
 * HOW: Each part's matrix comes from its turn, its place and the matrix of the part it hangs on. The parts go into an order table of the summon's
 *      own, which is then hung in behind the whole scene. Two tables take turns, as one of them is still being drawn.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawTyphonBody(void)
{
    s32 i;
    ActorFigure *actor;
    u32 *order;

    order = typhon_textures[typhon_body_order_set];
    ClearOTagR(order, 0x1000);
    actor = &battleModels[SUMMON_ACTOR];
    for (i = 0; i < actor->partCount; i++) {
        RotMatrixYXZ(&actor->parts[i].turn, typhon_body_work_matrix);
        typhon_body_work_matrix->t[0] = actor->parts[i].place.vx;
        typhon_body_work_matrix->t[1] = actor->parts[i].place.vy;
        typhon_body_work_matrix->t[2] = actor->parts[i].place.vz;
        CompMatrix(actor->parts[i].parent, typhon_body_work_matrix, &actor->parts[i].matrix);
        SetRotMatrix(&actor->parts[i].matrix);
        SetTransMatrix(&actor->parts[i].matrix);
        if ((typhon_body_request.model = actor->models[i])) {
            battle_packet_pointer = DrawEffectModel(&typhon_body_request, order, 12, battle_packet_pointer);
        }
    }
    AddPrims(&battle_frame->behind, &order[0xFFF], order);
    typhon_body_order_set ^= 1;
}

/*
 * @routine m_tupon 801B5AB0 MoveTyphonBody
 * WHAT IT DOES: Moves Typhon along from one place to a second and a third, and draws him. No code calls it.
 * HOW: The first way takes ten frames and slows down towards its end. He stays for ten, and the second way takes ten and grows faster. A movement
 *      of its own runs all the time.
 * Entry: nothing; the running task counts the frames. Exit: the matrix and the parts of his actor.
 */
void MoveTyphonBody(void)
{
    s32 part;
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    ActorFigure *actor;
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    actor = &battleModels[SUMMON_ACTOR];
    if (!task->frame) {
        RotMatrixYXZ(&typhon_body_turn, &actor->matrix);
    }
    frame = task->frame;
    if (frame < 10) {
        part = (frame << 12) / 10;
        for (i = 0; i < 1; i++) {
            part = rsin(part / 4);
        }
        x = typhon_body_first_place.vx + PART_OF(typhon_body_second_place.vx - typhon_body_first_place.vx, part);
        y = typhon_body_first_place.vy + PART_OF(typhon_body_second_place.vy - typhon_body_first_place.vy, part);
        z = typhon_body_first_place.vz + PART_OF(typhon_body_second_place.vz - typhon_body_first_place.vz, part);
        actor->matrix.t[0] = x;
        actor->matrix.t[1] = y;
        actor->matrix.t[2] = z;
    } else {
        frame -= 10;
        if (frame < 10) {
        } else {
            frame -= 10;
            if (frame < 10) {
                part = (frame << 12) / 10;
                part = 0x1000 - part;
                for (i = 0; i < 1; i++) {
                    part = rsin(part / 4);
                }
                part = 0x1000 - part;
                x = typhon_body_second_place.vx + PART_OF(typhon_body_third_place.vx - typhon_body_second_place.vx, part);
                y = typhon_body_second_place.vy + PART_OF(typhon_body_third_place.vy - typhon_body_second_place.vy, part);
                z = typhon_body_second_place.vz + PART_OF(typhon_body_third_place.vz - typhon_body_second_place.vz, part);
                actor->matrix.t[0] = x;
                actor->matrix.t[1] = y;
                actor->matrix.t[2] = z;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    DrawTyphonBody();
    if (!battle_paused) {
        task->frame++;
        typhon_body_movement_place = ReadAnimationFrame(actor->parts, typhon_body_movement_place, actor->partCount, typhon_unused_movement);
    }
}
