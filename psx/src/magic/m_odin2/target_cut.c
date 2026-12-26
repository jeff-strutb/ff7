/* The targets one after another, each cut in two. A target is drawn once into a square of the video RAM, as a picture on two quads; then it is
 * gone, and the two halves of its picture slide apart. */
#include "sword.h"

#define SPLIT_SLOWING 0xFF0              /* what is left of the halves' speed in every frame */

/* The two drawing commands that move the picture for the target. */
typedef struct { u32 tag; u32 code[2]; } DR_AREA;
typedef struct { u32 tag; u32 code[2]; } DR_OFFSET;

/* The four corners of a half on the screen. */
typedef struct {
    DVECTOR corners[4];
} HalfCorners;

/* One of the battle's two pictures. */
typedef struct {
    DRAWENV drawing;            /* 0000 */
    u8 unk005C[0x4098];
} BattlePicture;

/* The body parts of every actor: the battle's table from its first part on. */
typedef struct {
    ActorPart parts[50];        /* 000 */
    u8 unkA28[0x174];
} ActorParts;

extern ActorParts actor_part_nodes[];
extern BattlePicture battle_frames[];
extern volatile s32 battle_frame_side;

extern TILE odin_sword_clearing_tile;
extern SVECTOR odin_sword_zero_point;
extern RECT odin_sword_picture_area;
extern s32 odin_sword_half_set;
extern PlaceWork *odin_sword_cut_work;
extern u32 odin_sword_picture_order[0x1000];
extern s16 odin_sword_picture_offset[2];
extern DR_OFFSET odin_sword_offset_command;
extern DR_AREA odin_sword_area_command;
extern DR_ENV odin_sword_settings_command;
extern s32 odin_sword_cut_slope;
extern s32 odin_sword_first_half_shift;
extern s32 odin_sword_second_half_shift;
extern s32 odin_sword_half_speed;
extern s32 odin_sword_half_colour;
extern s32 odin_sword_half_colour_step;
extern SVECTOR odin_sword_cut_aim;
extern SVECTOR odin_sword_cut_eye;
extern u8 odin_sword_kept_flags[];
extern POLY_FT4 odin_sword_half_quads[2][2];
extern HalfCorners odin_sword_half_corners[2];

extern u32 *ClearOTagR(u32 *order, s32 count);
extern void AddPrims(u32 *order, u32 *first, u32 *last);
extern void SetDrawArea(DR_AREA *packet, RECT *area);
extern void SetDrawOffset(DR_OFFSET *packet, s16 *offset);
extern void SetDrawEnv(DR_ENV *packet, DRAWENV *env);
extern void ReadGeomOffset(s32 *x, s32 *y);
extern void SetGeomOffset(s32 x, s32 y);

extern void EndActorSpecialLook(u8 actor);
extern void FadeScreenToWhite(s32 frames);
extern void FadeScreenFromWhite(s32 frames);

/*
 * @routine m_odin2 801B29C8 DrawOdinSwordTargetBody
 * WHAT IT DOES: Draws the body of an actor.
 * HOW: Part by part, each with its own matrix and flags and with the palette and the texture scroll of the actor.
 * Entry: the actor, the order table, the shift that is taken from 14 to make a depth coarser, the place for the packets.
 * Exit: the place behind the last packet.
 */
void *DrawOdinSwordTargetBody(s32 actor, u32 *order, s32 shift, void *packet)
{
    ActorModel *model;
    ModelDrawRequest request;
    MATRIX *matrix;
    s32 i;

    model = &ACTORS[actor];
    for (i = 0; i < model->partCount; i++) {
        if (model->partModels[i]) {
            matrix = &model->parts[i].matrix;
            SetRotMatrix(matrix);
            SetTransMatrix(matrix);
            request.model = model->partModels[i];
            request.flags = model->partFlags[i] | 0x90;
            request.textureScroll = actorLooks[actor].textureScroll;
            request.fade = 0;
            request.texturePage = 0x20;
            request.palette = model->slotOffset;
            packet = DrawOdinSwordAfterimageModel(&request, order, shift, packet);
        }
    }
    return packet;
}

/*
 * @routine m_odin2 801B2B20 DrawOdinSwordTargetPicture
 * WHAT IT DOES: Draws an actor into a square of the video RAM instead of the screen.
 * HOW: An order table of its own holds a tile that clears the square, the commands that send all drawing there, the actor, and last the drawing
 *      settings of the present picture, so that the battle goes on as before. While the actor is drawn, the middle of its body is brought to the
 *      middle of the square. The table is put behind all else the picture has.
 * Entry: the actor, the square, where to store the middle. Exit: the middle on the screen, with its depth.
 */
void DrawOdinSwordTargetPicture(s32 actor, RECT *area, SVECTOR *middle)
{
    s32 x;
    s32 y;
    s32 cue;
    s32 flag;
    ActorPart *parts;
    MATRIX *matrix;

    ClearOTagR(odin_sword_picture_order, 0x1000);
    odin_sword_clearing_tile.w = area->w;
    odin_sword_clearing_tile.h = area->h;
    AddPrim(&odin_sword_picture_order[0xFFE], &odin_sword_clearing_tile);
    SetDrawArea(&odin_sword_area_command, area);
    AddPrim(&odin_sword_picture_order[0xFFE], &odin_sword_area_command);
    odin_sword_picture_offset[0] = area->x;
    odin_sword_picture_offset[1] = area->y;
    SetDrawOffset(&odin_sword_offset_command, odin_sword_picture_offset);
    AddPrim(&odin_sword_picture_order[0xFFE], &odin_sword_offset_command);
    ReadGeomOffset(&x, &y);
    parts = actor_part_nodes[actor].parts;
    matrix = &parts[battleModels[actor].centerPart].matrix;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    middle->vz = RotTransPers(&odin_sword_zero_point, (u32 *)middle, &cue, &flag);
    SetGeomOffset(area->w / 2 - (middle->vx - x), area->h / 2 - (middle->vy - y));
    battle_packet_pointer = DrawOdinSwordTargetBody(actor, odin_sword_picture_order, 12, battle_packet_pointer);
    SetGeomOffset(x, y);
    SetDrawEnv(&odin_sword_settings_command, &battle_frames[battle_frame_side ^ 1].drawing);
    AddPrim(&odin_sword_picture_order[1], &odin_sword_settings_command);
    AddPrims(&battle_frame->behind, &odin_sword_picture_order[0xFFF], odin_sword_picture_order);
}

/*
 * @routine m_odin2 801B2D88 InitOdinSwordCutHalves
 * WHAT IT DOES: Prepares the two halves of a target's picture.
 * HOW: There are two sets of quads, as one of them is still being drawn. The upper half of a set ends and the lower one begins at a line through
 *      the middle, which can be tilted; the picture is cut at the same line. The corners on the screen are kept apart, to move the halves later.
 * Entry: the middle of the target on the screen, the slope of the cut, 0x1000 is one to one. Exit: the quads and the corners.
 */
void InitOdinSwordCutHalves(SVECTOR *middle, s32 slope)
{
    s32 set;
    s32 half;

    for (set = 0; set < 2; set++) {
        for (half = 0; half < 2; half++) {
            odin_sword_half_quads[set][half].tag = 0x09000000;
            setColour0(&odin_sword_half_quads[set][half], 0x2C808080);
            odin_sword_half_quads[set][half].tpage = 300;
            odin_sword_half_quads[set][half].u0 = odin_sword_half_quads[set][half].u2 = 0;
            odin_sword_half_quads[set][half].u1 = odin_sword_half_quads[set][half].u3 = 255;
        }
        odin_sword_half_quads[set][0].v0 = odin_sword_half_quads[set][0].v1 = 0;
        odin_sword_half_quads[set][0].v2 = odin_sword_half_quads[set][1].v0 = (slope * -128 >> 12) + 128;
        odin_sword_half_quads[set][0].v3 = odin_sword_half_quads[set][1].v1 = (slope * 127 >> 12) + 128;
        odin_sword_half_quads[set][1].v2 = odin_sword_half_quads[set][1].v3 = 255;
    }
    odin_sword_half_corners[0].corners[0].vx = odin_sword_half_corners[0].corners[2].vx = odin_sword_half_corners[1].corners[0].vx = odin_sword_half_corners[1].corners[2].vx = middle->vx - 128;
    odin_sword_half_corners[0].corners[1].vx = odin_sword_half_corners[0].corners[3].vx = odin_sword_half_corners[1].corners[1].vx = odin_sword_half_corners[1].corners[3].vx = middle->vx + 127;
    odin_sword_half_corners[0].corners[0].vy = odin_sword_half_corners[0].corners[1].vy = middle->vy - 128;
    odin_sword_half_corners[0].corners[2].vy = odin_sword_half_corners[1].corners[0].vy = middle->vy + (slope * -128 >> 12);
    odin_sword_half_corners[0].corners[3].vy = odin_sword_half_corners[1].corners[1].vy = middle->vy + (slope * 127 >> 12);
    odin_sword_half_corners[1].corners[2].vy = odin_sword_half_corners[1].corners[3].vy = middle->vy + 127;
}

/*
 * @routine m_odin2 801B2F70 MoveOdinSwordCutHalf
 * WHAT IT DOES: Moves one half of a target's picture along the cut.
 * HOW: The offset goes to the side, and the offset times the slope down. With a slope below 0 the offset is turned round.
 * Entry: the offset, the slope of the cut, the set of quads, the half. Exit: the corners of the quad.
 */
void MoveOdinSwordCutHalf(s32 offset, s32 slope, s32 set, s32 half)
{
    s32 down;

    if (slope < 0) {
        offset = -offset;
    }
    down = slope * offset >> 12;
    odin_sword_half_quads[set][half].x0 = odin_sword_half_quads[set][half].x2 = odin_sword_half_corners[half].corners[0].vx + offset;
    odin_sword_half_quads[set][half].x1 = odin_sword_half_quads[set][half].x3 = odin_sword_half_corners[half].corners[1].vx + offset;
    odin_sword_half_quads[set][half].y0 = odin_sword_half_corners[half].corners[0].vy + down;
    odin_sword_half_quads[set][half].y1 = odin_sword_half_corners[half].corners[1].vy + down;
    odin_sword_half_quads[set][half].y2 = odin_sword_half_corners[half].corners[2].vy + down;
    odin_sword_half_quads[set][half].y3 = odin_sword_half_corners[half].corners[3].vy + down;
}

/*
 * @routine m_odin2 801B30B4 DrawOdinSwordCutTarget
 * WHAT IT DOES: A task that cuts one target in two, in nine frames.
 * HOW: In the first frame the target is drawn into the video RAM, gets its old display flags back and the screen goes white. Then the two halves
 *      of its picture slide apart, a little slower in every frame. A colour is counted down in the last two frames, but nothing here uses it.
 * Entry: nothing; the running task has the target in state and counts the frames. Exit: nothing.
 */
void DrawOdinSwordCutTarget(void)
{
    MovingEffectTask *task;
    s32 frame;

    task = &effect_tasks[current_effect_task];
    frame = task->frame;
    if (!frame) {
        if (!battle_paused) {
            DrawOdinSwordTargetPicture(task->state, &odin_sword_picture_area, &task->place);
            DISPLAY_FLAGS(task->state) = odin_sword_kept_flags[task->state];
            EndActorSpecialLook(task->state);
            odin_sword_cut_slope = 0;
            InitOdinSwordCutHalves(&task->place, odin_sword_cut_slope);
            odin_sword_first_half_shift = 0;
            odin_sword_second_half_shift = 0;
            odin_sword_half_speed = 8;
            odin_sword_half_colour = 0x2C808080;
            odin_sword_half_colour_step = 0x404040;
            FadeScreenToWhite(1);
        }
    } else if (frame < 1) {
    } else {
        frame--;
        if (frame < 6) {
            if (!frame) {
                FadeScreenFromWhite(3);
            }
            odin_sword_first_half_shift += odin_sword_half_speed;
            odin_sword_second_half_shift -= odin_sword_half_speed;
            odin_sword_half_speed = odin_sword_half_speed * SPLIT_SLOWING >> 12;
            MoveOdinSwordCutHalf(odin_sword_first_half_shift, odin_sword_cut_slope, odin_sword_half_set, 0);
            MoveOdinSwordCutHalf(odin_sword_second_half_shift, odin_sword_cut_slope, odin_sword_half_set, 1);
        } else {
            frame -= 6;
            if (frame < 2) {
                odin_sword_first_half_shift += odin_sword_half_speed;
                odin_sword_second_half_shift -= odin_sword_half_speed;
                odin_sword_half_speed = odin_sword_half_speed * SPLIT_SLOWING >> 12;
                odin_sword_half_colour -= odin_sword_half_colour_step;
                MoveOdinSwordCutHalf(odin_sword_first_half_shift, odin_sword_cut_slope, odin_sword_half_set, 0);
                MoveOdinSwordCutHalf(odin_sword_second_half_shift, odin_sword_cut_slope, odin_sword_half_set, 1);
            } else {
                task->state = -1;
                return;
            }
        }
        AddPrim(&battle_frame->depths[task->place.vz >> 2], &odin_sword_half_quads[odin_sword_half_set][0]);
        AddPrim(&battle_frame->depths[task->place.vz >> 2], &odin_sword_half_quads[odin_sword_half_set][1]);
        odin_sword_half_set ^= 1;
    }
    if (!battle_paused) {
        task->frame++;
    }
}

/*
 * @routine m_odin2 801B33DC CutOdinSwordTargets
 * WHAT IT DOES: A task that goes from target to target, shows each one and cuts it.
 * HOW: Every 15 frames the next target of the set is taken. If it is hit, its display flags are kept, its shadow goes and a sound plays; otherwise
 *      the battle only shows its result. The view goes to a place by chance, twenty times the target's radius away from its middle. Three frames
 *      later a target that is hit is cut.
 * Entry: nothing; the running task has the first target to look at in state and counts the frames. Exit: the camera's place and aim.
 */
void CutOdinSwordTargets(void)
{
    MovingEffectTask *task;
    MovingEffectTask *made;

    task = &effect_tasks[current_effect_task];
    if (!battle_paused) {
        if (!(task->frame % FRAMES_A_TARGET)) {
            while (!(odin_sword_targets >> task->state & 1)) {
                task->state++;
            }
            if (hitTargetMask >> task->state & 1) {
                odin_sword_kept_flags[task->state] = DISPLAY_FLAGS(task->state);
                DISPLAY_FLAGS(task->state) |= SHOW_NO_SHADOW;
                PlayEffectSound(32, 64, 419);
            } else {
                ShowTargetHit(task->state);
            }
            GetActorBonePosition(task->state, battleModels[task->state].centerPart, &odin_sword_cut_aim);
            odin_sword_cut_work->point.vx = rand() % 0x400 - 0x200;
            odin_sword_cut_work->point.vy = 0x400;
            odin_sword_cut_work->point.vz = -(rand() & 0x7FF);
            RotMatrixYXZ(&odin_sword_cut_work->point, &odin_sword_cut_work->matrix);
            odin_sword_cut_work->point.vx = BODY_RADIUS(task->state) * 20;
            odin_sword_cut_work->point.vy = 0;
            odin_sword_cut_work->point.vz = 0;
            ApplyMatrixSV(&odin_sword_cut_work->matrix, &odin_sword_cut_work->point, &odin_sword_cut_work->point);
            odin_sword_cut_eye.vx = odin_sword_cut_work->point.vx + odin_sword_cut_aim.vx;
            odin_sword_cut_eye.vy = odin_sword_cut_work->point.vy + odin_sword_cut_aim.vy;
            odin_sword_cut_eye.vz = odin_sword_cut_work->point.vz + odin_sword_cut_aim.vz;
        } else if (task->frame % FRAMES_A_TARGET == 3) {
            if (hitTargetMask >> task->state & 1) {
                made = &effect_tasks[StartEffectTask(DrawOdinSwordCutTarget)];
                made->state = task->state++;
            } else {
                task->state++;
            }
        }
        camera_eye = odin_sword_cut_eye;
        camera_target = odin_sword_cut_aim;
        task->frame++;
        if (task->frame >= odin_sword_cut_frames) {
            task->state = -1;
        }
    }
}
