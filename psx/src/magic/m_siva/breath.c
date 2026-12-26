/* Shiva: the breath of ice that leaves her hand, with the glitter it sheds. */
#include "shiva.h"

/*
 * @routine m_siva 801B30DC DrawShivaGlitter
 * WHAT IT DOES: Draws one piece of glitter.
 * HOW: A sprite that always faces the viewer, one picture for each frame. It ends with the last picture.
 * Entry: the piece. Exit: nothing.
 */
void DrawShivaGlitter(Glitter *glitter)
{
    PlaceShivaBillboard(&glitter->place, 0x2000, 0);
    shiva_glitter_request.frame = glitter->frame;
    battle_packet_pointer = DrawEffectSpriteFrame(&shiva_glitter_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        glitter->frame++;
        if (glitter->frame >= shiva_glitter_animation.frames) {
            glitter->state = -1;
        }
    }
}

/*
 * @routine m_siva 801B3188 DrawShivaBreathParticleTask
 * WHAT IT DOES: Draws one stream of the breath and lets glitter fall from it.
 * HOW: A model that points along its way and has a size of its own. The glitter is counted for all streams together: every 256 units make a
 *      piece, and each stream adds 160 in each frame. The task ends after 15 frames.
 * Entry: the running task: the place, the way, the matrix, the size. Exit: nothing.
 */
void DrawShivaBreathParticleTask(void)
{
    ShivaTask *task;
    Glitter *glitter;

    task = SHIVA_TASK;
    task->matrix->t[0] = task->place.vx;
    task->matrix->t[1] = task->place.vy;
    task->matrix->t[2] = task->place.vz;
    CompMatrix(&shiva_view_matrix, task->matrix, &shiva_breath_work->matrix);
    shiva_breath_work->scale.vx = shiva_breath_work->scale.vy = shiva_breath_work->scale.vz = task->size;
    ScaleMatrix(&shiva_breath_work->matrix, &shiva_breath_work->scale);
    SetRotMatrix(&shiva_breath_work->matrix);
    SetTransMatrix(&shiva_breath_work->matrix);
    battle_packet_pointer = DrawEffectModel(&shiva_breath_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= 15) {
            task->state = -1;
        } else {
            task->place.vx -= task->step.vx;
            task->place.vy -= task->step.vy;
            task->place.vz -= task->step.vz;
            shiva_glitter_owed += 160;
            while (shiva_glitter_owed >= 256) {
                glitter = AddShivaGlitter(DrawShivaGlitter);
                glitter->place.vx = task->place.vx + (rand() % 200 - 100);
                glitter->place.vy = task->place.vy + (rand() % 200 - 100);
                glitter->place.vz = task->place.vz + (rand() % 200 - 100);
                shiva_glitter_owed -= 256;
            }
        }
    }
}

/*
 * @routine m_siva 801B3408 BreatheShivaIceTask
 * WHAT IT DOES: Lets the breath of ice stream out for 30 frames.
 * HOW: Four streams in each frame, each in a way, with a speed and with a size of its own. Their matrices are used in turn, 60 of them.
 * Entry: the running task. Exit: nothing.
 */
void BreatheShivaIceTask(void)
{
    ShivaTask *task;
    ShivaTask *stream;
    s32 owed;

    task = SHIVA_TASK;
    if (!battle_paused) {
        owed = (task->frame * 0x400 & 0xFF) + 0x400;
        while (owed >= 0x100) {
            stream = NEW_SHIVA_TASK(DrawShivaBreathParticleTask);
            stream->place.vx = 0;
            stream->place.vy = -3000;
            stream->place.vz = 1000;
            shiva_breath_start_work->point.vx = rand() & 0xFFF;
            shiva_breath_start_work->point.vy = 0x400;
            shiva_breath_start_work->point.vz = rand() % 0x400 - 0x200;
            RotMatrixYXZ(&shiva_breath_start_work->point, &shiva_breath_start_work->matrix);
            shiva_breath_start_work->point.vx = rand() % 500 + 1500;
            shiva_breath_start_work->point.vy = 0;
            shiva_breath_start_work->point.vz = 0;
            ApplyMatrixSV(&shiva_breath_start_work->matrix, &shiva_breath_start_work->point, &stream->step);
            BuildDirectionMatrix(&stream->step, &shiva_breath_matrices[shiva_next_breath_matrix]);
            stream->matrix = &shiva_breath_matrices[shiva_next_breath_matrix];
            shiva_next_breath_matrix = (shiva_next_breath_matrix + 1) % BREATH_PIECES;
            stream->size = rand() % 192 + 64;
            owed -= 0x100;
        }
        task->frame++;
        if (task->frame >= 30) {
            task->state = -1;
        }
    }
}
