/* Satellite Beam, the first part: the sight looks for one target after the other. */
#include "satellite_beam.h"

#define SCREEN_WIDTH 320
#define LAST_LINE 166

/* When the whole sight goes, counted from the start of the search. */
#define SIGHT_END 65

/* What the picture on the screen is measured in, compared with a model at the distance of the screen. */
#define SCREEN_SCALE 8

extern ModelDrawRequest satellite_corner_request;
extern MATRIX satellite_corner_matrix;
extern SpriteFrameRequest satellite_mark_request;
extern MATRIX satellite_mark_matrix;
extern SVECTOR satellite_place;
extern TILE satellite_dark_tiles[];

/*
 * @routine m_s_beam 801B0028 DrawSatelliteBeamCrosshair
 * WHAT IT DOES: Draws the crosshair, one upright and one level line, and moves it to its target.
 * HOW: In 5 frames the place goes from where the last sight was to the target, with lines over the whole screen. In 5 more the lines shrink to 16
 *      points each way. Then the crosshair stays until the whole sight ends. The lines are cut off at the edges of the picture.
 * Entry: nothing; the running task holds the place, the target's place in step and, in state, when it was started. Exit: the packet pointer
 *      moves on.
 */
void DrawSatelliteBeamCrosshair(void)
{
    s32 size;
    SVECTOR *place;
    s32 *flag;
    MovingEffectTask *task;
    s32 age;
    s32 later;
    s32 part;
    LINE_F2 *line;
    DVECTOR *screen;
    s32 *cue;

    task = &effect_tasks[current_effect_task];
    place = (SVECTOR *)FAST_RAM;
    cue = (s32 *)(FAST_RAM + 0x08);
    flag = (s32 *)(FAST_RAM + 0x0C);
    screen = (DVECTOR *)(FAST_RAM + 0x10);
    age = task->frame;
    if (age < 5) {
        part = (age << 12) / 5;
        task->place.vx = place->vx = task->step.vx * part + task->place.vx * (0x1000 - part) >> 12;
        task->place.vy = place->vy = task->step.vy * part + task->place.vy * (0x1000 - part) >> 12;
        task->place.vz = place->vz = task->step.vz * part + task->place.vz * (0x1000 - part) >> 12;
        size = SCREEN_WIDTH;
    } else {
        later = age - 5;
        if (later < 5) {
            place->vx = task->step.vx;
            place->vy = task->step.vy;
            place->vz = task->step.vz;
            size = SCREEN_WIDTH + (16 - SCREEN_WIDTH) * later / 5;
        } else if (task->state + task->frame < SIGHT_END) {
            place->vx = task->step.vx;
            place->vy = task->step.vy;
            place->vz = task->step.vz;
            size = 16;
        } else {
            task->state = -1;
            return;
        }
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTransPers(place, (u32 *)screen, cue, flag);
    if (!(*flag & TOO_FAR_OUT)) {
        line = satellite_packet_pointer;
        line->tag = 0x03000000;
        setColour0(line, 0x40FFFFFF);
        line->x0 = line->x1 = screen->vx;
        line->y0 = screen->vy - size < 0 ? 0 : screen->vy - size;
        line->y1 = screen->vy + size > LAST_LINE ? LAST_LINE : screen->vy + size;
        AddPrim(&battle_frame->behind, line);
        line++;
        line->tag = 0x03000000;
        setColour0(line, 0x40FFFFFF);
        line->y0 = line->y1 = screen->vy;
        line->x0 = screen->vx - size < 0 ? 0 : screen->vx - size;
        line->x1 = screen->vx + size > SCREEN_WIDTH ? SCREEN_WIDTH : screen->vx + size;
        AddPrim(&battle_frame->behind, line);
        satellite_packet_pointer = line + 1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B03A0 DrawSatelliteBeamCorners
 * WHAT IT DOES: Draws the four corners round the target.
 * HOW: One model is drawn four times, mirrored, at the target's point on the screen. The corners close in for 5 frames, stay for 2, blink for 6 and
 *      then stay until the whole sight ends.
 * Entry: nothing; the running task holds the target's place and, in state, when it was started. Exit: the packet pointer moves on.
 */
void DrawSatelliteBeamCorners(void)
{
    s32 *centreX;
    s32 *centreY;
    s32 y;
    s32 x;
    s32 *flag;
    MovingEffectTask *task;
    s32 age;
    s32 later;
    DVECTOR *screen;
    s32 *cue;

    task = &effect_tasks[current_effect_task];
    cue = (s32 *)FAST_RAM;
    flag = (s32 *)(FAST_RAM + 0x04);
    screen = (DVECTOR *)(FAST_RAM + 0x08);
    centreX = (s32 *)(FAST_RAM + 0x0C);
    centreY = (s32 *)(FAST_RAM + 0x10);
    age = task->frame;
    if (age < 5) {
        x = age * -80 / 5 + 80;
        y = age * -60 / 5 + 60;
    } else {
        later = age - 5;
        if (later < 2) {
            x = 0;
            y = 0;
        } else {
            later -= 2;
            if (later < 6) {
                if (later & 1) {
                    if (!battle_paused) {
                        task->frame++;
                    }
                    return;
                }
                x = 0;
                y = 0;
            } else if (task->state + task->frame < SIGHT_END) {
                x = 0;
                y = 0;
            } else {
                task->state = -1;
                return;
            }
        }
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTransPers(&task->place, (u32 *)screen, cue, flag);
    if (!(*flag & TOO_FAR_OUT)) {
        ReadGeomOffset(centreX, centreY);
        screen->vx -= *centreX;
        screen->vy -= *centreY;
        satellite_corner_matrix.t[0] = (screen->vx + x) * SCREEN_SCALE;
        satellite_corner_matrix.t[1] = (screen->vy - y) * SCREEN_SCALE;
        satellite_corner_matrix.t[2] = ReadGeomScreen() * SCREEN_SCALE;
        satellite_corner_request.flags = 0xA0;
        SetRotMatrix(&satellite_corner_matrix);
        SetTransMatrix(&satellite_corner_matrix);
        satellite_packet_pointer = DrawEffectModel(&satellite_corner_request, &battle_frame->behind, 0, satellite_packet_pointer);
        satellite_corner_matrix.t[0] = (screen->vx - x) * SCREEN_SCALE;
        satellite_corner_request.flags |= 1;
        SetTransMatrix(&satellite_corner_matrix);
        satellite_packet_pointer = DrawEffectModel(&satellite_corner_request, &battle_frame->behind, 0, satellite_packet_pointer);
        satellite_corner_matrix.t[1] = (screen->vy + y) * SCREEN_SCALE;
        satellite_corner_request.flags |= 2;
        SetRotMatrix(&satellite_corner_matrix);
        SetTransMatrix(&satellite_corner_matrix);
        satellite_packet_pointer = DrawEffectModel(&satellite_corner_request, &battle_frame->behind, 0, satellite_packet_pointer);
        satellite_corner_matrix.t[0] = (screen->vx + x) * SCREEN_SCALE;
        satellite_corner_request.flags &= ~1;
        SetRotMatrix(&satellite_corner_matrix);
        SetTransMatrix(&satellite_corner_matrix);
        satellite_packet_pointer = DrawEffectModel(&satellite_corner_request, &battle_frame->behind, 0, satellite_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B072C DrawSatelliteBeamMarks
 * WHAT IT DOES: Draws the two marks that close in on the target from opposite sides.
 * HOW: Two pictures of one sprite. In 5 frames they come from a random distance to the target's point on the screen, on a slight curve, and shrink
 *      to half their size. Then they stay until the whole sight ends.
 * Entry: nothing; the running task holds the target's place, the distance in step and, in state, when it was started. Exit: the packet
 *      pointer moves on.
 */
void DrawSatelliteBeamMarks(void)
{
    s32 *centreX;
    s32 *centreY;
    s32 y;
    s32 x;
    s32 *flag;
    MovingEffectTask *task;
    s32 age;
    DVECTOR *screen;
    s32 *cue;

    task = &effect_tasks[current_effect_task];
    screen = (DVECTOR *)FAST_RAM;
    cue = (s32 *)(FAST_RAM + 0x04);
    flag = (s32 *)(FAST_RAM + 0x08);
    centreX = (s32 *)(FAST_RAM + 0x0C);
    centreY = (s32 *)(FAST_RAM + 0x10);
    age = task->frame;
    if (age < 5) {
        x = task->step.vx + (0 - task->step.vx) * age / 5;
        y = task->step.vy + (0 - task->step.vy) * age / 5;
        x -= rsin(age * 0x800 / 5) * 50 >> 12;
        satellite_mark_matrix.m[0][0] = satellite_mark_matrix.m[1][1] = satellite_mark_matrix.m[2][2] = age * -0x800 / 5 + 0x1000;
    } else if (task->state + task->frame < SIGHT_END) {
        x = 0;
        y = 0;
        satellite_mark_matrix.m[0][0] = satellite_mark_matrix.m[1][1] = satellite_mark_matrix.m[2][2] = 0x800;
    } else {
        task->state = -1;
        return;
    }
    SetRotMatrix(&battle_camera_matrix);
    SetTransMatrix(&battle_camera_matrix);
    RotTransPers(&task->place, (u32 *)screen, cue, flag);
    if (!(*flag & TOO_FAR_OUT)) {
        ReadGeomOffset(centreX, centreY);
        screen->vx -= *centreX;
        screen->vy -= *centreY;
        satellite_mark_matrix.t[0] = (screen->vx + x) * SCREEN_SCALE;
        satellite_mark_matrix.t[1] = (screen->vy + y) * SCREEN_SCALE;
        satellite_mark_matrix.t[2] = ReadGeomScreen() * SCREEN_SCALE;
        SetRotMatrix(&satellite_mark_matrix);
        SetTransMatrix(&satellite_mark_matrix);
        satellite_mark_request.frame = 0;
        satellite_packet_pointer = DrawEffectSpriteFrame(&satellite_mark_request, &battle_frame->behind, 0, satellite_packet_pointer);
        satellite_mark_matrix.t[0] = (screen->vx - x) * SCREEN_SCALE;
        satellite_mark_matrix.t[1] = (screen->vy - y) * SCREEN_SCALE;
        SetTransMatrix(&satellite_mark_matrix);
        satellite_mark_request.frame = 1;
        satellite_packet_pointer = DrawEffectSpriteFrame(&satellite_mark_request, &battle_frame->behind, 0, satellite_packet_pointer);
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B0A5C StartSatelliteBeamSight
 * WHAT IT DOES: Puts together the sight for one target.
 * HOW: Frame 0 starts the crosshair at a fixed place in front of the camera, taken back into the world through the camera's matrix. Frame 5
 *      starts the corners and the two marks, the marks at a random distance, and ends the task.
 * Entry: nothing; the running task holds the target's place and, in state, when it was started. Exit: nothing.
 */
void StartSatelliteBeamSight(void)
{
    MovingEffectTask *started;
    MATRIX *matrix;
    SVECTOR *way;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        matrix = (MATRIX *)FAST_RAM;
        way = (SVECTOR *)(FAST_RAM + 0x20);
        if (task->frame == 0) {
            started = &effect_tasks[StartEffectTask(DrawSatelliteBeamCrosshair)];
            started->state = task->state + task->frame;
            TransposeMatrix(&battle_camera_matrix, matrix);
            way->vx = satellite_place.vx - battle_camera_matrix.t[0];
            way->vy = satellite_place.vy - battle_camera_matrix.t[1];
            way->vz = satellite_place.vz - battle_camera_matrix.t[2];
            ApplyMatrixSV(matrix, way, &started->place);
            started->step = task->place;
        }
        if (task->frame == 5) {
            started = &effect_tasks[StartEffectTask(DrawSatelliteBeamCorners)];
            started->state = task->state + task->frame;
            started->place = task->place;
        }
        if (task->frame == 5) {
            started = &effect_tasks[StartEffectTask(DrawSatelliteBeamMarks)];
            started->state = task->state + task->frame;
            started->place = task->place;
            started->step.vx = rand() % 40 + 80;
            started->step.vy = rand() % 30 + 60;
            task->state = -1;
        }
        task->frame++;
    }
}

/*
 * @routine m_s_beam 801B0CC8 RunSatelliteBeamAiming
 * WHAT IT DOES: Lets the sight find all targets, one after the other.
 * HOW: Each frame puts a rectangle over the picture, between two changes of the drawing mode. Every fifth frame the next target in the bits
 *      gets a sight of its own. It ends after 65 frames.
 * Entry: nothing; the running task keeps the number of the next actor to look at in state. Exit: nothing.
 */
void RunSatelliteBeamAiming(void)
{
    MovingEffectTask *started;
    MovingEffectTask *task;

    task = &effect_tasks[current_effect_task];
    ChangeTexturePage(ORDER_AFTER_BEHIND, 32);
    AddPrim(ORDER_AFTER_BEHIND, &satellite_dark_tiles[battle_frame_side]);
    ChangeTexturePage(ORDER_AFTER_BEHIND, 64);
    if (!battle_paused) {
        if (satellite_targets >= 1 << task->state && task->frame % 5 == 0) {
            while (!(satellite_targets & 1 << task->state)) {
                task->state++;
            }
            started = &effect_tasks[StartEffectTask(StartSatelliteBeamSight)];
            started->state = task->frame;
            GetActorBonePosition(task->state, battleModels[task->state].centerPart, &started->place);
            task->state++;
        }
        if (task->frame >= SIGHT_END) {
            task->state = -1;
        }
        task->frame++;
    }
}
