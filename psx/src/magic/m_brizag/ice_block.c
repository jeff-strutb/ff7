/* The block of ice of the spell Ice 3: it comes in, stands, and goes in pieces while the stage gets light again. */
#include "ice3.h"

#define STAGE_DARK 0x800

/*
 * @routine m_brizag 801B16B0 RunIce3Melt
 * WHAT IT DOES: Draws the block of ice over a single target and strikes it.
 * HOW: Clearer and clearer for eight frames and solid until frame 10, then its pieces are drawn in place of the model. The hit comes at frame 15.
 *      From frame 23 on the stage gets light again. Ends at 33.
 * Entry: nothing; the running task holds place and size. Exit: the packet pointer and the darkness of the stage.
 */
void RunIce3Melt(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    Ice3Task *task;
    ModelDrawRequest *request;
    IceWork *work;
    s16 part;
    s32 i;

    task = RUNNING(Ice3Task);
    SetFarColor(0, 0, 0);
    if (task->frame < 11) {
        turn.vx = 0;
        turn.vy = 0;
        turn.vz = 0;
        RotMatrix(&turn, &world);
        world.t[0] = task->place.vx;
        world.t[1] = task->place.vy;
        world.t[2] = task->place.vz;
        scale.vx = scale.vy = scale.vz = task->size;
        ScaleMatrix(&world, &scale);
        CompMatrix(&battle_camera_matrix, &world, &world);
        SetRotMatrix(&world);
        SetTransMatrix(&world);
        if (task->frame < 8) {
            part = ALL - task->frame * 512;
            if (part < 0) {
                part = 0;
            }
        } else {
            part = 0;
        }
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = ice3_block_model;
        request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = part;
        request->texturePage = 32;
        request->palette = 0;
        ice3_next_packet = DrawEffectModel(request, battle_frame->depths, 12, ice3_next_packet);
    } else {
        work = (IceWork *)FAST_RAM;
        work->model = ice3_block_model;
        work->order = battle_frame->depths;
        work->depthShift = 12;
        work->packet = ice3_next_packet;
        work->fadeAge = 3;
        work->camera = battle_camera_matrix;
        work->scale.vx = work->scale.vy = work->scale.vz = task->size;
        work->origin = task->place;
        ice3_next_packet = DrawIce3MeltBlock(work, task->frame - 5);
    }
    if (task->frame >= 23) {
        part = STAGE_DARK - (task->frame - 23) * 204;
        if (part < 0) {
            part = 0;
        }
    } else {
        part = STAGE_DARK;
    }
    if (task->frame >= 33) {
        part = 0;
        task->state = -1;
    }
    stage_fade_level = part;
    if (!battle_paused) {
        if (task->frame == 15) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & ice3_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_brizag 801B19FC RunIce3Burst
 * WHAT IT DOES: Draws the block of ice over several targets and strikes them.
 * HOW: It comes in within two frames and bursts at once. The hit comes at frame 8. From frame 23 on the stage gets light again. Ends at 34.
 * Entry: nothing; the running task holds place and size. Exit: the packet pointer and the darkness of the stage.
 */
void RunIce3Burst(void)
{
    SVECTOR turn;
    MATRIX world;
    VECTOR scale;
    Ice3Task *task;
    ModelDrawRequest *request;
    IceWork *work;
    s16 part;
    s32 i;

    task = RUNNING(Ice3Task);
    SetFarColor(0, 0, 0);
    if (task->frame < 2) {
        turn.vx = 0;
        turn.vy = 0;
        turn.vz = 0;
        RotMatrix(&turn, &world);
        world.t[0] = task->place.vx;
        world.t[1] = task->place.vy;
        world.t[2] = task->place.vz;
        scale.vx = scale.vy = scale.vz = task->size;
        ScaleMatrix(&world, &scale);
        CompMatrix(&battle_camera_matrix, &world, &world);
        SetRotMatrix(&world);
        SetTransMatrix(&world);
        if (task->frame < 2) {
            part = ALL - task->frame * 0x800;
            if (part < 0) {
                part = 0;
            }
        } else {
            part = 0;
        }
        request = (ModelDrawRequest *)FAST_RAM;
        request->model = ice3_block_model;
        request->flags = DRAW_OWN_SHADE | DRAW_HALF_CLEAR;
        request->textureScroll = 0;
        request->fade = part;
        request->texturePage = 32;
        request->palette = 0;
        ice3_next_packet = DrawEffectModel(request, battle_frame->depths, 12, ice3_next_packet);
    } else {
        work = (IceWork *)FAST_RAM;
        work->model = ice3_block_model;
        work->order = battle_frame->depths;
        work->depthShift = 12;
        work->packet = ice3_next_packet;
        work->camera = battle_camera_matrix;
        work->scale.vx = work->scale.vy = work->scale.vz = task->size;
        work->origin = task->place;
        ice3_next_packet = DrawIce3BurstBlock(work, task->frame - 2);
    }
    if (task->frame >= 23) {
        part = STAGE_DARK - (task->frame - 23) * 204;
        if (part < 0) {
            part = 0;
        }
    } else {
        part = STAGE_DARK;
    }
    if (task->frame >= 34) {
        part = 0;
        task->state = -1;
    }
    stage_fade_level = part;
    if (!battle_paused) {
        if (task->frame == 8) {
            for (i = 0; i < ACTORS; i++) {
                if (1 << i & ice3_targets) {
                    ShowTargetHit(i);
                }
            }
        }
        task->frame++;
    }
}
