/* The ball of water of the summon Leviathan: the drops that gather in it, the ball itself, and the drops it bursts into. */
#include "leviathan.h"

#define BALL_BURSTS_AT 45
#define BALL_FRAMES 65
#define GATHERING_FRAMES 15

/*
 * @routine m_riva 801B142C PrepareLeviathanBallShards
 * WHAT IT DOES: Makes the pieces of the ball of water ready to fly apart.
 * HOW: Each face of the ball's model is a piece. Its step is half the way from the model's middle to the middle of the face, and all pieces start
 *      where they are. The model holds the size of its points in bytes, the points, the number of triangles, the triangles, the number of quads and
 *      the quads; a face names its points by their places in bytes.
 * Entry: nothing. Exit: the steps and the ways gone of all pieces, and how many there are.
 */
void PrepareLeviathanBallShards(void)
{
    SVECTOR *points;
    s16 *face;
    s32 count;
    s32 piece;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    points = leviathan_ball_points;
    face = (s16 *)&points[leviathan_ball_point_bytes / 8];
    count = *face;
    face += 2;
    piece = 0;
    for (i = 0; i < count; i++) {
        a = face[0] / 8;
        b = face[1] / 8;
        c = face[2] / 8;
        face += 8;
        leviathan_shard_steps[piece].vx = (points[a].vx + points[b].vx + points[c].vx) / 6;
        leviathan_shard_steps[piece].vy = (points[a].vy + points[b].vy + points[c].vy) / 6;
        leviathan_shard_steps[piece].vz = (points[a].vz + points[b].vz + points[c].vz) / 6;
        leviathan_shard_ways[piece].vx = leviathan_shard_ways[piece].vy = leviathan_shard_ways[piece].vz = 0;
        piece++;
    }
    count = *face;
    face += 2;
    for (i = 0; i < count; i++) {
        a = face[0] / 8;
        b = face[1] / 8;
        c = face[2] / 8;
        d = face[3] / 8;
        face += 10;
        leviathan_shard_steps[piece].vx = (points[a].vx + points[b].vx + points[c].vx + points[d].vx) / 8;
        leviathan_shard_steps[piece].vy = (points[a].vy + points[b].vy + points[c].vy + points[d].vy) / 8;
        leviathan_shard_steps[piece].vz = (points[a].vz + points[b].vz + points[c].vz + points[d].vz) / 8;
        leviathan_shard_ways[piece].vx = leviathan_shard_ways[piece].vy = leviathan_shard_ways[piece].vz = 0;
        piece++;
    }
    leviathan_shard_count = piece;
}

/*
 * @routine m_riva 801B1744 DrawLeviathanWaterBallTask
 * WHAT IT DOES: Draws the ball of water, first whole and then in pieces.
 * HOW: Two shells of one model turn against each other. For 45 frames they grow and get brighter. Then every face flies outward and the light goes
 *      down again. The ball ends after 65 frames.
 * Entry: nothing; the running task holds the place. Exit: the packet pointer moves on.
 */
void DrawLeviathanWaterBallTask(void)
{
    MATRIX matrix;
    VECTOR scale;
    MovingEffectTask *ball;
    s16 light;
    s32 i;

    ball = &effect_tasks[current_effect_task];
    if (ball->frame < BALL_BURSTS_AT) {
        light = ball->frame * 240 / BALL_BURSTS_AT;
        if (light < 0) {
            light = 0;
        } else if (light > 255) {
            light = 255;
        }
        leviathan_ball_request.fade = light;
        RotMatrixYXZ(&leviathan_ball_turn, &matrix);
        scale.vx = scale.vy = scale.vz = ball->frame * 102 + 0x600;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = ball->place.vx;
        matrix.t[1] = ball->place.vy;
        matrix.t[2] = ball->place.vz;
        CompMatrix(&leviathan_view_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        DRAW_MODEL(&leviathan_ball_request, battle_packet_pointer);
        RotMatrixYXZ(&leviathan_ball_other_turn, &matrix);
        scale.vx = scale.vy = scale.vz = ball->frame * 136 + 0x800;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&leviathan_view_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        DRAW_MODEL(&leviathan_ball_request, battle_packet_pointer);
    } else {
        if (!battle_paused) {
            for (i = 0; i < leviathan_shard_count; i++) {
                leviathan_shard_ways[i].vx += leviathan_shard_steps[i].vx;
                leviathan_shard_ways[i].vy += leviathan_shard_steps[i].vy;
                leviathan_shard_ways[i].vz += leviathan_shard_steps[i].vz;
            }
        }
        leviathan_ball_shards_request.fade = 255 - (ball->frame - BALL_BURSTS_AT) * 255 / 19;
        RotMatrixYXZ(&leviathan_ball_turn, &matrix);
        scale.vx = scale.vy = scale.vz = 0x1800;
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = ball->place.vx;
        matrix.t[1] = ball->place.vy;
        matrix.t[2] = ball->place.vz;
        CompMatrix(&leviathan_view_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        battle_packet_pointer = DrawScatteredModel(&leviathan_ball_shards_request, battle_frame->depths, 12, battle_packet_pointer);
        RotMatrixYXZ(&leviathan_ball_other_turn, &matrix);
        scale.vx = scale.vy = scale.vz = 0x2000;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&leviathan_view_matrix, &matrix, &matrix);
        SetRotMatrix(&matrix);
        battle_packet_pointer = DrawScatteredModel(&leviathan_ball_shards_request, battle_frame->depths, 12, battle_packet_pointer);
    }
    if (!battle_paused) {
        ball->frame++;
        if (ball->frame < BALL_FRAMES) {
            leviathan_ball_turn.vx += 16;
            leviathan_ball_turn.vy += 32;
            leviathan_ball_turn.vz += 64;
            leviathan_ball_other_turn.vx -= 16;
            leviathan_ball_other_turn.vy -= 32;
            leviathan_ball_other_turn.vz -= 64;
        }
        if (ball->frame == BALL_BURSTS_AT) {
            PrepareLeviathanBallShards();
        }
        if (ball->frame >= BALL_FRAMES) {
            ball->state = -1;
        }
    }
}

/*
 * @routine m_riva 801B1C10 DrawLeviathanGatheringDropTask
 * WHAT IT DOES: Draws one drop on its way into the ball and moves it on.
 * HOW: The drop does not fly straight: it is moved aside by half a sine, across its way and the summon's depth. It gets brighter over 7 frames and
 *      its width and height change by turns. It ends after 15 frames.
 * Entry: nothing; the running task holds the place and the step. Exit: the packet pointer moves on.
 */
void DrawLeviathanGatheringDropTask(void)
{
    SVECTOR place;
    VECTOR way;
    VECTOR depth;
    VECTOR side;
    MovingEffectTask *drop;

    drop = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        drop->frame++;
        if (drop->frame >= GATHERING_FRAMES) {
            drop->state = -1;
            return;
        }
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
    }
    way.vx = drop->step.vx;
    way.vy = drop->step.vy;
    way.vz = drop->step.vz;
    depth.vx = 0;
    depth.vy = 0;
    depth.vz = 0x1000;
    OuterProduct0(&way, &depth, &side);
    while (abs(side.vx) > 0x4000 | abs(side.vy) > 0x4000 | abs(side.vz) > 0x4000) {
        side.vx /= 2;
        side.vy /= 2;
        side.vz /= 2;
    }
    VectorNormal(&side, &side);
    place.vx = drop->place.vx + (rsin(drop->frame * 136) * side.vx >> 14);
    place.vy = drop->place.vy + (rsin(drop->frame * 136) * side.vy >> 14);
    place.vz = drop->place.vz + (rsin(drop->frame * 136) * side.vz >> 14);
    leviathan_gathering_drop_request.colour.r = leviathan_gathering_drop_request.colour.g = leviathan_gathering_drop_request.colour.b = drop->frame < 7 ? drop->frame * 18 : 128;
    leviathan_gathering_drop_matrix.m[0][0] = rsin(drop->frame * 500 & 0xFFF) / 16 + 0x800;
    leviathan_gathering_drop_matrix.m[1][1] = rcos(drop->frame * 500 & 0xFFF) / 16 + 0x800;
    PlaceLeviathanSprite(&place, 0, &leviathan_gathering_drop_matrix);
    SetRotMatrix(&leviathan_gathering_drop_matrix);
    SetTransMatrix(&leviathan_gathering_drop_matrix);
    DRAW_TEXTURE_PART(&leviathan_gathering_drop_request, battle_packet_pointer);
}

/*
 * @routine m_riva 801B1F8C DrawLeviathanBurstDrop
 * WHAT IT DOES: Draws one drop of the burst ball and moves it on.
 * HOW: The drop falls faster from frame to frame, and an eighth of its step to the sides is lost in each. It ends at the summon's ground. Its
 *      width and height would change with its frame, but nothing counts that up.
 * Entry: the drop. Exit: the packet pointer moves on.
 */
void DrawLeviathanBurstDrop(BurstDrop *drop)
{
    if (!battle_paused) {
        drop->place.vx += drop->step.vx;
        drop->place.vy += drop->step.vy;
        drop->place.vz += drop->step.vz;
        if (drop->place.vy >= 0) {
            drop->state = -1;
            return;
        }
    }
    drop->step.vy += 12;
    drop->step.vx -= drop->step.vx >> 3;
    drop->step.vz -= drop->step.vz >> 3;
    leviathan_burst_drop_matrix.m[0][0] = rsin(drop->frame * 500 & 0xFFF) / 16 + 0x600;
    leviathan_burst_drop_matrix.m[1][1] = rcos(drop->frame * 500 & 0xFFF) / 16 + 0x600;
    PlaceLeviathanSprite(&drop->place, 0, &leviathan_burst_drop_matrix);
    SetRotMatrix(&leviathan_burst_drop_matrix);
    SetTransMatrix(&leviathan_burst_drop_matrix);
    DRAW_TEXTURE_PART(&leviathan_burst_drop_request, battle_packet_pointer);
}

/*
 * @routine m_riva 801B2104 DrawLeviathanBurstDropsTask
 * WHAT IT DOES: Draws all drops of the burst ball.
 * HOW: Goes through the 300 places. The task ends when no drop is left in the air.
 * Entry: nothing. Exit: the packet pointer moves on.
 */
void DrawLeviathanBurstDropsTask(void)
{
    MovingEffectTask *task;
    s32 falling;
    s32 i;

    task = &effect_tasks[current_effect_task];
    falling = 0;
    for (i = 0; i < BURST_DROPS; i++) {
        if (leviathan_burst_drops[i].state != -1) {
            DrawLeviathanBurstDrop(&leviathan_burst_drops[i]);
            falling++;
        }
    }
    if (falling == 0) {
        task->state = -1;
    }
}
