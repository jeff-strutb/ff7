/* The shell round Kjata from its making to its end: flashes before it, how the ways its pieces fly are measured, how it
 * comes together, stands and bursts, the rays and the flash as it does, and the lights that are drawn in afterwards. */
#include "kjata.h"

#define WAY_LENGTH 2000                 /* how far out the shell's pieces fly */

/* A triangle of the shell's mesh. */
typedef struct {
    s16 points[3];              /* 00: distances in bytes from the first point */
    u8 unk06[10];               /* 06 */
} ShellTriangle;

/* The shell's mesh: the size of its points in bytes, the points, then its triangles. */
extern s32 shell_points_size;
extern u8 shell_points[];
extern ModelDrawRequest screen_flash_request;
extern MATRIX screen_flash_matrix;
extern NormalWork *shell_normal_work;
extern ShellWork *shell_work;
extern ModelDrawRequest shell_ray_request;
extern ScaledModelWork *shell_ray_work;
extern ModelDrawRequest shell_flash_request;
extern SpriteFrameRequest gathering_light_sprite;
extern GatheringWork *gathering_light_work;

/*
 * @routine m_kujata 801B521C RunKjataFlash
 * WHAT IT DOES: Shows one flash on the picture, behind everything else.
 * HOW: Its place is on the screen, not in the battle. It appears for one frame and fades in two.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataFlash(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 1) {
        done = frame << 12;
        size = task->valueC * done >> 12;
        screen_flash_request.fade = 0;
    } else {
        frame--;
        if (frame < 2) {
            done = (frame << 12) / 2;
            size = task->valueC;
            screen_flash_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    screen_flash_matrix.m[0][0] = screen_flash_matrix.m[1][1] = screen_flash_matrix.m[2][2] = size;
    screen_flash_matrix.t[0] = task->place.vx;
    screen_flash_matrix.t[1] = task->place.vy;
    SetRotMatrix(&screen_flash_matrix);
    SetTransMatrix(&screen_flash_matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&screen_flash_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B536C StartKjataFlashes
 * WHAT IT DOES: Lets flashes appear all over the picture while the lightning comes down.
 * HOW: Waits ten frames, then starts one in every second of 62 frames, at a place and with a size by chance.
 * Entry: nothing. Exit: the task ends itself.
 */
void StartKjataFlashes(void)
{
    ShownEffectTask *task;
    ShownEffectTask *flash;
    s32 frame;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    frame = task->frame;
    if (frame >= 10) {
        frame -= 10;
        if (frame < 62) {
            if (!(frame % 2)) {
                flash = START_TASK(RunKjataFlash);
                flash->place.vx = rand() % 400 - 200;
                flash->place.vy = rand() % 400 - 200;
                flash->valueC = rand() % 96 + 32;
            }
        } else {
            task->state = -1;
        }
    }
    task->frame++;
}

/*
 * @routine m_kujata 801B54CC MeasureKjataShell
 * WHAT IT DOES: Measures the way out for every triangle of the shell.
 * HOW: The way is the triangle's normal, 2000 long. The product of two sides is halved until it is small enough to be made
 *      a unit.
 * Entry: nothing. Exit: the table of ways, written over the textures, which are no longer needed, and its address in
 *        shell_normals.
 */
void MeasureKjataShell(void)
{
    ShownEffectTask *task;
    u8 *points;
    ShellTriangle *triangle;
    SVECTOR *way;
    SVECTOR *corner0;
    SVECTOR *corner1;
    SVECTOR *corner2;
    s16 count;
    s32 i;
    s32 length;

    task = RUNNING_TASK;
    points = shell_points;
    triangle = (ShellTriangle *)(shell_points_size + points);
    shell_normals = (SVECTOR *)kjata_textures;
    way = shell_normals;
    count = triangle->points[0];
    triangle = (ShellTriangle *)((u8 *)triangle + 4);
    for (i = 0; i < count; i++) {
        corner0 = (SVECTOR *)(points + triangle->points[0]);
        corner1 = (SVECTOR *)(points + triangle->points[1]);
        corner2 = (SVECTOR *)(points + triangle->points[2]);
        shell_normal_work->side0.vx = corner2->vx - corner1->vx;
        shell_normal_work->side0.vy = corner2->vy - corner1->vy;
        shell_normal_work->side0.vz = corner2->vz - corner1->vz;
        shell_normal_work->side1.vx = corner1->vx - corner0->vx;
        shell_normal_work->side1.vy = corner1->vy - corner0->vy;
        shell_normal_work->side1.vz = corner1->vz - corner0->vz;
        OuterProduct0(&shell_normal_work->side0, &shell_normal_work->side1, &shell_normal_work->normal);
        while (shell_normal_work->normal.vx < -0x4000 || shell_normal_work->normal.vx > 0x4000 ||
               shell_normal_work->normal.vy < -0x4000 || shell_normal_work->normal.vy > 0x4000 ||
               shell_normal_work->normal.vz < -0x4000 || shell_normal_work->normal.vz > 0x4000) {
            shell_normal_work->normal.vx >>= 1;
            shell_normal_work->normal.vy >>= 1;
            shell_normal_work->normal.vz >>= 1;
        }
        VectorNormal(&shell_normal_work->normal, &shell_normal_work->normal);
        length = WAY_LENGTH;
        way->vx = shell_normal_work->normal.vx * length >> 12;
        way->vy = shell_normal_work->normal.vy * length >> 12;
        way->vz = shell_normal_work->normal.vz * length >> 12;
        triangle++;
        way++;
    }
    task->state = -1;
}

/*
 * @routine m_kujata 801B575C RunKjataShell
 * WHAT IT DOES: Shows the shell: for 15 frames it comes together and turns the rest of its round, for 20 it stands whole,
 *               for 20 it bursts.
 * HOW: While it comes together its triangles start far out and move in slowly at first; it makes a last half turn,
 *      which is over after three quarters of the time, and the lightning on it fades in the first half. When it
 *      bursts the triangles fly out, slower towards the end, while the whole turns once about one axis and twice
 *      about the upright one. In the second half of that it fades and shrinks to half its size.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataShell(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 part;
    s32 fade;
    s32 turn;

    task = RUNNING_TASK;
    CompMatrix(&summon_view, &shell_place, &shell_work->view);
    frame = task->frame;
    if (frame < 15) {
        done = (frame << 12) / 15;
        part = 0x1000 - EaseKjataValue(done, -767);
        fade = done < 0x800 ? 0x800 - done : 0;
        if (done >= 0xC00) {
            shell_work->turn.vx = shell_work->turn.vy = shell_work->turn.vz = 0;
        } else {
            turn = 0x800 - (done << 12) / 0xC00;
            shell_work->turn.vx = 0;
            shell_work->turn.vy = turn << 12 >> 12;
            shell_work->turn.vz = 0;
        }
        RotMatrixYXZ(&shell_work->turn, &shell_work->own);
        shell_work->scale.vx = shell_work->scale.vy = shell_work->scale.vz = 0x1000;
        ScaleMatrix(&shell_work->own, &shell_work->scale);
        battle_packet_pointer = DrawKjataClosingShell(&shell_request, battle_frame->depths, 12, battle_packet_pointer, shell_piece_ways, lightning_cuts, part, fade,
            &shell_work->view, &shell_work->own);
    } else {
        frame -= 15;
        if (frame < 20) {
            SetRotMatrix(&shell_work->view);
            SetTransMatrix(&shell_work->view);
            battle_packet_pointer = DrawEffectModel(&shell_request, battle_frame->depths, 12, battle_packet_pointer);
        } else {
            frame -= 20;
            if (frame < 20) {
                done = (frame << 12) / 20;
                part = EaseKjataValue(done, 767);
                fade = done < 0x800 ? 0 : (done - 0x800) * 2;
                shell_work->turn.vx = done << 12 >> 12;
                shell_work->turn.vy = done << 13 >> 12;
                shell_work->turn.vz = 0;
                RotMatrixYXZ(&shell_work->turn, &shell_work->own);
                shell_work->scale.vx = shell_work->scale.vy = shell_work->scale.vz = (fade * -0x800 >> 12) + 0x1000;
                ScaleMatrix(&shell_work->own, &shell_work->scale);
                battle_packet_pointer = DrawKjataBurstingShell(&shell_request, battle_frame->depths, 12, battle_packet_pointer, shell_normals, part, fade,
                    &shell_work->view, &shell_work->own);
            } else {
                task->state = -1;
                return;
            }
        }
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B5AE0 RunKjataRay
 * WHAT IT DOES: Shows one ray of light that shoots out of the shell as it bursts.
 * HOW: Grows in length for three frames, then fades in three.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataRay(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;

    task = RUNNING_TASK;
    shell_ray_work->scale.vy = shell_ray_work->scale.vz = 0x4000;
    frame = task->frame;
    if (frame < 3) {
        done = (frame << 12) / 3;
        shell_ray_work->scale.vx = done << 14 >> 12;
        shell_ray_request.fade = 0;
    } else {
        frame -= 3;
        if (frame < 3) {
            done = (frame << 12) / 3;
            shell_ray_work->scale.vx = 0x4000;
            shell_ray_request.fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    RotMatrixYXZ((SVECTOR *)&task->stepX, &shell_ray_work->matrix);
    shell_ray_work->matrix.t[0] = task->place.vx;
    shell_ray_work->matrix.t[1] = task->place.vy;
    shell_ray_work->matrix.t[2] = task->place.vz;
    ScaleMatrix(&shell_ray_work->matrix, &shell_ray_work->scale);
    CompMatrix(&summon_view, &shell_ray_work->matrix, &shell_ray_work->matrix);
    SetRotMatrix(&shell_ray_work->matrix);
    SetTransMatrix(&shell_ray_work->matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&shell_ray_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B5C98 StartKjataRays
 * WHAT IT DOES: Starts the rays, three in each of five frames, in directions by chance.
 * HOW: Each ray begins 1000 above the middle, turned by any angle about the upright and leaning by 0x100 to 0x4FF, of
 *      0x1000 for a round. Nothing happens while the battle is paused.
 * Entry: nothing. Exit: the task ends itself.
 */
void StartKjataRays(void)
{
    ShownEffectTask *task;
    ShownEffectTask *ray;
    s32 i;

    task = RUNNING_TASK;
    if (battle_paused) {
        return;
    }
    for (i = 0; i < 3; i++) {
        ray = START_TASK(RunKjataRay);
        ray->place.vx = 0;
        ray->place.vy = -1000;
        ray->place.vz = 0;
        ray->stepX = rand() % 0x400 + 0x100;
        ray->stepY = rand() & 0xFFF;
        ray->stepZ = 0;
    }
    task->frame++;
    if (task->frame >= 5) {
        task->state = -1;
    }
}

/*
 * @routine m_kujata 801B5D88 RunKjataShellFlash
 * WHAT IT DOES: Shows the big flash in the middle of the shell as it bursts.
 * HOW: Grows for five frames, then fades in five. It is drawn behind everything else.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataShellFlash(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 size;
    s32 fade;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 5) {
        done = (frame << 12) / 5;
        size = (done * 0x5800 >> 12) + 0x800;
        fade = 0;
    } else {
        frame -= 5;
        if (frame < 5) {
            done = (frame << 12) / 5;
            size = 0x6000;
            fade = done;
        } else {
            task->state = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    shell_flash_request.fade = fade;
    PlaceKjataBillboard(&task->place, size, 0);
    battle_packet_pointer = DrawEffectModel(&shell_flash_request, &battle_frame->behind, 0, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_kujata 801B5EDC RunKjataGatheringLights
 * WHAT IT DOES: Draws the lights of the burst shell in to the middle, over 25 frames.
 * HOW: The share of the way that is left goes from all to nothing, slowly at first. The shell itself is not turned,
 *      and its own drawing is left to the routine for these lights.
 * Entry: nothing. Exit: the packet pointer moves on; the task ends itself.
 */
void RunKjataGatheringLights(void)
{
    ShownEffectTask *task;
    s32 frame;
    s32 done;
    s32 part;

    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 25) {
        done = (frame << 12) / 25;
        part = 0x1000 - EaseKjataValue(done, -384);
    } else {
        task->state = -1;
        return;
    }
    CompMatrix(&summon_view, &shell_place, &gathering_light_work->view);
    gathering_light_work->turn.vx = 0;
    gathering_light_work->turn.vy = 0;
    gathering_light_work->turn.vz = 0;
    RotMatrixYXZ(&gathering_light_work->turn, &gathering_light_work->own);
    battle_packet_pointer = DrawKjataGatheringLights(&shell_request, battle_frame->depths, 12, battle_packet_pointer, shell_normals, part,
        &gathering_light_work->view, &gathering_light_work->own, &gathering_light_sprite);
    if (!battle_paused) {
        task->frame++;
    }
}
