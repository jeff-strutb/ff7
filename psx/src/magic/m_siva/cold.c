/* Shiva: the snow she comes in, the light on her, and the cold that gathers in her hand. */
#include "shiva.h"

typedef struct {
    u32 tag, colour;            /* 00 */
    u32 point;                  /* 08 */
    s16 width, height;          /* 0C */
} PsxSnowTile;

/* Both sizes as one word. */
#define setTileSize(p, w, h) (*(u32 *)&(p)->width = (h) << 16 | (w))

extern s32 DrawShivaSnow(void);
extern Snowflake *AddShivaSnowflake(SVECTOR *place, SVECTOR *step, s16 frames);

/*
 * @routine m_siva 801B274C SetShivaSnowForces
 * WHAT IT DOES: Sets the list of forces that pushes the snow from now on.
 * HOW: Keeps its address.
 * Entry: the list. Exit: nothing.
 */
void SetShivaSnowForces(SnowForce *forces)
{
    shiva_snow_forces = forces;
}

/*
 * @routine m_siva 801B275C DrawShivaSnowflake
 * WHAT IT DOES: Draws a flake of snow as a sprite.
 * HOW: It always faces the viewer.
 * Entry: the place. Exit: the battle's packet pointer.
 */
void DrawShivaSnowflake(SVECTOR *place, SVECTOR *before, s32 framesLeft)
{
    PlaceShivaBillboard(place, 0x1000, 0);
    battle_packet_pointer = DrawEffectSpriteFrame(&shiva_flake_request, battle_frame->depths, 12, battle_packet_pointer);
}

/*
 * @routine m_siva 801B27AC DrawShivaSnowDot
 * WHAT IT DOES: Draws a flake of snow as a dot of two by two pixels, half clear.
 * HOW: It gets brighter as its 20 frames run out.
 * Entry: the place, where it was before, how many frames it has left. Exit: the battle's packet pointer.
 */
void DrawShivaSnowDot(SVECTOR *place, SVECTOR *before, s32 framesLeft)
{
    PsxSnowTile *tile;
    s32 cue;
    s32 flag;
    s32 depth;
    s32 shade;

    tile = battle_packet_pointer;
    SetRotMatrix(&shiva_view_matrix);
    SetTransMatrix(&shiva_view_matrix);
    depth = RotTransPers(place, &tile->point, &cue, &flag);
    if (!(flag & TOO_FAR_OUT)) {
        tile->tag = 0x03000000;
        shade = (20 - framesLeft) * 8 + 20;
        shade = shade | shade << 8 | shade << 16;
        tile->colour = shade | 0x62000000;
        setTileSize(tile, 2, 2);
        AddPrim(&battle_frame->depths[depth >> 2], tile);
        battle_packet_pointer = tile + 1;
    }
}

/*
 * @routine m_siva 801B28A0 MakeShivaSnowTask
 * WHAT IT DOES: Makes it snow while Shiva comes and gathers the cold.
 * HOW: One flake falls from above in each of 165 frames, and in the last 60 of them five dots more appear all round. The task ends when no
 *      flake is left.
 * Entry: the running task. Exit: nothing.
 */
void MakeShivaSnowTask(void)
{
    ShivaTask *task;
    s32 i;

    task = SHIVA_TASK;
    if (!battle_paused) {
        if (task->frame < 165) {
            for (i = 0; i < 1; i++) {
                shiva_flake_place_work->vx = rand() % 6000 - 3000;
                shiva_flake_place_work->vy = -5000;
                shiva_flake_place_work->vz = rand() % 6000 - 3000;
                AddShivaSnowflake(shiva_flake_place_work, &shiva_flake_start_step, 100)->draw = DrawShivaSnowflake;
            }
        }
        if (task->frame >= 105 && task->frame < 165) {
            for (i = 0; i < 5; i++) {
                shiva_flake_place_work->vx = rand() % 10000 - 5000;
                shiva_flake_place_work->vy = rand() % 10000 - 7000;
                shiva_flake_place_work->vz = rand() % 10000 - 5000;
                AddShivaSnowflake(shiva_flake_place_work, &shiva_flake_start_step, 20)->draw = DrawShivaSnowDot;
            }
        }
        task->frame++;
    }
    if (!DrawShivaSnow()) {
        task->state = -1;
    }
}

/*
 * @routine m_siva 801B2B1C DrawShivaSpotlightTask
 * WHAT IT DOES: Draws the light behind Shiva.
 * HOW: It comes in 30 frames, stays for 50 and goes in 20. It is drawn before all else.
 * Entry: the running task: the place. Exit: nothing.
 */
void DrawShivaSpotlightTask(void)
{
    ShivaTask *task;
    s32 frame;
    s32 part;

    task = SHIVA_TASK;
    frame = task->frame;
    if (frame < 30) {
        part = (frame << 12) / 30;
        shiva_spotlight_request.fade = 0x1000 - part;
    } else {
        frame -= 30;
        if (frame < 50) {
            shiva_spotlight_request.fade = 0;
        } else {
            frame -= 50;
            if (frame < 20) {
                part = (frame << 12) / 20;
                shiva_spotlight_request.fade = part;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    PlaceShivaBillboard(&task->place, 0x3000, 500);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&shiva_spotlight_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_siva 801B2C6C DrawShivaColdBallTask
 * WHAT IT DOES: Draws the ball of cold in Shiva's hand.
 * HOW: It grows slowly for 50 frames, then bursts softly to many times its size in 15 frames while it fades.
 * Entry: the running task. Exit: nothing.
 */
void DrawShivaColdBallTask(void)
{
    ShivaTask *task;
    s32 frame;
    s32 part;
    s32 size;

    task = SHIVA_TASK;
    frame = task->frame;
    if (frame < 50) {
        part = (frame << 12) / 50;
        size = (part * 0xB80 >> 12) + 0x80;
        shiva_cold_ball_request.fade = 0;
    } else {
        frame -= 50;
        if (frame < 15) {
            part = (frame << 12) / 15;
            shiva_cold_ball_request.fade = part;
            part = EaseShivaProgress(part, 960);
            size = (part * 0x3400 >> 12) + 0xC00;
        } else {
            task->state = -1;
            return;
        }
    }
    PlaceShivaBillboard(&shiva_hand_place, size, -500);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&shiva_cold_ball_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_siva 801B2DE0 DrawShivaColdShellTask
 * WHAT IT DOES: Draws a shell of cold that closes in on Shiva's hand.
 * HOW: It shrinks to nothing in 10 frames and comes out of the dark in the first 8.
 * Entry: the running task: in step the shell's turn. Exit: nothing.
 */
void DrawShivaColdShellTask(void)
{
    ShivaTask *task;
    s32 frame;
    s32 part;

    task = SHIVA_TASK;
    frame = task->frame;
    if (frame < 8) {
        part = (frame << 12) / 8;
        shiva_cold_shell_request.fade = 0x1000 - part;
    } else {
        frame -= 8;
        if (frame < 2) {
            shiva_cold_shell_request.fade = 0;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ(&task->step, &shiva_cold_shell_work->matrix);
    shiva_cold_shell_work->matrix.t[0] = shiva_hand_place.vx;
    shiva_cold_shell_work->matrix.t[1] = shiva_hand_place.vy;
    shiva_cold_shell_work->matrix.t[2] = shiva_hand_place.vz;
    part = (task->frame << 12) / 10;
    shiva_cold_shell_work->scale.vx = shiva_cold_shell_work->scale.vy = shiva_cold_shell_work->scale.vz = (part * -0x3000 >> 12) + 0x3000;
    ScaleMatrix(&shiva_cold_shell_work->matrix, &shiva_cold_shell_work->scale);
    CompMatrix(&shiva_view_matrix, &shiva_cold_shell_work->matrix, &shiva_cold_shell_work->matrix);
    SetRotMatrix(&shiva_cold_shell_work->matrix);
    SetTransMatrix(&shiva_cold_shell_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&shiva_cold_shell_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_siva 801B2FAC GatherShivaColdTask
 * WHAT IT DOES: Gathers the cold in Shiva's hand.
 * HOW: Starts the ball, and in every fourth of 40 frames a shell with a turn of its own.
 * Entry: the running task. Exit: nothing.
 */
void GatherShivaColdTask(void)
{
    ShivaTask *task;
    ShivaTask *shown;

    task = SHIVA_TASK;
    if (!battle_paused) {
        if (!task->frame) {
            shown = NEW_SHIVA_TASK(DrawShivaColdBallTask);
            shown->place.vx = 0;
            shown->place.vy = -3000;
            shown->place.vz = 1000;
        }
        if (!(task->frame % 4)) {
            shown = NEW_SHIVA_TASK(DrawShivaColdShellTask);
            shown->place.vx = shiva_hand_place.vx;
            shown->place.vy = shiva_hand_place.vy;
            shown->place.vz = shiva_hand_place.vz;
            shown->step.vx = rand() & 0xFFF;
            shown->step.vy = rand() & 0xFFF;
            shown->step.vz = rand() & 0xFFF;
        }
        task->frame++;
        if (task->frame >= 40) {
            task->state = -1;
        }
    }
}
