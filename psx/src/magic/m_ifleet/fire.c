/* The fire Ifrit comes in, and the fire he brings over the enemies. */
#include "ifrit.h"

/*
 * @routine m_ifleet 801B133C RunIfritSpark
 * WHAT IT DOES: Draws one spark of the fire he rushes in with, and moves it on.
 * HOW: It is a tile of two by two dots with a new green in every picture. Each frame it keeps seven eighths of its speed. It ends when its frames
 *      are used up or when it leaves the picture.
 * Entry: nothing; the running task is the spark. Exit: the packet pointer moves on.
 */
void RunIfritSpark(void)
{
    s32 cue;
    s32 flag;
    TILE *tile;
    ShownEffectTask *task;
    s32 depth;

    task = RUNNING_TASK;
    tile = battle_packet_pointer;
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    depth = RotTransPers(&task->place, (u32 *)&tile->x0, &cue, &flag);
    if ((u16)tile->x0 >= 320 || (u16)tile->y0 >= 166) {
        task->state = -1;
    } else {
        if (!(flag & TOO_FAR_OUT)) {
            SetTile(tile);
            tile->r0 = 255;
            tile->g0 = rand();
            tile->b0 = 0;
            tile->w = 2;
            tile->h = 2;
            AddPrim(battle_frame->depths + (depth >> 2), tile);
            battle_packet_pointer = tile + 1;
        }
        if (!battle_paused) {
            task->place.vx += task->stepX;
            task->place.vy += task->stepY;
            task->place.vz += task->stepZ;
            task->stepX = task->stepX * 7 >> 3;
            task->stepY = task->stepY * 7 >> 3;
            task->stepZ = task->stepZ * 7 >> 3;
            task->frame--;
            if (!task->frame) {
                task->state = -1;
            }
        }
    }
}

/*
 * @routine m_ifleet 801B14E8 RunIfritOpeningFlame
 * WHAT IT DOES: Draws the flame that opens the summon.
 * HOW: The model grows for 10 frames and stays for 30 more. Its points go from one shape to the next in four frames each, through nine shapes. A
 *      second model without depth is drawn behind everything.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunIfritOpeningFlame(void)
{
    ShownEffectTask *task;
    MATRIX *matrix;
    SVECTOR *point;
    SVECTOR *shape;
    s32 frame;
    s32 i;

    task = RUNNING_TASK;
    matrix = (MATRIX *)FAST_RAM;
    frame = task->frame;
    if (frame < 10) {
        ifrit_opening_flame_size.m[0][0] = ifrit_opening_flame_size.m[1][1] = ifrit_opening_flame_size.m[2][2] = (frame << 12) / 10;
    } else {
        frame -= 10;
        if (frame < 30) {
            ifrit_opening_flame_size.m[0][0] = ifrit_opening_flame_size.m[1][1] = ifrit_opening_flame_size.m[2][2] = 0x1000;
        } else {
            task->state = -1;
            return;
        }
    }
    CompMatrix(&ifrit_summon_matrix, &ifrit_opening_flame_size, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&ifrit_opening_flame_request, battle_frame->depths, 12, battle_packet_pointer);
    battle_packet_pointer = DrawEffectModel(&ifrit_backdrop_request, &battle_frame->depths[FARTHEST_DEPTH], 0, battle_packet_pointer);
    ChangeTexturePage(&battle_frame->depths[FARTHEST_DEPTH], 64);
    if (!battle_paused) {
        frame = task->frame;
        if (frame < 4 * FLAME_SHAPES) {
            if (!(frame % 4)) {
                shape = ifrit_flame_shapes[frame / 4];
                point = MODEL_POINTS(ifrit_opening_flame_model);
                for (i = 0; i < FLAME_POINTS; i++) {
                    ifrit_flame_steps[i].vx = (shape->vx - point->vx) / 4;
                    ifrit_flame_steps[i].vy = (shape->vy - point->vy) / 4;
                    ifrit_flame_steps[i].vz = (shape->vz - point->vz) / 4;
                    shape++;
                    point++;
                }
            }
            point = MODEL_POINTS(ifrit_opening_flame_model);
            for (i = 0; i < FLAME_POINTS; i++) {
                point->vx += ifrit_flame_steps[i].vx;
                point->vy += ifrit_flame_steps[i].vy;
                point->vz += ifrit_flame_steps[i].vz;
                point++;
            }
        }
        task->frame++;
    }
}

/*
 * @routine m_ifleet 801B1798 RunIfritFireColumn
 * WHAT IT DOES: Draws the column of fire Ifrit appears in.
 * HOW: It gets wider and rises for 10 frames, then goes to black in five.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunIfritFireColumn(void)
{
    ShownEffectTask *task;
    MATRIX *matrix;
    s32 frame;

    task = RUNNING_TASK;
    matrix = (MATRIX *)FAST_RAM;
    frame = task->frame;
    if (frame < 10) {
        ifrit_column_matrix.m[0][0] = ifrit_column_matrix.m[2][2] = frame * 0x800 / 10 + 0x2000;
        ifrit_column_matrix.m[1][1] = frame * 0x3000 / 10;
        ifrit_column_request.fade = 0;
    } else {
        frame -= 10;
        if (frame < 5) {
            ifrit_column_matrix.m[0][0] = ifrit_column_matrix.m[2][2] = 0x2800;
            ifrit_column_matrix.m[1][1] = 0x3000;
            ifrit_column_request.fade = (frame << 12) / 5;
        } else {
            task->state = -1;
            return;
        }
    }
    CompMatrix(&ifrit_summon_matrix, &ifrit_column_matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&ifrit_column_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_ifleet 801B1958 RunIfritTurningFlames
 * WHAT IT DOES: Draws the flames that turn round Ifrit when he has appeared.
 * HOW: One model is drawn in two sizes with one turn. It rises for 30 frames, then for 50 it gets larger and goes to black.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunIfritTurningFlames(void)
{
    MATRIX *matrix;
    VECTOR *inner;
    VECTOR *outer;
    ShownEffectTask *task;
    s32 height;
    s32 frame;

    matrix = (MATRIX *)FAST_RAM;
    inner = (VECTOR *)(matrix + 1);
    outer = inner + 1;
    task = RUNNING_TASK;
    frame = task->frame;
    if (frame < 30) {
        inner->vx = inner->vy = inner->vz = 0x1A00;
        outer->vx = outer->vy = outer->vz = 0x1C00;
        ifrit_turning_flames_request.fade = 0;
        height = frame * -2000 / 30 - 1200;
    } else {
        frame -= 30;
        if (frame < 50) {
            inner->vy = (frame * 0x5000 / 50 + 0x1000) * 0x1A00 >> 12;
            inner->vx = inner->vz = ((frame << 12) / 50 + 0x1000) * 0x1A00 >> 12;
            outer->vx = (frame * 0x5000 / 50 + 0x1000) * 0x1C00 >> 12;
            outer->vy = outer->vz = ((frame << 12) / 50 + 0x1000) * 0x1C00 >> 12;
            ifrit_turning_flames_request.fade = (frame << 12) / 50;
            height = -3200;
        } else {
            task->state = -1;
            return;
        }
    }
    SetFarColor(0, 0, 0);
    ifrit_turning_flames_turn.vy = task->frame * 64;
    RotMatrixYXZ(&ifrit_turning_flames_turn, matrix);
    ScaleMatrixL(matrix, inner);
    matrix->t[0] = 0;
    matrix->t[1] = height;
    matrix->t[2] = 0;
    CompMatrix(&ifrit_summon_view_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&ifrit_turning_flames_request, battle_frame->depths, 12, battle_packet_pointer);
    ifrit_turning_flames_turn.vy = task->frame * 64;
    RotMatrixYXZ(&ifrit_turning_flames_turn, matrix);
    ScaleMatrixL(matrix, outer);
    matrix->t[0] = 0;
    matrix->t[1] = height;
    matrix->t[2] = 0;
    CompMatrix(&ifrit_summon_view_matrix, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    battle_packet_pointer = DrawEffectModel(&ifrit_turning_flames_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_ifleet 801B1C88 RunIfritFirePuff
 * WHAT IT DOES: Draws one puff of fire left behind by the rush.
 * HOW: It grows to its own width and depth in 10 frames, and goes to black in the last five of them.
 * Entry: nothing; the running task is the puff. Exit: the packet pointer moves on.
 */
void RunIfritFirePuff(void)
{
    ShownEffectTask *task;
    MATRIX *matrix;
    s32 frame;

    task = RUNNING_TASK;
    matrix = (MATRIX *)FAST_RAM;
    frame = task->frame;
    if (frame < 5) {
        ifrit_puff_request.fade = 0;
    } else {
        frame -= 5;
        if (frame < 5) {
            ifrit_puff_request.fade = (frame << 12) / 5;
        } else {
            task->state = -1;
            return;
        }
    }
    ifrit_puff_matrix.m[0][0] = ifrit_puff_matrix.m[1][1] = (task->stepX - 0x300) * task->frame / 10 + 0x300;
    ifrit_puff_matrix.m[2][2] = (task->stepY - 0x300) * task->frame / 10 + 0x300;
    ifrit_puff_matrix.t[0] = task->place.vx;
    ifrit_puff_matrix.t[1] = task->place.vy;
    ifrit_puff_matrix.t[2] = task->place.vz;
    CompMatrix(&ifrit_summon_view_matrix, &ifrit_puff_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    battle_packet_pointer = DrawEffectModel(&ifrit_puff_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_ifleet 801B1E58 RunIfritFireRush
 * WHAT IT DOES: Draws the fire round Ifrit as he rushes at the enemies.
 * HOW: The model goes forward and gets longer for 20 frames. Every other frame leaves a puff of fire behind. Every frame starts 15 sparks at points
 *      of the model taken by chance. They fly outward from it.
 * Entry: nothing; the running task counts the frames. Exit: the packet pointer moves on.
 */
void RunIfritFireRush(void)
{
    MATRIX *matrix;
    MATRIX *seen;
    ShownEffectTask *part;
    s32 i;
    SVECTOR *way;
    SVECTOR *point;
    s32 flag;
    ShownEffectTask *task;
    VECTOR *moved;
    s32 frame;

    task = RUNNING_TASK;
    matrix = (MATRIX *)FAST_RAM;
    seen = matrix + 1;
    way = (SVECTOR *)(seen + 1);
    moved = (VECTOR *)(way + 1);
    frame = task->frame;
    if (frame < 20) {
        ifrit_rush_matrix.m[2][2] = -(frame * 0x1500 / 20 + 0x300);
        ifrit_rush_matrix.t[2] = frame * 30000 / 20 - 5000;
    } else {
        task->state = -1;
        return;
    }
    CompMatrix(&ifrit_summon_matrix, &ifrit_rush_matrix, matrix);
    CompMatrix(&battle_camera_matrix, matrix, seen);
    SetRotMatrix(seen);
    SetTransMatrix(seen);
    battle_packet_pointer = DrawEffectModel(&ifrit_rush_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        if (!(task->frame % 2)) {
            part = START_TASK(RunIfritFirePuff);
            part->place.vx = ifrit_rush_matrix.t[0];
            part->place.vy = ifrit_rush_matrix.t[1];
            part->place.vz = ifrit_rush_matrix.t[2] - 1000;
            part->stepX = rand() % 256 + 0x300;
            part->stepY = rand() % 512 + 0x400;
        }
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        for (i = 0; i < 15; i++) {
            part = START_TASK(RunIfritSpark);
            point = MODEL_POINTS(ifrit_rush_model);
            point += rand() % RUSH_POINTS;
            RotTrans(point, moved, &flag);
            part->place.vx = moved->vx;
            part->place.vy = moved->vy;
            part->place.vz = moved->vz;
            way->vx = point->vx / 2;
            way->vy = point->vy / 2;
            way->vz = rand() % 50;
            ApplyRotMatrix(way, moved);
            part->stepX = moved->vx;
            part->stepY = moved->vy;
            part->stepZ = moved->vz;
            part->frame = SPARK_FRAMES;
        }
        task->frame++;
    }
}

/*
 * @routine m_ifleet 801B21F4 RunIfritFirePillar
 * WHAT IT DOES: Draws one pillar of fire on the enemies' ground.
 * HOW: Nine pictures, one in each frame, on a sprite that stands upright in the summon's own space. The task holds its width and height.
 * Entry: nothing; the running task is the pillar. Exit: the packet pointer moves on.
 */
void RunIfritFirePillar(void)
{
    ShownEffectTask *task;
    MATRIX *matrix;
    s16 picture;

    task = RUNNING_TASK;
    matrix = (MATRIX *)FAST_RAM;
    ifrit_pillar_matrix.t[0] = task->place.vx;
    ifrit_pillar_matrix.t[1] = 0;
    ifrit_pillar_matrix.t[2] = task->place.vz;
    ifrit_pillar_matrix.m[2][0] = task->stepX;
    ifrit_pillar_matrix.m[1][1] = task->stepY;
    CompMatrix(&ifrit_summon_view_matrix, &ifrit_pillar_matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    picture = task->frame % PILLAR_PICTURES;
    ifrit_pillar_request.animation = ifrit_pillar_pictures[picture];
    battle_packet_pointer = DrawEffectSpriteFrame(&ifrit_pillar_request, battle_frame->depths, 12, battle_packet_pointer);
    if (!battle_paused) {
        task->frame++;
        if (task->frame >= PILLAR_PICTURES) {
            task->state = -1;
        }
    }
}

/*
 * @routine m_ifleet 801B233C RunIfritFirePillars
 * WHAT IT DOES: Starts the pillars of fire.
 * HOW: Three in each of six frames, at places and with sizes taken by chance.
 * Entry: nothing; the running task counts the frames. Exit: the pillars run as tasks.
 */
void RunIfritFirePillars(void)
{
    ShownEffectTask *task;
    ShownEffectTask *pillar;
    s32 i;

    task = RUNNING_TASK;
    if (!battle_paused) {
        for (i = 0; i < 3; i++) {
            pillar = START_TASK(RunIfritFirePillar);
            pillar->place.vx = rand() % 6000 - 3000;
            pillar->place.vz = rand() % 10000;
            pillar->stepX = rand() % 0x1000 + 0x1800;
            pillar->stepY = rand() % 0x1000 + 0x1800;
        }
        task->frame++;
        if (task->frame >= 6) {
            task->state = -1;
        }
    }
}
